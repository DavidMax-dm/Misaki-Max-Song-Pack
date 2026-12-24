#include "../Runtime.inl"
using namespace mnm_rim;
#include <iostream>
int main(int argc,char**argv){
 if(argc!=2)return 1;
 std::ifstream db(argv[1]);readDb(db);
 if(!songs.contains(901)||songs.contains(1))return 2;
 std::vector<unsigned char> g(0x30000);
 native_ready=true;
 xr::folder=std::filesystem::temp_directory_path()/("xr8-test-"+std::to_string(GetCurrentProcessId()));
 std::vector<unsigned char> exe(0x16eac00);lightExe=exe.data();
 g[0]=1;
 for(int id:songs){memcpy(g.data()+16,&id,4);update_pv(g.data());if(!active)return 3;}

 for(int fogId:{942,70211}){
  memcpy(g.data()+16,&fogId,4);update_pv(g.data());
  if(xr::enabled||xr::pv>0||XHDRim8(0,0,nullptr))return 79;
 }
 xr::folder=std::filesystem::path(argv[1]).parent_path()/"light_param";

 auto real=xr::folder;
 auto test=std::filesystem::temp_directory_path()/("xr8-test-"+std::to_string(GetCurrentProcessId()));
 auto dir=test/"light_pv976";std::filesystem::create_directories(dir);
 for(auto field:{1,2}){
  xr::selectPv(976,field,"pv70238");std::cout<<xr::target<<"\n";
  std::filesystem::copy_file(xr::target,dir/xr::target.filename());
 }
 xr::folder=test;
 int id=976;memcpy(g.data()+16,&id,4);

 auto seek=[&](int field,const char* name="pv70238"){
  auto base=exe.data()+0x16eab80;size_t len=strlen(name),cap=15;
  memcpy(base,name,len);memcpy(base+16,&len,8);memcpy(base+24,&cap,8);memcpy(base+36,&field,4);
  active=true;xr::followLight(976,exe.data());
 };
 seek(1);if(xr::cut!=1)return 7;
 int first=XHDRim8(0,0,nullptr);auto d=xr::defaults;d[3]=2.25f;
 if(xr::enabled||!XHDRim8(10,first,nullptr))return 22;
 float controls[5]={2,4,.2f,.7f,.3f};
 if(!XHDRim8(13,first,controls))return 30;
 memcpy(d.data()+16,controls,20);
 if(!XHDRim8(1,first,d.data())||!xr::saveTo(xr::target))return 8;
 update_pv(g.data());auto owner=reinterpret_cast<uintptr_t>(g.data());
 ending(owner);g[0x2d17d]=1;g[0]=0;
 int none=-1;memcpy(exe.data()+0x16eaba4,&none,4);
 update_pv(g.data());for(int i=0;i<240;i++)frame();
 if(!active||!xr::enabled||xr::state!=d||xr::token!=first)return 41;
 release_lights(owner+1);if(!active)return 42;
 release_lights(owner);if(active||xr::enabled||xr::pv!=-1||xr::token==first)return 43;
 g[0]=1;g[0x2d17d]=0;seek(1);update_pv(g.data());
 g[0x2d17d]=1;update_pv(g.data());g[0x2d17d]=0;g[0xd0]=1;
 update_pv(g.data());if(holding||!active||xr::state!=d)return 44;
 std::cout<<"PASS end hold, 240 presents, native light cleanup and retry\n";
 seek(2);if(xr::cut!=2||xr::state[3]!=0||XHDRim8(1,first,d.data()))return 9;
 seek(1);if(!xr::enabled||xr::state!=d)return 10;
 d[3]=3;if(!XHDRim8(1,xr::token,d.data())||!xr::saveTo(xr::target))return 11;
 std::string orig,now;xr::contents(real/"light_pv976"/xr::target.filename(),orig);xr::contents(xr::target,now);
 auto legacy=now;auto extra=legacy.find( "bloom ");if(extra==legacy.npos)return 31;
 legacy.erase(extra,legacy.find("id_end 8",extra)-extra);
 xr::Data prior{};if(xr::parse(legacy,prior)!=1||prior[16]!=0||prior[20]!=1)return 32;
 if(xr::parse(now,d)!=1||d[3]!=3)return 12;
 std::string compat;
 std::istringstream lines(now.substr(now.find(xr::first)));
 for(std::string line;std::getline(lines,line);){compat+="# "+line+"\n";if(line.starts_with(xr::last))break;}
 if(xr::parse(compat,prior)!=1||prior!=d)return 71;
 if(now.find("# id_start 8")!=now.npos||now.find("# bloom")!=now.npos)return 76;
 auto start=now.find(xr::first);
 if(start==now.npos)return 16;
 now.erase(start,now.find("group_end 0",start)-start);auto old=orig.find(xr::first);if(old!=orig.npos){
  old=orig.rfind('\n',old)+1;orig.erase(old,orig.find("group_end 0",old)-old);
 }if(now!=orig)return 17;
 xr::devRoot=test/"dev";std::filesystem::create_directories(xr::devRoot/"pv70238");
 seek(2);xr::beforeSave();std::filesystem::copy_file(real/"light_pv976"/xr::target.filename(),xr::devScene);
 XHDRim8(10,xr::token,nullptr);xr::state[3]=4;if(!XHDRim8(7,xr::token,nullptr))return 18;
 std::string saved;if(!xr::contents(xr::devScene,saved))return 77;
 auto a=saved.find("id_start 8"),z=saved.find("id_end 8");
 if(a==saved.npos||z==saved.npos||z<a||saved.find("# id_start 8")!=saved.npos||
    saved.substr(a,z-a).find("#")!=saved.npos||saved.find("id_start 8",a+1)!=saved.npos)return 78;
 auto path=xr::devScene;seek(1);if(xr::state[3]!=3)return 19;
 seek(2);if(xr::state[3]!=0||xr::enabled)return 21;
 if(!XHDRim8(11,xr::token,nullptr)||xr::state[3]!=4||!xr::enabled)return 23;
 if(!XHDRim8(9,xr::token,nullptr)||!xr::saveTo(path)||!XHDRim8(10,xr::token,nullptr))return 24;
 if(!XHDRim8(11,xr::token,nullptr)||xr::state[3]!=4||xr::enabled)return 25;
 auto base=xr::devBase;
 std::filesystem::copy_file(path,base);
 xr::enabled=true;xr::state[3]=2.5f;if(!xr::saveTo(base))return 29;
 seek(-1);if(xr::enabled||xr::state[3]!=0)return 26;
 if(!XHDRim8(3,xr::token,nullptr)||!xr::enabled||xr::state[3]!=2.5f)return 27;
 seek(2);if(xr::enabled||xr::state[3]!=0)return 28;
 std::filesystem::remove(base);
 std::cout<<"PASS OFF persistence, dev only on LOAD, base 2.5 isolated from c002\n";
 std::filesystem::remove(path);std::filesystem::remove(path.parent_path());std::filesystem::remove(xr::devRoot);
 xr::folder=real;
 xr::selectPv(974,2,"pv70236s01");if(xr::target.filename()!="light_pv70236s01_c002.txt")return 13;
 xr::selectPv(974,109,"pv70236s02");if(xr::target.filename()!="light_pv70236s02_c109.txt")return 14;
 xr::selectPv(974,-1,"pv70236s02");if(xr::target.filename()!="light_pv70236s02.txt")return 15;
 std::cout<<"PASS stage S01/S02, base, ";
 std::cout<<"PASS 976 c001 -> c002 -> rewind, stale save rejected, native bytes retained, repeat save\n";
 for(auto& f:std::filesystem::directory_iterator(dir))std::filesystem::remove(f.path());
 std::filesystem::remove(dir);std::filesystem::remove(test);
}

