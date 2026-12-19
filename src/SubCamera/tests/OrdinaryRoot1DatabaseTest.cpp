#include "../src/MonitorDatabase.hpp"
#include <cassert>
#include <fstream>
#include <sstream>
#include <iostream>

std::string load(const char* path) {
    std::ifstream f(path); assert(f);
    return {std::istreambuf_iterator<char>(f), {}};
}
void rejects(std::string text) {
    try { std::istringstream s(text); monitor_db::parse(s); }
    catch (const std::runtime_error&) { return; }
    assert(false);
}
std::string replace(std::string s, const std::string& from, const std::string& to) {
    auto pos=s.find(from); assert(pos!=std::string::npos); s.replace(pos,from.size(),to); return s;
}
int main(int argc, char** argv) {
    assert(argc==3 || argc==4);
    auto source=load(argv[1]); std::istringstream input(source);
    const auto cameras=monitor_db::parse(input); assert(cameras.size()==1);
    const auto& c=cameras[0];
    assert(c.pv==950 && c.ordinary_root1 && c.enabled && c.db_activation);
    assert(!c.static_camera && !c.orthographic && !c.character_uv && c.background.empty());
    assert(c.width==1536 && c.height==768 && c.set_id==7055 && c.texture_id==1005298);
    assert(c.bindings.size()==1 && c.bindings[0].object_id==4 && c.bindings[0].mesh_name=="SubMonitor");
    assert(c.bindings[0].tiling_x==1 && c.bindings[0].offset_x==0);
    assert(monitor_db::enabled(&c,false));
    rejects(replace(source,"mode=ordinary_root1","mode=typo"));
    rejects(replace(source,"orthographic=0","orthographic=1"));
    rejects(replace(source,"uv_space=atlas","uv_space=character"));
    rejects(replace(source,"static_camera.enabled=0","static_camera.enabled=1"));
    auto many=load(argv[2]);
    auto fragment=source.substr(source.find('\n')+1);
    std::istringstream combined(many+"\n"+fragment);
    auto both=monitor_db::parse(combined); assert(both.size()==2);
    int ordinary=0, monitors=0;
    for (const auto& camera:both) {
        ordinary+=camera.ordinary_root1;
        if (!camera.ordinary_root1) { ++monitors; assert(camera.bindings.size()==12 && camera.character_uv && camera.orthographic); }
    }
    assert(ordinary==1 && monitors==1);
    if (argc==4) {
        std::istringstream deployed(load(argv[3]));
        auto live=monitor_db::parse(deployed);
        assert(live.size()==2);
        bool pv950=false,pv960=false;
        for (const auto& camera:live) {
            if(camera.pv==950) pv950=camera.ordinary_root1 && camera.bindings.size()==1;
            if(camera.pv==960) pv960=!camera.ordinary_root1 && camera.bindings.size()==12 && camera.bg_tiling_x==5;
        }
        assert(pv950 && pv960);
    }
    std::cout << "OrdinaryRoot1Database: PASS (PV950, rejection, mixed legacy DB)\n";
}
