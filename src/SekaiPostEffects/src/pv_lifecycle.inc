// Verified executable SHA256 6F4DF714...04504D.
using MmDscLoaded=void(__fastcall*)(std::uintptr_t,std::uintptr_t,std::uint8_t);
using MmPvUnload=void(__fastcall*)(std::uintptr_t);
using MmPvFinish=void(__fastcall*)(std::uintptr_t,std::uint8_t,std::uint8_t);
MmDscLoaded mm_original_loaded{};
MmPvUnload mm_original_unload{};
MmPvFinish mm_original_finish{};
void mm_disable_session_render() {
    cam_deco::reset_session();
    mm_dof_active.store(false,std::memory_order_release);
    mm_mesh_active.store(false,std::memory_order_release);
    current_pv.store(-1,std::memory_order_release);
    current_time_ns.store(0,std::memory_order_release);
    // COM references are released on the render thread, not in the game hook.
    mm_session_cleanup_pending.store(true,std::memory_order_release);
}
// Same load state machine and p_file_handler ABI as the main MM+ DSC.
using LoadStep=bool(__fastcall*)(uintptr_t,void*,uintptr_t,unsigned char);
LoadStep originalStep{};
template<class Fn> Fn game_fn(uintptr_t rva){
    return reinterpret_cast<Fn>(uintptr_t(GetModuleHandleW(nullptr))+rva);
}
struct PvFiles {
    uintptr_t owner{};
    int pv{};
    std::map<std::filesystem::path,void*> handles;
    void clear(){
        queuedBytes.clear();
        for(auto& [path,h]:handles)game_fn<void(*)(void**)>(0x2a46e0)(&h);
        handles.clear();owner=0;pv=0;
    }
    void submit(const std::filesystem::path& path){
        if(path.empty()||handles.contains(path))return;
        auto rel=path.lexically_relative(mod_directory);
        if(rel.empty()||*rel.begin()!=L"rom")return;
        auto name=rel.generic_string();
        auto& h=handles[path];
        game_fn<void*(*)(void**)>(0x2a46d0)(&h);
        if(!game_fn<bool(*)(void**,const char*,int)>(0x2a4710)(&h,name.c_str(),1)){
            game_fn<void(*)(void**)>(0x2a46e0)(&h);handles.erase(path);
        }
    }
    void start(uintptr_t o,int id){
        clear();owner=o;pv=id;
        std::vector<std::filesystem::path> images,luts;
        texture_paths(id,images,luts);
        for(auto path:images)if(!path.empty()){
            submit(path);path+=L".pjskmips";
            std::error_code ec;if(std::filesystem::exists(path,ec))submit(path);
        }
        for(auto& path:luts)submit(path);
    }
    bool waiting(){
        for(auto& [path,h]:handles)if(game_fn<bool(*)(void**)>(0x2a4c60)(&h))return true;
        return false;
    }
    void bind(){
        for(auto& [path,h]:handles){
            auto n=game_fn<size_t(*)(void**)>(0x2a4fd0)(&h);
            auto data=game_fn<const char*(*)(void**)>(0x2a4fb0)(&h);
            if(data&&n&&n<=128u*1024*1024)queuedBytes[path]={data,n};
        }
    }
};
PvFiles pvFiles;
bool __fastcall loadStep(uintptr_t ctrl,void* filename,uintptr_t owner,unsigned char music){
    if(owner&&ctrl==owner+0xc8){
        int state=*reinterpret_cast<int*>(ctrl+4),id=*reinterpret_cast<int*>(owner+0x10);
        if(state==0&&id>0&&(pvFiles.owner!=owner||pvFiles.pv!=id)){
            try{pvFiles.start(owner,id);}catch(...){pvFiles.clear();}
        }
        if(state==1&&pvFiles.owner==owner&&pvFiles.pv==id&&pvFiles.waiting()){
            // Native false-return path at 24E356 consumes the temporary string.
            game_fn<void(*)(void*)>(0x14bcd0)(filename);
            return false;
        }
    }
    return originalStep(ctrl,filename,owner,music);
}
void restart_cached_pv(int pv){
    mm_disable_session_render();
    std::lock_guard guard(mutex);
    if(pv>0&&loaded_pv==pv){
        cam_deco::configure(pv);
        loaded_session_revision=cam_deco::session_revision();
    }
}
void __fastcall mm_loaded_hook(std::uintptr_t controller,std::uintptr_t owner,std::uint8_t music) {
    if(penlight::configuredPv.load() >= 0) penlight::log("LIFECYCLE mm_loaded_hook object=" + std::to_string(controller) + " wall_ms=" + std::to_string(GetTickCount64()));
    mm_original_loaded(controller,owner,music);
    if(!owner||controller!=owner+0xc8)return;
    mm_disable_session_render();
    mm_pv_session.loaded(owner,controller,*reinterpret_cast<const int*>(owner+0x10),
        *reinterpret_cast<const std::uint8_t*>(controller+8)!=0);
    const int loadingPv=*reinterpret_cast<const int*>(owner+0x10);
    if(loadingPv>0){
        pendingAssets.store(loadingPv);
        if(pvFiles.owner==owner&&pvFiles.pv==loadingPv&&!pvFiles.waiting())pvFiles.bind();
        prepare_assets(swap_chain);
        if(pvFiles.owner==owner)pvFiles.clear();
    }
    SekaiPostEffectsUpdateTime(*reinterpret_cast<const int*>(owner+0x10),
        *reinterpret_cast<const std::int64_t*>(controller+0x2bf40),
        *reinterpret_cast<const std::uint8_t*>(controller+8)!=0);
}
void __fastcall mm_unload_hook(std::uintptr_t owner) {
    if(penlight::configuredPv.load() >= 0) penlight::log("LIFECYCLE mm_unload_hook object=" + std::to_string(owner) + " wall_ms=" + std::to_string(GetTickCount64()));
    if(mm_pv_session.finished(owner)){
        mm_disable_session_render();
        if(owner){int pv=*reinterpret_cast<const int*>(owner+0x10);if(pv>0)pendingAssets.store(-pv);}
    }
    if(owner&&pvFiles.owner==owner)pvFiles.clear();
    mm_original_unload(owner);
}
void __fastcall mm_finish_hook(std::uintptr_t owner,std::uint8_t endMode,std::uint8_t retry) {
    if(penlight::configuredPv.load() >= 0) penlight::log("LIFECYCLE mm_finish_hook object=" + std::to_string(owner) + " wall_ms=" + std::to_string(GetTickCount64()));
    // Native DSC PV_END passes endMode=1. It is not a failure indicator.
    // Every finish transition retains its rendered state until native unload.
    mm_pv_session.begin_ending(owner);
    mm_original_finish(owner,endMode,retry);
}
using MmDscDispatch = std::int64_t(__fastcall*)(
    std::uintptr_t, std::uintptr_t, std::int64_t, float*, std::uint8_t*, std::uint8_t);
MmDscDispatch mm_original_dispatch{};
std::int64_t __fastcall mm_dispatch_hook(std::uintptr_t controller,std::uintptr_t context,
    std::int64_t time,float* delta,std::uint8_t* result,std::uint8_t execute) {
    if (controller >= 0xc8 && mm_pv_session.owns(controller - 0xc8)) {
        const auto cursor = *reinterpret_cast<const int*>(controller + 0x2bf2c);
        // Native dispatcher reads its inline command words from +0xC.
        constexpr int words = (0x2bf2c - 0xc) / sizeof(int);
        if (cursor >= 0 && cursor < words) {
            const auto opcode = reinterpret_cast<const int*>(controller + 0xc)[cursor];
            const auto owner = controller - 0xc8;
            const int pv = *reinterpret_cast<const int*>(owner + 0x10);
            // Native finish sets owner+2D17D. Replay clears it and re-enables
            // controller+8 before dispatching the restarted main script.
            if (opcode != 0 && opcode != 32 && mm_pv_session.ending(pv)
                && *reinterpret_cast<const std::uint8_t*>(controller + 8)
                && !*reinterpret_cast<const std::uint8_t*>(owner + 0x2d17d)) {
                restart_cached_pv(pv);
                mm_pv_session.loaded(owner,controller,pv,true);
                SekaiPostEffectsUpdateTime(pv,time,true);
            }
            if (opcode == 0 || opcode == 32)
                mm_pv_session.begin_ending(owner);
        }
    }
    return mm_original_dispatch(controller,context,time,delta,result,execute);
}
// Main DSC reset/seek entry: 24F230 resets the instruction cursor and replays to target time.
using MmDscSeek=void(__fastcall*)(std::uintptr_t,float,std::uintptr_t);
MmDscSeek mm_original_seek{};
void __fastcall mm_seek_hook(std::uintptr_t controller,float target,std::uintptr_t context){
    if(penlight::configuredPv.load() >= 0) penlight::log("LIFECYCLE mm_seek_hook object=" + std::to_string(controller) + " wall_ms=" + std::to_string(GetTickCount64()));
    mm_original_seek(controller,target,context);
    if(controller<0xc8)return;
    const auto owner=controller-0xc8;
    // Only the main DSC of the previously identified PV owner may re-arm a session.
    if(!mm_pv_session.restartable(owner))return;
    const int pv=*reinterpret_cast<const int*>(owner+0x10);
    const bool enabled=true; // Original playable session, even if END cleared the native run byte.
    restart_cached_pv(pv);
    mm_pv_session.loaded(owner,controller,pv,enabled);
    SekaiPostEffectsUpdateTime(pv,
        *reinterpret_cast<const std::int64_t*>(controller+0x2bf40),true);
}
void mm_install_session_hooks() {
    static bool installed=false;if(installed||!expr::mmplus::exact_exe())return;
    auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    // Finish entry 244230 is a disk-authored JMP to FB6C770. Hook its real body,
    // preserving the existing entry jump and other plugins' entry interceptors.
    void* targets[]{reinterpret_cast<void*>(base+0x24e3b0),reinterpret_cast<void*>(base+0x240b30),reinterpret_cast<void*>(base+0xfb6c770),reinterpret_cast<void*>(base+0x24f230),reinterpret_cast<void*>(base+0x250000),reinterpret_cast<void*>(base+0x24e270)};
    void* hooks[]{reinterpret_cast<void*>(&mm_loaded_hook),reinterpret_cast<void*>(&mm_unload_hook),reinterpret_cast<void*>(&mm_finish_hook),reinterpret_cast<void*>(&mm_seek_hook),reinterpret_cast<void*>(&mm_dispatch_hook),reinterpret_cast<void*>(&loadStep)};
    void** originals[]{reinterpret_cast<void**>(&mm_original_loaded),reinterpret_cast<void**>(&mm_original_unload),reinterpret_cast<void**>(&mm_original_finish),reinterpret_cast<void**>(&mm_original_seek),reinterpret_cast<void**>(&mm_original_dispatch),reinterpret_cast<void**>(&originalStep)};
    auto init=MH_Initialize();if(init!=MH_OK&&init!=MH_ERROR_ALREADY_INITIALIZED)return;
    unsigned made=0;
    for(;made<6;++made)if(MH_CreateHook(targets[made],hooks[made],originals[made])!=MH_OK)break;
    if(made!=6){while(made)MH_RemoveHook(targets[--made]);return;}
    for(unsigned i=0;i<6;++i)if(MH_QueueEnableHook(targets[i])!=MH_OK){for(auto t:targets)MH_RemoveHook(t);return;}
    if(MH_ApplyQueued()!=MH_OK){for(auto t:targets){MH_DisableHook(t);MH_RemoveHook(t);}return;}
    installed=true;
}
