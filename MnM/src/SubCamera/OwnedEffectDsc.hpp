#pragma once
#include "MainDscPlan.hpp"
#include <filesystem>
#include <fstream>
#include <string>
namespace owned_effect_dsc {
using mgf_main_dsc::Plan;
inline Plan parse(int pv,const std::vector<std::int32_t>& words) {
    if(words.empty())throw std::runtime_error("empty effect DSC");
    Plan p;p.pv=pv;int tick=0;std::size_t pos=0;
    if(words[0]==0x14050921 || words[0]==0x15122517)pos=1;
    if(words[0]==0x43535650) {
        bool found=false;
        for(std::size_t i=1;i+1<words.size();++i)if(words[i]==0x13120420){pos=i+2;found=true;break;}
        if(!found)throw std::runtime_error("missing inner DSC");
    }
    for(;pos<words.size();) {
        const int op=words[pos++];if(op==0 || op==32) {
            std::stable_sort(p.events.begin(),p.events.end(),[](auto&a,auto&b){return a.tick<b.tick;});return p;
        }
        int count=op>=0 && op<107 ? mgf_main_dsc::kLengths[op] : -1;
        switch(op) {
        case 111:case 164:count=2;break;
        case 165:case 170:case 182:case 183:case 185:count=1;break;
        case 166:case 172:case 179:count=7;break;
        case 167:count=12;break;case 168:count=20;break;
        case 169:case 177:count=9;break;case 171:case 178:count=10;break;
        case 173:case 175:count=2;break;case 174:case 180:count=3;break;
        case 176:case 184:count=16;break;case 181:count=6;break;
        }
        if(count<0 || pos+count>words.size() || op==65)throw std::runtime_error("unsupported/truncated effect command");
        if(op==1)tick=words[pos];
        if(op==170)p.events.push_back({0,tick,words[pos]!=0});
        pos+=count;
    }
    throw std::runtime_error("effect DSC missing END");
}
inline bool enabled_at(const Plan& plan,std::int64_t ns) {
    if(ns<0)return false;bool state=false;
    for(const auto&e:plan.events){if(e.tick>ns/10000)break;state=e.enabled;}
    return state;
}
inline std::filesystem::path path_for(const std::filesystem::path& root,int pv) {
    const auto dir=std::filesystem::weakly_canonical(root/"rom"/"script_effect");
    auto path=dir/("pv_"+std::to_string(pv)+"_effect.dsc");
    // PV IDs and source effect filenames can differ (PV970 -> PV70233).
    // Consult only the owning mod's PV DB, never the game's merged roots.
    std::ifstream db(root/"rom"/"mod_pv_db.txt");std::string line;
    const auto key="pv_"+std::to_string(pv)+".effect.script_file";
    while(std::getline(db,line)) {
        auto eq=line.find('=');if(eq==std::string::npos)continue;
        auto trim=[](std::string v){auto a=v.find_first_not_of(" \t\r");return a==std::string::npos?std::string():v.substr(a,v.find_last_not_of(" \t\r")-a+1);};
        if(trim(line.substr(0,eq))!=key)continue;
        auto relative=std::filesystem::u8path(trim(line.substr(eq+1)));
        if(relative.is_absolute() || relative.has_root_name())throw std::runtime_error("absolute effect path");
        path=std::filesystem::weakly_canonical(root/relative);break;
    }
    path=std::filesystem::weakly_canonical(path);
    if(path.parent_path()!=dir || path.extension()!=L".dsc")throw std::runtime_error("effect outside own script_effect");
    return path;
}
}
