#include <d3d11_1.h>
// Native per-object identity and GPU exclusion mask. Opt-in only via cam_deco.
#include <unordered_set>
#include <unordered_map>
#include "penlight.inc"
namespace cam_deco {
std::atomic<unsigned long long> sessionRevision{0};
std::atomic<bool> renderResetPending{false};
std::atomic<bool> enabled{false};std::string name, penlightSet;std::mutex lock;
std::unordered_set<void*> targetHeaders, penlightHeaders, penlightPackets;
std::unordered_set<void*> packets;std::unordered_map<unsigned,bool> sets, penlightSets;
std::atomic<bool> penlightMatched{false}, penlightQueued{false}, penlightScopeStarted{false},
    penlightCheckpoint{false};
thread_local bool submittingPenlight=false;
thread_local bool submitting=false,drawing=false,selected=false,replaying=false;
std::atomic<unsigned long long> frame{0}, submitCount{0}, matchedCount{0}, packetCount{0}, meshCount{0}, captureCount{0}, deferredCount{0};
std::atomic<unsigned> nativeHooks{0},gpuHooks{0};
std::atomic<unsigned long long> queuedMarkers{0},executedMarkers{0};
using RenderEvent=void(__fastcall*)(void*,void*,void**);RenderEvent renderEvent{};
using PostProcess=void(__fastcall*)(void*,void*);PostProcess postProcess{};
using Submit=void(__fastcall*)(unsigned,void*,void*,unsigned,void*,void*,void*,unsigned char);
extern "C" void cam_deco_queue_bridge(int,void*);
using Queue=void(__fastcall*)(int,void*);using Reset=void(__fastcall*)();
using DrawMesh=void(__fastcall*)(void*,void*,void*,void*,void*,void*);
Submit submit{};Queue queue{};Reset reset{};DrawMesh drawmesh{};
template<class T>T read(const void* p,size_t off){T t;memcpy(&t,(const char*)p+off,sizeof(t));return t;}
// Called by the verified native start/end/unload hooks. No COM work on game thread.
void reset_session(){
 penlight::reset();
 enabled.store(false,std::memory_order_release);
 std::lock_guard guard(lock);sets.clear();packets.clear();targetHeaders.clear();name.clear();
 penlightSet.clear();penlightSets.clear();penlightHeaders.clear();penlightPackets.clear();
 frame.fetch_add(1);sessionRevision.fetch_add(1,std::memory_order_release);
 renderResetPending.store(true,std::memory_order_release);
}
unsigned long long session_revision(){return sessionRevision.load(std::memory_order_acquire);}
void load_lighting(int pv,const std::string& setName);
void configure(int pv){
 std::string found;const std::regex key("^\\s*pv_0*"+std::to_string(pv)+R"(\.cam_deco\s*=\s*(.*?)\s*$)",std::regex::icase);
 for(auto f:{L"mod_pv_db.txt",L"mdata_pv_db.txt",L"pv_db.txt"}){std::ifstream in(mod_directory/L"rom"/f);std::string line;while(std::getline(in,line)){std::smatch m;if(std::regex_match(line,m,key)){found=m[1];auto c=found.find('#');if(c!=std::string::npos)found.resize(c);auto end=found.find_last_not_of(" \t\r\"'");found=end==std::string::npos?"":found.substr(0,end+1);if(!found.empty())found.erase(0,found.find_first_not_of(" \t\"'"));}}}
 auto penlightName=penlight::configure(pv);
 std::lock_guard guard(lock);penlightSet=std::move(penlightName);
 penlightSets.clear();penlightHeaders.clear();penlightPackets.clear();
 penlightMatched=false;penlightQueued=false;penlightScopeStarted=false;penlightCheckpoint=false;
 name=found;sets.clear();packets.clear();targetHeaders.clear();enabled.store(!name.empty());load_lighting(pv,name);
}
bool match(unsigned uid){
 unsigned set=uid>>16;std::lock_guard guard(lock);auto it=sets.find(set);if(it!=sets.end())return it->second;
 auto get=reinterpret_cast<const char*(__fastcall*)(unsigned)>(reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr))+0x4699f0);
 auto n=get(set);bool yes=n&&_stricmp(n,name.c_str())==0;sets.emplace(set,yes);return yes;
}
bool match_penlight(unsigned uid) {
 std::lock_guard guard(lock);
 if(penlightSet.empty()) return false;
 unsigned set=uid>>16;
 auto previous=penlightSets.find(set);
 if(previous!=penlightSets.end()) return previous->second;
 auto get=reinterpret_cast<const char*(__fastcall*)(unsigned)>(reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr))+0x4699f0);
 auto n=get(set);
 return penlightSets.emplace(set,n&&_stricmp(n,penlightSet.c_str())==0).first->second;
}
void __fastcall on_submit(unsigned uid,void* a,void* b,unsigned c,void* d,void* e,void* f,unsigned char g){
 bool old=submitting, oldPenlight=submittingPenlight;
 if(enabled.load())++submitCount;
 submitting=enabled.load()&&match(uid);
 submittingPenlight=penlight::configuredPv.load()>=0&&match_penlight(uid);
 if(submitting)++matchedCount;
 if(submittingPenlight)penlight::count(penlight::SubmitMatch);
 if(submittingPenlight&&!penlightMatched.exchange(true))
  penlight::log("Native penlight object submitted by set ID "+std::to_string(uid>>16));
 submit(uid,a,b,c,d,e,f,g);
 submitting=old;submittingPenlight=oldPenlight;
}

using Core=void(__fastcall*)(void*,void*,void*,void*,void*,void*,void*,void*,void*,unsigned,int,void*,void*,void*,void*,void*,unsigned char);
Core core{};
bool match_header(void* header, bool forPenlight=false){
 std::lock_guard guard(lock);
 auto& targetHeaders=forPenlight?penlightHeaders:cam_deco::targetHeaders;
 const auto& name=forPenlight?penlightSet:cam_deco::name;
 if(name.empty())return false;
 if(!targetHeaders.empty())return targetHeaders.count(header)!=0;
 auto base=(uintptr_t)GetModuleHandleW(nullptr);auto table=read<void*>((void*)(base+0x174daa0),0);auto count=read<int>((void*)(base+0x174db68),0);
 if(!table||count<0||count>100000)return false;
 for(int i=0;i<count;++i){auto row=(char*)table+i*0x50;auto n=read<const char*>(row,8);if(!n||_stricmp(n,name.c_str()))continue;
  auto loaded=read<void*>(row,0x48);if(!loaded)break;auto data=read<void*>(loaded,0x38);if(!data)break;
  auto num=read<int>(data,4);auto objects=read<void*>(data,0x10);if(num<0||num>100000||!objects)break;
  for(int j=0;j<num;++j)targetHeaders.insert(read<void*>(objects,j*8));break;
 }
 return targetHeaders.count(header)!=0;
}
void __fastcall on_core(void*a,void*b,void*c,void*d,void*e,void*f,void*g,void*h,void*i,unsigned j,int k,void*l,void*m,void*n,void*o,void*p,unsigned char q){
 bool old=submitting, oldPenlight=submittingPenlight;
 if(enabled.load()&&match_header(a)){submitting=true;++matchedCount;}
 if(penlight::configuredPv.load()>=0&&match_header(a,true)){
  submittingPenlight=true;
  penlight::count(penlight::HeaderMatch);
  if(!penlightMatched.exchange(true))penlight::log("Native penlight object matched by header");
 }
 core(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p,q);
 submitting=old;submittingPenlight=oldPenlight;
}
void add_packet(std::unordered_set<void*>& target, void* p) {
 const int kind=read<int>(p,0);
 void* arg=read<void*>(p,0x48);
 if(kind==0&&arg)target.insert(arg);
 else if(kind==3&&arg){
  const auto count=read<unsigned>(arg,0);
  if(count<=40)for(unsigned i=0;i<count;++i)target.insert(read<void*>(arg,8+i*8));
 }
}
void __fastcall on_queue(int type,void* p){
 if((submitting||submittingPenlight)&&p){
  std::lock_guard guard(lock);
  if(submitting){++packetCount;add_packet(packets,p);}
  if(submittingPenlight){
   penlight::count(penlight::Packet);
   add_packet(penlightPackets,p);
   if(!penlightPackets.empty()&&!penlightQueued.exchange(true))
    penlight::log("Native penlight draw packet queued");
  }
 }
 queue(type,p);
}
extern "C" void cam_deco_queue_dispatch(int type,void* p){on_queue(type,p);}
void __fastcall on_reset(){penlight::count(penlight::NativeReset);penlight::heartbeat();reset();std::lock_guard guard(lock);packets.clear();penlightPackets.clear();frame.fetch_add(1);}


bool queue_scope(void* context,const wchar_t* marker,bool reserveDraw=false){
 // Recovered from native 2C0480/2C0590: opcode1C, byte count, UTF16 payload, opcode1D.
 // Unlike native profiling markers this must also run without a graphics debugger.
 if(!context||!marker)return false;
 auto writer=read<void*>(context,0);if(!writer)return false;auto buffer=read<void*>(writer,0);if(!buffer)return false;
 auto cursor=read<unsigned char*>(buffer,0x10);auto end=read<unsigned char*>(buffer,8);
 size_t bytes=(wcslen(marker)+1)*sizeof(wchar_t),size=bytes+12;
 if(!cursor||!end||end<cursor||size_t(end-cursor)<size+(reserveDraw?65536:0))return false;
 unsigned op=0x1c,length=(unsigned)bytes,finish=0x1d;
 memcpy(cursor,&op,4);memcpy(cursor+4,&length,4);memcpy(cursor+8,marker,bytes);memcpy(cursor+8+bytes,&finish,4);
 auto next=cursor+size;memcpy((char*)buffer+0x10,&next,sizeof(next));
 auto flags=read<unsigned>(writer,0x20)|2;memcpy((char*)writer+0x20,&flags,4);++queuedMarkers;return true;
}

void __fastcall on_post_process(void* context,void* data){
 if(enabled.load())queue_scope(context,L"SekaiDeco.RawSnapshot");
 postProcess(context,data);
}
void __fastcall on_mesh(void* a,void* arg,void* c,void* d,void* e,void* f){
 bool tag=enabled.load()&&mm_pv_session.allows(current_pv.load());bool isSelected=false;
 if(tag){++meshCount;std::lock_guard guard(lock);tag=!packets.empty();isSelected=packets.count(arg)!=0;}
 bool isPenlight=false;
 if(penlight::configuredPv.load()>=0 && mm_pv_session.allows(current_pv.load())){
  std::lock_guard guard(lock);isPenlight=penlightPackets.count(arg)!=0;
 }
 bool queued=(tag||isPenlight)&&queue_scope(a,isPenlight?L"SekaiPenlight.Draw":(isSelected?L"SekaiDeco.Selected":L"SekaiDeco.Other"),true);
 if(isPenlight)penlight::count(queued?penlight::ScopeQueue:penlight::ScopeFailure);
 drawmesh(a,arg,c,d,e,f);
 if(queued)queue_scope(a,L"SekaiDeco.Stop");
}
void penlight_checkpoint(int pv, int64_t time) {
 if constexpr (!penlight::diagnosticsEnabled) return;
 if(penlight::configuredPv.load()!=pv || time<7000000000LL || penlightCheckpoint.exchange(true))return;
 std::lock_guard guard(lock);
 const auto base=(uintptr_t)GetModuleHandleW(nullptr);
 bool present=false, loaded=false;
 if(nativeHooks.load()){
  auto table=read<const char*>((void*)(base+0x174daa0),0);
  auto count=read<int>((void*)(base+0x174db68),0);
  for(int i=0;table&&i<count&&count<100000;i++){
   const auto row=table+i*0x50;
   auto n=read<const char*>(row,8);
   if(n&&_stricmp(n,penlightSet.c_str())==0){
    present=true;
    auto holder=read<void*>(row,0x48);
    loaded=holder&&read<void*>(holder,0x38);
    break;
   }
  }
 }
 penlight::log("Frame 420 checkpoint: native hooks="+std::to_string(nativeHooks.load())+
   ", GPU hooks="+std::to_string(gpuHooks.load())+", obj_db row="+std::to_string(present)+
   ", model loaded="+std::to_string(loaded)+", submitted="+std::to_string(penlightMatched.load())+
   ", queued="+std::to_string(penlightQueued.load())+", scope="+std::to_string(penlightScopeStarted.load()));
}
void snapshot_native_input();
void __fastcall on_render_event(void* renderer,void* annotation,void** cursor){
 int event=0;bool nativeBoundary=false;
 if(cursor&&*cursor){auto marker=(const wchar_t*)((const char*)*cursor+4);nativeBoundary=!wcscmp(marker,L"SekaiDeco.RawSnapshot");
  if(!wcscmp(marker,L"SekaiPenlight.Draw"))event=4;
  else if(!wcscmp(marker,L"SekaiDeco.Selected"))event=1;
  else if(!wcscmp(marker,L"SekaiDeco.Other"))event=2;
  else if(!wcscmp(marker,L"SekaiDeco.Stop"))event=3;
  else if(!wcsncmp(marker,L"pass_",5))event=3;
 }
 renderEvent(renderer,annotation,cursor);
 if(event==4)penlight::count(penlight::ScopeEnter);
 if(event==4&&!penlightScopeStarted.exchange(true))penlight::log("Native penlight render scope entered");
 if(nativeBoundary)snapshot_native_input();
 if(event){++executedMarkers;drawing=event!=3;selected=event==1;penlight::drawing=event==4;}
}

struct Surface{ID3D11Texture2D* texture{};ID3D11RenderTargetView* rtv{};ID3D11ShaderResourceView* srv{};ID3D11Resource* owner{};unsigned w{},h{};unsigned long long stamp=~0ull;
 void clear(){drop(texture);drop(rtv);drop(srv);drop(owner);w=h=0;stamp=~0ull;}}mask;
ID3D11Device* device{};ID3D11PixelShader* maskPS[2]{},*restorePS{};ID3D11BlendState* blend{};ID3D11DepthStencilState* equalDepth{};
MmDofTarget original;
ID3D11Texture2D* nativeRaw{};ID3D11ShaderResourceView* nativeRawView{};ID3D11Resource* nativeRawOwner{};
ID3D11ShaderResourceView* blackBloom{};
unsigned rawWidth{},rawHeight{};unsigned long long rawStamp=~0ull;
std::atomic<unsigned long long> rawCopies{0},cleanConversions{0};
void clear_raw(){drop(nativeRawView);drop(nativeRaw);drop(nativeRawOwner);rawStamp=~0ull;rawWidth=rawHeight=0;}
void reset_render_state(){
 if(!renderResetPending.exchange(false,std::memory_order_acq_rel))return;
 mask.clear();original.clear();clear_raw();
}
void snapshot_native_input(){
 if(!enabled.load()||!device||!mask.owner||mask.stamp!=frame.load())return;
 ID3D11Texture2D* source{};if(FAILED(mask.owner->QueryInterface(__uuidof(ID3D11Texture2D),(void**)&source)))return;
 D3D11_TEXTURE2D_DESC td{};source->GetDesc(&td);
 if(!nativeRaw||rawWidth!=td.Width||rawHeight!=td.Height||nativeRawOwner!=mask.owner){
  clear_raw();td.BindFlags=D3D11_BIND_SHADER_RESOURCE;td.Usage=D3D11_USAGE_DEFAULT;td.CPUAccessFlags=0;td.MiscFlags=0;
  if(FAILED(device->CreateTexture2D(&td,nullptr,&nativeRaw))||FAILED(device->CreateShaderResourceView(nativeRaw,nullptr,&nativeRawView))){clear_raw();drop(source);return;}
  rawWidth=td.Width;rawHeight=td.Height;nativeRawOwner=mask.owner;nativeRawOwner->AddRef();
 }
 ID3D11DeviceContext* c{};device->GetImmediateContext(&c);c->CopyResource(nativeRaw,source);drop(c);drop(source);rawStamp=mask.stamp;++rawCopies;
}

bool initialize(ID3D11Device* d){
 if(device==d&&restorePS)return true;
 clear_raw();drop(blackBloom);mask.clear();original.clear();for(auto& p:maskPS)drop(p);drop(restorePS);drop(blend);drop(equalDepth);drop(device);
 auto compile=[&](const char* source,ID3D11PixelShader** ps){ID3DBlob *b{},*e{};auto hr=D3DCompile(source,strlen(source),nullptr,nullptr,nullptr,"PS","ps_5_0",0,0,&b,&e);if(SUCCEEDED(hr))hr=d->CreatePixelShader(b->GetBufferPointer(),b->GetBufferSize(),nullptr,ps);drop(b);drop(e);return SUCCEEDED(hr);};
 if(!compile("float4 PS():SV_Target{return 0;}",&maskPS[0])||!compile("float4 PS():SV_Target{return 1;}",&maskPS[1])||!compile("Texture2D original:register(t0);Texture2D mask:register(t1);float4 PS(float4 p:SV_Position):SV_Target {int3 xy=int3(p.xy,0);return float4(original.Load(xy).rgb,mask.Load(xy).r);}",&restorePS))return false;
 D3D11_BLEND_DESC b{};b.RenderTarget[0].RenderTargetWriteMask=7;b.RenderTarget[0].BlendEnable=true;b.RenderTarget[0].SrcBlend=D3D11_BLEND_SRC_ALPHA;b.RenderTarget[0].DestBlend=D3D11_BLEND_INV_SRC_ALPHA;b.RenderTarget[0].BlendOp=D3D11_BLEND_OP_ADD;b.RenderTarget[0].SrcBlendAlpha=D3D11_BLEND_ONE;b.RenderTarget[0].DestBlendAlpha=D3D11_BLEND_ZERO;b.RenderTarget[0].BlendOpAlpha=D3D11_BLEND_OP_ADD;
 if(FAILED(d->CreateBlendState(&b,&blend)))return false;
 D3D11_DEPTH_STENCIL_DESC ds{};ds.DepthEnable=true;ds.DepthFunc=D3D11_COMPARISON_EQUAL;ds.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ZERO;if(FAILED(d->CreateDepthStencilState(&ds,&equalDepth)))return false;
 D3D11_TEXTURE2D_DESC bt{};bt.Width=bt.Height=bt.MipLevels=bt.ArraySize=bt.SampleDesc.Count=1;bt.Format=DXGI_FORMAT_R8G8B8A8_UNORM;bt.BindFlags=D3D11_BIND_SHADER_RESOURCE;
 unsigned zero=0;D3D11_SUBRESOURCE_DATA data{&zero,4,4};ID3D11Texture2D* black{};if(FAILED(d->CreateTexture2D(&bt,&data,&black)))return false;
 auto hr=d->CreateShaderResourceView(black,nullptr,&blackBloom);drop(black);if(FAILED(hr))return false;
 device=d;d->AddRef();return true;
}
template<class F>void capture(ID3D11DeviceContext* ctx,F draw){
 if(!drawing||replaying||!enabled.load())return;
 ++captureCount;if(ctx->GetType()==D3D11_DEVICE_CONTEXT_DEFERRED)++deferredCount;
 static std::recursive_mutex gpuLock;std::lock_guard gpuGuard(gpuLock);
 ID3D11RenderTargetView* target{};ID3D11DepthStencilView* depth{};ctx->OMGetRenderTargets(1,&target,&depth);if(!target||!depth){drop(target);drop(depth);return;}
 ID3D11Resource* resource{};target->GetResource(&resource);ID3D11Texture2D* texture{};resource->QueryInterface(__uuidof(ID3D11Texture2D),(void**)&texture);D3D11_TEXTURE2D_DESC td{};if(texture)texture->GetDesc(&td);drop(texture);
 if(td.SampleDesc.Count!=1||(td.Format!=DXGI_FORMAT_R16G16B16A16_FLOAT&&td.Format!=DXGI_FORMAT_R32G32B32A32_FLOAT)||td.Width<256||td.Height<144){drop(resource);drop(target);drop(depth);return;}
 ID3D11Device* dev{};ctx->GetDevice(&dev);bool ok=initialize(dev);
 if(ok&&(!mask.texture||mask.w!=td.Width||mask.h!=td.Height||mask.owner!=resource)){
  mask.clear();D3D11_TEXTURE2D_DESC m=td;m.MipLevels=m.ArraySize=1;m.Format=DXGI_FORMAT_R8_UNORM;m.Usage=D3D11_USAGE_DEFAULT;m.CPUAccessFlags=m.MiscFlags=0;m.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;
  ok=SUCCEEDED(dev->CreateTexture2D(&m,nullptr,&mask.texture))&&SUCCEEDED(dev->CreateRenderTargetView(mask.texture,nullptr,&mask.rtv))&&SUCCEEDED(dev->CreateShaderResourceView(mask.texture,nullptr,&mask.srv));if(ok){mask.owner=resource;resource->AddRef();mask.w=td.Width;mask.h=td.Height;}
 }
 drop(dev);drop(resource);drop(target);
 if(ok){MmDofState saved(ctx);if(mask.stamp!=frame.load()){float zero[4]{};ctx->ClearRenderTargetView(mask.rtv,zero);mask.stamp=frame.load();}ctx->OMSetRenderTargets(1,&mask.rtv,depth);ctx->PSSetShader(maskPS[selected?1:0],nullptr,0);ctx->OMSetDepthStencilState(equalDepth,0);ctx->OMSetBlendState(nullptr,nullptr,~0u);replaying=true;draw();replaying=false;}
 drop(depth);
}

// Per-selected-draw Scene constants. GPU copy only: no readback or per-frame file IO.
std::string lightingCode;unsigned lightingRevision=0;
void load_lighting(int pv,const std::string& setName){
 lightingCode.clear();++lightingRevision;
 auto path=mod_directory/L"rom"/L"light_param"/("light_pv"+std::to_string(pv)+"_cam.txt");
 if(!std::filesystem::exists(path)){std::smatch m;if(std::regex_search(setName,m,std::regex("STGPV([0-9]+)",std::regex::icase)))path=mod_directory/L"rom"/L"light_param"/("light_pv"+m[1].str()+"_cam.txt");}
 std::ifstream in(path);if(!in)return;
 float ambient[4]{0,0,0,1},diffuse[4]{1,1,1,1},specular[4]{1,1,1,1},position[4]{0,1,0,0};int id=-1,type=0,group=-1;bool stage=false;std::string line;
 while(std::getline(in,line)){std::istringstream row(line);std::string k;row>>k;if(k=="group_start")row>>group;else if(k=="id_start")row>>id;else if(k=="id_end")id=-1;else if(group==0&&id==1){stage=true;if(k=="type")row>>type;else{float* v=k=="ambient"?ambient:k=="diffuse"?diffuse:k=="specular"?specular:k=="position"?position:nullptr;if(v)for(int i=0;i<4;++i)row>>v[i];}}}
 if(!stage||(type!=0&&type!=1))return; // STAGE parallel or disabled; reject unsupported point/spot semantics.
 float len=sqrtf(position[0]*position[0]+position[1]*position[1]+position[2]*position[2]);if(len<1e-6f)len=1;
 std::ostringstream code;code.imbue(std::locale::classic());code<<std::scientific<<std::setprecision(9);
 auto patch=[&](int index,float x,float y,float z,float w){code<<"if(i=="<<index<<") v=float4("<<x<<","<<y<<","<<z<<","<<w<<");\n";};
 // Independent ambient irradiance (constant term), with no song IBL contribution.
 for(int i=0;i<12;++i)patch(i,0,0,0,i%4==3?ambient[i/4]:0);
 patch(12,diffuse[0],diffuse[1],diffuse[2],diffuse[3]);patch(13,specular[0],specular[1],specular[2],specular[3]);
 patch(23,position[0]/len,position[1]/len,position[2]/len,0);
 patch(24,type?diffuse[0]:0,type?diffuse[1]:0,type?diffuse[2]:0,0);
 const float spec=1.0f/(1.0f-cosf(18.0f*3.14159265358979323846f/180.0f));
 patch(25,type?specular[0]*spec:0,type?specular[1]*spec:0,type?specular[2]*spec:0,0);
 lightingCode=code.str();
}
struct LightingScope {
 ID3D11DeviceContext* c;ID3D11Buffer *vs{},*ps{};bool active=false;
 LightingScope(ID3D11DeviceContext* ctx):c(ctx){
  reset_render_state();
  if(!drawing||!selected||replaying||!enabled.load()||lightingCode.empty())return;
  c->VSGetConstantBuffers(1,1,&vs);c->PSGetConstantBuffers(1,1,&ps);if(!vs||!ps||vs!=ps)return;
  D3D11_BUFFER_DESC bd{};ps->GetDesc(&bd);if(bd.ByteWidth<1248||bd.ByteWidth>4096)return;
  static ID3D11Device* owner{};static ID3D11Buffer *work{},*cb{};static ID3D11UnorderedAccessView* uav{};static ID3D11ComputeShader* shader{};static UINT size=0,revision=~0u;
  ID3D11Device* d{};c->GetDevice(&d);
  if(owner!=d||size!=bd.ByteWidth||revision!=lightingRevision){
   drop(work);drop(cb);drop(uav);drop(shader);drop(owner);owner=d;owner->AddRef();size=bd.ByteWidth;revision=lightingRevision;
   D3D11_BUFFER_DESC out{};out.ByteWidth=size;out.Usage=D3D11_USAGE_DEFAULT;out.BindFlags=D3D11_BIND_UNORDERED_ACCESS;out.MiscFlags=D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;out.StructureByteStride=16;
   if(SUCCEEDED(d->CreateBuffer(&out,nullptr,&work)))d->CreateUnorderedAccessView(work,nullptr,&uav);
   out.BindFlags=D3D11_BIND_CONSTANT_BUFFER;out.MiscFlags=out.StructureByteStride=0;d->CreateBuffer(&out,nullptr,&cb);
   std::string source="cbuffer Source:register(b0){float4 src["+std::to_string(size/16)+"];} RWStructuredBuffer<float4> dst:register(u0); [numthreads(64,1,1)] void CS(uint3 t:SV_DispatchThreadID){uint i=t.x;if(i>="+std::to_string(size/16)+")return;float4 v=src[i];"+lightingCode+"dst[i]=v;}";
   ID3DBlob *b{},*e{};if(SUCCEEDED(D3DCompile(source.data(),source.size(),nullptr,nullptr,nullptr,"CS","cs_5_0",0,0,&b,&e)))d->CreateComputeShader(b->GetBufferPointer(),b->GetBufferSize(),nullptr,&shader);drop(b);drop(e);
  }drop(d);if(!shader||!uav||!cb)return;
  ID3D11ComputeShader* old{};ID3D11ClassInstance* classes[256]{};UINT num=256;ID3D11Buffer* oldCB{};ID3D11UnorderedAccessView* oldUAV{};
  c->CSGetShader(&old,classes,&num);c->CSGetConstantBuffers(0,1,&oldCB);c->CSGetUnorderedAccessViews(0,1,&oldUAV);
  c->CSSetShader(shader,nullptr,0);c->CSSetConstantBuffers(0,1,&ps);c->CSSetUnorderedAccessViews(0,1,&uav,nullptr);c->Dispatch((size/16+63)/64,1,1);
  ID3D11UnorderedAccessView* nil{};c->CSSetUnorderedAccessViews(0,1,&nil,nullptr);c->CopyResource(cb,work);
  c->CSSetShader(old,classes,num);c->CSSetConstantBuffers(0,1,&oldCB);UINT keep=~0u;c->CSSetUnorderedAccessViews(0,1,&oldUAV,&keep);drop(old);drop(oldCB);drop(oldUAV);for(UINT i=0;i<num;++i)drop(classes[i]);
  c->VSSetConstantBuffers(1,1,&cb);c->PSSetConstantBuffers(1,1,&cb);active=true;
 }
 ~LightingScope(){if(active){c->VSSetConstantBuffers(1,1,&vs);c->PSSetConstantBuffers(1,1,&ps);}drop(vs);drop(ps);}
};
using DI=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT,INT);DI di{},deferred_di{};
using DII=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT,UINT,INT,UINT);DII dii{},deferred_dii{};
using D=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT);D dr{},deferred_dr{};
using DIN=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT,UINT,UINT);DIN din{},deferred_din{};
void STDMETHODCALLTYPE on_di(ID3D11DeviceContext*c,UINT n,UINT s,INT b){
 penlight::DrawScope penlight(c,n);
 if(penlight.omit)return;
 LightingScope lighting(c);
 auto draw=c->GetType()==D3D11_DEVICE_CONTEXT_DEFERRED&&deferred_di?deferred_di:di;
 draw(c,n,s,penlight.base(b));
 capture(c,[&]{draw(c,n,s,penlight.base(b));});
}
void STDMETHODCALLTYPE on_dii(ID3D11DeviceContext*c,UINT n,UINT i,UINT s,INT b,UINT st){
 penlight::DrawScope penlight(c,n);
 if(penlight.omit)return;
 LightingScope lighting(c);
 auto draw=c->GetType()==D3D11_DEVICE_CONTEXT_DEFERRED&&deferred_dii?deferred_dii:dii;
 draw(c,n,i,s,penlight.base(b),st);
 capture(c,[&]{draw(c,n,i,s,penlight.base(b),st);});
}
void STDMETHODCALLTYPE on_d(ID3D11DeviceContext*c,UINT n,UINT s){LightingScope lighting(c);(c->GetType()==D3D11_DEVICE_CONTEXT_DEFERRED&&deferred_dr?deferred_dr:dr)(c,n,s);capture(c,[&]{(c->GetType()==D3D11_DEVICE_CONTEXT_DEFERRED&&deferred_dr?deferred_dr:dr)(c,n,s);});}
void STDMETHODCALLTYPE on_din(ID3D11DeviceContext*c,UINT n,UINT i,UINT s,UINT st){LightingScope lighting(c);(c->GetType()==D3D11_DEVICE_CONTEXT_DEFERRED&&deferred_din?deferred_din:din)(c,n,i,s,st);capture(c,[&]{(c->GetType()==D3D11_DEVICE_CONTEXT_DEFERRED&&deferred_din?deferred_din:din)(c,n,i,s,st);});}
bool prepare(ID3D11DeviceContext* c,ID3D11Resource* source,ID3D11Texture2D* scene,unsigned w,unsigned h,UINT count,UINT start){
 if(!enabled.load()||!mask.srv||mask.owner!=source||mask.stamp!=frame.load())return false;
 ID3D11Device*d{};c->GetDevice(&d);bool ok=mm_dof_target(d,original,w,h);drop(d);if(!ok)return false;
 if(nativeRawView&&nativeRawOwner==source&&rawStamp==mask.stamp&&blackBloom){
  // Keep the game's own HDR-to-display conversion; supply pre-native geometry and zero bloom.
  MmDofState saved(c);c->OMSetRenderTargets(1,&original.rtv,nullptr);ID3D11ShaderResourceView* inputs[]{nativeRawView,blackBloom};c->PSSetShaderResources(0,2,inputs);c->Draw(count,start);++cleanConversions;
 }else c->CopyResource(original.texture,scene);
 return true;
}

void restore(ID3D11DeviceContext*c,ID3D11RenderTargetView* target){MmDofState saved(c);c->OMSetRenderTargets(1,&target,nullptr);c->IASetInputLayout(nullptr);c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);c->VSSetShader(vertex_shader,nullptr,0);c->PSSetShader(restorePS,nullptr,0);c->GSSetShader(nullptr,nullptr,0);c->HSSetShader(nullptr,nullptr,0);c->DSSetShader(nullptr,nullptr,0);c->OMSetDepthStencilState(depth_state,0);c->OMSetBlendState(blend,nullptr,~0u);ID3D11ShaderResourceView* views[]{original.srv,mask.srv};c->PSSetShaderResources(0,2,views);c->Draw(3,0);}
void gpu_install(ID3D11DeviceContext*c){static bool installed=false;if(installed||!c)return;auto v=*reinterpret_cast<void***>(c);void* targets[]{v[12],v[20],v[13],v[21]};void* hooks[]{(void*)on_di,(void*)on_dii,(void*)on_d,(void*)on_din};void** originals[]{(void**)&di,(void**)&dii,(void**)&dr,(void**)&din};unsigned n=0;for(;n<4;++n)if(MH_CreateHook(targets[n],hooks[n],originals[n])!=MH_OK)break;if(n<4){while(n)MH_RemoveHook(targets[--n]);return;}for(auto t:targets)MH_EnableHook(t);gpuHooks=4;
 ID3D11Device* dev{};c->GetDevice(&dev);ID3D11DeviceContext* deferred{};
 if(SUCCEEDED(dev->CreateDeferredContext(0,&deferred))){auto dv=*reinterpret_cast<void***>(deferred);unsigned indices[]{12,20,13,21};void** deferredOrig[]{(void**)&deferred_di,(void**)&deferred_dii,(void**)&deferred_dr,(void**)&deferred_din};
  for(unsigned i=0;i<4;++i)if(dv[indices[i]]!=targets[i]&&MH_CreateHook(dv[indices[i]],hooks[i],deferredOrig[i])==MH_OK){MH_EnableHook(dv[indices[i]]);++gpuHooks;}drop(deferred);
 }drop(dev);installed=true;}
void install(){if(!expr::mmplus::exact_exe())return;auto init=MH_Initialize();if(init!=MH_OK&&init!=MH_ERROR_ALREADY_INITIALIZED)return;auto base=(uintptr_t)GetModuleHandleW(nullptr);uintptr_t rv[]{0x45c390,0x45d3f0,0x45a650,0x45bde0,0x45c580,0x2b8be0,0x4da9b0};void* hooks[]{(void*)on_submit,(void*)cam_deco_queue_bridge,(void*)on_reset,(void*)on_mesh,(void*)on_core,(void*)on_render_event,(void*)on_post_process};void** orig[]{(void**)&submit,(void**)&queue,(void**)&reset,(void**)&drawmesh,(void**)&core,(void**)&renderEvent,(void**)&postProcess};unsigned n=0;for(;n<7;++n)if(MH_CreateHook((void*)(base+rv[n]),hooks[n],orig[n])!=MH_OK)break;if(n<7){while(n)MH_RemoveHook((void*)(base+rv[--n]));return;}for(auto r:rv)MH_EnableHook((void*)(base+r));nativeHooks=7;}
void capture_marker(ID3D11DeviceContext* c){
 if(!enabled.load())return;
 ID3DUserDefinedAnnotation* annotation{};if(FAILED(c->QueryInterface(__uuidof(ID3DUserDefinedAnnotation),(void**)&annotation)))return;
 wchar_t label[384]{};swprintf_s(label,L"SekaiCamDeco native=%u gpu=%u submit=%llu match=%llu packet=%llu mesh=%llu capture=%llu deferred=%llu mask=%u queued=%llu executed=%llu raw=%llu clean=%llu",nativeHooks.load(),gpuHooks.load(),submitCount.load(),matchedCount.load(),packetCount.load(),meshCount.load(),captureCount.load(),deferredCount.load(),mask.srv?1u:0u,queuedMarkers.load(),executedMarkers.load(),rawCopies.load(),cleanConversions.load());
 annotation->BeginEvent(label);annotation->EndEvent();annotation->Release();
}

}


