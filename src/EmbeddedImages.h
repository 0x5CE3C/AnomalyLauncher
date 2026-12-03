#pragma once
#include <d3d9.h>

IDirect3DTexture9* LoadTextureFromMemory(IDirect3DDevice9* device, const unsigned char* image_data, size_t image_size);
bool GetTextureSizeD3D9(IDirect3DTexture9* tex, float& outWidth, float& outHeight);


//Textures funcs:

void RenderMo2HelpImage0(IDirect3DDevice9* device);
void RenderMo2HelpImage1(IDirect3DDevice9* device);
void RenderMo2HelpImage2(IDirect3DDevice9* device);