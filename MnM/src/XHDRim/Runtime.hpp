#pragma once
#include <windows.h>
#include <cstdint>
#include <d3d11.h>
namespace mnm_rim {
using CreatePSFn=HRESULT(STDMETHODCALLTYPE*)(ID3D11Device*,const void*,SIZE_T,ID3D11ClassLinkage*,ID3D11PixelShader**);
void initialize(HMODULE);
void update_pv(void*);
void ending(std::uintptr_t);
void release_lights(std::uintptr_t);
void loaded(std::uintptr_t);
void material(void*,const void*);
void observe_shader(ID3D11Device*,const void*,SIZE_T,ID3D11PixelShader*,CreatePSFn);
void gpu_initialize(ID3D11Device*);
void frame();
}
