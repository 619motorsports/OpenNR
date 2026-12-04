#include "crt_small_heap.h"

#include <intrin.h>

namespace nr2003::core {

namespace {
using Word = std::uint32_t;
constexpr auto word_size = sizeof(Word);

template <class Match>
CrtSmallHeader* find_circular_header(std::uintptr_t first, std::uintptr_t end,
                                     std::uintptr_t cursor, const Match& matches) {
    auto position = cursor;
    while (position < end && !matches(*reinterpret_cast<CrtSmallHeader*>(position))) {
        position += sizeof(CrtSmallHeader);
    }
    if (position == end) {
        position = first;
        while (position < cursor && !matches(*reinterpret_cast<CrtSmallHeader*>(position))) {
            position += sizeof(CrtSmallHeader);
        }
        if (position == cursor) return nullptr;
    }
    return reinterpret_cast<CrtSmallHeader*>(position);
}

std::int32_t size_bin(Word size) {
    return (static_cast<std::int32_t>(size) >> 4) - 1;
}

Word first_set_bin(Word mask) {
    unsigned long highest;
    _BitScanReverse(&highest, mask);
    return 31u - highest;
}

Word bit_for(Word bin) {
    return 0x80000000u >> (bin & 31u);
}

Word& group_mask(CrtSmallRegion& region, Word group, Word bin) {
    return bin < 32 ? region.first_masks[group] : region.second_masks[group];
}

Word& region_mask(CrtSmallHeader& header, Word bin) {
    return bin < 32 ? header.first_bins : header.second_bins;
}

CrtSmallBin& links(void* node) {
    return *reinterpret_cast<CrtSmallBin*>(reinterpret_cast<std::uintptr_t>(node) + word_size);
}

// A bin head uses the same link offsets as a free block, but has no size tag.
void* bin_head(CrtSmallBin& bin) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(&bin) - word_size);
}

void write_tags(std::uintptr_t block, Word size, Word in_use) {
    *reinterpret_cast<Word*>(block) = size + in_use;
    *reinterpret_cast<Word*>(block + size - word_size) = size + in_use;
}
}

// Main [006D1655, 006D195E), Server [006D1165, 006D146E).
void* allocate_small_block(const CrtSmallHeapState& state, std::uint32_t size) {
    const auto count = state.count;
    const auto first = reinterpret_cast<std::uintptr_t>(state.headers);
    const auto end = first + count * sizeof(CrtSmallHeader);
    const auto cursor = reinterpret_cast<std::uintptr_t>(state.cursor);
    const auto total = (size + 23u) & ~15u;
    const auto start_bin = size_bin(total);
    const auto eligible = UINT32_MAX >> (static_cast<Word>(start_bin) & 31u);
    const auto first_mask = start_bin < 32 ? eligible : 0u;
    const auto second_mask = start_bin < 32 ? UINT32_MAX : eligible;

    auto* header = find_circular_header(first, end, cursor, [&](const CrtSmallHeader& entry) {
        return (entry.first_bins & first_mask) | (entry.second_bins & second_mask);
    });
    if (!header) {
        header = find_circular_header(first, end, cursor, [](const CrtSmallHeader& entry) {
            return entry.available_groups != 0;
        });
        if (!header) header = create_small_region(state);
        if (!header) return nullptr;
        const auto group = commit_small_group_006d1a0f(header);
        header->region->active_group = group;
        if (group == -1) return nullptr;
    }
    state.cursor = header;

    auto& region = *header->region;
    const auto group_fits = [&](Word group) {
        return (region.first_masks[group] & first_mask) | (region.second_masks[group] & second_mask);
    };
    auto group = static_cast<Word>(region.active_group);
    if (group == UINT32_MAX || !group_fits(group)) {
        group = 0;
        while (!group_fits(group)) ++group;
    }
    auto& selected = region.groups[group];
    const auto first_available = region.first_masks[group] & first_mask;
    const auto bin = first_available ? first_set_bin(first_available) :
        32u + first_set_bin(region.second_masks[group] & second_mask);

    auto* block = selected.bins[bin].next;
    const auto remainder = *static_cast<Word*>(block) - total;
    const auto remainder_class = size_bin(remainder);
    const auto remainder_bin = remainder_class > 63 ? 63 : remainder_class;
    if (remainder_bin != static_cast<std::int32_t>(bin)) {
        auto& link = links(block);
        if (link.next == link.previous) {
            const auto clear = ~bit_for(bin);
            group_mask(region, group, bin) &= clear;
            if (--region.bin_group_counts[bin] == 0) region_mask(*header, bin) &= clear;
        }
        links(link.previous).next = link.next;
        links(link.next).previous = link.previous;

        if (remainder != 0) {
            const auto new_bin = static_cast<Word>(remainder_bin);
            auto& list = selected.bins[new_bin];
            link.next = list.next;
            link.previous = bin_head(list);
            list.next = block;
            links(link.next).previous = block;
            if (link.next == link.previous) {
                const auto bit = bit_for(new_bin);
                if (region.bin_group_counts[new_bin]++ == 0) region_mask(*header, new_bin) |= bit;
                group_mask(region, group, new_bin) |= bit;
            }
        }
    }

    const auto block_start = reinterpret_cast<std::uintptr_t>(block);
    if (remainder != 0) write_tags(block_start, remainder, 0);
    const auto allocated = block_start + remainder;
    write_tags(allocated, total, 1);
    if (selected.allocation_count++ == 0 && state.deferred == header && state.deferred_group == group) {
        state.deferred = nullptr;
    }
    region.active_group = static_cast<std::int32_t>(group);
    return reinterpret_cast<void*>(allocated + word_size);
}

void* __cdecl crt_small_heap_allocate_006d1655(std::uint32_t size) {
    return allocate_small_block(main_small_heap, size);
}

}

