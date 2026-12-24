#include "config.hpp"
#include <toml.hpp>
#include <fstream>
#include <regex>
#include <algorithm>
#include <cctype>
namespace eye {
std::string trim(std::string s){auto a=s.find_first_not_of(" \t\r\n");if(a==s.npos)return {};return s.substr(a,s.find_last_not_of(" \t\r\n")-a+1);}
int side(const std::string& name){auto s=name;for(char& c:s)c=char(std::toupper(static_cast<unsigned char>(c)));bool l=s.find("EYE_LEFT")!=s.npos,r=s.find("EYE_RIGHT")!=s.npos;return l!=r?(l?0:1):-1;}
std::vector<std::filesystem::path> data_roots(const std::filesystem::path& game){
    std::vector<std::filesystem::path> out;toml::table config;
    try{config=toml::parse_file((game/"config.toml").string());}catch(...){}
    auto mods=game/std::filesystem::u8path(config["mods"].value_or(std::string("mods")));
    std::vector<std::filesystem::path> folders;
    if(auto priority=config["priority"].as_array();priority && !priority->empty()) {
        for(auto& n:*priority)if(auto s=n.value<std::string>())folders.push_back(mods/std::filesystem::u8path(*s));
    }else {std::error_code ec;for(auto& n:std::filesystem::directory_iterator(mods,ec))if(n.is_directory(ec))folders.push_back(n.path());std::sort(folders.begin(),folders.end());}
    for(auto& folder:folders)try{
        auto cfg=toml::parse_file((folder/"config.toml").string());if(!cfg["enabled"].value_or(true))continue;
        if(auto includes=cfg["include"].as_array())for(auto& n:*includes)if(auto s=n.value<std::string>();s && !s->empty())out.push_back((folder/std::filesystem::u8path(*s)).lexically_normal());
    }catch(...){}
    out.push_back(game);return out;
}
void read_db(const std::filesystem::path& file,const std::filesystem::path& root,Rules& rules){
    std::ifstream in(file);std::string line;static const std::regex pattern(R"(^pv_(\d+)\.chara\.([0-5])\.eye\.(left|right)\s*=\s*(.*?)\s*$)");
    while(std::getline(in,line)){
        if(line.size()>=3 && line.compare(0,3,"\xEF\xBB\xBF")==0)line.erase(0,3);line=trim(line);std::smatch m;if(!std::regex_match(line,m,pattern))continue;
        int pv;try{pv=std::stoi(m[1]);}catch(...){continue;}auto value=trim(m[4]);
        if(value.size()>=2 && (value.front()=='"' || value.front()=='\'')){
            auto end=value.find(value.front(),1);if(end==value.npos)continue;value=value.substr(1,end-1);
        }else {auto comment=value.find('#');if(comment!=value.npos)value=trim(value.substr(0,comment));}
        Key key{pv,std::stoi(m[2])};auto& rule=rules[key];auto& dest=m[3]=="left"?rule.left:rule.right;
        // The first active mod has priority, matching DML's ROM search order.
        if(!dest.empty() || value.empty())continue;
        auto p=std::filesystem::u8path(value);dest=p.is_absolute()?p:(root/p).lexically_normal();
    }
}
Rules read_rules(const std::vector<std::filesystem::path>& roots){Rules rules;
    for(auto& root:roots)for(auto dir:{root/"rom",root}) {std::error_code ec;std::vector<std::filesystem::path> files;
        for(auto& f:std::filesystem::directory_iterator(dir,ec)){if(!f.is_regular_file(ec))continue;auto name=f.path().filename().string();std::transform(name.begin(),name.end(),name.begin(),[](unsigned char c){return char(std::tolower(c));});if(name.find("pv_db")!=name.npos && f.path().extension()==".txt")files.push_back(f.path());}
        std::sort(files.begin(),files.end());for(auto& file:files)read_db(file,root,rules);
    }return rules;
}
}
