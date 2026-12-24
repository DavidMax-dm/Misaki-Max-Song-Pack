#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <array>
#include <vector>
#include <cstring>
#include "EnvironmentPrefilter.hpp"
using Microsoft::WRL::ComPtr;
namespace {
struct Entry{ComPtr<ID3D11ShaderResourceView> source,result;};
struct PrefilterState {
std::vector<Entry> cache;
ComPtr<ID3D11ComputeShader> shader;
ComPtr<ID3D11Buffer> constants;
ComPtr<ID3D11SamplerState> sampler;
};
PrefilterState& state(){static auto* value=new PrefilterState;return *value;}
auto& cache=state().cache;
auto& shader=state().shader;
auto& constants=state().constants;
auto& sampler=state().sampler;
const char* text=R"CS(
TextureCube<float4> Source:register(t0);
RWTexture2DArray<float4> Target:register(u0);
SamplerState LinearClamp:register(s0);
cbuffer Params:register(b0){uint Size;float Roughness;float2 Padding;};
float3 FaceDirection(float2 uv,uint face){
 float2 p=uv*2-1;
 if(face==0)return normalize(float3(1,-p.y,-p.x));
 if(face==1)return normalize(float3(-1,-p.y,p.x));
 if(face==2)return normalize(float3(p.x,1,p.y));
 if(face==3)return normalize(float3(p.x,-1,-p.y));
 if(face==4)return normalize(float3(p.x,-p.y,1));
 return normalize(float3(-p.x,-p.y,-1));
}
[numthreads(8,8,1)] void main(uint3 id:SV_DispatchThreadID){
 if(any(id.xy>=Size)||id.z>=6)return;
 float3 n=FaceDirection((float2(id.xy)+.5)/Size,id.z);
 if(Roughness==0){float4 v=Source.SampleLevel(LinearClamp,n,0);Target[id]=float4(v.rgb*v.a,1);return;}
 float3 up=abs(n.z)<.999?float3(0,0,1):float3(1,0,0);
 float3 tangent=normalize(cross(up,n)),bitangent=cross(n,tangent);
 float alpha2=(Roughness+.001)*(Roughness+.001);
 float3 sum=0;float total=0;
 [loop] for(uint i=0;i<64;++i){
  float2 xi=float2(float(i)/64.0,float(reversebits(i))*2.3283064365386963e-10);
  float phi=6.28318530718*xi.x;
  float cosine=sqrt((1-xi.y)/(1+(alpha2-1)*xi.y));
  float sine=sqrt(max(0,1-cosine*cosine));
  float3 h=normalize(tangent*(cos(phi)*sine)+bitangent*(sin(phi)*sine)+n*cosine);
  float3 l=normalize(2*dot(n,h)*h-n);float weight=max(0,dot(n,l));
  if(weight>0){float4 v=Source.SampleLevel(LinearClamp,l,0);sum+=v.rgb*v.a*weight;total+=weight;}
 }
 Target[id]=float4(sum/max(total,1e-6),1);
})CS";
bool initialize(ID3D11Device* d){
 if(shader)return true;ComPtr<ID3DBlob> code;
 if(FAILED(D3DCompile(text,strlen(text),nullptr,nullptr,nullptr,"main","cs_5_0",D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&code,nullptr)))return false;
 if(FAILED(d->CreateComputeShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&shader)))return false;
 D3D11_BUFFER_DESC b{};b.ByteWidth=16;b.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
 if(FAILED(d->CreateBuffer(&b,nullptr,&constants))){shader.Reset();return false;}
 D3D11_SAMPLER_DESC s{};s.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;s.AddressU=s.AddressV=s.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;s.MaxLOD=D3D11_FLOAT32_MAX;
 if(FAILED(d->CreateSamplerState(&s,&sampler))){shader.Reset();return false;}return true;
}
}
ID3D11ShaderResourceView* PrefilterEnvironment(ID3D11DeviceContext* c,ID3D11ShaderResourceView* source){
 if(!source||c->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)return source;
 for(auto& e:cache){if(e.result.Get()==source)return source;if(e.source.Get()==source)return e.result.Get();}
 D3D11_SHADER_RESOURCE_VIEW_DESC view{};source->GetDesc(&view);if(view.ViewDimension!=D3D11_SRV_DIMENSION_TEXTURECUBE)return source;
 ComPtr<ID3D11Resource> resource;source->GetResource(&resource);ComPtr<ID3D11Texture2D> texture;if(FAILED(resource.As(&texture)))return source;
 D3D11_TEXTURE2D_DESC original{};texture->GetDesc(&original);
 // Static native environment assets only; dynamic probes require update tracking.
 if(original.BindFlags&(D3D11_BIND_RENDER_TARGET|D3D11_BIND_UNORDERED_ACCESS))return source;
 ComPtr<ID3D11Device> d;c->GetDevice(&d);if(!initialize(d.Get()))return source;
 D3D11_TEXTURE2D_DESC desc{};desc.Width=desc.Height=64;desc.MipLevels=7;desc.ArraySize=6;desc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;desc.SampleDesc.Count=1;desc.BindFlags=D3D11_BIND_SHADER_RESOURCE|D3D11_BIND_UNORDERED_ACCESS;desc.MiscFlags=D3D11_RESOURCE_MISC_TEXTURECUBE;
 ComPtr<ID3D11Texture2D> target;ComPtr<ID3D11ShaderResourceView> result;std::array<ComPtr<ID3D11UnorderedAccessView>,7> targets;
 if(FAILED(d->CreateTexture2D(&desc,nullptr,&target))||FAILED(d->CreateShaderResourceView(target.Get(),nullptr,&result)))return source;
 for(UINT i=0;i<7;++i){D3D11_UNORDERED_ACCESS_VIEW_DESC u{};u.Format=desc.Format;u.ViewDimension=D3D11_UAV_DIMENSION_TEXTURE2DARRAY;u.Texture2DArray.MipSlice=i;u.Texture2DArray.ArraySize=6;if(FAILED(d->CreateUnorderedAccessView(target.Get(),&u,&targets[i])))return source;}
 ComPtr<ID3D11ComputeShader> oldShader;std::array<ID3D11ClassInstance*,256> classes{};UINT count=256;c->CSGetShader(&oldShader,classes.data(),&count);
 ComPtr<ID3D11ShaderResourceView> oldInput;ComPtr<ID3D11UnorderedAccessView> oldOutput;ComPtr<ID3D11Buffer> oldBuffer;ComPtr<ID3D11SamplerState> oldSampler;
 c->CSGetShaderResources(0,1,&oldInput);c->CSGetUnorderedAccessViews(0,1,&oldOutput);c->CSGetConstantBuffers(0,1,&oldBuffer);c->CSGetSamplers(0,1,&oldSampler);
 c->CSSetShader(shader.Get(),nullptr,0);auto* b=constants.Get();c->CSSetConstantBuffers(0,1,&b);auto* s=sampler.Get();c->CSSetSamplers(0,1,&s);c->CSSetShaderResources(0,1,&source);
 for(UINT i=0;i<7;++i){struct Params{UINT size;float roughness;float pad[2];} p{64u>>i,float(i)/6,{0,0}};c->UpdateSubresource(constants.Get(),0,nullptr,&p,0,0);auto* u=targets[i].Get();c->CSSetUnorderedAccessViews(0,1,&u,nullptr);c->Dispatch((p.size+7)/8,(p.size+7)/8,6);}
 ID3D11UnorderedAccessView* none{};c->CSSetUnorderedAccessViews(0,1,&none,nullptr);
 c->CSSetShader(oldShader.Get(),classes.data(),count);auto* in=oldInput.Get();c->CSSetShaderResources(0,1,&in);auto* output=oldOutput.Get();c->CSSetUnorderedAccessViews(0,1,&output,nullptr);auto* buffer=oldBuffer.Get();c->CSSetConstantBuffers(0,1,&buffer);auto* state=oldSampler.Get();c->CSSetSamplers(0,1,&state);for(UINT i=0;i<count;++i)classes[i]->Release();
 cache.push_back({source,result});return cache.back().result.Get();
}
