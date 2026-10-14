#include "ogl_heap_producers.h"

namespace nr::graphics {

// rend_ogl.dll 1005F480, 168 bytes.
void __cdecl terminate_ogl_heap_1005f480() {
    const auto mode = *static_cast<volatile int*>(&ogl_heap_mode_101943e8);
    if (mode == 3) {
        if (ogl_small_count_101943d8 > 0) {
            auto fields = ogl_small_headers_101943dc + 12;
            std::int32_t index = 0;
            do {
                VirtualFree(ogl_heap_field<void*>(fields, 0), 0x100000, 0x4000);
                VirtualFree(ogl_heap_field<void*>(fields, 0), 0, 0x8000);
                HeapFree(ogl_heap_handle_101943e4, 0, ogl_heap_field<void*>(fields, 4));
                fields += 20;
                ++index;
            } while (index < ogl_small_count_101943d8);
        }
        HeapFree(ogl_heap_handle_101943e4, 0, ogl_small_headers_101943dc);
    } else if (mode == 2) {
        auto region = &ogl_legacy_region_10072f00;
        do {
            const auto base = region->base;
            if (base) VirtualFree(base, 0, 0x8000);
            region = region->next;
        } while (region != &ogl_legacy_region_10072f00);
    }
    HeapDestroy(ogl_heap_handle_101943e4);
}

// rend_ogl.dll 10060FE9, 86 bytes.
void __cdecl release_ogl_legacy_region_10060fe9(OglLegacyRegion* region) {
    VirtualFree(region->base, 0, 0x8000);
    if (ogl_legacy_current_10074f20 == region) ogl_legacy_current_10074f20 = region->previous;
    if (region != &ogl_legacy_region_10072f00) {
        auto previous = region->previous;
        auto next = region->next;
        previous->next = next;
        next = region->next;
        previous = region->previous;
        next->previous = previous;
        HeapFree(ogl_heap_handle_101943e4, 0, region);
    } else {
        *reinterpret_cast<volatile std::uintptr_t*>(&region->base) |= 0xffffffffu;
    }
}

// rend_ogl.dll 1006103F, 194 bytes.
void __cdecl decommit_ogl_legacy_pages_1006103f(std::int32_t requested) {
    auto remaining = static_cast<std::uint32_t>(requested);
    auto region = ogl_legacy_region_10072f00.previous;
    for (;;) {
        if (region->base != reinterpret_cast<std::uint8_t*>(0xffffffffu)) {
            unsigned released = 0;
            auto pair = &region->pairs[1023];
            std::int32_t offset = 0x3ff000;
            do {
                if (pair->first == 0xf0 && VirtualFree(region->base + offset, 0x1000, 0x4000)) {
                    pair->first |= 0xffffffffu;
                    --ogl_legacy_committed_1017ab54;
                    const auto hint = region->hint;
                    if (!hint || reinterpret_cast<std::uintptr_t>(pair) < reinterpret_cast<std::uintptr_t>(hint)) region->hint = pair;
                    ++released;
                    if (--remaining == 0) break;
                }
                offset -= 0x1000;
                pair = reinterpret_cast<OglLegacyPair*>(reinterpret_cast<std::uintptr_t>(pair) - 8);
            } while (offset >= 0);
            auto completed = region;
            region = region->previous;
            if (released && completed->pairs[0].first == 0xffffffffu) {
                unsigned index = 1;
                while (index < 1024 && completed->pairs[index].first == 0xffffffffu) ++index;
                if (index == 1024) release_ogl_legacy_region_10060fe9(completed);
            }
        }
        if (region == ogl_legacy_region_10072f00.previous || static_cast<std::int32_t>(remaining) <= 0) return;
    }
}

}
