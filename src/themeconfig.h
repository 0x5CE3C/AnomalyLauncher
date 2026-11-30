#pragma once
#include <string>

#define THEME_INI_FILE "CustomTheme.ini"

struct CustomThemeData
{
	float windowRounding = 6.0f;
	float frameRounding = 3.0f;
	float windowAlpha = 0.88f;
	float borderSize = 1.5f;
	float bgBrightness = 0.36f; // Яркость фоновой картинки (92/255 ≈ 0.36)

	float colText[4] = { 0.92f, 0.92f, 0.92f, 1.0f };
	float colBg[4] = { 0.10f, 0.10f, 0.12f, 0.88f };
	float colButton[4] = { 0.25f, 0.25f, 0.30f, 1.0f };
	float colAccent[4] = { 0.85f, 0.20f, 0.20f, 1.0f };
	float colBorder[4] = { 0.45f, 0.45f, 0.50f, 0.8f };

	std::string customBgPath = ""; // Путь к фону в UTF-8

	bool enabled = false;
};


extern CustomThemeData g_CustomTheme;
extern bool g_ReloadBgTexture;

void SaveCustomThemeToFile();
void LoadCustomThemeFromFile();
void CopyCurrentStyleToCustom();
std::string OpenImageFileDialog();
