// Native MM+ main post-process stage: Render::pass_dof, verified against EXE.
// The game queues D3D commands here; perform our pass at the existing final
// scene Draw bridge, where the queued HDR/depth resources are actually ready.
using MmNativeDof=void(__fastcall*)(void*,void*,void*,void*);
MmNativeDof mm_original_dof{};
void __fastcall mm_dof_hook(void* render,void* ctx,void* stageData,void* camera){
    if(mm_session_cleanup_pending.exchange(false,std::memory_order_acq_rel)) {
        drop(mm_native_depth);drop(mm_native_hdr);mm_depth_uv[0]=mm_depth_uv[1]=0;
    }
    const bool session=mm_pv_session.allows(current_pv.load(std::memory_order_acquire));
    const bool enabled=session&&mm_dof_active.load(std::memory_order_acquire);
    const bool capture=session&&(enabled||mm_mesh_active.load(std::memory_order_acquire));
    auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    bool replace=false;
    if(capture){
        mm_capture_mesh_camera(camera);
        auto depthTexture=*reinterpret_cast<unsigned char**>(static_cast<unsigned char*>(render)+0x50);
        auto wrapper=depthTexture?*reinterpret_cast<unsigned char**>(depthTexture+0x28):nullptr;
        auto depthView=wrapper?*reinterpret_cast<ID3D11ShaderResourceView**>(wrapper+0x18):nullptr;
        if(depthView){
            depthView->AddRef();drop(mm_native_depth);mm_native_depth=depthView;
            // r9 is the cam_data actually used by native DoF. Getters at
            // 4CCDA0 and 2C5230 read +2C / +30 (verified against MM+ EXE).
            mm_near=camera?*reinterpret_cast<float*>(static_cast<unsigned char*>(camera)+0x2C):0;
            mm_far=camera?*reinterpret_cast<float*>(static_cast<unsigned char*>(camera)+0x30):0;
            mm_depth_uv[0]=mm_depth_uv[1]=0;
            ID3D11Resource* resource{};depthView->GetResource(&resource);
            ID3D11Texture2D* depthImage{};
            if(resource)resource->QueryInterface(__uuidof(ID3D11Texture2D),reinterpret_cast<void**>(&depthImage));
            drop(resource);
            if(depthImage){
                D3D11_TEXTURE2D_DESC td{};depthImage->GetDesc(&td);
                auto bytes=static_cast<unsigned char*>(render);
                auto transfer=*reinterpret_cast<unsigned char**>(bytes+0x1940);
                float quality=transfer?*reinterpret_cast<float*>(transfer+0x4E0):0;
                auto scaled=reinterpret_cast<int(__fastcall*)(int,float)>(base+0x498CA0);
                if(std::isfinite(quality)&&quality>0&&quality<=2&&td.Width&&td.Height){
                    int width=scaled(*reinterpret_cast<int*>(bytes+0xFD0),quality);
                    int height=scaled(*reinterpret_cast<int*>(bytes+0xFE4),quality);
                    if(width>0&&height>0&&unsigned(width)<=td.Width&&unsigned(height)<=td.Height){
                        mm_depth_uv[0]=float(width)/td.Width;mm_depth_uv[1]=float(height)/td.Height;
                    }
                }
                drop(depthImage);
            }
            auto device=*reinterpret_cast<ID3D11Device**>(base+0x1148230);
            replace=enabled&&device&&mm_depth_uv[0]>0&&mm_depth_uv[1]>0&&mm_near>0&&mm_far>mm_near&&ensure_shaders(device)&&mm_dof_init(device);
        }
    }
    auto flags=reinterpret_cast<unsigned*>(base+0x1753410);unsigned original=*flags;
    if(replace)*flags=1; // UI override with native DoF disabled, only for this stage.
    mm_original_dof(render,ctx,stageData,camera);
    if(replace)*flags=original;
    if(capture){
        auto colorTexture=*reinterpret_cast<unsigned char**>(static_cast<unsigned char*>(render)+0x30);
        auto colorWrapper=colorTexture?*reinterpret_cast<unsigned char**>(colorTexture+0x28):nullptr;
        auto colorView=colorWrapper?*reinterpret_cast<ID3D11ShaderResourceView**>(colorWrapper+0x18):nullptr;
        if(colorView)colorView->AddRef();drop(mm_native_hdr);mm_native_hdr=colorView;
    }
}
void mm_install_dof_hook(){
    auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const unsigned char expected[]{0x48,0x8b,0xc4,0x53,0x55,0x56,0x57,0x41,0x54,0x41,0x55,0x41,0x56,0x41,0x57};
    auto target=reinterpret_cast<void*>(base+0x4A5C40);
    if(memcmp(target,expected,sizeof(expected)))return; // No patch on a different executable.
    auto init=MH_Initialize();if(init!=MH_OK&&init!=MH_ERROR_ALREADY_INITIALIZED)return;
    if(MH_CreateHook(target,reinterpret_cast<void*>(&mm_dof_hook),reinterpret_cast<void**>(&mm_original_dof))==MH_OK)MH_EnableHook(target);
}
extern "C" __declspec(dllexport) void SekaiPostEffectsUpdateTime(int pv,std::int64_t time,bool playing){
    if(penlight::diagnosticsEnabled && penlight::configuredPv.load() >= 0) {
        penlight::diagnosticClock.store(time);
        penlight::diagnosticClockPv.store(pv);
        penlight::diagnosticClockWall.store(GetTickCount64());
        penlight::diagnosticClockState.store(
            mm_pv_session.ending(current_pv.load()) ? 2 : (playing ? 1 : 0));
    }
    if(mm_pv_session.ending(current_pv.load(std::memory_order_acquire)))return;
    if(!playing || !mm_pv_session.allows(pv)) {
        mm_dof_active.store(false,std::memory_order_release);
        mm_mesh_active.store(false,std::memory_order_release);
        current_pv.store(-1,std::memory_order_release);
        current_time_ns.store(0,std::memory_order_release);
        return;
    }
    current_pv.store(pv);current_time_ns.store(time);
    const auto p=evaluate_params(pv,time,false);
    cam_deco::penlight_checkpoint(pv,time);
    mm_dof_active.store(playing&&mm_dof_enabled(p),std::memory_order_release);
    const auto mesh=evaluate_params(pv,time,true);
    mm_mesh_active.store(playing&&(active_params(mesh)||active_params(p)),std::memory_order_release);
}
