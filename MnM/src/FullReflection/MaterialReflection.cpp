#include "StageScope.hpp"
#include "ReflectionDemand.hpp"
#include <Windows.h>
#include "ReflectionMipFilter.hpp"
#include <detours.h>
#include <toml.hpp>
#include <unordered_map>
#include <unordered_set>
#include <atomic>
#include <cstdio>
#include <charconv>
#include <mutex>
#include "MaterialReflectionCamera.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <vector>

namespace {
constexpr std::uintptr_t kManager = 0x17582d0;
constexpr std::uintptr_t kPrepareEnabled = 0x175921f;
constexpr std::uintptr_t kCountQueue = 0x45b450;
constexpr std::uintptr_t kGetShadow = 0x58c360;
constexpr std::uintptr_t kAddAnchor = 0x58c9f0;
constexpr std::size_t kAnchorVectors = 0x490;
constexpr std::size_t kVectorStride = 0x18;
constexpr std::size_t kMaxCharacters = 16;
constexpr std::array kMainTransparentQueues{1, 2, 22, 25, 28};

using ResetFn = void(*)();
using SubmitFn = void(*)(void*, int);
using InsertFn = void(*)(int, void*);
using PrepareFn = void(*)();
using CountFn = int(*)(int);
using GetShadowFn = void*(*)();
struct Position { float x, y, z; };
using AddAnchorFn = void(*)(void*, int, const Position*);

std::uintptr_t imageBase;
ResetFn resetOriginal;
SubmitFn submitOriginal;
InsertFn insertOriginal;
PrepareFn prepareOriginal;
using ReflectFn = void(*)(void*, void*);
using MaterialDraw = void(*)(void*, void*, const void*, void*);
// At the caller, camera is stored at [rsp+28h] before CALL. The
// callee reads it as argument 6 at entry [rsp+30h], not argument 5.
using MeshFn = void(*)(void*, void*, const void*, MaterialDraw, std::uintptr_t, const void*);
using RasterStateFn = void*(*)(int);
using MaterialSetupFn = void(*)(void*, void*, unsigned char, unsigned char);
using SetCameraFn = void(*)(void*, const void*);
using DeriveCameraFn = void(*)(void*);
using BindShadowFn = void(*)(void*, void*);
using DrawCategoryFn = void(*)(void*, int, const void*, int, int, std::uintptr_t,
                               std::uintptr_t, bool, int, bool);
using TargetBindFn = int(*)(void*, void*, int, bool);
using TargetInitFn = int(*)(void*, int, int, int, int, int, bool);
using TargetCtorFn = void(*)(void*);
using ViewportFn = void(*)(void*, int, int, int, int);
using BindRangeFn = void(*)(void*, int, int, const void*);
using SssCopyFn = void(*)(void*, void*, int, int, float, float, std::uintptr_t,
                          std::uintptr_t, const float*);
ReflectFn reflectOriginal;
MeshFn meshOriginal;
RasterStateFn rasterStateOriginal;
MaterialSetupFn materialSetupOriginal;
std::mutex characterMutex;
std::unordered_map<const void*, int> characterEntries;

struct MeshGeometry {
    std::uintptr_t vertices{};
    std::uintptr_t indices{};
    unsigned vertexOffset{};
    unsigned indexOffset{};
    unsigned indexCount{};

    bool operator==(const MeshGeometry&) const = default;
};

struct MainTransparentMesh {
    MeshGeometry geometry;
    int character;
};

struct TransparentMesh {
    void* mesh;
    const void* transform;
    MaterialDraw dispatch;
    std::uintptr_t nativeStackArgument;
    float depth;
};

struct ReflectionScope {
    void* context{};
    void* manager{};
    bool collectAlpha{};
    bool replayAlpha{};
    std::vector<MainTransparentMesh> mainTransparentMeshes;
    std::vector<TransparentMesh> transparentMeshes;
    bool sssAttempted{};
    bool sssPrepass{};
    void* privateSss{};
    void* nativeSss{};
    float sssStrength{};
    int width{};
    int height{};
};
thread_local ReflectionScope* currentReflection;
thread_local bool flipRasterizer;

struct Anchor { Position position{}; bool valid{}; };
using Group = std::array<Anchor, kMaxCharacters>;
thread_local std::array<Group, 2> submitted;
thread_local Anchor currentAnchor;
thread_local int currentCharacter = -1;

template<class T> T address(std::uintptr_t rva) {
    return reinterpret_cast<T>(imageBase + rva);
}

template<class T> T& field(void* object, std::size_t offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(object) + offset);
}

constexpr std::uintptr_t kReflectionTargetDescriptors = 0xc0cbd4;
constexpr std::uintptr_t kGetRenderTarget = 0x4d7ae0;
constexpr std::uintptr_t kTextureWidth = 0x5f0030;
constexpr std::uintptr_t kTextureHeight = 0x5f0050;
constexpr int kDefaultResolutionScale = 4;

int readResolutionScale(const std::filesystem::path& path) {
    std::ifstream config(path, std::ios::binary);
    if (!config) return kDefaultResolutionScale;
    try {
        const auto settings = toml::parse(config);
        const auto scale = settings["reflection"]["resolution_scale"];
        if (!scale) return kDefaultResolutionScale;
        const auto value = scale.value_exact<std::int64_t>();
        if (value && *value >= 1 && *value <= 4) return static_cast<int>(*value);
    } catch (const toml::parse_error&) {
        return kDefaultResolutionScale;
    }
    return kDefaultResolutionScale;
}

void* reflectionColor(int index) {
    auto* target = address<void*(*)(int)>(kGetRenderTarget)(index);
    return field<void*>(target, 8);
}

void configureReflectionTargets(int scale) {
    if (scale == 1) return;
    // Slots 1 and 2 are the reflection color/depth target and its blur scratch.
    // Change the dimensions before the engine allocates either target.
    constexpr std::int32_t native[2][5]{{512, 256, 0, 23, 27}, {512, 256, 0, 23, 0}};
    auto* descriptors = address<std::int32_t(*)[5]>(kReflectionTargetDescriptors);
    if (std::memcmp(descriptors, native, sizeof native) != 0) return;
    if (reflectionColor(0) || reflectionColor(1)) return;
    DWORD previousProtection{};
    if (!VirtualProtect(descriptors, sizeof native, PAGE_READWRITE, &previousProtection)) return;
    for (int index = 0; index < 2; ++index) {
        descriptors[index][0] = native[index][0] * scale;
        descriptors[index][1] = native[index][1] * scale;
    }
    DWORD temporaryProtection{};
    VirtualProtect(descriptors, sizeof native, previousProtection, &temporaryProtection);
}

// Authored HRC reflection allowlist, loaded once from this mod's PV database.
std::unordered_map<int, std::unordered_set<std::string>> hrcNames;
std::atomic<int> activeHrcPv{-1};
thread_local bool submittingHrc;
using HrcDrawFn = void(*)(void*, void*);
using PvCtrlFn = int32_t(*)(void*, float, int64_t);
HrcDrawFn hrcDrawOriginal;
PvCtrlFn hrcPvOriginal;
std::string hrcString(void* object, size_t offset) {
    auto* str = static_cast<char*>(object) + offset;
    const auto size = field<size_t>(str, 0x10), capacity = field<size_t>(str, 0x18);
    if (size == 0 || size > 1024 || size > capacity) return {};
    const char* text = capacity < 16 ? str : field<const char*>(str, 0);
    return text ? std::string(text, size) : std::string{};
}
int32_t hrcPvControl(void* pv, float dt, int64_t time) {
    activeHrcPv.store(pv ? field<int>(pv, 0x10) : -1, std::memory_order_relaxed);
    return hrcPvOriginal(pv, dt, time);
}
// Patch only the native caller, leaving pv_game::ctrl's entry signature intact.
void installHrcPvCaller() {
    auto* call=address<unsigned char*>(0x2684c9);
    if(call[0]!=0xe8) return;
    int32_t originalOffset{};std::memcpy(&originalOffset,call+1,4);
    if(call+5+originalOffset!=address<unsigned char*>(0x241df0)) return;
    DWORD allocation{};
    auto* thunk=static_cast<unsigned char*>(DetourAllocateRegionWithinJumpBounds(call,&allocation));
    if(!thunk)return;
    const auto displacement=reinterpret_cast<intptr_t>(thunk)-reinterpret_cast<intptr_t>(call+5);
    if(displacement<INT32_MIN || displacement>INT32_MAX){VirtualFree(thunk,0,MEM_RELEASE);return;}
    constexpr unsigned char jump[]{0xff,0x25,0,0,0,0};
    const auto target=reinterpret_cast<uintptr_t>(&hrcPvControl);
    std::memcpy(thunk,jump,6);std::memcpy(thunk+6,&target,8);
    DWORD old{};
    if(!VirtualProtect(thunk,14,PAGE_EXECUTE_READ,&old)){VirtualFree(thunk,0,MEM_RELEASE);return;}
    FlushInstructionCache(GetCurrentProcess(),thunk,14);
    if(!VirtualProtect(call,5,PAGE_EXECUTE_READWRITE,&old)){VirtualFree(thunk,0,MEM_RELEASE);return;}
    hrcPvOriginal=address<PvCtrlFn>(0x241df0);
    const auto relative=static_cast<int32_t>(displacement);
    std::memcpy(call+1,&relative,4);DWORD ignored{};VirtualProtect(call,5,old,&ignored);
    FlushInstructionCache(GetCurrentProcess(),call,5);
}
void drawHrc(void* object, void* auth) {
    const auto pv = hrcNames.find(activeHrcPv.load(std::memory_order_relaxed));
    const bool selected = object && stage_scope::character_enabled() && pv != hrcNames.end() &&
        (pv->second.contains(hrcString(object, 0x90)) || pv->second.contains(hrcString(object, 0xb0)));
    const bool previous = submittingHrc;
    submittingHrc = selected;
    if (selected) {
        auto& flags = field<unsigned>(object, 0x44);
        const auto saved = flags;
        flags = (flags & ~0x200u) | 0x100u;
        hrcDrawOriginal(object, auth);
        flags = saved;
    } else hrcDrawOriginal(object, auth);
    submittingHrc = previous;
}
void loadHrcNames() {
    HMODULE module{}; wchar_t filename[32768]{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&loadHrcNames), &module) || !GetModuleFileNameW(module, filename, 32768)) return;
    auto root = std::filesystem::path(filename).parent_path();
    for (int depth=0;depth<5 && !root.empty();++depth,root=root.parent_path()) {
        std::ifstream f(root / L"config.toml"); if (!f) continue;
        toml::table config; try { config=toml::parse(f); } catch (...) { continue; }
        if (!config.contains("include")) continue;
        std::vector<std::filesystem::path> roots;
        if (auto* includes=config["include"].as_array()) for (auto& value:*includes)
            if (auto path=value.value<std::string>()) roots.push_back(root/std::filesystem::u8path(*path));
        for (auto& path:roots) {
            std::ifstream db(path/L"rom"/L"mod_pv_db.txt"); std::string line;
            while (std::getline(db,line)) {
                constexpr std::string_view token=".pv_item_reflection.";
                if (!line.starts_with("pv_")) continue;
                const auto marker=line.find(token), equal=line.find('=');
                if(marker==std::string::npos || equal==std::string::npos || marker+token.size()>=equal) continue;
                int pv{}, index{};
                const auto id=std::from_chars(line.data()+3,line.data()+marker,pv);
                const auto number=std::from_chars(line.data()+marker+token.size(),line.data()+equal,index);
                if(id.ec!=std::errc{} || id.ptr!=line.data()+marker || number.ec!=std::errc{} || number.ptr!=line.data()+equal || pv<0 || index<0) continue;
                const auto consumed=equal+1;
                auto name=line.substr(consumed); const auto last=name.find_last_not_of(" \t\r");
                if(last==std::string::npos)continue;name.resize(last+1);
                const auto first=name.find_first_not_of(" \t");name.erase(0,first);
                if(!name.empty() && name.size()<=1024)hrcNames[pv].insert(name);
            }
        }
        return;
    }
}

using reflection_demand::reflectionEpochReady;
using reflection_demand::reflectionMainSeen;
using reflection_demand::reflectionReceiverPossible;
using reflection_demand::observeReflectionDemand;
void resetQueue() {
    reflectionEpochReady=true; reflectionMainSeen=false; reflectionReceiverPossible=false;
    submitted = {};
    { std::lock_guard lock(characterMutex); characterEntries.clear(); }
    resetOriginal();
}

void submitCharacter(void* character, int id) {
    const auto previousAnchor = currentAnchor;
    const int previousId = currentCharacter;
    currentCharacter = -1;
    if (character && id >= 0 && id < static_cast<int>(kMaxCharacters)) {
        const auto position = field<Position>(character, 0xa8);
        if (std::isfinite(position.x) && std::isfinite(position.y) && std::isfinite(position.z)) {
            currentAnchor = {position, true};
            currentCharacter = id;
        }
    }
    submitOriginal(character, id);
    currentCharacter = previousId;
    currentAnchor = previousAnchor;
}

void insertEntry(int category, void* object) {
    observeReflectionDemand(category,object);
    if (object && currentCharacter >= 0) {
        if (category == 4 || category == 5)
            submitted[category - 4][currentCharacter] = currentAnchor;
        if ((category >= 10 && category <= 15) ||
            std::find(kMainTransparentQueues.begin(), kMainTransparentQueues.end(), category) !=
                kMainTransparentQueues.end()) {
            std::lock_guard lock(characterMutex);
            characterEntries.emplace(static_cast<char*>(object) + 4, currentCharacter);
        }
    }
    if (object && submittingHrc) {
        std::lock_guard lock(characterMutex);
        characterEntries[static_cast<char*>(object) + 4] = 16;
    }
    insertOriginal(category, object);
}

void prepareShadows() {
    if (!stage_scope::character_enabled()) { prepareOriginal(); return; }
    auto* manager = address<char*>(kManager);
    auto* shadow = address<GetShadowFn>(kGetShadow)();
    if (!shadow || shadow != field<void*>(manager, 0x18) ||
        !field<unsigned char>(manager, 0xf50)) {
        prepareOriginal();
        return;
    }

    const auto count = address<CountFn>(kCountQueue);
    const std::array<int, 2> queueCounts{count(4), count(5)};
    if (queueCounts[0] <= 0 && queueCounts[1] <= 0) {
        prepareOriginal();
        return;
    }

    std::array<bool, 2> added{};
    auto add = address<AddAnchorFn>(kAddAnchor);
    for (int group = 0; group < 2; ++group) {
        const auto offset = kAnchorVectors + group * kVectorStride;
        if (queueCounts[group] <= 0 ||
            field<std::uintptr_t>(shadow, offset) != field<std::uintptr_t>(shadow, offset + 8))
            continue;
        for (const auto& anchor : submitted[group]) {
            if (!anchor.valid) continue;
            add(shadow, group, &anchor.position);
            added[group] = true;
        }
    }

    auto& enabled = *address<unsigned char*>(kPrepareEnabled);
    const auto saved = enabled;
    enabled = 1;
    prepareOriginal();
    enabled = saved;

    // The original preparation computes the matrices synchronously. Remove
    // only anchors we added, while retaining the engine's vector allocation.
    for (int group = 0; group < 2; ++group) {
        if (!added[group]) continue;
        const auto offset = kAnchorVectors + group * kVectorStride;
        field<std::uintptr_t>(shadow, offset + 8) = field<std::uintptr_t>(shadow, offset);
    }
}

// Native setup already binds IBL before the reflection pass. Use the
// completed native shadow resources and never bind the reflection RTV as an SRV.
constexpr std::uintptr_t kBindNativeShadows = 0x58f0b0;
constexpr std::uintptr_t kSetBatchCamera = 0x4d5090;
constexpr std::uintptr_t kDeriveProjectionView = 0x4ccfb0;
constexpr std::uintptr_t kNativeReflectionDraw = 0x462e00;
constexpr std::uintptr_t kNativeFastDraw = 0x462e80;
constexpr std::uintptr_t kNativeFullMaterialDraw = 0x4629c0;
// Both 4617FE and 46282E resolve this context bank by RIP-relative LEA.
constexpr std::uintptr_t kMaterialContext = 0x174d9e0;
constexpr unsigned kNoForcedShader = 0x3f;
// These are authored material IDs at material+8. The native renderer
// remaps them to its runtime shader table in 4D4360. In capture 10 the
// dark 3585-index leg mesh is authored 04, which resolves through 4D454D.
constexpr unsigned kAuthoredSkin = 0x04;
constexpr unsigned kAuthoredItem = 0x09;
constexpr std::size_t kSceneFramebufferSize = 0x67c;
// Verified against 4D5CC0 and 4D5F50, with Batch starting at render data +7FC.
constexpr std::size_t kAmbientDirectWeight = 0x9d8; // Batch cb2[29].w
constexpr std::size_t kSssBlendWeight = 0xa8c;      // Batch cb2[41].x
constexpr std::size_t kAlphaUpper = 0xa74;
constexpr std::size_t kAlphaLower = 0xa78;
constexpr std::size_t kAllowMaterialBlend = 0x42;
constexpr unsigned kMaterialAlphaCutout = 4;
constexpr int kNativeReflectionOpaqueQueue = 13;
constexpr int kNativeReflectionLastQueue = 10;
constexpr std::size_t kReflectionMode = 0xf5c;
constexpr std::uintptr_t kDrawCategory = 0x45b8d0;
constexpr std::uintptr_t kDrawQueues = 0x1705140;
constexpr std::size_t kDrawQueueBankSize = 0x18228;

struct DrawQueue {
    const char* entries;
    int count;
    int padding;
};
static_assert(sizeof(DrawQueue) == 0x10);

MeshGeometry meshGeometry(void* mesh) {
    auto* submesh = field<void*>(mesh, 0);
    auto* vertices = field<void*>(mesh, 0x30);
    auto* indices = field<void*>(mesh, 0x40);
    if (!submesh || !vertices || !indices) return {};
    return {field<std::uintptr_t>(vertices, 0), field<std::uintptr_t>(indices, 0),
            field<unsigned>(mesh, 0x38), field<unsigned>(submesh, 0x70),
            field<unsigned>(submesh, 0x3c)};
}

bool isMainTransparent(void* mesh, int character, const std::vector<MainTransparentMesh>& mainMeshes) {
    // Each pass builds a new draw record for the same geometry.
    const auto geometry = meshGeometry(mesh);
    return std::any_of(mainMeshes.begin(), mainMeshes.end(), [&](const MainTransparentMesh& entry) {
        return geometry == entry.geometry &&
               (character < 0 || entry.character < 0 || character == entry.character);
    });
}

void collectTransparentMeshes(const DrawQueue* queues, std::vector<MainTransparentMesh>& meshes) {
    std::lock_guard lock(characterMutex);
    // Native blended queues. Their cutout siblings are drawn with depth writes.
    for (const auto category : kMainTransparentQueues) {
        const auto& queue = queues[category];
        if (!queue.entries || queue.count <= 0 || queue.count > 0x1000) continue;
        for (int i = 0; i < queue.count; ++i) {
            void* object{};
            std::memcpy(&object, queue.entries + i * 0x18, sizeof object);
            if (!object) continue;
            auto* mesh = field<void*>(object, 0x48);
            if (!mesh) continue;
            const auto character = characterEntries.find(static_cast<char*>(object) + 4);
            const int id = character == characterEntries.end() ? -1 : character->second;
            const auto addMesh = [&](void* member) {
                if (member) {
                    const auto geometry = meshGeometry(member);
                    if (geometry.vertices && geometry.indices) meshes.push_back({geometry, id});
                }
            };
            switch (field<unsigned>(object, 0)) {
            case 0:
                addMesh(mesh);
                break;
            case 3:
                // Native grouped draw records contain up to 40 mesh pointers.
                const auto count = field<unsigned>(mesh, 0);
                if (count > 40) break;
                for (unsigned j = 0; j < count; ++j)
                    addMesh(field<void*>(mesh, 8 + j * sizeof(void*)));
                break;
            }
        }
    }
}

bool isSkinMaterial(unsigned shader) {
    return shader == kAuthoredSkin;
}

unsigned authoredMaterial(void* mesh) {
    if (!mesh) return 0;
    auto* material = field<void*>(mesh, 0x10);
    return material ? field<unsigned>(material, 8) : 0;
}

bool acceptsMaterial(void* mesh) {
    if (!mesh || field<void*>(mesh, 0x100)) return false;
    const float alpha = field<float>(mesh, 0x58);
    if (!std::isfinite(alpha) || alpha <= 0.f) return false;
    // Authored families explicitly mapped by the native material resolver
    // (4D4360).
    switch (authoredMaterial(mesh)) {
        case 1: case 2: case 3: case 4: case 5:
        case 7: case 8: case 9: case 0xa: case 0xb:
        case 0x16: case 0x17:
            return true;
        default:
            return false;
    }
}

bool needsAlphaBlend(void* mesh) {
    auto* material = field<void*>(mesh, 0x10);
    const auto flags = field<unsigned>(material, 0x3d4);
    // Same blend/cutout distinction as 460D60 and the regular mesh submitter.
    if (flags & (1u << 28)) return false;
    return field<float>(mesh, 0x58) < 1.f || ((flags & 3) && !(flags & kMaterialAlphaCutout));
}

bool usesAlphaCutout(void* mesh) {
    const auto flags = field<unsigned>(field<void*>(mesh, 0x10), 0x3d4);
    return (flags & kMaterialAlphaCutout) != 0;
}

float reflectedSortDepth(const void* reflectedCamera, Position center) {
    std::array<float, 4> viewZ{};
    std::memcpy(viewZ.data(), static_cast<const char*>(reflectedCamera) +
                material_reflection::kViewRows + 2 * sizeof(viewZ), sizeof(viewZ));
    const float depth = viewZ[0] * center.x + viewZ[1] * center.y + viewZ[2] * center.z + viewZ[3];
    return std::isfinite(depth) ? std::fabs(depth) : 0.f;
}

// The native full draw gets winding modes 0 (ordinary), 1 (reversed),
// and 2 (two-sided) through 4CED80. A reflection flips the first two.
void* reflectionRasterState(int mode) {
    return rasterStateOriginal(flipRasterizer && (mode == 0 || mode == 1) ? mode ^ 1 : mode);
}

// 4629C0 obtains this argument from the normal render pass's global
// material mode. During REFLECT the value is zero. 460EE0 then chooses
// simple_reflect unconditionally, ignoring the per-bank shader override.
void setupNativeMaterial(void* context, void* mesh, unsigned char useAuthoredMaterial,
                         unsigned char materialOption) {
    materialSetupOriginal(context, mesh, flipRasterizer ? 1 : useAuthoredMaterial, materialOption);
    if (!flipRasterizer || (currentReflection && currentReflection->sssPrepass)) return;
    auto* data = field<void*>(context, 0x10);
    if (currentReflection && currentReflection->privateSss) {
        field<float>(data, kSssBlendWeight) = currentReflection->sssStrength;
    } else {
        // A failed private pass falls back to analytic lighting for both
        // conventions instead of letting skin darken by sampling empty t16.
        field<float>(data, kAmbientDirectWeight) = 1.f;
        field<float>(data, kSssBlendWeight) = 0.f;
    }
    field<unsigned>(data, 0) |= 4;
}

// Inspect the SAME native manager used by CountQueue/pass_reflect on this thread.
// Submission and rendering can run on different threads; submission TLS is not authoritative.
void scanCurrentReflectionDemand() {
    reflectionEpochReady=false;reflectionMainSeen=false;reflectionReceiverPossible=false;
    reflection_demand::vetoCategory=reflection_demand::vetoKind=reflection_demand::vetoShader=-1;
    auto* manager=address<char**>(0x1148650)[0];
    if(!manager){reflectionReceiverPossible=true;return;}
    for(int category=0;category<34;++category){
        if(category>=4 && category<=19)continue;
        auto* list=manager+0x20+category*0x18;
        const auto expected=field<int>(list,0x10);
        if(expected<0 || expected>65536){reflectionReceiverPossible=true;return;}
        if(!expected)continue;
        auto* block=field<void*>(list,0);int visited=0,blocks=0;
        while(block && visited<expected){
            if(++blocks>4096){reflectionReceiverPossible=true;return;}
            const int count=field<int>(block,0);
            if(count<=0 || count>16 || count>expected-visited){reflectionReceiverPossible=true;return;}
            for(int i=0;i<count;++i){
                observeReflectionDemand(category,field<void*>(block,0x10+i*sizeof(void*)));
                if(reflectionReceiverPossible){reflectionEpochReady=true;return;}
            }
            visited+=count;block=field<void*>(block,8);
        }
        if(visited!=expected){reflectionReceiverPossible=true;return;}
    }
    reflectionEpochReady=true;
}

void renderReflection(void* context, void* manager) {
    ReflectionFilterInvalidate();
    if (!stage_scope::character_enabled()) { reflectOriginal(context, manager); return; }
    scanCurrentReflectionDemand();
    if (reflectionEpochReady && reflectionMainSeen && !reflectionReceiverPossible &&
        context && field<unsigned>(context,8)==0) return;
    ReflectionScope scope{context, manager};
    auto* previous = currentReflection;
    currentReflection = &scope;
    reflectOriginal(context, manager);
    if (scope.privateSss && scope.nativeSss && field<void*>(scope.nativeSss, 0x50))
        address<BindShadowFn>(0x5be630)(scope.nativeSss, context);
    currentReflection = previous;
}

class ScopedFullDraw {
    void* context_;
    void* uniforms_;
    void* state_;
    const void* sourceCamera_;
    unsigned dirty_{};
    float directWeight_{};
    float sssWeight_{};
    float alphaUpper_{};
    float alphaLower_{};
    std::array<std::uint32_t, 0x120 / sizeof(std::uint32_t)> flags_{};
    std::array<unsigned char, 12> drawState_{};
    std::array<float, 4> framebufferSize_{};
    bool previousWinding_;

public:
    ScopedFullDraw(void* context, void* uniforms, void* state, const void* sourceCamera)
        : context_(context), uniforms_(uniforms), state_(state), sourceCamera_(sourceCamera),
          previousWinding_(flipRasterizer) {
        // CPU scalar uniforms and the render bank's material mode bytes.
        std::memcpy(flags_.data(), uniforms_, sizeof flags_);
        std::memcpy(drawState_.data(), static_cast<char*>(state_) + 0x3c, drawState_.size());
        auto* data = field<void*>(context_, 0x10);
        dirty_ = field<unsigned>(data, 0);
        directWeight_ = field<float>(data, kAmbientDirectWeight);
        sssWeight_ = field<float>(data, kSssBlendWeight);
        alphaUpper_ = field<float>(data, kAlphaUpper);
        alphaLower_ = field<float>(data, kAlphaLower);
        std::memcpy(framebufferSize_.data(), static_cast<char*>(data) + kSceneFramebufferSize,
                    sizeof framebufferSize_);
        field<unsigned>(state_, 0x3c) = kNoForcedShader;
        field<unsigned>(uniforms_, 0xa8) = 0; // native shader must not mirror a second time
        field<unsigned>(uniforms_, 0x9c) = 0; // not the skin/SSS prepass
        field<unsigned>(uniforms_, 0x100) = 0; // do not sample the current reflection target
        flipRasterizer = true;
    }

    void setFramebufferSize(int width, int height) {
        auto* data = field<void*>(context_, 0x10);
        const std::array<float, 4> size{1.f / width, 1.f / height, 1.f / width, 1.f / height};
        std::memcpy(static_cast<char*>(data) + kSceneFramebufferSize, size.data(), sizeof size);
        field<unsigned>(data, 0) |= 2;
    }

    void setAlphaTest(bool blend) {
        auto* data = field<void*>(context_, 0x10);
        // 45B971 uses zero thresholds for blended materials. 45B981 uses
        // 0.5/0.1 for cutout, with blending off and depth writes on.
        field<unsigned char>(state_, kAllowMaterialBlend) = blend;
        field<unsigned>(uniforms_, 8) = 1;
        field<float>(data, kAlphaUpper) = blend ? 0.f : 0.5f;
        field<float>(data, kAlphaLower) = blend ? 0.f : 0.1f;
        field<unsigned>(data, 0) |= 4;
    }

    ~ScopedFullDraw() {
        flipRasterizer = previousWinding_;
        std::memcpy(uniforms_, flags_.data(), sizeof flags_);
        std::memcpy(static_cast<char*>(state_) + 0x3c, drawState_.data(), drawState_.size());
        address<SetCameraFn>(kSetBatchCamera)(context_, sourceCamera_);
        // The next native draw must upload restored scalar and scene data.
        auto* data = field<void*>(context_, 0x10);
        field<float>(data, kAmbientDirectWeight) = directWeight_;
        field<float>(data, kSssBlendWeight) = sssWeight_;
        field<float>(data, kAlphaUpper) = alphaUpper_;
        field<float>(data, kAlphaLower) = alphaLower_;
        std::memcpy(static_cast<char*>(data) + kSceneFramebufferSize, framebufferSize_.data(),
                    sizeof framebufferSize_);
        field<unsigned>(data, 0) |= dirty_ | 6;
    }

    ScopedFullDraw(const ScopedFullDraw&) = delete;
    ScopedFullDraw& operator=(const ScopedFullDraw&) = delete;
};

struct PrivateSssTargets {
    alignas(16) std::array<std::byte, 0x40> source{};
    alignas(16) std::array<std::byte, 0x120> filter{};
    bool constructed{};
    int width{};
    int height{};

    void* filterTarget(std::size_t offset) { return filter.data() + offset; }

    bool ensure(int newWidth, int newHeight) {
        if (width == newWidth && height == newHeight) return true;
        const auto construct = address<TargetCtorFn>(0x4dab30);
        const auto reset = address<TargetCtorFn>(0x4db080);
        if (!constructed) {
            construct(source.data());
            for (const auto offset : {0x08, 0x48, 0x88, 0xc8}) construct(filterTarget(offset));
            constructed = true;
        } else {
            reset(source.data());
            for (const auto offset : {0x08, 0x48, 0x88}) reset(filterTarget(offset));
        }
        width = height = 0;
        const auto init = address<TargetInitFn>(0x4dabd0);
        if (init(source.data(), newWidth, newHeight, 0, 0x17, 0x1b, false) < 0 ||
            init(filterTarget(0x08), 640, 360, 0, 0x17, 0x1b, false) < 0 ||
            init(filterTarget(0x48), 320, 180, 0, 0x17, 0, false) < 0 ||
            init(filterTarget(0x88), 320, 180, 0, 0x17, 0, false) < 0)
            return false;
        width = newWidth;
        height = newHeight;
        return true;
    }
};

std::array<PrivateSssTargets, 4> sssTargets;

void bindReflectedShadows(ReflectionScope& scope) {
    if (auto* shadow = scope.manager ? field<void*>(scope.manager, 0x18) : nullptr;
        shadow && field<int>(shadow, 0x5ac) > 0 && field<unsigned char>(shadow, 0x5b2)) {
        address<BindShadowFn>(kBindNativeShadows)(shadow, scope.context);
    }
}

bool deriveReflectedCamera(void* data, const void* camera, void* output) {
    std::array<float, 4> plane{};
    std::memcpy(plane.data(), static_cast<char*>(data) + 0x69c, sizeof plane);
    if (!material_reflection::buildCamera(camera, plane, output)) return false;
    address<DeriveCameraFn>(kDeriveProjectionView)(output);
    return material_reflection::validProjectionView(output);
}

using BindStateFn = void(*)(void*, const void*);

struct PipelineStateHandles {
    // These are raw handles in the native command recorder, not addresses
    // into the game's state tables. The setters synchronously copy *handle.
    std::uintptr_t rasterizer{};
    std::uintptr_t depth{};
    std::uintptr_t blend{};

    static PipelineStateHandles capture(void* recorder) {
        return {field<std::uintptr_t>(recorder, 0x870),
                field<std::uintptr_t>(recorder, 0x880),
                field<std::uintptr_t>(recorder, 0x890)};
    }

    void restore(void* context, BindStateFn setRasterizer, BindStateFn setDepth,
                 BindStateFn setBlend) const {
        setRasterizer(context, &rasterizer);
        setDepth(context, &depth);
        setBlend(context, &blend);
    }
};

void prepareReflectionSss(ReflectionScope& scope, const void* camera) {
    scope.sssAttempted = true;
    const auto count = address<CountFn>(kCountQueue);
    if (count(19) <= 0 || (count(0xd) <= 0 && count(0xa) <= 0 && count(0xe) <= 0)) return;

    auto* context = scope.context;
    auto* recorder = field<void*>(context, 0);
    auto* data = field<void*>(context, 0x10);
    auto* uniforms = field<void*>(context, 0x18);
    const unsigned bank = field<unsigned>(context, 8);
    if (!recorder || !data || !uniforms || bank >= sssTargets.size()) return;

    auto* nativeSss = address<GetShadowFn>(0x5bda20)();
    if (!nativeSss || !field<unsigned char>(nativeSss, 0) ||
        !field<unsigned char>(nativeSss, 1)) return;
    auto* helper = field<void*>(nativeSss, 0x118);
    if (!helper || !field<void*>(helper, 0) || !field<void*>(helper, 0x10) ||
        !field<void*>(helper, 0x20) || !field<void*>(helper, 0x28)) return;

    auto* reflectTarget = address<void*(*)(int)>(kGetRenderTarget)(0);
    if (!reflectTarget || !field<void*>(reflectTarget, 0x38)) return;
    auto* reflectColor = field<void*>(reflectTarget, 8);
    if (!reflectColor) return;
    const float quality = address<float(*)()>(0x2c2260)();
    if (!std::isfinite(quality) || quality <= 0.f || quality > 1.f) return;
    const int width = static_cast<int>(address<int(*)(void*)>(kTextureWidth)(reflectColor) * quality);
    const int height = static_cast<int>(address<int(*)(void*)>(kTextureHeight)(reflectColor) * quality);
    if (width <= 0 || height <= 0 || width > 8192 || height > 8192) return;

    alignas(16) std::array<std::byte, material_reflection::kCameraSize> reflectedCamera{};
    if (!deriveReflectedCamera(data, camera, reflectedCamera.data())) return;
    auto& targets = sssTargets[bank];
    if (!targets.ensure(width, height)) return;
    auto* sourceTexture = field<char*>(targets.source.data(), 8);
    if (!sourceTexture || !field<void*>(targets.filterTarget(0x48), 8) ||
        !field<void*>(targets.filterTarget(0x08), 0x38)) return;

    auto* state = address<char*>(kMaterialContext + bank * 32);
    const auto bind = address<TargetBindFn>(0x4db120);
    const auto viewport = address<ViewportFn>(0x2bfca0);
    const auto setBlend = address<BindStateFn>(0x2c0150);
    const auto opaqueBlend = address<const void*(*)(int, int, int, int, int, int)>(0x4cecc0)(
        0, 2, 3, 2, 3, 0);
    const auto savedPipeline = PipelineStateHandles::capture(recorder);
    ScopedFullDraw settings(context, uniforms, state, camera);
    if (bind(targets.source.data(), context, 0, true) < 0) return;

    scope.sssPrepass = true;
    address<void(*)(void*, const char*)>(0x2c0480)(context, "ReflectChara: mirrored SSS prepass and filters");
    viewport(context, 0, 0, width, height);
    address<void(*)(void*, unsigned char, float, bool)>(0x2bfd50)(context, 0, 0.f, true);
    setBlend(context, opaqueBlend);
    address<SetCameraFn>(kSetBatchCamera)(context, reflectedCamera.data());
    bindReflectedShadows(scope);
    address<void(*)(void*, const char*)>(0x460ad0)(context, "SSS_SKIN");
    address<DrawCategoryFn>(kDrawCategory)(context, 19, reflectedCamera.data(),
                                            0, -1, 0, 0, true, -1, true);

    bool filtered = false;
    if (bind(targets.filterTarget(0x08), context, 0, false) >= 0) {
        viewport(context, 0, 0, 640, 360);
        address<BindRangeFn>(0x2c0050)(context, 0, 1, sourceTexture + 0x28);
        address<BindRangeFn>(0x2c00b0)(context, 0, 1, helper);
        address<SetCameraFn>(0x2bfec0)(context, static_cast<char*>(helper) + 0x20);
        address<SetCameraFn>(0x2bffe0)(context, static_cast<char*>(helper) + 0x28);
        constexpr float copyColor[4]{1.f, 1.f, 1.f, 1.f};
        address<SssCopyFn>(0x5bd0c0)(helper, context, width, height, 1.f, 1.f, 0, 0, copyColor);
        field<void*>(targets.filter.data(), 0x118) = helper;
        targets.filter[0] = std::byte{1};
        targets.filter[2] = std::byte{0}; // the native first copy is already done
        address<BindShadowFn>(0x5be2b0)(targets.filter.data(), context);
        filtered = true;
    }
    address<void(*)(void*)>(0x2c0590)(context);
    scope.sssPrepass = false;

    // Original color/depth target and its viewport, with no clear.
    const bool restored = bind(reflectTarget, context, 0, false) >= 0;
    viewport(context, 0, 0, width, height);
    savedPipeline.restore(context, address<BindStateFn>(0x2c0110),
                          address<BindStateFn>(0x2c0130), setBlend);
    if (filtered && restored) {
        scope.privateSss = targets.filter.data();
        scope.nativeSss = nativeSss;
        scope.width = width;
        scope.height = height;
        const float strength = field<float>(helper, 0x64);
        scope.sssStrength = std::isfinite(strength) && strength >= 0.f && strength <= 1.f
                                ? strength : 0.6f;
        address<BindShadowFn>(0x5be630)(scope.privateSss, context);
    }
}

void drawMesh(void* context, void* mesh, const void* transform, MaterialDraw dispatch,
              std::uintptr_t nativeStackArgument, const void* camera) {
    auto* scope = currentReflection;
    const bool nativeCheap = dispatch == address<MaterialDraw>(kNativeReflectionDraw) ||
                            dispatch == address<MaterialDraw>(kNativeFastDraw);
    if (!scope || scope->sssPrepass || context != scope->context || !nativeCheap || !camera) {
        meshOriginal(context, mesh, transform, dispatch, nativeStackArgument, camera);
        return;
    }
    int character = -1;
    {
        std::lock_guard lock(characterMutex);
        if (const auto entry = characterEntries.find(transform); entry != characterEntries.end())
            character = entry->second;
    }
    const unsigned shader = authoredMaterial(mesh);
    const bool item = shader == kAuthoredItem;
    if (character < 0 && !item) {
        meshOriginal(context, mesh, transform, dispatch, nativeStackArgument, camera);
        return;
    }

    if (!acceptsMaterial(mesh)) {
        meshOriginal(context, mesh, transform, dispatch, nativeStackArgument, camera);
        return;
    }

    const auto bank = field<unsigned>(context, 8);
    auto* data = field<void*>(context, 0x10);
    auto* uniforms = field<void*>(context, 0x18);
    alignas(16) std::array<std::byte, material_reflection::kCameraSize> reflectedCamera{};
    // The original reflection call sites pass RenderManager::camera.
    // Leave any other camera supplied by another renderer on its native path.
    if (!scope->manager || camera != static_cast<const char*>(scope->manager) + 0x1220 ||
        !data || !uniforms || bank >= 4 ||
        !deriveReflectedCamera(data, camera, reflectedCamera.data())) {
        meshOriginal(context, mesh, transform, dispatch, nativeStackArgument, camera);
        return;
    }

    if (scope->collectAlpha &&
        (isMainTransparent(mesh, character, scope->mainTransparentMeshes) || needsAlphaBlend(mesh))) {
        // 45DD90 uses the same mesh center as the native translucent sort.
        Position center{};
        auto* geometry = field<void*>(mesh, 0);
        if (geometry && (field<int>(mesh, 0x20) <= 0 || !field<unsigned>(geometry, 0x20) ||
                         field<void*>(mesh, 0x28))) {
            address<void(*)(const void*, void*, Position*)>(0x45dd90)(transform, mesh, &center);
        }
        scope->transparentMeshes.push_back(
            {mesh, transform, dispatch, nativeStackArgument, reflectedSortDepth(reflectedCamera.data(), center)});
        return;
    }

    if (!scope->sssAttempted && dispatch == address<MaterialDraw>(kNativeReflectionDraw))
        prepareReflectionSss(*scope, camera);

    auto* state = address<char*>(kMaterialContext + bank * 32);
    ScopedFullDraw settings(context, uniforms, state, camera);
    const bool cutout = !scope->replayAlpha && usesAlphaCutout(mesh);
    const auto setDepth = address<BindStateFn>(0x2c0130);
    std::uintptr_t previousDepth{};
    if (scope->replayAlpha || cutout) settings.setAlphaTest(scope->replayAlpha);
    if (cutout) {
        previousDepth = field<std::uintptr_t>(field<void*>(context, 0), 0x880);
        setDepth(context, address<const void*(*)(int, int)>(0x4ced20)(2, 1));
    }
    address<SetCameraFn>(kSetBatchCamera)(context, reflectedCamera.data());
    bindReflectedShadows(*scope);
    if (scope->privateSss) {
        settings.setFramebufferSize(scope->width, scope->height);
        address<BindShadowFn>(0x5be630)(scope->privateSss, context);
    }
    const bool skin = isSkinMaterial(shader);
    address<void(*)(void*, const char*)>(0x2c0480)(context,
        scope->replayAlpha ? "ReflectChara: authored translucent V14" :
        cutout ? "ReflectChara: authored cutout V14" :
        item ? "ReflectChara: authored ITEM V14" :
        skin ? "ReflectChara: authored skin V14" : "ReflectChara: authored character V14");
    meshOriginal(context, mesh, transform, address<MaterialDraw>(kNativeFullMaterialDraw),
                 nativeStackArgument, reflectedCamera.data());
    address<void(*)(void*)>(0x2c0590)(context);
    if (cutout) setDepth(context, &previousDepth);
}

void drawReflectionCategory(void* context, int category, const void* camera, int start, int count,
                            std::uintptr_t arg6, std::uintptr_t arg7, bool material, int alpha, bool depth) {
    auto* scope = currentReflection;
    const bool reflectedQueue = scope && scope->manager && context == scope->context &&
                                camera == static_cast<const char*>(scope->manager) + 0x1220 &&
                                !scope->sssPrepass;
    const bool collect = reflectedQueue && field<void*>(context, 0);
    if (collect) {
        const auto bank = field<unsigned>(context, 8);
        if (category == kNativeReflectionOpaqueQueue && bank < 4) {
            const auto* queues = address<const DrawQueue*>(kDrawQueues + bank * kDrawQueueBankSize);
            collectTransparentMeshes(queues, scope->mainTransparentMeshes);
        }
        scope->collectAlpha = true;
    }
    address<DrawCategoryFn>(kDrawCategory)(context, category, camera, start, count,
                                           arg6, arg7, material, alpha, depth);
    if (collect) scope->collectAlpha = false;
    if (!reflectedQueue || scope->transparentMeshes.empty()) return;
    // Mode 2 has two more native reflection queues before the blur.
    const bool extended = field<int>(scope->manager, kReflectionMode) == 2;
    if (category != (extended ? kNativeReflectionLastQueue : kNativeReflectionOpaqueQueue)) return;

    std::stable_sort(scope->transparentMeshes.begin(), scope->transparentMeshes.end(),
                     [](const TransparentMesh& a, const TransparentMesh& b) { return a.depth > b.depth; });
    const auto savedPipeline = PipelineStateHandles::capture(field<void*>(context, 0));
    const auto setDepth = address<BindStateFn>(0x2c0130);
    // Match the regular translucent queues: reverse-Z test with depth writes off.
    setDepth(context, address<const void*(*)(int, int)>(0x4ced20)(1, 1));
    scope->replayAlpha = true;
    for (const auto& entry : scope->transparentMeshes)
        drawMesh(context, entry.mesh, entry.transform, entry.dispatch, entry.nativeStackArgument, camera);
    scope->replayAlpha = false;
    scope->transparentMeshes.clear();
    savedPipeline.restore(context, address<BindStateFn>(0x2c0110), setDepth, address<BindStateFn>(0x2c0150));
}

void installAlphaCalls() {
    // pass_reflect invokes these queues before its native blur. Several other
    // passes and DLLs call the shared draw entry, so keep that entry intact.
    constexpr std::array<std::uintptr_t, 3> sites{0x4d97af, 0x4d9821, 0x4d98b4};
    for (const auto site : sites) {
        auto* call = address<const unsigned char*>(site);
        std::int32_t displacement{};
        std::memcpy(&displacement, call + 1, sizeof displacement);
        if (*call != 0xe8 || std::int64_t(site + 5) + displacement != std::int64_t(kDrawCategory))
            return;
    }

    DWORD allocationSize{};
    auto* thunk = static_cast<unsigned char*>(
        DetourAllocateRegionWithinJumpBounds(address<void*>(sites[0]), &allocationSize));
    if (!thunk) return;
    // Jump without touching the category arguments or its return address.
    constexpr unsigned char jump[]{0xff, 0x25, 0, 0, 0, 0};
    const auto target = reinterpret_cast<std::uintptr_t>(&drawReflectionCategory);
    DWORD oldThunkProtection{};
    if (!VirtualProtect(thunk, sizeof jump + sizeof target, PAGE_READWRITE, &oldThunkProtection)) {
        VirtualFree(thunk, 0, MEM_RELEASE);
        return;
    }
    std::memcpy(thunk, jump, sizeof jump);
    std::memcpy(thunk + sizeof jump, &target, sizeof target);

    std::array<std::int32_t, sites.size()> displacements{};
    for (std::size_t i = 0; i < sites.size(); ++i) {
        const auto difference = reinterpret_cast<std::intptr_t>(thunk) -
                                static_cast<std::intptr_t>(imageBase + sites[i] + 5);
        if (difference < std::numeric_limits<std::int32_t>::min() ||
            difference > std::numeric_limits<std::int32_t>::max()) {
            VirtualFree(thunk, 0, MEM_RELEASE);
            return;
        }
        displacements[i] = static_cast<std::int32_t>(difference);
    }

    auto* firstCall = address<unsigned char*>(sites.front());
    constexpr auto patchSize = sites.back() + 5 - sites.front();
    DWORD oldCodeProtection{};
    if (!VirtualProtect(thunk, sizeof jump + sizeof target, PAGE_EXECUTE_READ, &oldThunkProtection) ||
        !FlushInstructionCache(GetCurrentProcess(), thunk, sizeof jump + sizeof target) ||
        !VirtualProtect(firstCall, patchSize, PAGE_EXECUTE_READWRITE, &oldCodeProtection)) {
        VirtualFree(thunk, 0, MEM_RELEASE);
        return;
    }
    for (std::size_t i = 0; i < sites.size(); ++i)
        std::memcpy(address<void*>(sites[i] + 1), &displacements[i], sizeof displacements[i]);

    DWORD temporaryProtection{};
    VirtualProtect(firstCall, patchSize, oldCodeProtection, &temporaryProtection);
    FlushInstructionCache(GetCurrentProcess(), firstCall, patchSize);
}

template<class T> LONG attach(T& original, std::uintptr_t rva, T hook) {
    original = address<T>(rva);
    return DetourAttach(reinterpret_cast<PVOID*>(&original), reinterpret_cast<PVOID>(hook));
}
}

void ReceiverInit();
bool MnMReflectionInit() {
    if (GetModuleHandleW(L"FullReflection.dll")) {
        OutputDebugStringA("[MnM] standalone FullReflection present, skipping embedded reflection.");
        return false;
    }
    imageBase = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    auto* dos = address<IMAGE_DOS_HEADER*>(0);
    auto* pe = address<IMAGE_NT_HEADERS64*>(dos->e_lfanew);
    constexpr unsigned char prepareSignature[]{0x48, 0x81, 0xec, 0xa8, 0, 0, 0};
    if (pe->FileHeader.TimeDateStamp != 0x635b31ab ||
        pe->OptionalHeader.SizeOfImage != 0x23e73000 ||
        std::memcmp(address<void*>(0x4d8e30), prepareSignature, sizeof prepareSignature) != 0) {
        return false;
    }

    constexpr unsigned char reflectSignature[]{0x48, 0x89, 0x5c, 0x24, 0x18};
    constexpr unsigned char drawSignature[]{0x40, 0x53, 0x55, 0x56, 0x57, 0x41};
    constexpr unsigned char rasterSignature[]{0x48, 0x63, 0xc1, 0x48, 0x8d, 0x0d};
    constexpr unsigned char materialSetupSignature[]{0x44, 0x88, 0x4c, 0x24, 0x20,
                                                      0x44, 0x88, 0x44, 0x24, 0x18};
    const auto* reflectionEntry = address<const unsigned char*>(0x4d9590);
    const bool chainedReflection = reflectionEntry[0] == 0xe9 ||
        (reflectionEntry[0] == 0xff && reflectionEntry[1] == 0x25);
    if ((!chainedReflection && std::memcmp(reflectionEntry, reflectSignature, sizeof reflectSignature)) ||
        std::memcmp(address<void*>(0x45bde0), drawSignature, sizeof drawSignature) ||
        std::memcmp(address<void*>(0x4ced80), rasterSignature, sizeof rasterSignature) ||
        std::memcmp(address<void*>(0x460ee0), materialSetupSignature, sizeof materialSetupSignature)) {
        return false;
    }

    loadHrcNames();
    LONG error = DetourTransactionBegin();
    if (error != NO_ERROR) return false;
    error = DetourUpdateThread(GetCurrentThread());
    if (!hrcNames.empty()) {
        if (!error) error = attach(hrcDrawOriginal, 0x2dfc00, drawHrc);

    }
    if (!error) error = attach(resetOriginal, 0x45a930, resetQueue);
    if (!error) error = attach(submitOriginal, 0x4e0d40, submitCharacter);
    if (!error) error = attach(insertOriginal, 0x45d3f0, insertEntry);
    if (!error) error = attach(prepareOriginal, 0x4d8e30, prepareShadows);
    if (!error) error = attach(reflectOriginal, 0x4d9590, renderReflection);
    if (!error) error = attach(meshOriginal, 0x45bde0, drawMesh);
    if (!error) error = attach(rasterStateOriginal, 0x4ced80, reflectionRasterState);
    if (!error) error = attach(materialSetupOriginal, 0x460ee0, setupNativeMaterial);
    if (error) {
        DetourTransactionAbort();
        return false;
    }
    if (DetourTransactionCommit() != NO_ERROR) return false;

    stage_scope::initialize();
    ReceiverInit();
    int resolutionScale = kDefaultResolutionScale;
    HMODULE module{};
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&imageBase), &module)) {
        wchar_t modulePath[MAX_PATH];
        const auto length = GetModuleFileNameW(module, modulePath, MAX_PATH);
        if (length && length < MAX_PATH) {
            const auto configPath = std::filesystem::path(modulePath).parent_path() / L"config.toml";
            resolutionScale = readResolutionScale(configPath);
        }
    }
    configureReflectionTargets(resolutionScale);
    installAlphaCalls();
    if (!hrcNames.empty()) installHrcPvCaller();
    return true;
}
