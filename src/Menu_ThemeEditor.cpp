#include "main.h"
#include "themeconfig.h"

float themeFade = 0.0f;
bool isFading = false;
int pendingTheme = 0;

void ApplyCurrentTheme()
{
	ImGui::StyleColorsDark();

	ImGuiStyle& Style = ImGui::GetStyle();
	Style.Colors[ImGuiCol_Text] = ImColor(235, 235, 235, 255);
	Style.Colors[ImGuiCol_TextDisabled] = ImColor(130, 130, 130, 255);

	// 1. Сначала применяем выбранную базовую тему (0–8)
	switch (sn->set.theme_type)
	{
	case 1: ImGuiMenuTheme_GrayRed(); break;
	case 2: ImGuiMenuTheme_DarkAccent(); break;
	case 3: ImGuiMenuTheme_RedBlack(); break;
	case 4: ImGuiMenuTheme_Anomaly(); break;
	case 5: ImGuiMenuTheme_PDA(); break;
	case 6: ImGuiMenuTheme_Cyber(); break;
	case 7: ImGuiMenuTheme_Modern(); break;
	case 8: ImGuiMenuTheme_oldlauncher(); break;
	default: ImGuiMenuTheme_Default(); break;
	}

	// 2. Затем накладываем пользовательские настройки поверх базовой темы, если включён чекбокс
	if (g_CustomTheme.enabled)
	{
		ImGuiMenuTheme_Custom();
	}
}

void SetThemeWithAnimation(int themeId)
{
	pendingTheme = themeId;
	isFading = true;
	themeFade = 0.0f;
}

void InitializeThemeEditor()
{	
	LoadCustomThemeFromFile();
	ApplyCurrentTheme();
}

void RenderThemeAndFontMenu()
{
	const int MAX_THEMES = 9;
	const char* themeNames[MAX_THEMES] = {
		u8"Стандартная",
		u8"Серо-красная",
		u8"Тёмная с акцентом",
		u8"Красно-чёрная",
		u8"Аномалия",
		u8"Зелёная",
		u8"Киберпанк",
		u8"Modern",
		u8"Старая версия лаунчера"
	};

	int currentId = (sn->set.theme_type >= 0 && sn->set.theme_type < MAX_THEMES) ? sn->set.theme_type : 0;
	if (isFading)
		ImGui::TextWithColors(u8"Тема интерфейса: %s [Применение...]", themeNames[currentId]);
	else
		ImGui::TextWithColors(u8"Тема интерфейса: %s [Активна]", themeNames[currentId]);

	ImGui::Separator();

	float availWidth = ImGui::GetContentRegionAvail().x;
	float leftWidth = availWidth * 0.44f;

	// === ЛЕВАЯ КОЛОНКА: Список готовых тем ===
	if (ImGui::BeginChild("##ThemesList", ImVec2(leftWidth, 0.0f), true))
	{
		float max_text_width = 0.0f;
		char buf[256];

		for (int i = 0; i < MAX_THEMES; i++)
		{
			snprintf(buf, sizeof(buf), u8"> %s", themeNames[i]);
			max_text_width = ImMax(max_text_width, ImGui::CalcTextSize(buf).x);
		}

		float spacing = ImGui::GetStyle().ItemSpacing.x;
		float button_start_x = ImGui::GetCursorPosX() + max_text_width + (spacing * 2.0f);

		for (int i = 0; i < MAX_THEMES; i++)
		{
			if (isFading && pendingTheme == i)
				ImGui::TextWithColors(u8"{FFFF00}> %s", themeNames[i]);
			else if (sn->set.theme_type == i && !isFading)
				ImGui::TextWithColors(u8"{00FF00}> %s", themeNames[i]);
			else
				ImGui::TextWithColors(u8"%s", themeNames[i]);

			ImGui::SameLine(button_start_x);

			ImGui::PushID(i);
			if (pMenu->AddStaticButton(u8"Выбрать"))
			{
				SetThemeWithAnimation(i);
			}
			ImGui::PopID();
		}

		ImGui::EndChild();
	}

	ImGui::SameLine();

	// === ПРАВАЯ КОЛОНКА: Редактор темы в реальном времени ===
	if (ImGui::BeginChild("##ThemeEditor", ImVec2(0.0f, 0.0f), true))
	{
		ImGui::TextWithColors(u8"{00BFFF}Редактор пользовательской темы");
		ImGui::Separator();

		bool changed = false;
		ImGuiColorEditFlags colFlags = ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel;
		float colorColX = ImGui::GetCursorPosX() + 265.0f;

		if (ImGui::Checkbox(u8"Применять пользовательский стиль", &g_CustomTheme.enabled))
		{
			ApplyCurrentTheme(); // Сразу пересобирает: базовая тема + оверрайд (или откат к чистой базовой при снятии)
		}

		ImGui::PushItemWidth(115.0f);

		// Строка 1: Прозрачность + Цвет текста
		changed |= ImGui::SliderFloat(u8"Прозрачность окна", &g_CustomTheme.windowAlpha, 0.15f, 1.0f, "%.2f");
		ImGui::SameLine(colorColX);
		changed |= ImGui::ColorEdit3(u8"##colText", g_CustomTheme.colText, colFlags);
		ImGui::SameLine(); ImGui::Text(u8"Текст");

		// Строка 2: Яркость фона + Цвет фона
		changed |= ImGui::SliderFloat(u8"Яркость фона", &g_CustomTheme.bgBrightness, 0.10f, 1.0f, "%.2f");
		ImGui::SameLine(colorColX);
		changed |= ImGui::ColorEdit3(u8"##colBg", g_CustomTheme.colBg, colFlags);
		ImGui::SameLine(); ImGui::Text(u8"Фон");

		// Строка 3: Скругление углов + Цвет кнопок
		changed |= ImGui::SliderFloat(u8"Скругление углов", &g_CustomTheme.windowRounding, 0.0f, 20.0f, "%.1f");
		ImGui::SameLine(colorColX);
		changed |= ImGui::ColorEdit3(u8"##colButton", g_CustomTheme.colButton, colFlags);
		ImGui::SameLine(); ImGui::Text(u8"Кнопки");

		// Строка 4: Скругление кнопок + Акцент
		changed |= ImGui::SliderFloat(u8"Скругление кнопок", &g_CustomTheme.frameRounding, 0.0f, 12.0f, "%.1f");
		ImGui::SameLine(colorColX);
		changed |= ImGui::ColorEdit3(u8"##colAccent", g_CustomTheme.colAccent, colFlags);
		ImGui::SameLine(); ImGui::Text(u8"Акцент");

		// Строка 5: Толщина рамки + Цвет рамок
		changed |= ImGui::SliderFloat(u8"Толщина рамки", &g_CustomTheme.borderSize, 0.0f, 4.0f, "%.1f");
		ImGui::SameLine(colorColX);
		changed |= ImGui::ColorEdit4(u8"##colBorder", g_CustomTheme.colBorder, colFlags);
		ImGui::SameLine(); ImGui::Text(u8"Рамки");

		ImGui::PopItemWidth();

		ImGui::Separator();

		auto AddCompactButton = [](const char* label) -> bool
			{
				ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.000f, 0.766f, 0.091f, 0.000f));
				ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.000f, 0.000f, 0.000f, 0.600f));
				ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.000f, 0.350f, 0.750f, 0.750f));
				ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(1.000f, 0.139f, 0.139f, 0.493f));
				ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.8f);
				ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 0.0f);

				bool clicked = ImGui::Button(label);

				ImGui::PopStyleVar(2);
				ImGui::PopStyleColor(4);
				return clicked;
			};

		// Ряд 1: управление темой
		if (AddCompactButton(u8"Использовать выбранную как основу"))
		{
			CopyCurrentStyleToCustom();
			sn->set.theme_type = 9;
			changed = true;
		}
		
		if (AddCompactButton(u8"Сохранить"))
		{
			SaveCustomThemeToFile();
		}
		ImGui::SameLine();
		ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical, 3.0f);
		ImGui::SameLine();
		if (AddCompactButton(u8"Загрузить"))
		{
			LoadCustomThemeFromFile();
			ApplyCurrentTheme();
		}

		// Ряд 2: управление фоном
		if (AddCompactButton(u8"Выбрать фон"))
		{
			std::string selectedPath = OpenImageFileDialog();
			if (!selectedPath.empty())
			{
				g_CustomTheme.customBgPath = selectedPath;
				g_ReloadBgTexture = true;
			}
		}
		ImGui::SameLine();
		ImGui::SeparatorEx(ImGuiSeparatorFlags_Vertical, 3.0f);
		ImGui::SameLine();
		if (AddCompactButton(u8"Сбросить фон"))
		{
			g_CustomTheme.customBgPath.clear();
			g_ReloadBgTexture = true;
		}

		if (!g_CustomTheme.customBgPath.empty())
		{
			size_t slashPos = g_CustomTheme.customBgPath.find_last_of("\\/");
			const char* fileName = (slashPos != std::string::npos)
				? g_CustomTheme.customBgPath.c_str() + slashPos + 1
				: g_CustomTheme.customBgPath.c_str();

			ImGui::SameLine();
			ImGui::TextWithColors(u8"{00FF00}%s", fileName);
		}

		if (changed)
		{
/*			g_CustomTheme.enabled = true; // Автоматически активируем чекбокс при правке*/
			ApplyCurrentTheme();
		}

		ImGui::EndChild();
	}
}

