#pragma once
#include <windows.h>
#include <dxgi.h>
namespace integrated_sub {
void init(HMODULE);
void post_init();
void observe(void*);
void device(IDXGISwapChain*);
void frame();
void resize(IDXGISwapChain*);
}
