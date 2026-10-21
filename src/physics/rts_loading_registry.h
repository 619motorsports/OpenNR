#pragma once
#include "rts_loading_head.h"

namespace nr::physics {
using RtsPersistentFactory = void* (__cdecl*)();
struct RtsLoadingRegistryEntry {
    void* __thiscall construct_100018c0(const char*, RtsPersistentFactory);
    const char* __thiscall class_name_100018f0();
    RtsPersistentFactory __thiscall factory_10001900();
};
void __cdecl abort_push_10002cc0(std::uint32_t);
void __cdecl abort_pop_10002ce0(std::uint32_t);
void __cdecl abort_run_10002d00();
}
