#include "main.h"

//Экранирование "/" Потому что "/" служит для отслеживания следующей строки в скачиваемых основных файлах,
// а "//" - переход на следующую строку, в последней строке не нужно писать "/" или "//"
static std::string EscapeSlashes(const char* str)
{
	if (!str) return "";
	std::string res = str;
	for (char& c : res)
	{
		if (c == '/') c = '\\';
	}
	return res;
}

void Menu_render_radio()
{
	ImGuiWindowFlags window_flags_about = 0;
	window_flags_about |= ImGuiWindowFlags_NoResize;
	window_flags_about |= ImGuiWindowFlags_NoCollapse;

	std::string safe_station = EscapeSlashes(sradio[sn->radio_station].stationname);

	if (!sn->my_radio.enabled)
	{
		ImGui::TextWithColors(u8"%s [Выключено]", safe_station.c_str());
	}
	else if (current_track == nullptr || current_track[0] == '\0')
	{
		ImGui::TextWithColors(u8"%s [Подключение...]", safe_station.c_str());
	}
	else
	{
		std::string safe_track = EscapeSlashes(current_track);
		ImGui::TextWithColors(u8"%s [%s]", safe_station.c_str(), safe_track.c_str());
	}

	ImGui::Separator();

	pMenu->AddButton(&sn->my_radio.enabled, u8"Онлайн Радио", gui::size.x / 2);

	ImGui::SameLine();

	if (pMenu->AddStaticButton(u8"Переподключение"))
	{
		sn->radio_reconnect = 1;
	}

	pMenu->AddSlider(u8"Громкость", sn->radio_volume, 1, 100, "%d");
	ImGui::Separator();

	if (ImGui::BeginChild("##Stations"))
	{
		// 1. Находим максимальную ширину текста среди всех станций
		float max_text_width = 0.0f;
		char buf[256];

		for (int id = 0; id < MAX_RADIO_STATIONS; id++)
		{
			// Формируем строку с максимальным префиксом "> " (без цветовых тегов!), 
			// чтобы CalcTextSize посчитал реальную ширину на экране
			snprintf(buf, sizeof(buf), "> %s | ID %d", sradio[id].stationname, sradio[id].id);
			max_text_width = ImMax(max_text_width, ImGui::CalcTextSize(buf).x);
		}

		// 2. Считаем финальную координату X для кнопок "Выбрать"
		float spacing = ImGui::GetStyle().ItemSpacing.x;
		float button_start_x = ImGui::GetCursorPosX() + max_text_width + (spacing * 2.0f);

		// 3. Отрисовываем список с ровным выравниванием
		for (int id = 0; id < MAX_RADIO_STATIONS; id++)
		{
			if (sn->radio_station == id)
				ImGui::TextWithColors("{00FF00}> %s | ID %d", sradio[id].stationname, sradio[id].id);
			else
				ImGui::TextWithColors("%s | ID %d", sradio[id].stationname, sradio[id].id);

			// Передаем рассчитанную позицию X прямо в SameLine
			ImGui::SameLine(button_start_x);

			ImGui::PushID(id);
			if (pMenu->AddStaticButton(u8"Выбрать"))
			{
				sn->radio_station = id;
			}
			ImGui::PopID();
		}
		ImGui::EndChild();
	}
}
