#pragma once
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <vector>
namespace eye {
class Timeline {
    struct Key { int32_t tick; bool enabled; };
    std::vector<Key> keys;
public:
    static Timeline parse(const std::vector<int32_t>& words) {
        if(words.empty() || (words[0]!=0x15122517 && words[0]!=0x14050921))throw std::runtime_error("Expected FT DSC signature");
        Timeline result;int32_t tick=0;bool ended=false;
        for(size_t i=1;i<words.size();) {
            auto op=words[i++];
            if(op==0){if(i!=words.size())throw std::runtime_error("Data after END");ended=true;break;}
            if(op!=1 && op!=182)throw std::runtime_error("Only TIME, EYESWAP and END are allowed");
            if(i==words.size())throw std::runtime_error("Missing parameter");
            auto value=words[i++];
            if(op==1){if(value<tick)throw std::runtime_error("TIME must be nonnegative and ordered");tick=value;}
            else {if(value!=0 && value!=1)throw std::runtime_error("EYESWAP requires 0 or 1");result.keys.push_back({tick,value==1});}
        }
        if(!ended)throw std::runtime_error("Missing END");
        return result;
    }
    static Timeline load(const std::filesystem::path& path) {
        std::ifstream input(path,std::ios::binary|std::ios::ate);
        if(!input)throw std::runtime_error("Cannot open DSC");
        auto size=input.tellg();
        if(size<4 || size>4*1024*1024 || size%4)throw std::runtime_error("Invalid DSC size");
        std::vector<int32_t> words(static_cast<size_t>(size)/4);
        input.seekg(0);input.read(reinterpret_cast<char*>(words.data()),size);
        if(!input)throw std::runtime_error("Incomplete DSC read");
        return parse(words);
    }
    bool enabled_at(int64_t tick,bool playing=true) const {
        if(!playing)return true;
        auto it=std::upper_bound(keys.begin(),keys.end(),tick,[](int64_t t,const Key& k){return t<k.tick;});
        return it==keys.begin()?true:std::prev(it)->enabled;
    }
};
}
