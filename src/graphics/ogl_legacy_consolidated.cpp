#include "ogl_legacy_blocks.h"
#include "ogl_heap_realloc.h"

// === src/graphics/ogl_legacy_page_run.cpp ===
namespace nr::graphics {
// rend_ogl.dll 100613A5, 292 bytes. All scans use the actual page prefix.
void* __cdecl allocate_ogl_legacy_page_100613a5(void* page, std::uint32_t available, std::uint32_t requested) {
    const auto base = reinterpret_cast<std::uintptr_t>(page);
    const auto cached = ogl_heap_field<std::uint32_t>(page, 4);
    const auto original = ogl_heap_field<std::uintptr_t>(page, 0);
    const auto limit = base + 0xf8;
    const auto payload = [base](std::uintptr_t marker) -> void* {
        return reinterpret_cast<void*>(((marker + 8) << 4) - base * 15);
    };
    if (cached >= requested) {
        ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(original), 0) = static_cast<std::uint8_t>(requested);
        if (original + requested < limit) {
            ogl_heap_field<std::uintptr_t>(page, 0) += requested;
            ogl_heap_field<std::uint32_t>(page, 4) -= requested;
        } else {
            ogl_heap_field<std::uint32_t>(page, 4) &= 0;
            ogl_heap_field<std::uintptr_t>(page, 0) = base + 8;
        }
        return payload(original);
    }
    auto scan = original;
    if (ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(original + cached), 0)) scan = original + cached;
    while (scan + requested < limit) {
        const auto tag = ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(scan), 0);
        if (tag) { scan += tag; continue; }
        std::uint32_t run = 1;
        auto next = scan + 1;
        while (!ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(next), 0)) { ++next; ++run; }
        if (run >= requested) {
            if (scan + requested < limit) {
                ogl_heap_field<std::uintptr_t>(page, 0) = scan + requested;
                ogl_heap_field<std::uint32_t>(page, 4) = run - requested;
            } else {
                ogl_heap_field<std::uint32_t>(page, 4) &= 0;
                ogl_heap_field<std::uintptr_t>(page, 0) = base + 8;
            }
            ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(scan), 0) = static_cast<std::uint8_t>(requested);
            return payload(scan);
        }
        if (scan == original) ogl_heap_field<std::uint32_t>(page, 4) = run;
        else { available -= run; if (available < requested) return nullptr; }
        scan = next;
    }
    scan = base + 8;
    for (;;) {
        if (scan >= original || scan + requested >= limit) return nullptr;
        const auto tag = ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(scan), 0);
        if (tag) { scan += tag; continue; }
        std::uint32_t run = 1;
        auto next = scan + 1;
        while (!ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(next), 0)) { ++next; ++run; }
        if (run >= requested) {
            if (scan + requested < limit) {
                ogl_heap_field<std::uintptr_t>(page, 0) = scan + requested;
                ogl_heap_field<std::uint32_t>(page, 4) = run - requested;
            } else {
                ogl_heap_field<std::uint32_t>(page, 4) &= 0;
                ogl_heap_field<std::uintptr_t>(page, 0) = base + 8;
            }
            ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(scan), 0) = static_cast<std::uint8_t>(requested);
            return payload(scan);
        }
        available -= run;
        if (available < requested) return nullptr;
        scan = next;
    }
}
}

// === src/graphics/ogl_legacy_resize.cpp ===
namespace nr::graphics {
// rend_ogl.dll 100614C9, 169 bytes.
int __cdecl resize_ogl_legacy_block_100614c9(void* owner, std::uint32_t page, void* marker, std::uint32_t requested) {
    const auto address = reinterpret_cast<std::uintptr_t>(marker);
    const auto old = ogl_small_byte(address);
    const auto region = reinterpret_cast<std::uintptr_t>(owner);
    const auto delta = page - ogl_small_word(region, 16);
    const auto index = static_cast<std::int32_t>(delta) >> 12;
    const auto pair = region + 24 + static_cast<std::uint32_t>(index) * 8;
    if (requested < old) {
        ogl_small_byte(address) = static_cast<std::uint8_t>(requested);
        ogl_small_word(pair) += static_cast<std::uint32_t>(old) - requested;
        ogl_small_word(pair, 4) = 0xf1;
        return 1;
    }
    if (requested == old) return 0;
    const auto end = address + requested;
    if (page + 0xf8 < end) return 0;
    auto scan = address + old;
    while (scan < end && !ogl_small_byte(scan)) ++scan;
    if (scan != end) return 0;
    ogl_small_byte(address) = static_cast<std::uint8_t>(requested);
    const auto cursor = ogl_small_word(page);
    if (address <= cursor && cursor < end) {
        if (end < page + 0xf8) {
            std::uint32_t count = 0;
            ogl_small_word(page) = end;
            while (!ogl_small_byte(end + count)) ++count;
            ogl_small_word(page, 4) = count;
        } else {
            ogl_small_word(page, 4) &= 0;
            ogl_small_word(page) = page + 8;
        }
    }
    ogl_small_word(pair) += static_cast<std::uint32_t>(old) - requested;
    return 1;
}
}

// === src/graphics/ogl_legacy_blocks_find_free.cpp ===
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

// === src/graphics/ogl_legacy_blocks_allocate.cpp ===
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
