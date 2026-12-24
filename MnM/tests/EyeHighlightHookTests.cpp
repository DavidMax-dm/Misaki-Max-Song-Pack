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
  std::vector<unsigned char> game(0x2c600),rob(0x40);
  void* equip=rob.data()+8;void* ptr=rob.data();
  memcpy(game.data()+0xc8+0x2bff0+3*0xa0,&ptr,sizeof(ptr));
  memcpy(rob.data()+0x30,&equip,sizeof(equip));
  begin_frame(978);
  std::vector<unsigned char> parts(31*0x208,0xff);
  ptr=parts.data();memcpy(rob.data()+0x18,&ptr,sizeof(ptr));
  unsigned obj=123;memcpy(parts.data()+8*0x208+0x10,&obj,4);
  rob[0]=1;
  int visits=0;
  visit_slots(game.data(),[&](unsigned id,int slot){
    check(id==123&&slot==3,"DSC slot differs from render index");++visits;
  });
  check(visits==1,"one equipped object");
  clear_keys();add_key(1361666,3,0);add_key(1700000,3,10);add_key(7181000,-1,0);add_key(7498333,-1,10);
  for(int tick:{1361665,1361666,1699999,1700000,7181000,7498333}){
   evaluate(tick,true);
   for(int i=0;i<6;++i){
    owners[&material]=1u<<i;uniform_hook(nullptr,&material,false);
    DrawScope scope(c.Get());
    check(scope.changed==((i==3&&tick>=1361666&&tick<1700000)||tick==7181000),"PV978 slot isolation");
   }
  }
  evaluate(1489868,true);
  D3D11_TEXTURE2D_DESC td{};td.Width=td.Height=td.ArraySize=td.MipLevels=td.SampleDesc.Count=1;
  td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.BindFlags=D3D11_BIND_SHADER_RESOURCE;
  ComPtr<ID3D11Texture2D> tex;ComPtr<ID3D11ShaderResourceView> srv;
  check(SUCCEEDED(d->CreateTexture2D(&td,nullptr,&tex))&&SUCCEEDED(d->CreateShaderResourceView(tex.Get(),nullptr,&srv)),"eye SRV");
  auto view=srv.Get();c->PSSetShaderResources(3,1,&view);
  activeStrength=10;textureOwners[view]=8;
  {DrawScope scope(c.Get());check(scope.changed,"bound t3 with stale uniform");}
  activeStrength=0;textureOwners[view]=2;
  {DrawScope scope(c.Get());check(!scope.changed,"other eye unaffected by stale zero");}
  textureOwners.clear();textureOwners[tex.Get()]=8;activeStrength=10;
  {DrawScope scope(c.Get());check(scope.changed,"texture resource match");}
  view=nullptr;c->PSSetShaderResources(3,1,&view);
  clear_keys();begin_frame(-1);
  owners.clear();activeStrength=10;nativeReady=false;values.fill(30);
  {DrawScope scope(c.Get());ComPtr<ID3D11PixelShader> bound;c->PSGetShader(&bound,nullptr,nullptr);check(bound.Get()==shaders.at(ps.Get()).alternate.Get(),"global command works without material attribution");}
  values.fill(10);uniform_hook(nullptr,&material,false);
  {DrawScope scope(c.Get());ComPtr<ID3D11PixelShader> bound;c->PSGetShader(&bound,nullptr,nullptr);check(bound.Get()==ps.Get(),"default remains original shader");}
  ++variants;
 }
 std::cout<<"PASS: "<<variants<<" shader aliases through actual CreatePS/DrawScope code, material strength, RimLightMask pointer matching and PS/b13 restoration\n";
 return 0;
}catch(std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
