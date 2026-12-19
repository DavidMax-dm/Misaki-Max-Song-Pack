#include "../src/OwnedEffectDsc.hpp"
#include <cstdlib>
#include <iostream>
using namespace owned_effect_dsc;
void check(bool b){if(!b)std::abort();}
int main(int argc,char**argv){
    const std::vector<std::int32_t> words{0x15122517,1,100,170,1,166,0,0,0,0,0,0,0,1,200,170,0,1,200,170,2,1,300,170,0,0};
    auto p=parse(970,words);check(p.events.size()==4);
    check(!enabled_at(p,-1));check(!enabled_at(p,999999));
    check(enabled_at(p,1000000));check(enabled_at(p,2500000));
    check(!enabled_at(p,3000000));check(enabled_at(p,1500000)); // rewind
    check(parse(1,{0x15122517,1,0,0}).events.empty());
    bool rejected=false;try{parse(1,{0x15122517,170});}catch(...){rejected=true;}check(rejected);
    auto base=std::filesystem::temp_directory_path()/"SubCameraOwnedDscTest";
    std::filesystem::create_directories(base/"rom"/"script_effect");
    {std::ofstream f(base/"rom"/"mod_pv_db.txt");f<<"pv_970.effect.script_file=rom/script_effect/pv_70233_effect.dsc\n";}
    check(path_for(base,970).filename()=="pv_70233_effect.dsc");
    check(path_for(base,971).filename()=="pv_971_effect.dsc");
    {std::ofstream f(base/"rom"/"mod_pv_db.txt");f<<"pv_970.effect.script_file=rom/script/pv_970.dsc\n";}
    rejected=false;try{path_for(base,970);}catch(...){rejected=true;}check(rejected);
    if(argc>1){
      auto file=path_for(std::filesystem::u8path(argv[1]),970);
      std::ifstream in(file,std::ios::binary|std::ios::ate);check(bool(in));auto size=in.tellg();check(size>0&&size%4==0);
      std::vector<std::int32_t> w(static_cast<std::size_t>(size)/4);in.seekg(0);in.read(reinterpret_cast<char*>(w.data()),size);
      auto copy=w;auto real=parse(970,w);check(copy==w);
      std::cout<<"PV970 effect parsed, activation events="<<real.events.size()<<'\n';
    }
    std::cout<<"Owned effect DSC time/seek/order/path confinement/read-only tests PASS\n";
}
