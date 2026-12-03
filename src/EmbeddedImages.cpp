#include "main.h"
#include "EmbeddedImages.h"
#include <d3dx9tex.h>
#include <algorithm>

//текстуры
#include "MO2_helper_image_0.h"// MO2 fix step 1
#include "MO2_helper_image_1.h"// step 2
#include "MO2_helper_image_2.h"// step 3


IDirect3DTexture9* LoadTextureFromMemory(IDirect3DDevice9* device, const unsigned char* image_data, size_t image_size)
{
    IDirect3DTexture9* texture = nullptr;
    D3DXIMAGE_INFO info;

    HRESULT hr = D3DXCreateTextureFromFileInMemoryEx(
        device, image_data, image_size,
        D3DX_DEFAULT_NONPOW2, D3DX_DEFAULT_NONPOW2, 1,
        0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED,
        D3DX_DEFAULT, D3DX_DEFAULT, 0,
        &info, NULL, &texture
    );

    return SUCCEEDED(hr) ? texture : nullptr;
}

//AI fix
void RenderMo2HelpImage0(IDirect3DDevice9* device)
{
    static IDirect3DTexture9* mo2HelpTex = LoadTextureFromMemory(device, mo2_helper_image_0, sizeof(mo2_helper_image_0));
    if (!mo2HelpTex) {
        ImGui::SetWindowSize(ImVec2(300.0f, 80.0f));
        ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), u8"Ошибка загрузки изображения!");
        return;
    }

    float texW = 0.0f, texH = 0.0f;
    if (GetTextureSizeD3D9(mo2HelpTex, texW, texH) && texW > 0.0f && texH > 0.0f)
    {
        float titleH = ImGui::GetFrameHeight();
        // Жестко привязываем размер текущего модального окна к размеру картинки 1:1 (+ высота шапки)
        ImGui::SetWindowSize(ImVec2(texW, texH + titleH));
        ImGui::Image((ImTextureID)mo2HelpTex, ImVec2(texW, texH));
    }
}


void RenderMo2HelpImage1(IDirect3DDevice9* device)
{
    static IDirect3DTexture9* mo2HelpTex = LoadTextureFromMemory(device, mo2_help_image_1, sizeof(mo2_help_image_1));
    if (!mo2HelpTex) {
        ImGui::SetWindowSize(ImVec2(300.0f, 80.0f));
        ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), u8"Ошибка загрузки изображения!");
        return;
    }

    float texW = 0.0f, texH = 0.0f;
    if (GetTextureSizeD3D9(mo2HelpTex, texW, texH) && texW > 0.0f && texH > 0.0f)
    {
        float titleH = ImGui::GetFrameHeight();
        // Жестко привязываем размер текущего модального окна к размеру картинки 1:1 (+ высота шапки)
        ImGui::SetWindowSize(ImVec2(texW, texH + titleH));
        ImGui::Image((ImTextureID)mo2HelpTex, ImVec2(texW, texH));
    }
}


void RenderMo2HelpImage2(IDirect3DDevice9* device)
{
    static IDirect3DTexture9* mo2HelpTex = LoadTextureFromMemory(device, mo2_help_image_2, sizeof(mo2_help_image_2));
    if (!mo2HelpTex) {
        ImGui::SetWindowSize(ImVec2(300.0f, 80.0f));
        ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), u8"Ошибка загрузки изображения!");
        return;
    }

    float texW = 0.0f, texH = 0.0f;
    if (GetTextureSizeD3D9(mo2HelpTex, texW, texH) && texW > 0.0f && texH > 0.0f)
    {
        float titleH = ImGui::GetFrameHeight();
        // Жестко привязываем размер текущего модального окна к размеру картинки 1:1 (+ высота шапки)
        ImGui::SetWindowSize(ImVec2(texW, texH + titleH));
        ImGui::Image((ImTextureID)mo2HelpTex, ImVec2(texW, texH));
    }
}



//Рендер popup - пример
/*if (ImGui::TreeNode(u8"МО2_фикс1"))
	{
		ImFuncs::FastDescr(u8"Используйте когда у вас уже был установлен Mod Organizer 2 для другой игры или сборки");

		ImGui::Text(u8"Шаг 1:"); ImGui::SameLine();
		if (pMenu->AddCompactButton(u8"Смотреть скриншот"))
			ImGui::OpenPopup(u8"Пример настройки портативного MO2");

		ImVec2 center(
			ImGui::GetWindowPos().x,
			ImGui::GetWindowPos().y
		);
		ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

		bool open = true;
		ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar;
		if (ImGui::BeginPopupModal(u8"Пример настройки портативного MO2", &open, flags))
		{
			RenderMo2HelpImage1(gui::device);
			ImGui::EndPopup();
		}

		ImGui::PopStyleVar();

		ImGui::TreePop();
		ImGui::Spacing();
	}	*/