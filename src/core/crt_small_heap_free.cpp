#include "crt_small_heap.h"
#include "crt_memory.h"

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

