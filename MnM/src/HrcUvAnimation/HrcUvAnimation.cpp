#include "HrcUvAnimation.hpp"
#ifdef MNM_RIM
namespace cam_deco {float* begin_skin(unsigned,float&);void end_skin(float*,float);}
#endif
#include "../DebugLog.hpp"
#include <windows.h>
#include <detours.h>
#include <intrin.h>
#include <cstdio>
#include <cmath>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>
#include <string>
#include "contract.hpp"
#include "exe_guard.hpp"

namespace hrcuv {
using SceneLoad = void(__fastcall*)(void*, void*);
using SceneReset = void(__fastcall*)(void*);
using HrcDisp = void(__fastcall*)(void*, void*);
// Seven arguments confirmed at 1402DFCC3..1402DFCE4; xmm3 = transparency.
using SkinSubmit = void(__fastcall*)(std::uint32_t, void*, void*, float, void*, void*, void*);
using UvCtor = void*(__fastcall*)(void*);
using UvDestroy = void(__fastcall*)(void*, void*);
using UvLoad = void(__fastcall*)(void*, void*, Slice*);
using UvGet = void(__fastcall*)(void*, float);
using ReadCount = std::uint64_t(__fastcall*)(void*, Slice*, const std::uint32_t*);
using SetTransforms = void(__fastcall*)(std::uint32_t, const Packet*);
using TextureLookup = void*(__fastcall*)(std::uint32_t);

std::uintptr_t base;
SceneLoad scene_load;
SceneReset scene_reset;
HrcDisp hrc_disp;
SkinSubmit skin_submit;
UvCtor uv_ctor;
UvDestroy uv_destroy;
UvLoad uv_load;
UvGet uv_get;
ReadCount read_count;
SetTransforms set_transforms;
TextureLookup texture_lookup;
std::recursive_mutex mutex;

// The host release build controls diagnostics; do not create a per-draw log file.
constexpr bool diagnostics = debug_log::kEnabled;
void log(const char* message) { debug_log::line_utf8(message); }
struct NativeUv {
    alignas(16) std::array<std::byte, uv_size> bytes{};
    NativeUv() { uv_ctor(bytes.data()); }
    ~NativeUv() { uv_destroy(bytes.data(), bytes.data() + bytes.size()); }
    NativeUv(const NativeUv&) = delete;
};
struct Group {
    std::vector<std::unique_ptr<NativeUv>> transforms;
    bool first_draw = true;
    bool first_disp = true;
    unsigned display_checks = 0;
    unsigned submit_checks = 0;
};
using HrcMap = std::unordered_map<void*, std::shared_ptr<Group>>;
// Lifetime follows Scene::init, not a shared global list of texture overrides.
std::unordered_map<void*, HrcMap> scenes;
struct Context { void* scene; void* hrc; std::shared_ptr<Group> group; };
thread_local Context context{};

void remove_scene(void* scene) {
    HrcMap retired;
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        auto it = scenes.find(scene);
        if (it != scenes.end()) { retired = std::move(it->second); scenes.erase(it); }
    }
    // Native curve destruction also happens outside the registry lock.
}

void __fastcall hooked_reset(void* scene) {
    remove_scene(scene);
    scene_reset(scene);
}

void __fastcall hooked_load(void* scene, void* file) {
    remove_scene(scene);
    // Do not hold the plugin registry lock while the engine can wait on jobs.
    scene_load(scene, file);
    try {
        const auto begin = read<std::uintptr_t>(scene, 0xb98);
        const auto end = read<std::uintptr_t>(scene, 0xba0);
        if (end < begin || (end - begin) % hrc_size || (end - begin) / hrc_size > 65536) {
            log("HRC vector validation failed; extension skipped."); return;
        }
        HrcMap objects;
        std::size_t total = 0;
        for (std::size_t i = 0; i < (end - begin) / hrc_size; ++i) {
            const std::string prefix = "objhrc." + std::to_string(i) + ".tex_transform";
            Prefix count_key(prefix + ".length");
            const std::uint32_t fallback = 0;
            const auto count = read_count(static_cast<char*>(file) + 0x20, &count_key.slice, &fallback);
            if (!count) continue;
            // Storage may exceed the native 24-transform draw limit, just like Object.
            // This upper bound rejects corrupt files before allocating game curves.
            if (count > 4096) {
                log("HRC tex_transform.length exceeds 4096; this HRC extension skipped."); continue;
            }
            auto group = std::make_shared<Group>();
            group->transforms.reserve(static_cast<std::size_t>(count));
            for (std::size_t j = 0; j < count; ++j) {
                Prefix key(prefix + "." + std::to_string(j));
                auto uv = std::make_unique<NativeUv>();
                uv_load(uv->bytes.data(), file, &key.slice);
                group->transforms.emplace_back(std::move(uv));
            }
            total += group->transforms.size();
            objects.emplace(reinterpret_cast<void*>(begin + i * hrc_size), std::move(group));
        }
        if (!objects.empty()) {
            char text[160];
            std::snprintf(text, sizeof(text), "Loaded %zu HRC UV tracks on %zu hierarchy objects.", total, objects.size());
            log(text);
            std::lock_guard<std::recursive_mutex> lock(mutex);
            scenes.emplace(scene, std::move(objects));
        }
    } catch (const std::exception& e) { log(e.what()); }
}

void __fastcall hooked_disp(void* hrc, void* scene) {
    std::shared_ptr<Group> group;
    {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        auto s = scenes.find(scene);
        if (s != scenes.end()) {
            auto o = s->second.find(hrc);
            if (o != s->second.end()) group = o->second;
        }
    }
    if (diagnostics && group && group->display_checks++ < 4) {
        char message[320];
        const auto nodes = read<std::uintptr_t>(hrc, 0x58);
        std::snprintf(message, sizeof(message),
            "HRC display: scene_enabled=%u node_visible=%d uid=%08X matrices=%p end=%p frame=%.3f.",
            read<unsigned char>(scene, 0xA), nodes ? read<unsigned char>(reinterpret_cast<void*>(nodes), 0x39c) : -1,
            read<std::uint32_t>(hrc, 0xd0), read<void*>(hrc, 0x70), read<void*>(hrc, 0x78), read<float>(scene, 0xb8));
        log(message);
    }
    const bool trace = diagnostics && group && group->first_disp;
    if (trace) { group->first_disp = false; log("First HRC display: native HRC display begin."); }
    ContextScope<Context> scope(context, {scene, hrc, std::move(group)});
    hrc_disp(hrc, scene);
    if (trace) log("First HRC display: native HRC display returned.");
}

void __fastcall hooked_submit(std::uint32_t uid, void* patterns, void* material,
    float transparency, void* matrices, void* extra, void* reserved) {
#ifdef MNM_RIM
    struct RootScope{
        float old{};float* y{};
        explicit RootScope(unsigned id):y(cam_deco::begin_skin(id,old)){}
        ~RootScope(){if(y)cam_deco::end_skin(y,old);}
    } root(uid);
#endif
    // Match the active HRC identity and skin matrices. Other plugins may forward
    // the submit call through DLL wrappers, so the return address is not stable.
    const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress());
    const auto group = context.group;
    if (diagnostics && group && group->submit_checks++ < 4) {
        char message[320];
        std::snprintf(message, sizeof(message),
            "HRC submit: caller_RVA=0x%llX uid=%08X expected_uid=%08X matrices=%p expected_matrices=%p.",
            static_cast<unsigned long long>(caller - base), uid, read<std::uint32_t>(context.hrc, 0xd0),
            matrices, read<void*>(context.hrc, 0x70));
        log(message);
    }
    if (!group
        || uid != read<std::uint32_t>(context.hrc, 0xd0)
        || matrices != read<void*>(context.hrc, 0x70)) {
        skin_submit(uid, patterns, material, transparency, matrices, extra, reserved); return;
    }
    const float frame = read<float>(context.scene, 0xb8);
    auto manager = read<void*>(reinterpret_cast<void*>(base + 0x1148650), 0);
    if (!manager || !std::isfinite(frame)) {
        skin_submit(uid, patterns, material, transparency, matrices, extra, reserved); return;
    }
    std::array<Packet, max_transforms> packets{};
    std::uint32_t count = 0;
    const bool trace = diagnostics && group->first_draw;
    group->first_draw = false;
    if (trace) log("First HRC UV draw: native curve evaluation begin.");
    for (const auto& uv : group->transforms) {
        uv_get(uv->bytes.data(), frame);
        if (trace) log("First HRC UV draw: native curve evaluation returned; texture lookup begin.");
        auto packet = packet_from_native(uv->bytes.data());
        if (count == max_transforms || packet.texid == UINT32_MAX || !texture_lookup(packet.texid)) continue;
        bool finite = true;
        for (float v : packet.matrix) finite = finite && std::isfinite(v);
        if (finite) packets[count++] = packet;
    }
    if (trace) log("First HRC UV draw: texture lookup returned.");
    if (!count) {
        skin_submit(uid, patterns, material, transparency, matrices, extra, reserved); return;
    }
    auto state = reinterpret_cast<TextureState*>(static_cast<char*>(manager) + 0x4c8);
    StateScope scope(state);
    set_transforms(count, packets.data());
    if (trace) log("First HRC UV draw: transforms set; native skin submit begin.");
    skin_submit(uid, patterns, material, transparency, matrices, extra, reserved);
    if (trace) log("First HRC UV draw: native skin submit returned.");
}

template<class T> T at(std::uintptr_t rva) { return reinterpret_cast<T>(base + rva); }
bool signature(std::uintptr_t rva, const char* bytes, std::size_t n) {
    const bool matches = std::memcmp(reinterpret_cast<void*>(base + rva), bytes, n) == 0;
    if (!matches) {
        char message[160];
        const auto* actual = reinterpret_cast<const unsigned char*>(base + rva);
        std::snprintf(message, sizeof(message),
            "Entry mismatch at RVA 0x%llX: %02X %02X %02X %02X %02X (another plugin may have hooked it).",
            static_cast<unsigned long long>(rva), actual[0], actual[1], actual[2], actual[3], actual[4]);
        log(message);
    }
    return matches;
}
// FullReflection can initialize first. Preserve its call to the native display
// and wrap the verified display callback, never its short Detours relay.
bool resolve_display() {
    constexpr uintptr_t rva = 0x2dfc00;
    auto entry = reinterpret_cast<const unsigned char*>(base+rva);
    if (entry[0]!=0xe9) {
        if (!signature(rva,"\x48\x89\x74\x24\x20\x57\x48\x83\xec\x40",10)) return false;
        hrc_disp=at<HrcDisp>(rva);
        return true;
    }
    auto reflection=GetModuleHandleW(L"FullReflection.dll");
    if (!reflection || memcmp(entry+5,"\x57\x48\x83\xec\x40",5)) return false;
    int32_t displacement;
    memcpy(&displacement,entry+1,4);
    uintptr_t target=base+rva+5+displacement;
    auto copy=[](uintptr_t address,void* buffer,size_t size){
        SIZE_T n=0;
        return ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<void*>(address),buffer,size,&n)&&n==size;
    };
    unsigned char code[12];
    if (!copy(target,code,sizeof code)) return false;
    if (code[0]==0xff && code[1]==0x25) {
        memcpy(&displacement,code+2,4);
        if (!copy(target+6+displacement,&target,sizeof target)||!copy(target,code,sizeof code)) return false;
    }
    MEMORY_BASIC_INFORMATION info{};
    if (!VirtualQuery(reinterpret_cast<void*>(target),&info,sizeof info)||
        info.AllocationBase!=reflection ||
        memcmp(code,"\x48\x89\x5c\x24\x18\x55\x56\x57\x41\x56\x41\x57",12)) return false;
    hrc_disp=reinterpret_cast<HrcDisp>(target);
    return true;
}
bool validate() {
    return signature(0x2dcda0, "\x4c\x8b\xdc\x49\x89\x5b\x18", 7)
        && signature(0x2d6a00, "\x48\x89\x5c\x24\x10\x48\x89\x6c\x24\x18", 10)
        && resolve_display()
        && signature(0x58f810, "\x48\x8b\xc4\x48\x89\x70\x18", 7)
        && signature(0x2cfec0, "\x48\x89\x5c\x24\x08\x48\x89\x74\x24\x10", 10)
        && signature(0x2d90a0, "\x40\x53\x56\x57\x41\x56\x41\x57", 8)
        && signature(0x2d0480, "\x48\x89\x5c\x24\x08\x57\x48\x83\xec\x70", 10)
        && signature(0x2e7bc0, "\x48\x3b\xca\x0f\x84\xb2\x00\x00\x00", 9)
        && signature(0x2ea4c0, "\x40\x53\x48\x83\xec\x20\x49\x8b\xd8", 9)
        && signature(0x5f0cb0, "\x48\x83\xec\x28\x48\x8b\x05\x3d\x8b\xb5\x00", 11)
        && signature(0x45acb0, "\x83\xf9\x18\x0f\x87\x51\x01\x00\x00", 9);
}
}

namespace hrcuv {
bool initialize() {
    static bool installed = false;
    if (installed) return true;
    // All mod DLLs are loaded before Init. Retain the standalone owner's chain
    // if an old configuration still lists HrcUvAnimation.dll.
    if (GetModuleHandleW(L"HrcUvAnimation.dll")) {
        OutputDebugStringW(L"[Misaki&MaxSongPack] Integrated HRC UV skipped: standalone HrcUvAnimation.dll is loaded. Remove it from config.toml to use the integrated module.\n");
        return false;
    }
    base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    log("Initializing integrated HrcUvAnimation.");
    if (!expr::mmplus::exact_exe()) {
        log("Executable SHA256 check failed. No patches installed."); return false;
    }
    if (!validate()) {
        log("Unsupported or already hooked MM+ executable. No patches installed."); return false;
    }
    scene_load = at<SceneLoad>(0x2dcda0); scene_reset = at<SceneReset>(0x2d6a00);
    skin_submit = at<SkinSubmit>(0x58f810);
    uv_ctor = at<UvCtor>(0x2cfec0); uv_destroy = at<UvDestroy>(0x2e7bc0);
    uv_load = at<UvLoad>(0x2d90a0); uv_get = at<UvGet>(0x2d0480);
    read_count = at<ReadCount>(0x2ea4c0); set_transforms = at<SetTransforms>(0x45acb0);
    texture_lookup = at<TextureLookup>(0x5f0cb0);
    LONG err = DetourTransactionBegin();
    if (!err) err = DetourUpdateThread(GetCurrentThread());
    if (!err) err = DetourAttach(reinterpret_cast<PVOID*>(&scene_load), hooked_load);
    if (!err) err = DetourAttach(reinterpret_cast<PVOID*>(&scene_reset), hooked_reset);
    if (!err) err = DetourAttach(reinterpret_cast<PVOID*>(&hrc_disp), hooked_disp);
    if (!err) err = DetourAttach(reinterpret_cast<PVOID*>(&skin_submit), hooked_submit);
    if (err) { DetourTransactionAbort(); log("Hook transaction failed; extension disabled."); return false; }
    err = DetourTransactionCommit();
    installed = err == NO_ERROR;
    log(err ? "Hook commit failed; extension disabled." : "HrcUvAnimation 0.1.2 enabled: wrapper-compatible HRC submit matching, native objhrc tex_transform.");
    return installed;
}
} // namespace hrcuv
