#include "../core/crt_small_heap.h"

#include <intrin.h>

namespace nr::graphics {
using nr2003::core::CrtSmallBin;
using nr2003::core::CrtSmallHeader;
using nr2003::core::CrtSmallRegion;
using Word = std::uint32_t;
using Byte = std::uint8_t;

extern HANDLE volatile dxg_crt_heap_100e17a4;
extern volatile Word dxg_crt_small_capacity_100e1788;
extern volatile Word dxg_crt_deferred_group_100e178c;
extern CrtSmallHeader* volatile dxg_crt_small_cursor_100e1790;
extern CrtSmallHeader* volatile dxg_crt_deferred_region_100e1794;
extern volatile std::int32_t dxg_crt_small_count_100e1798;
extern CrtSmallHeader* volatile dxg_crt_small_headers_100e179c;

namespace {
constexpr Word region_size = 0x100000;
constexpr Word group_size = 0x8000;
constexpr Word page_size = 0x1000;
constexpr Word word_size = sizeof(Word);
constexpr Word page_free_size = 0xff0;
constexpr Word last_bin = 63;

Word bit_for(Word index) { return 0x80000000u >> (index & 31u); }

Word first_set(Word mask) {
    unsigned long highest;
    _BitScanReverse(&highest, mask);
    return 31u - highest;
}

Word size_bin(Word size) {
    const auto index = (size >> 4) - 1u;
    return index < last_bin ? index : last_bin;
}

Byte* address(void* pointer) { return static_cast<Byte*>(pointer); }
Word& tag(void* block) { return *static_cast<Word*>(block); }
CrtSmallBin& links(void* block) { return *reinterpret_cast<CrtSmallBin*>(address(block) + word_size); }

// Bin heads are stored at the same offset as a free block's links.
Byte* bin_head(CrtSmallRegion& region, Word group, Word bin) {
    return reinterpret_cast<Byte*>(&region.groups[group].bins[bin]) - word_size;
}

Word& group_mask(CrtSmallRegion& region, Word group, Word bin) {
    return bin < 32u ? region.first_masks[group] : region.second_masks[group];
}

Word& region_mask(CrtSmallHeader& header, Word bin) {
    return bin < 32u ? header.first_bins : header.second_bins;
}

void unlink(CrtSmallHeader& header, Word group, Word bin, void* block) {
    auto& region = *header.region;
    const auto& link = links(block);
    if (link.next == link.previous) {
        const auto clear = ~bit_for(bin);
        group_mask(region, group, bin) &= clear;
        if (--region.bin_group_counts[bin] == 0) region_mask(header, bin) &= clear;
    }
    links(link.previous).next = link.next;
    links(link.next).previous = link.previous;
}

void insert(CrtSmallHeader& header, Word group, Word bin, void* block) {
    auto& region = *header.region;
    auto* head = bin_head(region, group, bin);
    auto& list = links(head);
    auto& entry = links(block);
    entry.next = list.next;
    entry.previous = head;
    list.next = block;
    links(entry.next).previous = block;
    if (entry.next == entry.previous) {
        const auto bit = bit_for(bin);
        if (region.bin_group_counts[bin]++ == 0) region_mask(header, bin) |= bit;
        group_mask(region, group, bin) |= bit;
    }
}

void write_tags(Byte* block, Word size, Word allocated) {
    tag(block) = size + allocated;
    tag(block + size - word_size) = size + allocated;
}

// 1008E1C9. The header table grows sixteen entries at a time.
CrtSmallHeader* create_region() {
    const auto count = dxg_crt_small_count_100e1798;
    const auto capacity = dxg_crt_small_capacity_100e1788;
    if (static_cast<Word>(count) == capacity) {
        auto* headers = static_cast<CrtSmallHeader*>(HeapReAlloc(dxg_crt_heap_100e17a4, 0,
            dxg_crt_small_headers_100e179c, (capacity + 16) * sizeof(CrtSmallHeader)));
        if (!headers) return nullptr;
        dxg_crt_small_capacity_100e1788 += 16;
        dxg_crt_small_headers_100e179c = headers;
    }
    auto* header = dxg_crt_small_headers_100e179c + dxg_crt_small_count_100e1798;
    header->region = static_cast<CrtSmallRegion*>(HeapAlloc(dxg_crt_heap_100e17a4, HEAP_ZERO_MEMORY, sizeof(CrtSmallRegion)));
    if (!header->region) return nullptr;
    header->reservation = static_cast<Byte*>(VirtualAlloc(nullptr, region_size, MEM_RESERVE, PAGE_READWRITE));
    if (!header->reservation) {
        HeapFree(dxg_crt_heap_100e17a4, 0, header->region);
        return nullptr;
    }
    header->available_groups = UINT32_MAX;
    header->first_bins = header->second_bins = 0;
    ++dxg_crt_small_count_100e1798;
    header->region->active_group = -1;
    return header;
}

// 1008E27A. Eight pages start as one free block each in bin 63.
int commit_group(CrtSmallHeader& header) {
    auto& region = *header.region;
    const auto group = first_set(header.available_groups);
    for (Word bin = 0; bin < last_bin; ++bin) {
        auto* head = bin_head(region, group, bin);
        links(head) = {head, head};
    }
    auto* pages = header.reservation + group * group_size;
    if (!VirtualAlloc(pages, group_size, MEM_COMMIT, PAGE_READWRITE)) return -1;
    auto* head = bin_head(region, group, last_bin);
    auto* previous = head;
    for (Word offset = 0; offset < group_size; offset += page_size) {
        auto* page = pages + offset;
        auto* block = page + 12;
        tag(page + 8) = UINT32_MAX;
        tag(page + page_size - word_size) = UINT32_MAX;
        write_tags(block, page_free_size, 0);
        links(previous).next = block;
        links(block).previous = previous;
        previous = block;
    }
    links(previous).next = head;
    links(head).previous = previous;
    region.first_masks[group] = 0;
    region.second_masks[group] = 1;
    if (region.bin_group_counts[last_bin]++ == 0) header.second_bins |= 1;
    header.available_groups &= ~bit_for(group);
    return static_cast<int>(group);
}

// 1008DDC4. Keep one empty group committed until another group becomes empty.
void defer_empty_group(CrtSmallHeader* header, Word group) {
    if (auto* old = dxg_crt_deferred_region_100e1794) {
        const auto old_group = dxg_crt_deferred_group_100e178c;
        VirtualFree(old->reservation + old_group * group_size, group_size, MEM_DECOMMIT);
        old->available_groups |= bit_for(old_group);
        old->region->second_masks[old_group] = 0;
        if (--old->region->bin_group_counts[last_bin] == 0) old->second_bins &= ~1u;
        if (old->available_groups == UINT32_MAX) {
            VirtualFree(old->reservation, 0, MEM_RELEASE);
            HeapFree(dxg_crt_heap_100e17a4, 0, old->region);
            auto* first = dxg_crt_small_headers_100e179c;
            const auto end = first + dxg_crt_small_count_100e1798;
            for (auto* entry = old; entry + 1 != end; ++entry) *entry = entry[1];
            --dxg_crt_small_count_100e1798;
            if (header > old) --header;
            dxg_crt_small_cursor_100e1790 = first;
        }
    }
    dxg_crt_deferred_group_100e178c = group;
    dxg_crt_deferred_region_100e1794 = header;
}
}

// 1008DEC0. Prefer the current region and group; take space from the end of a free block.
void* __cdecl dxg_crt_allocate_small_1008dec0(Word size) {
    auto* first = dxg_crt_small_headers_100e179c;
    auto* end = first + dxg_crt_small_count_100e1798;
    auto* cursor = dxg_crt_small_cursor_100e1790;
    const auto total = (size + 23u) & ~15u;
    const auto start_bin = (static_cast<std::int32_t>(total) >> 4) - 1;
    const Word first_mask = start_bin < 32 ? UINT32_MAX >> (start_bin & 31) : 0;
    const Word second_mask = start_bin < 32 ? UINT32_MAX : UINT32_MAX >> (start_bin & 31);
    const auto fits = [=](const CrtSmallHeader& entry) {
        return (entry.first_bins & first_mask) || (entry.second_bins & second_mask);
    };
    auto* header = cursor;
    while (header < end && !fits(*header)) ++header;
    if (header == end) {
        header = first;
        while (header < cursor && !fits(*header)) ++header;
        if (header == cursor) {
            while (header < end && !header->available_groups) ++header;
            if (header == end) {
                header = first;
                while (header < cursor && !header->available_groups) ++header;
                if (header == cursor) header = create_region();
            }
            if (!header) return nullptr;
            header->region->active_group = commit_group(*header);
            if (header->region->active_group == -1) return nullptr;
        }
    }
    dxg_crt_small_cursor_100e1790 = header;
    auto& region = *header->region;
    const auto group_fits = [&](Word group) {
        return (region.first_masks[group] & first_mask) || (region.second_masks[group] & second_mask);
    };
    Word group = static_cast<Word>(region.active_group);
    if (group == UINT32_MAX || !group_fits(group)) {
        group = 0;
        while (!group_fits(group)) ++group;
    }
    const auto first_available = region.first_masks[group] & first_mask;
    const auto bin = first_available ? first_set(first_available) : 32u + first_set(region.second_masks[group] & second_mask);
    auto* block = address(region.groups[group].bins[bin].next);
    const auto remainder = tag(block) - total;
    const auto next_bin = size_bin(remainder);
    if (!remainder || next_bin != bin) {
        unlink(*header, group, bin, block);
        if (remainder) insert(*header, group, next_bin, block);
    }
    if (remainder) write_tags(block, remainder, 0);
    auto* allocated = block + remainder;
    write_tags(allocated, total, 1);
    if (region.groups[group].allocation_count++ == 0 && header == dxg_crt_deferred_region_100e1794 &&
        group == dxg_crt_deferred_group_100e178c) dxg_crt_deferred_region_100e1794 = nullptr;
    region.active_group = static_cast<int>(group);
    return allocated + word_size;
}

// 1008DB97. Boundary tags let free join both neighboring blocks without a search.
void __cdecl dxg_crt_free_small_1008db97(CrtSmallHeader* header, void* pointer) {
    const auto group = static_cast<Word>(address(pointer) - header->reservation) / group_size;
    auto& region = *header->region;
    auto* block = address(pointer) - word_size;
    auto size = tag(block) - 1;
    if (size & 1u) return;
    auto* next = block + size;
    const auto next_size = tag(next);
    const auto previous_size = tag(block - word_size);
    if (!(next_size & 1u)) {
        unlink(*header, group, size_bin(next_size), next);
        size += next_size;
    }
    auto bin = size_bin(size);
    bool insert_block = true;
    if (!(previous_size & 1u)) {
        block -= previous_size;
        size += previous_size;
        const auto previous_bin = size_bin(previous_size);
        bin = size_bin(size);
        insert_block = previous_bin != bin;
        if (insert_block) unlink(*header, group, previous_bin, block);
    }
    if (insert_block) insert(*header, group, bin, block);
    write_tags(block, size, 0);
    if (--region.groups[group].allocation_count == 0) defer_empty_group(header, group);
}

// 1008E375. A resize can consume or replace the free block after it.
std::int32_t __cdecl dxg_crt_resize_small_1008e375(CrtSmallHeader* header, void* pointer, Word size) {
    const auto group = static_cast<Word>(address(pointer) - header->reservation) / group_size;
    auto* block = address(pointer) - word_size;
    const auto previous_size = tag(block) - 1;
    const auto total = (size + 23u) & ~15u;
    auto* next = block + previous_size;
    const auto next_size = tag(next);
    if (total == previous_size) return 1;

    Word remainder;
    if (total > previous_size) {
        if (next_size & 1u || total > previous_size + next_size) return 0;
        unlink(*header, group, size_bin(next_size), next);
        remainder = previous_size + next_size - total;
    } else {
        write_tags(block, total, 1);
        remainder = previous_size - total;
        if (!(next_size & 1u)) {
            unlink(*header, group, size_bin(next_size), next);
            remainder += next_size;
        }
    }
    if (remainder) {
        auto* tail = block + total;
        insert(*header, group, size_bin(remainder), tail);
        write_tags(tail, remainder, 0);
    }
    if (total > previous_size) write_tags(block, total, 1);
    return 1;
}
}
