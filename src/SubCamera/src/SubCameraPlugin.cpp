#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <detours.h>
#include "CharacterMonitorMath.hpp"
#include "MonitorDatabase.hpp"
#include "MonitorClothVisibility.hpp"
#include "MonitorSceneSampling.hpp"
#include "MonitorBackground.hpp"
#include "SubCameraSession.hpp"
#include "StageRenderTextureCopy.hpp"
#include "MonitorUvRows.hpp"
#include "CharacterOnlyQueues.hpp"
#include "Root1ToneMap.hpp"
#include "ScopedSssMaterialEnable.hpp"
#include "Root1SssParameters.hpp"
#include "OwnedEffectDscRuntime.hpp"
#include <filesystem>
#include <fstream>

#include <array>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cwchar>
#include <cstring>
#include <cstdarg>
#include <mutex>
#include <vector>
#include <intrin.h>

#pragma intrinsic(_ReturnAddress)

namespace {

#ifndef SUBCAMERA_ENABLE_DIAGNOSTICS
#define SUBCAMERA_ENABLE_DIAGNOSTICS 0
#endif
constexpr bool kEnableDiagnostics = SUBCAMERA_ENABLE_DIAGNOSTICS != 0;
// Compile out argument evaluation, not just the final write operation.
#define trace_log(...) do { if constexpr (kEnableDiagnostics) trace_log_impl(__VA_ARGS__); } while (false)
#define log(...) do { if constexpr (kEnableDiagnostics) log_impl(__VA_ARGS__); } while (false)

constexpr std::uint32_t kMegaMixTimestamp = 0x635B31AB;
constexpr std::uint32_t kMegaMixImageSize = 0x23E73000;
constexpr std::uintptr_t kPass3dRva = 0x004DA440;
constexpr std::uintptr_t kPass3dSetupRva = 0x004DA090;
constexpr std::uintptr_t kCameraRootGetRva = 0x002D4820;
constexpr std::uintptr_t kPointTransformRva = 0x001A6660;
constexpr std::uintptr_t kNativeTargetCtorRva = 0x004DAB30;
constexpr std::uintptr_t kNativeTargetInitRva = 0x004DABD0;
constexpr std::uintptr_t kNativeTargetResetRva = 0x004DB080;
constexpr std::uintptr_t kNativeTargetDtorRva = 0x004DABC0;
constexpr std::uintptr_t kNativeTargetBindRva = 0x004DB120;
constexpr std::uintptr_t kSetViewportRva = 0x002BFCA0;
constexpr std::uintptr_t kClearDepthStencilRva = 0x002BFD50;
constexpr std::uintptr_t kSetBatchCameraRva = 0x004D5090;
constexpr std::uintptr_t kSortCategoryRva = 0x0045DC20;
constexpr std::uintptr_t kDrawCategoryRva = 0x0045B8D0;
constexpr std::uintptr_t kCategoryEnabledRva = 0x004D8AD0;
constexpr std::uintptr_t kSetAlphaBlendGroupRva = 0x004635E0;
constexpr std::uintptr_t kSetMarkerRva = 0x00460AD0;
constexpr std::uintptr_t kBindTextureRangeRva = 0x002C0050;
constexpr std::uintptr_t kBindSamplerRangeRva = 0x002C00B0;
constexpr std::uintptr_t kBindVertexShaderRva = 0x002BFEC0;
constexpr std::uintptr_t kBindPixelShaderRva = 0x002BFFE0;
constexpr std::uintptr_t kTextureWidthRva = 0x002BC980;
constexpr std::uintptr_t kTextureHeightRva = 0x002BC990;
constexpr std::uintptr_t kRenderAccessorRva = 0x0049F8E0;
constexpr std::uintptr_t kRenderDimensionsRva = 0x004A0CB0;
constexpr std::uintptr_t kToneMapDrawRva = 0x0049DD40;
constexpr std::uintptr_t kSssCopyDrawRva = 0x005BD0C0;
constexpr std::uintptr_t kRenderTextureExportRva = 0x0049E870;
constexpr std::uintptr_t kRendererModeRva = 0x002C2460;
constexpr std::uintptr_t kSssAccessorRva = 0x005BDA20;
constexpr std::uintptr_t kSssFilterChainRva = 0x005BE2B0;
constexpr std::uintptr_t kSssFinalBindRva = 0x005BE630;
constexpr std::uintptr_t kSetBatchSssParamRva = 0x004D5F50;
constexpr std::uintptr_t kSssCharacterBonesRva = 0x004EF6A0;
constexpr std::uintptr_t kSssCharacterInitializedRva = 0x004EF4B0;
constexpr std::uintptr_t kSssCharacterVisibleRva = 0x004EF4F0;
constexpr std::uintptr_t kSssAnchorMatrixRva = 0x0044A3E0;
constexpr std::uintptr_t kCameraViewRva = 0x004CCDC0;
constexpr std::uintptr_t kCameraProjectionRva = 0x004CCDE0;
constexpr std::uintptr_t kCameraDerivedRva = 0x004CCFB0;
constexpr std::uintptr_t kCameraExtendedProjectionRva = 0x004CD1A0;
constexpr std::uintptr_t kMainCameraRva = 0x017594F0;
constexpr std::uintptr_t kNativeSortOptionRva = 0x017594EB;
constexpr std::uintptr_t kRenderObjectRva = 0x01758300;
constexpr std::uintptr_t kRefAssignRva = 0x002BC400;
constexpr std::uintptr_t kRefReleaseRva = 0x002BC7A0;
constexpr std::uintptr_t kTemporalDiscontinuity0Rva = 0x0CC2B7B9;
constexpr std::uintptr_t kTemporalDiscontinuity1Rva = 0x0CC2B7BA;
constexpr std::uintptr_t kSourceResetRva = 0x0045A930;
constexpr std::uintptr_t kQueueInsertRva = 0x0045D3F0;
constexpr std::uintptr_t kProducerB230Rva = 0x0045B230;
constexpr std::size_t kSourceCategoryCount = 34;
constexpr std::size_t kNativeTargetSize = 0x40;
constexpr std::size_t kSssOuterSize = 0x120;
constexpr std::size_t kCameraSize = 0x1B4;
constexpr std::size_t kCameraRootStride = 0xA98;
constexpr float kDegreesToRadians = 0.01745329251994329577f;

constexpr std::array<std::uint8_t, 16> kPass3dSignature{
    0x48, 0x89, 0x5C, 0x24, 0x08, 0x48, 0x89, 0x6C,
    0x24, 0x10, 0x48, 0x89, 0x74, 0x24, 0x18, 0x48,
};

struct Vec3 { float x; float y; float z; };
struct CameraEvalResult {
    std::uint8_t use_auxiliary_up;
    std::uint8_t padding[3];
    Vec3 eye;
    Vec3 interest;
    float fov_degrees;
    float roll_degrees;
    Vec3 auxiliary_up;
    float near_plane;
};
static_assert(sizeof(CameraEvalResult) == 0x34);

using Pass3dFn = void (__fastcall*)(void*, std::uintptr_t, std::uint64_t,
    std::int32_t, std::int32_t);
using Pass3dSetupFn = void (__fastcall*)(void*, std::uint64_t, bool);
using CameraRootGetFn = void (__fastcall*)(const std::uint8_t*,
    CameraEvalResult*, float, const std::uint8_t*);
using PointTransformFn = void (__fastcall*)(const void*, const Vec3*, Vec3*);
using NativeTargetCtorFn = void (__fastcall*)(void*);
using NativeTargetInitFn = int (__fastcall*)(void*, std::int32_t, std::int32_t,
    std::int32_t, std::int32_t, std::int32_t, bool);
using NativeTargetResetFn = void (__fastcall*)(void*);
using NativeTargetDtorFn = void (__fastcall*)(void*);
using NativeTargetBindFn = int (__fastcall*)(void*, void*, std::int32_t, bool);
using SetViewportFn = void (__fastcall*)(void*, std::int32_t, std::int32_t,
    std::int32_t, std::int32_t);
using ClearDepthStencilFn = void (__fastcall*)(void*, std::uint8_t, float, bool);
using CameraUnaryFn = void (__fastcall*)(void*);
using CameraExtendedProjectionFn = void (__fastcall*)(void*, float);
using SetBatchCameraFn = void (__fastcall*)(void*, const void*);
using SortCategoryFn = void (__fastcall*)(void*, std::int32_t, std::int32_t,
    const void*, bool);
using CategoryEnabledFn = bool (__fastcall*)(std::int32_t);
using SetAlphaBlendGroupFn = void (__fastcall*)(void*, bool);
using DrawCategoryFn = void (__fastcall*)(void*, std::int32_t, const void*,
    std::int32_t, std::int32_t, std::uintptr_t, std::uintptr_t, bool,
    std::int32_t, bool);
using RefAssignFn = void* (__fastcall*)(void*, const void*);
using RefReleaseFn = void (__fastcall*)(void*);
using SetMarkerFn = void (__fastcall*)(void*, const char*);
using BindResourceRangeFn = void (__fastcall*)(void*, std::int32_t,
    std::int32_t, const void*);
using BindHandleFn = void (__fastcall*)(void*, const void*);
using TextureDimensionFn = std::int32_t (__fastcall*)(const void*);
using RenderAccessorFn = void* (__fastcall*)();
using RenderDimensionsFn = void (__fastcall*)(void*, float*, float*, float*,
    float*);
using SssCopyDrawFn = void (__fastcall*)(void*, void*, std::int32_t,
    std::int32_t, float, float, std::uintptr_t, std::uintptr_t, const float*);
using RenderTextureExportFn = void (__fastcall*)(void*, void*, std::int32_t,
    std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    const void* const*, std::int32_t, float, float, float, const float*, bool);
using RendererModeFn = std::int32_t (__fastcall*)();
using SssAccessorFn = void* (__fastcall*)();
using SssFilterChainFn = void (__fastcall*)(void*, void*);
using SssFinalBindFn = void (__fastcall*)(void*, void*);
using SssCharacterBonesFn = void* (__fastcall*)(void*, std::int32_t);
using SssCharacterFlagFn = bool (__fastcall*)(void*, std::int32_t);
using SssAnchorMatrixFn = const std::byte* (__fastcall*)(void*, std::uint64_t);
using SourceResetFn = void (__fastcall*)();
using QueueInsertFn = void (__fastcall*)(std::int32_t, void*);
using ProducerB230Fn = void (__fastcall*)(void*, void*, void*, void*,
    std::uint64_t, float);
using CharacterSubmitFn = void (__fastcall*)(void*, std::int32_t);
using PvCtrlFn = std::int32_t (__fastcall*)(void*, float, std::int64_t);
using ClearColorFn = void (__fastcall*)(void*, const float*);

// Opt-in first implementation of Sekai's character-monitor renderer. Ordinary
// Root1 rendering is unchanged when disabled or when a different PV is active.
struct MonitorConfig {
    bool enabled{};
    int pv{70224};
    float bound_x{2.0f}, bound_y{2.0f}, offset_y{}, offset_z{5.0f};
} g_monitor_config;
MonitorConfig g_monitor_pass_config;
std::vector<monitor_db::Camera> g_monitor_database;
struct MonitorBackgroundAsset {
    int pv{};
    character_monitor::BackgroundImage image;
};
std::vector<MonitorBackgroundAsset> g_monitor_backgrounds;
std::uintptr_t g_background_backend{};
int g_background_pv{-1};
std::uint32_t g_background_width{}, g_background_height{};
bool g_background_attempted{};
CharacterSubmitFn g_character_submit{};
PvCtrlFn g_monitor_pv_ctrl{};
ClearColorFn g_clear_color{};
std::atomic<int> g_monitor_current_pv{-1};
std::atomic<std::uint64_t> g_sub_session_epoch{1};
sub_camera_session::Timeline g_sub_timeline;
const monitor_db::Camera* active_monitor_camera() {
    const int pv = g_monitor_current_pv.load(std::memory_order_relaxed);
    for (const auto& camera : g_monitor_database)
        if (camera.pv == pv) return &camera;
    return nullptr;
}
thread_local int g_monitor_owner{-1};
constexpr std::size_t kMonitorCharacters = 6;
struct MonitorCharacter { Vec3 position{}; std::uint64_t epoch{}; };
std::array<MonitorCharacter, kMonitorCharacters> g_monitor_characters{};
std::mutex g_monitor_character_mutex;
std::atomic<std::uint64_t> g_monitor_epoch{1};
struct MonitorOwnerEntry {
    // One atomic publication prevents cross-thread key/owner tearing on a
    // hash collision. Windows user pointers occupy the low 48 bits; reject
    // addresses outside that range rather than truncating their identity.
    std::atomic<std::uint64_t> tagged_object{};
};
// Fixed storage: no allocation, object dereference, logging or locks in D3F0.
std::array<MonitorOwnerEntry, 65536> g_monitor_owners{};
bool g_monitor_pass{};
std::array<MonitorCharacter, kMonitorCharacters> g_monitor_pass_characters{};
std::array<int, kMonitorCharacters> g_monitor_pass_ids{};
std::size_t g_monitor_pass_count{};
std::size_t g_monitor_slot_count{};
bool g_monitor_fixed_slots{}, g_monitor_orthographic{true};
void draw_monitor_category(void* ctx, int category);
void draw_character_only_category(void* ctx, int category);
bool characters_only_selected() {
    const auto* camera = active_monitor_camera();
    return camera && camera->characters_only;
}
int monitor_command_character() {
    using Getter = int (__cdecl*)();
    static std::atomic<Getter> cached{};
    auto getter = cached.load(std::memory_order_acquire);
    if (!getter) {
        if (auto module = GetModuleHandleW(L"Misaki&MaxSongPack.dll")) {
            getter = reinterpret_cast<Getter>(GetProcAddress(module,
                "MisakiMax_GetSubFrameRenderCharacter"));
            if (getter) cached.store(getter, std::memory_order_release);
        }
    }
    return getter ? getter() : -2;
}

bool monitor_selected() {
    if (const auto* camera = active_monitor_camera()) {
        if (!camera->enabled) return false;
        if (camera->ordinary_root1) return false;
        if (camera->db_activation) return true;
    }
    return monitor_command_character() >= -1
        || (g_monitor_config.enabled && (g_monitor_config.pv < 0
        || g_monitor_current_pv.load(std::memory_order_relaxed) == g_monitor_config.pv));
}

void monitor_remember_owner(void* object) {
    if (g_monitor_owner < 0 || !object) return;
    const auto key = reinterpret_cast<std::uintptr_t>(object);
    if (key >> 48) return;
    auto& entry = g_monitor_owners[(key >> 4) & (g_monitor_owners.size() - 1)];
    entry.tagged_object.store(key
        | (static_cast<std::uint64_t>(g_monitor_owner + 1) << 48)
        | ((g_monitor_epoch.load(std::memory_order_relaxed) & 8191) << 51),
        std::memory_order_release);
}

int monitor_object_owner(void* object) {
    const auto key = reinterpret_cast<std::uintptr_t>(object);
    if (key >> 48) return -1;
    auto& entry = g_monitor_owners[(key >> 4) & (g_monitor_owners.size() - 1)];
    const auto tag = entry.tagged_object.load(std::memory_order_acquire);
    if ((tag & 0x0000FFFFFFFFFFFFULL) != key
        || (tag >> 51) != (g_monitor_epoch.load(std::memory_order_relaxed) & 8191)) return -1;
    return static_cast<int>((tag >> 48) & 7) - 1;
}

void __fastcall monitor_character_hook(void* owner, std::int32_t id) {
    const int previous = g_monitor_owner;
    if ((monitor_selected() || characters_only_selected())
        && owner && id >= 0 && id < kMonitorCharacters) {
        // FUN_1404E0D40 is RobDisp::disp; +A8 is its world position and its
        // scope includes RobSkinDisp, ex-node hair/cloth and age-age accessories.
        const Vec3 position = *reinterpret_cast<const Vec3*>(
            static_cast<const std::uint8_t*>(owner) + 0xA8);
        if (std::isfinite(position.x) && std::isfinite(position.y)
            && std::isfinite(position.z)) {
            std::lock_guard<std::mutex> lock(g_monitor_character_mutex);
            g_monitor_characters[id] = {position, g_monitor_epoch.load()};
            g_monitor_owner = id;
        }
    }
    g_character_submit(owner, id);
    g_monitor_owner = previous;
}

std::int32_t __fastcall monitor_pv_hook(void* pv, float delta, std::int64_t time) {
    const auto observe = [&] {
        const auto* bytes = static_cast<const std::uint8_t*>(pv);
        const int id = bytes ? *reinterpret_cast<const int*>(bytes + 0x10) : -1;
        const auto pv_time = bytes ? *reinterpret_cast<const std::int64_t*>(bytes + 0x2D348) : 0;
        g_monitor_current_pv.store(id, std::memory_order_relaxed);
        if (g_sub_timeline.observe(id, pv_time))
            g_sub_session_epoch.fetch_add(1, std::memory_order_release);
    };
    observe();
    const auto result = g_monitor_pv_ctrl(pv, delta, time);
    observe(); // Native control may change PV identity or rewind the timeline.
    return result;
}

HMODULE g_module{};
std::uint8_t* g_executable_base{};
std::once_flag g_hook_once;
std::once_flag g_monitor_pv_hook_once;
std::atomic<bool> g_supported_executable{};
std::atomic<std::uint32_t> g_requested_width{};
std::atomic<std::uint32_t> g_requested_height{};
std::atomic<bool> g_resize_pending{true};
std::atomic<bool> g_logged_first_pass{};
std::atomic<bool> g_logged_missing_size{};
std::atomic<bool> g_logged_bind_failure{};
std::atomic<bool> g_root1_present{};
std::atomic<bool> g_logged_first_root1_eval{};
std::atomic<bool> g_logged_structural_failure{};
std::atomic<bool> g_logged_rendertex_export{};
std::atomic<bool> g_logged_rendertex_registration{};
std::atomic<bool> g_logged_presentation_failure{};
std::atomic<std::uint64_t> g_camera_diag_counter{};

std::mutex g_scene_observation_mutex;
const std::uint8_t* g_observed_scene{};
float g_observed_frame{};
bool g_observation_pending{};
std::uint64_t g_observed_session{};
CameraEvalResult g_observed_root0{};


alignas(16) std::array<std::byte, kNativeTargetSize> g_sub_target{};
alignas(16) std::array<std::array<std::byte, kNativeTargetSize>, 2> g_presentation_targets{};
unsigned g_presentation_read_index{};
alignas(16) std::array<std::byte, kNativeTargetSize> g_color_target{};
bool g_color_constructed{};
bool g_color_initialized{};
alignas(16) std::array<std::byte, kCameraSize> g_sub_camera{};
alignas(16) std::array<std::byte, kNativeTargetSize> g_sss_fullres{};
alignas(16) std::array<std::byte, kSssOuterSize> g_private_sss{};
bool g_target_constructed{};
bool g_target_initialized{};
bool g_presentation_constructed{};
bool g_presentation_initialized{};
std::uint32_t g_target_width{};
std::uint32_t g_target_height{};
bool g_sss_fullres_constructed{};
bool g_sss_fullres_initialized{};
bool g_sss_fixed_constructed{};
bool g_sss_fixed_initialized{};
std::uint32_t g_sss_fullres_width{};
std::uint32_t g_sss_fullres_height{};
bool g_logged_sss_created{};
bool g_logged_sss_prepass{};
bool g_logged_sss_640{};
bool g_logged_sss_final{};
bool g_logged_sss_bound{};
bool g_logged_sss_restored{};
bool g_logged_sss_skip{};

std::uintptr_t g_stage_texture{};
std::uintptr_t g_stage_original_backend{};
bool g_stage_texture_aliased{};
unsigned g_stage_alias_index{};
bool g_have_valid_sub_frame{};
bool g_publish_pending{};
bool g_rebind_due_recreate{};
bool g_destination_was_available{};
bool g_destination_state_known{};

Pass3dFn g_original_pass3d{};
Pass3dSetupFn g_original_pass3d_setup{};
CameraRootGetFn g_original_camera_root_get{};
PointTransformFn g_point_transform{};
NativeTargetCtorFn g_target_ctor{};
NativeTargetInitFn g_target_init{};
NativeTargetResetFn g_target_reset{};
NativeTargetDtorFn g_target_dtor{};
NativeTargetBindFn g_target_bind{};
SetViewportFn g_set_viewport{};
ClearDepthStencilFn g_clear_depth_stencil{};
CameraUnaryFn g_rebuild_view{};
CameraUnaryFn g_rebuild_projection{};
CameraUnaryFn g_rebuild_derived{};
CameraExtendedProjectionFn g_rebuild_extended_projection{};
SetBatchCameraFn g_set_batch_camera{};
SortCategoryFn g_sort_category{};
DrawCategoryFn g_draw_category{};
CategoryEnabledFn g_category_enabled{};
SetAlphaBlendGroupFn g_set_alpha_blend_group{};
RefAssignFn g_ref_assign{};
RefReleaseFn g_ref_release{};
using StageTextureUnregisterFn = void (__fastcall*)(std::uintptr_t, std::uintptr_t);
StageTextureUnregisterFn g_stage_texture_unregister{};
SetMarkerFn g_set_marker{};
BindResourceRangeFn g_bind_texture_range{};
BindResourceRangeFn g_bind_sampler_range{};
BindHandleFn g_bind_vertex_shader{};
BindHandleFn g_bind_pixel_shader{};
TextureDimensionFn g_texture_width{};
TextureDimensionFn g_texture_height{};
RenderAccessorFn g_render_accessor{};
RenderDimensionsFn g_render_dimensions{};
SssCopyDrawFn g_sss_copy_draw{};
RenderTextureExportFn g_render_texture_export{};
RendererModeFn g_renderer_mode{};
SssAccessorFn g_sss_accessor{};
SssFilterChainFn g_sss_filter_chain{};
SssFinalBindFn g_sss_final_bind{};
root1_sss::SetBatchFn g_set_batch_sss_param{};
SssCharacterBonesFn g_sss_character_bones{};
SssCharacterFlagFn g_sss_character_initialized{};
SssCharacterFlagFn g_sss_character_visible{};
SssAnchorMatrixFn g_sss_anchor_matrix{};
SourceResetFn g_source_reset{};
QueueInsertFn g_queue_insert{};
ProducerB230Fn g_producer_b230{};

FILE* g_trace_file{};
std::mutex g_trace_file_mutex;

void trace_log_impl(const char* format, ...) {
    if constexpr (!kEnableDiagnostics) return;
    char line[4096]{};
    va_list args;
    va_start(args, format);
    std::vsnprintf(line, sizeof(line), format, args);
    va_end(args);
    std::lock_guard<std::mutex> lock(g_trace_file_mutex);
    if (!g_trace_file) {
        wchar_t path[MAX_PATH]{};
        if (GetModuleFileNameW(g_module, path, MAX_PATH)) {
            wchar_t* slash = std::wcsrchr(path, L'\\');
            if (slash)
                wcscpy_s(slash + 1, MAX_PATH - (slash + 1 - path),
                    L"SubCamera_SubmissionTrace.log");
            _wfopen_s(&g_trace_file, path, L"a");
        }
    }
    if (g_trace_file) {
        std::fprintf(g_trace_file, "%s\n", line);
        std::fflush(g_trace_file);
    }
    OutputDebugStringA(line);
    OutputDebugStringA("\n");
}

void log_impl(const char* message) {
    if constexpr (!kEnableDiagnostics) return;
    std::printf("[SubCamera PoC] %s\n", message);
    char buffer[512]{};
    std::snprintf(buffer, sizeof(buffer), "[SubCamera PoC] %s\n", message);
    OutputDebugStringA(buffer);
}

std::uint32_t context_index(void* ctx) {
    __try { return ctx ? *reinterpret_cast<std::uint32_t*>(
        static_cast<std::uint8_t*>(ctx) + 8) : 0xFFFFFFFFu; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return 0xFFFFFFFFu; }
}

void resolve_monitor_mesh_bindings(bool reflection);
thread_local void* g_reflection_monitor_ctx{};
void __fastcall monitor_draw_category_hook(void* ctx, std::int32_t category,
    const void* camera, std::int32_t begin, std::int32_t count,
    std::uintptr_t a6, std::uintptr_t a7, bool a8, std::int32_t a9, bool a10) {
    // Pre-3D reflection can be recorded before the ordinary pass resolves
    // its meshes. Keep this recording context independent of Root1 setup.
    if ((category == 13 || category == 14 || category == 10)
        && !g_reflection_monitor_ctx && active_monitor_camera()) {
        resolve_monitor_mesh_bindings(true);
        g_reflection_monitor_ctx = ctx;
        g_draw_category(ctx, category, camera, begin, count, a6, a7, a8, a9, a10);
        g_reflection_monitor_ctx = nullptr;
        return;
    }
    g_draw_category(ctx, category, camera, begin, count, a6, a7, a8, a9, a10);
}

void __fastcall monitor_queue_insert_hook(std::int32_t category, void* object) {
    monitor_remember_owner(object);
    g_queue_insert(category, object);
}

bool sub_frame_render_enabled();
bool monitor_needs_cloth() {
    const auto* camera = active_monitor_camera();
    if (!monitor_selected() || !sub_frame_render_enabled()) return false;
    const int filter = camera && camera->db_activation ? -1 : monitor_command_character();
    return monitor_cloth::selected(g_monitor_owner,
        camera ? camera->count : static_cast<int>(kMonitorCharacters), filter);
}

void __fastcall monitor_cloth_submit_hook(void* object, void* representation,
    void* primary_mapping, void* secondary_mapping, std::uint64_t arg5,
    float alpha) {
    // 30E3B0 builds a temporary dynamic cloth object on the stack. Only
    // its 30E587 call is eligible, never the other B230 producer (4F8CD3).
    monitor_cloth::Scope cloth(object && g_monitor_owner >= 0
        && _ReturnAddress() == g_executable_base + 0x0030E58C
        && monitor_needs_cloth());
    g_producer_b230(object, representation, primary_mapping, secondary_mapping,
        arg5, alpha);
}

void __fastcall source_reset_hook() {
    const auto monitor_epoch = g_monitor_epoch.fetch_add(1,
        std::memory_order_relaxed) + 1;
    // Clear only at the 13-bit tag wrap, never per draw or every frame.
    if ((monitor_epoch & 8191) == 0)
        for (auto& entry : g_monitor_owners)
            entry.tagged_object.store(0, std::memory_order_relaxed);
    g_source_reset();
}

bool sub_frame_render_enabled() {
    const auto* camera = active_monitor_camera();
    if (camera && (!camera->enabled || camera->db_activation)) return monitor_db::enabled(camera, false);
    return monitor_db::enabled(camera, owned_effect_dsc::enabled(
        g_monitor_current_pv.load(std::memory_order_relaxed)));
}

template <typename T> T at_rva(std::uintptr_t rva) {
    return reinterpret_cast<T>(g_executable_base + rva);
}

std::uintptr_t render_object() {
    return *at_rva<std::uintptr_t*>(kRenderObjectRva);
}

std::uintptr_t first_stage_render_texture(std::uintptr_t render) {
    if (!render)
        return 0;
    constexpr std::size_t kFramebufferCopySlots = 15;
    const auto* slots = reinterpret_cast<const std::uintptr_t*>(render + 0x11B0);
    for (std::size_t i = 0; i < kFramebufferCopySlots; ++i) {
        if (slots[i])
            return slots[i];
    }
    return 0;
}

void release_saved_stage_backend() {
    if (g_stage_original_backend)
        g_ref_release(&g_stage_original_backend);
    g_stage_original_backend = 0;
}

bool stage_texture_is_registered(std::uintptr_t render, std::uintptr_t texture) {
    return render && sub_camera_session::registered(texture,
        reinterpret_cast<const std::uintptr_t*>(render + 0x11B0), 15);
}

// Only touch a live registered texture, and only undo a backend still owned
// by this plugin. Native code may already have replaced the backend itself.
void restore_registered_stage_alias(std::uintptr_t render) {
    if (g_stage_texture_aliased && stage_texture_is_registered(render, g_stage_texture)
        && g_presentation_initialized) {
        const auto color = *reinterpret_cast<const std::uintptr_t*>(
            g_presentation_targets[g_stage_alias_index].data() + 0x08);
        const auto private_backend = color ? *reinterpret_cast<const std::uintptr_t*>(color + 0x28) : 0;
        if (sub_camera_session::owns_alias(
            *reinterpret_cast<const std::uintptr_t*>(g_stage_texture + 0x28), private_backend))
            g_ref_assign(reinterpret_cast<void*>(g_stage_texture + 0x28), &g_stage_original_backend);
    }
    g_stage_texture_aliased = false;
}

void reset_sub_camera_session(std::uintptr_t render) {
    restore_registered_stage_alias(render);
    release_saved_stage_backend();
    g_stage_texture = 0;
    g_have_valid_sub_frame = false;
    g_publish_pending = false;
    g_root1_present.store(false, std::memory_order_relaxed);
    // Keep allocations for reuse; old pixels are never published as valid.
}

std::uint64_t g_render_session_epoch{};
void sync_sub_camera_session() {
    const auto epoch = g_sub_session_epoch.load(std::memory_order_acquire);
    if (epoch != g_render_session_epoch) {
        reset_sub_camera_session(render_object());
        g_render_session_epoch = epoch;
    }
}

void __fastcall stage_texture_unregister_hook(std::uintptr_t render, std::uintptr_t texture) {
    if (texture && texture == g_stage_texture) {
        // 004A70C0 removes this registration; restore while it still proves
        // the object is live, before the native wrapper/asset can release it.
        reset_sub_camera_session(render);
        g_sub_session_epoch.fetch_add(1, std::memory_order_release);
    }
    g_stage_texture_unregister(render, texture);
}

void refresh_stage_render_texture_destination() {
    const std::uintptr_t selected = first_stage_render_texture(render_object());
    if (selected == g_stage_texture)
        return;

    // A removed slot may already have released its texture object.  Do not
    // dereference the old pointer here; our saved backend reference is enough
    // to keep the original GPU resource alive until this release.
    restore_registered_stage_alias(render_object());
    release_saved_stage_backend();
    g_stage_texture = selected;
    g_stage_texture_aliased = false;
    g_publish_pending = false;
    g_have_valid_sub_frame = false;
    if (selected) {
        g_ref_assign(&g_stage_original_backend,
            reinterpret_cast<const void*>(selected + 0x28));
        log("[RENDERTEX] destination resolved");
        g_destination_was_available = true;
        g_destination_state_known = true;
    }
    else if (!g_destination_state_known || g_destination_was_available) {
        log("[RENDERTEX] destination unavailable");
        g_destination_was_available = false;
        g_destination_state_known = true;
    }
}

void restore_stage_render_texture_for_sub_pass() {
    restore_registered_stage_alias(render_object());
}

void publish_sub_color_to_stage_render_texture() {
    if (!g_stage_texture || !g_have_valid_sub_frame
        || !g_presentation_initialized)
        return;
    const auto color_texture = *reinterpret_cast<const std::uintptr_t*>(
        g_presentation_targets[g_presentation_read_index].data() + 0x08);
    if (!color_texture)
        return;
    g_ref_assign(reinterpret_cast<void*>(g_stage_texture + 0x28),
        reinterpret_cast<const void*>(color_texture + 0x28));
    g_stage_alias_index = g_presentation_read_index;
    g_stage_texture_aliased = true;
    if (!g_logged_rendertex_registration.exchange(true))
        log("[RENDERTEX] registered Y-flipped presentation color");
    if (g_rebind_due_recreate) {
        log("[RENDERTEX] sub target recreated -> rebound");
        g_rebind_due_recreate = false;
    }
    if (!g_logged_rendertex_export.exchange(true))
        log("[RENDERTEX] high-resolution native-orientation export/alias executed");
}

void __fastcall render_texture_export_hook(void* transfer, void* ctx,
    std::int32_t variant, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, const void* const* sources,
    std::int32_t source_count, float scale_x, float scale_y, float offset,
    const float* color_scale, bool flip_y) {
    // Only the native stage fb_copy loop, never Root1 exports/SSS/other copies.
    if (_ReturnAddress() == g_executable_base + 0x004A6633
        && g_have_valid_sub_frame
        && g_presentation_initialized) {
        const auto render = render_object();
        // Registration and the bound FBO identify the owned destination.
        // Do not depend on the transient backend/read-index equality during
        // ping-pong swaps. Protect every registration of this same texture.
        if (stage_texture_is_registered(render, g_stage_texture)
            && stage_render_texture_copy::targets_registered_texture(
                reinterpret_cast<const void*>(render), ctx, g_stage_texture))
            return;
    }
    g_render_texture_export(transfer, ctx, variant, x, y, width, height,
        sources, source_count, scale_x, scale_y, offset, color_scale, flip_y);
}

bool supported_executable() {
    g_executable_base = reinterpret_cast<std::uint8_t*>(GetModuleHandleW(nullptr));
    if (!g_executable_base)
        return false;
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(g_executable_base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0
        || dos->e_lfanew > 0x100000)
        return false;
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(
        g_executable_base + static_cast<std::uintptr_t>(dos->e_lfanew));
    return nt->Signature == IMAGE_NT_SIGNATURE
        && nt->OptionalHeader.Magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC
        && nt->FileHeader.TimeDateStamp == kMegaMixTimestamp
        && nt->OptionalHeader.SizeOfImage == kMegaMixImageSize;
}

void remember_dimensions(IDXGISwapChain* swap_chain) {
    if (!swap_chain)
        return;
    std::uint32_t width{};
    std::uint32_t height{};
    DXGI_SWAP_CHAIN_DESC desc{};
    if (SUCCEEDED(swap_chain->GetDesc(&desc))) {
        width = desc.BufferDesc.Width;
        height = desc.BufferDesc.Height;
    }
    if (!width || !height) {
        ID3D11Texture2D* back_buffer{};
        if (SUCCEEDED(swap_chain->GetBuffer(0, IID_PPV_ARGS(&back_buffer)))) {
            D3D11_TEXTURE2D_DESC texture_desc{};
            back_buffer->GetDesc(&texture_desc);
            back_buffer->Release();
            width = texture_desc.Width;
            height = texture_desc.Height;
        }
    }
    if (width && height) {
        g_requested_width.store(width, std::memory_order_release);
        g_requested_height.store(height, std::memory_order_release);
        g_resize_pending.store(true, std::memory_order_release);
    }
}

void destroy_unreferenced_target() {
    if (g_color_constructed) {
        g_target_reset(g_color_target.data());
        g_target_dtor(g_color_target.data());
        g_color_target.fill(std::byte{});
    }
    g_color_constructed = false;
    g_color_initialized = false;
    if (g_presentation_constructed) {
        for (auto& target : g_presentation_targets) {
            g_target_reset(target.data());
            g_target_dtor(target.data());
            target.fill(std::byte{});
        }
    }
    g_presentation_read_index = 0;
    g_presentation_constructed = false;
    g_presentation_initialized = false;
    if (g_target_constructed) {
        g_target_reset(g_sub_target.data());
        g_target_dtor(g_sub_target.data());
        g_sub_target.fill(std::byte{});
    }
    g_target_constructed = false;
    g_target_initialized = false;
    g_target_width = 0;
    g_target_height = 0;
}

bool ensure_target_at_render_boundary() {
    const auto* camera = active_monitor_camera();
    const bool many_character = monitor_selected();
    const bool db_dimensions = camera && (camera->ordinary_root1 || many_character);
    const auto width = db_dimensions ? unsigned(camera->width) : many_character ? 1536U
        : g_requested_width.load(std::memory_order_acquire);
    const auto height = db_dimensions ? unsigned(camera->height) : many_character ? 768U
        : g_requested_height.load(std::memory_order_acquire);
    if (!width || !height) {
        if (!g_logged_missing_size.exchange(true))
            log("sub pass skipped: target dimensions unavailable");
        return false;
    }
    const bool recreate = g_resize_pending.exchange(false,
        std::memory_order_acq_rel) || !g_target_initialized
        || width != g_target_width || height != g_target_height;
    if (!recreate)
        return true;

    const bool was_initialized = g_target_initialized;
    restore_stage_render_texture_for_sub_pass();
    g_have_valid_sub_frame = false;
    g_rebind_due_recreate = g_rebind_due_recreate || was_initialized;
    if (!g_target_constructed) {
        g_target_ctor(g_sub_target.data());
        g_target_constructed = true;
        log("native target constructed");
    }
    if (!g_presentation_constructed) {
        for (auto& target : g_presentation_targets) g_target_ctor(target.data());
        g_presentation_constructed = true;
        log("presentation target constructed");
    }
    if (!g_color_constructed) {
        g_target_ctor(g_color_target.data());
        g_color_constructed = true;
    }
    const int result = g_target_init(g_sub_target.data(),
        static_cast<std::int32_t>(width), static_cast<std::int32_t>(height),
        0, 0x17, 0x1B, false); // Native SSS table: 0x17 = RGBA16F; retain HDR.
    if (result < 0) {
        char message[160]{};
        std::snprintf(message, sizeof(message),
            "native target initialization failed: %ux%u result=%d",
            width, height, result);
        log(message);
        destroy_unreferenced_target();
        g_resize_pending.store(true, std::memory_order_release);
        return false;
    }
    const int color_result = g_target_init(g_color_target.data(),
        static_cast<std::int32_t>(width), static_cast<std::int32_t>(height),
        0, 6, 0, false);
    if (color_result < 0) {
        destroy_unreferenced_target();
        g_resize_pending.store(true, std::memory_order_release);
        return false;
    }
    g_color_initialized = true;
    int presentation_result = 0;
    for (auto& target : g_presentation_targets) {
        presentation_result = g_target_init(target.data(), static_cast<std::int32_t>(width),
            static_cast<std::int32_t>(height), 0, 6, 0, false);
        if (presentation_result < 0) break;
    }
    if (presentation_result < 0) {
        char message[176]{};
        std::snprintf(message, sizeof(message),
            "presentation target initialization failed: %ux%u result=%d",
            width, height, presentation_result);
        log(message);
        destroy_unreferenced_target();
        g_resize_pending.store(true, std::memory_order_release);
        return false;
    }
    g_target_initialized = true;
    g_presentation_initialized = true;
    g_target_width = width;
    g_target_height = height;
    char message[128]{};
    std::snprintf(message, sizeof(message),
        was_initialized ? "native target resized/recreated: %ux%u"
                        : "native target initialized: %ux%u", width, height);
    log(message);
    return true;
}

void* sss_target(std::size_t offset) {
    return g_private_sss.data() + offset;
}

const void* target_texture_backend(void* target, std::size_t texture_offset) {
    const auto texture = *reinterpret_cast<const std::uintptr_t*>(
        static_cast<std::byte*>(target) + texture_offset);
    return texture ? reinterpret_cast<const void*>(texture + 0x28) : nullptr;
}

bool export_root1_for_native_presentation(void* ctx) {
    if (!ctx || !g_target_initialized || !g_presentation_initialized || !g_color_initialized)
        return false;
    const auto render = render_object();
    const void* source_color = target_texture_backend(g_sub_target.data(), 0x08);
    auto& write_target = g_presentation_targets[g_presentation_read_index ^ 1U];
    const auto destination_texture = *reinterpret_cast<const std::uintptr_t*>(
        write_target.data() + 0x08);
    if (!render || !source_color || !destination_texture)
        return false;
    auto* transfer = *reinterpret_cast<void**>(render + 0x1940);
    if (!transfer)
        return false;

    root1_color::Parameters color_parameters{};
    if (!root1_color::parameters(reinterpret_cast<const void*>(render), transfer,
            color_parameters)) return false;
    // Bank-local color conversion, then the existing native-oriented export.
    // Reuse native LUT/exposure resources read-only, not the full main pipeline.
    if (g_target_bind(g_color_target.data(), ctx, 0, false) < 0) return false;
    g_set_marker(ctx, "ROOT1_COLOR_TONEMAP");
    root1_color::draw(at_rva<root1_color::DrawFn>(kToneMapDrawRva), transfer, ctx,
        static_cast<int>(g_target_width), static_cast<int>(g_target_height),
        source_color, color_parameters);
    g_set_marker(ctx, nullptr);
    source_color = target_texture_backend(g_color_target.data(), 0x08);
    if (!source_color) return false;

    const auto destination_width = static_cast<std::int32_t>(g_target_width);
    const auto destination_height = static_cast<std::int32_t>(g_target_height);
    const auto native_width = *reinterpret_cast<const std::int32_t*>(render + 0xFF8);
    const auto native_height = *reinterpret_cast<const std::int32_t*>(render + 0x100C);
    const float transfer_scale = *reinterpret_cast<const float*>(
        static_cast<const std::byte*>(transfer) + 0x4E0);
    if (native_width <= 0 || native_height <= 0 || transfer_scale <= 0.0f)
        return false;
    const auto scaled_width = static_cast<std::int32_t>(native_width * transfer_scale);
    const auto scaled_height = static_cast<std::int32_t>(native_height * transfer_scale);
    const float source_scale_x = static_cast<float>(scaled_width)
        / static_cast<float>(native_width)
        * *reinterpret_cast<const float*>(render + 0x1048);
    const float source_scale_y = static_cast<float>(scaled_height)
        / static_cast<float>(native_height)
        * *reinterpret_cast<const float*>(render + 0x104C);

    const bool special_texture =
        (*reinterpret_cast<const std::uint32_t*>(destination_texture + 0x08)
            & 0x02U) != 0;
    const bool destination_is_small = native_width > destination_width * 2
        || native_height > destination_height * 2;
    const std::int32_t variant = destination_is_small
        ? (special_texture ? 10 : g_renderer_mode())
        : (special_texture ? 9 : 0);

    if (g_target_bind(write_target.data(), ctx, 0, false) < 0)
        return false;
    const void* sources[1]{source_color};
    constexpr float color_scale[4]{1.0f, 1.0f, 1.0f, 1.0f};
    const auto* db_camera = active_monitor_camera();
    const bool full_source = g_monitor_pass || (db_camera && db_camera->ordinary_root1);
    // DOF remains disabled. Color conversion above is independent of DOF;
    // export only copies the converted target and preserves native orientation.
    // Main-camera DOF may still affect the physical screen in the main scene.
    // The final true argument is the native framebuffer-copy Y-orientation
    // selector. It produces inverted storage without reversing U.
    g_render_texture_export(transfer, ctx, variant, 0, 0,
        destination_width, destination_height, sources, 1,
        full_source ? 1.0f : source_scale_x,
        full_source ? 1.0f : source_scale_y, 1.0f, color_scale, true);
    return true;
}

bool draw_monitor_background(void* ctx) {
    const auto* camera = active_monitor_camera();
    if (!g_monitor_pass || !camera || camera->characters_only) return false;
    if (g_background_pv != camera->pv || g_background_width != g_target_width
        || g_background_height != g_target_height) {
        using ReleaseFn = void (__fastcall*)(std::uintptr_t*);
        if (g_background_backend)
            at_rva<ReleaseFn>(0x002BC7A0)(&g_background_backend);
        g_background_pv = camera->pv;
        g_background_width = g_target_width;
        g_background_height = g_target_height;
        g_background_attempted = false;
    }
    if (!g_background_attempted) {
        g_background_attempted = true;
        for (const auto& asset : g_monitor_backgrounds) {
            if (asset.pv != camera->pv) continue;
            auto pixels = character_monitor::bake_background(asset.image,
                g_target_width, g_target_height, camera->bg_tiling_x,
                camera->bg_tiling_y, camera->bg_offset_x, camera->bg_offset_y);
            if (pixels.empty()) break;
            // Native p_dx_texture::create(width,height,RGBA): creates RGBA8
            // resource/SRV synchronously (FUN_1402BC500). No texture-ID alias.
            using CreateFn = void (__fastcall*)(std::uintptr_t*, unsigned, unsigned, const void*);
            at_rva<CreateFn>(0x002BC500)(&g_background_backend,
                g_target_width, g_target_height, pixels.data());
            trace_log("[MONITOR_BACKGROUND] pv=%d target=%ux%u backend_created=%u",
                camera->pv, g_target_width, g_target_height, unsigned(g_background_backend != 0));
            break;
        }
    }
    if (!g_background_backend) return false;
    const auto render = render_object();
    if (!render) return false;
    auto* transfer = *reinterpret_cast<void**>(render + 0x1940);
    if (!transfer) return false;
    const void* source[1]{&g_background_backend};
    constexpr float color[4]{1,1,1,1};
    // Plain native copy shader only: no tone map, DOF, SSS, depth clear or
    // scene-camera changes. Existing export supplies final Y orientation.
    g_set_marker(ctx, "MONITOR_BACKGROUND");
    g_render_texture_export(transfer, ctx, 0, 0, 0,
        static_cast<int>(g_target_width), static_cast<int>(g_target_height),
        source, 1, 1.0f, 1.0f, 1.0f, color, false);
    g_set_marker(ctx, nullptr);
    return true;
}

bool run_private_sss_copy(void* ctx, void* helper) {
    if (!ctx || !helper)
        return false;
    auto* helper_bytes = static_cast<std::byte*>(helper);
    const void* source_color = target_texture_backend(g_sss_fullres.data(), 0x08);
    if (!source_color
        || !*reinterpret_cast<const std::uintptr_t*>(helper_bytes + 0x00)
        || !*reinterpret_cast<const std::uintptr_t*>(helper_bytes + 0x10)
        || !*reinterpret_cast<const std::uintptr_t*>(helper_bytes + 0x20)
        || !*reinterpret_cast<const std::uintptr_t*>(helper_bytes + 0x28))
        return false;

    void* render = g_render_accessor();
    if (!render)
        return false;
    float numerator_x{};
    float numerator_y{};
    float denominator_x{};
    float denominator_y{};
    g_render_dimensions(render, &numerator_x, &numerator_y,
        &denominator_x, &denominator_y);
    if (denominator_x == 0.0f || denominator_y == 0.0f)
        return false;

    const std::int32_t source_width = g_texture_width(source_color);
    const std::int32_t source_height = g_texture_height(source_color);
    if (source_width <= 0 || source_height <= 0)
        return false;

    // Mirror FUN_1405BE2B0's optional sss_copy block, substituting only the
    // private Root1 full-resolution color backend for the native scene source.
    if (g_target_bind(sss_target(0x08), ctx, 0, false) < 0)
        return false;
    g_set_viewport(ctx, 0, 0, 640, 360);
    g_bind_texture_range(ctx, 0, 1, source_color);
    g_bind_sampler_range(ctx, 0, 1, helper);
    g_bind_vertex_shader(ctx, helper_bytes + 0x20);
    g_bind_pixel_shader(ctx, helper_bytes + 0x28);
    constexpr float copy_scale[4]{1.0f, 1.0f, 1.0f, 1.0f};
    g_sss_copy_draw(helper, ctx, source_width, source_height,
        numerator_x / denominator_x, numerator_y / denominator_y,
        0, 0, copy_scale);
    return true;
}

bool ensure_private_sss_resources() {
    if (!g_sss_fullres_constructed) {
        g_target_ctor(g_sss_fullres.data());
        g_sss_fullres_constructed = true;
    }
    if (!g_sss_fixed_constructed) {
        g_target_ctor(sss_target(0x08)); // 640x360 source for native filters
        g_target_ctor(sss_target(0x48)); // 320x180 final (+0x50 texture)
        g_target_ctor(sss_target(0x88)); // 320x180 intermediate
        g_target_ctor(sss_target(0xC8)); // reserved native outer slot
        g_sss_fixed_constructed = true;
    }

    if (!g_sss_fullres_initialized || g_sss_fullres_width != g_target_width
        || g_sss_fullres_height != g_target_height) {
        const int result = g_target_init(g_sss_fullres.data(),
            static_cast<std::int32_t>(g_target_width),
            // MM+ native SSS descriptor table at VA 0x140C199C0 uses
            // color format 0x17 (R16G16B16A16_FLOAT). 0x0C is R32_FLOAT.
            static_cast<std::int32_t>(g_target_height), 0, 0x17, 0x1B, false);
        if (result < 0) {
            if (!g_logged_sss_skip) {
                log("[SSS] private SSS skipped: full-resolution target init failed");
                g_logged_sss_skip = true;
            }
            g_sss_fullres_initialized = false;
            return false;
        }
        g_sss_fullres_initialized = true;
        g_sss_fullres_width = g_target_width;
        g_sss_fullres_height = g_target_height;
    }
    if (!g_sss_fixed_initialized) {
        const int r640 = g_target_init(sss_target(0x08), 640, 360,
            0, 0x17, 0x1B, false);
        const int rfinal = g_target_init(sss_target(0x48), 320, 180,
            0, 0x17, 0, false);
        const int rintermediate = g_target_init(sss_target(0x88), 320, 180,
            0, 0x17, 0, false);
        if (r640 < 0 || rfinal < 0 || rintermediate < 0) {
            if (!g_logged_sss_skip) {
                log("[SSS] private SSS skipped: fixed target init failed");
                g_logged_sss_skip = true;
            }
            return false;
        }
        g_sss_fixed_initialized = true;
    }
    if (!g_logged_sss_created) {
        log("[SSS] private resources created");
        g_logged_sss_created = true;
    }
    return true;
}

bool root1_sss_parameters(root1_sss::Parameters& parameters) {
    std::array<root1_sss::Anchor, 2> anchors{};
    for (std::int32_t i = 0; i < 2; ++i) {
        // The recovered native accessors use EDX for the motion slot and
        // ignore RCX. Match 1405BDF60's initialization/visibility/matrix checks.
        void* bones = g_sss_character_bones(nullptr, i);
        if (!bones || !g_sss_character_initialized(nullptr, i)
            || !g_sss_character_visible(nullptr, i)) continue;
        const auto* matrix = g_sss_anchor_matrix(bones, 0);
        if (!matrix) continue;
        std::memcpy(&anchors[i].position.x, matrix + 0x0C, sizeof(float));
        std::memcpy(&anchors[i].position.y, matrix + 0x1C, sizeof(float));
        std::memcpy(&anchors[i].position.z, matrix + 0x2C, sizeof(float));
        anchors[i].visible = true;
    }
    const auto eye = root1_color::read<root1_sss::Position>(g_sub_camera.data(), 0);
    const auto interest = root1_color::read<root1_sss::Position>(g_sub_camera.data(), 0x0C);
    const float fov = root1_color::read<float>(g_sub_camera.data(), 0x24);
    return root1_sss::calculate(eye, interest, fov, anchors, parameters);
}

bool generate_private_sss(void* ctx, void*& native_sss) {
    native_sss = g_sss_accessor();
    if (!native_sss || !*static_cast<const std::uint8_t*>(native_sss)) {
        if (!g_logged_sss_skip) {
            log("[SSS] private SSS skipped: native SSS is not initialized");
            g_logged_sss_skip = true;
        }
        return false;
    }
    void* helper = *reinterpret_cast<void**>(
        static_cast<std::byte*>(native_sss) + 0x118);
    if (!helper || !ensure_private_sss_resources()) {
        if (!helper && !g_logged_sss_skip) {
            log("[SSS] private SSS skipped: native filter helper unavailable");
            g_logged_sss_skip = true;
        }
        return false;
    }
    *reinterpret_cast<void**>(g_private_sss.data() + 0x118) = helper;
    g_private_sss[0] = std::byte{1};
    g_private_sss[2] = std::byte{0}; // 640 source is prepared explicitly.

    if (g_target_bind(g_sss_fullres.data(), ctx, 0, true) < 0)
        return false;
    g_set_viewport(ctx, 0, 0, static_cast<std::int32_t>(g_target_width),
        static_cast<std::int32_t>(g_target_height));
    g_clear_depth_stencil(ctx, std::uint8_t{0}, 0.0f, true);
    g_set_batch_camera(ctx, g_sub_camera.data());
    g_set_marker(ctx, "SSS_SKIN");
    constexpr std::uintptr_t abi_unused = 0;
    if (g_monitor_pass)
        draw_monitor_category(ctx, 0x13);
    else if (characters_only_selected())
        draw_character_only_category(ctx, 0x13);
    else
        g_draw_category(ctx, 0x13, g_sub_camera.data(), 0, -1,
            abi_unused, abi_unused, true, -1, true);
    g_set_marker(ctx, nullptr);
    if (!g_logged_sss_prepass) {
        log("[SSS] Root1 SSS prepass executed");
        g_logged_sss_prepass = true;
    }

    if (!run_private_sss_copy(ctx, helper))
        return false;
    // The native wrapper must skip its internally sourced first copy stage;
    // run_private_sss_copy already populated our private +0x08 target.
    g_private_sss[2] = std::byte{0};
    if (!g_logged_sss_640) {
        log("[SSS] private sss_copy: Root1 fullres -> private 640x360, viewport 640x360, borrowed helper; remaining first-stage flag=0");
        g_logged_sss_640 = true;
    }

    g_sss_filter_chain(g_private_sss.data(), ctx);
    if (!g_logged_sss_final) {
        log("[SSS] private final generated");
        g_logged_sss_final = true;
    }
    return true;
}

Vec3 subtract(const Vec3& a, const Vec3& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}
Vec3 cross(const Vec3& a, const Vec3& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x};
}
bool normalize(Vec3& value) {
    const float length_sq = value.x * value.x + value.y * value.y
        + value.z * value.z;
    if (!(length_sq > 1.0e-8f) || !std::isfinite(length_sq))
        return false;
    const float scale = 1.0f / std::sqrt(length_sq);
    value.x *= scale;
    value.y *= scale;
    value.z *= scale;
    return true;
}

Vec3 scale(const Vec3& value, float amount) {
    return {value.x * amount, value.y * amount, value.z * amount};
}
Vec3 add(const Vec3& a, const Vec3& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

Vec3 effective_up(const CameraEvalResult& result) {
    Vec3 backward = subtract(result.eye, result.interest);
    if (!normalize(backward))
        return {0.0f, 1.0f, 0.0f};
    Vec3 seed = result.use_auxiliary_up
        ? result.auxiliary_up : Vec3{0.0f, 1.0f, 0.0f};
    Vec3 right = cross(seed, backward);
    if (!normalize(right)) {
        seed = std::fabs(backward.y) < 0.999f
            ? Vec3{0.0f, 1.0f, 0.0f} : Vec3{1.0f, 0.0f, 0.0f};
        right = cross(seed, backward);
        normalize(right);
    }
    Vec3 up = cross(backward, right);
    normalize(up);
    const float roll = result.roll_degrees * kDegreesToRadians;
    Vec3 rolled = add(scale(up, std::cos(roll)), scale(right, -std::sin(roll)));
    normalize(rolled);
    return rolled;
}

bool take_scene_observation(const std::uint8_t*& scene, float& frame,
    CameraEvalResult& root0) {
    std::lock_guard<std::mutex> lock(g_scene_observation_mutex);
    if (!g_observation_pending || g_observed_session != g_sub_session_epoch.load(std::memory_order_acquire))
        return false;
    scene = g_observed_scene;
    frame = g_observed_frame;
    root0 = g_observed_root0;
    g_observation_pending = false;
    return true;
}

float apply_private_near_clip(const monitor_db::Camera* camera) {
    auto& near_clip = *reinterpret_cast<float*>(g_sub_camera.data() + 0x2C);
    const auto far_clip = *reinterpret_cast<const float*>(g_sub_camera.data() + 0x30);
    near_clip = monitor_db::select_near(camera, far_clip);
    return near_clip;
}

bool build_root1_camera(const monitor_db::Camera* camera_config) {
    const std::uint8_t* scene{};
    float frame{};
    CameraEvalResult root0{};
    if (!take_scene_observation(scene, frame, root0)) {
        if (g_root1_present.exchange(false))
            log("Root1 lost");
        return false;
    }
    const auto begin = *reinterpret_cast<const std::uint8_t* const*>(scene + 0x178);
    const auto end = *reinterpret_cast<const std::uint8_t* const*>(scene + 0x180);
    const bool structurally_valid = begin && end >= begin
        && static_cast<std::size_t>(end - begin) % kCameraRootStride == 0;
    const std::size_t count = structurally_valid
        ? static_cast<std::size_t>(end - begin) / kCameraRootStride : 0;
    if (!structurally_valid || count < 2) {
        if (!structurally_valid && !g_logged_structural_failure.exchange(true))
            log("CameraRoot vector structural validation failure");
        if (g_root1_present.exchange(false))
            log("Root1 lost");
        return false;
    }
    if (!g_root1_present.exchange(true))
        log("first valid Root1 detected");

    CameraEvalResult result{};
    auto* temporal0 = g_executable_base + kTemporalDiscontinuity0Rva;
    auto* temporal1 = g_executable_base + kTemporalDiscontinuity1Rva;
    const std::uint8_t saved_temporal0 = *temporal0;
    const std::uint8_t saved_temporal1 = *temporal1;
    g_original_camera_root_get(begin + kCameraRootStride, &result, frame, scene);
    *temporal0 = saved_temporal0;
    *temporal1 = saved_temporal1;
    if (!g_logged_first_root1_eval.exchange(true))
        log("first Root1 evaluation completed");

    const auto diag_index = kEnableDiagnostics ? g_camera_diag_counter.fetch_add(1,
        std::memory_order_relaxed) : 0;
    const bool log_diag = kEnableDiagnostics && (diag_index == 0 || diag_index % 300 == 0);
    const CameraEvalResult raw_result = result;
    if (log_diag) {
        char message[512]{};
        std::snprintf(message, sizeof(message),
            "[CAMDIAG] sample=%llu frame=%.6f scene=%p reverse=%u",
            static_cast<unsigned long long>(diag_index), frame,
            static_cast<const void*>(scene), unsigned(*(scene + 0x0E)));
        log(message);
        std::snprintf(message, sizeof(message),
            "[CAMDIAG] Root0 raw flag00=%u eye=(%.6f,%.6f,%.6f) interest=(%.6f,%.6f,%.6f) fov=%.6f roll=%.6f aux=(%.6f,%.6f,%.6f) scalar30=%.6f",
            unsigned(root0.use_auxiliary_up), root0.eye.x, root0.eye.y,
            root0.eye.z, root0.interest.x, root0.interest.y,
            root0.interest.z, root0.fov_degrees, root0.roll_degrees,
            root0.auxiliary_up.x, root0.auxiliary_up.y, root0.auxiliary_up.z,
            root0.near_plane);
        log(message);
        std::snprintf(message, sizeof(message),
            "[CAMDIAG] Root1 stage0 raw flag00=%u eye=(%.6f,%.6f,%.6f) interest=(%.6f,%.6f,%.6f) fov=%.6f roll=%.6f aux=(%.6f,%.6f,%.6f) scalar30=%.6f",
            unsigned(raw_result.use_auxiliary_up), raw_result.eye.x,
            raw_result.eye.y, raw_result.eye.z, raw_result.interest.x,
            raw_result.interest.y, raw_result.interest.z,
            raw_result.fov_degrees, raw_result.roll_degrees,
            raw_result.auxiliary_up.x, raw_result.auxiliary_up.y,
            raw_result.auxiliary_up.z, raw_result.near_plane);
        log(message);
    }

    if (*(scene + 0x0E)) {
        result.eye.x = -result.eye.x;
        result.interest.x = -result.interest.x;
        result.roll_degrees = -result.roll_degrees;
    }
    if (log_diag) {
        char message[384]{};
        std::snprintf(message, sizeof(message),
            "[CAMDIAG] Root1 stage1 reverse eye=(%.6f,%.6f,%.6f) interest=(%.6f,%.6f,%.6f) roll=%.6f",
            result.eye.x, result.eye.y, result.eye.z, result.interest.x,
            result.interest.y, result.interest.z, result.roll_degrees);
        log(message);
    }
    Vec3 transformed{};
    g_point_transform(scene + 0x10, &result.interest, &transformed);
    result.interest = transformed;
    g_point_transform(scene + 0x10, &result.eye, &transformed);
    result.eye = transformed;
    if (log_diag) {
        char message[384]{};
        std::snprintf(message, sizeof(message),
            "[CAMDIAG] Root1 stage2 scene eye=(%.6f,%.6f,%.6f) interest=(%.6f,%.6f,%.6f)",
            result.eye.x, result.eye.y, result.eye.z, result.interest.x,
            result.interest.y, result.interest.z);
        log(message);
    }

    std::memcpy(g_sub_camera.data(), g_executable_base + kMainCameraRva,
        g_sub_camera.size());
    auto* eye = reinterpret_cast<Vec3*>(g_sub_camera.data() + 0x00);
    auto* interest = reinterpret_cast<Vec3*>(g_sub_camera.data() + 0x0C);
    auto* up = reinterpret_cast<Vec3*>(g_sub_camera.data() + 0x18);
    *eye = result.eye;
    *interest = result.interest;
    *up = effective_up(result);
    *reinterpret_cast<float*>(g_sub_camera.data() + 0x24)
        = result.fov_degrees;
    *reinterpret_cast<float*>(g_sub_camera.data() + 0x28)
        = static_cast<float>(g_target_width) / static_cast<float>(g_target_height);
    const float private_near = apply_private_near_clip(camera_config);
    if (!(private_near > 0)) return false;
    g_rebuild_view(g_sub_camera.data());
    g_rebuild_projection(g_sub_camera.data());
    g_rebuild_derived(g_sub_camera.data());
    g_rebuild_extended_projection(g_sub_camera.data(), private_near);
    if (log_diag) {
        trace_log("[CAMDIAG] Root1 clip: near=%.9g far=%.9g (evaluator near=%.9g ignored)",
            private_near, *reinterpret_cast<const float*>(g_sub_camera.data() + 0x30),
            result.near_plane);
        Vec3 backward = subtract(result.eye, result.interest);
        normalize(backward);
        const Vec3 forward = scale(backward, -1.0f);
        Vec3 seed = result.use_auxiliary_up
            ? result.auxiliary_up : Vec3{0.0f, 1.0f, 0.0f};
        Vec3 right = cross(seed, backward);
        normalize(right);
        Vec3 reconstructed_up = cross(backward, right);
        normalize(reconstructed_up);
        const Vec3 final_up = *up;
        char message[512]{};
        std::snprintf(message, sizeof(message),
            "[CAMDIAG] Root1 stage3 eye=(%.6f,%.6f,%.6f) interest=(%.6f,%.6f,%.6f) forward=(%.6f,%.6f,%.6f) backward=(%.6f,%.6f,%.6f)",
            result.eye.x, result.eye.y, result.eye.z, result.interest.x,
            result.interest.y, result.interest.z, forward.x, forward.y,
            forward.z, backward.x, backward.y, backward.z);
        log(message);
        std::snprintf(message, sizeof(message),
            "[CAMDIAG] Root1 basis seed_up=(%.6f,%.6f,%.6f) right=(%.6f,%.6f,%.6f) reconstructed_up=(%.6f,%.6f,%.6f) effective_up=(%.6f,%.6f,%.6f)",
            seed.x, seed.y, seed.z, right.x, right.y, right.z,
            reconstructed_up.x, reconstructed_up.y, reconstructed_up.z,
            final_up.x, final_up.y, final_up.z);
        log(message);
        const auto* main_eye = reinterpret_cast<const Vec3*>(
            g_executable_base + kMainCameraRva + 0x00);
        const auto* main_interest = reinterpret_cast<const Vec3*>(
            g_executable_base + kMainCameraRva + 0x0C);
        const auto* main_up = reinterpret_cast<const Vec3*>(
            g_executable_base + kMainCameraRva + 0x18);
        Vec3 main_forward = subtract(*main_interest, *main_eye);
        normalize(main_forward);
        std::snprintf(message, sizeof(message),
            "[CAMDIAG] Root0 native eye=(%.6f,%.6f,%.6f) interest=(%.6f,%.6f,%.6f) forward=(%.6f,%.6f,%.6f) up=(%.6f,%.6f,%.6f)",
            main_eye->x, main_eye->y, main_eye->z, main_interest->x,
            main_interest->y, main_interest->z, main_forward.x,
            main_forward.y, main_forward.z, main_up->x, main_up->y,
            main_up->z);
        log(message);
    }
    return true;
}

// Explicit MM+ world-space input. No Root1, scene observation, A3DA evaluation,
// scene-base transform or reverse-side inference is involved in this branch.
bool build_static_db_camera(const monitor_db::Camera& camera) {
    CameraEvalResult result{};
    result.use_auxiliary_up = 1;
    result.eye = {camera.eye_x, camera.eye_y, camera.eye_z};
    result.interest = {camera.interest_x, camera.interest_y, camera.interest_z};
    result.auxiliary_up = {camera.up_x, camera.up_y, camera.up_z};
    result.fov_degrees = camera.fov_degrees;
    result.roll_degrees = camera.roll_degrees;
    std::memcpy(g_sub_camera.data(), g_executable_base + kMainCameraRva, g_sub_camera.size());
    *reinterpret_cast<Vec3*>(g_sub_camera.data()) = result.eye;
    *reinterpret_cast<Vec3*>(g_sub_camera.data() + 0x0C) = result.interest;
    *reinterpret_cast<Vec3*>(g_sub_camera.data() + 0x18) = effective_up(result);
    *reinterpret_cast<float*>(g_sub_camera.data() + 0x24) = result.fov_degrees;
    *reinterpret_cast<float*>(g_sub_camera.data() + 0x28) = float(g_target_width) / float(g_target_height);
    const float near_clip = apply_private_near_clip(&camera);
    const float far_clip = *reinterpret_cast<const float*>(g_sub_camera.data() + 0x30);
    if (!(near_clip > 0)) return false;
    g_rebuild_view(g_sub_camera.data());
    g_rebuild_projection(g_sub_camera.data());
    g_rebuild_derived(g_sub_camera.data());
    g_rebuild_extended_projection(g_sub_camera.data(), near_clip);
    return true;
}

// Translate the observation, not the native character/bone data: for a single
// isolated character V(C + original - desired) is equivalent to moving that
// character to desired under V(C). Lighting remains the native world lighting.
void draw_monitor_category(void* ctx, int category) {
    struct Entry { void* object; std::uint64_t a, b; };
    // Native ObjListSort has only data/count; +0x0C is alignment padding,
    // not capacity. FUN_14045A170 fills a shared 4096-entry arena.
    struct List { Entry* data; std::int32_t count; std::uint32_t padding; };
    static_assert(sizeof(Entry) == 0x18 && sizeof(List) == 0x10);
    const auto slot = context_index(ctx);
    if (slot >= 4 || category < 0 || category >= kSourceCategoryCount) return;
    auto* list = reinterpret_cast<List*>(g_executable_base + 0x01705140
        + slot * 0x18228 + category * 0x10);
    const List saved = *list;
    if (!saved.data || saved.count <= 0 || saved.count > 4096) return;
    const auto base_camera = g_sub_camera;
    const Vec3 eye = *reinterpret_cast<const Vec3*>(base_camera.data());
    const Vec3 interest = *reinterpret_cast<const Vec3*>(base_camera.data() + 0x0C);
    const Vec3 up = *reinterpret_cast<const Vec3*>(base_camera.data() + 0x18);
    Vec3 forward = subtract(interest, eye);
    if (!normalize(forward)) return;
    Vec3 right = cross(forward, up);
    if (!normalize(right)) return;
    std::vector<Entry> selected;
    selected.reserve(saved.count); // Render boundary only, never a producer hook.
    for (std::size_t i = 0; i < g_monitor_pass_count; ++i) {
        const int id = g_monitor_pass_ids[i];
        selected.clear();
        for (int j = 0; j < saved.count; ++j)
            if (monitor_object_owner(saved.data[j].object) == id)
                selected.push_back(saved.data[j]);
        if (selected.empty()) continue;
        const float x = character_monitor::horizontal_offset(
            g_monitor_pass_config.bound_x, g_monitor_fixed_slots ? id : i,
            g_monitor_slot_count);
        Vec3 desired{eye.x + forward.x * g_monitor_pass_config.offset_z + right.x * x,
            eye.y + forward.y * g_monitor_pass_config.offset_z + right.y * x
                + g_monitor_pass_config.offset_y,
            eye.z + forward.z * g_monitor_pass_config.offset_z + right.z * x};
        const Vec3 shift = subtract(g_monitor_pass_characters[id].position, desired);
        g_sub_camera = base_camera;
        *reinterpret_cast<Vec3*>(g_sub_camera.data()) =
            {eye.x + shift.x, eye.y + shift.y, eye.z + shift.z};
        *reinterpret_cast<Vec3*>(g_sub_camera.data() + 0x0C) =
            {interest.x + shift.x, interest.y + shift.y, interest.z + shift.z};
        g_rebuild_view(g_sub_camera.data());
        float* projection = reinterpret_cast<float*>(g_sub_camera.data() + 0x64);
        const float near_clip = *reinterpret_cast<const float*>(base_camera.data() + 0x2C);
        const float far_clip = *reinterpret_cast<const float*>(base_camera.data() + 0x30);
        if (g_monitor_orthographic) {
            const auto ortho = character_monitor::projection(
                g_monitor_pass_config.bound_x * g_monitor_slot_count,
                g_monitor_pass_config.bound_y, near_clip, far_clip);
            std::copy(ortho.begin(), ortho.end(), projection);
        }
        g_rebuild_derived(g_sub_camera.data());
        g_set_batch_camera(ctx, g_sub_camera.data());
        list->data = selected.data();
        list->count = static_cast<int>(selected.size());
        // Sort only the private copy. The main queue and its order are untouched.
        if (category == 0 || category == 1 || category == 2)
            g_sort_category(ctx, category, category, g_sub_camera.data(), false);
        constexpr const char* labels[]{"MONITOR_P1", "MONITOR_P2", "MONITOR_P3",
            "MONITOR_P4", "MONITOR_P5", "MONITOR_P6"};
        g_set_marker(ctx, labels[id]);
        g_draw_category(ctx, category, g_sub_camera.data(), 0, -1,
            0, 0, true, -1, true);
        g_set_marker(ctx, nullptr);
        *list = saved;
    }
    g_sub_camera = base_camera;
    g_set_batch_camera(ctx, g_sub_camera.data());
}

void draw_character_only_category(void* ctx, int category) {
    const auto slot = context_index(ctx);
    if (slot >= 4 || category < 0 || category >= kSourceCategoryCount) return;
    auto* list = reinterpret_cast<character_only::List*>(g_executable_base
        + 0x01705140 + slot * 0x18228 + category * 0x10);
    character_only::ScopedList selected(*list, [](void* object) {
        return monitor_object_owner(object) >= 0;
    });
    if (selected.empty()) return; // Never fall back to drawing the stage.
    if (category == 0 || category == 1 || category == 2)
        g_sort_category(ctx, category, category, g_sub_camera.data(), false);
    // Filtering changes indices: main-pass opaque slices no longer apply.
    g_draw_category(ctx, category, g_sub_camera.data(), 0, -1,
        0, 0, true, -1, true);
}

void draw_base_categories(void* ctx, std::int32_t opaque_begin,
    std::int32_t opaque_count) {
    if (g_monitor_pass) {
        if (g_category_enabled(0)) draw_monitor_category(ctx, 0);
        if (g_category_enabled(2)) draw_monitor_category(ctx, 3);
        if (g_category_enabled(1)) {
            g_set_alpha_blend_group(ctx, true);
            draw_monitor_category(ctx, 2);
            draw_monitor_category(ctx, 1);
            g_set_alpha_blend_group(ctx, false);
        }
        return;
    }
    if (characters_only_selected()) {
        if (g_category_enabled(0)) draw_character_only_category(ctx, 0);
        if (g_category_enabled(2)) draw_character_only_category(ctx, 3);
        if (g_category_enabled(1)) {
            g_set_alpha_blend_group(ctx, true);
            draw_character_only_category(ctx, 2);
            draw_character_only_category(ctx, 1);
            g_set_alpha_blend_group(ctx, false);
        }
        return;
    }
    const bool native_option = *(g_executable_base + kNativeSortOptionRva) != 0;
    g_sort_category(ctx, 1, 1, g_sub_camera.data(), native_option);
    g_sort_category(ctx, 2, 2, g_sub_camera.data(), false);
    g_sort_category(ctx, 0, 0, g_sub_camera.data(), false);
    constexpr std::uintptr_t abi_unused = 0;
    if (g_category_enabled(0))
        g_draw_category(ctx, 0, g_sub_camera.data(), opaque_begin, opaque_count,
            abi_unused, abi_unused, true, -1, true);
    if (g_category_enabled(2))
        g_draw_category(ctx, 3, g_sub_camera.data(), 0, -1,
            abi_unused, abi_unused, true, -1, true);
    if (g_category_enabled(1)) {
        g_set_alpha_blend_group(ctx, true);
        g_draw_category(ctx, 2, g_sub_camera.data(), 0, -1,
            abi_unused, abi_unused, true, -1, true);
        g_draw_category(ctx, 1, g_sub_camera.data(), 0, -1,
            abi_unused, abi_unused, true, -1, true);
        g_set_alpha_blend_group(ctx, false);
    }
}

using SphereVisibilityFn = int(__fastcall*)(const Vec3*, float);
SphereVisibilityFn g_original_sphere_visibility{};
struct Root1Visibility {
    Vec3 eye{}, forward{}, right{}, up{};
    float horizontal{}, vertical{}, near_clip{}, far_clip{};
    std::uint64_t session{};
};
std::mutex g_root1_visibility_mutex;
Root1Visibility g_root1_visibility{};

void publish_root1_visibility(bool ready) {
    std::lock_guard lock(g_root1_visibility_mutex);
    g_root1_visibility = {};
    if (!ready || monitor_selected()) return;
    using root1_color::read;
    const auto* camera = g_sub_camera.data();
    Root1Visibility v{};
    v.eye = read<Vec3>(camera, 0);
    v.forward = subtract(read<Vec3>(camera, 0x0C), v.eye);
    if (!normalize(v.forward)) return;
    v.right = cross(v.forward, read<Vec3>(camera, 0x18));
    if (!normalize(v.right)) return;
    v.up = cross(v.right, v.forward);
    v.vertical = std::tan(read<float>(camera, 0x24) * kDegreesToRadians * 0.5f);
    v.horizontal = v.vertical * read<float>(camera, 0x28);
    v.near_clip = read<float>(camera, 0x2C);
    v.far_clip = read<float>(camera, 0x30);
    if (!(v.horizontal > 0 && v.vertical > 0 && v.near_clip > 0
        && v.far_clip > v.near_clip && std::isfinite(v.horizontal)
        && std::isfinite(v.far_clip))) return;
    v.session = g_sub_session_epoch.load(std::memory_order_acquire);
    g_root1_visibility = v;
}

int __fastcall sphere_visibility_hook(const Vec3* center, float radius) {
    const int native = g_original_sphere_visibility(center, radius);
    if (_ReturnAddress() != g_executable_base + 0x0045E091)
        return native;
    if (monitor_cloth::pending)
        return monitor_cloth::object_result(native);
    if (native || !center || !std::isfinite(radius) || radius < 0)
        return native;
    Root1Visibility v;
    {
        std::lock_guard lock(g_root1_visibility_mutex);
        v = g_root1_visibility;
    }
    if (!v.session || v.session != g_sub_session_epoch.load(std::memory_order_acquire)
        || !sub_frame_render_enabled()) return native;
    const auto p = subtract(*center, v.eye);
    const auto dot = [](Vec3 a, Vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; };
    const float depth = dot(p, v.forward);
    if (!std::isfinite(depth) || depth + radius < v.near_clip || depth - radius > v.far_clip)
        return native;
    const auto intersects = [&](Vec3 axis, float slope) {
        return std::abs(dot(p, axis)) <= depth*slope + radius*std::hypot(1.0f, slope);
    };
    return intersects(v.right, v.horizontal) && intersects(v.up, v.vertical) ? 2 : native;
}

void run_sub_camera_poc(void* ctx, std::uintptr_t pass_state,
    std::int32_t opaque_begin, std::int32_t opaque_count) {
    if (!sub_frame_render_enabled())
        return;
    if (!ctx || !ensure_target_at_render_boundary())
        return;
    const auto* selected_camera = active_monitor_camera();
    const bool static_camera = selected_camera && selected_camera->static_camera;
    const bool camera_ready = static_camera ? build_static_db_camera(*selected_camera) : build_root1_camera(selected_camera);
    publish_root1_visibility(camera_ready);
    static int last_camera_state{-1}, last_camera_pv{-1};
    const int camera_state = (static_camera ? 2 : 0) | (camera_ready ? 1 : 0);
    const int camera_pv = g_monitor_current_pv.load(std::memory_order_relaxed);
    if (camera_state != last_camera_state || camera_pv != last_camera_pv) {
        trace_log("[STATIC_DB_CAMERA_V4] pv=%d source=%s camera_ready=%u activation=%s root1_required=%u",
            camera_pv, static_camera ? "db_static" : "a3da_root1", unsigned(camera_ready),
            selected_camera && selected_camera->db_activation ? "db" : "dsc", unsigned(!static_camera));
        last_camera_state = camera_state; last_camera_pv = camera_pv;
    }
    if (!camera_ready)
        return;
    struct MonitorScope { ~MonitorScope() { g_monitor_pass = false; } } monitor_scope;
    g_monitor_pass = monitor_selected();
    if (g_monitor_pass) {
        const auto* camera = active_monitor_camera();
        g_monitor_pass_config = g_monitor_config;
        g_monitor_fixed_slots = camera != nullptr;
        g_monitor_orthographic = !camera || camera->orthographic;
        g_monitor_slot_count = camera ? camera->count : 0;
        if (camera) {
            g_monitor_pass_config.bound_x = camera->bound_x;
            g_monitor_pass_config.bound_y = camera->bound_y;
            g_monitor_pass_config.offset_y = camera->offset_y;
            g_monitor_pass_config.offset_z = camera->offset_z;
        }
        g_monitor_pass_count = 0;
        {
            std::lock_guard<std::mutex> lock(g_monitor_character_mutex);
            g_monitor_pass_characters = g_monitor_characters;
        }
        const auto epoch = g_monitor_epoch.load();
        const int filter = camera && camera->db_activation ? -1 : monitor_command_character();
        for (int i = 0; i < kMonitorCharacters; ++i)
            if (g_monitor_pass_characters[i].epoch == epoch
                && (filter < 0 || filter == i) && (!camera || i < camera->count))
                g_monitor_pass_ids[g_monitor_pass_count++] = i;
        if (!camera) g_monitor_slot_count = g_monitor_pass_count;
        const float near_clip = *reinterpret_cast<const float*>(g_sub_camera.data() + 0x2C);
        const float far_clip = *reinterpret_cast<const float*>(g_sub_camera.data() + 0x30);
        if (!g_monitor_slot_count || !std::isfinite(near_clip)
            || !std::isfinite(far_clip) || far_clip <= near_clip) return;
        static std::size_t last_count{};
        if (last_count != g_monitor_pass_count) {
            trace_log("[MONITOR_DB_V2] submitted=%zu slots=%zu fixed=%u target=%ux%u orthographic=%u width=%.6g height=%.6g near=%.6g far=%.6g",
                g_monitor_pass_count, g_monitor_slot_count, unsigned(g_monitor_fixed_slots),
                g_target_width, g_target_height, unsigned(g_monitor_orthographic),
                g_monitor_pass_config.bound_x * g_monitor_slot_count,
                g_monitor_pass_config.bound_y, near_clip, far_clip);
            last_count = g_monitor_pass_count;
        }
    }
    // Root1 runs before the native main pass. Prepare the same scene-global
    // shadow/reflection SRVs and samplers that FUN_1404DA440 prepares through
    // FUN_1404DA090. Disable its optional depth clear; the sub target is bound
    // and cleared immediately below, and the main pass performs its own setup.
    g_original_pass3d_setup(ctx, pass_state, false);
    publish_sub_color_to_stage_render_texture();
    // Skin samples t16 using SV_Position * Scene.g_framebuffer_size. The
    // monitor atlas does not have the main framebuffer dimensions. Restore
    // the original CPU scene constants on every return, before the main pass.
    character_monitor::ScopedSceneSamplingSize monitor_sampling_size(
        (g_monitor_pass || (selected_camera && selected_camera->ordinary_root1)) ? *reinterpret_cast<void**>(
            static_cast<std::byte*>(ctx) + 0x10) : nullptr,
        g_target_width, g_target_height);
    const int bind_result = g_target_bind(g_sub_target.data(), ctx, 0, true);
    if (bind_result < 0) {
        if (!g_logged_bind_failure.exchange(true)) {
            char message[128]{};
            std::snprintf(message, sizeof(message),
                "sub target bind failed: result=%d", bind_result);
            log(message);
        }
        return;
    }
    g_set_viewport(ctx, 0, 0, static_cast<std::int32_t>(g_target_width),
        static_cast<std::int32_t>(g_target_height));
    g_clear_depth_stencil(ctx, std::uint8_t{0}, 0.0f, true);
    g_set_batch_camera(ctx, g_sub_camera.data());
    void* native_sss{};
    void* sss_parameter_owner = g_sss_accessor();
    void* sss_helper = sss_parameter_owner && *static_cast<const std::uint8_t*>(sss_parameter_owner)
        ? root1_color::read<void*>(sss_parameter_owner, 0x118) : nullptr;
    root1_sss::Parameters sub_sss_parameters{};
    const bool have_sub_sss_parameters = sss_helper && root1_sss_parameters(sub_sss_parameters);
    // Filter radius (+0x60) and material strength (+0x64) must both use
    // Root1's camera. Do not recompute using native global camera getters.
    root1_sss::ScopedParameters sub_sss_scope(sss_helper,
        have_sub_sss_parameters ? &sub_sss_parameters : nullptr, ctx, g_set_batch_sss_param);
    const bool private_sss_ready = generate_private_sss(ctx, native_sss);
    if (!private_sss_ready) sub_sss_scope.restore();

    // The SSS prepass/filter chain changes framebuffer and viewport. Restore
    // the verified Root1 ordinary target before installing the private final.
    if (g_target_bind(g_sub_target.data(), ctx, 0, true) < 0)
        return;
    g_set_viewport(ctx, 0, 0, static_cast<std::int32_t>(g_target_width),
        static_cast<std::int32_t>(g_target_height));
    g_set_batch_camera(ctx, g_sub_camera.data());
    if (g_monitor_pass || characters_only_selected()) {
        const float transparent[4]{};
        g_clear_color(ctx, transparent);
        draw_monitor_background(ctx);
        g_set_batch_camera(ctx, g_sub_camera.data());
    }
    if (private_sss_ready) {
        g_sss_final_bind(g_private_sss.data(), ctx);
        if (!g_logged_sss_bound) {
            log("[SSS] private final bound to t16");
            g_logged_sss_bound = true;
        }
    }
    {
        // Ordinary material recording reads the GLOBAL native SSS enable byte,
        // even while t16 points at our private final. Preserve authored weights
        // for Root1, then restore the exact main-view setting before continuing.
        ScopedSssMaterialEnable sss_materials(native_sss, private_sss_ready);
        draw_base_categories(ctx, opaque_begin, opaque_count);
    }
    sub_sss_scope.restore();
    if (private_sss_ready) {
        g_sss_final_bind(native_sss, ctx);
        if (!g_logged_sss_restored) {
            log("[SSS] native final restored");
            g_logged_sss_restored = true;
        }
    }
    const bool had_valid_presentation = g_have_valid_sub_frame;
    if (!export_root1_for_native_presentation(ctx)) {
        g_have_valid_sub_frame = had_valid_presentation;
        if (!g_logged_presentation_failure.exchange(true))
            log("[RENDERTEX] presentation export failed; previous stage frame retained");
        return;
    }
    // Keep the previous atlas bound until setup replaces it directly.
    // Reset/unregister still checks the actual bound index, not the next one.
    if (!g_monitor_pass) restore_stage_render_texture_for_sub_pass();
    g_presentation_read_index ^= 1U;
    g_have_valid_sub_frame = true;
    g_logged_presentation_failure.store(false);
    if (!g_logged_first_pass.exchange(true))
        log("first sub-camera pass recorded successfully");
}

void __fastcall pass3d_setup_hook(void* ctx, std::uint64_t flags,
    bool clear_depth) {
    g_original_pass3d_setup(ctx, flags, clear_depth);
    if (g_publish_pending)
        publish_sub_color_to_stage_render_texture();
    g_publish_pending = false;
}

void __fastcall pass3d_hook(void* ctx, std::uintptr_t pass_state,
    std::uint64_t flags, std::int32_t begin, std::int32_t count) {
    sync_sub_camera_session();
    refresh_stage_render_texture_destination();
    resolve_monitor_mesh_bindings(false);
    const bool enabled = sub_frame_render_enabled();
    if (enabled) {
        run_sub_camera_poc(ctx, pass_state, begin, count);
        g_publish_pending = g_stage_texture && g_have_valid_sub_frame;
    }
    // Preserve authored in-PV SUBFRAMERENDER(0) freeze semantics. Session
    // transitions above already invalidate it before another PV can reuse it.
    if (enabled && !g_have_valid_sub_frame) {
        restore_stage_render_texture_for_sub_pass();
        g_have_valid_sub_frame = false;
        g_publish_pending = false;
    }
    g_original_pass3d(ctx, pass_state, flags, begin, count);
    g_publish_pending = false;
}



void __fastcall camera_root_get_hook(const std::uint8_t* root,
    CameraEvalResult* output, float frame, const std::uint8_t* scene) {
    g_original_camera_root_get(root, output, frame, scene);
    if (!scene)
        return;
    const auto begin = *reinterpret_cast<const std::uint8_t* const*>(scene + 0x178);
    if (root == begin) {
        std::lock_guard<std::mutex> lock(g_scene_observation_mutex);
        g_observed_scene = scene;
        g_observed_frame = frame;
        g_observed_root0 = *output;
        g_observed_session = g_sub_session_epoch.load(std::memory_order_acquire);
        g_observation_pending = true;
    }
}

using MonitorMeshIndexFn = int (__fastcall*)(std::uint32_t, const char*);
using MonitorMeshFn = void* (__fastcall*)(std::uint32_t, int);
using MonitorMeshDrawFn = void (__fastcall*)(void*, const void*, const void*, void*);
MonitorMeshDrawFn g_monitor_mesh_draw{};
using MonitorCheapSetupFn = void (__fastcall*)(void*, const void*);
MonitorCheapSetupFn g_monitor_cheap_setup{};
struct MonitorMeshBinding {
    const void* mesh{};
    const monitor_db::Binding* binding{};
    const monitor_db::Camera* camera{};
};
std::array<MonitorMeshBinding, 64> g_monitor_mesh_bindings{};
std::size_t g_monitor_mesh_binding_count{};
thread_local std::array<MonitorMeshBinding, 64> g_reflection_bindings{};
thread_local std::size_t g_reflection_binding_count{};
template<class T> T monitor_read(const void* source, std::size_t offset) {
    T value{};
    std::memcpy(&value, static_cast<const std::uint8_t*>(source) + offset, sizeof(value));
    return value;
}
// Native 469EE0 -> 469880 -> 45A820 resolves mesh names within a packed
// object identity. Re-resolve at render boundaries, never retain across unload.
void resolve_monitor_mesh_bindings(bool reflection) {
    auto& bindings = reflection ? g_reflection_bindings : g_monitor_mesh_bindings;
    auto& count = reflection ? g_reflection_binding_count : g_monitor_mesh_binding_count;
    count = 0;
    const auto* camera = active_monitor_camera();
    if (!camera || !camera->enabled
        || (!camera->ordinary_root1 && !monitor_selected()) || !sub_frame_render_enabled()) return;
    const auto index = at_rva<MonitorMeshIndexFn>(0x00469EE0);
    const auto mesh = at_rva<MonitorMeshFn>(0x00469E90);
    for (const auto& binding : camera->bindings) {
        if (count == bindings.size()) break;
        const auto object = (std::uint32_t(camera->set_id) << 16)
            | std::uint32_t(binding.object_id);
        const int found = index(object, binding.mesh_name.c_str());
        if (found < 0) continue;
        if (const auto* pointer = mesh(object, found))
            bindings[count++] = {pointer, &binding, camera};
    }
    if (reflection) return;
    static int logged_pv{-1};
    static std::size_t logged_count{SIZE_MAX};
    if (logged_pv != camera->pv || logged_count != g_monitor_mesh_binding_count) {
        trace_log("[MONITOR_DB_V2] pv=%d resolved_meshes=%zu/%zu", camera->pv,
            g_monitor_mesh_binding_count, camera->bindings.size());
        logged_pv = camera->pv; logged_count = g_monitor_mesh_binding_count;
    }
}
void commit_monitor_cheap_uv(void* ctx, const std::uint8_t* material,
    int texture_slot, const std::array<float, 16>& matrix) {
    if (!ctx || !material) return;
    // 460C00(type=1, color_index) maps only the first two color textures to
    // UV sets0/1. Other texture types do not advance that color index.
    int uv_set = 0;
    for (int i = 0; i < texture_slot; ++i) {
        const auto offset = 0x18 + i * 0x78;
        if (monitor_read<std::uint32_t>(material, offset) != UINT32_MAX
            && (monitor_read<std::uint32_t>(material, offset + 4) & 15) == 1)
            ++uv_set;
    }
    auto* data = monitor_read<std::uint8_t*>(ctx, 0x10);
    if (!data) return;
    std::array<float, 16> rows;
    std::memcpy(rows.data(), data + 0x95C, sizeof(rows));
    if (!monitor_uv_rows::replace(rows, matrix, uv_set)) return;
    // Submit after cheap material setup, through the native dirty-bit setter.
    // Preserve the other UV set. Next native setup/cleanup remains unchanged.
    using SetBatchUvFn = void (__fastcall*)(void*, const float*);
    at_rva<SetBatchUvFn>(0x004D5C00)(ctx, rows.data());
}

template<class Forward>
void with_monitor_mesh_uv(const void* args, Forward&& forward,
    void* ctx, bool cheap) {
    const bool reflection = ctx && ctx == g_reflection_monitor_ctx;
    if (!args || (!reflection && (!g_stage_texture_aliased || g_monitor_pass))) {
        forward(args); return;
    }
    const void* mesh = monitor_read<const void*>(args, 0x08);
    const int current_pv = g_monitor_current_pv.load(std::memory_order_relaxed);
    const auto& bindings = reflection ? g_reflection_bindings : g_monitor_mesh_bindings;
    const auto binding_count = reflection ? g_reflection_binding_count : g_monitor_mesh_binding_count;
    for (std::size_t i = 0; i < binding_count; ++i) {
        const auto& matched = bindings[i];
        if (mesh != matched.mesh || current_pv != matched.camera->pv) continue;
        if (!matched.camera->enabled || (!matched.camera->ordinary_root1 && !monitor_selected())
            || !sub_frame_render_enabled()) break;
        const auto* material = monitor_read<const std::uint8_t*>(args, 0x10);
        if (!material || monitor_read<const void*>(args, 0x100)) break;
        const auto offset = 0x18 + matched.camera->texture_slot * 0x78;
        const auto id = monitor_read<std::uint32_t>(material, offset);
        const auto type = monitor_read<std::uint32_t>(material, offset + 4) & 15;
        if ((id & 0xFFFFF) != matched.camera->texture_id || type != 1) break;
        const int count = monitor_read<int>(args, 0xC8);
        const void* source = monitor_read<const void*>(args, 0xD0);
        if (count < 0 || count > 32 || (count && !source)) break;
        struct Transform { std::uint32_t id; std::array<float, 16> matrix; };
        static_assert(sizeof(Transform) == 0x44);
        std::array<Transform, 33> transforms{};
        transforms[0].id = matched.camera->texture_id;
        transforms[0].matrix = matched.camera->character_uv
            ? character_monitor::character_uv_transform(matched.binding->character,
                matched.camera->count, matched.binding->tiling_x,
                matched.binding->tiling_y, matched.binding->offset_x,
                matched.binding->offset_y)
            : character_monitor::uv_transform(
            matched.binding->tiling_x, matched.binding->tiling_y,
            matched.binding->offset_x, matched.binding->offset_y);
        if (count) std::memcpy(transforms.data() + 1, source, count * sizeof(Transform));
        alignas(16) std::array<std::uint8_t, 0x120> local_args;
        std::memcpy(local_args.data(), args, local_args.size());
        const int local_count = count + 1;
        const void* local_transforms = transforms.data();
        std::memcpy(local_args.data() + 0xC8, &local_count, sizeof(local_count));
        std::memcpy(local_args.data() + 0xD0, &local_transforms, sizeof(local_transforms));
        // 461BF0 copies the first matching transform into batch constants before
        // 462900 records the draw. Neither array nor args is stored in the queue.
        // No shared material edits, heap allocation, refcounts or per-draw log.
        forward(local_args.data());
        if (cheap)
            commit_monitor_cheap_uv(ctx, material,
                matched.camera->texture_slot, transforms[0].matrix);
        return;
    }
    forward(args);
}
void __fastcall monitor_mesh_draw_hook(void* ctx, const void* args,
    const void* camera, void* matrix) {
    with_monitor_mesh_uv(args, [&](const void* local) {
        g_monitor_mesh_draw(ctx, local, camera, matrix);
    }, ctx, false);
}
void __fastcall monitor_cheap_setup_hook(void* ctx, const void* args) {
    // Native cheap/reflection paths 462E00/462E80 call 462190, not 4629C0.
    // 4622CB..462354 reads the same +C8/+D0 transform array and copies UV
    // rows to batch constants synchronously. Only exact DB-bound meshes change.
    with_monitor_mesh_uv(args, [&](const void* local) {
        g_monitor_cheap_setup(ctx, local);
    }, ctx, true);
}
void load_monitor_database() {
    try {
        wchar_t module[MAX_PATH]{};
        if (!GetModuleFileNameW(g_module, module, MAX_PATH)) return;
        auto directory = std::filesystem::path(module).parent_path();
        for (int level = 0; level < 4 && !directory.empty(); ++level) {
            const auto file = directory / L"rom" / L"sub_camera_db.txt";
            if (std::filesystem::is_regular_file(file)) {
                std::ifstream stream(file);
                if (!stream) throw std::runtime_error("DB open failed");
                g_monitor_database = monitor_db::parse(stream);
                for (const auto& camera : g_monitor_database) {
                    if (camera.ordinary_root1) {
                        trace_log("[ORDINARY_ROOT1_DB] pv=%d enabled=%u activation=%s target=%dx%d bindings=%zu source=a3da_root1",
                            camera.pv, unsigned(camera.enabled), camera.db_activation ? "db" : "dsc",
                            camera.width, camera.height, camera.bindings.size());
                        continue; // No character atlas or baked background in ordinary mode.
                    }
                    const auto background_path = directory / std::filesystem::u8path(camera.background);
                    const bool exists = std::filesystem::is_regular_file(background_path);
                    MonitorBackgroundAsset asset;
                    asset.pv = camera.pv;
                    const HRESULT decode = character_monitor::read_background(background_path, asset.image);
                    if (SUCCEEDED(decode)) g_monitor_backgrounds.push_back(std::move(asset));
                    trace_log("[MONITOR_BACKGROUND] pv=%d path=%s decode_hr=0x%08lx",
                        camera.pv, camera.background.c_str(), static_cast<unsigned long>(decode));
                    trace_log("[MONITOR_DB_V2] loaded pv=%d slots=%d target=%dx%d bindings=%zu background=%s exists=%u background_composite=ENABLED",
                        camera.pv, camera.count, camera.width, camera.height,
                        camera.bindings.size(), camera.background.c_str(), unsigned(exists));
                    trace_log("[STATIC_DB_CAMERA_V4] configured pv=%d enabled=%u activation=%s static=%u eye=(%.6g,%.6g,%.6g) interest=(%.6g,%.6g,%.6g) up=(%.6g,%.6g,%.6g) fov_degrees=%.6g roll_degrees=%.6g",
                        camera.pv, unsigned(camera.enabled), camera.db_activation ? "db" : "dsc",
                        unsigned(camera.static_camera), camera.eye_x, camera.eye_y, camera.eye_z,
                        camera.interest_x, camera.interest_y, camera.interest_z,
                        camera.up_x, camera.up_y, camera.up_z, camera.fov_degrees, camera.roll_degrees);
                }
                return;
            }
            const auto parent = directory.parent_path();
            if (parent == directory) break;
            directory = parent;
        }
        log("[MONITOR_DB_V2] no DB; existing INI/DSC behavior retained");
    } catch (const std::exception& error) {
        g_monitor_database.clear();
        trace_log("[MONITOR_DB_V2] DB rejected: %s; existing behavior retained", error.what());
    }
}
void load_monitor_config() {
    wchar_t path[MAX_PATH]{};
    if (!GetModuleFileNameW(g_module, path, MAX_PATH)) return;
    auto* slash = std::wcsrchr(path, L'\\');
    if (!slash) return;
    wcscpy_s(slash + 1, MAX_PATH - (slash + 1 - path), L"SubCamera.ini");
    g_monitor_config.enabled = GetPrivateProfileIntW(L"ManyCharacter",
        L"Enabled", 0, path) != 0;
    g_monitor_config.pv = static_cast<int>(GetPrivateProfileIntW(
        L"ManyCharacter", L"PV", 70224, path));
    auto read_float = [&](const wchar_t* key, float fallback) {
        wchar_t text[64]{};
        GetPrivateProfileStringW(L"ManyCharacter", key, L"", text, 64, path);
        wchar_t* end{};
        const float value = std::wcstof(text, &end);
        return end != text && *end == 0 && std::isfinite(value) ? value : fallback;
    };
    g_monitor_config.bound_x = read_float(L"BoundX", 2.0f);
    g_monitor_config.bound_y = read_float(L"BoundY", 2.0f);
    g_monitor_config.offset_y = read_float(L"OffsetY", 0.0f);
    g_monitor_config.offset_z = read_float(L"OffsetZ", 5.0f);
    if (g_monitor_config.bound_x <= 0 || g_monitor_config.bound_y <= 0)
        g_monitor_config.enabled = false;
    trace_log("[MANY_CHARACTER_V1] enabled=%u pv=%d bound=(%.6g,%.6g) offset=(%.6g,%.6g)",
        unsigned(g_monitor_config.enabled), g_monitor_config.pv,
        g_monitor_config.bound_x, g_monitor_config.bound_y,
        g_monitor_config.offset_y, g_monitor_config.offset_z);
}

void resolve_native_functions() {
    g_target_ctor = at_rva<NativeTargetCtorFn>(kNativeTargetCtorRva);
    g_target_init = at_rva<NativeTargetInitFn>(kNativeTargetInitRva);
    g_target_reset = at_rva<NativeTargetResetFn>(kNativeTargetResetRva);
    g_target_dtor = at_rva<NativeTargetDtorFn>(kNativeTargetDtorRva);
    g_target_bind = at_rva<NativeTargetBindFn>(kNativeTargetBindRva);
    g_set_viewport = at_rva<SetViewportFn>(kSetViewportRva);
    g_clear_depth_stencil = at_rva<ClearDepthStencilFn>(kClearDepthStencilRva);
    g_rebuild_view = at_rva<CameraUnaryFn>(kCameraViewRva);
    g_rebuild_projection = at_rva<CameraUnaryFn>(kCameraProjectionRva);
    g_rebuild_derived = at_rva<CameraUnaryFn>(kCameraDerivedRva);
    g_rebuild_extended_projection =
        at_rva<CameraExtendedProjectionFn>(kCameraExtendedProjectionRva);
    g_set_batch_camera = at_rva<SetBatchCameraFn>(kSetBatchCameraRva);
    g_sort_category = at_rva<SortCategoryFn>(kSortCategoryRva);
    g_draw_category = at_rva<DrawCategoryFn>(kDrawCategoryRva);
    g_category_enabled = at_rva<CategoryEnabledFn>(kCategoryEnabledRva);
    g_set_alpha_blend_group =
        at_rva<SetAlphaBlendGroupFn>(kSetAlphaBlendGroupRva);
    g_point_transform = at_rva<PointTransformFn>(kPointTransformRva);
    g_ref_assign = at_rva<RefAssignFn>(kRefAssignRva);
    g_ref_release = at_rva<RefReleaseFn>(kRefReleaseRva);
    g_set_marker = at_rva<SetMarkerFn>(kSetMarkerRva);
    g_bind_texture_range = at_rva<BindResourceRangeFn>(kBindTextureRangeRva);
    g_bind_sampler_range = at_rva<BindResourceRangeFn>(kBindSamplerRangeRva);
    g_bind_vertex_shader = at_rva<BindHandleFn>(kBindVertexShaderRva);
    g_bind_pixel_shader = at_rva<BindHandleFn>(kBindPixelShaderRva);
    g_texture_width = at_rva<TextureDimensionFn>(kTextureWidthRva);
    g_texture_height = at_rva<TextureDimensionFn>(kTextureHeightRva);
    g_render_accessor = at_rva<RenderAccessorFn>(kRenderAccessorRva);
    g_render_dimensions = at_rva<RenderDimensionsFn>(kRenderDimensionsRva);
    g_render_texture_export =
        at_rva<RenderTextureExportFn>(kRenderTextureExportRva);
    g_renderer_mode = at_rva<RendererModeFn>(kRendererModeRva);
    g_sss_copy_draw = at_rva<SssCopyDrawFn>(kSssCopyDrawRva);
    g_sss_accessor = at_rva<SssAccessorFn>(kSssAccessorRva);
    g_sss_filter_chain = at_rva<SssFilterChainFn>(kSssFilterChainRva);
    g_sss_final_bind = at_rva<SssFinalBindFn>(kSssFinalBindRva);
    g_set_batch_sss_param = at_rva<root1_sss::SetBatchFn>(kSetBatchSssParamRva);
    g_sss_character_bones = at_rva<SssCharacterBonesFn>(kSssCharacterBonesRva);
    g_sss_character_initialized = at_rva<SssCharacterFlagFn>(kSssCharacterInitializedRva);
    g_sss_character_visible = at_rva<SssCharacterFlagFn>(kSssCharacterVisibleRva);
    g_sss_anchor_matrix = at_rva<SssAnchorMatrixFn>(kSssAnchorMatrixRva);
}

void install_hook() {
    if (!supported_executable()) {
        log("unsupported executable; renderer hook not installed");
        return;
    }
    auto* target = g_executable_base + kPass3dRva;
    if (std::memcmp(target, kPass3dSignature.data(), kPass3dSignature.size()) != 0) {
        log("FUN_1404DA440 signature mismatch; renderer hook not installed");
        return;
    }
    constexpr std::array<std::uint8_t, 15> unregister_signature{
        0x48,0x85,0xD2,0x74,0x4A,0x45,0x33,0xC9,
        0x48,0x8D,0x81,0xB0,0x11,0x00,0x00};
    if (std::memcmp(g_executable_base + 0x004A70C0,
        unregister_signature.data(), unregister_signature.size()) != 0) {
        log("stage texture unregister signature mismatch; renderer hook not installed");
        return;
    }
    resolve_native_functions();
    g_stage_texture_unregister = at_rva<StageTextureUnregisterFn>(0x004A70C0);
    g_original_pass3d = reinterpret_cast<Pass3dFn>(target);
    constexpr unsigned char sphere_signature[]{0x48,0x83,0xEC,0x38,0xF3,0x0F,0x10,0x21};
    constexpr unsigned char sphere_call[]{0xE8,0x1F,0xDC,0xE9,0xFF};
    if (std::memcmp(g_executable_base + 0x002FBCB0, sphere_signature, sizeof(sphere_signature)) == 0
        && std::memcmp(g_executable_base + 0x0045E08C, sphere_call, sizeof(sphere_call)) == 0)
        g_original_sphere_visibility = at_rva<SphereVisibilityFn>(0x002FBCB0);
    g_original_pass3d_setup = at_rva<Pass3dSetupFn>(kPass3dSetupRva);
    g_original_camera_root_get = at_rva<CameraRootGetFn>(kCameraRootGetRva);
    g_source_reset = at_rva<SourceResetFn>(kSourceResetRva);
    g_queue_insert = at_rva<QueueInsertFn>(kQueueInsertRva);
    g_producer_b230 = at_rva<ProducerB230Fn>(kProducerB230Rva);
    load_monitor_config();
    load_monitor_database();
    g_character_submit = at_rva<CharacterSubmitFn>(0x004E0D40);
    g_clear_color = at_rva<ClearColorFn>(0x002BFCC0);
    LONG result = DetourTransactionBegin();
    if (result == NO_ERROR)
        result = DetourUpdateThread(GetCurrentThread());
    if (result == NO_ERROR)
        result = DetourAttach(reinterpret_cast<PVOID*>(&g_character_submit),
            monitor_character_hook);
    if (result == NO_ERROR && !g_monitor_database.empty()) {
        constexpr std::array<std::uint8_t, 16> signature{0x48,0x8B,0xC4,0x48,
            0x89,0x58,0x08,0x48,0x89,0x68,0x10,0x48,0x89,0x70,0x18,0x57};
        if (std::memcmp(g_executable_base + 0x004629C0, signature.data(), signature.size()) == 0) {
            g_monitor_mesh_draw = at_rva<MonitorMeshDrawFn>(0x004629C0);
            result = DetourAttach(reinterpret_cast<PVOID*>(&g_monitor_mesh_draw), monitor_mesh_draw_hook);
        } else log("[MONITOR_DB_V2] 004629C0 signature mismatch; mesh UV override disabled");
        constexpr std::array<std::uint8_t, 16> cheap_signature{
            0x40,0x55,0x56,0x57,0x41,0x55,0x48,0x8D,
            0x6C,0x24,0xB8,0x48,0x81,0xEC,0x48,0x01};
        if (result == NO_ERROR && std::memcmp(g_executable_base + 0x00462190,
            cheap_signature.data(), cheap_signature.size()) == 0) {
            g_monitor_cheap_setup = at_rva<MonitorCheapSetupFn>(0x00462190);
            result = DetourAttach(reinterpret_cast<PVOID*>(&g_monitor_cheap_setup),
                monitor_cheap_setup_hook);
        } else log("[MONITOR_REFLECTION] 00462190 signature mismatch; cheap-path UV override disabled");
    }
    if (result == NO_ERROR && g_original_sphere_visibility)
        result = DetourAttach(reinterpret_cast<PVOID*>(&g_original_sphere_visibility),
            sphere_visibility_hook);
    if (result == NO_ERROR)
        result = DetourAttach(reinterpret_cast<PVOID*>(&g_original_pass3d),
            pass3d_hook);
    if (result == NO_ERROR)
        result = DetourAttach(reinterpret_cast<PVOID*>(&g_stage_texture_unregister),
            stage_texture_unregister_hook);
    if (result == NO_ERROR) {
        constexpr std::array<std::uint8_t, 16> copy_signature{
            0x48,0x8B,0xC4,0x57,0x41,0x54,0x41,0x57,
            0x48,0x83,0xEC,0x60,0x44,0x8B,0x8C,0x24};
        if (std::memcmp(g_executable_base + kRenderTextureExportRva,
            copy_signature.data(), copy_signature.size()) == 0)
            result = DetourAttach(reinterpret_cast<PVOID*>(&g_render_texture_export),
                render_texture_export_hook);
        else
            result = ERROR_INVALID_ADDRESS;
    }
    if (result == NO_ERROR)
        result = DetourAttach(reinterpret_cast<PVOID*>(&g_original_pass3d_setup),
            pass3d_setup_hook);
    if (result == NO_ERROR)
        result = DetourAttach(reinterpret_cast<PVOID*>(&g_original_camera_root_get),
            camera_root_get_hook);
    if (result == NO_ERROR)
        result = DetourAttach(reinterpret_cast<PVOID*>(&g_source_reset),
            source_reset_hook);
    if (result == NO_ERROR)
        result = DetourAttach(reinterpret_cast<PVOID*>(&g_queue_insert),
            monitor_queue_insert_hook);
    if (result == NO_ERROR)
        result = DetourAttach(reinterpret_cast<PVOID*>(&g_draw_category),
            monitor_draw_category_hook);
    if (result == NO_ERROR)
        result = DetourAttach(reinterpret_cast<PVOID*>(&g_producer_b230),
            monitor_cloth_submit_hook);
    const LONG commit = result == NO_ERROR
        ? DetourTransactionCommit() : (DetourTransactionAbort(), result);
    const bool hooks_installed = result == NO_ERROR && commit == NO_ERROR;
    if (hooks_installed) {
        g_supported_executable.store(true, std::memory_order_release);
        log("renderer and monitor hooks installed");
    }
    else {
        char message[160]{};
        std::snprintf(message, sizeof(message),
            "SubCamera hook installation failed: attach=%ld commit=%ld",
            result, commit);
        log(message);
    }
}

// DML reverses DLL load order but completes every Init before any PostInit.
// SongPack validates the ORIGINAL 241DF0 entry during Init. Installing this
// observer in Init prevents its EffectScript/ScriptPv frame driver from loading.
// Chain only after that validation; never replace/remove SongPack's detour.
void install_monitor_pv_observer() {
    if (!g_supported_executable.load(std::memory_order_acquire)) return;
    g_monitor_pv_ctrl = at_rva<PvCtrlFn>(0x00241DF0);
    const auto* entry = reinterpret_cast<const std::uint8_t*>(g_monitor_pv_ctrl);
    trace_log("[PV_HOOK_POSTINIT_V3] installing after all Init callbacks; entry=%p bytes=%02X %02X %02X %02X %02X %02X %02X %02X",
        entry, entry[0], entry[1], entry[2], entry[3], entry[4], entry[5], entry[6], entry[7]);
    LONG result = DetourTransactionBegin();
    if (result != NO_ERROR) {
        trace_log("[PV_HOOK_POSTINIT_V3] begin failed=%ld; no entry modified", result);
        g_monitor_pv_ctrl = nullptr;
        return;
    }
    result = DetourUpdateThread(GetCurrentThread());
    if (result == NO_ERROR)
        result = DetourAttach(reinterpret_cast<PVOID*>(&g_monitor_pv_ctrl), monitor_pv_hook);
    const LONG commit = result == NO_ERROR
        ? DetourTransactionCommit() : (DetourTransactionAbort(), result);
    if (result == NO_ERROR && commit == NO_ERROR)
        trace_log("[PV_HOOK_POSTINIT_V3] observer installed; forwarding trampoline=%p; SongPack Init entry validation preserved",
            reinterpret_cast<void*>(g_monitor_pv_ctrl));
    else {
        trace_log("[PV_HOOK_POSTINIT_V3] observer installation failed attach=%ld commit=%ld; existing hook chain retained", result, commit);
        g_monitor_pv_ctrl = nullptr;
    }
}

} // namespace

extern "C" __declspec(dllexport) void PreInit() { log("PreInit"); }
extern "C" __declspec(dllexport) const char* SubCamera_GetBuildId() {
    return "ROOT1_MONITOR_CLOTH_CLEAN_20261213";
}
extern "C" __declspec(dllexport) void Init() {
    std::call_once(g_hook_once, install_hook);
}
extern "C" __declspec(dllexport) void PostInit() {
    log("PostInit");
    std::call_once(g_monitor_pv_hook_once, install_monitor_pv_observer);
    if (g_supported_executable.load(std::memory_order_acquire)) {
        std::vector<int> pvs;
        for (const auto& c : g_monitor_database)
            if (!c.enabled || c.db_activation) pvs.push_back(c.pv);
        owned_effect_dsc::install(g_executable_base, g_module, pvs);
    }
}
extern "C" __declspec(dllexport) void D3DInit(IDXGISwapChain* swap_chain,
    ID3D11Device*, ID3D11DeviceContext*) {
    if (g_supported_executable.load(std::memory_order_acquire))
        remember_dimensions(swap_chain);
}
extern "C" __declspec(dllexport) void OnFrame(IDXGISwapChain*) {
    if (g_supported_executable.load(std::memory_order_acquire))
        sync_sub_camera_session();
}
extern "C" __declspec(dllexport) void OnResize(IDXGISwapChain* swap_chain) {
    if (!g_supported_executable.load(std::memory_order_acquire))
        return;
    remember_dimensions(swap_chain);
    log("resize observed; native target recreation queued");
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        DisableThreadLibraryCalls(module);
    }
    return TRUE;
}
