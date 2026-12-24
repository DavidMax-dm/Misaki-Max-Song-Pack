#include <Windows.h>
#include <detours.h>
#include <toml.hpp>
#include <wrl/client.h>
#include <atomic>
#include <algorithm>
#include <cstring>
#include <fstream>
#include <iterator>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <cwctype>
#include "StageScope.hpp"
using Microsoft::WRL::ComPtr;
namespace stage_scope {
namespace {
using SetStage=void(*)(void*,void*);
using SetVS=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,ID3D11VertexShader*,ID3D11ClassInstance* const*,UINT);
using SetPS=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,ID3D11PixelShader*,ID3D11ClassInstance* const*,UINT);
using DrawIndexed=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT,INT);
using Draw=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT);
using DrawIndexedInstanced=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT,UINT,INT,UINT);
using DrawInstanced=void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*,UINT,UINT,UINT,UINT);
struct Pair {ComPtr<ID3D11DeviceChild> native,replacement;bool vertex;};
struct External {std::unordered_set<std::string> stages;std::vector<std::filesystem::path> modules;};
struct State {
 std::recursive_mutex mutex;
 std::unordered_set<std::string> owned,validationExternal;
 std::vector<External> external;
 std::vector<std::unique_ptr<Pair>> pairs;
 std::unordered_map<ID3D11DeviceChild*,Pair*> lookup;
 std::string current;
 std::atomic<bool> enabled{false},material{false},character{true};
 std::atomic<unsigned> reads{},generation{1};
 unsigned appliedGeneration{};ID3D11DeviceContext* appliedContext{};
 SetStage stage{};SetVS vs{};SetPS ps{};DrawIndexed indexed{};Draw draw{};
 DrawIndexedInstanced indexedInstances{};DrawInstanced instances{};
 bool installed{},validation{};
};
State& state(){static auto* value=new State;return *value;}
template<class T>T value(std::span<const unsigned char> b,size_t offset){T v{};if(offset<=b.size()&&sizeof(T)<=b.size()-offset)std::memcpy(&v,b.data()+offset,sizeof v);return v;}
std::string string_at(std::span<const unsigned char> b,size_t offset){if(offset>=b.size())return {};size_t n=0;while(offset+n<b.size()&&n<2048&&b[offset+n])++n;if(!n||n==2048||offset+n==b.size())return {};return {reinterpret_cast<const char*>(b.data()+offset),n};}
std::vector<unsigned char> read(const std::filesystem::path& p){std::ifstream f(p,std::ios::binary);if(!f)return {};state().reads.fetch_add(1);return {(std::istreambuf_iterator<char>(f)),{}};}
toml::table config(const std::filesystem::path& p){try{return toml::parse_file(p.string());}catch(...){return {};}}
std::vector<std::filesystem::path> roots(const std::filesystem::path& mod,const toml::table& t){std::vector<std::filesystem::path> r;if(auto* a=t["include"].as_array())for(auto& x:*a)if(auto v=x.value<std::string>())r.push_back((mod/std::filesystem::u8path(*v)).lexically_normal());if(r.empty())r.push_back(mod);return r;}
std::unordered_set<std::string> load_stages(const std::vector<std::filesystem::path>& paths){
 std::unordered_set<std::string> names;std::unordered_set<std::wstring> seen;
 for(auto& root:paths)for(auto& dir:{root,root/L"rom"}){
  std::error_code ec;for(std::filesystem::directory_iterator it(dir,ec),end;!ec&&it!=end;it.increment(ec)){
   if(!it->is_regular_file(ec))continue;auto file=it->path();auto n=file.filename().wstring();std::transform(n.begin(),n.end(),n.begin(),::towlower);
   if(!n.ends_with(L"stage_data.bin")||!seen.insert(file.lexically_normal().wstring()).second)continue;
   auto bytes=read(file);auto parsed=parse_ft_database(bytes);names.insert(parsed.begin(),parsed.end());
  }
 }
 return names;
}
// Read only the existing firstread stage section, not its embedded object data.
std::pair<bool,std::unordered_set<std::string>> x_stages(const std::filesystem::path& file){
 std::ifstream f(file,std::ios::binary);if(!f)return {};state().reads.fetch_add(1);unsigned char header[80]{};f.read(reinterpret_cast<char*>(header),80);if(f.gcount()!=80||std::memcmp(header,"frbx",4))return {};
 auto offset=value<unsigned long long>(header,64),size=value<unsigned long long>(header,72);if(size<16||size>16*1024*1024)return {};
 f.seekg(static_cast<std::streamoff>(offset));std::vector<unsigned char> bytes(static_cast<size_t>(size));f.read(reinterpret_cast<char*>(bytes.data()),bytes.size());if(size_t(f.gcount())!=bytes.size()||std::memcmp(bytes.data(),"stgx",4))return {};
 auto count=value<unsigned>(bytes,4);auto table=value<unsigned long long>(bytes,8);if(count>65536||table>bytes.size()||count>(bytes.size()-table)/24)return {};
 std::unordered_set<std::string> names;for(unsigned i=0;i<count;++i){size_t at=size_t(table)+24*i;if(bytes[at+12]!=2||!bytes[at+13]||!value<unsigned long long>(bytes,at+16))continue;auto n=string_at(bytes,size_t(value<unsigned long long>(bytes,at)));if(!n.empty())names.insert(std::move(n));}return {true,std::move(names)};
}
void update(const char* raw){
 auto& s=state();std::lock_guard lock(s.mutex);std::string name=raw?raw:"";if(name==s.current)return;s.current=name;
 bool external=s.validationExternal.contains(name);
 for(auto& group:s.external)if(group.stages.contains(name))for(auto& module:group.modules)if(GetModuleHandleW(module.c_str())){external=true;break;}
 s.character.store(!external,std::memory_order_release);s.material.store(!external&&s.owned.contains(name),std::memory_order_release);s.generation.fetch_add(1,std::memory_order_release);
}
void set_stage(void* previous,void* current){state().stage(previous,current);const char* name=nullptr;if(current){auto* data=*reinterpret_cast<char**>(static_cast<char*>(current)+0x10);if(data)name=*reinterpret_cast<const char**>(data);}update(name);}
template<class T>T* select(T* shader){auto& s=state();auto it=s.lookup.find(shader);if(it==s.lookup.end())return shader;return static_cast<T*>(material_enabled()?it->second->replacement.Get():it->second->native.Get());}
void STDMETHODCALLTYPE set_vs(ID3D11DeviceContext* c,ID3D11VertexShader* v,ID3D11ClassInstance* const* classes,UINT count){std::lock_guard lock(state().mutex);state().vs(c,select(v),classes,count);}
void STDMETHODCALLTYPE set_ps(ID3D11DeviceContext* c,ID3D11PixelShader* p,ID3D11ClassInstance* const* classes,UINT count){std::lock_guard lock(state().mutex);state().ps(c,select(p),classes,count);}
void refresh(ID3D11DeviceContext* c){
 auto& s=state();unsigned generation=s.generation.load(std::memory_order_acquire);if(s.appliedContext==c&&s.appliedGeneration==generation)return;
 std::lock_guard lock(s.mutex);ComPtr<ID3D11VertexShader> v;ComPtr<ID3D11PixelShader> p;c->VSGetShader(&v,nullptr,nullptr);c->PSGetShader(&p,nullptr,nullptr);
 auto* chosenV=select(v.Get());auto* chosenP=select(p.Get());if(chosenV!=v.Get())s.vs(c,chosenV,nullptr,0);if(chosenP!=p.Get())s.ps(c,chosenP,nullptr,0);s.appliedContext=c;s.appliedGeneration=generation;
}
void STDMETHODCALLTYPE draw_indexed(ID3D11DeviceContext* c,UINT n,UINT start,INT base){refresh(c);state().indexed(c,n,start,base);}
void STDMETHODCALLTYPE draw(ID3D11DeviceContext* c,UINT n,UINT start){refresh(c);state().draw(c,n,start);}
void STDMETHODCALLTYPE draw_indexed_instanced(ID3D11DeviceContext* c,UINT a,UINT b,UINT v,INT base,UINT i){refresh(c);state().indexedInstances(c,a,b,v,base,i);}
void STDMETHODCALLTYPE draw_instanced(ID3D11DeviceContext* c,UINT a,UINT b,UINT v,UINT i){refresh(c);state().instances(c,a,b,v,i);}
}
std::unordered_set<std::string> parse_ft_database(std::span<const unsigned char> b){
 if(b.size()<32)return {};auto count=value<unsigned>(b,0),offset=value<unsigned>(b,4);if(!count||count>65536||offset<16||offset>b.size()||count>(b.size()-offset)/0x70)return {};
 std::unordered_set<std::string> out;for(unsigned i=0;i<count;++i){auto name=string_at(b,value<unsigned>(b,offset+size_t(i)*0x70));if(name.empty())return {};out.insert(std::move(name));}return out;
}
bool material_enabled(){return !state().enabled.load(std::memory_order_relaxed)||state().material.load(std::memory_order_acquire);}
bool character_enabled(){return !state().enabled.load(std::memory_order_relaxed)||state().character.load(std::memory_order_acquire);}
void initialize(){
 auto& s=state();auto base=reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(base);auto* pe=reinterpret_cast<IMAGE_NT_HEADERS64*>(base+dos->e_lfanew);if(pe->FileHeader.TimeDateStamp!=0x635b31ab||pe->OptionalHeader.SizeOfImage!=0x23e73000)return;
 s.enabled.store(true);HMODULE module{};wchar_t path[32768]{};if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(&initialize),&module)||!GetModuleFileNameW(module,path,32768))return;
 auto root=std::filesystem::path(path).parent_path();toml::table own;bool found=false;
 for(int i=0;i<5&&!root.empty();++i){own=config(root/L"config.toml");if(own.contains("include")||own.contains("dll")){found=true;break;}root=root.parent_path();}
 if(!found)return;s.owned=load_stages(roots(root,own));
 std::error_code ec;for(std::filesystem::directory_iterator it(root.parent_path(),ec),end;!ec&&it!=end;it.increment(ec)){
  if(!it->is_directory(ec)||it->path()==root)continue;auto t=config(it->path()/L"config.toml");if(!t["enabled"].value_or(true)||!t["reflect_full"].value_or(false))continue;
  External group;auto paths=roots(it->path(),t);bool parsed=false;for(auto& r:paths){auto [ok,names]=x_stages(r/L"rom"/L"firstread_x.bin");parsed|=ok;group.stages.insert(names.begin(),names.end());}
  if(!parsed)group.stages=load_stages(paths);
  if(auto* a=t["dll"].as_array())for(auto& x:*a)if(auto v=x.value<std::string>())group.modules.push_back((it->path()/std::filesystem::u8path(*v)).lexically_normal());
  if(!group.stages.empty()&&!group.modules.empty())s.external.push_back(std::move(group));
 }
 s.stage=reinterpret_cast<SetStage>(base+0x1a47c0a0);const unsigned char signature[]{0x40,0x57,0x48,0x83,0xec,0x20};auto* entry=reinterpret_cast<unsigned char*>(s.stage);
 if(std::memcmp(entry,signature,sizeof signature)&&entry[0]!=0xe9&&!(entry[0]==0xff&&entry[1]==0x25))return;
 if(DetourTransactionBegin()!=NO_ERROR)return;LONG e=DetourUpdateThread(GetCurrentThread());if(!e)e=DetourAttach(reinterpret_cast<PVOID*>(&s.stage),reinterpret_cast<PVOID>(set_stage));if(e)DetourTransactionAbort();else DetourTransactionCommit();
}
bool replacement_available(){return state().installed;}
void register_shader(ID3D11DeviceChild* native,ID3D11DeviceChild* replacement,bool vertex){auto& s=state();std::lock_guard lock(s.mutex);auto pair=std::make_unique<Pair>();pair->native=native;pair->replacement=replacement;pair->vertex=vertex;s.lookup[native]=s.lookup[replacement]=pair.get();s.pairs.push_back(std::move(pair));}
void hook_context(ID3D11Device* d){
 auto& s=state();std::lock_guard lock(s.mutex);if(s.installed)return;ComPtr<ID3D11DeviceContext> c;d->GetImmediateContext(&c);auto** v=*reinterpret_cast<void***>(c.Get());s.vs=reinterpret_cast<SetVS>(v[11]);s.ps=reinterpret_cast<SetPS>(v[9]);s.indexed=reinterpret_cast<DrawIndexed>(v[12]);s.draw=reinterpret_cast<Draw>(v[13]);s.indexedInstances=reinterpret_cast<DrawIndexedInstanced>(v[20]);s.instances=reinterpret_cast<DrawInstanced>(v[21]);
 if(DetourTransactionBegin()!=NO_ERROR)return;LONG e=DetourUpdateThread(GetCurrentThread());
 auto attach=[&](auto& original,auto hook){if(!e)e=DetourAttach(reinterpret_cast<PVOID*>(&original),reinterpret_cast<PVOID>(hook));};attach(s.vs,set_vs);attach(s.ps,set_ps);attach(s.indexed,draw_indexed);attach(s.draw,draw);attach(s.indexedInstances,draw_indexed_instanced);attach(s.instances,draw_instanced);if(e){DetourTransactionAbort();return;}s.installed=DetourTransactionCommit()==NO_ERROR;
}
void set_validation_stages(std::unordered_set<std::string> own,std::unordered_set<std::string> external){auto& s=state();s.enabled=true;s.validation=true;s.owned=std::move(own);s.validationExternal=std::move(external);s.current="!uninitialized";update(nullptr);}
void set_validation_stage(const char* name){update(name);}
unsigned database_read_count(){return state().reads.load();}
}
