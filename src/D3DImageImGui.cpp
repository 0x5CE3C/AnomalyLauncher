#include "main.h"
#include "themeconfig.h"
#include <d3dx9tex.h>
#include "EmbeddedImages.h"
#include "bender_image.h"

//Old version
/*IDirect3DTexture9* LoadTextureFromMemory(IDirect3DDevice9* device, const unsigned char* image_data, size_t image_size)
{
    IDirect3DTexture9* texture = nullptr;
    D3DXIMAGE_INFO info;

    HRESULT hr = D3DXCreateTextureFromFileInMemoryEx(
        device, image_data, image_size,
        D3DX_DEFAULT, D3DX_DEFAULT, D3DX_DEFAULT,
        0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED,
        D3DX_DEFAULT, D3DX_DEFAULT, 0,
        &info, NULL, &texture
    );

    if (FAILED(hr)) { return nullptr; }
    return texture;
}*/

static IDirect3DTexture9* LoadTextureFromFileUtf8(IDirect3DDevice9* device, const std::string& utf8Path)
{
    if (utf8Path.empty())
        return nullptr;

    int wLen = MultiByteToWideChar(CP_UTF8, 0, utf8Path.c_str(), -1, nullptr, 0);
    if (wLen <= 0)
        return nullptr;

    std::wstring wPath(wLen - 1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8Path.c_str(), -1, &(*wPath.begin()), wLen);

    FILE* f = nullptr;
    if (_wfopen_s(&f, wPath.c_str(), L"rb") != 0 || !f)
        return nullptr;

    fseek(f, 0, SEEK_END);
    long fileSize = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (fileSize <= 0)
    {
        fclose(f);
        return nullptr;
    }

    std::vector<unsigned char> buffer(fileSize);
    fread(buffer.data(), 1, fileSize, f);
    fclose(f);

    return LoadTextureFromMemory(device, buffer.data(), (UINT)buffer.size());
}

static bool background_initialize = true;

bool GetTextureSizeD3D9(IDirect3DTexture9* tex, float& outWidth, float& outHeight)
{
    if (!tex) return false;
    D3DSURFACE_DESC desc;
    if (SUCCEEDED(tex->GetLevelDesc(0, &desc)))
    {
        outWidth = static_cast<float>(desc.Width);
        outHeight = static_cast<float>(desc.Height);
        return (outWidth > 0.0f && outHeight > 0.0f);
    }
    return false;
}

void RenderImage(IDirect3DDevice9* device)
{
    static IDirect3DTexture9* defaultTexture = LoadTextureFromMemory(device, bender, sizeof(bender));
    static IDirect3DTexture9* customTexture = nullptr;

    if (background_initialize)
    {
        background_initialize = false;
    }

    // Горячая перезагрузка пользовательской текстуры при выборе файла или загрузке CustomTheme.ini
    if (g_ReloadBgTexture)
    {
        if (customTexture)
        {
            customTexture->Release();
            customTexture = nullptr;
        }

        if (!g_CustomTheme.customBgPath.empty())
        {
            customTexture = LoadTextureFromFileUtf8(device, g_CustomTheme.customBgPath);
            if (!customTexture)
                sn->con.AddLog("{FF0000}[Фон]: Не удалось загрузить изображение, возврат к стандартному.");
        }
        g_ReloadBgTexture = false;
    }

    IDirect3DTexture9* activeTexture = customTexture ? customTexture : defaultTexture;
    if (!activeTexture)
    {
        sn->con.AddLog("background loading: initialize error memory data");
        return;
    }

    // 1. Заполняем всё окно целиком от края до края
    ImVec2 pMin = ImGui::GetWindowPos();
    ImVec2 winSize = ImGui::GetWindowSize();
    ImVec2 pMax = ImVec2(pMin.x + winSize.x, pMin.y + winSize.y);

    float targetW = winSize.x;
    float targetH = winSize.y;
    if (targetW <= 0.0f || targetH <= 0.0f)
        return;

    // 2. Расчёт UV-координат в режиме Cover
    ImVec2 uvMin(0.0f, 0.0f);
    ImVec2 uvMax(1.0f, 1.0f);

    float texW = 0.0f, texH = 0.0f;
    if (GetTextureSizeD3D9(activeTexture, texW, texH))
    {
        float winAspect = targetW / targetH;
        float texAspect = texW / texH;

        if (texAspect > winAspect)
        {
            float scale = winAspect / texAspect;
            uvMin.x = (1.0f - scale) * 0.5f;
            uvMax.x = 1.0f - uvMin.x;
        }
        else if (texAspect < winAspect)
        {
            float scale = texAspect / winAspect;
            uvMin.y = (1.0f - scale) * 0.5f;
            uvMax.y = 1.0f - uvMin.y;
        }
    }

    // 3. Отрисовка с яркость и альфой из текущей темы
    int bgAlpha = (int)(ImGui::GetStyle().Colors[ImGuiCol_WindowBg].w * 255.0f);
    int bright = (int)(g_CustomTheme.bgBrightness * 255.0f);
    ImU32 color = IM_COL32(bright, bright, bright, bgAlpha);
    float rounding = ImGui::GetStyle().WindowRounding;

    ImGui::GetWindowDrawList()->AddImageRounded(
        (void*)activeTexture,
        pMin,
        pMax,
        uvMin,
        uvMax,
        color,
        rounding
    );
}
