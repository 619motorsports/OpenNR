#pragma once
#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"

#include "crt_heap.h"
#include <type_traits>

namespace nr2003::core {

struct CrtOldSmallPage {
    std::int32_t free_units;
    std::int32_t largest_free;
};
struct CrtOldSmallHeader {
    CrtOldSmallHeader* next;
    CrtOldSmallHeader* previous;
    CrtOldSmallPage* current_page;
    CrtOldSmallPage* commit_page;
    std::uint8_t* reservation;
    std::uint8_t* end;
    CrtOldSmallPage pages[1024];
    std::uint8_t trailing[8];
};
NR_ASSERT_LAYOUT_32((sizeof(CrtOldSmallPage) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(CrtOldSmallHeader) == 0x2020), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtOldSmallHeader, reservation) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtOldSmallHeader, pages) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtOldSmallHeader, trailing) == 0x2018), "");

extern CrtOldSmallHeader crt_old_small_header_0075db18;
extern CrtOldSmallHeader* crt_old_small_cursor_0075fb38;
extern std::uint32_t crt_old_small_empty_pages_00f9f4d0;
CrtOldSmallHeader* __cdecl create_old_small_region_006d2222();
void __cdecl release_old_small_region_006d2366(CrtOldSmallHeader*);
void __cdecl trim_old_small_heap_006d23bc(std::int32_t);
void* __cdecl allocate_old_small_page_006d2722(void*, std::uint32_t, std::uint32_t);
void check_crt_old_small_regions();
void check_crt_old_small_heap_data();

}

namespace legacy_crt {
template<class Region, class CreateRegion, class Clear>
void* allocate_old_small_pages(const volatile std::uint32_t& requested, Region& heap_head,
                               Region* volatile& cursor_cell, CreateRegion create_region, Clear clear) {
    using Word = std::uint32_t;
    using Page = std::remove_pointer_t<decltype(heap_head.current_page)>;
    const auto address = [](auto value) -> Word {
        if constexpr (std::is_pointer_v<decltype(value)>) return nr::platform::ptr_to_u32(value);
        else return static_cast<Word>(value);
    };
    auto* const cursor = &cursor_cell;
    Word region = nr::platform::ptr_to_u32(*cursor);
    Word record = 0;
    Word size = 0;
    for (;;) {
        auto* const header = reinterpret_cast<volatile Region*>(region);
        const Word reservation = address(header->reservation);
        if (reservation != 0xffffffffu) {
            record = nr::platform::ptr_to_u32(header->current_page);
            const auto index = static_cast<std::int32_t>(record - region - 0x18u) >> 3;
            Word page = (static_cast<Word>(index) << 12u) + reservation;
            if (record < region + 0x2018u) {
                do {
                    auto* const metadata = reinterpret_cast<volatile Page*>(record);
                    const Word available = static_cast<Word>(metadata->free_units);
                    size = requested;
                    if (static_cast<std::int32_t>(available) >= static_cast<std::int32_t>(size) &&
                        static_cast<Word>(metadata->largest_free) > size) {
                        void* const allocation = nr2003::core::allocate_old_small_page_006d2722(
                            reinterpret_cast<void*>(page), available, size);
                        if (allocation != nullptr) {
                            *cursor = reinterpret_cast<Region*>(region);
                            metadata->free_units = static_cast<std::int32_t>(static_cast<Word>(metadata->free_units) - size);
                            header->current_page = reinterpret_cast<Page*>(record);
                            return allocation;
                        }
                        metadata->largest_free = static_cast<std::int32_t>(size);
                    }
                    record += 8u;
                    page += 0x1000u;
                } while (record < region + 0x2018u);
            } else size = requested;
            const Word end = nr::platform::ptr_to_u32(header->current_page);
            page = address(header->reservation);
            record = region + 0x18u;
            while (record < end) {
                auto* const metadata = reinterpret_cast<volatile Page*>(record);
                const Word available = static_cast<Word>(metadata->free_units);
                if (static_cast<std::int32_t>(available) >= static_cast<std::int32_t>(size) &&
                    static_cast<Word>(metadata->largest_free) > size) {
                    void* const allocation = nr2003::core::allocate_old_small_page_006d2722(
                        reinterpret_cast<void*>(page), available, size);
                    if (allocation != nullptr) {
                        *cursor = reinterpret_cast<Region*>(region);
                        metadata->free_units = static_cast<std::int32_t>(static_cast<Word>(metadata->free_units) - size);
                        header->current_page = reinterpret_cast<Page*>(record);
                        return allocation;
                    }
                    metadata->largest_free = static_cast<std::int32_t>(size);
                }
                page += 0x1000u;
                record += 8u;
            }
        } else size = requested;
        region = nr::platform::ptr_to_u32(header->next);
        if (region == nr::platform::ptr_to_u32(*cursor)) break;
    }
    region = nr::platform::ptr_to_u32(&heap_head);
    for (;;) {
        auto* const header = reinterpret_cast<volatile Region*>(region);
        if (address(header->reservation) != 0xffffffffu && header->commit_page != nullptr) break;
        region = nr::platform::ptr_to_u32(header->next);
        if (region == nr::platform::ptr_to_u32(&heap_head)) {
            auto* const created = create_region();
            if (created == nullptr) return nullptr;
            auto* const current = static_cast<volatile Region*>(created);
            const Word page = address(current->reservation);
            *reinterpret_cast<volatile std::uint8_t*>(page + 8u) = static_cast<std::uint8_t>(size);
            *cursor = created;
            *reinterpret_cast<volatile Word*>(page) = page + size + 8u;
            *reinterpret_cast<volatile Word*>(page + 4u) = 240u - size;
            auto* const metadata = reinterpret_cast<volatile Word*>(nr::platform::ptr_to_u32(created) + 0x18u);
            *metadata = *metadata - static_cast<std::uint8_t>(size);
            return reinterpret_cast<void*>(page + 0x100u);
        }
    }
    auto* const header = reinterpret_cast<volatile Region*>(region);
    const Word first = nr::platform::ptr_to_u32(header->commit_page);
    const auto index = static_cast<std::int32_t>(first - region - 0x18u) >> 3;
    const Word page = (static_cast<Word>(index) << 12u) + address(header->reservation);
    Word scan = first;
    Word count = 0;
    while (*reinterpret_cast<const volatile Word*>(scan) == 0xffffffffu && count < 16u) { scan += 8u; ++count; }
    const Word bytes = count << 12u;
    if (nr::platform::ptr_to_u32(VirtualAlloc(reinterpret_cast<void*>(page), bytes, 0x1000, 4)) != page) return nullptr;
    clear(reinterpret_cast<void*>(page), bytes);
    scan = first;
    Word initialized = page;
    for (Word remaining = count; remaining != 0; --remaining) {
        auto* const marker = reinterpret_cast<volatile std::uint8_t*>(initialized + 0xf8u);
        const auto previous = *marker;
        (void)previous;
        *marker = 0xff;
        *reinterpret_cast<volatile Word*>(initialized) = initialized + 8u;
        *reinterpret_cast<volatile Word*>(initialized + 4u) = 240;
        *reinterpret_cast<volatile Word*>(scan) = 240;
        *reinterpret_cast<volatile Word*>(scan + 4u) = 241;
        initialized += 0x1000u;
        scan += 8u;
    }
    *cursor = reinterpret_cast<Region*>(region);
    while (scan < region + 0x2018u && *reinterpret_cast<const volatile Word*>(scan) != 0xffffffffu) scan += 8u;
    header->commit_page = scan < region + 0x2018u ? reinterpret_cast<Page*>(scan) : nullptr;
    size = requested;
    *reinterpret_cast<volatile std::uint8_t*>(page + 8u) = static_cast<std::uint8_t>(size);
    header->current_page = reinterpret_cast<Page*>(first);
    auto* const metadata = reinterpret_cast<volatile Word*>(first);
    *metadata = *metadata - size;
    auto* const available = reinterpret_cast<volatile Word*>(page + 4u);
    *available = *available - size;
    *reinterpret_cast<volatile Word*>(page) = page + size + 8u;
    return reinterpret_cast<void*>(page + 0x100u);
}
}
