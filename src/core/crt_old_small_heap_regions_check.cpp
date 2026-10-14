#include "crt_old_small_heap.h"

#include <cassert>

namespace nr2003::core {

void check_crt_old_small_regions() {
    const auto saved_error = GetLastError();
    const auto saved_header = crt_old_small_header_0075db18;
    auto* saved_cursor = crt_old_small_cursor_0075fb38;
    const auto saved_empty = crt_old_small_empty_pages_00f9f4d0;
    const auto saved_heap = crt_heap_handle_00faeb68;
    assert(saved_empty == 0);
    const auto heap = HeapCreate(0, 0x1000, 0);
    assert(heap);
    crt_heap_handle_00faeb68 = heap;
    auto* first = create_old_small_region_006d2222();
    assert(first == &crt_old_small_header_0075db18);
    assert(first->next == first && first->previous == first);
    assert(first->end == first->reservation + 0x400000);
    assert(first->current_page == first->pages && first->commit_page == first->pages + 16);
    for (unsigned page = 0; page < 1024; ++page) {
        assert(first->pages[page].free_units == (page < 16 ? 0xF0 : -1));
        assert(first->pages[page].largest_free == 0xF1);
        if (page >= 16) continue;
        const auto* bytes = first->reservation + page * 0x1000;
        assert(*reinterpret_cast<const std::uintptr_t*>(bytes) == reinterpret_cast<std::uintptr_t>(bytes + 8));
        assert(*reinterpret_cast<const std::uint32_t*>(bytes + 4) == 0xF0);
        for (unsigned i = 8; i < 4096; ++i) assert(bytes[i] == (i == 0xF8 ? 0xFF : 0));
    }
    struct Allocation { std::uint8_t* bytes; unsigned units; };
    Allocation allocations[2200];
    for (unsigned i = 0; i < 2200; ++i) {
        const auto units = i < 120 ? i + 1 : 120U;
        auto* bytes = static_cast<std::uint8_t*>(crt_old_small_heap_allocate_006d251a(units));
        assert(bytes && (reinterpret_cast<std::uintptr_t>(bytes) & 15U) == 0);
        void* owner = nullptr;
        void* page = nullptr;
        auto* metadata = static_cast<std::uint8_t*>(crt_old_small_heap_find_006d247e(bytes, &owner, &page));
        assert(owner && page && metadata && *metadata == units);
        const auto offset = reinterpret_cast<std::uintptr_t>(bytes) - reinterpret_cast<std::uintptr_t>(page);
        assert(offset >= 0x100 && offset + units * 16U <= 0x1000);
        assert(metadata == static_cast<std::uint8_t*>(page) + 8 + ((offset - 0x100) >> 4));
        allocations[i] = {bytes, units};
        for (unsigned j = 0; j < units * 16U; ++j) bytes[j] = static_cast<std::uint8_t>(i * 17U + j);
    }
    assert(first->next != first && first->next->next == first);
    assert(first->next->previous == first && first->previous == first->next);
    for (unsigned step = 0; step < 2200; ++step) {
        const auto i = step * 241U % 2200U;
        const auto& allocation = allocations[i];
        for (unsigned j = 0; j < allocation.units * 16U; ++j) {
            assert(allocation.bytes[j] == static_cast<std::uint8_t>(i * 17U + j));
        }
        void* owner = nullptr;
        void* page = nullptr;
        auto* metadata = static_cast<std::uint8_t*>(crt_old_small_heap_find_006d247e(allocation.bytes, &owner, &page));
        assert(metadata && *metadata == allocation.units);
        crt_old_small_heap_free_006d24d5(owner, page, metadata);
    }
    assert(crt_old_small_empty_pages_00f9f4d0 > 0 && crt_old_small_empty_pages_00f9f4d0 < 32);
    const auto before_trim = crt_old_small_empty_pages_00f9f4d0;
    std::uint32_t committed_empty = 0;
    auto* header = first;
    do {
        if (reinterpret_cast<std::uintptr_t>(header->reservation) != 0xFFFFFFFFU) {
            for (const auto& page : header->pages) if (page.free_units == 0xF0) ++committed_empty;
        }
        header = header->next;
    } while (header != first);
    trim_old_small_heap_006d23bc(2048);
    assert(first->next == first && first->previous == first);
    assert(reinterpret_cast<std::uintptr_t>(first->reservation) == 0xFFFFFFFFU);
    assert(crt_old_small_cursor_0075fb38 == first);
    assert(crt_old_small_empty_pages_00f9f4d0 == before_trim - committed_empty);
    auto* reused = create_old_small_region_006d2222();
    assert(reused == first);
    auto* second = create_old_small_region_006d2222();
    assert(second && second != first && first->next == second && first->previous == second);
    crt_old_small_cursor_0075fb38 = second;
    release_old_small_region_006d2366(second);
    assert(crt_old_small_cursor_0075fb38 == first && first->next == first && first->previous == first);
    auto* reservation = first->reservation;
    release_old_small_region_006d2366(first);
    MEMORY_BASIC_INFORMATION info{};
    assert(VirtualQuery(reservation, &info, sizeof(info)) == sizeof(info) && info.State == MEM_FREE);
    assert(reinterpret_cast<std::uintptr_t>(first->reservation) == 0xFFFFFFFFU);
    const auto destroyed = HeapDestroy(heap);
    assert(destroyed);
    crt_old_small_header_0075db18 = saved_header;
    crt_old_small_cursor_0075fb38 = saved_cursor;
    crt_old_small_empty_pages_00f9f4d0 = saved_empty;
    crt_heap_handle_00faeb68 = saved_heap;
    SetLastError(saved_error);
}

}
