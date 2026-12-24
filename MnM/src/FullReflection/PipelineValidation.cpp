#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <filesystem>
#include <fstream>
#include <vector>
#include <array>
#include <cmath>
#include <algorithm>
#include <cstdio>
#include "ReflectionMipFilter.hpp"
using Microsoft::WRL::ComPtr;
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 1;
 ComPtr<ID3D11Device> d;ComPtr<ID3D11DeviceContext> c;
 if(FAILED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&d,nullptr,&c)))return 2;
 ReflectionFilterInit(d.Get());ReflectionFilterSetLinearWorkingForValidation(true);
 std::ifstream file(std::filesystem::path(argv[1]),std::ios::binary);std::vector<char> bytes((std::istreambuf_iterator<char>(file)),{});if(bytes.empty())return 3;
 ComPtr<ID3D11PixelShader> ps;if(FAILED(d->CreatePixelShader(bytes.data(),bytes.size(),nullptr,&ps)))return 4;ReflectionFilterTrack(ps.Get());
 const char vsSource[]=R"VS(
cbuffer ScenarioParameters:register(b0){float4 Scenario;};
struct Output {float4 p:SV_POSITION;float3 n:NORMAL0;float4 uv:TEXCOORD0;float4 s0:TEXCOORD2;float4 s1:TEXCOORD3;float4 color:COLOR0;float4 spec:COLOR1;float4 color2:COLOR2;float3 view:TEXCOORD8;float3 base:TEXCOORD9;};
Output main(uint id:SV_VertexID){Output o=(Output)0;float2 uv=float2((id<<1)&2,id&2);o.p=float4(uv*float2(2,-2)+float2(-1,1),0,1);o.n=float3(0,0,1);o.uv=float4(uv,0,0);o.view=float3(0,0,1);o.base=1;o.s0.w=Scenario.x;return o;}
)VS";
 ComPtr<ID3DBlob> code;ComPtr<ID3D11VertexShader> vs;if(FAILED(D3DCompile(vsSource,sizeof(vsSource),nullptr,nullptr,nullptr,"main","vs_5_0",0,0,&code,nullptr))||FAILED(d->CreateVertexShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&vs)))return 5;
 auto makeTexture=[&](UINT size,DXGI_FORMAT format,UINT bind,const void* data,UINT pitch,ComPtr<ID3D11Texture2D>& texture){D3D11_TEXTURE2D_DESC td{};td.Width=td.Height=size;td.MipLevels=td.ArraySize=td.SampleDesc.Count=1;td.Format=format;td.BindFlags=bind;D3D11_SUBRESOURCE_DATA initial{data,pitch,0};return SUCCEEDED(d->CreateTexture2D(&td,data?&initial:nullptr,&texture));};
 float albedoValue[4]{.5f,.5f,.5f,.75f},maskValue[4]{1,1,1,1};ComPtr<ID3D11Texture2D> albedo,mask,source,target;
 if(!makeTexture(1,DXGI_FORMAT_R32G32B32A32_FLOAT,D3D11_BIND_SHADER_RESOURCE,albedoValue,16,albedo)||!makeTexture(1,DXGI_FORMAT_R32G32B32A32_FLOAT,D3D11_BIND_SHADER_RESOURCE,maskValue,16,mask))return 6;
 std::vector<unsigned short> mirror(64*64*4);for(size_t i=0;i<mirror.size();i+=4){mirror[i]=mirror[i+1]=mirror[i+2]=0x3800;mirror[i+3]=0x3c00;}
 if(!makeTexture(64,DXGI_FORMAT_R16G16B16A16_FLOAT,D3D11_BIND_SHADER_RESOURCE,mirror.data(),64*8,source)||!makeTexture(16,DXGI_FORMAT_R32G32B32A32_FLOAT,D3D11_BIND_RENDER_TARGET,nullptr,0,target))return 7;
 ComPtr<ID3D11ShaderResourceView> av,mv,sv;d->CreateShaderResourceView(albedo.Get(),nullptr,&av);d->CreateShaderResourceView(mask.Get(),nullptr,&mv);d->CreateShaderResourceView(source.Get(),nullptr,&sv);
 ComPtr<ID3D11RenderTargetView> rtv;if(FAILED(d->CreateRenderTargetView(target.Get(),nullptr,&rtv)))return 8;
 D3D11_TEXTURE2D_DESC desc{};target->GetDesc(&desc);desc.BindFlags=0;desc.Usage=D3D11_USAGE_STAGING;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ComPtr<ID3D11Texture2D> readback;if(FAILED(d->CreateTexture2D(&desc,nullptr,&readback)))return 9;
 std::array<std::array<float,4>,78> scene{};scene[3][3]=scene[7][3]=scene[11][3]=1;scene[12]={1,1,1,0};scene[23]={0,0,1,0};scene[54]={16,16,1.f/16,1.f/16};scene[37]={.2f,.2f,.2f,1};scene[39]=scene[37];
 std::array<std::array<float,4>,51> batch{};batch[28]={1,1,1,1};batch[32]={0,0,0,1};
 std::array<std::array<float,4>,14> npr{};npr[8][0]=1;
 std::array<UINT,4> flags{0,0,0,4};
 auto makeBuffer=[&](UINT size,const void* data,ComPtr<ID3D11Buffer>& b){D3D11_BUFFER_DESC bd{};bd.ByteWidth=size;bd.BindFlags=D3D11_BIND_CONSTANT_BUFFER;D3D11_SUBRESOURCE_DATA init{data,0,0};return SUCCEEDED(d->CreateBuffer(&bd,&init,&b));};
 ComPtr<ID3D11Buffer> fb,sc,ba,np;if(!makeBuffer(sizeof(flags),flags.data(),fb)||!makeBuffer(sizeof(scene),scene.data(),sc)||!makeBuffer(sizeof(batch),batch.data(),ba)||!makeBuffer(sizeof(npr),npr.data(),np))return 10;
 ID3D11Buffer* buffers[]{fb.Get(),sc.Get(),ba.Get(),nullptr,np.Get()};c->PSSetConstantBuffers(0,5,buffers);
 D3D11_SAMPLER_DESC sd{};sd.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;sd.AddressU=sd.AddressV=sd.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;sd.MaxLOD=D3D11_FLOAT32_MAX;ComPtr<ID3D11SamplerState> sampler;if(FAILED(d->CreateSamplerState(&sd,&sampler)))return 11;
 std::array<ID3D11SamplerState*,16> samplers;samplers.fill(sampler.Get());c->PSSetSamplers(0,16,samplers.data());
 D3D11_RASTERIZER_DESC raster{};raster.FillMode=D3D11_FILL_SOLID;raster.CullMode=D3D11_CULL_NONE;ComPtr<ID3D11RasterizerState> rs;d->CreateRasterizerState(&raster,&rs);c->RSSetState(rs.Get());
 D3D11_VIEWPORT viewport{0,0,16,16,0,1};c->RSSetViewports(1,&viewport);auto* render=rtv.Get();c->OMSetRenderTargets(1,&render,nullptr);c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);c->VSSetShader(vs.Get(),nullptr,0);c->PSSetShader(ps.Get(),nullptr,0);
 std::array<float,4> scenario{};ComPtr<ID3D11Buffer> scenarioBuffer;if(!makeBuffer(16,scenario.data(),scenarioBuffer))return 14;auto* vsConstant=scenarioBuffer.Get();c->VSSetConstantBuffers(0,1,&vsConstant);
 for(UINT colorMode=0;colorMode<3;++colorMode)for(UINT fogCase=0;fogCase<3;++fogCase)for(UINT bumpCase=0;bumpCase<2;++bumpCase){
  float fogWeight=fogCase?.5f:0.f;scenario[0]=fogWeight;c->UpdateSubresource(scenarioBuffer.Get(),0,nullptr,scenario.data(),0,0);
  flags[0]=colorMode==2?32:0;flags[1]=fogCase==2?2:0;flags[3]=(colorMode<<2)|(bumpCase?(1u<<8):0);c->UpdateSubresource(fb.Get(),0,nullptr,flags.data(),0,0);
 for(UINT colorCase=0;colorCase<2;++colorCase){
  float baseValue=colorCase?.25f:.5f,mirrorValue=colorCase?.75f:.5f,alpha=colorCase?.25f:.75f;
  batch[28]={baseValue,baseValue,baseValue,alpha};albedoValue[0]=albedoValue[1]=albedoValue[2]=baseValue;albedoValue[3]=alpha;c->UpdateSubresource(albedo.Get(),0,nullptr,albedoValue,16,0);
  for(size_t i=0;i<mirror.size();i+=4)mirror[i]=mirror[i+1]=mirror[i+2]=colorCase?0x3a00:0x3800;
  c->UpdateSubresource(source.Get(),0,nullptr,mirror.data(),64*8,0);ReflectionFilterInvalidate();
 for(float roughness:{0.f,.5f,1.f})for(float f0:{0.f,.5f,1.f}){
  batch[31][0]=1-roughness;batch[33]={0,f0,0,0};c->UpdateSubresource(ba.Get(),0,nullptr,batch.data(),0,0);
  std::array<ID3D11ShaderResourceView*,16> views{};views[0]=av.Get();views[1]=mv.Get();views[2]=av.Get();views[3]=mv.Get();views[15]=sv.Get();c->PSSetShaderResources(0,16,views.data());
  float clear[4]{};c->ClearRenderTargetView(rtv.Get(),clear);c->Draw(3,0);c->CopyResource(readback.Get(),target.Get());D3D11_MAPPED_SUBRESOURCE mapped{};if(FAILED(c->Map(readback.Get(),0,D3D11_MAP_READ,0,&mapped)))return 12;
  auto* pixel=reinterpret_cast<float*>(static_cast<char*>(mapped.pData)+8*mapped.RowPitch)+8*4;
  float phase=std::abs(roughness*(.0175f-1.5708f)*.1592f+.25f);phase-=std::floor(phase);
  float weight=std::clamp(f0*(1-std::cos(6.2832f*phase)),0.f,1.f);
  float mixed=(1-weight)*std::pow(baseValue,2.2f)+weight*std::pow(mirrorValue,2.2f);
  float expected=std::pow((1-fogWeight)*mixed+fogWeight*std::pow(.2f,2.2f),1.f/2.2f);
  bool ok=std::isfinite(pixel[0])&&std::abs(pixel[0]-expected)<.003f&&std::abs(pixel[1]-expected)<.003f&&std::abs(pixel[2]-expected)<.003f&&std::abs(pixel[3]-alpha)<1e-6f;
  if(!ok)std::fprintf(stderr,"rough=%g F0=%g pixel=%g,%g,%g,%g\n",roughness,f0,pixel[0],pixel[1],pixel[2],pixel[3]);c->Unmap(readback.Get(),0);if(!ok)return 13;
 }
 }
 }
 scenario[0]=0;c->UpdateSubresource(scenarioBuffer.Get(),0,nullptr,scenario.data(),0,0);
 flags={0,0,0,4};c->UpdateSubresource(fb.Get(),0,nullptr,flags.data(),0,0);
 scene[12]={0,0,0,0};scene[25]={1,1,1,0};c->UpdateSubresource(sc.Get(),0,nullptr,scene.data(),0,0);batch[32]={.25f,.25f,.25f,0};
 for(float roughness:{.1f,.5f,1.f})for(float f0:{0.f,.5f,1.f}){
  batch[31][0]=1-roughness;batch[33]={0,f0,0,0};c->UpdateSubresource(ba.Get(),0,nullptr,batch.data(),0,0);
  c->Draw(3,0);c->CopyResource(readback.Get(),target.Get());D3D11_MAPPED_SUBRESOURCE mapped{};if(FAILED(c->Map(readback.Get(),0,D3D11_MAP_READ,0,&mapped)))return 15;
  auto* pixel=reinterpret_cast<float*>(static_cast<char*>(mapped.pData)+8*mapped.RowPitch)+8*4;
  float a2=(roughness+.001f)*(roughness+.001f),den=1+(a2-1);float lobe=a2/(3.141592653589793f*den*den*4);
  float expected=std::pow(.25f*f0*lobe,1.f/2.2f);bool ok=std::isfinite(pixel[0])&&std::abs(pixel[0]-expected)<.003f&&std::abs(pixel[1]-expected)<.003f&&std::abs(pixel[2]-expected)<.003f&&std::abs(pixel[3]-.25f)<1e-6f;
  if(!ok)std::fprintf(stderr,"GGX rough=%g F0=%g expected=%g got=%g\n",roughness,f0,expected,pixel[0]);c->Unmap(readback.Get(),0);if(!ok)return 16;
 }
 std::puts("PASS: 324 FLOOR composition cases and 9 direct GGX draw cases, alpha preserved");return 0;
}
