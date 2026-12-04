#pragma once
#include "rts_persistent_transfer.h"

namespace nr::physics {
struct RtsArchiveLifecycle {
    void* __thiscall construct_10001930();
    void __thiscall destroy_100019a0();
    std::uint32_t __thiscall open_name_10001b60(const char*, std::uint32_t);
    std::uint32_t __thiscall open_file_10001bc0(void*, std::uint32_t);
    std::uint32_t __thiscall close_10001cb0();
};
struct RtsArchiveClassTree {
    void __thiscall free_names_10002800(void*);
    void __thiscall free_identifiers_10002b30(void*);
    std::uint32_t* __thiscall end_10002890(std::uint32_t*);
};
bool __cdecl release_persistent_10001ad0(void*);
}
