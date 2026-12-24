#pragma once
#include <cstdint>
struct IDXGISwapChain;
struct ID3D11Device;
struct ID3D11DeviceContext;
namespace eye_highlight {
void begin_frame(int pv);
void collect_slots(void* game);
void observe(std::uint32_t object,int slot);
void clear_keys();
void add_key(std::int32_t tick,int slot,int tenths);
void sort_keys();
void evaluate(std::int32_t tick,bool playing);
void post_initialize();
void gpu_initialize(ID3D11Device* device,ID3D11DeviceContext* context);
void on_frame(IDXGISwapChain* chain);
}
