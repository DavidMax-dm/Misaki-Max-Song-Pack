#include "../src/EyeHighlight/ShaderData.hpp"
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <iostream>
using Microsoft::WRL::ComPtr;
#include "GpuDrawFixture.hpp"
int main(){try{
 ComPtr<ID3D11Device>d;ComPtr<ID3D11DeviceContext>c;D3D_FEATURE_LEVEL level{};
 if(FAILED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&d,&level,&c)))return 1;
 fixture::Draw f(d.Get(),c.Get());
 for(auto& v:eye_highlight::shader_variants){
  ComPtr<ID3D11PixelShader>native,alt;
  if(FAILED(d->CreatePixelShader(v.nativeBytes,v.nativeSize,nullptr,&native)))return 2;
  if(FAILED(d->CreatePixelShader(v.bytes,v.size,nullptr,&alt)))return 3;
  ComPtr<ID3D11ShaderReflection>r;if(FAILED(D3DReflect(v.bytes,v.size,IID_PPV_ARGS(&r))))return 4;
  for(bool alphaMode : {false,true}){f.alphaMask=alphaMode;
  auto n=f.render(native.Get(),1,.5f), identity=f.render(alt.Get(),1,.5f);
  auto off=f.render(alt.Get(),0,.5f), glow=f.render(alt.Get(),2,.5f);
  auto dim=f.render(alt.Get(),.9f,.5f), smallGlow=f.render(alt.Get(),1.1f,.5f), hdr=f.render(alt.Get(),5,.5f);
  auto zeroSpec=f.render(native.Get(),1,0);
  auto noMask=f.render(alt.Get(),1,0), noMaskGlow=f.render(alt.Get(),8,0);
  for(int i=0;i<3;++i){
   if(alphaMode && std::abs(off[i]-zeroSpec[i])>0.0001f)return 11;
   if(std::abs(dim[i]-(off[i]+.9f*(identity[i]-off[i])))>.0001f)return 12;
   if(std::abs(n[i]-identity[i])>0.0001f)return 7;
   if(glow[i]<=identity[i] || off[i]>=identity[i] || dim[i]<=off[i] || dim[i]>=identity[i] || smallGlow[i]<=identity[i] || hdr[i]<=1.0f)return 8;
   if(std::abs(noMask[i]-noMaskGlow[i])>0.0001f)return 9;
  }
  std::cout<<"pixel native="<<n[0]<<" off="<<off[0]<<" glow="<<glow[0]<<'\n';
  }
  D3D11_SHADER_INPUT_BIND_DESC b{};
  ComPtr<ID3DBlob> asmText;
  if(FAILED(D3DDisassemble(v.bytes,v.size,0,nullptr,&asmText)))return 5;
  std::string text(static_cast<const char*>(asmText->GetBufferPointer()),asmText->GetBufferSize());
  if(text.find("cb13[1]")==std::string::npos && text.find("CB13[1]")==std::string::npos)return 5;
  D3D11_SHADER_DESC desc{};if(FAILED(r->GetDesc(&desc)))return 6;
  bool specularBound=false;
  for(UINT j=0;j<desc.BoundResources;++j)
   if(SUCCEEDED(r->GetResourceBindingDesc(j,&b)) && b.Type==D3D_SIT_TEXTURE && b.BindPoint==3)specularBound=true;
  if(!specularBound)return 6;
 }
 std::cout<<"PASS: native and modified shaders created on D3D11 WARP; specular t3 and control b13 bindings, default identity, high-only opacity and masked HDR emission verified\n";
return 0;
}catch(std::exception&e){std::cerr<<e.what();return 10;}
}
