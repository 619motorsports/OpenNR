#include "crt_heap_resize.h"
#include "crt_memory.h"
#include "crt_small_heap.h"

// === src/core/crt_small_heap_resize.cpp ===
namespace nr2003::core {

std::int32_t __cdecl resize_small_block_006d1b0a(CrtSmallHeader* header, void* allocation, std::uint32_t size) {
    auto small_tag = [](std::uintptr_t address) -> std::uint32_t volatile& {
        return *reinterpret_cast<std::uint32_t volatile*>(address);
    };
    const auto payload = reinterpret_cast<std::uintptr_t>(allocation);
    const auto block = payload - 4;
    const auto used = small_tag(block) - 1;
    const auto wanted = (size + 23u) & ~15u;
    const auto next = block + used;
    const auto next_tag = small_tag(next);
    if (wanted == used) return 1;
    const bool next_free = (next_tag & 1u) == 0;
    if (wanted > used && (!next_free || wanted > used + next_tag)) return 0;

    const auto group = (payload - reinterpret_cast<std::uintptr_t>(header->reservation)) >> 15;
    auto& region = *header->region;
    const auto bin_for = [](std::uint32_t bytes) -> std::uint32_t {
        const auto bin = (bytes >> 4) - 1;
        return bin < 63u ? bin : 63u;
    };
    const auto next_link = [](std::uintptr_t node) -> std::uintptr_t volatile& {
        return *reinterpret_cast<std::uintptr_t volatile*>(node + 4);
    };
    const auto previous_link = [](std::uintptr_t node) -> std::uintptr_t volatile& {
        return *reinterpret_cast<std::uintptr_t volatile*>(node + 8);
    };
    const auto group_mask = [&](std::uint32_t bin) -> std::uint32_t& {
        return bin < 32u ? region.first_masks[group] : region.second_masks[group];
    };
    const auto region_mask = [&](std::uint32_t bin) -> std::uint32_t& {
        return bin < 32u ? header->first_bins : header->second_bins;
    };
    if (wanted < used) {
        small_tag(block) = wanted + 1;
        small_tag(block + wanted - 4) = wanted + 1;
    }
    if (next_free) {
        const auto bin = bin_for(next_tag);
        if (next_link(next) == previous_link(next)) {
            const auto bit = 0x80000000u >> (bin & 31u);
            group_mask(bin) &= ~bit;
            if (--region.bin_group_counts[bin] == 0) region_mask(bin) &= ~bit;
        }
        next_link(previous_link(next)) = next_link(next);
        previous_link(next_link(next)) = previous_link(next);
    }
    const auto remainder = used + (next_free ? next_tag : 0u) - wanted;
    if (remainder) {
        const auto tail = block + wanted;
        const auto bin = bin_for(remainder);
        const auto head = reinterpret_cast<std::uintptr_t>(&region.groups[group].bins[bin]) - 4;
        next_link(tail) = next_link(head);
        previous_link(tail) = head;
        next_link(head) = tail;
        previous_link(next_link(tail)) = tail;
        if (next_link(tail) == previous_link(tail)) {
            const auto bit = 0x80000000u >> (bin & 31u);
            if (region.bin_group_counts[bin]++ == 0) region_mask(bin) |= bit;
            group_mask(bin) |= bit;
        }
        small_tag(tail) = remainder;
        small_tag(tail + remainder - 4) = remainder;
    }
    if (wanted > used) {
        small_tag(block) = wanted + 1;
        small_tag(block + wanted - 4) = wanted + 1;
    }
    return 1;
}

}

// === src/core/crt_small_heap_initialize.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D12B9..006D1300. Capture the late threshold before both read-and-clear operations.
__declspec(noinline) std::int32_t __cdecl initialize_small_heap_006d12b9(volatile std::uint32_t threshold) {
    using Word = std::uint32_t;
    const auto handle = *static_cast<HANDLE const volatile*>(&crt_heap_handle_00faeb68);
    auto* const storage = static_cast<CrtSmallHeader*>(HeapAlloc(handle, 0, 0x140));
    *static_cast<CrtSmallHeader* volatile*>(&crt_small_headers_00faeb60) = storage;
    if (storage == nullptr) return 0;
    const Word wanted = threshold;
    auto* const deferred = reinterpret_cast<volatile Word*>(&crt_small_deferred_00faeb58);
    const auto previous_deferred = *deferred;
    (void)previous_deferred;
    *deferred = 0;
    auto* const count = static_cast<volatile Word*>(&crt_small_count_00faeb5c);
    const auto previous_count = *count;
    (void)previous_count;
    *count = 0;
    *static_cast<CrtSmallHeader* volatile*>(&crt_small_cursor_00faeb50) = storage;
    crt_small_heap_threshold_00faeb64 = wanted;
    *static_cast<volatile Word*>(&crt_small_capacity_00faeb48) = 16;
    return 1;
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/core/crt_small_heap_find.cpp ===
namespace nr2003::core {

void* __cdecl crt_small_heap_find_006d1301(void* allocation) {
    const auto count = crt_small_count_00faeb5c;
    auto position = reinterpret_cast<std::uintptr_t>(crt_small_headers_00faeb60);
    const auto end = position + count * 20U;
    while (position < end) {
        auto* header = reinterpret_cast<CrtSmallHeader*>(position);
        if (reinterpret_cast<std::uintptr_t>(allocation) -
            reinterpret_cast<std::uintptr_t>(header->reservation) < 0x100000U) return header;
        position += 20;
    }
    return nullptr;
}

}

// === src/core/crt_small_heap_region.cpp ===
namespace nr2003::core {

const CrtSmallHeapState main_small_heap{
    crt_heap_handle_00faeb68, crt_small_capacity_00faeb48, crt_small_deferred_group_00faeb4c,
    crt_small_cursor_00faeb50, crt_small_deferred_00faeb58, crt_small_count_00faeb5c, crt_small_headers_00faeb60
};

// Main 006D195E, Server 006D146E.
CrtSmallHeader* create_small_region(const CrtSmallHeapState& state) {
    if (state.count == state.capacity) {
        auto* expanded = static_cast<CrtSmallHeader*>(HeapReAlloc(state.heap, 0,
            state.headers, (state.capacity * 5U + 0x50U) * 4U));
        if (!expanded) return nullptr;
        state.capacity += 16;
        state.headers = expanded;
    }
    auto* header = state.headers + state.count;
    header->region = static_cast<CrtSmallRegion*>(HeapAlloc(state.heap, HEAP_ZERO_MEMORY, 0x41C4));
    if (header->region) {
        header->reservation = static_cast<std::uint8_t*>(VirtualAlloc(nullptr, 0x100000, MEM_RESERVE, PAGE_READWRITE));
        if (header->reservation) {
            header->available_groups = 0xFFFFFFFF;
            header->first_bins = 0;
            header->second_bins = 0;
            ++state.count;
            header->region->active_group = -1;
            return header;
        }
        HeapFree(state.heap, 0, header->region);
    }
    return nullptr;
}

CrtSmallHeader* __cdecl create_small_region_006d195e() { return create_small_region(main_small_heap); }

}

// === src/core/crt_small_heap_group.cpp ===
namespace nr2003::core {

std::int32_t __cdecl commit_small_group_006d1a0f(CrtSmallHeader* header) {
    auto* region = header->region;
    std::uint32_t index = 0;
    for (auto mask = header->available_groups; (mask & 0x80000000U) == 0; mask <<= 1) ++index;
    auto& group = region->groups[index];
    const auto group_address = reinterpret_cast<std::uintptr_t>(&group);
    for (unsigned bin = 0; bin < 63; ++bin) {
        auto* anchor = reinterpret_cast<void*>(group_address + bin * 8U);
        group.bins[bin].previous = anchor;
        group.bins[bin].next = anchor;
    }
    const auto base = reinterpret_cast<std::uintptr_t>(header->reservation) + index * 0x8000U;
    if (!VirtualAlloc(reinterpret_cast<void*>(base), 0x8000, MEM_COMMIT, PAGE_READWRITE)) return -1;
    for (unsigned page = 0; base <= base + 0x7000U && page < 8; ++page) {
        auto* words = reinterpret_cast<std::uint32_t*>(base + page * 0x1000U);
        words[2] = 0xFFFFFFFF;
        words[0x3FF] = 0xFFFFFFFF;
        words[3] = 0xFF0;
        words[4] = reinterpret_cast<std::uintptr_t>(words) + 0x100C;
        words[5] = reinterpret_cast<std::uintptr_t>(words) - 0xFF4;
        words[0x3FE] = 0xFF0;
    }
    group.bins[63].next = reinterpret_cast<void*>(base + 12);
    *reinterpret_cast<std::uint32_t*>(base + 20) = group_address + 0x1F8;
    group.bins[63].previous = reinterpret_cast<void*>(base + 0x700C);
    *reinterpret_cast<std::uint32_t*>(base + 0x7010) = group_address + 0x1F8;
    region->first_masks[index] = 0;
    region->second_masks[index] = 1;
    const auto previous_count = region->bin_group_counts[63];
    region->bin_group_counts[63] = static_cast<std::uint8_t>(previous_count + 1);
    if (previous_count == 0) header->second_bins |= 1;
    header->available_groups &= ~(0x80000000U >> (index & 31));
    return static_cast<std::int32_t>(index);
}

}

// === src/core/crt_small_heap_free.cpp ===
namespace nr2003::core {

namespace {

constexpr std::uint32_t group_shift = 15;
constexpr std::uint32_t group_size = 1U << group_shift;

std::uintptr_t address(const void* pointer) {
    return reinterpret_cast<std::uintptr_t>(pointer);
}

std::uint32_t volatile& boundary_tag(std::uintptr_t block) {
    return *reinterpret_cast<std::uint32_t volatile*>(block);
}

void* volatile& next_link(void* node) {
    return *reinterpret_cast<void* volatile*>(address(node) + 4U);
}

void* volatile& previous_link(void* node) {
    return *reinterpret_cast<void* volatile*>(address(node) + 8U);
}

std::uint32_t bin_index(std::uint32_t size) {
    const auto index = (size >> 4) - 1U;
    return index < 63U ? index : 63U;
}

std::uint32_t index_bit(std::uint32_t index) {
    return 0x80000000U >> (index & 31U);
}

std::uint32_t& group_bin_mask(CrtSmallRegion& region, std::uint32_t group, std::uint32_t bin) {
    return bin < 32U ? region.first_masks[group] : region.second_masks[group];
}

std::uint32_t& region_bin_mask(CrtSmallHeader& header, std::uint32_t bin) {
    return bin < 32U ? header.first_bins : header.second_bins;
}

void unlink_block(CrtSmallHeader& header, CrtSmallRegion& region, std::uint32_t group,
    std::uint32_t bin, void* block) {
    auto* const first = next_link(block);
    if (first == previous_link(block)) {
        const auto clear_bit = ~index_bit(bin);
        group_bin_mask(region, group, bin) &= clear_bit;
        if (--region.bin_group_counts[bin] == 0) {
            region_bin_mask(header, bin) &= clear_bit;
        }
    }

    auto* const previous = previous_link(block);
    auto* const next = next_link(block);
    next_link(previous) = next;
    // The first store can overlap the block's own link cells.
    auto* const new_next = next_link(block);
    auto* const new_previous = previous_link(block);
    previous_link(new_next) = new_previous;
}

} // namespace

// Stock Main 006D132C..006D1655 and Server 006D0E3C..006D1165.
void free_small_block(const CrtSmallHeapState& state, CrtSmallHeader* header, void* pointer) {
    auto& region = *header->region;
    const auto group_index = (address(pointer) - address(header->reservation)) >> group_shift;
    auto& group = region.groups[group_index];
    auto block = address(pointer) - 4U;
    auto size = boundary_tag(block) - 1U;
    if ((size & 1U) != 0) return;

    const auto next = block + size;
    const auto next_tag = boundary_tag(next);
    const auto previous_tag = boundary_tag(block - 4U);
    if ((next_tag & 1U) == 0) {
        unlink_block(*header, region, group_index, bin_index(next_tag), reinterpret_cast<void*>(next));
        size += next_tag;
    }

    const bool merge_previous = (previous_tag & 1U) == 0;
    if (merge_previous) {
        block -= previous_tag;
        size += previous_tag;
    }

    const auto bin = bin_index(size);
    bool insert = true;
    if (merge_previous) {
        // A block in the same bin keeps its position in the list.
        const auto previous_bin = bin_index(previous_tag);
        insert = previous_bin != bin;
        if (insert) {
            unlink_block(*header, region, group_index, previous_bin, reinterpret_cast<void*>(block));
        }
    }

    if (insert) {
        auto* const node = reinterpret_cast<void*>(block);
        // Sentinel addresses use the same offsets as free blocks, without a size tag.
        auto* const anchor = reinterpret_cast<void*>(address(&group.bins[bin]) - 4U);
        next_link(node) = next_link(anchor);
        previous_link(node) = anchor;
        next_link(anchor) = node;
        previous_link(next_link(node)) = node;
        auto* const first = next_link(node);
        if (first == previous_link(node)) {
            auto& count = region.bin_group_counts[bin];
            const auto old_count = count;
            count = static_cast<std::uint8_t>(old_count + 1U);
            const auto bit = index_bit(bin);
            if (old_count == 0) region_bin_mask(*header, bin) |= bit;
            group_bin_mask(region, group_index, bin) |= bit;
        }
    }

    boundary_tag(block) = size;
    boundary_tag(block + size - 4U) = size;
    if (--group.allocation_count != 0) return;

    if (auto* deferred = state.deferred) {
        const auto old_group = state.deferred_group;
        auto* const base = reinterpret_cast<void*>(address(deferred->reservation) + old_group * group_size);
        VirtualFree(base, group_size, MEM_DECOMMIT);

        const auto bit = index_bit(state.deferred_group);
        state.deferred->available_groups |= bit;
        deferred = state.deferred;
        const auto decommitted_group = state.deferred_group;
        deferred->region->second_masks[decommitted_group] = 0;
        --state.deferred->region->bin_group_counts[63];
        deferred = state.deferred;
        if (deferred->region->bin_group_counts[63] == 0) {
            deferred->second_bins &= ~1U;
            deferred = state.deferred;
        }

        if (deferred->available_groups == 0xFFFFFFFFU) {
            VirtualFree(deferred->reservation, 0, MEM_RELEASE);
            auto* const removed_region = state.deferred->region;
            HeapFree(state.heap, 0, removed_region);

            const auto count = state.count;
            const auto headers = address(state.headers);
            auto* const removed = state.deferred;
            const auto removed_address = address(removed);
            constexpr auto header_size = sizeof(CrtSmallHeader);
            const auto bytes = headers + (count - 1U) * header_size - removed_address;
            crt_move_006c5390(removed, reinterpret_cast<const void*>(removed_address + header_size), bytes);
            --state.count;
            if (address(header) > address(state.deferred)) {
                header = reinterpret_cast<CrtSmallHeader*>(address(header) - header_size);
            }
            state.cursor = state.headers;
        }
    }
    state.deferred_group = group_index;
    state.deferred = header;
}

void __cdecl crt_small_heap_free_006d132c(void* header, void* pointer) {
    free_small_block(main_small_heap, static_cast<CrtSmallHeader*>(header), pointer);
}

}
