#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>
#include <wincodec.h>
#include <MinHook.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <regex>
#include <string>
#include <mutex>
#include <atomic>
#include <vector>
#include <map>
#include <sstream>
#include "pv_session.hpp"
#include "../HrcUvAnimation/exe_guard.hpp"
template<class T> void drop(T*& p){if(p)p->Release();p=nullptr;}
struct MmDofTarget {
    ID3D11Texture2D* texture{}; ID3D11RenderTargetView* rtv{}; ID3D11ShaderResourceView* srv{};
    unsigned w{},h{}; DXGI_FORMAT format{};
    void clear(){drop(srv);drop(rtv);drop(texture);w=h=0;}
};
bool mm_dof_target(ID3D11Device* d,MmDofTarget& t,unsigned w,unsigned h){
    if(t.texture&&t.w==w&&t.h==h)return true;t.clear();
    D3D11_TEXTURE2D_DESC td{};td.Width=w;td.Height=h;td.MipLevels=td.ArraySize=1;td.SampleDesc.Count=1;
    td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;
    if(FAILED(d->CreateTexture2D(&td,nullptr,&t.texture))||FAILED(d->CreateRenderTargetView(t.texture,nullptr,&t.rtv))||FAILED(d->CreateShaderResourceView(t.texture,nullptr,&t.srv))){t.clear();return false;}
    t.w=w;t.h=h;t.format=td.Format;return true;
}
struct MmDofState {
    ID3D11DeviceContext* c;ID3D11RenderTargetView* rt[8]{};ID3D11DepthStencilView* ds{};
    ID3D11VertexShader* vs{};ID3D11PixelShader* ps{};ID3D11GeometryShader* gs{};ID3D11HullShader* hs{};ID3D11DomainShader* domain{};
    ID3D11Buffer* cb{};ID3D11ShaderResourceView* srv[3]{};ID3D11SamplerState* smp{};
    ID3D11InputLayout* layout{};D3D11_PRIMITIVE_TOPOLOGY topology{};ID3D11RasterizerState* raster{};
    ID3D11BlendState* blend{};float factors[4]{};UINT mask{},stencil{},count=16;
    ID3D11DepthStencilState* depth{};D3D11_VIEWPORT viewport[16]{};
    MmDofState(ID3D11DeviceContext* ctx):c(ctx){
        c->OMGetRenderTargets(8,rt,&ds);c->VSGetShader(&vs,nullptr,nullptr);c->PSGetShader(&ps,nullptr,nullptr);c->GSGetShader(&gs,nullptr,nullptr);c->HSGetShader(&hs,nullptr,nullptr);c->DSGetShader(&domain,nullptr,nullptr);
        c->PSGetConstantBuffers(0,1,&cb);c->PSGetShaderResources(0,3,srv);c->PSGetSamplers(0,1,&smp);c->IAGetInputLayout(&layout);c->IAGetPrimitiveTopology(&topology);
        c->RSGetState(&raster);c->RSGetViewports(&count,viewport);c->OMGetBlendState(&blend,factors,&mask);c->OMGetDepthStencilState(&depth,&stencil);
    }
    ~MmDofState(){ID3D11ShaderResourceView* none[3]{};c->PSSetShaderResources(0,3,none);c->OMSetRenderTargets(8,rt,ds);
        c->VSSetShader(vs,nullptr,0);c->PSSetShader(ps,nullptr,0);c->GSSetShader(gs,nullptr,0);c->HSSetShader(hs,nullptr,0);c->DSSetShader(domain,nullptr,0);
        c->PSSetConstantBuffers(0,1,&cb);c->PSSetShaderResources(0,3,srv);c->PSSetSamplers(0,1,&smp);c->IASetInputLayout(layout);c->IASetPrimitiveTopology(topology);
        c->RSSetState(raster);c->RSSetViewports(count,viewport);c->OMSetBlendState(blend,factors,mask);c->OMSetDepthStencilState(depth,stencil);
        for(auto& r:rt)drop(r);for(auto& r:srv)drop(r);drop(ds);drop(vs);drop(ps);drop(gs);drop(hs);drop(domain);drop(cb);drop(smp);drop(layout);drop(raster);drop(blend);drop(depth);
    }
};
namespace script_pv_megamix {float decorationOffset(int);}
static std::filesystem::path mod_directory;
static std::atomic<int64_t>* timePtr;
#define current_time_ns (*timePtr)
static SekaiPvSession* sessionPtr;
static std::atomic<int>* pvPtr;
static ID3D11VertexShader* vertex_shader;
static ID3D11DepthStencilState* depth_state;
#define current_pv (*pvPtr)
#define mm_pv_session (*sessionPtr)
#include "cam_deco.inc"
namespace cam_deco {
float camera_delta(int id){return script_pv_megamix::decorationOffset(id);}
// Both native palette construction and model submission read the same
// row-major world stack. Offset its root once, then restore it on return.
float* begin_skin(unsigned id,float& old){
 if(!enabled||skinRootActive)return nullptr;
 float dy=camera_delta(decoPv);
 if(!dy||!match(id))return nullptr;
 auto base=(uintptr_t)GetModuleHandleW(nullptr);
 unsigned top=read<unsigned>((void*)base,0x17549a4);
 if(top>=64)return nullptr;
 auto y=decoration_world::enter((float*)(base+0x17539a4),top,dy,old);
 skinRootActive=y!=nullptr;return y;
}
void end_skin(float* y,float old){decoration_world::leave(y,old);skinRootActive=false;}
}
extern "C" {
__declspec(dllexport) void MnMStartV1(const wchar_t* root,SekaiPvSession* session,std::atomic<int>* pv,std::atomic<int64_t>* clock){
 timePtr=clock;
 mod_directory=root;sessionPtr=session;pvPtr=pv;cam_deco::install();
}
__declspec(dllexport) void MnMReset(){cam_deco::reset_session();}
__declspec(dllexport) unsigned long long MnMRevision(){return cam_deco::session_revision();}
__declspec(dllexport) void MnMConfigure(int pv){cam_deco::configure(pv);}
__declspec(dllexport) void MnMGpu(ID3D11DeviceContext*c){cam_deco::gpu_install(c);}
__declspec(dllexport) void MnMMarker(ID3D11DeviceContext*c){cam_deco::capture_marker(c);}
__declspec(dllexport) bool MnMPrepare(ID3D11DeviceContext*c,ID3D11Resource*r,ID3D11Texture2D*t,unsigned w,unsigned h,UINT n,UINT i){return cam_deco::prepare(c,r,t,w,h,n,i);}
__declspec(dllexport) void MnMRestore(ID3D11DeviceContext*c,ID3D11RenderTargetView*t,ID3D11VertexShader*v,ID3D11DepthStencilState*ds){vertex_shader=v;depth_state=ds;cam_deco::restore(c,t);}
}

// Without Sekai, use the MNM PV lifecycle for geometry and independent lighting.
namespace cam_deco {
static SekaiPvSession localSession;
static std::atomic<int> localPv{-1};
static std::atomic<int64_t> localTime{};
static bool standalone=false;
void start_local(HMODULE module){
 if(GetModuleHandleW(L"SekaiPostEffects.dll"))return;
 wchar_t path[32768]{};
 if(!GetModuleFileNameW(module,path,32768))return;
 standalone=true;
 MnMStartV1(std::filesystem::path(path).parent_path().c_str(),&localSession,&localPv,&localTime);
}
void local_gpu(ID3D11DeviceContext* c){if(standalone)gpu_install(c);}
void local_tick(void* owner,int id,int64_t ns){
 if(!standalone)return;
 localTime=ns;auto address=(uintptr_t)owner;
 if(localPv==id&&localSession.owns(address))return;
 reset_session();localPv=id;
 if(owner&&id>0){localSession.loaded(address,address+0xc8,id,true);configure(id);}
}
void local_finish(uintptr_t owner){
 if(standalone&&localSession.finished(owner)){localPv=-1;reset_session();}
}
}
