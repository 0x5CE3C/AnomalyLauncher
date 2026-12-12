#include "main.h"
using namespace ImGui;
void Menu_render_general()
{	
	ImGui::SeparatorText(u8"Основные параметры запуска");
	if (ImGui::BeginTable("MainLaunchParamsTable", 2, ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingStretchSame))
	{

		

		// Строка 1
		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);
		ImGui::PushItemWidth(200);
		const char* currentResPreview = (!g_vidModesUi.empty() && sn->set.display_resolutions_type >= 0 && sn->set.display_resolutions_type < (int)g_vidModesUi.size())
			? g_vidModesUi[sn->set.display_resolutions_type].c_str()
			: "1920 x 1080";
		if (ImGui::BeginCombo(u8"[Разрешение]", currentResPreview))
		{
			for (int i = 0; i < (int)g_vidModesUi.size(); i++)
			{
				bool isSelected = (sn->set.display_resolutions_type == i);
				if (ImGui::Selectable(g_vidModesUi[i].c_str(), isSelected))
				{
					sn->set.display_resolutions_type = i;
					UpdateSettingsInUserLtx();
				}
				if (isSelected)
					ImGui::SetItemDefaultFocus();
			}
			ImGui::EndCombo();
		}
		ImGui::PopItemWidth();

		ImGui::TableSetColumnIndex(1);
		ImGui::PushItemWidth(200);
		const char* screen_modes_ui = u8"Полноэкранный\0Без рамки\0В окне\0";
		if (ImGui::Combo(u8"[Режим окна]", &sn->set.screen_mode_type, screen_modes_ui))
			UpdateSettingsInUserLtx();
		ImGui::PopItemWidth();

		// Строка 2
		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(0);
		ImGui::PushItemWidth(200);
		const char* render_t = "DirectX 8\0DirectX 9\0DirectX 10\0DirectX 11\0";
		if (ImGui::Combo(u8"[Рендер]", &sn->set.render_type, render_t))
			UpdateSettingsInUserLtx();
		ImGui::PopItemWidth();

		ImGui::TableSetColumnIndex(1);
		ImGui::PushItemWidth(200);
		const char* shadow_map = "Shadow Map Size 1536\0Shadow Map Size 2048\0Shadow Map Size 2560\0Shadow Map Size 3072\0Shadow Map Size 4096\0";
		ImGui::Combo(u8"[Размер Карты Теней]", &sn->set.shadow_map_type, shadow_map);
		ImGui::PopItemWidth();

		// Строка 3 (только для DX9)
		if (sn->set.render_type == 1)
		{
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			ImGui::PushItemWidth(200);
			const char* dx9_modes = u8"R2a (Освещение объектов)\0R2 (Динамическое освещение)\0R2.5 (Полное динамическое)\0";
			if (ImGui::Combo(u8"[Режим DX9]", &sn->set.dx9_render_mode, dx9_modes))
				UpdateSettingsInUserLtx();
			ImGui::PopItemWidth();
		}

		ImGui::EndTable();
	}

	ImGui::SeparatorText(u8"Дополнительные параметры запуска");
	Menu_render_optimization();

	/*if (IsCheckAVXSupport())
	{
		pMenu->AddButton(&sn->avx_support.enabled, u8"Включить поддержку для AVX");
	}*/

	ImGui::SeparatorText(u8"Быстрые действия");

	if (pMenu->AddStaticButton(u8"Открыть папку с лаунчером", GetWindowSize().x / 2))
	{
		const char* edit = GetExePath().c_str();
		ShellExecute(NULL, "explore", edit, NULL, NULL, SW_SHOWNORMAL);
	};

	ImGui::SameLine();

	if (pMenu->AddStaticButton(u8"Открыть папку с конфигами лаунчера"))
	{
		// 1. Получаем путь к папке, где лежит EXE (уровень выше)
		std::string basePath = GetExePath();

		// 2. Добавляем имя папки с конфигами
		// Теперь путь будет: ...\Аномали Пурга Зоны\AnomalyLauncher
		std::string configPath = basePath + "\\AnomalyLauncher";

		// 3. Логируем. 
		// Если твой AddLog нормально показывает кириллицу без конвертации - пиши так:
		sn->con.AddLog("Открываем папку с конфигами: %s", configPath.c_str());

		// ЕСЛИ в логе всё равно кракозябры (РРіСЂС‹), раскомментируй эту строку вместо предыдущей:
		// sn->con.AddLog("Открываем папку с конфигами: %s", ansiToUtf8(configPath).c_str());

		// 4. Проверяем существование ВЛОЖЕННОЙ папки
		if (fsm->FolderExist(configPath.c_str()))
		{
			// 5. Открываем её
			//ShellExecuteA(NULL, "explore", configPath.c_str(), NULL, NULL, SW_SHOWNORMAL);

			std::string targetPath = GetExePath() + "\\AnomalyLauncher\\";

			// Вместо ShellExecuteA используем системную команду
			// Важно: кавычки вокруг пути обязательны, если там есть пробелы!
			//std::string cmd = "explorer.exe \"" + targetPath + "\"";
			//system(cmd.c_str());

			//sn->con.AddLog("Команда для запуска: %s", cmd.c_str());
			ShellExecuteA(NULL, "explore", targetPath.c_str(), NULL, NULL, SW_SHOWNORMAL);
		}
		else
		{
			sn->con.AddLog("ОШИБКА: Папка не с конфигами найдена! Путь: %s", configPath.c_str());
		}
	};


	if (pMenu->AddStaticButton(u8"Открыть папку с логами", GetWindowSize().x / 2))
	{
		// Получаем путь сразу в CP1251 (без конвертации в UTF-8)
		std::string openlogsf = GetExePath() + "\\appdata\\logs";
		//sn->con.AddLog("Путь к логам: %s",openlogsf.c_str());
		// FolderExist должен ожидать CP1251 строку и проверять существование папки
		if (fsm->FolderExist(openlogsf.c_str()))
		{
			// ShellExecuteA ожидает ANSI строку (CP1251 в русской Windows)
			ShellExecuteA(NULL, "explore", openlogsf.c_str(), NULL, NULL, SW_SHOWNORMAL);
		}
		else
		{
			sn->con.AddLog("Папка с логами не найдена");
		}
	};

	ImGui::SameLine();

	if (pMenu->AddStaticButton(u8"Открыть папку с сохранениями"))
	{
		std::string opensavesf = GetExePath() + "\\appdata\\savedgames";
		if (fsm->FolderExist(opensavesf.c_str()))
		{
			ShellExecuteA(NULL, "explore", opensavesf.c_str(), NULL, NULL, SW_SHOWNORMAL);
		}
		else {
			sn->con.AddLog("Папка с сохранениями не найдена");
		}
	};
	

	ImGui::Separator();
	

	pMenu->AddStaticButton(u8"Appdata control");

	const float footer_height_to_reserve = ImGui::GetStyle().ItemSpacing.y + ImGui::GetFrameHeightWithSpacing();
	ImGui::SetNextWindowSize(ImVec2(gui::WINDOW_WIDTH / 2, -footer_height_to_reserve));

	if (ImGui::BeginPopupContextItem("miscf", ImGuiPopupFlags_MouseButtonLeft))
	{

		if (pMenu->AddStaticButton(u8"Восстановить стандартный user.ltx"))
		{
			RestoreUserltx();			
			SyncSettingsFromUserLtx();
		};
		SameLine();
		ImFuncs::FastDescr(u8"{FF0008} сбрасывает все настройки в игровом меню настроек");/// R G B A

		ImGui::Separator();
		if (pMenu->AddStaticButton(u8"Очистить скриншоты"))
		{

			std::string remove_screenshotsfolder = GetExePath() + "\\appdata\\screenshots";

			if (fsm->FolderExist(remove_screenshotsfolder.c_str()))
			{
				sn->con.AddLog("Обнаружен каталог с скриншотами > {FF0000} %s", remove_screenshotsfolder.c_str());
				auto thw = ThreadWrapper::create();
				thw->beginAsync([remove_screenshotsfolder]() {
					fsm->DeleteFolderWithFiles(remove_screenshotsfolder.c_str());
					});
				sn->con.AddLog("Удалили каталог с скриншотами > %s", remove_screenshotsfolder.c_str());
			}
			else {
				sn->con.AddLog("Папка с скриншотами не найдена");
			}
		};

		ImGui::Separator();

		if (pMenu->AddStaticButton(u8"Очистить кэш шейдеров"))
		{

			std::string cachefr = GetExePath() + "\\appdata\\shaders_cache";			

			if (fsm->FolderExist(cachefr.c_str()))
			{
				sn->con.AddLog("Обнаружен кэш шейдеров > {FF0000} %s", cachefr.c_str());
				auto thw = ThreadWrapper::create();
				thw->beginAsync([cachefr]() {
					fsm->DeleteFolderWithFiles(cachefr.c_str());
					});				
				sn->con.AddLog("Удалили кэш шейдеров > %s", cachefr.c_str());
			}
			else {
				sn->con.AddLog("Папка с шейдерами не найдена");
			}
		};
		SameLine();
		ImFuncs::FastDescr(u8"{FF0005} Удаляет в папку 'shaders_cache' в пользовательской папке appdata (используется в процессе устранения проблем с графикой)");/// R G B A

		ImGui::Separator();

		if (pMenu->AddStaticButton(u8"Очистить Логи"))
		{
			std::string logfr1 = GetExePath() + "\\appdata\\logs";

			if (fsm->FolderExist(logfr1.c_str()))
			{
				sn->con.AddLog("Обнаружена папка с логами > {FF0000} %s", logfr1.c_str());
				fsm->DeleteFolderWithFiles(logfr1.c_str());
				sn->con.AddLog("Удалили логи > %s", logfr1.c_str());
			}
			else {
				sn->con.AddLog("Папка с логами не найдена");
			}
		}

		ImGui::Separator();
		if (pMenu->AddStaticButton(u8"Очистить Сохранения"))
		{
			std::string savdfr1 = GetExePath() + "\\appdata\\savedgames";

			if (fsm->FolderExist(savdfr1.c_str()))
			{
				sn->con.AddLog("Обнаружена папка сохранений > {FF0000}", savdfr1.c_str());
				fsm->DeleteFolderWithFiles(savdfr1.c_str());
				sn->con.AddLog("Удалили сохранения > %s", savdfr1.c_str());
			}
			else {
				sn->con.AddLog("Папка с сохранениями не найдена");
			}
		}

		ImGui::EndPopup();
	}

};