#include "../FogPvSession.hpp"
#include "Runtime.hpp"
#include <atomic>
#include <filesystem>
#include <fstream>
#include <unordered_set>
#include <charconv>
#include <d3d11.h>
#include <wincodec.h>
#include <detours.h>
#include <wrl/client.h>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <unordered_map>
#include <vector>
#include "MaterialMask.hpp"
#include "Settings.hpp"

using Microsoft::WRL::ComPtr;
using rim_light_mask::MaskKind;
namespace mnm_rim {
HMODULE module;
bool native_ready=false;
const unsigned char* lightExe=nullptr;
std::mutex mutex;
std::unordered_set<int> songs;
std::atomic<bool> active{false},ticked{false};
void readDb(std::istream& db);
void loadSongs(){
    wchar_t path[32768]{};
    if(!GetModuleFileNameW(module,path,32768))return;
    auto root=std::filesystem::path(path).parent_path();
    wchar_t game[MAX_PATH]{};
    if(GetModuleFileNameW(nullptr,game,MAX_PATH)<MAX_PATH)
        xr::devRoot=std::filesystem::path(game).parent_path()/L"dev_ram"/L"light_param";
    xr::folder=root/L"rom"/L"light_param";
    std::ifstream db(root/L"rom"/L"mod_pv_db.txt");
    readDb(db);
}
void readDb(std::istream& db){
    for(std::string line;std::getline(db,line);){
        std::string_view v(line);
        if(v.starts_with("\xef\xbb\xbf"))v.remove_prefix(3);
        if(!v.starts_with("pv_"))continue;
        int id=0;
        auto end=v.data()+v.size();
        auto result=std::from_chars(v.data()+3,end,id);
        if(result.ec==std::errc{} && id>0 && std::string_view(result.ptr,end-result.ptr).starts_with(".song_name="))songs.insert(id);
    }
}
// Native callbacks run on the PV thread. Presentation can outlive the DSC.
std::uintptr_t lightOwner=0;
int heldSong=-1;
std::atomic<bool> holding{false};
bool finishSeen=false;
void release_lights(std::uintptr_t owner){
 if(!owner||owner!=lightOwner)return;
 active=false;holding=false;finishSeen=false;lightOwner=0;heldSong=-1;
 xr::selectPv(-1,-1,{});
}
void loaded(std::uintptr_t owner){
 if(holding&&owner==lightOwner)release_lights(owner);
}
void ending(std::uintptr_t owner){
 if(owner&&owner==lightOwner&&heldSong>0){
  holding=true;active=true;
 }
}
void update_pv(void* game){
 if(!native_ready)return;
 auto b=static_cast<unsigned char*>(game);
 auto owner=reinterpret_cast<std::uintptr_t>(game);
 int id=b?*reinterpret_cast<int*>(b+16):-1;
 ticked=true;
 if(b&&owner==lightOwner&&b[0x2d17d]){
  ending(owner);finishSeen=true;
 }
 if(holding&&owner==lightOwner){
  // A retry may restart without unloading the stage.
  if(id==heldSong&&finishSeen&&*b&&!b[0x2d17d]&&b[0xc8+8])release_lights(owner);
  else if(!*b||id<=0||id==heldSong)return;
 }
 if(holding)release_lights(lightOwner);
 active=b&&*b&&!b[0x2d17d]&&songs.contains(id);
 lightOwner=active?owner:0;heldSong=active?id:-1;
 finishSeen=false;
 // Retain mask scope, but never arm light 8 for the dedicated fog pair.
 xr::followLight(fog_depth_height_fix::fog_pv_allowed(heldSong)?-1:heldSong,lightExe);
}
using ParameterFn=void(__fastcall*)(void*,const void*,const float*,const void*,float);
ParameterFn parameter_original;
std::unordered_map<void*,MaskKind> context_materials;
struct ShaderPair {ComPtr<ID3D11PixelShader> original,alternate,extended;bool eye=false,single=false;};
std::unordered_map<ID3D11PixelShader*,ComPtr<ID3D11PixelShader>> copies,fadePasses,tonePasses,foreground;
std::unordered_map<ID3D11PixelShader*,ShaderPair> shaders;
ComPtr<ID3D11Device> render_device;
ComPtr<ID3D11ShaderResourceView> face_mask,oral_mask,black;
ComPtr<ID3D11SamplerState> mask_sampler;
bool resources_ready=false;


unsigned long long hash_bytes(const void* data,SIZE_T size) {
    unsigned long long h=0xcbf29ce484222325;
    auto* b=static_cast<const unsigned char*>(data);
    for(SIZE_T i=0;i<size;++i) h=(h^b[i])*0x100000001b3;
    return h;
}
void material(void* ctx,const void* material) {
    // CHARA(F) masking follows song scope even when light 8 is OFF.
    if(!active)return;
    MaskKind material_kind=MaskKind::None;
    if(material) {
        // MM+ obj_material_data is 0x4B0 bytes; name at 0x430.
        // MMPlusModsShared/object.hpp and native uniform reads +4/+0x10 agree.
        auto* name=static_cast<const char*>(material)+0x430;
        const auto length=strnlen_s(name,64);
        if(length<64) {
            material_kind=rim_light_mask::classify_material({name,length});

        }
    }
    {std::lock_guard lock(mutex);context_materials[ctx]=material_kind;}

}
void __fastcall parameter_hook(void* ctx,const void* specular,const float* bump,const void* intensity,float reflect) {
    if(!active||!bump){parameter_original(ctx,specular,bump,intensity,reflect);return;}
    float tagged_bump[4];memcpy(tagged_bump,bump,sizeof(tagged_bump));
    {std::lock_guard lock(mutex);auto it=context_materials.find(ctx);
        const auto kind=it==context_materials.end()?MaskKind::None:it->second;
        tagged_bump[3]=kind==MaskKind::Face?101.0f:(kind==MaskKind::Oral||kind==MaskKind::Eye)?102.0f:0.0f;
    }
    // Native setter copies all four floats into Batch c42, then marks it dirty.
    // The marker therefore travels with the queued draw's own constant buffer.
    parameter_original(ctx,specular,tagged_bump,intensity,reflect);
}
// The shared EyeHighlight creator must also see GLASS_EYE mask variants.
void observe_shader(ID3D11Device* device,const void* data,SIZE_T size,ID3D11PixelShader* shader,CreatePSFn create_ps_original){
    if(!module)return;
    auto h=hash_bytes(data,size);
    if(h==0x7c052239534767e2ULL||h==0x2fe35d0c3ebc3849ULL){
        std::lock_guard lock(mutex);
        (h==0x7c052239534767e2ULL?fadePasses:tonePasses)[shader]=shader;return;
    }
    if(h==0x63ddc06362a00fc0ULL){
        std::lock_guard lock(mutex);foreground[shader]=shader;return;
    }
    if(h==0xf0f1f839e57aa463ULL){
        std::lock_guard lock(mutex);copies[shader]=shader;return;
    }
    wchar_t key[32];swprintf_s(key,L"RIM_PS_%016llX",h);
    auto resource=FindResourceW(module,key,MAKEINTRESOURCEW(10));
    if(!resource) return;
    ComPtr<ID3D11PixelShader> extra;
    key[4]=L'X';key[5]=L'R';
    if(auto ext=FindResourceW(module,key,MAKEINTRESOURCEW(10)))
        create_ps_original(device,LockResource(LoadResource(module,ext)),SizeofResource(module,ext),nullptr,&extra);
    auto loaded=LoadResource(module,resource);auto bytes=LockResource(loaded);auto length=SizeofResource(module,resource);
    ComPtr<ID3D11PixelShader> alternate;
    if(bytes&&length&&SUCCEEDED(create_ps_original(device,bytes,length,nullptr,&alternate))) {
        std::lock_guard lock(mutex);
        shaders[shader]={shader,alternate,extra,h==0x9D01CEE4B6718240ULL||h==0x56284BA47669AA8FULL||h==0xECBD96E8A8A1B25EULL||h==0xAF9E46A385F9E8D0ULL,
            h==0x0D8B26EB3401FAABULL||h==0x32DF559BDB2551AAULL||h==0x446275A11F055206ULL||h==0x491E60E95D7B2DB9ULL||h==0x5D84D6A528B4C683ULL||h==0x611F95B6BDD8E891ULL||h==0x8301BA98647E7314ULL||h==0x90236AACDC2E9D16ULL||h==0x93E4FDB943F0D513ULL||h==0x9DB2DD8A34493C47ULL||h==0xA2FF37AC435B24CBULL||h==0xD0E88B06C851D5EAULL||h==0xEC1953B4E1BF0AE7ULL||h==0xF1995AE44C7FE6CBULL||h==0xF3BAF910CEAA2A43ULL||h==0xF68885340D40F924ULL};
    }
}
HRESULT load_mask(ID3D11Device* device,const wchar_t* resource_name,ComPtr<ID3D11ShaderResourceView>& result) {
    ComPtr<IWICImagingFactory> factory;
    auto hr=CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory));if(FAILED(hr))return hr;
    ComPtr<IWICBitmapDecoder> decoder;
    auto resource=FindResourceW(module,resource_name,MAKEINTRESOURCEW(10));
    if(!resource)return HRESULT_FROM_WIN32(ERROR_RESOURCE_NAME_NOT_FOUND);
    auto loaded=LoadResource(module,resource);
    auto* bytes=static_cast<BYTE*>(LockResource(loaded));auto size=SizeofResource(module,resource);
    if(!bytes||!size)return E_FAIL;
    ComPtr<IWICStream> stream;hr=factory->CreateStream(&stream);if(FAILED(hr))return hr;
    hr=stream->InitializeFromMemory(bytes,size);if(FAILED(hr))return hr;
    hr=factory->CreateDecoderFromStream(stream.Get(),nullptr,WICDecodeMetadataCacheOnLoad,&decoder);if(FAILED(hr))return hr;
    ComPtr<IWICBitmapFrameDecode> frame;hr=decoder->GetFrame(0,&frame);if(FAILED(hr))return hr;
    ComPtr<IWICFormatConverter> converter;hr=factory->CreateFormatConverter(&converter);if(FAILED(hr))return hr;
    hr=converter->Initialize(frame.Get(),GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom);if(FAILED(hr))return hr;
    UINT w=0,h=0;converter->GetSize(&w,&h);if(!w||!h||w>8192||h>8192)return E_INVALIDARG;
    std::vector<unsigned char> rgba(static_cast<size_t>(w)*h*4);
    hr=converter->CopyPixels(nullptr,w*4,static_cast<UINT>(rgba.size()),rgba.data());if(FAILED(hr))return hr;
    D3D11_TEXTURE2D_DESC desc{};desc.Width=w;desc.Height=h;desc.MipLevels=1;desc.ArraySize=1;desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;desc.SampleDesc.Count=1;desc.Usage=D3D11_USAGE_IMMUTABLE;desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
    D3D11_SUBRESOURCE_DATA pixels{rgba.data(),w*4,0};ComPtr<ID3D11Texture2D> texture;
    hr=device->CreateTexture2D(&desc,&pixels,&texture);if(FAILED(hr))return hr;
    return device->CreateShaderResourceView(texture.Get(),nullptr,&result);
}
ComPtr<ID3D11ShaderResourceView> curves;
ComPtr<ID3D11Buffer> params;
#include "Bloom.hpp"
#include "EarlyPass.inl"
// The outer native tone draw still has the original fade before Sekai masks it.
void snapshotTone(ID3D11DeviceContext* ctx){
 if(!bloom.ready||ctx->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)return;
 ComPtr<ID3D11PixelShader> ps;ctx->PSGetShader(&ps,nullptr,nullptr);
 {std::lock_guard lock(mutex);if(!tonePasses.contains(ps.Get()))return;}
 selectToneInput(ctx);
 bloom.saveTone(ctx);
}
struct DrawScope {
    BloomBinding binding;
    ComPtr<ID3D11ShaderResourceView> oldCurve;
    ComPtr<ID3D11Buffer> oldParams;
    bool extended=false,occluder=false;
    ID3D11DeviceContext* ctx;
    ComPtr<ID3D11PixelShader> previous;
    ComPtr<ID3D11ShaderResourceView> previous_mask;
    ComPtr<ID3D11ShaderResourceView> previous_oral;
    ComPtr<ID3D11SamplerState> previous_sampler;
    bool changed=false;
    explicit DrawScope(ID3D11DeviceContext* context,bool nested=false):ctx(context) {
        if((nested&&!bloom.ready)||!ctx||!active||!resources_ready)return;bool eye=false;
        ComPtr<ID3D11Device> device;ctx->GetDevice(&device);if(device.Get()!=render_device.Get())return;
        ctx->PSGetShader(&previous,nullptr,nullptr);
        ComPtr<ID3D11PixelShader> alternate;
        {std::lock_guard lock(mutex);auto it=shaders.find(previous.Get());
            if(xr::enabled && fadePasses.contains(previous.Get())){binding.compose(ctx,previous.Get(),true);return;}
            if(nested)return;
            if(it==shaders.end()){if(!xr::enabled)return;occluder=foreground.contains(previous.Get());if(copies.contains(previous.Get()))binding.compose(ctx,previous.Get());return;}
            alternate=it->second.alternate;eye=it->second.eye;
            if(it->second.extended && params && curves){
                std::lock_guard guard(xr::gate);
                if(xr::enabled && xr::state[3]>0 && xr::pv>0){
                    alternate=it->second.extended;
                    if(xr::state[16]>0&&it->second.single)binding.capture(ctx);
                    ctx->PSGetConstantBuffers(12,1,&oldParams);ctx->PSGetShaderResources(125,1,&oldCurve);
                    ctx->UpdateSubresource(params.Get(),0,nullptr,xr::state.data(),0,0);
                    auto buf=params.Get();auto lut=curves.Get();
                    ctx->PSSetConstantBuffers(12,1,&buf);ctx->PSSetShaderResources(125,1,&lut);extended=true;
                }
            }
        }
        ctx->PSGetShaderResources(127,1,&previous_mask);ctx->PSGetShaderResources(126,1,&previous_oral);ctx->PSGetSamplers(15,1,&previous_sampler);
        auto* mask=face_mask.Get();auto* oral=eye?black.Get():oral_mask.Get();auto* sampler=mask_sampler.Get();
        ctx->PSSetShaderResources(127,1,&mask);ctx->PSSetShaderResources(126,1,&oral);ctx->PSSetSamplers(15,1,&sampler);ctx->PSSetShader(alternate.Get(),nullptr,0);changed=true;
    }
    ~DrawScope() {
        if(!changed)return;
        if(extended){auto buf=oldParams.Get();auto lut=oldCurve.Get();ctx->PSSetConstantBuffers(12,1,&buf);ctx->PSSetShaderResources(125,1,&lut);}
        ctx->PSSetShader(previous.Get(),nullptr,0);auto* mask=previous_mask.Get();auto* oral=previous_oral.Get();auto* sampler=previous_sampler.Get();ctx->PSSetShaderResources(127,1,&mask);ctx->PSSetShaderResources(126,1,&oral);ctx->PSSetSamplers(15,1,&sampler);
    }
};
void initialize(HMODULE owner) {
    if(GetModuleHandleW(L"NewXHDRim.dll"))return;
    module=owner;
    auto* base=reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(base);auto* nt=reinterpret_cast<IMAGE_NT_HEADERS64*>(base+dos->e_lfanew);
    const unsigned char signature[]={0x8B,0x42,0x04,0x45,0x33,0xD2,0x8B,0x52,0x10,0x4C,0x8B,0xD9};
    const unsigned char parameter_signature[]={0x48,0x8B,0x41,0x10,0x48,0x85,0xD2,0x74,0x0A,0x0F,0x10,0x02};
    if(dos->e_magic!=IMAGE_DOS_SIGNATURE||nt->Signature!=IMAGE_NT_SIGNATURE||nt->FileHeader.TimeDateStamp!=0x635B31AB||nt->OptionalHeader.SizeOfImage!=0x23E73000||memcmp(base+0x463170,signature,sizeof(signature))||memcmp(base+0x4D5D80,parameter_signature,sizeof(parameter_signature))) {return;}
    if(memcmp(base+0x43b396,"\x48\x8d\x15\xe3\xf7\x2a\x01",7)||
       memcmp(base+0x43af26,"\x48\x8b\x0d\x77\xfc\x2a\x01",7))return;
    lightExe=base;
    loadSongs();if(songs.empty())return;

    parameter_original=reinterpret_cast<ParameterFn>(base+0x4D5D80);
    LONG status=DetourTransactionBegin();if(status!=NO_ERROR){return;}
    status=DetourUpdateThread(GetCurrentThread());
    auto attach=[&](auto& original,auto replacement){if(status==NO_ERROR)status=DetourAttach(reinterpret_cast<PVOID*>(&original),reinterpret_cast<PVOID>(replacement));};
    attach(parameter_original,parameter_hook);
    if(status!=NO_ERROR){DetourTransactionAbort();return;}
    status=DetourTransactionCommit();native_ready=status==NO_ERROR;
}
void gpu_initialize(ID3D11Device* device){
    if(!native_ready||!device||render_device.Get()==device)return;
    if(render_device){std::lock_guard lock(mutex);shaders.clear();copies.clear();fadePasses.clear();tonePasses.clear();foreground.clear();}
    auto com=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
    resources_ready=false;render_device=device;face_mask.Reset();oral_mask.Reset();mask_sampler.Reset();
    auto face=load_mask(device,L"MASK_FACE",face_mask);auto oral=load_mask(device,L"MASK_ORAL",oral_mask);
    D3D11_SAMPLER_DESC desc{};desc.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;desc.AddressU=desc.AddressV=desc.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;desc.MaxLOD=D3D11_FLOAT32_MAX;desc.ComparisonFunc=D3D11_COMPARISON_NEVER;
    auto sampler=device->CreateSamplerState(&desc,&mask_sampler);
    black.Reset();
    D3D11_TEXTURE2D_DESC td{};td.Width=td.Height=td.MipLevels=td.ArraySize=td.SampleDesc.Count=1;
    td.Format=DXGI_FORMAT_R8_UNORM;td.Usage=D3D11_USAGE_IMMUTABLE;td.BindFlags=D3D11_BIND_SHADER_RESOURCE;
    unsigned char zero=0;D3D11_SUBRESOURCE_DATA pixels{&zero,1,0};ComPtr<ID3D11Texture2D> tex;
    if(SUCCEEDED(device->CreateTexture2D(&td,&pixels,&tex)))device->CreateShaderResourceView(tex.Get(),nullptr,&black);
    params.Reset();curves.Reset();tex.Reset();
    D3D11_BUFFER_DESC bd{};bd.ByteWidth=sizeof(xr::Data);bd.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
    device->CreateBuffer(&bd,nullptr,&params);
    bloom=BloomSurface{};spareBloom=BloomSurface{};
    if(auto fx=FindResourceW(module,L"XR_COMPOSE",MAKEINTRESOURCEW(10)))
        device->CreatePixelShader(LockResource(LoadResource(module,fx)),SizeofResource(module,fx),nullptr,&bloom.composite);
    if(auto fx=FindResourceW(module,L"XR_COMPOSE_FADE",MAKEINTRESOURCEW(10)))
        device->CreatePixelShader(LockResource(LoadResource(module,fx)),SizeofResource(module,fx),nullptr,&bloom.beforeFade);
    auto loadPass=[&](const wchar_t* key,ComPtr<ID3D11PixelShader>& shader){
        if(auto fx=FindResourceW(module,key,MAKEINTRESOURCEW(10)))
            device->CreatePixelShader(LockResource(LoadResource(module,fx)),SizeofResource(module,fx),nullptr,&shader);
    };
    loadPass(L"XR_COMPOSE_VISIBLE",bloom.visible);
    loadPass(L"XR_COMPOSE_ADDHALO",bloom.addHalo);
    D3D11_BLEND_DESC blend{};
    blend.RenderTarget[0]={TRUE,D3D11_BLEND_ONE,D3D11_BLEND_ONE,D3D11_BLEND_OP_ADD,D3D11_BLEND_ZERO,D3D11_BLEND_ONE,D3D11_BLEND_OP_ADD,7};
    device->CreateBlendState(&blend,&bloom.plus);
    blend.RenderTarget[0]={TRUE,D3D11_BLEND_ZERO,D3D11_BLEND_INV_SRC_ALPHA,D3D11_BLEND_OP_ADD,D3D11_BLEND_ZERO,D3D11_BLEND_ONE,D3D11_BLEND_OP_ADD,1};
    device->CreateBlendState(&blend,&bloom.transBlend);
    auto res=FindResourceW(module,L"CURVE",MAKEINTRESOURCEW(10));
    if(res&&SizeofResource(module,res)==256*24*4){
        td.Width=256;td.Height=24;td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;
        D3D11_SUBRESOURCE_DATA image{LockResource(LoadResource(module,res)),1024,0};
        if(SUCCEEDED(device->CreateTexture2D(&td,&image,&tex)))device->CreateShaderResourceView(tex.Get(),nullptr,&curves);
    }
    resources_ready=black.Get()&&SUCCEEDED(face)&&SUCCEEDED(oral)&&SUCCEEDED(sampler);
    if(SUCCEEDED(com))CoUninitialize();
}

void frame(){
    bloom.ready=false;spareBloom.ready=false;bloom.hasTone=false;
    if(!ticked.exchange(false)&&!holding)active=false;
}
} // namespace mnm_rim
extern "C" __declspec(dllexport) int XHDRim8(int op,int id,float* data){
    std::lock_guard lock(xr::gate);
    if(!mnm_rim::active || xr::pv<=0 || (op && xr::token!=id))return 0;
    if(op==12&&data){memcpy(data,xr::state.data()+16,20);return xr::token;}
    if(op==13&&data){auto d=xr::state;memcpy(d.data()+16,data,20);if(!xr::valid(d))return 0;xr::state=d;return xr::token;}
    if(op==1 && data){auto d=xr::state;memcpy(d.data(),data,64);if(!xr::valid(d))return 0;xr::state=d;}
    else if(op==2||op==4)return 0; // Retired standalone editor commands.
    else if(op==3||op==11)return xr::readFile(op==11?xr::devScene:xr::devBase)?xr::token:0;
    else if(op==8)return xr::enabled?3:0;
    else if(op==9||op==10)xr::enabled=(op==10);
    else if(op==5)xr::beforeSave();
    else if((op==6||op==7)&&!xr::afterSave(op==7))return 0;
    if(data)memcpy(data,xr::state.data(),64);
    return xr::token;
}

extern "C" __declspec(dllexport) int XHDRimBloomVersion(){return 1;}
