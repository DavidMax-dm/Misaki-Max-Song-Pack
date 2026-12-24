camera_adjust::Timeline cameraTrack, subCameraTrack;
using CameraSubmit=void(__fastcall*)(void*);
CameraSubmit originalCamera{};

unsigned missingSlots{};
float slotScale(int slot){
 auto pv=static_cast<const unsigned char*>(g_session_pv_game);
 auto rob=*reinterpret_cast<const unsigned char* const*>(pv+0xc8+0x2bff0+slot*0xa0);
 if(!rob){
  if(!(missingSlots&(1u<<slot))){
   missingSlots|=1u<<slot;
   char line[96];sprintf_s(line,"MnM CAMERA_ADJUST: PV %d slot %d missing\n",g_loaded_pv_id,slot);
   OutputDebugStringA(line);
  }
  return 0;
 }
 return *reinterpret_cast<const float*>(rob+0x2224);
}
int cameraPv=-1;
int64_t cameraNs=-1;
float cameraOffset=0;
float currentCameraOffset(int id){
 if(!g_session_active||!g_session_pv_game||id!=g_loaded_pv_id||cameraPv!=id)return 0;
 auto pv=static_cast<const unsigned char*>(g_session_pv_game);
 return *pv&&*reinterpret_cast<const int*>(pv+16)==id&&*reinterpret_cast<const int64_t*>(pv+0x2d348)==cameraNs?cameraOffset:0;
}
void __fastcall submitCamera(void* packet){
 cameraPv=-1;
 // Only the A3DA main camera call after both world transforms. No edits to the source.
 if(packet &&
    g_session_active && g_session_pv_game && !cameraTrack.keys.empty()){
  auto pv=static_cast<const unsigned char*>(g_session_pv_game);
  if(*pv && *reinterpret_cast<const int*>(pv+0x10)==g_loaded_pv_id){
   auto ns=*reinterpret_cast<const int64_t*>(pv+0x2d348);
   double f=ns*6e-8;
   if(std::abs(f-std::round(f))<0.0001)f=std::round(f);
   const float dy=cameraTrack.evaluate(f,slotScale);
   cameraPv=g_loaded_pv_id;cameraNs=ns;cameraOffset=0;
   if(dy!=0){
    alignas(16) float local[13];memcpy(local,packet,sizeof local);
    local[2]+=dy;local[5]+=dy;
    cameraOffset=local[2]-static_cast<float*>(packet)[2];
    originalCamera(local);return;
   }
  }
 }
 originalCamera(packet);
}
bool redirectCameraCall(unsigned char* call){
    DWORD allocation_size{};
    auto* thunk = static_cast<unsigned char*>(
        DetourAllocateRegionWithinJumpBounds(call, &allocation_size));
    if (!thunk)
        return false;
    const auto displacement = reinterpret_cast<std::intptr_t>(thunk) -
        reinterpret_cast<std::intptr_t>(call + 5);

    constexpr unsigned char jump[]{0xff, 0x25, 0, 0, 0, 0};
    const auto hook = reinterpret_cast<std::uintptr_t>(&submitCamera);
    constexpr auto thunk_size = sizeof jump + sizeof hook;
    DWORD protection{};
    if (displacement < std::numeric_limits<std::int32_t>::min()
        || displacement > std::numeric_limits<std::int32_t>::max()
        || !VirtualProtect(thunk, thunk_size, PAGE_READWRITE, &protection)) {
        VirtualFree(thunk, 0, MEM_RELEASE);
        return false;
    }
    std::memcpy(thunk, jump, sizeof jump);
    std::memcpy(thunk + sizeof jump, &hook, sizeof hook);

    DWORD old_code_protection{};
    if (!VirtualProtect(thunk, thunk_size, PAGE_EXECUTE_READ, &protection)
        || !FlushInstructionCache(GetCurrentProcess(), thunk, thunk_size)
        || !VirtualProtect(call, 5, PAGE_EXECUTE_READWRITE, &old_code_protection)) {
        VirtualFree(thunk, 0, MEM_RELEASE);
        return false;
    }

    const auto relative = static_cast<std::int32_t>(displacement);
    std::memcpy(call + 1, &relative, sizeof relative);
    VirtualProtect(call, 5, old_code_protection, &protection);
    FlushInstructionCache(GetCurrentProcess(), call, 5);
    return true;
}
void installCamera(){
 auto base=reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
 // Only redirect the main A3DA call. The shared setter may already be
 // owned by camera.dll; always forward through its current entry.
 auto* call=reinterpret_cast<unsigned char*>(base+0x2e0874);
 constexpr unsigned char signature[]{0xe8,0x87,0xa5,0x01,0x00,0x48,0x8d,0x8f};
 if(memcmp(call,signature,sizeof signature)){
  OutputDebugStringA("MnM CAMERA_ADJUST: unexpected A3DA call site");return;
 }
 originalCamera=reinterpret_cast<CameraSubmit>(base+0x2fae00);
 if(!redirectCameraCall(call))OutputDebugStringA("MnM CAMERA_ADJUST: failed to redirect A3DA call");
}
