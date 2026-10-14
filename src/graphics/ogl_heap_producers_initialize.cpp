#include "ogl_heap_producers.h"

namespace nr::graphics {

// rend_ogl.dll 1006035E, 72 bytes.
int __cdecl initialize_ogl_small_heap_1006035e(std::uint32_t limit) {
    const auto headers = static_cast<std::uint8_t*>(HeapAlloc(ogl_heap_handle_101943e4, 0, 0x140));
    ogl_small_headers_101943dc = headers;
    if (!headers) return 0;
    ogl_small_field_101943d4 &= 0;
    ogl_small_count_101943d8 &= 0;
    ogl_small_current_101943d0 = headers;
    ogl_small_heap_limit_101943e0 = limit;
    ogl_small_capacity_101943c8 = 16;
    return 1;
}

// rend_ogl.dll 10060EA5, 324 bytes.
void* __cdecl initialize_ogl_legacy_heap_10060ea5() {
    OglLegacyRegion* region;
    if (ogl_legacy_region_10072f00.base == reinterpret_cast<std::uint8_t*>(0xffffffffu))
        region = &ogl_legacy_region_10072f00;
    else {
        region = static_cast<OglLegacyRegion*>(HeapAlloc(ogl_heap_handle_101943e4, 0, 0x2020));
        if (!region) return nullptr;
    }
    const auto base = static_cast<std::uint8_t*>(VirtualAlloc(nullptr, 0x400000, 0x2000, 4));
    if (base) {
        if (VirtualAlloc(base, 0x10000, 0x1000, 4)) {
            if (region == &ogl_legacy_region_10072f00) {
                if (!ogl_legacy_region_10072f00.next) ogl_legacy_region_10072f00.next = region;
                if (!ogl_legacy_region_10072f00.previous) ogl_legacy_region_10072f00.previous = region;
            } else {
                region->next = &ogl_legacy_region_10072f00;
                region->previous = ogl_legacy_region_10072f00.previous;
                ogl_legacy_region_10072f00.previous = region;
                region->previous->next = region;
            }
            region->end = base + 0x400000;
            region->hint = &region->pairs[16];
            region->base = base;
            region->cursor = region->pairs;
            for (unsigned index = 0; index < 1024; ++index) {
                region->pairs[index].first = index < 16 ? 0xf0u : 0xffffffffu;
                region->pairs[index].second = 0xf1;
            }
            zero_ogl_memory_1005ffc0(base, 0, 0x10000);
            auto page = base;
            while (reinterpret_cast<std::uintptr_t>(page) < reinterpret_cast<std::uintptr_t>(region->base) + 0x10000u) {
                ogl_heap_field<std::uint8_t>(page, 0xf8) |= 0xff;
                ogl_heap_field<void*>(page, 0) = page + 8;
                ogl_heap_field<std::uint32_t>(page, 4) = 0xf0;
                page += 0x1000;
            }
            return region;
        }
        VirtualFree(base, 0, 0x8000);
    }
    if (region != &ogl_legacy_region_10072f00) HeapFree(ogl_heap_handle_101943e4, 0, region);
    return nullptr;
}

}
