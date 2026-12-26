#include "main.h"
#include <string>
#include <cstring>
#include <future>
#include <chrono>
#include <atomic>

HSTREAM g_hRadioStream = 0;
std::string current_track = ""; // Безопасная строка вместо сырого указателя char*

enum class RadioState {
    STOPPED,
    CONNECTING,
    PLAYING,
    RECONNECTING
};

// Флаг для безопасного логирования из коллбэка без вызова UI-методов в чужом потоке
static std::atomic<bool> g_bTagsLoading{ false };

void CALLBACK StatusProc(const void* buffer, DWORD length, void* user)
{
    if (buffer && !length) {
        g_bTagsLoading.store(true);
    }
}

void radio_control(void)
{
    if (!g_bBassAvailable) {
        return;
    }

    // Безопасно выводим лог в главном потоке, если сработал StatusProc
    if (g_bTagsLoading.exchange(false)) {
        sn->con.AddLog("[Радиоконтроллер]: загрузка тегов...");
    }

    static RadioState state = RadioState::STOPPED;
    static ULONGLONG reconnect_timer = 0; // 64-битный таймер для x64
    static int current_station = -1;

    static std::future<HSTREAM> connect_future;
    static int target_station = -1;

    // 1. Пользователь выключил радио
    if (!sn->my_radio.enabled) {
        if (state != RadioState::STOPPED) {
            // НЕ блокируем главный поток через .get(), если подключение еще висит!
            if (connect_future.valid()) {
                if (connect_future.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready) {
                    HSTREAM stray_stream = connect_future.get();
                    if (stray_stream) BASS_StreamFree(stray_stream);
                }
                else {
                    // Поток еще подключается — просто ждем в состоянии STOPPED, не фризя UI
                    return;
                }
            }

            if (g_hRadioStream) {
                BASS_ChannelStop(g_hRadioStream);
                BASS_StreamFree(g_hRadioStream);
                g_hRadioStream = 0;
            }
            // Уменьшаем сетевой таймаут BASS перед выходом, чтобы фоновый поток не держал процесс
            BASS_SetConfig(BASS_CONFIG_NET_TIMEOUT, 500);
            current_track.clear();
            state = RadioState::STOPPED;
            sn->con.AddLog("[Радиоконтроллер]: радио остановлено.");
        }
        return;
    }

    // 2. Смена станции на лету
    if ((state == RadioState::PLAYING || state == RadioState::CONNECTING) && current_station != sn->radio_station) {
        sn->radio_reconnect = 1;
    }

    // 3. Принудительный реконнект
    if (sn->radio_reconnect == 1) {
        sn->radio_reconnect = 0;
        if (g_hRadioStream) {
            BASS_ChannelStop(g_hRadioStream);
            BASS_StreamFree(g_hRadioStream);
            g_hRadioStream = 0;
        }
        current_track.clear();
        reconnect_timer = 0;
        state = RadioState::RECONNECTING;
    }

    // 4. Машина состояний
    switch (state)
    {
    case RadioState::STOPPED:
        reconnect_timer = 0;
        state = RadioState::RECONNECTING;
        break;

    case RadioState::RECONNECTING:
        if (reconnect_timer == 0 || GetTickCount64() - reconnect_timer >= 3000) {
            // Ждем завершения старой задачи перед запуском новой
            if (connect_future.valid()) {
                if (connect_future.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready) {
                    break;
                }
                HSTREAM old_stream = connect_future.get();
                if (old_stream) BASS_StreamFree(old_stream);
            }

            current_station = sn->radio_station;
            target_station = current_station;
            std::string url = sradio[target_station].url;

            // Убран BASS_STREAM_BLOCK (ускоряет старт) и BASS_STREAM_AUTOFREE (убирает двойное освобождение)
            connect_future = std::async(std::launch::async, [url]() -> HSTREAM {
                return BASS_StreamCreateURL(
                    url.c_str(),
                    0,
                    BASS_STREAM_STATUS,
                    StatusProc,
                    nullptr
                );
                });

            state = RadioState::CONNECTING;
            sn->con.AddLog("[Радиоконтроллер]: подключение в параллельном потоке...");
        }
        break;

    case RadioState::CONNECTING:
        if (connect_future.valid() && connect_future.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready) {
            HSTREAM stream = connect_future.get();

            if (target_station != sn->radio_station) {
                if (stream) BASS_StreamFree(stream);
                reconnect_timer = 0;
                state = RadioState::RECONNECTING;
                break;
            }

            if (stream && BASS_ChannelPlay(stream, FALSE)) {
                g_hRadioStream = stream;
                state = RadioState::PLAYING;
                sn->con.AddLog("[Радиоконтроллер]: радио подключено и играет");
            }
            else {
                if (stream) BASS_StreamFree(stream);
                reconnect_timer = GetTickCount64();
                state = RadioState::RECONNECTING;
                sn->con.AddLog("[Радиоконтроллер]: не удалось подключиться. Повтор через 3с...");
            }
        }
        break;

    case RadioState::PLAYING:
    {
        DWORD active = BASS_ChannelIsActive(g_hRadioStream);

        if (active == BASS_ACTIVE_STOPPED) {
            sn->con.AddLog("[Радиоконтроллер]: связь потеряна. Переподключение...");
            BASS_StreamFree(g_hRadioStream);
            g_hRadioStream = 0;
            current_track.clear();
            reconnect_timer = GetTickCount64();
            state = RadioState::RECONNECTING;
            break;
        }

        BASS_ChannelSetAttribute(g_hRadioStream, BASS_ATTRIB_VOL, (float)sn->radio_volume / 100.0f);

        if (active == BASS_ACTIVE_PLAYING) {
            const char* meta = BASS_ChannelGetTags(g_hRadioStream, BASS_TAG_META);
            if (meta) {
                const char* p = strstr(meta, "StreamTitle='");
                if (p) {
                    p += 13;
                    const char* p2 = strstr(p, "';");
                    if (p2 && p2 > p) {
                        current_track.assign(p, p2 - p);
                        if (current_track == "(null)") {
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
