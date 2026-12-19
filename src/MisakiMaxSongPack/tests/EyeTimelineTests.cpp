#include "../src/EyeTextureSwap/eye_timeline.hpp"
#include <iostream>
int main(){
    auto t=eye::Timeline::parse({0x15122517,1,0,182,0,1,100000,182,1,0});
    if(t.enabled_at(0)||t.enabled_at(99999)||!t.enabled_at(100000)||t.enabled_at(0)||!t.enabled_at(0,false))return 1;
    for(auto words:std::vector<std::vector<int32_t>>{{0x15122517,182},{0x15122517,182,3,0},{0x15122517,1,10,1,0,0},{0x15122517,7,0},{0x15122517,182,1},{0x15122517,0,1}}){
        try{eye::Timeline::parse(words);return 2;}catch(const std::runtime_error&){}
    }
    if(!eye::Timeline::parse({0x15122517,0}).enabled_at(0))return 3;
    if(eye::Timeline::parse({0x14050921,1,0,182,0,0}).enabled_at(0))return 4;
    std::cout<<"PASS: TIME boundaries, off/on, rewind, inactive PV, malformed scripts\n";
}
