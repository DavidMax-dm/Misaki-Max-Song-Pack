#pragma once
#include <array>
#include <cmath>
#include <stdexcept>
#include <cstring>
namespace fixture {
inline void ok(HRESULT h){if(FAILED(h))throw std::runtime_error("D3D11 fixture failed");}
struct Draw {
 bool alphaMask=false;
 ID3D11Device* d;ID3D11DeviceContext* c;
 ComPtr<ID3D11Texture2D> target,staging;
 ComPtr<ID3D11RenderTargetView> rtv;
 ComPtr<ID3D11VertexShader> vs;
 ComPtr<ID3D11Buffer> cb[5],control;
 ComPtr<ID3D11ShaderResourceView> white,cube;
 ComPtr<ID3D11SamplerState> sampler;
 ComPtr<ID3D11RasterizerState> raster;
 explicit Draw(ID3D11Device* device,ID3D11DeviceContext* context):d(device),c(context){
  const char* source=R"(
struct O {float4 p:SV_POSITION;float3 n:NORMAL0;float4 t0:TEXCOORD0;float4 t1:TEXCOORD1;float4 t2:TEXCOORD2;float2 t3:TEXCOORD3;float4 n1:NORMAL1;float4 n2:NORMAL2;float4 p1:POSITION1;float4 col0:COLOR0;float4 col1:COLOR1;};
O main(uint id:SV_VertexID){O o=(O)0;o.p=float4((id==1?3:-1),(id==2?3:-1),0,1);o.n=float3(0,0,1);o.t0=.5;o.t1=float4(0,0,1,1);o.t2=float4(0,0,0,0);o.t3=float2(1,1);o.n1=float4(0,0,1,0);o.n2=float4(0,0,1,0);o.p1=float4(.001,.001,.01,1);o.col0=float4(0,0,0,.2);o.col1=float4(.1,.1,.1,1);return o;})";
  ComPtr<ID3DBlob> code,error;ok(D3DCompile(source,std::strlen(source),nullptr,nullptr,nullptr,"main","vs_5_0",0,0,&code,&error));ok(d->CreateVertexShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&vs));
  D3D11_TEXTURE2D_DESC td{};td.Width=td.Height=td.MipLevels=td.ArraySize=1;td.Format=DXGI_FORMAT_R32G32B32A32_FLOAT;td.SampleDesc.Count=1;td.Usage=D3D11_USAGE_DEFAULT;td.BindFlags=D3D11_BIND_RENDER_TARGET;
  ok(d->CreateTexture2D(&td,nullptr,&target));ok(d->CreateRenderTargetView(target.Get(),nullptr,&rtv));td.Usage=D3D11_USAGE_STAGING;td.BindFlags=0;td.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ok(d->CreateTexture2D(&td,nullptr,&staging));
  for(int i=0;i<5;++i){std::array<float,64*4> data{};
   if(i==1){for(int reg=0;reg<30;++reg)for(int v=0;v<3;++v)data[reg*4+v]=.2f;data[16*4]=data[16*4+1]=data[16*4+2]=1;}
   if(i==2){for(int reg:{4,7,10,13,16,19})for(int j=0;j<3;++j)data[(reg+j)*4+j]=1;for(int j=0;j<3;++j)data[28*4+j]=1;data[30*4+3]=1;}
   if(i==4){data[0]=1;data[3]=1;data[7*4+1]=1;}
   D3D11_BUFFER_DESC b{};b.ByteWidth=sizeof(data);b.Usage=D3D11_USAGE_IMMUTABLE;b.BindFlags=D3D11_BIND_CONSTANT_BUFFER;D3D11_SUBRESOURCE_DATA init{data.data(),0,0};ok(d->CreateBuffer(&b,&init,&cb[i]));
  }
  D3D11_BUFFER_DESC b{};b.ByteWidth=16;b.BindFlags=D3D11_BIND_CONSTANT_BUFFER;b.Usage=D3D11_USAGE_DEFAULT;ok(d->CreateBuffer(&b,nullptr,&control));
  white=texture(.2f,1,false);cube=texture(.2f,1,true);
  D3D11_SAMPLER_DESC sd{};sd.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;sd.AddressU=sd.AddressV=sd.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;sd.MaxLOD=D3D11_FLOAT32_MAX;ok(d->CreateSamplerState(&sd,&sampler));
  D3D11_RASTERIZER_DESC rd{};rd.FillMode=D3D11_FILL_SOLID;rd.CullMode=D3D11_CULL_NONE;rd.DepthClipEnable=TRUE;ok(d->CreateRasterizerState(&rd,&raster));
 }
 ComPtr<ID3D11ShaderResourceView> texture(float rgb,float alpha,bool isCube){
  float pixel[4]{rgb,rgb,rgb,alpha};D3D11_TEXTURE2D_DESC t{};t.Width=t.Height=t.MipLevels=1;t.ArraySize=isCube?6:1;t.Format=DXGI_FORMAT_R32G32B32A32_FLOAT;t.SampleDesc.Count=1;t.Usage=D3D11_USAGE_IMMUTABLE;t.BindFlags=D3D11_BIND_SHADER_RESOURCE;t.MiscFlags=isCube?D3D11_RESOURCE_MISC_TEXTURECUBE:0;
  D3D11_SUBRESOURCE_DATA data[6];for(auto& v:data)v={pixel,16,0};ComPtr<ID3D11Texture2D> tx;ok(d->CreateTexture2D(&t,data,&tx));ComPtr<ID3D11ShaderResourceView> view;ok(d->CreateShaderResourceView(tx.Get(),nullptr,&view));return view;
 }
 std::array<float,4> render(ID3D11PixelShader* ps,float strength,float mask){
  auto spec=alphaMask?texture(1.0f,mask,false):texture(mask,1.0f,false);float clear[4]{};auto r=rtv.Get();c->ClearRenderTargetView(r,clear);c->OMSetRenderTargets(1,&r,nullptr);D3D11_VIEWPORT vp{0,0,1,1,0,1};c->RSSetViewports(1,&vp);c->RSSetState(raster.Get());c->IASetInputLayout(nullptr);c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);c->VSSetShader(vs.Get(),nullptr,0);c->PSSetShader(ps,nullptr,0);
  ID3D11Buffer* buffers[5];for(int i=0;i<5;++i)buffers[i]=cb[i].Get();c->VSSetConstantBuffers(0,5,buffers);c->PSSetConstantBuffers(0,5,buffers);float p[4]{strength,0,0,0};c->UpdateSubresource(control.Get(),0,nullptr,p,0,0);auto b=control.Get();c->PSSetConstantBuffers(13,1,&b);
  ID3D11ShaderResourceView* views[20]{};views[0]=white.Get();views[3]=spec.Get();for(int i:{5,9,10,12})views[i]=cube.Get();views[16]=views[19]=white.Get();c->PSSetShaderResources(0,20,views);ID3D11SamplerState* sams[13];for(auto& v:sams)v=sampler.Get();c->PSSetSamplers(0,13,sams);c->Draw(3,0);c->OMSetRenderTargets(0,nullptr,nullptr);c->CopyResource(staging.Get(),target.Get());D3D11_MAPPED_SUBRESOURCE map{};ok(c->Map(staging.Get(),0,D3D11_MAP_READ,0,&map));std::array<float,4> pixel;std::memcpy(pixel.data(),map.pData,16);c->Unmap(staging.Get(),0);for(float x:pixel)if(!std::isfinite(x))throw std::runtime_error("nonfinite shader output");if(pixel[3]!=1)throw std::runtime_error("eyeball alpha changed/no draw");return pixel;
 }
};
}
