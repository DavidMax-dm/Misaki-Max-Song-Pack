#pragma once
#include <cstdint>
#include <map>
namespace eye {
constexpr int32_t eye_swap_opcode=182;
class DscSwitch {
    std::map<int32_t,bool> keys;
    int32_t last=-1;
    bool value=true;
public:
    bool enabled() const {return value;}
    void reset(){keys.clear();last=-1;value=true;}
    void before(int32_t index){
        if(index<last){auto it=keys.lower_bound(index);value=it==keys.begin()?true:std::prev(it)->second;}
        last=index;
    }
    void set(int32_t index,int32_t parameter){if(parameter==0 || parameter==1){value=parameter==1;keys[index]=value;}}
};
}
