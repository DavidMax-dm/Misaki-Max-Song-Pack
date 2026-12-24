#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <vector>
#include <cstdio>
#include <cmath>
#include "ReflectionMipFilter.hpp"
using Microsoft::WRL::ComPtr;
int main(){
 ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;
 if(FAILED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,nullptr,&context)))return 1;
 
 ReflectionFilterInit(device.Get());
 
 const char src[]="float4 main():SV_TARGET{return 1;}";ComPtr<ID3DBlob> code;ComPtr<ID3D11PixelShader> ps;
 if(FAILED(D3DCompile(src,sizeof(src),nullptr,nullptr,nullptr,"main","ps_5_0",0,0,&code,nullptr))||FAILED(device->CreatePixelShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&ps)))return 2;
 ReflectionFilterTrack(ps.Get());context->PSSetShader(ps.Get(),nullptr,0);
 D3D11_TEXTURE2D_DESC desc{};desc.Width=desc.Height=64;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
 std::vector<unsigned short> pixels(64*64*4);for(size_t i=0;i<pixels.size();i+=4){pixels[i]=0x3800;pixels[i+1]=0x3400;pixels[i+2]=0x3000;pixels[i+3]=0x3c00;}
 D3D11_SUBRESOURCE_DATA data{pixels.data(),64*8,0};ComPtr<ID3D11Texture2D> texture;ComPtr<ID3D11ShaderResourceView> view;
 if(FAILED(device->CreateTexture2D(&desc,&data,&texture))||FAILED(device->CreateShaderResourceView(texture.Get(),nullptr,&view)))return 3;
 auto* input=view.Get();context->PSSetShaderResources(15,1,&input);
 ComPtr<ID3D11ShaderResourceView> result;context->PSGetShaderResources(15,1,&result);
 if(result.Get()==input)return 4;
 // Switching away must restore the original SRV; returning to the receiver
 // must work even if the engine does not rebind texture slot 15.
 context->PSSetShader(nullptr,nullptr,0);
 ComPtr<ID3D11ShaderResourceView> raw;context->PSGetShaderResources(15,1,&raw);
 if(raw.Get()!=input)return 11;
 context->PSSetShader(ps.Get(),nullptr,0);
 ComPtr<ID3D11ShaderResourceView> rebound;context->PSGetShaderResources(15,1,&rebound);
 if(rebound.Get()!=result.Get())return 12;
 ComPtr<ID3D11Resource> resource;result->GetResource(&resource);ComPtr<ID3D11Texture2D> filtered;resource.As(&filtered);filtered->GetDesc(&desc);
 if(desc.MipLevels!=7||desc.Width!=64||desc.Height!=64)return 5;
 desc.BindFlags=0;desc.Usage=D3D11_USAGE_STAGING;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ComPtr<ID3D11Texture2D> readback;
 if(FAILED(device->CreateTexture2D(&desc,nullptr,&readback)))return 6;
 context->CopyResource(readback.Get(),filtered.Get());
 for(UINT i=0;i<7;++i){D3D11_MAPPED_SUBRESOURCE mapped{};if(FAILED(context->Map(readback.Get(),i,D3D11_MAP_READ,0,&mapped)))return 7;
  auto* p=static_cast<unsigned short*>(mapped.pData);bool ok=p[0]==0x3800&&p[1]==0x3400&&p[2]==0x3000&&p[3]==0x3c00;context->Unmap(readback.Get(),i);if(!ok)return 8;}
 // Two source rows become one bright row after downsampling. The vertical
 // five-tap pass must use a full destination texel, not an original texel.
 for(UINT y=0;y<64;++y)for(UINT x=0;x<64;++x){size_t i=(y*64+x)*4;
  pixels[i]=(y==32||y==33)?0x3c00:0;pixels[i+1]=pixels[i+2]=0;pixels[i+3]=0x3c00;}
 context->UpdateSubresource(texture.Get(),0,nullptr,pixels.data(),64*8,0);
 ReflectionFilterInvalidate();context->PSSetShaderResources(15,1,&input);context->CopyResource(readback.Get(),filtered.Get());
 D3D11_MAPPED_SUBRESOURCE stripe{};if(FAILED(context->Map(readback.Get(),1,D3D11_MAP_READ,0,&stripe)))return 13;
 auto bits=*reinterpret_cast<unsigned short*>(static_cast<unsigned char*>(stripe.pData)+16*stripe.RowPitch);
 float stripeValue=std::ldexp(float((bits&1023)+1024),int((bits>>10)&31)-25);
 context->Unmap(readback.Get(),1);if(std::abs(stripeValue-0.292081743478775f)>0.001f)return 14;
 for(size_t i=3;i<pixels.size();i+=4)pixels[i]=0;
 context->UpdateSubresource(texture.Get(),0,nullptr,pixels.data(),64*8,0);
 ReflectionFilterInvalidate();context->PSSetShaderResources(15,1,&input);
 context->CopyResource(readback.Get(),filtered.Get());
 D3D11_MAPPED_SUBRESOURCE empty{};if(FAILED(context->Map(readback.Get(),6,D3D11_MAP_READ,0,&empty)))return 9;
 auto* p=static_cast<unsigned short*>(empty.pData);bool zero=p[0]==0&&p[1]==0&&p[2]==0&&p[3]==0;context->Unmap(readback.Get(),6);if(!zero)return 10;
 for(size_t i=0;i<pixels.size();i+=4){pixels[i]=0x3800;pixels[i+1]=0x3400;pixels[i+2]=0x3000;pixels[i+3]=0x3c00;}
 context->UpdateSubresource(texture.Get(),0,nullptr,pixels.data(),64*8,0);
 ReflectionFilterSetLinearWorkingForValidation(true);context->PSSetShaderResources(15,1,&input);context->CopyResource(readback.Get(),filtered.Get());
 for(UINT mip=0;mip<7;++mip){
  D3D11_MAPPED_SUBRESOURCE mapped{};if(FAILED(context->Map(readback.Get(),mip,D3D11_MAP_READ,0,&mapped)))return 15;
  auto* q=static_cast<unsigned short*>(mapped.pData);auto decodeHalf=[](unsigned short h){return std::ldexp(float((h&1023)+1024),int((h>>10)&31)-25);};
  bool ok=std::abs(decodeHalf(q[0])-std::pow(.5f,2.2f))<.001f&&q[3]==0x3c00;
  context->Unmap(readback.Get(),mip);if(!ok)return 16;
 }
 ReflectionFilterSetLinearWorkingForValidation(false);
 ReflectionFilterConfigureLinearFloor(true);
 context->PSSetShaderResources(15,1,&input);
 auto checkBase=[&](bool linear){context->CopyResource(readback.Get(),filtered.Get());D3D11_MAPPED_SUBRESOURCE m{};if(FAILED(context->Map(readback.Get(),0,D3D11_MAP_READ,0,&m)))return false;auto h=*static_cast<unsigned short*>(m.pData);context->Unmap(readback.Get(),0);float value=std::ldexp(float((h&1023)+1024),int((h>>10)&31)-25);return std::abs(value-(linear?std::pow(.5f,2.2f):.5f))<.001f;};
 if(!checkBase(true))return 17;
 const char legacySource[]="float4 main():SV_TARGET{return 0;}";ComPtr<ID3DBlob> legacyCode;ComPtr<ID3D11PixelShader> legacy;
 if(FAILED(D3DCompile(legacySource,sizeof(legacySource),nullptr,nullptr,nullptr,"main","ps_5_0",0,0,&legacyCode,nullptr))||FAILED(device->CreatePixelShader(legacyCode->GetBufferPointer(),legacyCode->GetBufferSize(),nullptr,&legacy)))return 18;
 ReflectionFilterTrack(legacy.Get(),true);context->PSSetShader(legacy.Get(),nullptr,0);if(!checkBase(false))return 19;
 context->PSSetShader(ps.Get(),nullptr,0);if(!checkBase(true))return 20;
 ReflectionFilterConfigureLinearFloor(false);
 std::puts("PASS: native/linear filters, coverage, invalidation and FLOOR/legacy receiver color-mode switching");return 0;
}

