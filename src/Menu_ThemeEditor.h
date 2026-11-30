#pragma once

void InitializeThemeEditor();
void ApplyCurrentTheme();
void SetThemeWithAnimation(int themeId);

void RenderThemeAndFontMenu();
extern float themeFade;
extern bool isFading;
extern int pendingTheme;

// themes
void ImGuiMenuTheme_GrayRed();
void ImGuiMenuTheme_DarkAccent();
void ImGuiMenuTheme_RedBlack();
void ImGuiMenuTheme_Anomaly();
void ImGuiMenuTheme_PDA();
void ImGuiMenuTheme_Cyber();
void ImGuiMenuTheme_Default();
void ImGuiMenuTheme_Modern();
void ImGuiMenuTheme_oldlauncher();
void ImGuiMenuTheme_Custom();
