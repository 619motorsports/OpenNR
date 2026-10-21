#pragma once
#include <cstdint>

namespace nr::physics {
struct RtsPersistentNameTree {
    std::uint32_t* __thiscall end_100024f0(std::uint32_t*);
    std::uint32_t* __thiscall find_10002510(std::uint32_t*, const void*);
    std::uint32_t* __thiscall insert_10002580(std::uint32_t*, const void*);
};
struct RtsPersistentIdTree {
    std::uint32_t* __thiscall end_10002500(std::uint32_t*);
    std::uint32_t* __thiscall find_100028a0(std::uint32_t*, const void*);
    std::uint32_t* __thiscall insert_100028f0(std::uint32_t*, const void*);
};
struct RtsPersistentNamePair {
    void* __thiscall copy_10002bc0(const void*);
    bool __thiscall less_10002c90(const void*);
};
extern std::uint8_t persistent_name_pool_guard_10058ff6[];
extern std::uint8_t persistent_id_pool_guard_10058ff5[];
extern std::uint8_t persistent_name_pool_10058fc0[];
extern std::uint8_t persistent_id_pool_10058fa0[];
void* __cdecl persistent_name_pool_10002bf0();
void* __cdecl persistent_id_pool_10002c20();
void __cdecl persistent_id_pool_exit_10002c50();
void __cdecl persistent_name_pool_exit_10002c60();
void* __cdecl instantiate_persistent_10001b00(const char*);
extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_persistent_10002000(
    void*, void*, void**);
}
