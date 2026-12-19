#pragma once
#include <Windows.h>
#include <vector>
namespace owned_effect_dsc {
bool install(unsigned char* executable,HMODULE module,const std::vector<int>& pvs);
bool enabled(int pv);
}
