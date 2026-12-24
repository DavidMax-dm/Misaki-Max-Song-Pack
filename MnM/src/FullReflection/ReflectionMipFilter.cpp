#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <detours.h>
#include <wrl/client.h>
#include <array>
#include <vector>
#include <algorithm>
#include <mutex>
#include <cstring>
#include "ReflectionMipFilter.hpp"
#include "EnvironmentPrefilter.hpp"
using Microsoft::WRL::ComPtr;
namespace {
using SetResources = void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*, UINT, UINT, ID3D11ShaderResourceView* const*);
SetResources originalResources{};
using SetPixelShader = void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*, ID3D11PixelShader*, ID3D11ClassInstance* const*, UINT);
SetPixelShader originalPixelShader{};
struct FilterState {
std::vector<ComPtr<ID3D11PixelShader>> receivers, waterReceivers;
ComPtr<ID3D11ShaderResourceView> originalEnvironment, filteredEnvironment;
ComPtr<ID3D11ComputeShader> filter;
ComPtr<ID3D11Buffer> parameters;
ComPtr<ID3D11SamplerState> sampler;
ComPtr<ID3D11Texture2D> source, mipTexture;
ComPtr<ID3D11ShaderResourceView> mipView;
ComPtr<ID3D11ShaderResourceView> originalView;
std::array<ComPtr<ID3D11ShaderResourceView>,7> levelViews;
std::array<ComPtr<ID3D11UnorderedAccessView>,7> levelTargets;
std::array<ComPtr<ID3D11Texture2D>,6> temporary;
std::array<ComPtr<ID3D11ShaderResourceView>,6> temporaryViews;
std::array<ComPtr<ID3D11UnorderedAccessView>,6> temporaryTargets;
bool dirty=true,installed=false;
bool linearWorking=false;
int linearFloorPolicy=-1;
std::recursive_mutex mutex;
};
// DML keeps hooks installed for the process lifetime. Do not destruct their
// state while D3D11 device/context teardown can still invoke those hooks.
FilterState& state(){static auto* value=new FilterState;return *value;}
auto& receivers=state().receivers;
auto& waterReceivers=state().waterReceivers;
auto& originalEnvironment=state().originalEnvironment;
auto& filteredEnvironment=state().filteredEnvironment;
auto& filter=state().filter;
auto& parameters=state().parameters;
auto& sampler=state().sampler;
auto& source=state().source;
auto& mipTexture=state().mipTexture;
auto& mipView=state().mipView;
auto& originalView=state().originalView;
auto& levelViews=state().levelViews;
auto& levelTargets=state().levelTargets;
auto& temporary=state().temporary;
auto& temporaryViews=state().temporaryViews;
auto& temporaryTargets=state().temporaryTargets;
auto& linearFloorPolicy=state().linearFloorPolicy;
auto& linearWorking=state().linearWorking;
auto& dirty=state().dirty;
auto& installed=state().installed;
auto& mutex=state().mutex;
const char* computeSource=R"CS(
Texture2D<float4> Input:register(t0);
RWTexture2D<float4> Output:register(u0);
SamplerState LinearClamp:register(s0);
cbuffer Params:register(b0) { uint2 Size; float2 Step; uint DecodeOnly; uint3 Padding; };
[numthreads(8,8,1)] void main(uint3 id:SV_DispatchThreadID) {
 if(any(id.xy>=Size)) return;
 if(DecodeOnly!=0){float4 v=Input.Load(int3(id.xy,0));Output[id.xy]=float4(pow(max(v.rgb,0.0),2.2),v.a);return;}
 float2 uv=(float2(id.xy)+0.5)/float2(Size);
 const float kernel[5]={0.12007838487625122,0.23388074338436127,0.292081743478775,0.23388074338436127,0.12007838487625122};
 float3 rgb=0; float total=0,validCount=0;
 [unroll] for(int i=0;i<5;++i) {
  float4 v=Input.SampleLevel(LinearClamp,uv+(i-2)*Step,0);
  float valid=v.a>0?1:0;
  float weight=kernel[i]*valid*min(1.0,v.a);
  rgb+=v.rgb*weight;total+=weight;validCount+=valid;
 }
 Output[id.xy]=float4(rgb/max(0.001,total),validCount*0.2);
})CS";
bool allocate(ID3D11Device* device,ID3D11Texture2D* input) {
 D3D11_TEXTURE2D_DESC desc{};input->GetDesc(&desc);
 if(desc.Width<64||desc.Height<64||desc.SampleDesc.Count!=1||desc.ArraySize!=1)return false;
 source.Reset();mipView.Reset();mipTexture.Reset();
 for(auto& x:levelViews)x.Reset();for(auto& x:levelTargets)x.Reset();
 for(auto& x:temporary)x.Reset();for(auto& x:temporaryViews)x.Reset();for(auto& x:temporaryTargets)x.Reset();
 // CopyResource/CopySubresourceRegion requires a compatible format family.
 if(desc.Format!=DXGI_FORMAT_R16G16B16A16_FLOAT)return false;
 desc.MipLevels=7;desc.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_UNORDERED_ACCESS;
 desc.Usage=D3D11_USAGE_DEFAULT;desc.CPUAccessFlags=0;desc.MiscFlags=0;
 if(FAILED(device->CreateTexture2D(&desc,nullptr,&mipTexture)))return false;
 if(FAILED(device->CreateShaderResourceView(mipTexture.Get(),nullptr,&mipView)))return false;
 for(UINT i=0;i<7;++i) {
  D3D11_SHADER_RESOURCE_VIEW_DESC srv{};srv.Format=desc.Format;srv.ViewDimension=D3D11_SRV_DIMENSION_TEXTURE2D;srv.Texture2D.MostDetailedMip=i;srv.Texture2D.MipLevels=1;
  D3D11_UNORDERED_ACCESS_VIEW_DESC uav{};uav.Format=desc.Format;uav.ViewDimension=D3D11_UAV_DIMENSION_TEXTURE2D;uav.Texture2D.MipSlice=i;
  if(FAILED(device->CreateShaderResourceView(mipTexture.Get(),&srv,&levelViews[i]))||FAILED(device->CreateUnorderedAccessView(mipTexture.Get(),&uav,&levelTargets[i])))return false;
  if(i) {
   auto tempDesc=desc;tempDesc.Width=std::max(1u,desc.Width>>i);tempDesc.Height=std::max(1u,desc.Height>>i);tempDesc.MipLevels=1;
   if(FAILED(device->CreateTexture2D(&tempDesc,nullptr,&temporary[i-1]))||FAILED(device->CreateShaderResourceView(temporary[i-1].Get(),nullptr,&temporaryViews[i-1]))||FAILED(device->CreateUnorderedAccessView(temporary[i-1].Get(),nullptr,&temporaryTargets[i-1])))return false;
  }
 }
 source=input;dirty=true;return true;
}
bool generate(ID3D11DeviceContext* context,ID3D11ShaderResourceView* input) {
 if(context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)return false;
 ComPtr<ID3D11Resource> resource;input->GetResource(&resource);ComPtr<ID3D11Texture2D> texture;
 if(FAILED(resource.As(&texture)))return false;
 D3D11_SHADER_RESOURCE_VIEW_DESC viewDesc{};input->GetDesc(&viewDesc);
 if(viewDesc.ViewDimension!=D3D11_SRV_DIMENSION_TEXTURE2D||viewDesc.Texture2D.MostDetailedMip!=0)return false;
 ComPtr<ID3D11Device> device;context->GetDevice(&device);
 if(source.Get()!=texture.Get()&&!allocate(device.Get(),texture.Get()))return false;
 if(!mipView)return false;
 if(!dirty){originalView=input;return true;}
 // Avoid D3D11's automatic hazard unbinding changing graphics state.
 std::array<ID3D11RenderTargetView*,8> rt{};ID3D11DepthStencilView* depth{};
 context->OMGetRenderTargets(8,rt.data(),&depth);
 bool bound=false;for(auto* target:rt)if(target){ComPtr<ID3D11Resource> r;target->GetResource(&r);bound|=r.Get()==resource.Get();target->Release();}if(depth)depth->Release();
 if(bound)return false;
 ID3D11ComputeShader* oldShader{};std::array<ID3D11ClassInstance*,256> classes{};UINT classCount=256;
 context->CSGetShader(&oldShader,classes.data(),&classCount);
 ID3D11ShaderResourceView* oldInput{};ID3D11UnorderedAccessView* oldOutput{};ID3D11Buffer* oldBuffer{};ID3D11SamplerState* oldSampler{};
 context->CSGetShaderResources(0,1,&oldInput);context->CSGetUnorderedAccessViews(0,1,&oldOutput);context->CSGetConstantBuffers(0,1,&oldBuffer);context->CSGetSamplers(0,1,&oldSampler);
 if(!linearWorking) context->CopySubresourceRegion(mipTexture.Get(),0,0,0,0,texture.Get(),0,nullptr);
 context->CSSetShader(filter.Get(),nullptr,0);auto* b=parameters.Get();context->CSSetConstantBuffers(0,1,&b);auto* s=sampler.Get();context->CSSetSamplers(0,1,&s);
 D3D11_TEXTURE2D_DESC desc{};texture->GetDesc(&desc);
 auto pass=[&](UINT w,UINT h,float dx,float dy,ID3D11ShaderResourceView* in,ID3D11UnorderedAccessView* out,bool decode=false){
  struct Params{UINT w,h;float dx,dy;UINT decode,padding[3];} p{w,h,dx,dy,decode?1u:0u,{0,0,0}};context->UpdateSubresource(parameters.Get(),0,nullptr,&p,0,0);
  context->CSSetShaderResources(0,1,&in);context->CSSetUnorderedAccessViews(0,1,&out,nullptr);context->Dispatch((w+7)/8,(h+7)/8,1);
  ID3D11ShaderResourceView* noIn{};ID3D11UnorderedAccessView* noOut{};context->CSSetShaderResources(0,1,&noIn);context->CSSetUnorderedAccessViews(0,1,&noOut,nullptr);
 };
 if(linearWorking) pass(desc.Width,desc.Height,0,0,input,levelTargets[0].Get(),true);
 for(UINT i=1;i<7;++i){UINT w=std::max(1u,desc.Width>>i),h=std::max(1u,desc.Height>>i);
  pass(w,h,1.f/desc.Width,0,levelViews[i-1].Get(),temporaryTargets[i-1].Get());
  // XHD return passes set buf0[17] to 1/current temporary height.
  // Unlike horizontal passes this step grows for each destination mip.
  pass(w,h,0,1.f/h,temporaryViews[i-1].Get(),levelTargets[i].Get());}
 context->CSSetShader(oldShader,classes.data(),classCount);context->CSSetShaderResources(0,1,&oldInput);context->CSSetUnorderedAccessViews(0,1,&oldOutput,nullptr);context->CSSetConstantBuffers(0,1,&oldBuffer);context->CSSetSamplers(0,1,&oldSampler);
 if(oldShader)oldShader->Release();for(UINT i=0;i<classCount;++i)classes[i]->Release();if(oldInput)oldInput->Release();if(oldOutput)oldOutput->Release();if(oldBuffer)oldBuffer->Release();if(oldSampler)oldSampler->Release();
 originalView=input;dirty=false;return true;
}
void STDMETHODCALLTYPE setResources(ID3D11DeviceContext* context,UINT start,UINT count,ID3D11ShaderResourceView* const* views){
 if(views && count && ((start<=15 && 15<start+count)||(start<=5 && 5<start+count))){
  std::lock_guard lock(mutex);ComPtr<ID3D11PixelShader> ps;context->PSGetShader(&ps,nullptr,nullptr);
  bool receiver=std::any_of(receivers.begin(),receivers.end(),[&](const auto& x){return x.Get()==ps.Get();});
  bool water=std::any_of(waterReceivers.begin(),waterReceivers.end(),[&](const auto& x){return x.Get()==ps.Get();});
  std::vector<ID3D11ShaderResourceView*> patched(views,views+count);bool changed=false;
  if(receiver&&start<=15&&15<start+count&&views[15-start]){
   if(linearFloorPolicy>=0){bool desired=linearFloorPolicy!=0&&!water;if(desired!=linearWorking){linearWorking=desired;dirty=true;}}
   auto* incoming=views[15-start];auto* raw=incoming==mipView.Get()?originalView.Get():incoming;
   if(raw&&(incoming!=mipView.Get()||dirty)&&generate(context,raw)){patched[15-start]=mipView.Get();changed=true;}
  }
  if(water&&start<=5&&5<start+count&&views[5-start]&&views[5-start]!=filteredEnvironment.Get()){
   auto* filtered=PrefilterEnvironment(context,views[5-start]);
   if(filtered!=views[5-start]){originalEnvironment=views[5-start];filteredEnvironment=filtered;patched[5-start]=filtered;changed=true;}
  }
  if(changed){originalResources(context,start,count,patched.data());return;}
 }
 originalResources(context,start,count,views);
}
void STDMETHODCALLTYPE setPixelShader(ID3D11DeviceContext* context,ID3D11PixelShader* shader,ID3D11ClassInstance* const* classes,UINT count){
 originalPixelShader(context,shader,classes,count);
 {
  std::lock_guard lock(mutex);bool water=std::any_of(waterReceivers.begin(),waterReceivers.end(),[&](const auto& x){return x.Get()==shader;});
  ComPtr<ID3D11ShaderResourceView> current;context->PSGetShaderResources(5,1,&current);
  if(!water&&current.Get()==filteredEnvironment.Get()&&originalEnvironment){auto* raw=originalEnvironment.Get();originalResources(context,5,1,&raw);}
 }
 ComPtr<ID3D11ShaderResourceView> environment;context->PSGetShaderResources(5,1,&environment);
 if(environment){auto* view=environment.Get();setResources(context,5,1,&view);}

 ComPtr<ID3D11ShaderResourceView> input;context->PSGetShaderResources(15,1,&input);
 {
  std::lock_guard lock(mutex);
  bool receiver=std::any_of(receivers.begin(),receivers.end(),[&](const auto& x){return x.Get()==shader;});
  if(!receiver&&input.Get()==mipView.Get()&&originalView){
   auto* raw=originalView.Get();originalResources(context,15,1,&raw);return;
  }
 }
 if(input){auto* view=input.Get();setResources(context,15,1,&view);}
}
}
void ReflectionFilterTrack(ID3D11PixelShader* shader,bool environment){std::lock_guard lock(mutex);receivers.emplace_back(shader);if(environment)waterReceivers.emplace_back(shader);}
void ReflectionFilterInvalidate(){std::lock_guard lock(mutex);dirty=true;}
void ReflectionFilterInit(ID3D11Device* device){
 if(installed)return;
 ComPtr<ID3DBlob> code,errors;
 if(FAILED(D3DCompile(computeSource,strlen(computeSource),nullptr,nullptr,nullptr,"main","cs_5_0",D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&code,&errors)))return;
 if(FAILED(device->CreateComputeShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&filter)))return;
 D3D11_BUFFER_DESC b{};b.ByteWidth=32;b.Usage=D3D11_USAGE_DEFAULT;b.BindFlags=D3D11_BIND_CONSTANT_BUFFER;if(FAILED(device->CreateBuffer(&b,nullptr,&parameters)))return;
 D3D11_SAMPLER_DESC s{};s.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;s.AddressU=s.AddressV=s.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;s.MaxLOD=D3D11_FLOAT32_MAX;if(FAILED(device->CreateSamplerState(&s,&sampler)))return;
 ComPtr<ID3D11DeviceContext> context;device->GetImmediateContext(&context);originalResources=reinterpret_cast<SetResources>((*reinterpret_cast<void***>(context.Get()))[8]);
 originalPixelShader=reinterpret_cast<SetPixelShader>((*reinterpret_cast<void***>(context.Get()))[9]);
 if(DetourTransactionBegin()!=NO_ERROR)return;LONG error=DetourUpdateThread(GetCurrentThread());if(!error)error=DetourAttach(reinterpret_cast<PVOID*>(&originalResources),reinterpret_cast<PVOID>(setResources));if(!error)error=DetourAttach(reinterpret_cast<PVOID*>(&originalPixelShader),reinterpret_cast<PVOID>(setPixelShader));if(error){DetourTransactionAbort();return;}installed=DetourTransactionCommit()==NO_ERROR;
}

void ReflectionFilterSetLinearWorkingForValidation(bool enabled){std::lock_guard lock(mutex);linearFloorPolicy=-1;linearWorking=enabled;dirty=true;}

void ReflectionFilterConfigureLinearFloor(bool enabled){std::lock_guard lock(mutex);linearFloorPolicy=enabled?1:0;dirty=true;}
