#include "../Runtime.inl"
using namespace mnm_rim;
#include <d3dcompiler.h>
#include <iostream>
#pragma comment(lib,"d3dcompiler.lib")
#define OK(expr) if(FAILED(expr)){std::cerr<<"failed "<<__LINE__;return 1;}
int main(){
 ComPtr<ID3D11DeviceContext> c;
 OK(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&render_device,nullptr,&c))
 auto d=render_device.Get();
 std::string code; if(!xr::contents("generated/bloom.cso",code))return 2;
 OK(d->CreatePixelShader(code.data(),code.size(),nullptr,&bloom.composite))
 ComPtr<ID3DBlob> vs,ps;
 const char* src=R"(
 struct V{float4 p:SV_POSITION;float4 uv:TEXCOORD0;};
 V vert(uint i:SV_VertexID){V v; v.uv=float4((i<<1)&2,i&2,0,0);v.p=float4(v.uv.xy*float2(2,-2)+float2(-1,1),0,1);return v;}
 void frag(V v,out float4 a:SV_Target0,out float4 b:SV_Target1){a=0;b=float4(abs(v.p.x-64)<2&&abs(v.p.y-64)<2?1:0,0,0,.0084);}
 )";
 OK(D3DCompile(src,strlen(src),nullptr,nullptr,nullptr,"vert","vs_5_0",0,0,&vs,nullptr))
 OK(D3DCompile(src,strlen(src),nullptr,nullptr,nullptr,"frag","ps_5_0",0,0,&ps,nullptr))
 ComPtr<ID3D11VertexShader> vertex;ComPtr<ID3D11PixelShader> pixel;
 OK(d->CreateVertexShader(vs->GetBufferPointer(),vs->GetBufferSize(),nullptr,&vertex))
 OK(d->CreatePixelShader(ps->GetBufferPointer(),ps->GetBufferSize(),nullptr,&pixel))
 c->VSSetShader(vertex.Get(),nullptr,0);c->PSSetShader(pixel.Get(),nullptr,0);
 c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
 D3D11_VIEWPORT vp{0,0,128,128,0,1};c->RSSetViewports(1,&vp);
 D3D11_TEXTURE2D_DESC td{128,128,1,1,DXGI_FORMAT_R16G16B16A16_FLOAT,{1,0},D3D11_USAGE_DEFAULT,D3D11_BIND_RENDER_TARGET,0,0};
 ComPtr<ID3D11Texture2D> hdr,z,scene,result,read;
 ComPtr<ID3D11RenderTargetView> rt,final,blackView;ComPtr<ID3D11DepthStencilView> depth;
 OK(d->CreateTexture2D(&td,nullptr,&hdr)) OK(d->CreateRenderTargetView(hdr.Get(),nullptr,&rt))
 td.Format=DXGI_FORMAT_D32_FLOAT;td.BindFlags=D3D11_BIND_DEPTH_STENCIL;
 OK(d->CreateTexture2D(&td,nullptr,&z)) OK(d->CreateDepthStencilView(z.Get(),nullptr,&depth))
 c->ClearDepthStencilView(depth.Get(),D3D11_CLEAR_DEPTH,1,0);
 c->OMSetRenderTargets(1,rt.GetAddressOf(),depth.Get());
 xr::enabled=true;xr::state[16]=2;xr::state[17]=8;
 {BloomBinding b;b.capture(c.Get());if(!b.c)return 3;c->Draw(3,0);}
 ID3D11RenderTargetView* rtCheck[2]{};c->OMGetRenderTargets(2,rtCheck,nullptr);
 if(rtCheck[0]!=rt.Get()||rtCheck[1])return 4;rtCheck[0]->Release();
 td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;
 OK(d->CreateTexture2D(&td,nullptr,&scene)) OK(d->CreateTexture2D(&td,nullptr,&result))
 OK(d->CreateRenderTargetView(scene.Get(),nullptr,&blackView)) OK(d->CreateRenderTargetView(result.Get(),nullptr,&final))
 float clear[]={0,0,0,1};c->ClearRenderTargetView(blackView.Get(),clear);
 c->OMSetRenderTargets(1,final.GetAddressOf(),nullptr);
 ComPtr<ID3D11ShaderResourceView> srv;OK(d->CreateShaderResourceView(scene.Get(),nullptr,&srv))
 c->PSSetShaderResources(0,1,srv.GetAddressOf());
 D3D11_SAMPLER_DESC sd{};sd.Filter=D3D11_FILTER_MIN_MAG_MIP_LINEAR;sd.AddressU=sd.AddressV=sd.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;sd.MaxLOD=100;
 OK(d->CreateSamplerState(&sd,&mask_sampler)) c->PSSetSamplers(0,1,mask_sampler.GetAddressOf());
 D3D11_BUFFER_DESC bd{};bd.ByteWidth=sizeof(xr::Data);bd.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
 OK(d->CreateBuffer(&bd,nullptr,&params)) c->UpdateSubresource(params.Get(),0,nullptr,xr::state.data(),0,0);
 {BloomBinding b;b.compose(c.Get(),pixel.Get());if(!b.c)return 5;c->Draw(3,0);}
 ComPtr<ID3D11PixelShader> check;c->PSGetShader(&check,nullptr,nullptr);
 ComPtr<ID3D11ShaderResourceView> saved;c->PSGetShaderResources(124,1,&saved);
 if(check!=pixel||saved||bloom.ready)return 6;
 td.Usage=D3D11_USAGE_STAGING;td.BindFlags=0;td.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
 OK(d->CreateTexture2D(&td,nullptr,&read)) c->CopyResource(read.Get(),result.Get());
 D3D11_MAPPED_SUBRESOURCE map{};OK(c->Map(read.Get(),0,D3D11_MAP_READ,0,&map))
 auto row=(unsigned char*)map.pData+64*map.RowPitch;
 std::cout<<"Red center/halo/background "<<int(row[256])<<" "<<int(row[280])<<" "<<int(row[0])<<"\n";
 bool pass=row[256]>0&&row[280]>0&&!row[281]&&!row[0];c->Unmap(read.Get(),0);if(!pass)return 7;
 if(!xr::contents("generated/fade.cso",code))return 8;
 OK(d->CreatePixelShader(code.data(),code.size(),nullptr,&bloom.beforeFade))
 ComPtr<ID3D11Buffer> tone;bd.ByteWidth=112;
 OK(d->CreateBuffer(&bd,nullptr,&tone))
 c->PSSetConstantBuffers(1,1,tone.GetAddressOf());
 active=true;resources_ready=true;fadePasses[pixel.Get()]=pixel;
 for(bool early:{true,false}){
  for(float a:{0.f,.5f,1.f}){
   float data[28]{};data[7]=a;
   c->UpdateSubresource(tone.Get(),0,nullptr,data,0,0);
   bloom.ready=true;
   if(!early){bloom.saveTone(c.Get());data[7]=0;c->UpdateSubresource(tone.Get(),0,nullptr,data,0,0);}
   if(early){DrawScope scope(c.Get(),true);if(!scope.binding.c)return 9;c->Draw(3,0);}
   else{BloomBinding scope;scope.compose(c.Get(),pixel.Get());if(!scope.c)return 10;c->Draw(3,0);}
   {BloomBinding second;second.compose(c.Get(),pixel.Get());if(second.c)return 11;}
   c->CopyResource(read.Get(),result.Get());OK(c->Map(read.Get(),0,D3D11_MAP_READ,0,&map))
   row=(unsigned char*)map.pData+64*map.RowPitch;
   int red=row[256],peak=0;
   for(int y=0;y<128;y++)for(int x=0;x<128;x++)peak=std::max(peak,int(((unsigned char*)map.pData)[map.RowPitch*y+x*4]));
   c->Unmap(read.Get(),0);
   std::cout<<(early?"Sekai":"Native")<<" fade="<<a<<" center="<<red<<" peak="<<peak<<"\n";
   if(std::abs(red-(1-a)*28)>1||(a==1&&peak))return 12;
  }
 }
 for(int mode:{0,1,2}){
  float data[28]{};data[4]=.25f;data[5]=.5f;data[6]=.75f;data[7]=1;data[11]=float(mode);
  c->UpdateSubresource(tone.Get(),0,nullptr,data,0,0);bloom.ready=true;
  {DrawScope scope(c.Get(),true);if(!scope.binding.c)return 13;c->Draw(3,0);}
  c->CopyResource(read.Get(),result.Get());OK(c->Map(read.Get(),0,D3D11_MAP_READ,0,&map))
  row=(unsigned char*)map.pData+64*map.RowPitch;
  int red=row[256],green=row[257],blue=row[258];c->Unmap(read.Get(),0);
  std::cout<<"mode="<<mode<<" RGB "<<red<<" "<<green<<" "<<blue<<"\n";
  if(std::abs(red-(mode==0?64:mode==1?7:92))>1||green!=(mode==1?0:128)||blue!=(mode==1?0:191))return 14;
 }
 for(auto entry:{"visible","addHalo"}){
  if(!xr::contents(std::string("generated/")+entry+".cso",code))return 15;
  auto& passShader=entry[0]=='v'?bloom.visible:bloom.addHalo;
  OK(d->CreatePixelShader(code.data(),code.size(),nullptr,&passShader))
 }
 D3D11_BLEND_DESC blend{};
 blend.RenderTarget[0]={TRUE,D3D11_BLEND_ONE,D3D11_BLEND_ONE,D3D11_BLEND_OP_ADD,D3D11_BLEND_ZERO,D3D11_BLEND_ONE,D3D11_BLEND_OP_ADD,7};
 OK(d->CreateBlendState(&blend,&bloom.plus))
 td.Format=DXGI_FORMAT_R32_FLOAT;td.BindFlags=D3D11_BIND_SHADER_RESOURCE;td.Usage=D3D11_USAGE_DEFAULT;td.CPUAccessFlags=0;
 ComPtr<ID3D11Texture2D> depthTex;OK(d->CreateTexture2D(&td,nullptr,&depthTex))
 OK(d->CreateShaderResourceView(depthTex.Get(),nullptr,&bloom.sceneZ))
 tonePasses[pixel.Get()]=pixel;
 float noFade[28]{};c->UpdateSubresource(tone.Get(),0,nullptr,noFade,0,0);
 for(int edge:{128,68,0}){
  std::vector<float> depths(128*128);
  for(int i=0;i<128*128;i++)depths[i]=i%128>=edge?.066f:.0084f;
  c->UpdateSubresource(depthTex.Get(),0,nullptr,depths.data(),512,0);
  c->ClearRenderTargetView(final.Get(),clear);bloom.ready=true;
  afterTone(c.Get(),[](ID3D11DeviceContext* ctx,UINT,UINT){ctx->Draw(3,0);},0);
  if(bloom.ready)return 16;
  c->CopyResource(read.Get(),result.Get());OK(c->Map(read.Get(),0,D3D11_MAP_READ,0,&map))
  row=(unsigned char*)map.pData+64*map.RowPitch;
  int center=row[256],side=row[280];c->Unmap(read.Get(),0);
  std::cout<<"occluder "<<edge<<" center="<<center<<" side="<<side<<"\n";
  if((center>0)!=(edge!=0)||(side>0)!=(edge==128))return 17;
 }
 // Foreground alpha with depth test enabled and no depth writes.
 std::vector<float> flat(128*128,.0084f);c->UpdateSubresource(depthTex.Get(),0,nullptr,flat.data(),512,0);
 D3D11_DEPTH_STENCIL_DESC ro{};ro.DepthEnable=TRUE;ro.DepthFunc=D3D11_COMPARISON_ALWAYS;
 ComPtr<ID3D11DepthStencilState> readonly;OK(d->CreateDepthStencilState(&ro,&readonly))
 blend.RenderTarget[0].SrcBlend=D3D11_BLEND_SRC_ALPHA;blend.RenderTarget[0].DestBlend=D3D11_BLEND_INV_SRC_ALPHA;
 ComPtr<ID3D11BlendState> alpha;OK(d->CreateBlendState(&blend,&alpha))
 blend.RenderTarget[0].SrcBlend=D3D11_BLEND_ZERO;
 OK(d->CreateBlendState(&blend,&bloom.transBlend))
 for(int i=0;i<=2;i++){
  auto source=std::string("float4 main():SV_Target{return float4(0,0,0,")+std::to_string(i*.5)+");}";
  ComPtr<ID3DBlob> bytes;OK(D3DCompile(source.data(),source.size(),nullptr,nullptr,nullptr,"main","ps_5_0",0,0,&bytes,nullptr))
  ComPtr<ID3D11PixelShader> fg;OK(d->CreatePixelShader(bytes->GetBufferPointer(),bytes->GetBufferSize(),nullptr,&fg))
  c->OMSetRenderTargets(1,rt.GetAddressOf(),depth.Get());c->OMSetDepthStencilState(readonly.Get(),0);
  c->PSSetShader(fg.Get(),nullptr,0);c->OMSetBlendState(alpha.Get(),nullptr,~0u);
  bloom.ready=true;float white[4]={1,1,1,1};c->ClearRenderTargetView(bloom.transRT.Get(),white);
  recordTransmission(c.Get(),[&]{c->Draw(3,0);});
  c->OMSetRenderTargets(1,final.GetAddressOf(),nullptr);c->OMSetBlendState(nullptr,nullptr,~0u);
  c->PSSetShader(pixel.Get(),nullptr,0);c->ClearRenderTargetView(final.Get(),clear);
  afterTone(c.Get(),[](ID3D11DeviceContext* ctx,UINT,UINT){ctx->Draw(3,0);},0);
  c->CopyResource(read.Get(),result.Get());OK(c->Map(read.Get(),0,D3D11_MAP_READ,0,&map))
  int red=((unsigned char*)map.pData)[64*map.RowPitch+256];c->Unmap(read.Get(),0);
  std::cout<<"foreground alpha "<<i*.5<<" red="<<red<<"\n";
  if(i==0?red!=28:i==1?(red<13||red>15):red!=0)return 21;
 }
 td.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;
 td.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;
 ComPtr<ID3D11Texture2D> surfaces[2];ComPtr<ID3D11RenderTargetView> views[2];
 ComPtr<ID3D11ShaderResourceView> mainScene;
 for(int i=0;i<2;i++){
  td.Width=i?1920:2048;td.Height=i?1088:1024;
  OK(d->CreateTexture2D(&td,nullptr,&surfaces[i]))
  OK(d->CreateRenderTargetView(surfaces[i].Get(),nullptr,&views[i]))
 }
 OK(d->CreateShaderResourceView(surfaces[1].Get(),nullptr,&mainScene))
 c->PSSetShaderResources(0,1,mainScene.GetAddressOf());
 ID3D11Texture2D* retained=nullptr;
 for(int order:{0,1,0,1}){
  frame();
  for(int i:{order,1-order}){
   selectCapture(views[i].Get());
   if(!bloom.prepare(c.Get(),views[i].Get()))return 18;
  }
  selectToneInput(c.Get());
  if(!bloom.ready||bloom.width!=1920||bloom.height!=1088||spareBloom.width!=2048||
     bloom.input==spareBloom.input||(retained&&retained!=bloom.texture.Get()))return 19;
  retained=bloom.texture.Get();
 }
 std::cout<<"PASS alternating auxiliary and primary targets\n";
 return 0;
}

