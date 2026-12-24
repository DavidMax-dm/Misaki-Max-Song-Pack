#include "../src/EyeHighlight/Control.hpp"
#include "../src/ScriptPvDscParser.hpp"
#include <fstream>
#include <filesystem>
#include <iostream>
#include <stdexcept>
void check(bool v,const char*s){if(!v)throw std::runtime_error(s);}
int main(){try{
 using namespace eye_highlight;
 std::vector<Key> k{{0,5,0},{100,5,9},{200,-1,20},{200,0,11},{300,5,10}};
 check(at(k,0,true)[5]==0,"zero hides only target highlight");
 check(at(k,100,true)[5]==9,"one decimal strength");
 check(at(k,200,true)[0]==11 && at(k,200,true)[5]==20,"same-tick stable override");
 check(at(k,300,true)[5]==10,"restore native default");
 check(at(k,0,true)[5]==0,"rewind recomputes state");
 check(at(k,200,false)[5]==10,"inactive session restores default");
 auto v=at(k,200,true);check(resolve(1u<<5,v)==20,"owner slot");
 check(resolve((1u<<5)|1,v)==10,"ambiguous owner fails closed");
 v.fill(20);check(resolve(33,v)==20,"shared owners may agree");
 check(resolve(0,v)==10,"unknown material unchanged");
 check(eye_material("eye_l_CH_EYEBALL_SD003Z")&&!eye_material("EYEBROW"),"material isolation");
 check(!valid(6,10)&&!valid(-2,10)&&!valid(0,-1)&&!valid(0,10001),"invalid values rejected");
 check(script_pv::ft_parameter_count(opcode)==2,"extension count");
 auto dir=std::filesystem::temp_directory_path()/"EyeHighlightTests";std::filesystem::create_directories(dir);
 auto file=dir/"pv_961_eyehighlight.dsc";
 std::int32_t words[]{0x15122517,1,0,187,5,20,1,100,187,5,10,0};
 std::ofstream out(file,std::ios::binary);out.write(reinterpret_cast<char*>(words),sizeof(words));out.close();
 std::vector<script_pv::DscEvent> parsed;std::string error;
 check(script_pv::parse_ft_dsc(file,parsed,error)&&parsed.size()==2,"DSC parses without shifting END/TIME");
 check(parsed[0].parameters[0]==5&&parsed[0].parameters[1]==20&&parsed[1].time==100,"parameter/time isolation");
 std::cout<<"PASS: strengths, role isolation, shared owner safety, TIME/END, rewind, lifecycle and opcode187\n";
 return 0;
}catch(std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
