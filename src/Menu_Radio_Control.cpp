#include "main.h"
#include <string>
#include <cstring>
#include <future>
#include <chrono>

HSTREAM my_radio = 0;
char* current_track = nullptr;
static std::string track_buffer = "";

// Состояния радио
enum class RadioState {
    STOPPED,
    CONNECTING,   // Новое состояние: идет фоновое подключение
    PLAYING,
    RECONNECTING
};

void CALLBACK StatusProc(const void* buffer, DWORD length, void* user)
{
    if (buffer && !length)
        sn->con.AddLog("[Радиоконтроллер]: загрузка тегов...");
}

void radio_control(void)
{
    if (!g_bBassAvailable) {
        return;
    }


    static RadioState state = RadioState::STOPPED;
    //static bool bass_initialized = false;
    static DWORD reconnect_timer = 0;
    static int current_station = -1;

    // Объекты для асинхронного подключения
    static std::future<HSTREAM> connect_future;
    static int target_station = -1;
   

    // 1. Инициализируем BASS строго один раз
/*    if (!bass_initialized) {
        // частота звука = частоте звуков сталкера [44100]
        if (BASS_Init(-1, 44100, 0, 0, NULL) || BASS_ErrorGetCode() == BASS_ERROR_ALREADY) {
            bass_initialized = true;
        }
        else {
            return;
        }
    }*/

    // 2. Если пользователь выключил радио в меню
    if (!sn->my_radio.enabled) {
        if (state != RadioState::STOPPED) {
            // Если в этот момент шла фоновая загрузка, дожидаемся и освобождаем поток
            if (connect_future.valid()) {
                HSTREAM stray_stream = connect_future.get();
                if (stray_stream) BASS_StreamFree(stray_stream);
            }
            if (my_radio) {
                BASS_StreamFree(my_radio);
                my_radio = 0;
            }
            track_buffer.clear();
            current_track = nullptr;
            state = RadioState::STOPPED;
            sn->con.AddLog("[Радиоконтроллер]: радио остановлено.");
        }
        return;
    }

    // 3. Проверка: не переключил ли пользователь станцию на лету
    if ((state == RadioState::PLAYING || state == RadioState::CONNECTING) && current_station != sn->radio_station) {
        sn->radio_reconnect = 1;
    }

    // 4. Принудительный реконнект (по кнопке, смене станции или при ошибке)
    if (sn->radio_reconnect == 1) {
        sn->radio_reconnect = 0;
        if (my_radio) {
            BASS_StreamFree(my_radio);
            my_radio = 0;
        }
        track_buffer.clear();
        current_track = nullptr;
        reconnect_timer = 0; // Подключаемся сразу без задержки
        state = RadioState::RECONNECTING;
    }

    // 5. Логика состояний
    switch (state)
    {
    case RadioState::STOPPED:
        reconnect_timer = 0;
        state = RadioState::RECONNECTING;
        break;

    case RadioState::RECONNECTING:
        // Ждем 3 секунды перед повторной попыткой (при первом запуске timer == 0, сработает мгновенно)
        if (reconnect_timer == 0 || GetTickCount() - reconnect_timer >= 3000) {
            current_station = sn->radio_station;
            target_station = current_station;

            // Если предыдущая фоновая задача еще не завершилась, ждем следующий кадр
            if (connect_future.valid() && connect_future.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready) {
                break;
            }

            // Копируем URL в std::string, чтобы безопасно передать в другой поток
            std::string url = sradio[target_station].url;

            // Запускаем подключение в отдельном потоке (UI не фризит!)
            connect_future = std::async(std::launch::async, [url]() -> HSTREAM {
                return BASS_StreamCreateURL(
                    url.c_str(),
                    0,
                    BASS_STREAM_BLOCK | BASS_STREAM_STATUS | BASS_STREAM_AUTOFREE,
                    StatusProc,
                    nullptr
                );
                });

            state = RadioState::CONNECTING;
            sn->con.AddLog("[Радиоконтроллер]: подключение в параллельном потоке...");
        }
        break;

    case RadioState::CONNECTING:
        // Проверяем каждый кадр без блокировки UI, завершился ли поток
        if (connect_future.valid() && connect_future.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready) {
            HSTREAM stream = connect_future.get();

            // Если пользователь успел переключить станцию пока шел коннект — выбрасываем старый поток
            if (target_station != sn->radio_station) {
                if (stream) BASS_StreamFree(stream);
                reconnect_timer = 0;
                state = RadioState::RECONNECTING;
                break;
            }

            if (stream && BASS_ChannelPlay(stream, FALSE)) {
                my_radio = stream;
                state = RadioState::PLAYING;
                sn->con.AddLog("[Радиоконтроллер]: радио подключено и играет");
            }
            else {
                if (stream) BASS_StreamFree(stream);
                reconnect_timer = GetTickCount(); // Запускаем таймер на 3 сек до следующей попытки
                state = RadioState::RECONNECTING;
                sn->con.AddLog("[Радиоконтроллер]: не удалось подключиться. Повтор через 3с...");
            }
        }
        break;

    case RadioState::PLAYING:
    {
        DWORD active = BASS_ChannelIsActive(my_radio);

        if (active == BASS_ACTIVE_STOPPED) {
            sn->con.AddLog("[Радиоконтроллер]: связь потеряна. Переподключение...");
            BASS_StreamFree(my_radio);
            my_radio = 0;
            track_buffer.clear();
            current_track = nullptr;
            reconnect_timer = GetTickCount();
            state = RadioState::RECONNECTING;
            break;
        }

        BASS_ChannelSetAttribute(my_radio, BASS_ATTRIB_VOL, (float)sn->radio_volume / 100.0f);

        if (active == BASS_ACTIVE_PLAYING) {
            const char* meta = BASS_ChannelGetTags(my_radio, BASS_TAG_META);
            if (meta) {
                const char* p = strstr(meta, "StreamTitle='");
                if (p) {
                    p += 13;
                    const char* p2 = strstr(p, "';");
                    if (p2 && p2 > p) {
                        track_buffer.assign(p, p2 - p);
                        current_track = &track_buffer[0];

                        if (track_buffer == "(null)") {
                            sn->radio_reconnect = 1;
                        }
                    }
                }
            }
        }
        break;
    }
    }
}
