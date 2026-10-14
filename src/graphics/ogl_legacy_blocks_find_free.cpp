#include "ogl_legacy_blocks.h"

namespace nr::graphics {
// rend_ogl.dll 10061101, 87 bytes.
void* __cdecl find_ogl_legacy_block_10061101(const void* pointer, void** owner, std::uint32_t* page_out) {
    const auto address = reinterpret_cast<std::uintptr_t>(pointer);
    auto region = &ogl_legacy_region_10072f00;
    for (;;) {
        if (address > reinterpret_cast<std::uintptr_t>(region->base) && address < reinterpret_cast<std::uintptr_t>(region->end)) break;
        region = region->next;
        if (region == &ogl_legacy_region_10072f00) return nullptr;
    }
    if ((address & 15) || (address & 0xfff) < 0x100) return nullptr;
    *static_cast<void* volatile*>(owner) = region;
    const auto page = address & 0xfffff000u;
    *static_cast<volatile std::uint32_t*>(page_out) = page;
    const auto offset = static_cast<std::uint32_t>(address - page - 0x100);
    return reinterpret_cast<void*>(page + 8 + (static_cast<std::int32_t>(offset) >> 4));
}

// rend_ogl.dll 10061158, 69 bytes.
void __cdecl free_ogl_legacy_block_10061158(void* owner, std::uint32_t page, void* marker) {
    const auto region = static_cast<OglLegacyRegion*>(owner);
    const auto delta = static_cast<std::uint32_t>(page - reinterpret_cast<std::uintptr_t>(region->base));
    const auto index = static_cast<std::int32_t>(delta) >> 12;
    const auto pair = ogl_legacy_pair(reinterpret_cast<std::uintptr_t>(region) + 24 + static_cast<std::uint32_t>(index) * 8);
    const auto tag = ogl_heap_field<std::uint8_t>(marker, 0);
    pair->first += tag;
    ogl_heap_field<std::uint8_t>(marker, 0) &= 0;
    const auto empty = pair->first == 0xf0;
    pair->second = 0xf1;
    if (empty) {
        ++ogl_legacy_committed_1017ab54;
        if (ogl_legacy_committed_1017ab54 == 32) decommit_ogl_legacy_pages_1006103f(16);
    }
}
}
