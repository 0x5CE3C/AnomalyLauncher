#include "main.h"
#include "themeconfig.h"

///////// THEMES

// базовая тема лаунчера
void ImGuiMenuTheme_Default()
{
	ImGuiStyle& Style = ImGui::GetStyle();
	auto Color = Style.Colors;

	Style.WindowMinSize = ImVec2(762, 426);

	Style.WindowTitleAlign = ImVec2(0.50f, 0.50f);
	Style.FrameRounding = 0.0;
	Style.WindowPadding = ImVec2(2, 2);
	Style.WindowRounding = 0.5f;
	Style.ItemSpacing = ImVec2(1, 2);
	Style.ItemInnerSpacing = ImVec2(2, 0);
	//style.IndentSpacing = 25.0f;
	Style.ScrollbarSize = 15.0f;
	Style.ScrollbarRounding = 9.0f;
	Style.FramePadding = ImVec2(2, 1);

	//borders
	Style.WindowBorderSize = 3.3f;//0.3f
	Style.ChildBorderSize = 1.3f;
	Style.FrameBorderSize = 1.3f;
	Style.PopupBorderSize = 1.3f;
	Style.TabBorderSize = 1.3f;


	// Монохромные цвета
	Color[ImGuiCol_WindowBg] = ImColor(30, 30, 30, 200);
	Color[ImGuiCol_FrameBg] = ImColor(40, 40, 40, 128);
	Color[ImGuiCol_FrameBgActive] = ImColor(50, 50, 50, 255);
	Color[ImGuiCol_FrameBgHovered] = ImColor(50, 50, 50, 255);

	Color[ImGuiCol_Button] = ImColor(70, 70, 70, 255);
	Color[ImGuiCol_ButtonActive] = ImColor(100, 100, 100, 255);
	Color[ImGuiCol_ButtonHovered] = ImColor(90, 90, 90, 255);

	Color[ImGuiCol_Tab] = ImColor(80, 80, 80, 200);
	Color[ImGuiCol_TabActive] = ImColor(150, 150, 150, 200);
	Color[ImGuiCol_TabHovered] = ImColor(130, 130, 130, 200);

	Color[ImGuiCol_Border] = ImColor(100, 100, 100, 255);
	Color[ImGuiCol_Separator] = ImColor(100, 100, 100, 255);

	Color[ImGuiCol_ResizeGrip] = ImColor(80, 80, 80, 200);
	Color[ImGuiCol_ResizeGripActive] = ImColor(50, 50, 50, 255);
	Color[ImGuiCol_ResizeGripHovered] = ImColor(50, 50, 50, 255);

	Color[ImGuiCol_ChildBg] = ImColor(40, 40, 40, 64);

	Color[ImGuiCol_ScrollbarBg] = ImColor(50, 50, 50, 255);
	Color[ImGuiCol_ScrollbarGrab] = ImColor(70, 70, 70, 255);
	Color[ImGuiCol_ScrollbarGrabActive] = ImColor(90, 90, 90, 255);
	Color[ImGuiCol_ScrollbarGrabHovered] = ImColor(70, 70, 70, 255);

	Color[ImGuiCol_Header] = ImColor(40, 40, 40, 255);
	Color[ImGuiCol_HeaderActive] = ImColor(100, 100, 100, 255);
	Color[ImGuiCol_HeaderHovered] = ImColor(100, 100, 100, 255);
	Color[ImGuiCol_CheckMark] = ImColor(255, 255, 255, 255);
	Color[ImGuiCol_PlotHistogram] = ImColor(50, 50, 50, 255);
}


void ImGuiMenuTheme_GrayRed()
{
	ImGuiStyle& Style = ImGui::GetStyle();
	auto Color = Style.Colors;

	Style.WindowMinSize = ImVec2(762, 426);
	Style.WindowTitleAlign = ImVec2(0.50f, 0.50f);
	Style.FrameRounding = 0.0;
	Style.WindowPadding = ImVec2(2, 2);
	Style.WindowRounding = 0.5f;
	Style.ItemSpacing = ImVec2(1, 2);
	Style.ItemInnerSpacing = ImVec2(2, 0);
	Style.ScrollbarSize = 15.0f;
	Style.ScrollbarRounding = 9.0f;
	Style.FramePadding = ImVec2(2, 1);

	// Borders
	Style.WindowBorderSize = 3.3f;
	Style.ChildBorderSize = 1.3f;
	Style.FrameBorderSize = 1.3f;
	Style.PopupBorderSize = 1.3f;
	Style.TabBorderSize = 1.3f;

	// Цвета
	Color[ImGuiCol_WindowBg] = ImColor(40, 40, 40, 200);
	Color[ImGuiCol_FrameBg] = ImColor(60, 60, 60, 128);
	Color[ImGuiCol_FrameBgActive] = ImColor(80, 0, 0, 255);
	Color[ImGuiCol_FrameBgHovered] = ImColor(80, 0, 0, 255);

	Color[ImGuiCol_Button] = ImColor(90, 0, 0, 255);
	Color[ImGuiCol_ButtonActive] = ImColor(120, 0, 0, 255);
	Color[ImGuiCol_ButtonHovered] = ImColor(110, 0, 0, 255);

	Color[ImGuiCol_Tab] = ImColor(100, 0, 0, 200);
	Color[ImGuiCol_TabActive] = ImColor(140, 0, 0, 255);
	Color[ImGuiCol_TabHovered] = ImColor(120, 0, 0, 255);

	Color[ImGuiCol_Border] = ImColor(120, 0, 0, 255);
	Color[ImGuiCol_Separator] = ImColor(120, 0, 0, 255);

	Color[ImGuiCol_ResizeGrip] = ImColor(100, 0, 0, 200);
	Color[ImGuiCol_ResizeGripActive] = ImColor(80, 0, 0, 255);
	Color[ImGuiCol_ResizeGripHovered] = ImColor(80, 0, 0, 255);

	Color[ImGuiCol_ChildBg] = ImColor(60, 60, 60, 64);
	Color[ImGuiCol_ScrollbarBg] = ImColor(70, 70, 70, 255);
	Color[ImGuiCol_ScrollbarGrab] = ImColor(90, 0, 0, 255);
	Color[ImGuiCol_ScrollbarGrabActive] = ImColor(110, 0, 0, 255);
	Color[ImGuiCol_ScrollbarGrabHovered] = ImColor(90, 0, 0, 255);

	Color[ImGuiCol_Header] = ImColor(60, 60, 60, 255);
	Color[ImGuiCol_HeaderActive] = ImColor(60, 60, 60, 255);
	Color[ImGuiCol_HeaderHovered] = ImColor(60, 60, 60, 255);
	Color[ImGuiCol_CheckMark] = ImColor(255, 0, 0, 255);
	Color[ImGuiCol_PlotHistogram] = ImColor(80, 0, 0, 255);
}

void ImGuiMenuTheme_DarkAccent()
{
	ImGuiStyle& Style = ImGui::GetStyle();
	auto Color = Style.Colors;

	Style.WindowMinSize = ImVec2(762, 426);
	Style.WindowTitleAlign = ImVec2(0.50f, 0.50f);
	Style.FrameRounding = 0.0;
	Style.WindowPadding = ImVec2(2, 2);
	Style.WindowRounding = 0.5f;
	Style.ItemSpacing = ImVec2(1, 2);
	Style.ItemInnerSpacing = ImVec2(2, 0);
	Style.ScrollbarSize = 15.0f;
	Style.ScrollbarRounding = 9.0f;
	Style.FramePadding = ImVec2(2, 1);

	// Borders
	Style.WindowBorderSize = 3.3f;
	Style.ChildBorderSize = 1.3f;
	Style.FrameBorderSize = 1.3f;
	Style.PopupBorderSize = 1.3f;
	Style.TabBorderSize = 1.3f;

	// Цвета
	Color[ImGuiCol_WindowBg] = ImColor(25, 25, 25, 200);
	Color[ImGuiCol_FrameBg] = ImColor(45, 0, 0, 128);
	Color[ImGuiCol_FrameBgActive] = ImColor(70, 0, 0, 255);
	Color[ImGuiCol_FrameBgHovered] = ImColor(70, 0, 0, 255);

	Color[ImGuiCol_Button] = ImColor(80, 0, 0, 255);
	Color[ImGuiCol_ButtonActive] = ImColor(120, 0, 0, 255);
	Color[ImGuiCol_ButtonHovered] = ImColor(100, 0, 0, 255);

	Color[ImGuiCol_Tab] = ImColor(90, 0, 0, 200);
	Color[ImGuiCol_TabActive] = ImColor(140, 0, 0, 255);
	Color[ImGuiCol_TabHovered] = ImColor(120, 0, 0, 255);

	Color[ImGuiCol_Border] = ImColor(120, 0, 0, 255);
	Color[ImGuiCol_Separator] = ImColor(120, 0, 0, 255);

	Color[ImGuiCol_ResizeGrip] = ImColor(90, 0, 0, 200);
	Color[ImGuiCol_ResizeGripActive] = ImColor(70, 0, 0, 255);
	Color[ImGuiCol_ResizeGripHovered] = ImColor(70, 0, 0, 255);

	Color[ImGuiCol_ChildBg] = ImColor(150, 50, 50, 64);
	Color[ImGuiCol_ScrollbarBg] = ImColor(60, 60, 60, 255);
	Color[ImGuiCol_ScrollbarGrab] = ImColor(80, 0, 0, 255);
	Color[ImGuiCol_ScrollbarGrabActive] = ImColor(100, 0, 0, 255);
	Color[ImGuiCol_ScrollbarGrabHovered] = ImColor(80, 0, 0, 255);

	Color[ImGuiCol_Header] = ImColor(50, 0, 0, 255);
	Color[ImGuiCol_HeaderActive] = ImColor(50, 0, 0, 255);
	Color[ImGuiCol_HeaderHovered] = ImColor(50, 0, 0, 255);
	Color[ImGuiCol_CheckMark] = ImColor(255, 0, 0, 255);
	Color[ImGuiCol_PlotHistogram] = ImColor(90, 0, 0, 255);
}

void ImGuiMenuTheme_RedBlack()
{
	ImGuiStyle& Style = ImGui::GetStyle();
	auto Color = Style.Colors;

	Style.WindowMinSize = ImVec2(762, 426);
	Style.WindowTitleAlign = ImVec2(0.50f, 0.50f);
	Style.FrameRounding = 0.0;
	Style.WindowPadding = ImVec2(2, 2);
	Style.WindowRounding = 0.5f;
	Style.ItemSpacing = ImVec2(1, 2);
	Style.ItemInnerSpacing = ImVec2(2, 0);
	Style.ScrollbarSize = 15.0f;
	Style.ScrollbarRounding = 9.0f;
	Style.FramePadding = ImVec2(2, 1);

	// Borders
	Style.WindowBorderSize = 3.3f;
	Style.ChildBorderSize = 1.3f;
	Style.FrameBorderSize = 1.3f;
	Style.PopupBorderSize = 1.3f;
	Style.TabBorderSize = 1.3f;

	// Цвета
	Color[ImGuiCol_WindowBg] = ImColor(20, 20, 20, 200);
	Color[ImGuiCol_FrameBg] = ImColor(40, 0, 0, 128);
	Color[ImGuiCol_FrameBgActive] = ImColor(60, 0, 0, 255);
	Color[ImGuiCol_FrameBgHovered] = ImColor(60, 0, 0, 255);

	Color[ImGuiCol_Button] = ImColor(70, 0, 0, 255);
	Color[ImGuiCol_ButtonActive] = ImColor(100, 0, 0, 255);
	Color[ImGuiCol_ButtonHovered] = ImColor(90, 0, 0, 255);

	Color[ImGuiCol_Tab] = ImColor(80, 0, 0, 200);
	Color[ImGuiCol_TabActive] = ImColor(140, 0, 0, 255);
	Color[ImGuiCol_TabHovered] = ImColor(120, 0, 0, 255);

	Color[ImGuiCol_Border] = ImColor(100, 0, 0, 255);
	Color[ImGuiCol_Separator] = ImColor(100, 0, 0, 255);

	Color[ImGuiCol_ResizeGrip] = ImColor(80, 0, 0, 200);
	Color[ImGuiCol_ResizeGripActive] = ImColor(60, 0, 0, 255);
	Color[ImGuiCol_ResizeGripHovered] = ImColor(60, 0, 0, 255);

	Color[ImGuiCol_ChildBg] = ImColor(40, 0, 0, 64);
	Color[ImGuiCol_ScrollbarBg] = ImColor(50, 0, 0, 255);
	Color[ImGuiCol_ScrollbarGrab] = ImColor(70, 0, 0, 255);
	Color[ImGuiCol_ScrollbarGrabActive] = ImColor(90, 0, 0, 255);
	Color[ImGuiCol_ScrollbarGrabHovered] = ImColor(70, 0, 0, 255);

	Color[ImGuiCol_Header] = ImColor(40, 0, 0, 255);
	Color[ImGuiCol_HeaderActive] = ImColor(40, 0, 0, 255);
	Color[ImGuiCol_HeaderHovered] = ImColor(40, 0, 0, 255);
	Color[ImGuiCol_CheckMark] = ImColor(255, 0, 0, 255);
	Color[ImGuiCol_PlotHistogram] = ImColor(50, 0, 0, 255);
}

void ImGuiMenuTheme_Anomaly() {
	static float t = 0.0f;
	t += ImGui::GetIO().DeltaTime * 3.0f;

	float r = 0.4f + 0.1f * sin(t * 1.1f);
	float g = 0.1f + 0.05f * sin(t * 0.7f);
	float b = 0.1f + 0.05f * cos(t * 0.9f);
	float a = 190.0f / 255.0f; // Прозрачность: 190 из 255 ? ~0.745

	auto& style = ImGui::GetStyle();

	style.Colors[ImGuiCol_WindowBg] = ImVec4(r, g, b, a);
	style.Colors[ImGuiCol_FrameBg] = ImVec4(80 / 255.0f, 10 / 255.0f, 10 / 255.0f, 128 / 255.0f);
	style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(120 / 255.0f, 20 / 255.0f, 20 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_FrameBgActive] = ImVec4(100 / 255.0f, 15 / 255.0f, 15 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_Button] = ImVec4(140 / 255.0f, 20 / 255.0f, 20 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_ButtonHovered] = ImVec4(180 / 255.0f, 30 / 255.0f, 30 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_ButtonActive] = ImVec4(160 / 255.0f, 25 / 255.0f, 25 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_Header] = ImVec4(100 / 255.0f, 15 / 255.0f, 15 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_HeaderHovered] = ImVec4(120 / 255.0f, 20 / 255.0f, 20 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_HeaderActive] = ImVec4(100 / 255.0f, 15 / 255.0f, 15 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_Text] = ImVec4(255 / 255.0f, 220 / 255.0f, 220 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_Border] = ImVec4(150 / 255.0f, 30 / 255.0f, 30 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_Separator] = ImVec4(150 / 255.0f, 30 / 255.0f, 30 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_CheckMark] = ImVec4(255 / 255.0f, 100 / 255.0f, 100 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_ChildBg] = ImVec4(60 / 255.0f, 10 / 255.0f, 10 / 255.0f, 64 / 255.0f);
	style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(80 / 255.0f, 10 / 255.0f, 10 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(120 / 255.0f, 20 / 255.0f, 20 / 255.0f, 255 / 255.0f);

	style.Colors[ImGuiCol_Tab] = ImVec4(80 / 255.0f, 80 / 255.0f, 80 / 255.0f, 200 / 255.0f);
	style.Colors[ImGuiCol_TabActive] = ImVec4(140 / 255.0f, 20 / 255.0f, 20 / 255.0f, 255 / 255.0f);
	style.Colors[ImGuiCol_TabHovered] = ImVec4(120 / 255.0f, 20 / 255.0f, 20 / 255.0f, 255 / 255.0f);

	style.WindowRounding = 4.0f;
	style.FrameRounding = 2.0f;
	style.ScrollbarRounding = 7.0f;
}


// Fallout
void ImGuiMenuTheme_PDA() {
	static float scan = 0.0f;
	scan += ImGui::GetIO().DeltaTime * 10.0f;
	if (scan > 100.0f) scan = 0.0f;

	auto& style = ImGui::GetStyle();

	// Зелёно-чёрная палитра
	style.Colors[ImGuiCol_WindowBg] = ImColor(0, 40, 0, 220);
	style.Colors[ImGuiCol_FrameBg] = ImColor(0, 60, 0, 160);
	style.Colors[ImGuiCol_FrameBgHovered] = ImColor(0, 100, 0, 255);
	style.Colors[ImGuiCol_FrameBgActive] = ImColor(0, 80, 0, 255);

	style.Colors[ImGuiCol_Button] = ImColor(0, 70, 0, 255);
	style.Colors[ImGuiCol_ButtonHovered] = ImColor(0, 110, 0, 255);
	style.Colors[ImGuiCol_ButtonActive] = ImColor(0, 90, 0, 255);

	style.Colors[ImGuiCol_Text] = ImColor(0, 255, 0, 255);
	style.Colors[ImGuiCol_TextDisabled] = ImColor(0, 120, 0, 255);
	style.Colors[ImGuiCol_Border] = ImColor(0, 100, 0, 255);
	style.Colors[ImGuiCol_Separator] = ImColor(0, 80, 0, 255);
	style.Colors[ImGuiCol_CheckMark] = ImColor(0, 255, 0, 255);

	style.Colors[ImGuiCol_ChildBg] = ImColor(0, 30, 0, 64);
	style.Colors[ImGuiCol_ScrollbarBg] = ImColor(0, 50, 0, 255);
	style.Colors[ImGuiCol_ScrollbarGrab] = ImColor(0, 90, 0, 255);

	style.WindowRounding = 1.0f;
	style.FrameRounding = 1.0f;
	style.ScrollbarRounding = 0.0f;

	// Эффект сканирования (горизонтальная линия)
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(2, 2));
	if (ImGui::GetCurrentWindow()->DrawList->_CmdHeader.ClipRect.x == 0) {
		float y = fmodf(scan, ImGui::GetWindowHeight());
		ImGui::GetWindowDrawList()->AddLine(
			ImVec2(0, y),
			ImVec2(ImGui::GetWindowWidth(), y),
			ImGui::GetColorU32(ImVec4(0, 255, 0, 40)), 1.0f
		);
	}
	ImGui::PopStyleVar();
}

void ImGuiMenuTheme_Cyber() {
	static float t = 0.0f;
	t += ImGui::GetIO().DeltaTime * 2.0f;

	auto& style = ImGui::GetStyle();

	// Тёмно-синий с неоновым акцентом
	style.Colors[ImGuiCol_WindowBg] = ImColor(10, 10, 30, 210);
	style.Colors[ImGuiCol_FrameBg] = ImColor(30, 30, 60, 140);
	style.Colors[ImGuiCol_FrameBgHovered] = ImColor(60, 60, 120, 255);
	style.Colors[ImGuiCol_FrameBgActive] = ImColor(50, 50, 100, 255);

	style.Colors[ImGuiCol_Button] = ImColor(50, 50, 150, 255);
	style.Colors[ImGuiCol_ButtonHovered] = ImColor(80, 80, 200, 255);
	style.Colors[ImGuiCol_ButtonActive] = ImColor(100, 100, 255, 255);

	style.Colors[ImGuiCol_Text] = ImColor(100, 100, 255, 255);
	style.Colors[ImGuiCol_TextDisabled] = ImColor(50, 50, 100, 180);
	style.Colors[ImGuiCol_Border] = ImColor(80, 80, 180, 200);
	style.Colors[ImGuiCol_Separator] = ImColor(70, 70, 150, 200);
	style.Colors[ImGuiCol_CheckMark] = ImColor(120, 120, 255, 255);

	style.Colors[ImGuiCol_ChildBg] = ImColor(20, 20, 50, 64);
	style.Colors[ImGuiCol_ScrollbarBg] = ImColor(40, 40, 80, 255);
	style.Colors[ImGuiCol_ScrollbarGrab] = ImColor(60, 60, 140, 255);

	style.WindowRounding = 6.0f;
	style.FrameRounding = 4.0f;
	style.ScrollbarRounding = 6.0f;

	// Бегущие вертикальные линии — эффект "сети"
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(2, 2));
	for (int x = (int)fmodf(t * 20, 20); x < ImGui::GetWindowWidth(); x += 20) {
		ImGui::GetWindowDrawList()->AddLine(
			ImVec2(x, 0),
			ImVec2(x, ImGui::GetWindowHeight()),
			ImGui::GetColorU32(ImVec4(0.3f, 0.3f, 1.0f, 0.1f + 0.1f * sin(t + x * 0.1f))), 1.0f
		);
	}
	ImGui::PopStyleVar();
}



void ImGuiMenuTheme_Modern()
{
	// Fork of Modern style from ImThemes (адаптировано под сетку лаунчера)
	ImGuiStyle& style = ImGui::GetStyle();

	style.Alpha = 1.0f;
	style.DisabledAlpha = 0.3f;

	// Компактные отступы, чтобы не ломать шапку, вкладки и высоту списка
	style.WindowPadding = ImVec2(2.0f, 3.0f);
	style.FramePadding = ImVec2(2.0f, 1.5f);
	style.ItemSpacing = ImVec2(1.0f, 2.5f);
	style.ItemInnerSpacing = ImVec2(2.0f, 2.0f);
	style.CellPadding = ImVec2(4.0f, 2.0f);
	style.IndentSpacing = 10.7f;
	style.ColumnsMinSpacing = 6.0f;

	// Фирменные скругления и рамки Modern
	style.WindowRounding = 10.3f;
	style.WindowBorderSize = 1.0f;
	style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
	style.WindowMenuButtonPosition = ImGuiDir_Right;

	style.ChildRounding = 8.2f;
	style.ChildBorderSize = 1.0f;
	style.PopupRounding = 10.7f;
	style.PopupBorderSize = 1.0f;

	style.FrameRounding = 4.8f;
	style.FrameBorderSize = 0.0f;

	style.ScrollbarSize = 12.1f;
	style.ScrollbarRounding = 20.0f;
	style.GrabMinSize = 10.0f;
	style.GrabRounding = 4.6f;

	style.TabRounding = 4.0f;
	style.TabBorderSize = 0.0f;

	style.ColorButtonPosition = ImGuiDir_Right;
	style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
	style.SelectableTextAlign = ImVec2(0.0f, 0.0f);

	// Цвета Modern
	style.Colors[ImGuiCol_Text] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
	style.Colors[ImGuiCol_TextDisabled] = ImVec4(1.0f, 1.0f, 1.0f, 0.3991416f);
	style.Colors[ImGuiCol_WindowBg] = ImVec4(0.039215688f, 0.039215688f, 0.039215688f, 0.94f);
	style.Colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
	style.Colors[ImGuiCol_PopupBg] = ImVec4(0.050980393f, 0.050980393f, 0.050980393f, 0.94f);
	style.Colors[ImGuiCol_Border] = ImVec4(0.42745098f, 0.42745098f, 0.49803922f, 0.5f);
	style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
	style.Colors[ImGuiCol_FrameBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.42060083f);
	style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.14117648f, 0.14117648f, 0.14117648f, 0.4f);
	style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.23137255f, 0.23137255f, 0.23137255f, 0.86266094f);
	style.Colors[ImGuiCol_TitleBg] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
	style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.09411765f, 0.09411765f, 0.09411765f, 1.0f);
	style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.0f, 0.0f, 0.0f, 0.2918455f);
	style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.13725491f, 0.13725491f, 0.13725491f, 1.0f);
	style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.019607844f, 0.019607844f, 0.019607844f, 0.53f);
	style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.30980393f, 0.30980393f, 0.30980393f, 1.0f);
	style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.40784314f, 0.40784314f, 0.40784314f, 1.0f);
	style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.50980395f, 0.50980395f, 0.50980395f, 1.0f);
	style.Colors[ImGuiCol_CheckMark] = ImVec4(0.98039216f, 0.25882354f, 0.25882354f, 1.0f);
	style.Colors[ImGuiCol_SliderGrab] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
	style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.25882354f, 0.5882353f, 0.98039216f, 1.0f);
	style.Colors[ImGuiCol_Button] = ImVec4(0.0f, 0.0f, 0.0f, 0.5793991f);
	style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.09803922f, 0.09803922f, 0.09803922f, 1.0f);
	style.Colors[ImGuiCol_ButtonActive] = ImVec4(1.0f, 0.23137255f, 0.23137255f, 1.0f);
	style.Colors[ImGuiCol_Header] = ImVec4(0.0f, 0.0f, 0.0f, 0.4549356f);
	style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.18039216f, 0.18039216f, 0.18039216f, 0.8f);
	style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.9764706f, 0.25882354f, 0.25882354f, 1.0f);
	style.Colors[ImGuiCol_Separator] = ImVec4(0.0f, 0.0f, 0.0f, 0.5f);
	style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.09803922f, 0.4f, 0.7490196f, 0.78f);
	style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.09803922f, 0.4f, 0.7490196f, 1.0f);
	style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.2f);
	style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.67f);
	style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.25882354f, 0.5882353f, 0.9764706f, 0.95f);
	style.Colors[ImGuiCol_Tab] = ImVec4(0.105882354f, 0.105882354f, 0.105882354f, 1.0f);
	style.Colors[ImGuiCol_TabHovered] = ImVec4(1.0f, 0.3647059f, 0.6745098f, 0.8f);
	style.Colors[ImGuiCol_TabActive] = ImVec4(1.0f, 0.22352941f, 0.22352941f, 1.0f);
	style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.10980392f, 0.16862746f, 0.23921569f, 0.9724f);
	style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.13333334f, 0.25882354f, 0.42352942f, 1.0f);
	style.Colors[ImGuiCol_PlotLines] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
	style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.0f, 0.42745098f, 0.34901962f, 1.0f);
	style.Colors[ImGuiCol_PlotHistogram] = ImVec4(1.0f, 0.21568628f, 0.21568628f, 1.0f);
	style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.0f, 0.21568628f, 0.69803923f, 1.0f);
	style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(1.0f, 0.23529412f, 0.23529412f, 1.0f);
	style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(1.0f, 0.31764707f, 0.31764707f, 1.0f);
	style.Colors[ImGuiCol_TableBorderLight] = ImVec4(1.0f, 0.5647059f, 0.5647059f, 0.36909872f);
	style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.7254902f, 0.3372549f, 1.0f, 0.0f);
	style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.0f, 0.27450982f, 0.27450982f, 0.111588f);
	style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.9764706f, 0.25882354f, 0.25882354f, 1.0f);
	style.Colors[ImGuiCol_DragDropTarget] = ImVec4(1.0f, 1.0f, 0.0f, 0.9f);
	style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.0f, 0.0f, 0.0f, 0.64377683f);
	style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.0f, 1.0f, 1.0f, 0.46781117f);
	style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.73390555f);
	style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.7982833f);
}



void ImGuiMenuTheme_oldlauncher()
{
	ImGuiStyle& Style = ImGui::GetStyle();
	auto Color = Style.Colors;

	Style.WindowMinSize = ImVec2(200, 140);

	Style.WindowTitleAlign = ImVec2(0.50f, 0.50f);
	Style.FrameRounding = 0.0;
	Style.WindowPadding = ImVec2(2, 2);
	Style.WindowRounding = 0.5f;
	Style.ItemSpacing = ImVec2(1, 2);
	Style.ItemInnerSpacing = ImVec2(2, 0);
	//style.IndentSpacing = 25.0f;
	Style.ScrollbarSize = 15.0f;
	Style.ScrollbarRounding = 9.0f;
	Style.FramePadding = ImVec2(2, 1);

	//borders
	Style.WindowBorderSize = 0.3f;
	Style.ChildBorderSize = 0.3f;
	Style.FrameBorderSize = 0.3f;
	Style.PopupBorderSize = 0.3f;
	Style.TabBorderSize = 0.3f;


	Color[ImGuiCol_WindowBg] = ImColor(20, 20, 30, 200);

	Color[ImGuiCol_FrameBg] = ImColor(24, 24, 24, 128);
	Color[ImGuiCol_FrameBgActive] = ImColor(24, 24, 24, 255);
	Color[ImGuiCol_FrameBgHovered] = ImColor(24, 24, 24, 255);

	Color[ImGuiCol_Button] = ImColor(0, 0, 150, 255);
	Color[ImGuiCol_ButtonActive] = ImColor(150, 150, 150, 255);
	Color[ImGuiCol_ButtonHovered] = ImColor(0, 150, 150, 255);

	Color[ImGuiCol_Tab] = ImColor(150, 0, 0, 200);

	Color[ImGuiCol_Border] = ImColor(95, 95, 95, 255);
	Color[ImGuiCol_Separator] = ImColor(95, 95, 95, 255);

	Color[ImGuiCol_ResizeGrip] = ImColor(95, 0, 0, 200);
	Color[ImGuiCol_ResizeGripActive] = ImColor(30, 30, 30, 255);
	Color[ImGuiCol_ResizeGripHovered] = ImColor(30, 30, 30, 255);

	Color[ImGuiCol_ChildBg] = ImColor(26, 26, 26, 64);

	Color[ImGuiCol_ScrollbarBg] = ImColor(34, 34, 34, 255);
	Color[ImGuiCol_ScrollbarGrab] = ImColor(64, 64, 64, 255);
	Color[ImGuiCol_ScrollbarGrabActive] = ImColor(94, 94, 94, 255);
	Color[ImGuiCol_ScrollbarGrabHovered] = ImColor(64, 64, 64, 255);

	Color[ImGuiCol_Header] = ImColor(39, 39, 39, 255);
	Color[ImGuiCol_HeaderActive] = ImColor(39, 39, 39, 255);
	Color[ImGuiCol_HeaderHovered] = ImColor(39, 39, 39, 255);
	Color[ImGuiCol_CheckMark] = ImColor(255, 255, 255, 255);
	Color[ImGuiCol_PlotHistogram] = ImColor(0, 64, 64, 255);
}


void ImGuiMenuTheme_Custom()
{
	ImGuiStyle& style = ImGui::GetStyle();
	auto& c = style.Colors;

	// Точные отступы под сетку лаунчера (все 11 вкладок и 10 тем без обрезки)
	style.WindowPadding = ImVec2(2.0f, 2.0f);
	style.FramePadding = ImVec2(2.0f, 1.5f);
	style.ItemSpacing = ImVec2(1.5f, 2.0f);
	style.ItemInnerSpacing = ImVec2(2.0f, 1.5f);

	// Настраиваемые пользователем форма и рамки
	style.WindowRounding = g_CustomTheme.windowRounding;
	style.ChildRounding = ImMax(0.0f, g_CustomTheme.windowRounding * 0.7f);
	style.PopupRounding = ImMax(0.0f, g_CustomTheme.windowRounding * 0.7f);
	style.FrameRounding = g_CustomTheme.frameRounding;
	style.GrabRounding = g_CustomTheme.frameRounding;
	style.TabRounding = g_CustomTheme.frameRounding;
	style.ScrollbarRounding = 9.0f;

	style.WindowBorderSize = g_CustomTheme.borderSize;
	style.ChildBorderSize = 1.0f;
	style.FrameBorderSize = 1.0f;
	style.TabBorderSize = 0.0f;

	// Цвета
	ImVec4 textCol = ImVec4(g_CustomTheme.colText[0], g_CustomTheme.colText[1], g_CustomTheme.colText[2], 1.0f);
	ImVec4 bgCol = ImVec4(g_CustomTheme.colBg[0], g_CustomTheme.colBg[1], g_CustomTheme.colBg[2], g_CustomTheme.windowAlpha);
	ImVec4 btnCol = ImVec4(g_CustomTheme.colButton[0], g_CustomTheme.colButton[1], g_CustomTheme.colButton[2], g_CustomTheme.colButton[3]);
	ImVec4 accentCol = ImVec4(g_CustomTheme.colAccent[0], g_CustomTheme.colAccent[1], g_CustomTheme.colAccent[2], 1.0f);
	ImVec4 borderCol = ImVec4(g_CustomTheme.colBorder[0], g_CustomTheme.colBorder[1], g_CustomTheme.colBorder[2], g_CustomTheme.colBorder[3]);

	c[ImGuiCol_Text] = textCol;
	c[ImGuiCol_TextDisabled] = ImVec4(textCol.x * 0.55f, textCol.y * 0.55f, textCol.z * 0.55f, 1.0f);
	c[ImGuiCol_WindowBg] = bgCol;
	c[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.25f);
	c[ImGuiCol_PopupBg] = ImVec4(bgCol.x, bgCol.y, bgCol.z, 0.96f);
	c[ImGuiCol_Border] = borderCol;
	c[ImGuiCol_Separator] = borderCol;

	c[ImGuiCol_FrameBg] = ImVec4(btnCol.x * 0.6f, btnCol.y * 0.6f, btnCol.z * 0.6f, 0.65f);
	c[ImGuiCol_FrameBgHovered] = ImVec4(btnCol.x * 0.85f, btnCol.y * 0.85f, btnCol.z * 0.85f, 0.85f);
	c[ImGuiCol_FrameBgActive] = accentCol;

	c[ImGuiCol_Button] = btnCol;
	c[ImGuiCol_ButtonHovered] = ImVec4(ImMin(1.0f, btnCol.x + 0.12f), ImMin(1.0f, btnCol.y + 0.12f), ImMin(1.0f, btnCol.z + 0.12f), btnCol.w);
	c[ImGuiCol_ButtonActive] = accentCol;

	c[ImGuiCol_Tab] = ImVec4(btnCol.x * 0.7f, btnCol.y * 0.7f, btnCol.z * 0.7f, 0.9f);
	c[ImGuiCol_TabHovered] = ImVec4(accentCol.x, accentCol.y, accentCol.z, 0.75f);
	c[ImGuiCol_TabActive] = accentCol;

	c[ImGuiCol_CheckMark] = accentCol;
	c[ImGuiCol_SliderGrab] = accentCol;
	c[ImGuiCol_SliderGrabActive] = ImVec4(ImMin(1.0f, accentCol.x + 0.15f), ImMin(1.0f, accentCol.y + 0.15f), ImMin(1.0f, accentCol.z + 0.15f), 1.0f);

	c[ImGuiCol_Header] = ImVec4(btnCol.x, btnCol.y, btnCol.z, 0.6f);
	c[ImGuiCol_HeaderHovered] = ImVec4(accentCol.x, accentCol.y, accentCol.z, 0.65f);
	c[ImGuiCol_HeaderActive] = accentCol;

	c[ImGuiCol_ScrollbarBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.5f);
	c[ImGuiCol_ScrollbarGrab] = btnCol;
	c[ImGuiCol_ScrollbarGrabHovered] = accentCol;
	c[ImGuiCol_ScrollbarGrabActive] = accentCol;
}