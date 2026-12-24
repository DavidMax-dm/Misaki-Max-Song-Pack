#pragma once
#include <Windows.h>
#include <vector>
#include <cstdint>
namespace owned_effect_dsc {
using LifetimeObserver = void(*)(std::uintptr_t owner, bool starting);
bool install(unsigned char* executable,HMODULE module,const std::vector<int>& pvs,
    LifetimeObserver observer = nullptr);
bool enabled(int pv);
}
