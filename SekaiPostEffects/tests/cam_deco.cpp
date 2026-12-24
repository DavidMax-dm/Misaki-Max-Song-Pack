#include "../src/plugin.cpp"
#include <iostream>
#ifdef TEST_REFLECTION_STACK
#include "StageScope.hpp"
void ReceiverInit();
void MnMReflectionDevice(IDXGISwapChain*,ID3D11Device*,ID3D11DeviceContext*);
#endif
extern "C" int cam_deco_queue_abi_test();
extern "C" void cam_deco_queue_clobber(int,void*);
int main(int argc, char** argv){
 std::cout<<std::unitbuf;cam_deco::queue=cam_deco_queue_clobber;if(!cam_deco_queue_abi_test())return 10;
 std::cout<<"PASS queue R11 preservation with deliberately clobbering callback\n";

 unsigned char stream[256]{};uintptr_t buffer[3]{0,(uintptr_t)(stream+sizeof(stream)),(uintptr_t)stream};uintptr_t writer[5]{(uintptr_t)buffer,0,0,0,0};void* writerPtr=writer;
 if(!cam_deco::queue_scope(&writerPtr,L"SekaiDeco.Selected"))return 11;
 if(cam_deco::read<unsigned>(stream,0)!=0x1c||cam_deco::read<unsigned>((void*)(buffer[2]-4),0)!=0x1d)return 12;
 cam_deco::renderEvent=[](void*,void*,void** cursor){auto p=(char*)*cursor;*cursor=p+4+cam_deco::read<unsigned>(p,0);};
 void* cursor=stream+4;cam_deco::on_render_event(nullptr,nullptr,&cursor);if(!cam_deco::drawing||!cam_deco::selected)return 13;
 auto stop=(unsigned char*)buffer[2];if(!cam_deco::queue_scope(&writerPtr,L"SekaiDeco.Stop"))return 14;cursor=stop+4;cam_deco::on_render_event(nullptr,nullptr,&cursor);if(cam_deco::drawing||cam_deco::selected)return 15;
 auto beforeCursor=buffer[2];buffer[1]=buffer[2]+4;if(cam_deco::queue_scope(&writerPtr,L"SekaiDeco.Other")||buffer[2]!=beforeCursor)return 16;
 std::cout<<"PASS queued marker layout, execution-time scope, debugger-independent recording and overflow refusal\n";
 ID3D11Device*d{};ID3D11DeviceContext*c{};D3D_FEATURE_LEVEL f{};
 if(FAILED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&d,&f,&c)))return 1;
#ifdef TEST_REFLECTION_STACK
 ReceiverInit();
 MnMReflectionDevice(nullptr,d,c);
 if(!stage_scope::replacement_available())return 91;
 stage_scope::set_validation_stages({"STGPV901"},{});
 stage_scope::set_validation_stage("STGPV901");
 std::cout<<"PASS reflection receiver, filter and stage hooks installed on WARP before Sekai GPU setup\n";
#endif
 if(!ensure_shaders(d)||!cam_deco::initialize(d))return 2;

 if(argc==2){
  const auto fixture=std::filesystem::path(argv[1]);
  const auto save=mod_directory;
  mod_directory=fixture;
  cam_deco::configure(970);
  auto data=penlight::active.load();
  if(!data||data->header.sourceFrame!=600||data->header.stopFrame!=4859||data->vertices[0].size()!=55000||data->vertices[1].size()!=44000)return 40;
  if(penlight::configuredPv.load()!=970||cam_deco::penlightSet!="STGPV70233S02")return 41;
  const auto lit=std::find_if(data->frames.begin(),data->frames.end(),[](const penlight::Frame& frame){
   return frame.colors[0].alpha>0.9f&&frame.colors[0].rgb[0]>0.1f;
  });
  if(lit==data->frames.end())return 42;
  {
   const auto& vertices=data->vertices[0];
   const std::vector<penlight::Vertex> stick(vertices.begin(),vertices.begin()+11);
   std::array<uint8_t,11*48> original{}, smaller{};
   penlight::write_batch(original.data(),48,stick,*lit,1.f,1.f);
   penlight::write_batch(smaller.data(),48,stick,*lit,.75f,1.f);
   std::array<uint8_t,11*48> brighter{};
   penlight::write_batch(brighter.data(),48,stick,*lit,1.f,4.f);
   for(unsigned axis=0;axis<3;++axis){
    if(cam_deco::read<float>(brighter.data(),axis*4)!=cam_deco::read<float>(original.data(),axis*4))return 54;
    const size_t channel=32+axis*4;
    if(std::abs(cam_deco::read<float>(brighter.data(),channel)-
                4.f*cam_deco::read<float>(original.data(),channel))>1e-5f)return 55;
   }
   for(unsigned j=0;j<11;++j)for(unsigned axis=0;axis<3;++axis){
    const auto displacement=[&](const auto& v){
     return cam_deco::read<float>(v.data(),j*48+axis*4)-cam_deco::read<float>(v.data(),axis*4);
    };
    if(std::abs(displacement(smaller)-.75f*displacement(original))>1e-5f)return 53;
   }
  }
  mm_pv_session.loaded(0x10000,0x100c8,970,true);
  current_pv.store(970);
  auto tick=std::distance(data->frames.begin(),lit);
  current_time_ns.store(tick*1000000000LL/60);
  penlight::drawing=true;
  D3D11_BUFFER_DESC donorDesc{};
  donorDesc.ByteWidth=48*55000;
  donorDesc.Usage=D3D11_USAGE_DEFAULT;
  donorDesc.BindFlags=D3D11_BIND_VERTEX_BUFFER;
  ID3D11Buffer* donor{};
  if(FAILED(d->CreateBuffer(&donorDesc,nullptr,&donor)))return 43;
  const UINT stride=48,offset=16;
  c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
  c->IASetVertexBuffers(0,1,&donor,&stride,&offset);
  {
   penlight::DrawScope draw(c,180000);
   if(draw.omit||!draw.replaced||draw.base(100)!=0)return 44;
   const auto& bytes=penlight::buffers[0].bytes;
   if(bytes.size()!=48*55000)return 45;
   bool hasLitColor=false;
   for(size_t i=0;i<55000;++i){
    const float x=cam_deco::read<float>(bytes.data(),i*48);
    const float r=cam_deco::read<float>(bytes.data(),i*48+32);
    if(!std::isfinite(x)||!std::isfinite(r))return 46;
    hasLitColor|=r>0;
   }
   if(!hasLitColor)return 47;
  }
  ID3D11Buffer* restored{};UINT restoredStride{},restoredOffset{};
  c->IAGetVertexBuffers(0,1,&restored,&restoredStride,&restoredOffset);
  if(restored!=donor||restoredStride!=stride||restoredOffset!=offset)return 48;
  drop(restored);drop(donor);
  c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
  if (!penlight::DrawScope(c,109998).replaced || !penlight::DrawScope(c,87998).replaced ||
      !penlight::DrawScope(c,104999).replaced || !penlight::DrawScope(c,83999).replaced ||
      !penlight::DrawScope(c,104998).replaced || !penlight::DrawScope(c,83998).replaced ||
      penlight::DrawScope(c,104997).replaced || penlight::DrawScope(c,180000).replaced) return 52;
  const float previousY=cam_deco::read<float>(penlight::buffers[0].bytes.data(),4);
  bool moved=false;
  for(int offset=1;offset<=12&&!moved;++offset){
   current_time_ns.store((tick+offset)*1000000000LL/60);
   if(!penlight::DrawScope(c,104998).replaced)return 56;
   moved=std::abs(cam_deco::read<float>(penlight::buffers[0].bytes.data(),4)-previousY)>1e-6f;
  }
  if(!moved)return 57;
  current_time_ns.store(tick*1000000000LL/60);
  c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
  current_time_ns.store(4859*1000000000LL/60);
  if(!penlight::DrawScope(c,180000).omit)return 49;
  current_time_ns.store(tick*1000000000LL/60);
  if(!penlight::DrawScope(c,180000).replaced)return 50;
  cam_deco::reset_session();
  if(penlight::active.load()||penlight::DrawScope(c,180000).replaced)return 51;
  mm_pv_session.finished(0x10000);
  penlight::drawing=false;
  current_pv.store(-1);
  mod_directory=save;
  std::cout<<"PASS penlight asset, per-PV config, WARP vertex-buffer binding and restoration, retire frame and seek back\n";
 }

 {
  MmDofTarget scene;if(!mm_dof_target(d,scene,16,16))return 40;
  const float baseColor[]{.2f,.4f,.6f,.7f},coveredColor[]{.4f,.5f,.7f,.7f};Params overlay{};overlay.flags[0]=1;overlay.bright[0]=overlay.dark[0]=.8f;overlay.bright[1]=overlay.dark[1]=.3f;overlay.bright[2]=overlay.dark[2]=.2f;
  D3D11_VIEWPORT viewport{0,0,16,16,0,1};c->RSSetViewports(1,&viewport);
  D3D11_TEXTURE2D_DESC desc{};scene.texture->GetDesc(&desc);desc.Usage=D3D11_USAGE_STAGING;desc.BindFlags=0;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ID3D11Texture2D* read{};if(FAILED(d->CreateTexture2D(&desc,nullptr,&read)))return 41;
  for(int changed=0;changed<2;++changed){
   c->ClearRenderTargetView(scene.rtv,baseColor);if(!overlay_scope::begin(d,c,scene.texture,16,16))return 42;
   if(changed)c->ClearRenderTargetView(scene.rtv,coveredColor);
   overlay_scope::resolve(c,scene,overlay,16,16);c->CopyResource(read,scene.texture);D3D11_MAPPED_SUBRESOURCE m{};if(FAILED(c->Map(read,0,D3D11_MAP_READ,0,&m)))return 43;auto pix=(unsigned char*)m.pData;
   auto apply=[](float v,float col){return v<.5f?2*v*col:1-2*(1-v)*(1-col);};
   for(int channel=0;channel<3;++channel){float b=roundf(baseColor[channel]*255)/255;float cov=roundf(coveredColor[channel]*255)/255;float expected=changed?b+(cov-b)*overlay.dark[channel]/.8f:b;if(abs(int(pix[channel])-int(expected*255+.5f))>2)return 44;
    if(changed&&(int(pix[channel])>int(std::max(b,cov)*255+.5f)+2||int(pix[channel])<int(std::min(b,cov)*255+.5f)-2))return 54;}
   if(abs(int(pix[3])-int(.7f*255+.5f))>1)return 45;c->Unmap(read,0);
  }
  drop(read);overlay_scope::clear();scene.clear();
  std::cout<<"PASS overlay scope: unchanged background exact, coverage difference tinted, alpha preserved\n";
 }
 MmDofTarget source,target;if(!mm_dof_target(d,source,32,32)||!mm_dof_target(d,target,32,32))return 3;
 D3D11_TEXTURE2D_DESC td{};td.Width=td.Height=32;td.MipLevels=td.ArraySize=td.SampleDesc.Count=1;td.Format=DXGI_FORMAT_R8_UNORM;td.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;
 if(FAILED(d->CreateTexture2D(&td,nullptr,&cam_deco::mask.texture))||FAILED(d->CreateRenderTargetView(cam_deco::mask.texture,nullptr,&cam_deco::mask.rtv))||FAILED(d->CreateShaderResourceView(cam_deco::mask.texture,nullptr,&cam_deco::mask.srv)))return 4;
 cam_deco::original=source;source={};
 const float raw[]{.2f,.4f,.6f,1},processed[]{.8f,.1f,.3f,1},one[]{1,1,1,1},zero[4]{};
 c->ClearRenderTargetView(cam_deco::original.rtv,raw);D3D11_VIEWPORT vp{0,0,32,32,0,1};c->RSSetViewports(1,&vp);c->RSSetState(raster_state);
 td.Format=DXGI_FORMAT_R8G8B8A8_UNORM;td.Usage=D3D11_USAGE_STAGING;td.BindFlags=0;td.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ID3D11Texture2D* staging{};if(FAILED(d->CreateTexture2D(&td,nullptr,&staging)))return 5;
 for(int enabled=0;enabled<2;++enabled){c->ClearRenderTargetView(target.rtv,processed);c->ClearRenderTargetView(cam_deco::mask.rtv,enabled?one:zero);cam_deco::restore(c,target.rtv);c->CopyResource(staging,target.texture);D3D11_MAPPED_SUBRESOURCE m{};if(FAILED(c->Map(staging,0,D3D11_MAP_READ,0,&m)))return 6;auto p=(unsigned char*)m.pData+16*m.RowPitch+16*4;const float* expected=enabled?raw:processed;for(int k=0;k<3;++k)if(abs(int(p[k])-int(expected[k]*255+.5f))>1)return 7;c->Unmap(staging,0);}

 MmDofTarget nativeScene;if(!mm_dof_target(d,nativeScene,32,32))return 17;
 cam_deco::enabled=true;cam_deco::mask.owner=nativeScene.texture;cam_deco::mask.owner->AddRef();cam_deco::mask.stamp=cam_deco::frame.load();
 c->ClearRenderTargetView(nativeScene.rtv,raw);cam_deco::snapshot_native_input();
 if(!cam_deco::nativeRawView)return 18;
 c->ClearRenderTargetView(nativeScene.rtv,processed);c->ClearRenderTargetView(target.rtv,processed);
 const char* nativePS="Texture2D Scene:register(t0);Texture2D Bloom:register(t1);float4 PS(float4 p:SV_Position):SV_Target{return Scene.Load(int3(p.xy,0))+Bloom.Load(int3(0,0,0));}";
 ID3DBlob* code{};ID3D11PixelShader* shader{};
 if(FAILED(D3DCompile(nativePS,strlen(nativePS),nullptr,nullptr,nullptr,"PS","ps_5_0",0,0,&code,nullptr)))return 19;
 if(FAILED(d->CreatePixelShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,&shader)))return 20;drop(code);
 c->IASetInputLayout(nullptr);c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);c->VSSetShader(vertex_shader,nullptr,0);c->PSSetShader(shader,nullptr,0);c->OMSetBlendState(nullptr,nullptr,~0u);c->OMSetDepthStencilState(depth_state,0);
 ID3D11ShaderResourceView* nativeInputs[]{nativeScene.srv,target.srv};c->PSSetShaderResources(0,2,nativeInputs);
 if(!cam_deco::prepare(c,nativeScene.texture,target.texture,32,32,3,0))return 21;
 c->CopyResource(staging,cam_deco::original.texture);D3D11_MAPPED_SUBRESOURCE nativeRead{};if(FAILED(c->Map(staging,0,D3D11_MAP_READ,0,&nativeRead)))return 22;
 auto nativePixel=(unsigned char*)nativeRead.pData+16*nativeRead.RowPitch+64;for(int k=0;k<3;++k)if(abs(int(nativePixel[k])-int(raw[k]*255+.5f))>1)return 23;c->Unmap(staging,0);
 ID3D11PixelShader* savedPS{};c->PSGetShader(&savedPS,nullptr,nullptr);if(savedPS!=shader)return 24;drop(savedPS);drop(shader);cam_deco::enabled=false;
 std::cout<<"PASS pre-native snapshot survives scene mutation; native conversion receives zero bloom; native PS state restored\n";

 auto savedDirectory=mod_directory;auto fixture=std::filesystem::temp_directory_path()/"SekaiCamLightingFixture";std::filesystem::create_directories(fixture/"rom"/"light_param");mod_directory=fixture;
 {std::ofstream out(fixture/"rom"/"light_param"/"light_pv70232_cam.txt");out<<"group_start 0\nid_start 1\ntype 1\nambient 0 0 0 1\ndiffuse .25 .5 .75 1\nspecular 0 0 0 1\nposition 0 2 0 0\nid_end 1\ngroup_end 0\n";}
 cam_deco::load_lighting(969,"STGPV70232S01");mod_directory=savedDirectory;if(cam_deco::lightingCode.empty())return 25;
 float sceneData[320];for(int i=0;i<320;++i)sceneData[i]=float(i)+.125f;
 D3D11_BUFFER_DESC lightDesc{};lightDesc.ByteWidth=sizeof(sceneData);lightDesc.Usage=D3D11_USAGE_DEFAULT;lightDesc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;D3D11_SUBRESOURCE_DATA lightInit{sceneData,0,0};ID3D11Buffer* nativeLight{};if(FAILED(d->CreateBuffer(&lightDesc,&lightInit,&nativeLight)))return 26;
 c->VSSetConstantBuffers(1,1,&nativeLight);c->PSSetConstantBuffers(1,1,&nativeLight);
 cam_deco::enabled=true;cam_deco::drawing=true;cam_deco::selected=true;
 {cam_deco::LightingScope scope(c);if(!scope.active)return 27;ID3D11Buffer* isolated{};c->PSGetConstantBuffers(1,1,&isolated);
  lightDesc.Usage=D3D11_USAGE_STAGING;lightDesc.BindFlags=0;lightDesc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ID3D11Buffer* readback{};if(FAILED(d->CreateBuffer(&lightDesc,nullptr,&readback)))return 28;c->CopyResource(readback,isolated);D3D11_MAPPED_SUBRESOURCE m{};if(FAILED(c->Map(readback,0,D3D11_MAP_READ,0,&m)))return 29;auto v=(float*)m.pData;
  if(abs(v[96]-.25f)>1e-5f||abs(v[97]-.5f)>1e-5f||abs(v[98]-.75f)>1e-5f||v[93]!=1||v[104]!=sceneData[104]||v[272]!=sceneData[272])return 30;
  c->Unmap(readback,0);drop(readback);drop(isolated);
 }
 ID3D11Buffer* restoredLight{};c->PSGetConstantBuffers(1,1,&restoredLight);if(restoredLight!=nativeLight)return 31;drop(restoredLight);drop(nativeLight);cam_deco::drawing=cam_deco::selected=false;cam_deco::enabled=false;
 std::cout<<"PASS independent STAGE lighting GPU constants, set-name file fallback, camera preservation and original binding restoration\n";
 MH_Initialize();cam_deco::gpu_install(c);
 if(cam_deco::gpuHooks.load()<4)return 92;
 std::cout<<"PASS decoration GPU hooks active: "<<cam_deco::gpuHooks.load()<<"\n";
 ID3D11DeviceContext* deferred{};if(FAILED(d->CreateDeferredContext(0,&deferred)))return 8;
 cam_deco::enabled=true;cam_deco::drawing=true;auto before=cam_deco::deferredCount.load();deferred->Draw(0,0);cam_deco::drawing=false;cam_deco::enabled=false;if(cam_deco::deferredCount.load()<=before)return 9;drop(deferred);
 std::cout<<"PASS deferred-context draw interception\n";

 mod_directory=fixture;
 {std::ofstream db(fixture/"rom"/"mod_pv_db.txt");db<<"pv_978.cam_deco.01=STGPV70240S01\nPV_978.CAM_DECO.17=stgpv70240hrc2\npv_978.cam_deco=stgpv70240s01 # duplicate\npv_978.cam_deco.x=other\n";}
 cam_deco::configure(978);
 if(cam_deco::names.size()!=2||!cam_deco::contains_set("STGPV70240HRC2")||!cam_deco::contains_set("stgpv70240s01"))return 101;
 cam_deco::reset_session();if(!cam_deco::names.empty()||cam_deco::enabled)return 102;
 std::cout<<"PASS multi OBJSET, sparse keys, case, duplicates and reset\n";
 {std::ofstream db(fixture/"rom"/"mod_pv_db.txt");db<<"pv_969.cam_deco=STGPV70232S01\n";}
 alignas(16) static unsigned char ownerMemory[0x30000]{};auto owner=(std::uintptr_t)ownerMemory;auto controller=owner+0xc8;*reinterpret_cast<int*>(owner+0x10)=969;*reinterpret_cast<unsigned char*>(controller+8)=1;
 mm_original_loaded=[](std::uintptr_t,std::uintptr_t,std::uint8_t){};
 mm_original_finish=[](std::uintptr_t,std::uint8_t,std::uint8_t){};
 mm_original_unload=[](std::uintptr_t){};
 for(int repeat=0;repeat<4;++repeat){
  mm_loaded_hook(controller,owner,1);load_events_for_pv(969);
  if(!cam_deco::enabled||cam_deco::lightingCode.empty()||!cam_deco::targetHeaders.empty())return 32;
  cam_deco::targetHeaders.insert((void*)0x1234);cam_deco::packets.insert((void*)0x5678);
  if(repeat%2)mm_unload_hook(owner);else {
   mm_finish_hook(owner,0,0);
   if(!cam_deco::enabled||!mm_pv_session.ending(969))return 46;
   current_pv=969;current_time_ns=123456789;mm_dof_active=true;mm_mesh_active=true;
   SekaiPostEffectsUpdateTime(-1,0,false);
   if(current_pv!=969||current_time_ns!=123456789||!mm_dof_active||!mm_mesh_active)return 47;
   mm_unload_hook(owner);
  }
  if(cam_deco::enabled||!cam_deco::targetHeaders.empty()||!cam_deco::packets.empty())return 33;
 }
 mm_original_seek=[](std::uintptr_t,float,std::uintptr_t){};
 *reinterpret_cast<unsigned char*>(controller+8)=0; // END may stop the native script without unloading it.
 mm_seek_hook(controller,0,0);if(!mm_pv_session.allows(969)||mm_pv_session.ending(969))return 48;
 load_events_for_pv(969);if(!cam_deco::enabled)return 49;
 mm_finish_hook(owner,0,0);if(!mm_pv_session.ending(969))return 50;
 mm_seek_hook(controller,0,0);if(!mm_pv_session.allows(969)||mm_pv_session.ending(969))return 51;
 load_events_for_pv(969);if(!cam_deco::enabled)return 52;
 mm_seek_hook(controller+8,0,0);if(!mm_pv_session.allows(969))return 53;
 mm_unload_hook(owner);
 std::cout<<"PASS native main-DSC seek rearms direct replay after unload and ending; secondary DSC rejected\n";
 cam_deco::reset_render_state();if(cam_deco::mask.srv||cam_deco::nativeRawView||cam_deco::original.texture)return 34;
 mod_directory=savedDirectory;
 std::cout<<"PASS four same-PV reloads through native start/finish/unload hooks: object identity, lighting reload and render resource reset\n";
 std::cout<<"PASS mask=0 preserves effects; mask=1 restores original color; native state restored\n";return 0;
}




