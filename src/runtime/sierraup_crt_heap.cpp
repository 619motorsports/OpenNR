#include "core/crt_small_heap.h"

#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace nr2003::runtime::sierraup {

extern HANDLE crt_heap_004ca448;
extern void* crt_small_blocks_004ca228;
extern void* crt_small_block_cursor_004ca21c;
extern unsigned crt_small_block_count_004ca224;
extern unsigned crt_small_block_state_004ca220;
extern unsigned crt_small_block_capacity_004ca214;
void crt_lock_0048f5fe(int lock);
void crt_unlock_0048f65f(int lock);

using NewHandler = int (__cdecl*)(std::uint32_t);
int volatile crt_new_mode_004ca1c4;
NewHandler volatile crt_new_handler_004ca1c8;
std::uint32_t crt_small_block_limit_004c81ec = 0x3f8;

namespace {
using core::CrtSmallBin;
using core::CrtSmallHeader;
using core::CrtSmallRegion;
using Byte = std::uint8_t;
using Word = std::uint32_t;
static_assert(sizeof(void*) == sizeof(Word));

constexpr Word region_size = 0x100000;
constexpr Word group_size = 0x8000;
constexpr Word page_size = 0x1000;
constexpr Word last_bin = 63;
constexpr Word max_request = 0xffffffe0;
Word deferred_group_004ca218;

Word address(const void* p) { return reinterpret_cast<Word>(p); }
CrtSmallHeader* headers() { return static_cast<CrtSmallHeader*>(crt_small_blocks_004ca228); }
CrtSmallHeader* deferred() { return reinterpret_cast<CrtSmallHeader*>(crt_small_block_state_004ca220); }
Word bit(Word index) { return 0x80000000u >> (index & 31u); }
Word first_set(Word mask) {
    unsigned long highest;
    _BitScanReverse(&highest, mask);
    return 31u - highest;
}
Word bin_for(Word size) {
    const auto bin = (size >> 4) - 1u;
    return bin < last_bin ? bin : last_bin;
}

Byte* bytes(void* pointer) { return static_cast<Byte*>(pointer); }
Word& tag(Byte* block) { return *reinterpret_cast<Word*>(block); }
CrtSmallBin& links(void* block) { return *reinterpret_cast<CrtSmallBin*>(bytes(block) + 4); }
Byte* head(CrtSmallRegion& region, Word group, Word bin) {
    return reinterpret_cast<Byte*>(&region.groups[group].bins[bin]) - 4;
}
Word& group_mask(CrtSmallRegion& region, Word group, Word bin) {
    return bin < 32 ? region.first_masks[group] : region.second_masks[group];
}
Word& region_mask(CrtSmallHeader& header, Word bin) {
    return bin < 32 ? header.first_bins : header.second_bins;
}

void unlink(CrtSmallHeader& header, Word group, Word bin, Byte* block) {
    auto& region = *header.region;
    const auto link = links(block);
    if (link.next == link.previous) {
        group_mask(region, group, bin) &= ~bit(bin);
        if (--region.bin_group_counts[bin] == 0) region_mask(header, bin) &= ~bit(bin);
    }
    links(link.previous).next = link.next;
    links(link.next).previous = link.previous;
}

void insert(CrtSmallHeader& header, Word group, Word bin, Byte* block) {
    auto& region = *header.region;
    auto* sentinel = head(region, group, bin);
    auto& list = links(sentinel);
    auto& entry = links(block);
    entry = {list.next, sentinel};
    list.next = block;
    links(entry.next).previous = block;
    if (entry.next == entry.previous) {
        if (region.bin_group_counts[bin]++ == 0) region_mask(header, bin) |= bit(bin);
        group_mask(region, group, bin) |= bit(bin);
    }
}

void write_tags(Byte* block, Word size, Word allocated) {
    tag(block) = size + allocated;
    tag(block + size - 4) = size + allocated;
}

// 004963B1. A descriptor owns separate heap metadata and virtual pages.
CrtSmallHeader* create_region() {
    if (crt_small_block_count_004ca224 == crt_small_block_capacity_004ca214) {
        const auto base = address(headers());
        const auto cursor_offset = address(crt_small_block_cursor_004ca21c) - base;
        const auto capacity = crt_small_block_capacity_004ca214 + 16;
        auto* resized = HeapReAlloc(crt_heap_004ca448, 0, headers(), capacity * sizeof(CrtSmallHeader));
        if (!resized) return nullptr;
        crt_small_blocks_004ca228 = resized;
        crt_small_block_capacity_004ca214 = capacity;
        // Keep the cursor usable even if the following metadata allocation or commit fails.
        crt_small_block_cursor_004ca21c = bytes(resized) + cursor_offset;
    }
    auto* header = headers() + crt_small_block_count_004ca224;
    header->region = static_cast<CrtSmallRegion*>(HeapAlloc(crt_heap_004ca448, HEAP_ZERO_MEMORY, sizeof(CrtSmallRegion)));
    if (!header->region) return nullptr;
    header->reservation = static_cast<Byte*>(VirtualAlloc(nullptr, region_size, MEM_RESERVE, PAGE_READWRITE));
    if (!header->reservation) {
        HeapFree(crt_heap_004ca448, 0, header->region);
        return nullptr;
    }
    header->available_groups = UINT32_MAX;
    header->first_bins = header->second_bins = 0;
    ++crt_small_block_count_004ca224;
    header->region->active_group = -1;
    return header;
}

// 00496462. Each committed group contains eight separately fenced pages.
int commit_group(CrtSmallHeader& header) {
    auto& region = *header.region;
    const auto group = first_set(header.available_groups);
    for (Word bin = 0; bin < last_bin; ++bin) {
        auto* sentinel = head(region, group, bin);
        links(sentinel) = {sentinel, sentinel};
    }
    auto* pages = header.reservation + group * group_size;
    if (!VirtualAlloc(pages, group_size, MEM_COMMIT, PAGE_READWRITE)) return -1;
    auto* sentinel = head(region, group, last_bin);
    auto* previous = sentinel;
    for (Word offset = 0; offset < group_size; offset += page_size) {
        auto* page = pages + offset;
        auto* block = page + 12;
        tag(page + 8) = tag(page + page_size - 4) = UINT32_MAX;
        write_tags(block, 0xff0, 0);
        links(previous).next = block;
        links(block).previous = previous;
        previous = block;
    }
    links(previous).next = sentinel;
    links(sentinel).previous = previous;
    region.first_masks[group] = 0;
    region.second_masks[group] = 1;
    if (region.bin_group_counts[last_bin]++ == 0) header.second_bins |= 1;
    header.available_groups &= ~bit(group);
    return static_cast<int>(group);
}

// 004960A8. Try committed space before committing a group or reserving a region.
void* allocate_small(Word requested) {
    const auto total = (requested + 23u) & ~15u;
    const auto bin = bin_for(total);
    const Word first_mask = bin < 32 ? UINT32_MAX >> bin : 0;
    const Word second_mask = bin < 32 ? UINT32_MAX : UINT32_MAX >> (bin - 32);
    auto* const first = headers();
    auto* const end = first + crt_small_block_count_004ca224;
    auto* const cursor = static_cast<CrtSmallHeader*>(crt_small_block_cursor_004ca21c);
    const auto fits = [=](const CrtSmallHeader& header) {
        return (header.first_bins & first_mask) || (header.second_bins & second_mask);
    };
    auto* header = cursor;
    while (header != end && !fits(*header)) ++header;
    if (header == end) {
        header = first;
        while (header != cursor && !fits(*header)) ++header;
        if (header == cursor) {
            while (header != end && !header->available_groups) ++header;
            if (header == end) {
                header = first;
                while (header != cursor && !header->available_groups) ++header;
                if (header == cursor) header = create_region();
            }
            if (!header) return nullptr;
            header->region->active_group = commit_group(*header);
            if (header->region->active_group == -1) return nullptr;
        }
    }
    auto& region = *header->region;
    const auto group_fits = [&](Word group) {
        return (region.first_masks[group] & first_mask) || (region.second_masks[group] & second_mask);
    };
    Word group = static_cast<Word>(region.active_group);
    if (group == UINT32_MAX || !group_fits(group)) {
        group = 0;
        while (!group_fits(group)) ++group;
    }
    const auto low = region.first_masks[group] & first_mask;
    const auto selected = low ? first_set(low) : 32u + first_set(region.second_masks[group] & second_mask);
    auto* block = bytes(region.groups[group].bins[selected].next);
    const auto remainder = tag(block) - total;
    crt_small_block_cursor_004ca21c = header;
    const auto next_bin = bin_for(remainder);
    if (!remainder || next_bin != selected) {
        unlink(*header, group, selected, block);
        if (remainder) insert(*header, group, next_bin, block);
    }
    if (remainder) write_tags(block, remainder, 0);
    auto* allocated = block + remainder;
    write_tags(allocated, total, 1);
    if (region.groups[group].allocation_count++ == 0 && header == deferred() && group == deferred_group_004ca218)
        crt_small_block_state_004ca220 = 0;
    region.active_group = static_cast<int>(group);
    return allocated + 4;
}

// 00495D52. Membership is an unsigned distance from the reservation base.
CrtSmallHeader* find_small(void* pointer) {
    auto* const end = headers() + crt_small_block_count_004ca224;
    for (auto* header = headers(); header != end; ++header)
        if (address(pointer) - address(header->reservation) < region_size) return header;
    return nullptr;
}

void defer_empty_group(CrtSmallHeader* header, Word group) {
    if (auto* old = deferred()) {
        const auto old_group = deferred_group_004ca218;
        VirtualFree(old->reservation + old_group * group_size, group_size, MEM_DECOMMIT);
        old->available_groups |= bit(old_group);
        old->region->second_masks[old_group] = 0;
        if (--old->region->bin_group_counts[last_bin] == 0) old->second_bins &= ~1u;
        if (old->available_groups == UINT32_MAX) {
            VirtualFree(old->reservation, 0, MEM_RELEASE);
            HeapFree(crt_heap_004ca448, 0, old->region);
            auto* const end = headers() + crt_small_block_count_004ca224;
            std::memmove(old, old + 1, (end - (old + 1)) * sizeof(CrtSmallHeader));
            --crt_small_block_count_004ca224;
            if (header > old) --header;
            crt_small_block_cursor_004ca21c = headers();
        }
    }
    crt_small_block_state_004ca220 = address(header);
    deferred_group_004ca218 = group;
}

// 00495D7D. The caller supplies a live allocation and holds lock 9.
void free_small(CrtSmallHeader* header, void* pointer) {
    const auto group = (address(pointer) - address(header->reservation)) / group_size;
    auto* block = bytes(pointer) - 4;
    auto size = tag(block) - 1;
    auto* next = block + size;
    const auto previous_size = tag(block - 4);
    const auto next_size = tag(next);
    if (!(next_size & 1u)) {
        unlink(*header, group, bin_for(next_size), next);
        size += next_size;
    }
    auto bin = bin_for(size);
    bool needs_insert = true;
    if (!(previous_size & 1u)) {
        block -= previous_size;
        size += previous_size;
        const auto previous_bin = bin_for(previous_size);
        bin = bin_for(size);
        needs_insert = previous_bin != bin;
        if (needs_insert) unlink(*header, group, previous_bin, block);
    }
    if (needs_insert) insert(*header, group, bin, block);
    write_tags(block, size, 0);
    if (--header->region->groups[group].allocation_count == 0) defer_empty_group(header, group);
}

// 0049655D. Resize within the current page without moving its payload.
bool resize_small(CrtSmallHeader& header, void* pointer, Word requested) {
    auto* block = bytes(pointer) - 4;
    const auto old_size = tag(block) - 1;
    const auto new_size = (requested + 23u) & ~15u;
    auto* next = block + old_size;
    const auto next_tag = tag(next);
    if (new_size == old_size) return true;
    if (new_size > old_size && ((next_tag & 1u) || old_size + next_tag < new_size))
        return false;

    const auto group = (address(pointer) - address(header.reservation)) / group_size;
    if (new_size < old_size) write_tags(block, new_size, 1);
    Word tail_size = old_size - new_size;
    if (!(next_tag & 1u)) {
        unlink(header, group, bin_for(next_tag), next);
        tail_size += next_tag;
    }
    if (tail_size) {
        auto* tail = block + new_size;
        insert(header, group, bin_for(tail_size), tail);
        write_tags(tail, tail_size, 0);
    }
    if (new_size > old_size) write_tags(block, new_size, 1);
    return true;
}

void* try_small(Word requested) {
    crt_lock_0048f5fe(9);
    auto* result = allocate_small(requested);
    crt_unlock_0048f65f(9);
    return result;
}

Word rounded_size(Word requested) { return ((requested ? requested : 1u) + 15u) & ~15u; }

// 00495CF9. The callback runs after the allocator releases lock 9.
bool retry(Word requested) {
    const auto handler = crt_new_handler_004ca1c8;
    return handler && handler(requested) != 0;
}

// 0048F103 and 0048F12F.
void* allocate(Word size, int new_mode) {
    if (size > max_request) return nullptr;
    do {
        if (size <= crt_small_block_limit_004c81ec)
            if (auto* result = try_small(size)) return result;
        if (auto* result = HeapAlloc(crt_heap_004ca448, 0, rounded_size(size))) return result;
    } while (new_mode && retry(size));
    return nullptr;
}
} // namespace

void* crt_allocate_0048f0f1(Word size) { return allocate(size, crt_new_mode_004ca1c4); }
void* cpp_allocate_0048c65e(Word size) { return allocate(size, 1); }

void* crt_calloc_004904b3(Word count, Word size) {
    const auto requested = count * size;
    const auto rounded = requested <= max_request ? rounded_size(requested) : requested;
    do {
        if (rounded <= max_request) {
            if (requested <= crt_small_block_limit_004c81ec) {
                if (auto* result = try_small(requested)) {
                    std::memset(result, 0, requested);
                    return result;
                }
            }
            if (auto* result = HeapAlloc(crt_heap_004ca448, HEAP_ZERO_MEMORY, rounded)) return result;
        }
    } while (crt_new_mode_004ca1c4 && retry(rounded));
    return nullptr;
}

void crt_free_0048f17d(void* pointer) {
    if (!pointer) return;
    crt_lock_0048f5fe(9);
    if (auto* header = find_small(pointer)) {
        free_small(header, pointer);
        crt_unlock_0048f65f(9);
        return;
    }
    crt_unlock_0048f65f(9);
    HeapFree(crt_heap_004ca448, 0, pointer);
}

// 004902B1. A failed move leaves the old allocation alive.
void* crt_reallocate_004902b1(void* pointer, Word size) {
    if (!pointer) return crt_allocate_0048f0f1(size);
    if (!size) {
        crt_free_0048f17d(pointer);
        return nullptr;
    }
    do {
        if (size <= max_request) {
            crt_lock_0048f5fe(9);
            if (auto* header = find_small(pointer)) {
                if (size <= crt_small_block_limit_004c81ec && resize_small(*header, pointer, size)) {
                    crt_unlock_0048f65f(9);
                    return pointer;
                }
                const auto index = header - headers();
                auto* output = size <= crt_small_block_limit_004c81ec ? allocate_small(size) : nullptr;
                if (!output) {
                    size = rounded_size(size);
                    output = HeapAlloc(crt_heap_004ca448, 0, size);
                }
                if (output) {
                    const auto old_size = tag(bytes(pointer) - 4) - 1;
                    std::memcpy(output, pointer, size < old_size ? size : old_size);
                    free_small(headers() + index, pointer);
                }
                crt_unlock_0048f65f(9);
                if (output) return output;
            } else {
                crt_unlock_0048f65f(9);
                size = rounded_size(size);
                if (auto* output = HeapReAlloc(crt_heap_004ca448, 0, pointer, size)) return output;
            }
        }
    } while (crt_new_mode_004ca1c4 && retry(size));
    return nullptr;
}

// 004903E9. Small-block size excludes both boundary tags.
Word crt_heap_size_004903e9(void* pointer) {
    crt_lock_0048f5fe(9);
    if (find_small(pointer)) {
        const auto size = tag(bytes(pointer) - 4) - 9;
        crt_unlock_0048f65f(9);
        return size;
    }
    crt_unlock_0048f65f(9);
    return static_cast<Word>(HeapSize(crt_heap_004ca448, 0, pointer));
}

} // namespace nr2003::runtime::sierraup
