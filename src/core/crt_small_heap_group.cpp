#include "crt_small_heap.h"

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
