#include "../Runtime.inl"
#include "../../EyeHighlight/EyeHighlight.cpp"
#include <iostream>
HRESULT STDMETHODCALLTYPE makePS(ID3D11Device* d,const void* b,SIZE_T n,ID3D11ClassLinkage* l,ID3D11PixelShader** p){
 return d->CreatePixelShader(b,n,l,p);
}
int wmain(int argc,wchar_t** argv){
 if(argc!=2)return 1;
 mnm_rim::module=LoadLibraryExW(argv[1],nullptr,LOAD_LIBRARY_AS_DATAFILE|LOAD_LIBRARY_AS_IMAGE_RESOURCE);
 if(!mnm_rim::module)return 2;
 ComPtr<ID3D11Device> d;ComPtr<ID3D11DeviceContext> c;
 if(FAILED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&d,nullptr,&c)))return 3;
 mnm_rim::native_ready=true;mnm_rim::gpu_initialize(d.Get());
 if(!mnm_rim::resources_ready||!mnm_rim::curves||!mnm_rim::bloom.composite)return 4;
 eye_highlight::originalCreate=makePS;eye_highlight::ownerDevice=d;
 D3D11_BUFFER_DESC bd{};bd.ByteWidth=16;bd.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
 if(FAILED(d->CreateBuffer(&bd,nullptr,&eye_highlight::control)))return 5;
 eye_highlight::values.fill(25);mnm_rim::active=true;
 std::unordered_set<UINT64> checked;
 for(auto& v:eye_highlight::shader_variants){
  ComPtr<ID3D11PixelShader> ps;
  if(FAILED(eye_highlight::create_hook(d.Get(),v.nativeBytes,v.nativeSize,nullptr,&ps)))return 6;
  auto it=mnm_rim::shaders.find(ps.Get());if(it==mnm_rim::shaders.end())continue;
  if(!it->second.eye||!eye_highlight::shaders.contains(it->second.alternate.Get()))return 7;
  c->PSSetShader(ps.Get(),nullptr,0);
  for(bool scoped:{true,false})for(bool on:{true,false}){
   mnm_rim::active=scoped;
   xr::enabled=on;
   {
    mnm_rim::DrawScope outer(c.Get());
    if(outer.changed!=scoped)return 8;
    eye_highlight::DrawScope inner(c.Get());
    if(!on&&outer.extended)return 13;
    ComPtr<ID3D11ShaderResourceView> face;c->PSGetShaderResources(127,1,&face);
    if(scoped?face!=mnm_rim::face_mask:bool(face))return 14;
    if(!inner.changed)return 9;
    ComPtr<ID3D11ShaderResourceView> mask;c->PSGetShaderResources(126,1,&mask);
    if(scoped?mask!=mnm_rim::black:bool(mask))return 10;
   }
   ComPtr<ID3D11PixelShader> restored;c->PSGetShader(&restored,nullptr,nullptr);
   if(restored!=ps)return 11;
  }
  checked.insert(v.hash);
 }
 std::cout<<"Combined eye and rim variants "<<checked.size()<<"\n";
 return checked.size()==4?0:12;
}
