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
    auto* first_reservation = crt_small_headers_00faeb60[0].reservation;
    auto* second_reservation = crt_small_headers_00faeb60[1].reservation;
    struct Allocation { std::uint8_t* bytes; std::uint32_t size; };
    Allocation allocations[2041];
    crt_small_cursor_00faeb50 = &crt_small_headers_00faeb60[16];
    crt_small_deferred_00faeb58 = crt_small_headers_00faeb60;
    crt_small_deferred_group_00faeb4c = 0;
    for (unsigned i = 0; i < 2041; ++i) {
        const auto size = i <= 0x3F8 ? i : 0x3F8U;
        auto* bytes = static_cast<std::uint8_t*>(crt_small_heap_allocate_006d1655(size));
        assert(bytes && (reinterpret_cast<std::uintptr_t>(bytes) & 15U) == 0);
        const auto block_size = (size + 23U) & 0xFFFFFFF0U;
        assert(*reinterpret_cast<const std::uint32_t*>(bytes - 4) == block_size + 1);
        assert(*reinterpret_cast<const std::uint32_t*>(bytes + block_size - 8) == block_size + 1);
        auto* owner = static_cast<CrtSmallHeader*>(crt_small_heap_find_006d1301(bytes));
        assert(owner && owner->region->active_group >= 0);
        if (i == 0) assert(!crt_small_deferred_00faeb58 && owner == crt_small_headers_00faeb60);
        allocations[i] = {bytes, size};
        for (unsigned j = 0; j < size; ++j) bytes[j] = static_cast<std::uint8_t>(i + j);
    }
    std::uint32_t allocation_count = 0;
    unsigned used_regions = 0;
    for (unsigned i = 0; i < 17; ++i) {
        const auto* region = crt_small_headers_00faeb60[i].region;
        unsigned region_count = 0;
        for (const auto& group : region->groups) region_count += group.allocation_count;
        allocation_count += region_count;
        if (region_count) ++used_regions;
    }
    assert(allocation_count == 2041 && used_regions >= 2);
    for (unsigned i = 0; i < 2041; ++i) {
        const auto& allocation = allocations[i];
        const auto block_size = (allocation.size + 23U) & 0xFFFFFFF0U;
        assert(*reinterpret_cast<const std::uint32_t*>(allocation.bytes - 4) == block_size + 1);
        assert(*reinterpret_cast<const std::uint32_t*>(allocation.bytes + block_size - 8) == block_size + 1);
        for (unsigned j = 0; j < allocation.size; ++j) {
            assert(allocation.bytes[j] == static_cast<std::uint8_t>(i + j));
        }
    }
    for (unsigned step = 0; step < 2041; ++step) {
        const auto index = step * 149U % 2041U;
        auto& allocation = allocations[index];
        for (unsigned j = 0; j < allocation.size; ++j) {
            assert(allocation.bytes[j] == static_cast<std::uint8_t>(index + j));
        }
        auto* owner = static_cast<CrtSmallHeader*>(crt_small_heap_find_006d1301(allocation.bytes));
        assert(owner);
        const auto group_index = static_cast<std::uint32_t>(allocation.bytes - owner->reservation) >> 15;
        const auto before = owner->region->groups[group_index].allocation_count;
        crt_small_heap_free_006d132c(owner, allocation.bytes);
        if (step == 0) {
            assert(owner->region->groups[group_index].allocation_count == before - 1);
            crt_small_heap_free_006d132c(owner, allocation.bytes);
            assert(owner->region->groups[group_index].allocation_count == before - 1);
        }
    }
    assert(crt_small_count_00faeb5c == 16 && crt_small_deferred_00faeb58);
    MEMORY_BASIC_INFORMATION first_info{}, second_info{};
    assert(VirtualQuery(first_reservation, &first_info, sizeof(first_info)) == sizeof(first_info));
    assert(VirtualQuery(second_reservation, &second_info, sizeof(second_info)) == sizeof(second_info));
    assert((first_info.State == MEM_FREE) != (second_info.State == MEM_FREE));
    for (unsigned i = 0; i < crt_small_count_00faeb5c; ++i) {
        const auto* header = &crt_small_headers_00faeb60[i];
        const auto deferred = header == crt_small_deferred_00faeb58;
        assert(header->available_groups == (deferred ? ~(0x80000000U >> crt_small_deferred_group_00faeb4c) : 0xFFFFFFFFU));
        assert(header->first_bins == 0 && header->second_bins == (deferred ? 1U : 0U));
        assert(header->region->bin_group_counts[63] == (deferred ? 1U : 0U));
        for (unsigned group = 0; group < 32; ++group) {
            assert(header->region->groups[group].allocation_count == 0);
            assert(header->region->first_masks[group] == 0);
            assert(header->region->second_masks[group] == (deferred && group == crt_small_deferred_group_00faeb4c ? 1U : 0U));
        }
    }
    for (unsigned i = 0; i < crt_small_count_00faeb5c; ++i) {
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
