#include "crt_small_heap.h"

#include <cassert>

namespace nr2003::core {

void check_crt_small_regions() {
    const auto saved_error = GetLastError();
    const auto saved_heap = crt_heap_handle_00faeb68;
    const auto saved_threshold = crt_small_heap_threshold_00faeb64;
    const auto saved_capacity = crt_small_capacity_00faeb48;
    const auto saved_deferred_group = crt_small_deferred_group_00faeb4c;
    auto* saved_cursor = crt_small_cursor_00faeb50;
    auto* saved_deferred = crt_small_deferred_00faeb58;
    const auto saved_count = crt_small_count_00faeb5c;
    auto* saved_headers = crt_small_headers_00faeb60;
    assert(saved_capacity == 0 && saved_deferred_group == 0 && saved_count == 0);
    assert(!saved_cursor && !saved_deferred && !saved_headers);
    const auto heap = HeapCreate(0, 0x1000, 0);
    assert(heap);
    crt_heap_handle_00faeb68 = heap;
    const auto initialized = initialize_small_heap_006d12b9(0x3F8);
    assert(initialized == 1 && crt_small_capacity_00faeb48 == 16);
    assert(crt_small_count_00faeb5c == 0 && crt_small_heap_threshold_00faeb64 == 0x3F8);
    assert(crt_small_cursor_00faeb50 == crt_small_headers_00faeb60 && !crt_small_deferred_00faeb58);
    assert(crt_small_heap_find_006d1301(nullptr) == nullptr);
    auto* first = create_small_region_006d195e();
    assert(first == crt_small_headers_00faeb60 && crt_small_count_00faeb5c == 1);
    assert(first->first_bins == 0 && first->second_bins == 0 && first->available_groups == 0xFFFFFFFF);
    assert(first->region->active_group == -1);
    const auto* data_bytes = reinterpret_cast<const std::uint8_t*>(first->region);
    for (unsigned i = 4; i < sizeof(CrtSmallRegion); ++i) assert(data_bytes[i] == 0);
    for (unsigned group_index = 0; group_index < 2; ++group_index) {
        const auto committed = commit_small_group_006d1a0f(first);
        assert(committed == static_cast<std::int32_t>(group_index));
        auto& group = first->region->groups[group_index];
        const auto address = reinterpret_cast<std::uintptr_t>(&group);
        for (unsigned bin = 0; bin < 63; ++bin) {
            assert(group.bins[bin].next == reinterpret_cast<void*>(address + bin * 8U));
            assert(group.bins[bin].previous == group.bins[bin].next);
        }
        const auto base = reinterpret_cast<std::uintptr_t>(first->reservation) + group_index * 0x8000U;
        assert(group.bins[63].next == reinterpret_cast<void*>(base + 12));
        assert(group.bins[63].previous == reinterpret_cast<void*>(base + 0x700C));
        for (unsigned page = 0; page < 8; ++page) {
            const auto* words = reinterpret_cast<const std::uint32_t*>(base + page * 0x1000U);
            assert(words[2] == 0xFFFFFFFF && words[0x3FF] == 0xFFFFFFFF);
            assert(words[3] == 0xFF0 && words[0x3FE] == 0xFF0);
            assert(words[4] == (page == 7 ? address + 0x1F8 : base + page * 0x1000U + 0x100C));
            assert(words[5] == (page == 0 ? address + 0x1F8 : base + page * 0x1000U - 0xFF4));
        }
        assert(group.allocation_count == 0 && first->region->active_group == -1);
        assert(first->region->first_masks[group_index] == 0 && first->region->second_masks[group_index] == 1);
    }
    assert(first->available_groups == 0x3FFFFFFF && first->second_bins == 1);
    assert(first->region->bin_group_counts[63] == 2);
    for (unsigned i = 1; i < 17; ++i) {
        auto* created = create_small_region_006d195e();
        assert(created == &crt_small_headers_00faeb60[i]);
    }
    assert(crt_small_count_00faeb5c == 17 && crt_small_capacity_00faeb48 == 32);
    for (unsigned i = 0; i < 17; ++i) {
        auto* header = &crt_small_headers_00faeb60[i];
        assert(crt_small_heap_find_006d1301(header->reservation) == header);
        assert(crt_small_heap_find_006d1301(header->reservation + 0xFFFFF) == header);
        const auto released = VirtualFree(header->reservation, 0, MEM_RELEASE);
        assert(released);
    }
    const auto destroyed = HeapDestroy(heap);
    assert(destroyed);
    crt_heap_handle_00faeb68 = saved_heap;
    crt_small_heap_threshold_00faeb64 = saved_threshold;
    crt_small_capacity_00faeb48 = saved_capacity;
    crt_small_deferred_group_00faeb4c = saved_deferred_group;
    crt_small_cursor_00faeb50 = saved_cursor;
    crt_small_deferred_00faeb58 = saved_deferred;
    crt_small_count_00faeb5c = saved_count;
    crt_small_headers_00faeb60 = saved_headers;
    SetLastError(saved_error);
}

}
