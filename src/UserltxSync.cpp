#include "main.h"

// Глобальные или внутри класса/структуры sn->set:
std::vector<std::string> g_vidModesUserLtx; // Формат для user.ltx: "1920x1080"
std::vector<std::string> g_vidModesUi;      // Формат для меню:     "1920 x 1080"


// Массив поддерживаемых разрешений (индексы совпадают с ImGui::Combo)
const char* available_resolutions[] = {
    "1280x720",
    "1366x768",
    "1600x900",
    "1920x1080",
    "2560x1080",
    "2560x1440",
    "3440x1440",
    "3840x2160"
};
const int resolutions_count = sizeof(available_resolutions) / sizeof(available_resolutions[0]);

// Массив режимов окна для user.ltx
const char* available_screen_modes[] = {
    "fullscreen",
    "borderless",
    "windowed"
};

void UpdateSettingsInUserLtx()
{
    std::string path = GetExePath() + "\\appdata\\user.ltx";
    std::ifstream fileIn(path);

    if (!fileIn.is_open()) {
        RestoreUserltx();
        fileIn.open(path);
        if (!fileIn.is_open()) return;
    }

    // 1. Формируем строку рендера
    std::string newRenderer = "renderer renderer_r1";
    switch (sn->set.render_type)
    {
    case 0: newRenderer = "renderer renderer_r1"; break;
    case 1:
        if (sn->set.dx9_render_mode == 0)      newRenderer = "renderer renderer_r2a";
        else if (sn->set.dx9_render_mode == 1) newRenderer = "renderer renderer_r2";
        else                                   newRenderer = "renderer renderer_r2.5";
        break;
    case 2: newRenderer = "renderer renderer_r3"; break;
    case 3: newRenderer = "renderer renderer_r4"; break;
    }

    // 2. Формируем строку разрешения
    int resIdx = sn->set.display_resolutions_type;
    if (resIdx < 0 || resIdx >= (int)g_vidModesUserLtx.size()) {
        resIdx = (int)g_vidModesUserLtx.size() - 1; // Максимальное доступное разрешение
    }
    std::string newVidMode = "vid_mode " + g_vidModesUserLtx[resIdx];

    // 3. Формируем строку режима окна
    int modeIdx = sn->set.screen_mode_type;
    if (modeIdx < 0 || modeIdx > 2) modeIdx = 0;
    std::string newScreenMode = std::string("rs_screenmode ") + available_screen_modes[modeIdx];

    std::vector<std::string> lines;
    std::string line;
    bool foundRenderer = false;
    bool foundVidMode = false;
    bool foundScreenMode = false;

    while (std::getline(fileIn, line))
    {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        if (line.rfind("renderer ", 0) == 0) {
            lines.push_back(newRenderer);
            foundRenderer = true;
        }
        else if (line.rfind("vid_mode ", 0) == 0) {
            lines.push_back(newVidMode);
            foundVidMode = true;
        }
        else if (line.rfind("rs_screenmode ", 0) == 0) {
            lines.push_back(newScreenMode);
            foundScreenMode = true;
        }
        else {
            lines.push_back(line);
        }
    }
    fileIn.close();

    // Если каких-то строк не было в файле — дописываем в конец
    if (!foundRenderer)   lines.push_back(newRenderer);
    if (!foundVidMode)    lines.push_back(newVidMode);
    if (!foundScreenMode) lines.push_back(newScreenMode);

    std::ofstream fileOut(path, std::ios::binary | std::ios::trunc);
    if (fileOut.is_open())
    {
        for (const auto& l : lines) {
            fileOut << l << "\n";
        }
        fileOut.close();
    }
}

void SyncSettingsFromUserLtx()
{
    std::string path = GetExePath() + "\\appdata\\user.ltx";
    std::ifstream fileIn(path);
    if (!fileIn.is_open()) return;

    std::string line;
    while (std::getline(fileIn, line))
    {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // Чтение рендера
        if (line.rfind("renderer ", 0) == 0)
        {
            std::string val = line.substr(9);
            if (val == "renderer_r1") { sn->set.render_type = 0; }
            else if (val == "renderer_r2a") { sn->set.render_type = 1; sn->set.dx9_render_mode = 0; }
            else if (val == "renderer_r2") { sn->set.render_type = 1; sn->set.dx9_render_mode = 1; }
            else if (val == "renderer_r2.5") { sn->set.render_type = 1; sn->set.dx9_render_mode = 2; }
            else if (val == "renderer_r3") { sn->set.render_type = 2; }
            else if (val == "renderer_r4") { sn->set.render_type = 3; }
        }
        // Чтение разрешения
        else if (line.rfind("vid_mode ", 0) == 0)
        {
            std::string val = line.substr(9);
            auto it = std::find(g_vidModesUserLtx.begin(), g_vidModesUserLtx.end(), val);
            if (it != g_vidModesUserLtx.end())
            {
                sn->set.display_resolutions_type = (int)std::distance(g_vidModesUserLtx.begin(), it);
            }
        }
        // Чтение режима окна
        else if (line.rfind("rs_screenmode ", 0) == 0)
        {
            std::string val = line.substr(14);
            if (val == "fullscreen")      sn->set.screen_mode_type = 0;
            else if (val == "borderless") sn->set.screen_mode_type = 1;
            else if (val == "windowed")   sn->set.screen_mode_type = 2;
        }
    }
    fileIn.close();
}

// Вспомогательная функция для определения подписи соотношения сторон, как в X-Ray
std::string GetAspectRatioLabel(DWORD w, DWORD h)
{
    if (h == 0) return "";

    // Используем целочисленное сравнение (w * 9 == h * 16), чтобы избежать погрешностей float
    if (w * 3 == h * 4)   return " (4:3)";
    if (w * 9 == h * 16)  return " (16:9)";
    if (w * 10 == h * 16) return " (16:10)";
    if (w * 9 == h * 21)  return " (21:9)";
    if (w * 4 == h * 5)   return " (5:4)";

    // Поправка для 1360x768 и 1366x768 (в игре они подписаны как 16:9)
    if ((w == 1360 || w == 1366) && h == 768) return " (16:9)";

    // Поправка для 3440x1440 (21:9)
    if (w == 3440 && h == 1440) return " (21:9)";

    // Для остальных нестандартных (например, 1280x768) возвращаем пустую строку, как на скриншоте
    return "";
}


void InitDisplayVidModes()
{
    g_vidModesUserLtx.clear();
    g_vidModesUi.clear();

    DEVMODEA dm = { 0 };
    dm.dmSize = sizeof(dm);

    std::vector<std::pair<DWORD, DWORD>> uniqueRes;

    for (int iModeNum = 0; EnumDisplaySettingsA(NULL, iModeNum, &dm) != 0; iModeNum++)
    {
        if (dm.dmPelsWidth < 800 || dm.dmPelsHeight < 600)
            continue;

        std::pair<DWORD, DWORD> res = { dm.dmPelsWidth, dm.dmPelsHeight };
        if (std::find(uniqueRes.begin(), uniqueRes.end(), res) == uniqueRes.end())
        {
            uniqueRes.push_back(res);
        }
    }

    // Не сортируем uniqueRes — оставляем порядок драйвера, чтобы список совпадал с меню игры

    for (const auto& r : uniqueRes)
    {
        std::string base = std::to_string(r.first) + "x" + std::to_string(r.second);
        std::string uiLabel = std::to_string(r.first) + " x " + std::to_string(r.second) + GetAspectRatioLabel(r.first, r.second);

        g_vidModesUserLtx.push_back(base);
        g_vidModesUi.push_back(uiLabel);
    }

    if (g_vidModesUserLtx.empty())
    {
        g_vidModesUserLtx.push_back("1920x1080");
        g_vidModesUi.push_back("1920 x 1080 (16:9)");
    }
}