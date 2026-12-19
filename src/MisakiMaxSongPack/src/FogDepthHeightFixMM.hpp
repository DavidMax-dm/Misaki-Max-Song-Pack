#pragma once

#include <Windows.h>
#include <dxgi.h>

#include <cstdint>

struct ID3D11DeviceContext;

namespace fog_depth_height_fix {

// Installs the early D3D11 device-creation hook. Safe to call more than once.
void initialize(HMODULE plugin_module);

// Covers the case where the game created its device before the DLL was loaded.
void ensure_device_hooks(IDXGISwapChain* swap_chain);

// Observe native END on the primary DSC controller after its dispatcher returns.
void on_native_dsc_finished(std::uintptr_t controller);

// Temporarily selects paired character-only fog shaders for one draw call.
bool begin_character_draw(ID3D11DeviceContext* context, const char* draw_kind);
void end_character_draw(ID3D11DeviceContext* context);

// Select fog on the native pair and unwind after the inner rim override.
class DrawScope {
    ID3D11DeviceContext* saved;
public:
    DrawScope(ID3D11DeviceContext* ctx, const char* kind)
        : saved(ctx && begin_character_draw(ctx,kind) ? ctx : nullptr) {}
    DrawScope(const DrawScope&) = delete;
    DrawScope& operator=(const DrawScope&) = delete;
    bool applied() const { return saved != nullptr; }
    ~DrawScope(){ if(saved) end_character_draw(saved); }
};
}
