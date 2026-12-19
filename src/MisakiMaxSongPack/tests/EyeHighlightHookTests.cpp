#include "../src/EyeHighlight/EyeHighlight.cpp"
#include <iostream>
#include <stdexcept>
namespace {
void check(bool v,const char* text){if(!v)throw std::runtime_error(text);}
HRESULT STDMETHODCALLTYPE create(ID3D11Device*d,const void*b,SIZE_T n,ID3D11ClassLinkage*l,ID3D11PixelShader**s){return d->CreatePixelShader(b,n,l,s);}
void __fastcall uniform(void*,const void*,bool){}
}
int main(){try{
 using namespace eye_highlight;
 ComPtr<ID3D11Device>d;ComPtr<ID3D11DeviceContext>c;D3D_FEATURE_LEVEL level{};
 check(SUCCEEDED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&d,&level,&c)),"WARP device");
 originalCreate=create;ownerDevice=d;
 D3D11_BUFFER_DESC desc{};desc.ByteWidth=16;desc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
 check(SUCCEEDED(d->CreateBuffer(&desc,nullptr,&control)),"control buffer");
 ComPtr<ID3D11Buffer> previous;check(SUCCEEDED(d->CreateBuffer(&desc,nullptr,&previous)),"previous control");
 auto old=previous.Get();c->PSSetConstantBuffers(13,1,&old);
 unsigned variants=0;
 for(const auto& v:shader_variants){
  ComPtr<ID3D11PixelShader> ps;
  check(SUCCEEDED(create_hook(d.Get(),v.nativeBytes,v.nativeSize,nullptr,&ps)),"CreatePS hook");
  check(shaders.count(ps.Get())==1,"native and RimLightMask shader pointer registered");
  c->PSSetShader(ps.Get(),nullptr,0);
  char material{};owners[&material]=1;values.fill(30);originalUniform=uniform;nativeReady=true;
  uniform_hook(nullptr,&material,false);
  {DrawScope scope(c.Get());
   ComPtr<ID3D11PixelShader> bound;c->PSGetShader(&bound,nullptr,nullptr);
   check(bound.Get()==shaders.at(ps.Get()).alternate.Get(),"RimLightMask outer shader switches to emission alternative");
   ComPtr<ID3D11Buffer> cb;c->PSGetConstantBuffers(13,1,&cb);check(cb.Get()==control.Get(),"b13 bound");
  }
  ComPtr<ID3D11PixelShader> restored;c->PSGetShader(&restored,nullptr,nullptr);check(restored.Get()==ps.Get(),"RimLightMask shader restored after draw");
  ComPtr<ID3D11Buffer> restoredCb;c->PSGetConstantBuffers(13,1,&restoredCb);check(restoredCb.Get()==previous.Get(),"b13 restored");
  owners.clear();activeStrength=10;nativeReady=false;values.fill(30);
  {DrawScope scope(c.Get());ComPtr<ID3D11PixelShader> bound;c->PSGetShader(&bound,nullptr,nullptr);check(bound.Get()==shaders.at(ps.Get()).alternate.Get(),"global command works without material attribution");}
  values.fill(10);uniform_hook(nullptr,&material,false);
  {DrawScope scope(c.Get());ComPtr<ID3D11PixelShader> bound;c->PSGetShader(&bound,nullptr,nullptr);check(bound.Get()==ps.Get(),"default remains original shader");}
  ++variants;
 }
 std::cout<<"PASS: "<<variants<<" shader aliases through actual CreatePS/DrawScope code, material strength, RimLightMask pointer matching and PS/b13 restoration\n";
 return 0;
}catch(std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
