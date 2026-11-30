#include "main.h"
#include "themeconfig.h"
#include <commdlg.h>

CustomThemeData g_CustomTheme;
bool g_ReloadBgTexture = false;

void SaveCustomThemeToFile()
{
	char theme_filename[512];
	_snprintf_s(theme_filename, sizeof(theme_filename), _TRUNCATE, "%s\\%s\\%s", GetExePath().c_str(), PROJECT_FOLDER, THEME_INI_FILE);

	INI::File ini;
	ini.Load(theme_filename);



	ini.GetSection("style")->SetValue("theme_type", sn->set.theme_type);


	// Сохранение:
	ini.GetSection("general")->SetValue("custom_theme_enabled", g_CustomTheme.enabled, "Применять пользовательскую тему поверх базовой");



	// Геометрия и прозрачность
	ini.GetSection("geometry")->SetValue("window_rounding", g_CustomTheme.windowRounding, "Скругление углов окна");
	ini.GetSection("geometry")->SetValue("frame_rounding", g_CustomTheme.frameRounding, "Скругление кнопок и полей");
	ini.GetSection("geometry")->SetValue("window_alpha", g_CustomTheme.windowAlpha, "Прозрачность фона окна (0.15 - 1.0)");
	ini.GetSection("geometry")->SetValue("border_size", g_CustomTheme.borderSize, "Толщина рамки окна");

	// Фоновое изображение
	std::string bg_cp1251 = utf8_to_cp1251(g_CustomTheme.customBgPath);
	ini.GetSection("background")->SetValue("custom_bg_path", bg_cp1251, "Путь к пользовательской картинке фона");
	ini.GetSection("background")->SetValue("bg_brightness", g_CustomTheme.bgBrightness, "Яркость фоновой картинки (0.1 - 1.0)");

	// Цвета
	auto SetColorArray = [&](const char* key, const float col[4], const char* comment)
		{
			INI::Array arr;
			for (int i = 0; i < 4; ++i)
				arr.PushBack(col[i]);
			ini.GetSection("colors")->SetValue(key, arr, comment);
		};

	SetColorArray("text", g_CustomTheme.colText, "Цвет текста (R, G, B, A)");
	SetColorArray("bg", g_CustomTheme.colBg, "Цвет фона окна (R, G, B, A)");
	SetColorArray("button", g_CustomTheme.colButton, "Цвет кнопок (R, G, B, A)");
	SetColorArray("accent", g_CustomTheme.colAccent, "Акцентный цвет вкладок и элементов (R, G, B, A)");
	SetColorArray("border", g_CustomTheme.colBorder, "Цвет рамок и разделителей (R, G, B, A)");

	if (ini.Save(theme_filename))
		sn->con.AddLog("{AAFFFF}[Темы]: Пользовательская тема сохранена в %s!", THEME_INI_FILE);
	else
		sn->con.AddLog("{FF0000}[Темы]: Ошибка сохранения файла %s!", THEME_INI_FILE);
}

void LoadCustomThemeFromFile()
{
	char theme_filename[512];
	_snprintf_s(theme_filename, sizeof(theme_filename), _TRUNCATE, "%s\\%s\\%s", GetExePath().c_str(), PROJECT_FOLDER, THEME_INI_FILE);

	if (fsm->FileExist(theme_filename) == 0)
		return;

	INI::File ini;
	if (!ini.Load(theme_filename))
	{
		std::ifstream op(theme_filename, std::ios::in);
		if (op.is_open())
			op >> ini;
	}

	sn->set.theme_type = ini.GetSection("style")->GetValue("theme_type", 0).AsInt();

	// Загрузка:
	g_CustomTheme.enabled = ini.GetSection("general")->GetValue("custom_theme_enabled", false).AsBool();

	g_CustomTheme.windowRounding = ini.GetSection("geometry")->GetValue("window_rounding", 6.0f).Get<float>();
	g_CustomTheme.frameRounding = ini.GetSection("geometry")->GetValue("frame_rounding", 3.0f).Get<float>();
	g_CustomTheme.windowAlpha = ini.GetSection("geometry")->GetValue("window_alpha", 0.88f).Get<float>();
	g_CustomTheme.borderSize = ini.GetSection("geometry")->GetValue("border_size", 1.5f).Get<float>();

	std::string bg_cp1251 = ini.GetSection("background")->GetValue("custom_bg_path", "").AsString();
	g_CustomTheme.customBgPath = cp1251_to_utf8(bg_cp1251);
	g_CustomTheme.bgBrightness = ini.GetSection("background")->GetValue("bg_brightness", 0.36f).Get<float>();
	g_ReloadBgTexture = true;

	auto GetColorArray = [&](const char* key, float col[4])
		{
			INI::Array arr = ini.GetSection("colors")->GetValue(key).AsArray();
			if (arr.Size() >= 4)
			{
				for (int i = 0; i < 4; ++i)
					col[i] = arr.GetValue(i, col[i]).Get<float>();
			}
		};

	GetColorArray("text", g_CustomTheme.colText);
	GetColorArray("bg", g_CustomTheme.colBg);
	GetColorArray("button", g_CustomTheme.colButton);
	GetColorArray("accent", g_CustomTheme.colAccent);
	GetColorArray("border", g_CustomTheme.colBorder);

	sn->con.AddLog("{AAFFFF}[Темы]: Пользовательская тема загружена из %s!", THEME_INI_FILE);
}

void CopyCurrentStyleToCustom()
{
	ImGuiStyle& s = ImGui::GetStyle();
	g_CustomTheme.windowRounding = s.WindowRounding;
	g_CustomTheme.frameRounding = s.FrameRounding;
	g_CustomTheme.windowAlpha = s.Colors[ImGuiCol_WindowBg].w;
	g_CustomTheme.borderSize = s.WindowBorderSize;

	memcpy(g_CustomTheme.colText, &s.Colors[ImGuiCol_Text], sizeof(float) * 4);
	memcpy(g_CustomTheme.colBg, &s.Colors[ImGuiCol_WindowBg], sizeof(float) * 4);
	memcpy(g_CustomTheme.colButton, &s.Colors[ImGuiCol_Button], sizeof(float) * 4);
	memcpy(g_CustomTheme.colAccent, &s.Colors[ImGuiCol_TabActive], sizeof(float) * 4);
	memcpy(g_CustomTheme.colBorder, &s.Colors[ImGuiCol_Border], sizeof(float) * 4);
}

std::string OpenImageFileDialog()
{
	char filePath[MAX_PATH] = { 0 };

	OPENFILENAMEA ofn = { 0 };
	ofn.lStructSize = sizeof(OPENFILENAMEA);
	ofn.hwndOwner = nullptr;
	ofn.lpstrFilter = "Images (*.png;*.jpg;*.jpeg;*.bmp;*.dds)\0*.png;*.jpg;*.jpeg;*.bmp;*.dds\0All Files (*.*)\0*.*\0";
	ofn.lpstrFile = filePath;
	ofn.nMaxFile = MAX_PATH;
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;

	if (GetOpenFileNameA(&ofn))
	{
		return cp1251_to_utf8(filePath);
	}
	return "";
}

