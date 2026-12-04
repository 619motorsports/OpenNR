#pragma once
#include <cstdint>

namespace nr::physics {
struct RtsArchiveHashView {
    void __thiscall free_table_100022f0();
    void* __thiscall find_by_pointer_10002330(void*);
    void* __thiscall find_by_identifier_10002360(std::int32_t);
    std::uint32_t __thiscall add_by_pointer_10002390(void*, std::int32_t);
    std::uint32_t __thiscall add_by_identifier_100023f0(void*, std::int32_t);
};
void* __fastcall find_archive_pointer_10001da0(void*, void*, std::int32_t);
std::uint32_t __fastcall find_archive_identifier_10001dc0(void*, void*, void*);
std::uint32_t __fastcall publish_archive_identifier_10001de0(void*, void*, std::int32_t, void*);
std::uint32_t __fastcall publish_archive_pointer_10001e00(void*, void*, std::int32_t, void*);
}
