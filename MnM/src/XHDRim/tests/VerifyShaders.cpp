#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <cstdio>
#include <cstring>
#include "../MaterialMask.hpp"
using Microsoft::WRL::ComPtr;
struct State {ID3D11Device* device;int verified=0;int failed=0;};
BOOL CALLBACK verify(HMODULE module,LPCWSTR type,LPWSTR name,LONG_PTR parameter) {
    if(IS_INTRESOURCE(name)|| (wcsncmp(name,L"RIM_",4)&&wcsncmp(name,L"XR_COMPOSE",10)))return TRUE;
    auto& state=*reinterpret_cast<State*>(parameter);
    auto resource=FindResourceW(module,name,type);
    auto bytes=LockResource(LoadResource(module,resource));auto size=SizeofResource(module,resource);
    ComPtr<ID3D11PixelShader> shader;
    auto hr=state.device->CreatePixelShader(bytes,size,nullptr,&shader);
    ComPtr<ID3D11ShaderReflection> reflection;
    if(FAILED(hr)||FAILED(D3DReflect(bytes,size,IID_PPV_ARGS(&reflection)))) {++state.failed;return TRUE;}
    if(!wcsncmp(name,L"XR_COMPOSE",10)){
        D3D11_SHADER_INPUT_BIND_DESC light{};
        if(FAILED(reflection->GetResourceBindingDescByName("light",&light))||light.BindPoint!=124)++state.failed;
        else ++state.verified;return TRUE;
    }
    if(name[4]==L'X'){
        D3D11_SHADER_INPUT_BIND_DESC curve{},params{};
        if(FAILED(reflection->GetResourceBindingDescByName("rimCurve",&curve))||curve.BindPoint!=125||
           FAILED(reflection->GetResourceBindingDescByName("XHDRim",&params))||params.BindPoint!=12){++state.failed;return TRUE;}
    }
    D3D11_SHADER_INPUT_BIND_DESC texture{},oral{},sampler{};
    if(FAILED(reflection->GetResourceBindingDescByName("rim_mask_texture",&texture))||texture.BindPoint!=127
        ||FAILED(reflection->GetResourceBindingDescByName("rim_oral_texture",&oral))||oral.BindPoint!=126
        ||FAILED(reflection->GetResourceBindingDescByName("rim_mask_sampler",&sampler))||sampler.BindPoint!=15) ++state.failed;
    else ++state.verified;
    return TRUE;
}
int wmain(int argc,wchar_t** argv) {
    if(argc!=2)return 2;
    auto dll=LoadLibraryExW(argv[1],nullptr,LOAD_LIBRARY_AS_DATAFILE|LOAD_LIBRARY_AS_IMAGE_RESOURCE);if(!dll)return 3;
    ComPtr<ID3D11Device> device;
    if(FAILED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,nullptr,nullptr)))return 4;
    State state{device.Get()};EnumResourceNamesW(dll,MAKEINTRESOURCEW(10),verify,reinterpret_cast<LONG_PTR>(&state));FreeLibrary(dll);
    using namespace rim_light_mask;
    const char* faces[]={"face_CH_SKIN_SD001T5H0Z","face_ac_CH_SKIN_SD001T5H0Z","sp_faceit_CH_SKIN_SD001T5H0Z","sp_face_CH_SKIN_SD001T5H0Z1"};
    const char* mouths[]={"ft_oral_CH_ITEM_SD008Z","oral_CH_ITEM_SD008Z1","sp_oral_CH_SKIN_SD001T5H0Z","sporal_CH_SKIN_SD001T5H0Z"};
    const char* excluded[]={"face_blue_CH_ITEM_SD008Z","face_cheek04_CH_ITEM_SD008Z","face_tear01_CH_ITEM_SD008Z","hair_CH_SKIN_SD001T5H0Z"};
    for(auto name:faces)if(classify_material(name)!=MaskKind::Face)++state.failed;
    for(auto name:mouths)if(classify_material(name)!=MaskKind::Oral)++state.failed;
    for(auto name:excluded)if(classify_material(name)!=MaskKind::None)++state.failed;
    if(classify_material("eye_l_CH_EYEBALL_SD003Z")!=MaskKind::Eye)++state.failed;
    printf("GPU shader creation and reflection: verified=%d failures=%d; material selection checked.\n",state.verified,state.failed);
    return state.failed||state.verified!=72;
}

