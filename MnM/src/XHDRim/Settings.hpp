#include <map>
#include <charconv>
#include <cmath>
#include <iomanip>
#include <array>
#include <sstream>
namespace xr {
using Data=std::array<float,24>;
constexpr Data defaults={1,1,1,0, 0,1,0,1, 1,1,0,0.2f, 1,.6f,1,1, 0,3,.1f,.5f,1};
constexpr Data limits={4,4,4,8,1,1,1,1,2,4,2,1,2,2,2,2,5,10,2,1,2};
Data state=defaults;
std::atomic<bool> enabled{false};
std::mutex gate;
int pv=-1;
std::filesystem::path folder;
bool valid(const Data& v){
 for(int i=0;i<21;i++)if(!std::isfinite(v[i])||v[i]>limits[i]||v[i]<(i>=4&&i<=6?-1.f:i==8||i==9?.01f:0.f))return false;
 return v[10]==std::floor(v[10]);
}
}
namespace xr {
int cut=-1,token=0;
std::string stage;
std::filesystem::path target,baseLight;
constexpr char beginTag[]="# NewXHDRim 8 v1";
constexpr char endTag[]="# EndNewXHDRim";
bool contents(const std::filesystem::path& path,std::string& s){
 std::ifstream f(path,std::ios::binary);if(!f)return false;
 s.assign(std::istreambuf_iterator<char>(f),{});return !f.bad();
}
constexpr char first[]="id_start 8";
constexpr char last[]="id_end 8";
constexpr int order[]={12,13,14,15,0,1,2,11,8,9,7,3,4,5,6,10};
constexpr const char* fields[]={"ambient","diffuse","specular","position"};
// Only normalize the optional comment prefix inside light 8.
bool normalizeRim(std::string& s){
 bool inside=false,found=false;
 for(size_t a=0;a<s.size();){
  auto z=s.find_first_of("\r\n",a);if(z==s.npos)z=s.size();
  auto line=s.substr(a,z-a);
  auto b=line.find_first_not_of(" \t");
  if(b!=line.npos&&line[b]=='#')b=line.find_first_not_of(" \t",b+1);
  if(b!=line.npos){
   auto text=line.substr(b);
   text.resize(text.find_last_not_of(" \t")+1);
   std::istringstream words(text);std::string tag,id,more;words>>tag>>id;
   if(tag=="id_start"&&id=="8"){
    if(found||words>>more)return false;
    inside=found=true;text=first;
   }
   if(inside){
    if(tag=="id_end"){
     if(id!="8"||words>>more)return false;
     inside=false;text=last;
    }else if(tag=="group_end"||tag=="EOF"||(tag=="id_start"&&id!="8"))return false;
    s.replace(a,z-a,text);z=a+text.size();
   }
  }
  a=z+1;
 }
 return !inside;
}
int parse(std::string s,Data& result,bool* on=nullptr){
 if(!normalizeRim(s))return -1;
 auto pos=s.find(first);
 if(pos!=s.npos){
  if(s.find(first,pos+1)!=s.npos||s.find(beginTag)!=s.npos)return -1;
  std::istringstream in(s.substr(pos));in.imbue(std::locale::classic());
  auto key=[&](const char* name){std::string a;return in>>a&&a==name;};
  int n;Data d=defaults;int i=0;
  if(!key("id_start")||!(in>>n)||n!=8||!key("type")||!(in>>n)||(n!=3&&n!=0))return -1;
  bool spot=n==3;
  for(auto field:fields){
   if(!key(field))return -1;
   for(int j=0;j<4;++j)if(!(in>>d[order[i++]]))return -1;
  }
  in>>std::ws;auto cursor=in.tellg();
  if(key("bloom")){
   for(int j=16;j<21;++j)if(!(in>>d[j]))return -1;
  }else{in.clear();in.seekg(cursor);}
  if(!key("id_end")||!(in>>n)||n!=8||!valid(d))return -1;
  if(on)*on=spot;
  result=d;return 1;
 }
 auto start=s.find(beginTag);
 if(start==std::string::npos)return 0;
 auto end=s.find(endTag,start);
 if(end==std::string::npos||s.find(beginTag,start+1)!=std::string::npos)return -1;
 std::istringstream f(s.substr(start+sizeof(beginTag)-1,end-start-sizeof(beginTag)+1));
 f.imbue(std::locale::classic());Data d=defaults;std::string key,mark;int i=0;
 for(auto name:{"color","direction","shape","weights"}){
  if(!(f>>mark>>key)||mark!="#"||key!=name)return -1;
  for(int j=0;j<4;j++)if(!(f>>d[i++]))return -1;
 }
 if(!valid(d)||f>>key)return -1;
 if(on)*on=true;
 result=d;return 1;
}
namespace fs=std::filesystem;
fs::path devRoot,devScene,devBase,scene;
bool readFile(const fs::path& path){
 std::string s;if(path.empty()||!contents(path,s))return false;
 Data values=defaults;bool spot=false;
 if(parse(s,values,&spot)<0)return false;
 state=values;enabled=spot;return true;
}
// MM+ 43A819 opens light_pv%03d.farc. 439160 groups light records by
// the cNNN token, independently of the stage name used by the base light.
struct CutLight { Data data=defaults; bool on=false; bool own=false; };
struct LightArchive {
 int id=-1;
 bool present=false;
 std::map<int,CutLight> cuts;
 static unsigned be(const char* p){
  auto b=reinterpret_cast<const unsigned char*>(p);
  return (unsigned(b[0])<<24)|(unsigned(b[1])<<16)|(unsigned(b[2])<<8)|b[3];
 }
 void load(int pvId){
  if(id==pvId)return;
  id=pvId;cuts.clear();present=false;
  if(id<1)return;
  char file[64];sprintf_s(file,"light_pv%03d.farc",id);
  auto path=folder/file;
  std::error_code ec;present=fs::is_regular_file(path,ec);
  if(!present||fs::file_size(path,ec)>64*1024*1024)return;
  std::string bytes;
  if(!contents(path,bytes)||bytes.size()<12||bytes.compare(0,4,"FArc"))return;
  size_t end=8ull+be(bytes.data()+4);
  if(end<12||end>bytes.size())return;
  std::map<int,CutLight> records;
  for(size_t i=12;i<end;){
   auto z=bytes.find(char(0),i);
   if(z==bytes.npos||z+9>end)return;
   std::string_view key(bytes.data()+i,z-i);
   auto off=be(bytes.data()+z+1),len=be(bytes.data()+z+5);
   i=z+9;
   if(off<end||off>bytes.size()||len>bytes.size()-off)return;
   if(!key.starts_with("light_pv")||!key.ends_with(".txt")||len>1024*1024)continue;
   auto c=key.rfind("_c");
   if(c==key.npos||c<9||c+9!=key.size())continue;
   int field=-1,source=-1;
   auto start=key.data()+c+2;
   auto num=std::from_chars(start,start+3,field);
   if(num.ec!=std::errc{}||num.ptr!=start+3||field<0)continue;
   std::from_chars(key.data()+8,key.data()+c,source);
   CutLight entry;entry.own=source==id;
   if(auto prior=records.find(field);prior!=records.end()&&prior->second.own&&!entry.own)continue;
   if(parse(bytes.substr(off,len),entry.data,&entry.on)!=1)entry.on=false;
   records[field]=entry;
  }
  cuts.swap(records);
 }
} archive;
void selectPv(int id,int field,std::string_view nativeName){
 std::lock_guard lock(gate);
 if(id==pv&&field==cut&&stage==nativeName)return;
 stage=nativeName;
 pv=id;cut=field;enabled=false;state=defaults;target.clear();baseLight.clear();scene.clear();devBase.clear();devScene.clear();
 token=token>=0x7ffffffe?1:token+1;
 archive.load(id);
 if(id<1)return;
 if(field>=0&&archive.present){
  if(auto it=archive.cuts.find(field);it!=archive.cuts.end()){
   state=it->second.data;enabled=it->second.on;
  }
 }
 if(stage.empty()||stage.size()>80||stage.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")!=std::string::npos)return;
 auto stem="light_"+stage;
 baseLight=folder/(stem+".txt");
 char suffix[40];sprintf_s(suffix,"_c%03d.txt",cut);
 scene=folder/("light_pv"+std::to_string(pv))/(stem+suffix);
 std::error_code ec;
 target=cut>=0?scene:baseLight;
 if(!std::filesystem::is_regular_file(target,ec))target.clear();
 if(cut<0)scene.clear();
 if(!devRoot.empty()){
  devBase=devRoot/stage/baseLight.filename();
  if(cut>=0)devScene=devRoot/stage/scene.filename();
 }
 if(cut>=0&&archive.present){target.clear();return;}
 readFile(target);
}
bool saveTo(const fs::path& target){
 std::string s;if(target.empty()||!contents(target,s))return false;
 if(!normalizeRim(s))return false;
 auto eof=s.find("\nEOF");if(eof==s.npos)return false;
 Data tmp{};if(parse(s,tmp)<0)return false;
 std::string nl=s.find("\r\n")!=s.npos?"\r\n":"\n";
 auto old=s.find(beginTag);
 if(old!=s.npos){
  if(old<eof)return false;
  s.erase(old,s.find(endTag,old)+sizeof(endTag)-1-old);
 }
 std::ostringstream f;f.imbue(std::locale::classic());f<<std::showpoint<<std::setprecision(6)<<first<<nl<<"type "<<(enabled?3:0)<<nl;
 int i=0;for(auto field:fields){
  f<<field;for(int j=0;j<4;++j)f<<' '<<state[order[i++]];f<<nl;
 }
 f<<"bloom";for(int j=16;j<21;++j)f<<' '<<state[j];f<<nl<<last;
 auto a=s.find(first);
 if(a!=s.npos){
  auto z=s.find(last,a);if(z==s.npos||s.substr(a,z-a).find("\nid_")!=s.npos)return false;
  s.replace(a,z+sizeof(last)-1-a,f.str());
 }else{
  auto end=s.find("group_end 0");
  if(end==s.npos||end>eof||s.find("id_end 7")>=end)return false;
  s.insert(end,f.str()+nl);
 }
 auto temp=target;temp+=L".xr8.tmp";
 std::ofstream out(temp,std::ios::binary);out<<s;out.close();
 return out&&MoveFileExW(temp.c_str(),target.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
}

fs::file_time_type stamp(const fs::path& path){
 std::error_code ec;return fs::last_write_time(path,ec);
}
fs::file_time_type beforeScene,beforeBase;
void beforeSave(){beforeScene=stamp(devScene);beforeBase=stamp(devBase);}
bool afterSave(bool byCut){
 if(!devScene.empty()&&stamp(devScene)!=beforeScene)return saveTo(devScene);
 if(!byCut&&!devBase.empty()&&stamp(devBase)!=beforeBase)return saveTo(devBase);

 return false;
}
// EXE 43ADAA updates the same MSVC string copied by Debug at 43B390.
// 43AF26 reads the active field key, -1 after a stage switch.
void followLight(int id,const unsigned char* exe){
 if(id<=0){selectPv(-1,-1,{});return;}
 auto str=exe+0x16eab80;
 size_t length=0,capacity=0;int field=-1;
 memcpy(&length,str+16,8);memcpy(&capacity,str+24,8);
 memcpy(&field,exe+0x16eaba4,4);
 if(!length||length>80||capacity<length||field< -1||field>99999){selectPv(id,-1,{});return;}
 char buf[81]{};
 if(capacity<16)memcpy(buf,str,length);
 else{
  const void* heap=nullptr;memcpy(&heap,str,8);SIZE_T got=0;
  if(!ReadProcessMemory(GetCurrentProcess(),heap,buf,length,&got)||got!=length){selectPv(id,-1,{});return;}
 }
 selectPv(id,field,{buf,length});
}
}
