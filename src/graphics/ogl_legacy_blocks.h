#pragma once
#include "ogl_heap_producers.h"

namespace nr::graphics {
void* __cdecl allocate_ogl_legacy_page_100613a5(void*, std::uint32_t, std::uint32_t);
void check_ogl_legacy_page_run();

inline std::uintptr_t ogl_legacy_page_address(OglLegacyRegion* region, std::uintptr_t pair, std::uintptr_t base) {
    const auto delta = static_cast<std::uint32_t>(pair - reinterpret_cast<std::uintptr_t>(region) - 24);
    return base + (static_cast<std::uint32_t>(static_cast<std::int32_t>(delta) >> 3) << 12);
}
inline OglLegacyPair* ogl_legacy_pair(std::uintptr_t address) { return reinterpret_cast<OglLegacyPair*>(address); }
}
