#include "StageScope.hpp"
#include <wrl/client.h>
#include <Windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <detours.h>
#include <toml.hpp>

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <vector>

#include "Shaders.generated.hpp"
#include "ReflectionMipFilter.hpp"

namespace {
using CreateDevice = decltype(&D3D11CreateDeviceAndSwapChain);
using CreateVS = HRESULT(STDMETHODCALLTYPE*)(ID3D11Device*, const void*, SIZE_T,
    ID3D11ClassLinkage*, ID3D11VertexShader**);
using CreatePS = HRESULT(STDMETHODCALLTYPE*)(ID3D11Device*, const void*, SIZE_T,
    ID3D11ClassLinkage*, ID3D11PixelShader**);
CreateDevice originalDevice{};
CreateVS originalVS{};
CreatePS originalPS{};
std::vector<std::vector<unsigned char>> compiled;
std::mutex installMutex;
bool ready{};
bool deviceHooks{};
std::atomic<unsigned> replacements{};

float parameter(const toml::table& settings, const char* name, float fallback,
    float minimum, float maximum) {
    const float value = settings["receiver"][name].value_or(fallback);
    return std::isfinite(value) && value >= minimum && value <= maximum ? value : fallback;
}

bool prepareShaders() {
    HMODULE module{};
    wchar_t path[MAX_PATH]{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&compiled), &module))
        return false;
    const auto length = GetModuleFileNameW(module, path, MAX_PATH);
    if (!length || length >= MAX_PATH)
        return false;
    toml::table settings;
    std::ifstream input(std::filesystem::path(path).parent_path() / L"config.toml");
    if (input) {
        try { settings = toml::parse(input); }
        catch (const toml::parse_error&) { return false; }
    }
    const bool linearFloor=settings["receiver"]["linear_floor"].value_or(true);
    char f0[32], strength[32], roughness[32], probeX[32], probeY[32], probeZ[32], probeRadius[32];
    sprintf_s(f0, "%.9f", parameter(settings, "f0", .04f, 0.f, 1.f));
    sprintf_s(strength, "%.9f", parameter(settings, "strength", 1.f, 0.f, 2.f));
    sprintf_s(roughness, "%.9f", parameter(settings, "roughness_scale", 1.f, 0.f, 2.f));
    sprintf_s(probeX, "%.9f", parameter(settings,"probe_x",0.f,-100000.f,100000.f));
    sprintf_s(probeY, "%.9f", parameter(settings,"probe_y",0.f,-100000.f,100000.f));
    sprintf_s(probeZ, "%.9f", parameter(settings,"probe_z",0.f,-100000.f,100000.f));
    sprintf_s(probeRadius, "%.9f", parameter(settings,"probe_radius",0.f,0.f,100000.f));
    D3D_SHADER_MACRO macros[]{
        {"RECEIVER_LINEAR_WORKING", "0"}, {"RECEIVER_F0", f0}, {"RECEIVER_STRENGTH", strength},
        {"RECEIVER_ROUGHNESS", roughness}, {"RECEIVER_PROBE_X",probeX}, {"RECEIVER_PROBE_Y",probeY}, {"RECEIVER_PROBE_Z",probeZ}, {"RECEIVER_PROBE_RADIUS",probeRadius}, {nullptr, nullptr}};
    for (const auto& shader : kShaders) {
        macros[0].Definition=linearFloor && (shader.vertex || !std::strstr(shader.source,"TextureCube")) ? "1" : "0";
        ID3DBlob* code{};
        ID3DBlob* errors{};
        const auto hr = D3DCompile(shader.source, std::strlen(shader.source),
            "ReceiverMaterial", macros, nullptr, "main",
            shader.vertex ? "vs_5_0" : "ps_5_0",
            D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &code, &errors);
        if (errors) errors->Release();
        if (FAILED(hr)) {
            compiled.clear();
            return false;
        }
        const auto* begin = static_cast<const unsigned char*>(code->GetBufferPointer());
        compiled.emplace_back(begin, begin + code->GetBufferSize());
        code->Release();
    }
    ReflectionFilterConfigureLinearFloor(linearFloor);
    return true;
}

const std::vector<unsigned char>* replacement(const void* bytes, size_t size, bool vertex) {
    bool candidate = false;
    for (const auto& shader : kShaders)
        candidate |= shader.vertex == vertex && shader.size == size;
    if (!candidate || !bytes) return nullptr;
    unsigned long long hash = 0xcbf29ce484222325ULL;
    const auto* begin = static_cast<const unsigned char*>(bytes);
    for (size_t i = 0; i < size; ++i) hash = (hash ^ begin[i]) * 0x100000001b3ULL;
    for (size_t i = 0; i < std::size(kShaders); ++i)
        if (kShaders[i].hash == hash && kShaders[i].size == size &&
            kShaders[i].vertex == vertex) return &compiled[i];
    return nullptr;
}

HRESULT STDMETHODCALLTYPE createVS(ID3D11Device* device, const void* bytes, SIZE_T size,
    ID3D11ClassLinkage* linkage, ID3D11VertexShader** result) {
    if (result && stage_scope::replacement_available()) if (const auto* code = replacement(bytes, size, true)) {
        Microsoft::WRL::ComPtr<ID3D11VertexShader> native;
        auto hr = originalVS(device, bytes, size, linkage, &native);
        if (FAILED(hr)) return hr;
        hr = originalVS(device, code->data(), code->size(), linkage, result);
        if (FAILED(hr)) { *result=native.Detach(); return S_OK; }
        stage_scope::register_shader(native.Get(), *result, true);
        ++replacements;
        return hr;
    }
    return originalVS(device, bytes, size, linkage, result);
}

HRESULT STDMETHODCALLTYPE createPS(ID3D11Device* device, const void* bytes, SIZE_T size,
    ID3D11ClassLinkage* linkage, ID3D11PixelShader** result) {
    if (result && stage_scope::replacement_available()) if (const auto* code = replacement(bytes, size, false)) {
        Microsoft::WRL::ComPtr<ID3D11PixelShader> native;
        auto hr = originalPS(device, bytes, size, linkage, &native);
        if (FAILED(hr)) return hr;
        hr = originalPS(device, code->data(), code->size(), linkage, result);
        if (FAILED(hr)) { *result=native.Detach(); return S_OK; }
        stage_scope::register_shader(native.Get(), *result, false);
        ++replacements;
        ReflectionFilterTrack(*result, std::strstr(kShaders[code-compiled.data()].source,"TextureCube") != nullptr);
        return hr;
    }
    return originalPS(device, bytes, size, linkage, result);
}

void hookDevice(ID3D11Device* device) {
    std::lock_guard lock(installMutex);
    if (!ready || deviceHooks || !device) return;
    auto** table = *reinterpret_cast<void***>(device);
    originalVS = reinterpret_cast<CreateVS>(table[12]);
    originalPS = reinterpret_cast<CreatePS>(table[15]);
    if (DetourTransactionBegin() != NO_ERROR) return;
    LONG error = DetourUpdateThread(GetCurrentThread());
    if (!error) error = DetourAttach(reinterpret_cast<PVOID*>(&originalVS), reinterpret_cast<PVOID>(createVS));
    if (!error) error = DetourAttach(reinterpret_cast<PVOID*>(&originalPS), reinterpret_cast<PVOID>(createPS));
    if (error) { DetourTransactionAbort(); return; }
    deviceHooks = DetourTransactionCommit() == NO_ERROR;
    if (deviceHooks) { ReflectionFilterInit(device); stage_scope::hook_context(device); }
}

HRESULT WINAPI createDevice(IDXGIAdapter* adapter, D3D_DRIVER_TYPE driver,
    HMODULE software, UINT flags, const D3D_FEATURE_LEVEL* levels, UINT count,
    UINT sdk, const DXGI_SWAP_CHAIN_DESC* description, IDXGISwapChain** swap,
    ID3D11Device** device, D3D_FEATURE_LEVEL* level, ID3D11DeviceContext** context) {
    const auto hr = originalDevice(adapter, driver, software, flags, levels, count,
        sdk, description, swap, device, level, context);
    if (SUCCEEDED(hr) && device) hookDevice(*device);
    return hr;
}
}

void ReceiverInit() {
    ready = prepareShaders();
    if (!ready) return;
    originalDevice = reinterpret_cast<CreateDevice>(
        GetProcAddress(GetModuleHandleW(L"d3d11.dll"), "D3D11CreateDeviceAndSwapChain"));
    if (!originalDevice || DetourTransactionBegin() != NO_ERROR) return;
    LONG error = DetourUpdateThread(GetCurrentThread());
    if (!error) error = DetourAttach(reinterpret_cast<PVOID*>(&originalDevice), reinterpret_cast<PVOID>(createDevice));
    if (error) DetourTransactionAbort();
    else DetourTransactionCommit();
}

void MnMReflectionDevice(IDXGISwapChain*, ID3D11Device* device,
    ID3D11DeviceContext*) {
    hookDevice(device);
}

extern "C" __declspec(dllexport) unsigned ReceiverMaterial_GetReplacementCount() {
    return replacements.load();
}
