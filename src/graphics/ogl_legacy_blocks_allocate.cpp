#include "ogl_legacy_blocks.h"

namespace nr::graphics {
// rend_ogl.dll 1006119D, 520 bytes.
void* __cdecl allocate_ogl_legacy_block_1006119d(std::uint32_t requested) {
    auto region = ogl_legacy_current_10074f20;
    for (;;) {
        const auto base = reinterpret_cast<std::uintptr_t>(region->base);
        if (base != 0xffffffffu) {
            auto pair = reinterpret_cast<std::uintptr_t>(region->cursor);
            auto page = ogl_legacy_page_address(region, pair, base);
            const auto end = reinterpret_cast<std::uintptr_t>(region) + 0x2018;
            while (pair < end) {
                const auto free = ogl_legacy_pair(pair)->first;
                if (static_cast<std::int32_t>(free) >= static_cast<std::int32_t>(requested) && ogl_legacy_pair(pair)->second > requested) {
                    auto result = allocate_ogl_legacy_page_100613a5(reinterpret_cast<void*>(page), free, requested);
                    if (result) {
                        ogl_legacy_current_10074f20 = region;
                        ogl_legacy_pair(pair)->first -= requested;
                        region->cursor = ogl_legacy_pair(pair);
                        return result;
                    }
                    ogl_legacy_pair(pair)->second = requested;
                }
                pair += 8;
                page += 0x1000;
            }
            const auto stop = reinterpret_cast<std::uintptr_t>(region->cursor);
            page = reinterpret_cast<std::uintptr_t>(region->base);
            pair = reinterpret_cast<std::uintptr_t>(region) + 24;
            while (pair < stop) {
                const auto free = ogl_legacy_pair(pair)->first;
                if (static_cast<std::int32_t>(free) >= static_cast<std::int32_t>(requested) && ogl_legacy_pair(pair)->second > requested) {
                    auto result = allocate_ogl_legacy_page_100613a5(reinterpret_cast<void*>(page), free, requested);
                    if (result) {
                        ogl_legacy_current_10074f20 = region;
                        ogl_legacy_pair(pair)->first -= requested;
                        region->cursor = ogl_legacy_pair(pair);
                        return result;
                    }
                    ogl_legacy_pair(pair)->second = requested;
                }
                page += 0x1000;
                pair += 8;
            }
        }
        region = region->next;
        if (region == ogl_legacy_current_10074f20) break;
    }
    region = &ogl_legacy_region_10072f00;
    for (;;) {
        if (region->base != reinterpret_cast<std::uint8_t*>(0xffffffffu) && region->hint) break;
        region = region->next;
        if (region == &ogl_legacy_region_10072f00) {
            region = static_cast<OglLegacyRegion*>(initialize_ogl_legacy_heap_10060ea5());
            if (!region) return nullptr;
            const auto page = reinterpret_cast<std::uintptr_t>(region->base);
            ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(page), 8) = static_cast<std::uint8_t>(requested);
            ogl_legacy_current_10074f20 = region;
            ogl_heap_field<std::uintptr_t>(reinterpret_cast<void*>(page), 0) = page + requested + 8;
            ogl_heap_field<std::uint32_t>(reinterpret_cast<void*>(page), 4) = 0xf0u - requested;
            region->pairs[0].first -= static_cast<std::uint8_t>(requested);
            return reinterpret_cast<void*>(page + 0x100);
        }
    }
    const auto first = reinterpret_cast<std::uintptr_t>(region->hint);
    auto next = first;
    const auto page = ogl_legacy_page_address(region, first, reinterpret_cast<std::uintptr_t>(region->base));
    std::uint32_t pages = 0;
    while (ogl_legacy_pair(next)->first == 0xffffffffu && pages < 16) { next += 8; ++pages; }
    const auto bytes = pages << 12;
    if (reinterpret_cast<std::uintptr_t>(VirtualAlloc(reinterpret_cast<void*>(page), bytes, 0x1000, 4)) != page) return nullptr;
    // The original forwards the committed byte count as value, and count zero.
    zero_ogl_memory_1005ffc0(reinterpret_cast<void*>(page), static_cast<std::int32_t>(bytes), 0);
    next = first;
    auto page_cursor = page;
    for (std::uint32_t index = 0; index < pages; ++index) {
        ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(page_cursor), 0xf8) |= 0xff;
        ogl_heap_field<std::uintptr_t>(reinterpret_cast<void*>(page_cursor), 0) = page_cursor + 8;
        ogl_heap_field<std::uint32_t>(reinterpret_cast<void*>(page_cursor), 4) = 0xf0;
        ogl_legacy_pair(next)->first = 0xf0;
        ogl_legacy_pair(next)->second = 0xf1;
        page_cursor += 0x1000;
        next += 8;
    }
    ogl_legacy_current_10074f20 = region;
    const auto end = reinterpret_cast<std::uintptr_t>(region) + 0x2018;
    while (next < end && ogl_legacy_pair(next)->first != 0xffffffffu) next += 8;
    region->hint = next < end ? ogl_legacy_pair(next) : nullptr;
    ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(page), 8) = static_cast<std::uint8_t>(requested);
    region->cursor = ogl_legacy_pair(first);
    ogl_legacy_pair(first)->first -= requested;
    ogl_heap_field<std::uint32_t>(reinterpret_cast<void*>(page), 4) -= requested;
    ogl_heap_field<std::uintptr_t>(reinterpret_cast<void*>(page), 0) = page + requested + 8;
    return reinterpret_cast<void*>(page + 0x100);
}
}
