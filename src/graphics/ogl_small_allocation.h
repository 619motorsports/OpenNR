#pragma once
#include "ogl_heap_producers.h"

namespace nr::graphics {
extern volatile std::uint32_t ogl_small_group_101943cc;
void* __cdecl create_ogl_small_region_10060a03();
std::int32_t __cdecl commit_ogl_small_group_10060ab4(void*);

inline volatile std::uint32_t& ogl_small_word(std::uintptr_t address, unsigned offset = 0) {
    return ogl_heap_field<std::uint32_t>(reinterpret_cast<void*>(address), offset);
}
inline volatile std::uint8_t& ogl_small_byte(std::uintptr_t address, unsigned offset = 0) {
    return ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(address), offset);
}
}
