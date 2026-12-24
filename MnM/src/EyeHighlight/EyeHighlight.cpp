#include "EyeHighlight.hpp"
#ifdef MNM_RIM
#include "../XHDRim/Runtime.hpp"
#endif
#include "Control.hpp"
#include "ShaderData.hpp"
#include <windows.h>
#include <d3d11.h>
#include <d3d11_1.h>
#include <dxgi.h>
#include <detours.h>
#include <wrl/client.h>
#include <unordered_map>
#include <unordered_set>
#include <mutex>
#include <cstring>
#include <cstdio>
using Microsoft::WRL::ComPtr;
namespace eye_highlight { namespace {
std::recursive_mutex gate;
std::vector<Key> keys;
std::array<int,6> values{10,10,10,10,10,10};
std::unordered_map<const void*,unsigned> owners;
// Identity only. Never dereference saved D3D pointers or retain game textures.
std::unordered_map<const void*,unsigned> textureOwners;
struct Cached {std::uintptr_t header{},materials{};int count{};std::vector<const void*> pointers;};
std::unordered_map<std::uint32_t,Cached> objects;
std::unordered_set<std::uint64_t> observed;
int pv=-1;

thread_local int activeStrength=10;
std::uintptr_t base{};
bool nativeReady=false,gpuReady=false;
using Uniform=void(__fastcall*)(void*,const void*,bool);
Uniform originalUniform{};
using CreatePS=HRESULT(STDMETHODCALLTYPE*)(ID3D11Device*,const void*,SIZE_T,ID3D11ClassLinkage*,ID3D11PixelShader**);
CreatePS originalCreate{};
using DI=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT,INT);
using D=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT);
using DII=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT,UINT,INT,UINT);
using DIN=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT,UINT,UINT);
DI originalDI{};D originalD{};DII originalDII{};DIN originalDIN{};
struct Pair {ComPtr<ID3D11PixelShader> native,alternate;};
std::unordered_map<ID3D11PixelShader*,Pair> shaders;
ComPtr<ID3D11Device> ownerDevice;
ComPtr<ID3D11Buffer> control;
std::uint64_t hash(const void* p,size_t n){auto b=static_cast<const unsigned char*>(p);std::uint64_t h=0xcbf29ce484222325;while(n--)h=(h^*b++)*0x100000001b3;return h;}
template<class T>bool read(std::uintptr_t p,T& t){SIZE_T n=0;return p&&ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<const void*>(p),&t,sizeof(t),&n)&&n==sizeof(t);}
void warn(const char* s){OutputDebugStringA(s);}
bool supported(){auto b=reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));auto d=reinterpret_cast<const IMAGE_DOS_HEADER*>(b);if(!b||d->e_magic!=IMAGE_DOS_SIGNATURE)return false;auto n=reinterpret_cast<const IMAGE_NT_HEADERS64*>(b+d->e_lfanew);return n->Signature==IMAGE_NT_SIGNATURE&&n->FileHeader.TimeDateStamp==0x635B31AB&&n->OptionalHeader.SizeOfImage==0x23E73000;}
void __fastcall uniform_hook(void* context,const void* material,bool cheap){
    int v=10;
    {std::lock_guard lock(gate);auto it=owners.find(material);if(it!=owners.end())v=resolve(it->second,values);}
#ifdef MNM_RIM
    mnm_rim::material(context,material);
#endif
    activeStrength=v;originalUniform(context,material,cheap);
}
HRESULT STDMETHODCALLTYPE create_eye(ID3D11Device* d,const void* b,SIZE_T n,ID3D11ClassLinkage* link,ID3D11PixelShader** out){
    auto hr=originalCreate(d,b,n,link,out);if(FAILED(hr)||!out||!*out||link)return hr;
    auto h=hash(b,n);
    for(auto& variant:shader_variants)if(h==variant.hash||h==variant.baselineHash){
        ComPtr<ID3D11PixelShader> alternate;
        if(SUCCEEDED(originalCreate(d,variant.bytes,variant.size,nullptr,&alternate))){std::lock_guard lock(gate);shaders[*out]={*out,alternate};}
        break;
    }
    return hr;
}
HRESULT STDMETHODCALLTYPE create_hook(ID3D11Device* d,const void* b,SIZE_T n,ID3D11ClassLinkage* link,ID3D11PixelShader** out){
    auto hr=create_eye(d,b,n,link,out);
#ifdef MNM_RIM
    if(SUCCEEDED(hr)&&out&&*out&&!link)mnm_rim::observe_shader(d,b,n,*out,create_eye);
#endif
    return hr;
}
struct DrawScope {
    ID3D11DeviceContext* c;ComPtr<ID3D11PixelShader> previous;
    ComPtr<ID3D11Buffer> oldControl;bool changed=false;
    explicit DrawScope(ID3D11DeviceContext* context):c(context){
        int strength=activeStrength;bool global=false;
        {std::lock_guard lock(gate);
            global=std::all_of(values.begin(),values.end(),[&](int v){return v==values[0];});
            if(global)strength=values[0];
        }
        // Global control does not require per-material ownership attribution.
        // The exact GLASS_EYE shader gate below still isolates the effect.
        if((global&&strength==10)||(!nativeReady&&!global)||!control)return;
        // Native material attribution is only verified on the immediate path.
        if(c->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)return;
        ComPtr<ID3D11Device> d;c->GetDevice(&d);if(d.Get()!=ownerDevice.Get())return;
        c->PSGetShader(&previous,nullptr,nullptr);ComPtr<ID3D11PixelShader> alt;
        {std::lock_guard lock(gate);auto it=shaders.find(previous.Get());if(it==shaders.end())return;alt=it->second.alternate;}
        if(!global){
            // Uniform setup may precede queued draws. Resolve against this draw's
            // actual GLASS_EYE t3 specular and t0 diffuse bindings instead.
            ComPtr<ID3D11ShaderResourceView> views[2];
            c->PSGetShaderResources(3,1,&views[0]);
            c->PSGetShaderResources(0,1,&views[1]);
            unsigned masks[2]{};
            for(int i=0;i<2;++i)if(views[i]){
                ComPtr<ID3D11Resource> resource;views[i]->GetResource(&resource);
                std::lock_guard lock(gate);
                for(const void* key:{static_cast<const void*>(views[i].Get()),static_cast<const void*>(resource.Get())}){
                    auto it=textureOwners.find(key);
                    if(it!=textureOwners.end())masks[i]|=it->second;
                }
            }
            unsigned mask=masks[0]?masks[0]:masks[1];
            if(masks[0]&masks[1])mask=masks[0]&masks[1];
            std::lock_guard lock(gate);
            if(mask||!textureOwners.empty())strength=resolve(mask,values);
            if(strength==10)return;
        }
        const float data[4]{strength*.1f,0,0,0};c->UpdateSubresource(control.Get(),0,nullptr,data,0,0);
        c->PSGetConstantBuffers(13,1,&oldControl);auto cb=control.Get();c->PSSetConstantBuffers(13,1,&cb);c->PSSetShader(alt.Get(),nullptr,0);changed=true;
    }
    ~DrawScope(){if(!changed)return;c->PSSetShader(previous.Get(),nullptr,0);auto cb=oldControl.Get();c->PSSetConstantBuffers(13,1,&cb);}
};
void STDMETHODCALLTYPE on_di(ID3D11DeviceContext*c,UINT a,UINT b,INT d){DrawScope s(c);originalDI(c,a,b,d);}
void STDMETHODCALLTYPE on_d(ID3D11DeviceContext*c,UINT a,UINT b){DrawScope s(c);originalD(c,a,b);}
void STDMETHODCALLTYPE on_dii(ID3D11DeviceContext*c,UINT a,UINT b,UINT d,INT e,UINT f){DrawScope s(c);originalDII(c,a,b,d,e,f);}
void STDMETHODCALLTYPE on_din(ID3D11DeviceContext*c,UINT a,UINT b,UINT d,UINT e){DrawScope s(c);originalDIN(c,a,b,d,e);}
}
void begin_frame(int id){std::lock_guard lock(gate);textureOwners.clear();owners.clear();observed.clear();if(id!=pv){objects.clear();pv=id;}activeStrength=10;}
// 4E3859 passes the runtime rob index. DSC indexes the PV performer table.
template<class Visit> void visit_slots(void* game,Visit visit){
    const auto pvGame=reinterpret_cast<std::uintptr_t>(game);
    // 4E0F0B and 590816: equipment entries 1..30, object_info at +0x10.
    struct Part{char prefix[0x10];std::uint32_t object;char rest[0x1f4];};
    static_assert(sizeof(Part)==0x208);
    std::array<Part,30> entries;
    for(int slot=0;slot<6;++slot){
        std::uintptr_t rob{},equip{},parts{};
        if(!read(pvGame+0xc8+0x2bff0+slot*0xa0,rob)||!rob||
           !read(rob+0x30,equip)||!equip||!read(equip+0x10,parts)||!parts||
           !read(parts+0x208,entries))continue;
        for(const auto& part:entries)
            if(part.object!=0xffffffffu)visit(part.object,slot);
    }
}
void map_eye_views(){
    // MM+ texture +0x28 -> GPU wrapper, +0x10 resource, +0x18 SRV.
    auto lookup=reinterpret_cast<std::uintptr_t(__fastcall*)(std::uint32_t)>(base+0x5f0cb0);
    for(auto [material,mask]:owners){
        auto p=reinterpret_cast<std::uintptr_t>(material);
        std::array<char,64> name{};
        if(!read(p+0x430,name)||!eye_material({name.data(),name.size()}))continue;
        for(auto offset:{0x180,0x18}){
            std::uint32_t packed{};
            if(!read(p+offset,packed)||packed==0xffffffffu)continue;
            auto tex=lookup(packed&0xfffffu);
            std::uintptr_t wrapper{};
            if(!tex||!read(tex+0x28,wrapper)||!wrapper)continue;
            std::array<const void*,2> handles{};
            if(read(wrapper+0x10,handles))
                for(auto handle:handles)if(handle)textureOwners[handle]|=mask;
        }
    }
}
void collect_slots(void* game){
    if(!nativeReady||!game)return;
    std::lock_guard lock(gate);
    if(!std::all_of(values.begin(),values.end(),[](int v){return v==values[0];}))
        {visit_slots(game,observe);map_eye_views();}
}
void observe(std::uint32_t object,int slot){
    if(slot<0||slot>=6||!nativeReady)return;
    std::lock_guard lock(gate);
    if(!observed.insert((std::uint64_t(object)<<3)|slot).second)return;
    struct Lookup{std::uintptr_t set;std::int32_t index,padding;} l{};
    if(!reinterpret_cast<bool(__fastcall*)(Lookup*,std::uint32_t)>(base+0x469D60)(&l,object))return;
    auto h=reinterpret_cast<std::uintptr_t>(reinterpret_cast<void*(__fastcall*)(Lookup*)>(base+0x469CA0)(&l));
    int count=0;std::uintptr_t array=0;
    if(!h||!read(h+0x28,count)||!read(h+0x30,array)||!array||count<0||count>4096)return;
    auto& cache=objects[object];
    if(cache.header!=h||cache.materials!=array||cache.count!=count){
        cache={h,array,count,{}};
        // DrawScope checks exact GLASS_EYE bytecode, including masked variants.
        for(int i=0;i<count;++i)cache.pointers.push_back(reinterpret_cast<const void*>(array+size_t(i)*0x4b0));
    }
    for(auto p:cache.pointers)owners[p]|=1u<<slot;
}
void clear_keys(){std::lock_guard lock(gate);keys.clear();values.fill(10);}
void add_key(std::int32_t tick,int slot,int tenths){if(!valid(slot,tenths))return;std::lock_guard lock(gate);keys.push_back({tick,slot,tenths});}
void sort_keys(){std::lock_guard lock(gate);std::stable_sort(keys.begin(),keys.end(),[](auto&a,auto&b){return a.tick<b.tick;});}
void evaluate(std::int32_t tick,bool playing){std::lock_guard lock(gate);values=at(keys,tick,playing);if(!playing){textureOwners.clear();owners.clear();activeStrength=10;}}
void post_initialize(){
    if(nativeReady||!supported())return;base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const unsigned char signature[]{0x8b,0x42,0x04,0x45,0x33,0xd2,0x8b,0x52,0x10,0x4c,0x8b,0xd9};auto p=reinterpret_cast<unsigned char*>(base+0x463170);
    const bool existingJump=p[0]==0xe9||(p[0]==0xff&&p[1]==0x25);
    if(std::memcmp(p,signature,sizeof(signature))&&!(existingJump&&GetModuleHandleW(L"RimLightMask.dll"))){warn("[EyeHighlight] Uniform signature mismatch; effect disabled.\n");return;}
    originalUniform=reinterpret_cast<Uniform>(p);auto e=DetourTransactionBegin();if(e)return;
    e=DetourUpdateThread(GetCurrentThread());if(!e)e=DetourAttach(reinterpret_cast<PVOID*>(&originalUniform),uniform_hook);
    if(e){DetourTransactionAbort();return;}nativeReady=DetourTransactionCommit()==NO_ERROR;
}
void gpu_initialize(ID3D11Device*d,ID3D11DeviceContext*c){
    if(!d||!c||!supported())return;std::lock_guard lock(gate);
    if(!gpuReady){
        auto dv=*reinterpret_cast<void***>(d),cv=*reinterpret_cast<void***>(c);
        originalCreate=reinterpret_cast<CreatePS>(dv[15]);originalDI=reinterpret_cast<DI>(cv[12]);originalD=reinterpret_cast<D>(cv[13]);originalDII=reinterpret_cast<DII>(cv[20]);originalDIN=reinterpret_cast<DIN>(cv[21]);
        auto e=DetourTransactionBegin();if(e)return;e=DetourUpdateThread(GetCurrentThread());
        auto attach=[&](auto& f,auto hook){if(!e)e=DetourAttach(reinterpret_cast<PVOID*>(&f),reinterpret_cast<PVOID>(hook));};
        attach(originalCreate,create_hook);attach(originalDI,on_di);attach(originalD,on_d);attach(originalDII,on_dii);attach(originalDIN,on_din);
        if(e){DetourTransactionAbort();return;}gpuReady=DetourTransactionCommit()==NO_ERROR;
    }
    if(!gpuReady||ownerDevice.Get()==d)return;
    shaders.clear();control.Reset();ownerDevice=d;
    D3D11_BUFFER_DESC desc{};desc.ByteWidth=16;desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
    if(FAILED(d->CreateBuffer(&desc,nullptr,&control)))warn("[EyeHighlight] Control buffer creation failed.\n");
}
void on_frame(IDXGISwapChain* chain){if(!chain)return;ComPtr<ID3D11Device>d;if(FAILED(chain->GetDevice(IID_PPV_ARGS(&d))))return;ComPtr<ID3D11DeviceContext>c;d->GetImmediateContext(&c);gpu_initialize(d.Get(),c.Get());
 ComPtr<ID3DUserDefinedAnnotation> annotation;
 if(SUCCEEDED(c.As(&annotation))){
  wchar_t message[256];
  {std::lock_guard lock(gate);swprintf_s(message,L"EyeHighlight PV=%d keys=%zu values=%d,%d,%d,%d,%d,%d native=%d shaders=%zu owners=%zu",pv,keys.size(),values[0],values[1],values[2],values[3],values[4],values[5],nativeReady?1:0,shaders.size(),owners.size());}
  annotation->SetMarker(message);
 }
}
}
