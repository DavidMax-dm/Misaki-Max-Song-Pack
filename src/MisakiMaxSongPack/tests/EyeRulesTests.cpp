#include "config.hpp"
#include "pattern.hpp"
#include "../src/EyeTextureSwap/dsc_switch.hpp"
#include "TextureLoader.hpp"
#include <cstring>
static uint32_t field(const mmtex::Buffer& data,size_t offset) {
    uint32_t value;
    if(offset+4>data.size()) throw std::runtime_error("short TXP");
    std::memcpy(&value,data.data()+offset,4);
    return value;
}
#include <iostream>
#include <fstream>
#include <stdexcept>
void require(bool v,const char* s){if(!v)throw std::runtime_error(s);}
int main(int argc,char** argv){try{
    eye::DscSwitch toggle;require(toggle.enabled(),"existing PV default enabled");toggle.before(10);toggle.set(10,0);require(!toggle.enabled(),"EyeSwap off");toggle.before(20);toggle.set(20,1);require(toggle.enabled(),"EyeSwap on");toggle.before(15);require(!toggle.enabled(),"rewind restores last preceding toggle");toggle.before(5);require(toggle.enabled(),"rewind before first toggle restores default");toggle.set(5,9);require(toggle.enabled(),"invalid parameter ignored");toggle.set(5,0);toggle.reset();require(toggle.enabled(),"PV restart clears toggle state");
    require(eye::side("F_FACE_EYE_LEFT_COL")==0,"left match");require(eye::side("f_eye_right")==1,"right match");require(eye::side("EYEBROW")==-1,"brow must not match");
    require(eye::material_texture_id(11555798)==21462,"PV961 left packed runtime ID");require(eye::material_texture_id(13652951)==21463,"PV961 right packed runtime ID");require(eye::material_texture_id(UINT32_MAX)==UINT32_MAX,"invalid texture sentinel");
    auto temp=std::filesystem::temp_directory_path()/"EyeTextureSwapCheck";std::filesystem::create_directories(temp);
    auto file=temp/"mod_pv_db.txt";std::ofstream(file)<<"pv_961.chara.5.eye.left=rom/script_effect/pv_70225/eye left.png\n"<<"pv_961.chara.5.eye.right=\"O:/test/eye right.png\" # comment\n"<<"pv_961.chara.6.eye.left=invalid\n";
    eye::Rules rules;eye::read_db(file,temp,rules);require(rules.size()==1,"P6 zero based range");require(rules.at({961,5}).left==(temp/"rom/script_effect/pv_70225/eye left.png"),"relative root");require(rules.at({961,5}).right==std::filesystem::path("O:/test/eye right.png"),"absolute path");
    std::ofstream(file)<<"pv_961.chara.5.eye.left=lower-priority.png\n";eye::read_db(file,temp,rules);require(rules.at({961,5}).left.filename()=="eye left.png","priority preservation");
    std::vector<eye::Pair> original;for(uint32_t i=0;i<24;++i)original.push_back({i,100+i});auto merged=original;require(!eye::merge(merged,{25,200}),"native capacity");require(eye::merge(merged,{3,200}),"replace existing mapping");require(merged[3].destination==200 && original[3].destination==103,"per draw isolation");
    if(argc>1){auto actual=eye::read_rules(eye::data_roots(std::filesystem::u8path(argv[1])));auto it=actual.find({961,5});require(it!=actual.end(),"actual PV961 P6 config");for(auto p:{it->second.left,it->second.right}){auto set=mmtex::load(p);require(field(set,0)==0x03505854,"TXP3");mmtex::Buffer txp(set.begin()+16,set.end());require(field(txp,0)==0x04505854,"actual image import");auto mips=field(txp,4);require(mips>1,"mip generation");for(uint32_t i=0;i<mips;++i){auto at=field(txp,12+i*4);require(field(txp,at)==0x02505854,"mip header");require(at+24+field(txp,at+20)<=txp.size(),"mip payload bounds");}std::cout<<p.u8string()<<": "<<field(txp,field(txp,12)+4)<<"x"<<field(txp,field(txp,12)+8)<<" mips="<<mips<<'\n';}}
    std::cout<<"PASS: config, priority, native pattern capacity/isolation, image mip data\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
