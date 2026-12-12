#pragma once
struct stsettings
{		
	int render_type = 0;      // 0: DX8, 1: DX9, 2: DX10, 3: DX11
	int dx9_render_mode = 2;  // 0: R2a (Статика DX9), 1: R2 (Динамика объектов), 2: R2.5 (Полная динамика)
	int display_resolutions_type = 3; // По умолчанию 1920x1080 (индекс 3 в списке ниже)
	int screen_mode_type = 0;         // 0: fullscreen, 1: borderless, 2: windowed



	int support_AVX;
	int debug_mode;
	int shadow_map_type;
	int sound_problem_workaround;
	int prefetch_sounds;
	std::string launcher_version;

	std::string modpack_version;

	int httpclient_limit_speed_type; // limit incoming speed

	int theme_type = 0;      // 0–6: тип темы
	int font_size = 16;      // Размер шрифта
	bool custom_font = false; // Использовать кастомный шрифт
};

int Load();
int Save();

extern char	ini_filename[512];

//sn->set.theme_type = general->GetValue("theme_type", 0).AsInt();
//sn->set.font_size = general->GetValue("font_size", 16).AsInt();
//sn->set.custom_font = general->GetValue("custom_font", true).AsBool();