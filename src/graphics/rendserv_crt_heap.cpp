#include "../core/scope_exit.h"
#include "../platform/msvc_alias.h"
#ifndef _WIN32
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#if defined(__APPLE__)
#include <malloc/malloc.h>
#elif defined(__linux__)
#include <malloc.h>
#endif

namespace nr::graphics {
namespace {
using Word = std::uint32_t;
struct UnixThreadData {
    std::uint32_t raw[0x74 / 4];
};
thread_local UnixThreadData unix_thread_data{};
} // namespace

extern "C" std::int32_t __cdecl rendserv_crt_initialize_heap_1002e344(std::int32_t) { return 1; }
extern "C" void __cdecl rendserv_crt_destroy_heap_1002e3a1() {}
extern "C" void* __cdecl rendserv_crt_allocate_1002a7cf(Word size) {
    return std::malloc(size == 0 ? 1u : static_cast<std::size_t>(size));
}
extern "C" Word __cdecl rendserv_crt_allocation_size_1002a6e1(void* allocation) {
    if (!allocation) return 0;
#if defined(__APPLE__)
    return static_cast<Word>(::malloc_size(allocation));
#elif defined(__linux__)
    return static_cast<Word>(::malloc_usable_size(allocation));
#else
    return 0;
#endif
}
extern "C" void __cdecl rendserv_crt_free_100307e5(void* allocation) { std::free(allocation); }
extern "C" void* __cdecl rendserv_crt_reallocate_1002a3b2(void* allocation, Word size) {
    if (!allocation) return rendserv_crt_allocate_1002a7cf(size);
    if (size == 0) {
        std::free(allocation);
        return nullptr;
    }
    return std::realloc(allocation, static_cast<std::size_t>(size));
}
extern "C" void* __cdecl rendserv_crt_callocate_1002c914(Word count, Word bytes) {
    const std::size_t total = static_cast<std::size_t>(count) * static_cast<std::size_t>(bytes);
    return std::calloc(1, total == 0 ? 1u : total);
}
extern "C" std::int32_t __cdecl rendserv_crt_init_tls_1002dc0b() { return 1; }
extern "C" void __cdecl rendserv_crt_delete_tls_1002dc5f() {}
extern "C" void* __cdecl rendserv_crt_get_thread_data_1002dc90() { return &unix_thread_data; }
extern "C" std::int32_t* __cdecl rendserv_crt_errno_10032ffb() {
    return reinterpret_cast<std::int32_t*>(&unix_thread_data.raw[2]);
}
extern "C" std::uint32_t* __cdecl rendserv_crt_doserrno_10033004() {
    return &unix_thread_data.raw[3];
}
extern "C" void __cdecl rendserv_crt_free_thread_data_1002dcf7(void*) {}
} // namespace nr::graphics
#else
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <windows.h>

namespace nr::graphics {
extern "C" void __cdecl rendserv_crt_lock_1002c5d7(std::int32_t);
extern "C" void __cdecl rendserv_crt_unlock_1002c638(std::int32_t);
extern "C" void __cdecl rendserv_crt_init_locks_1002c542();
extern "C" void __cdecl rendserv_crt_delete_locks_1002c56b();
extern "C" void __cdecl rendserv_crt_fatal_10029ee0(std::int32_t);
extern "C" std::int32_t* __cdecl rendserv_crt_errno_10032ffb();

namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
using NewHandler = std::int32_t (__cdecl*)(Word);

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");
constexpr Word maximum_request = 0xffffffe0;
constexpr std::int32_t heap_lock = 9;
HANDLE volatile heap_100577e4;
volatile std::int32_t mode_100577e8;
volatile std::int32_t new_mode_10042fc4;
NewHandler volatile new_handler_10042fc0;

Word addr(const void* ptr) { return reinterpret_cast<Word>(ptr); }
void* pointer(Word address) { return reinterpret_cast<void*>(address); }
Word& word(Word address) { return *reinterpret_cast<Word*>(address); }
Byte& byte(Word address) { return *reinterpret_cast<Byte*>(address); }
Word round_request(Word size) { return ((size == 0 ? 1 : size) + 15) & ~15u; }

// Mode 3: headers index the reserved ranges. The bins link boundary tags.
struct SmallGroup {
    Word allocation_count;
    Word links[128];
};
struct SmallRegion {
    std::int32_t active_group;
    Byte bin_group_counts[64];
    Word first_masks[32];
    Word second_masks[32];
    SmallGroup groups[32];
};
struct SmallHeader {
    Word first_bins;
    Word second_bins;
    Word available_groups;
    Word reservation;
    SmallRegion* region;
};
NR_ASSERT_LAYOUT_32((sizeof(SmallHeader) == 0x14 && offsetof(SmallHeader, reservation) == 0x0c &&
              offsetof(SmallHeader, region) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(SmallGroup) == 0x204 && offsetof(SmallGroup, links) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(SmallRegion) == 0x41c4 && offsetof(SmallRegion, bin_group_counts) == 4 &&
              offsetof(SmallRegion, first_masks) == 0x44 && offsetof(SmallRegion, second_masks) == 0xc4 &&
              offsetof(SmallRegion, groups) == 0x144), "");

constexpr Word small_reservation = 0x100000;
constexpr Word small_group_size = 0x8000;
Word capacity_100577c8;
Word deferred_group_100577cc;
SmallHeader* cursor_100577d0;
SmallHeader* deferred_100577d4;
volatile Word count_100577d8;
SmallHeader* headers_100577dc;
Word threshold_100577e0;

// 1002F27E
bool init_small(Word threshold) {
    auto* const storage = static_cast<SmallHeader*>(HeapAlloc(heap_100577e4, 0, 0x140));
    headers_100577dc = storage;
    if (!storage) return false;
    deferred_100577d4 = nullptr;
    count_100577d8 = 0;
    cursor_100577d0 = storage;
    threshold_100577e0 = threshold;
    capacity_100577c8 = 16;
    return true;
}

// 1002F2C6
SmallHeader* find_small(void* allocation) {
    auto* const first = headers_100577dc;
    const Word end = addr(first) + count_100577d8 * sizeof(SmallHeader);
    for (Word entry = addr(first); entry < end; entry += sizeof(SmallHeader)) {
        auto* const header = reinterpret_cast<SmallHeader*>(entry);
        if (addr(allocation) - header->reservation < small_reservation) return header;
    }
    return nullptr;
}

// 1002F923
SmallHeader* create_small_region() {
    if (count_100577d8 == capacity_100577c8) {
        auto* const grown = static_cast<SmallHeader*>(HeapReAlloc(heap_100577e4, 0, headers_100577dc,
            (capacity_100577c8 + 16) * sizeof(SmallHeader)));
        if (!grown) return nullptr;
        capacity_100577c8 += 16;
        headers_100577dc = grown;
    }
    auto* const header = headers_100577dc + count_100577d8;
    header->region = static_cast<SmallRegion*>(HeapAlloc(heap_100577e4, HEAP_ZERO_MEMORY, sizeof(SmallRegion)));
    if (!header->region) return nullptr;
    header->reservation = addr(VirtualAlloc(nullptr, small_reservation, MEM_RESERVE, PAGE_READWRITE));
    if (!header->reservation) {
        HeapFree(heap_100577e4, 0, header->region);
        return nullptr;
    }
    header->available_groups = ~0u;
    header->first_bins = 0;
    header->second_bins = 0;
    ++count_100577d8;
    header->region->active_group = -1;
    return header;
}

Word highest_bit_index(Word bits) {
    Word index = 0;
    while ((bits & 0x80000000u) == 0) {
        bits <<= 1;
        ++index;
    }
    return index;
}

// 1002F9D4
std::int32_t commit_small_group(SmallHeader* header) {
    auto* const region = header->region;
    const Word index = highest_bit_index(header->available_groups);
    const Word group = addr(&region->groups[index]);
    for (Word anchor = group; anchor < group + 0x1f8; anchor += 8) {
        word(anchor + 8) = anchor;
        word(anchor + 4) = anchor;
    }
    const Word base = header->reservation + index * small_group_size;
    if (!VirtualAlloc(pointer(base), small_group_size, MEM_COMMIT, PAGE_READWRITE)) return -1;
    for (Word page = base; page <= base + 0x7000; page += 0x1000) {
        word(page + 8) = ~0u;
        word(page + 0xffc) = ~0u;
        word(page + 0xc) = 0xff0;
        word(page + 0x10) = page + 0x100c;
        word(page + 0x14) = page - 0xff4;
        word(page + 0xff8) = 0xff0;
    }
    const Word final_bin = group + 0x1f8;
    word(final_bin + 4) = base + 0xc;
    word(base + 0x14) = final_bin;
    word(final_bin + 8) = base + 0x700c;
    word(base + 0x7010) = final_bin;
    region->first_masks[index] = 0;
    region->second_masks[index] = 1;
    if (region->bin_group_counts[63]++ == 0) header->second_bins |= 1;
    header->available_groups &= ~(0x80000000u >> index);
    return static_cast<std::int32_t>(index);
}

Word small_bin(Word size) {
    const auto index = static_cast<Word>(static_cast<std::int32_t>(size) >> 4) - 1;
    return index < 63 ? index : 63;
}

void drop_small_bin(SmallHeader* header, SmallRegion* region, Word group, Word bin) {
    const auto mask = ~(0x80000000u >> (bin & 31));
    auto& group_mask = bin < 32 ? region->first_masks[group] : region->second_masks[group];
    group_mask &= mask;
    if (--region->bin_group_counts[bin] == 0) {
        auto& region_mask = bin < 32 ? header->first_bins : header->second_bins;
        region_mask &= mask;
    }
}

void unlink_small(Word block) {
    word(word(block + 8) + 4) = word(block + 4);
    word(word(block + 4) + 8) = word(block + 8);
}

void remove_small(SmallHeader* header, SmallRegion* region, Word group, Word bin, Word block) {
    if (word(block + 4) == word(block + 8)) drop_small_bin(header, region, group, bin);
    unlink_small(block);
}

void insert_small(SmallHeader* header, SmallRegion* region, Word group, Word bin, Word block) {
    const Word anchor = addr(&region->groups[group]) + bin * 8;
    word(block + 4) = word(anchor + 4);
    word(block + 8) = anchor;
    word(anchor + 4) = block;
    word(word(block + 4) + 8) = block;
    if (word(block + 4) == word(block + 8)) {
        const Word mask = 0x80000000u >> (bin & 31);
        if (region->bin_group_counts[bin]++ == 0) {
            auto& region_mask = bin < 32 ? header->first_bins : header->second_bins;
            region_mask |= mask;
        }
        auto& group_mask = bin < 32 ? region->first_masks[group] : region->second_masks[group];
        group_mask |= mask;
    }
}

void write_tags(Word block, Word size, Word tag) {
    word(block) = tag;
    word(block + size - 4) = tag;
}

// 1002F2F1
void free_small(SmallHeader* header, void* allocation) {
    auto* const region = header->region;
    const Word group = (addr(allocation) - header->reservation) >> 15;
    Word block = addr(allocation) - 4;
    Word size = word(block) - 1;
    if ((size & 1) != 0) return;
    const Word next = block + size;
    const Word next_size = word(next);
    const Word previous_size = word(block - 4);
    if ((next_size & 1) == 0) {
        remove_small(header, region, group, small_bin(next_size), next);
        size += next_size;
    }
    const bool previous_free = (previous_size & 1) == 0;
    Word previous_bin = 0;
    if (previous_free) {
        block -= previous_size;
        previous_bin = small_bin(previous_size);
        size += previous_size;
        if (previous_bin != small_bin(size)) remove_small(header, region, group, previous_bin, block);
    }
    const Word bin = small_bin(size);
    if (!previous_free || previous_bin != bin) insert_small(header, region, group, bin, block);
    write_tags(block, size, size);
    if (--region->groups[group].allocation_count != 0) return;

    // Keep one empty group committed until a second group becomes empty.
    if (auto* const old = deferred_100577d4) {
        VirtualFree(pointer(old->reservation + deferred_group_100577cc * small_group_size),
                    small_group_size, MEM_DECOMMIT);
        old->available_groups |= 0x80000000u >> deferred_group_100577cc;
        old->region->second_masks[deferred_group_100577cc] = 0;
        if (--old->region->bin_group_counts[63] == 0) old->second_bins &= ~1u;
        if (old->available_groups == ~0u) {
            VirtualFree(pointer(old->reservation), 0, MEM_RELEASE);
            HeapFree(heap_100577e4, 0, old->region);
            const Word bytes = addr(headers_100577dc) + count_100577d8 * sizeof(SmallHeader)
                - addr(old) - sizeof(SmallHeader);
            std::memmove(old, old + 1, bytes);
            --count_100577d8;
            if (addr(header) > addr(old)) --header;
            cursor_100577d0 = headers_100577dc;
        }
    }
    deferred_group_100577cc = group;
    deferred_100577d4 = header;
}

// 1002F61A
void* allocate_small(Word requested) {
    const Word size = (requested + 0x17) & ~15u;
    const Word minimum = (size >> 4) - 1;
    const Word first_mask = minimum < 32 ? ~0u >> minimum : 0;
    const Word second_mask = minimum < 32 ? ~0u : ~0u >> (minimum - 32);
    auto* const first = headers_100577dc;
    auto* const last = first + count_100577d8;
    auto* const cursor = cursor_100577d0;
    auto* header = cursor;
    while (addr(header) < addr(last) &&
           ((header->first_bins & first_mask) | (header->second_bins & second_mask)) == 0) ++header;
    if (header == last) {
        header = first;
        while (addr(header) < addr(cursor) &&
               ((header->first_bins & first_mask) | (header->second_bins & second_mask)) == 0) ++header;
        if (header == cursor) {
            while (addr(header) < addr(last) && header->available_groups == 0) ++header;
            if (header == last) {
                header = first;
                while (addr(header) < addr(cursor) && header->available_groups == 0) ++header;
                if (header == cursor) {
                    header = create_small_region();
                    if (!header) return nullptr;
                }
            }
            const auto group = commit_small_group(header);
            header->region->active_group = group;
            if (group == -1) return nullptr;
        }
    }
    cursor_100577d0 = header;
    auto* const region = header->region;
    auto index = region->active_group;
    if (index == -1 || ((region->first_masks[index] & first_mask) |
                        (region->second_masks[index] & second_mask)) == 0) {
        index = 0;
        while (((region->first_masks[index] & first_mask) |
                (region->second_masks[index] & second_mask)) == 0) ++index;
    }
    const Word group = static_cast<Word>(index);
    const Word first_bins = region->first_masks[group] & first_mask;
    const Word bin = first_bins ? highest_bit_index(first_bins) :
        32 + highest_bit_index(region->second_masks[group] & second_mask);
    const Word block = region->groups[group].links[bin * 2];
    const Word remaining = word(block) - size;
    const auto remainder_bin = (static_cast<std::int32_t>(remaining) >> 4) - 1;
    const Word new_bin = static_cast<Word>(remainder_bin > 63 ? 63 : remainder_bin);
    if (new_bin != bin) {
        remove_small(header, region, group, bin, block);
        if (remaining != 0) insert_small(header, region, group, new_bin, block);
    }
    if (remaining != 0) write_tags(block, remaining, remaining);
    write_tags(block + remaining, size, size + 1);
    if (region->groups[group].allocation_count++ == 0 && header == deferred_100577d4 &&
        group == deferred_group_100577cc) deferred_100577d4 = nullptr;
    region->active_group = index;
    return pointer(block + remaining + 4);
}

// 1002FACF
bool resize_small(SmallHeader* header, void* allocation, Word requested) {
    auto* const region = header->region;
    const Word group = (addr(allocation) - header->reservation) >> 15;
    const Word block = addr(allocation) - 4;
    const Word size = (requested + 0x17) & ~15u;
    const Word current = word(block) - 1;
    const Word next = block + current;
    const Word next_size = word(next);
    if (static_cast<std::int32_t>(size) > static_cast<std::int32_t>(current)) {
        if ((next_size & 1) != 0 ||
            static_cast<std::int32_t>(size) > static_cast<std::int32_t>(next_size + current)) return false;
        remove_small(header, region, group, small_bin(next_size), next);
        const Word rest = next_size + current - size;
        if (static_cast<std::int32_t>(rest) > 0) {
            insert_small(header, region, group, small_bin(rest), block + size);
            write_tags(block + size, rest, rest);
        }
        write_tags(block, size, size + 1);
    } else if (static_cast<std::int32_t>(size) < static_cast<std::int32_t>(current)) {
        write_tags(block, size, size + 1);
        Word rest = current - size;
        if ((next_size & 1) == 0) {
            remove_small(header, region, group, small_bin(next_size), next);
            rest += next_size;
        }
        insert_small(header, region, group, small_bin(rest), block + size);
        write_tags(block + size, rest, rest);
    }
    return true;
}

// Mode 2: each map byte stores the number of 16-byte units at that block start.
struct OldPage {
    std::int32_t free_units;
    Word largest_free;
};
struct OldHeader {
    OldHeader* next;
    OldHeader* previous;
    OldPage* current_page;
    OldPage* commit_page;
    Word reservation;
    Word end;
    OldPage pages[1024];
    Byte trailing[8];
};
NR_ASSERT_LAYOUT_32((sizeof(OldPage) == 8 && sizeof(OldHeader) == 0x2020 &&
              offsetof(OldHeader, reservation) == 0x10 && offsetof(OldHeader, end) == 0x14 &&
              offsetof(OldHeader, pages) == 0x18 && offsetof(OldHeader, trailing) == 0x2018), "");

constexpr Word old_reservation = 0x400000;
constexpr Word old_start_commit = 0x10000;
constexpr Word old_threshold_10041394 = 0x1e0;
OldHeader old_head_1003f370{
    &old_head_1003f370, &old_head_1003f370, old_head_1003f370.pages, old_head_1003f370.pages,
    ~0u, ~0u, {{240, 241}}, {}};
OldHeader* old_cursor_10041390 = &old_head_1003f370;
Word old_empty_pages_10042fbc;

void init_old_page(Word page) {
    byte(page + 0xf8) = 0xff;
    word(page) = page + 8;
    word(page + 4) = 240;
}

// 1002FDC5
OldHeader* create_old_region() {
    auto* const head = &old_head_1003f370;
    auto* const header = head->reservation == ~0u ? head :
        static_cast<OldHeader*>(HeapAlloc(heap_100577e4, 0, sizeof(OldHeader)));
    if (!header) return nullptr;
    const Word base = addr(VirtualAlloc(nullptr, old_reservation, MEM_RESERVE, PAGE_READWRITE));
    if (base != 0) {
        if (VirtualAlloc(pointer(base), old_start_commit, MEM_COMMIT, PAGE_READWRITE)) {
            if (header == head) {
                if (!head->next) head->next = head;
                if (!head->previous) head->previous = head;
            } else {
                header->next = head;
                header->previous = head->previous;
                head->previous = header;
                header->previous->next = header;
            }
            header->end = base + old_reservation;
            header->commit_page = header->pages + 16;
            header->reservation = base;
            header->current_page = header->pages;
            for (Word index = 0; index < 1024; ++index) header->pages[index] = {index < 16 ? 240 : -1, 241};
            std::memset(pointer(base), 0, old_start_commit);
            for (Word page = base; page < header->reservation + old_start_commit; page += 0x1000)
                init_old_page(page);
            return header;
        }
        VirtualFree(pointer(base), 0, MEM_RELEASE);
    }
    if (header != head) HeapFree(heap_100577e4, 0, header);
    return nullptr;
}

// 1002FF09
void release_old_region(OldHeader* header) {
    VirtualFree(pointer(header->reservation), 0, MEM_RELEASE);
    if (old_cursor_10041390 == header) old_cursor_10041390 = header->previous;
    if (header == &old_head_1003f370) {
        header->reservation = ~0u;
    } else {
        header->previous->next = header->next;
        header->next->previous = header->previous;
        HeapFree(heap_100577e4, 0, header);
    }
}

// 1002FF5F
void trim_old(std::int32_t budget) {
    auto* const head = &old_head_1003f370;
    auto* header = head->previous;
    do {
        if (header->reservation != ~0u) {
            Word released = 0;
            for (auto i = 1023; i >= 0; --i) {
                auto* const page = &header->pages[i];
                if (page->free_units == 240 && VirtualFree(pointer(header->reservation + i * 0x1000u),
                                                           0x1000, MEM_DECOMMIT)) {
                    page->free_units = -1;
                    --old_empty_pages_10042fbc;
                    if (!header->commit_page || addr(header->commit_page) > addr(page)) header->commit_page = page;
                    ++released;
                    if (--budget == 0) break;
                }
            }
            auto* const current = header;
            header = current->previous;
            if (released && current->pages[0].free_units == -1) {
                Word i = 1;
                while (i < 1024 && current->pages[i].free_units == -1) ++i;
                if (i == 1024) release_old_region(current);
            }
        }
    } while (header != head->previous && budget > 0);
}

// 10030021
Byte* find_old(void* allocation, OldHeader** region, Word* page) {
    const Word value = addr(allocation);
    auto* const head = &old_head_1003f370;
    auto* header = head;
    while (value <= header->reservation || value >= header->end) {
        header = header->next;
        if (header == head) return nullptr;
    }
    if ((value & 15u) != 0 || (value & 0xfffu) < 0x100) return nullptr;
    *region = header;
    *page = value & ~0xfffu;
    return reinterpret_cast<Byte*>(*page + 8 + ((value - *page - 0x100) >> 4));
}

OldPage& old_page_record(OldHeader* header, Word page) {
    return header->pages[static_cast<std::int32_t>(page - header->reservation) >> 12];
}

// 10030078
void free_old(OldHeader* header, Word page, Byte* tag) {
    auto& record = old_page_record(header, page);
    record.free_units += *tag;
    *tag = 0;
    const bool empty = record.free_units == 240;
    record.largest_free = 241;
    if (empty && ++old_empty_pages_10042fbc == 32) trim_old(16);
}

// 100302C5
void* allocate_old_page(Word page, Word remaining, Word size) {
    auto& cursor = word(page);
    auto& free_run = word(page + 4);
    const Word available = free_run;
    const Word first = cursor;
    const Word limit = page + 0xf8;
    if (available >= size) {
        byte(first) = static_cast<Byte>(size);
        if (first + size < limit) {
            cursor += size;
            free_run -= size;
        } else {
            free_run = 0;
            cursor = page + 8;
        }
        return pointer(((first + 8) << 4) - page * 15);
    }
    Word position = byte(first + available) == 0 ? first : first + available;
    Word length = 0;
    while (position + size < limit) {
        const auto tag = byte(position);
        if (tag == 0) {
            Word scan = position + 1;
            while (byte(scan) == 0) ++scan;
            length = scan - position;
            if (length >= size) goto allocate_run;
            if (position == first) free_run = length;
            else {
                remaining -= length;
                if (remaining < size) return nullptr;
            }
            position = scan;
        } else position += tag;
    }
    position = page + 8;
    for (;;) {
        if (position >= first || position + size >= limit) return nullptr;
        const auto tag = byte(position);
        if (tag == 0) {
            Word scan = position + 1;
            while (byte(scan) == 0) ++scan;
            length = scan - position;
            if (length >= size) break;
            remaining -= length;
            if (remaining < size) return nullptr;
            position = scan;
        } else position += tag;
    }
allocate_run:
    if (position + size < limit) {
        cursor = position + size;
        free_run = length - size;
    } else {
        free_run = 0;
        cursor = page + 8;
    }
    byte(position) = static_cast<Byte>(size);
    return pointer(((position + 8) << 4) - page * 15);
}

// 100300BD
void* allocate_old(Word size) {
    auto* const cursor = old_cursor_10041390;
    auto* header = cursor;
    do {
        if (header->reservation != ~0u) {
            auto* const first = header->current_page;
            auto* const last = header->pages + 1024;
            auto* record = first;
            Word page = header->reservation + static_cast<Word>(record - header->pages) * 0x1000u;
            for (; record < last; ++record, page += 0x1000) {
                if (record->free_units >= static_cast<std::int32_t>(size) && record->largest_free > size) {
                    if (auto* const result = allocate_old_page(page, static_cast<Word>(record->free_units), size)) {
                        old_cursor_10041390 = header;
                        record->free_units -= size;
                        header->current_page = record;
                        return result;
                    }
                    record->largest_free = size;
                }
            }
            page = header->reservation;
            for (record = header->pages; record < first; ++record, page += 0x1000) {
                if (record->free_units >= static_cast<std::int32_t>(size) && record->largest_free > size) {
                    if (auto* const result = allocate_old_page(page, static_cast<Word>(record->free_units), size)) {
                        old_cursor_10041390 = header;
                        record->free_units -= size;
                        header->current_page = record;
                        return result;
                    }
                    record->largest_free = size;
                }
            }
        }
        header = header->next;
    } while (header != cursor);

    auto* const head = &old_head_1003f370;
    header = head;
    while (header->reservation == ~0u || !header->commit_page) {
        header = header->next;
        if (header == head) {
            header = create_old_region();
            if (!header) return nullptr;
            const Word page = header->reservation;
            byte(page + 8) = static_cast<Byte>(size);
            old_cursor_10041390 = header;
            word(page) = page + size + 8;
            word(page + 4) = 240 - size;
            header->pages[0].free_units -= static_cast<Byte>(size);
            return pointer(page + 0x100);
        }
    }
    auto* const first = header->commit_page;
    Word page = header->reservation + static_cast<Word>(first - header->pages) * 0x1000u;
    Word pages = 0;
    while (word(addr(first) + pages * sizeof(OldPage)) == ~0u && pages < 16) ++pages;
    if (addr(VirtualAlloc(pointer(page), pages * 0x1000u, MEM_COMMIT, PAGE_READWRITE)) != page) return nullptr;
    for (Word i = 0; i < pages; ++i) {
        init_old_page(page + i * 0x1000u);
        first[i] = {240, 241};
    }
    old_cursor_10041390 = header;
    auto* record = first + pages;
    auto* const last = header->pages + 1024;
    while (record < last && record->free_units != -1) ++record;
    header->commit_page = record < last ? record : nullptr;
    byte(page + 8) = static_cast<Byte>(size);
    header->current_page = first;
    first->free_units -= size;
    word(page + 4) -= size;
    word(page) = page + size + 8;
    return pointer(page + 0x100);
}

// 100303E9
bool resize_old(OldHeader* header, Word page, Byte* tag, Word size) {
    const Word current = *tag;
    auto& record = old_page_record(header, page);
    if (current > size) {
        *tag = static_cast<Byte>(size);
        record.free_units += current - size;
        record.largest_free = 241;
        return true;
    }
    if (current == size) return false;
    const Word cell = addr(tag);
    const Word end = cell + size;
    const Word limit = page + 0xf8;
    if (end > limit) return false;
    Word scan = cell + current;
    while (scan < end && byte(scan) == 0) ++scan;
    if (scan != end) return false;
    *tag = static_cast<Byte>(size);
    auto& cursor = word(page);
    if (cell <= cursor && end > cursor) {
        if (end < limit) {
            cursor = end;
            Word run = 0;
            while (byte(end + run) == 0) ++run;
            word(page + 4) = run;
        } else {
            word(page + 4) = 0;
            cursor = page + 8;
        }
    }
    record.free_units += current - size;
    return true;
}

// 10030492
bool call_new_handler(Word size) {
    const auto handler = new_handler_10042fc0;
    return handler && handler(size) != 0;
}

// 1002A80D
void* allocate_once(Word size) {
    const auto mode = mode_100577e8;
    void* result = nullptr;
    if (mode == 3 && size <= threshold_100577e0) {
        rendserv_crt_lock_1002c5d7(heap_lock);
        {
    auto _nr_finally_0 = ::nr::make_scope_exit([&]() { rendserv_crt_unlock_1002c638(heap_lock); }); result = allocate_small(size); }
    } else if (mode == 2) {
        size = round_request(size);
        if (size <= old_threshold_10041394) {
            rendserv_crt_lock_1002c5d7(heap_lock);
            {
    auto _nr_finally_1 = ::nr::make_scope_exit([&]() { rendserv_crt_unlock_1002c638(heap_lock); }); result = allocate_old(size >> 4); }
        }
        if (result) return result;
        return HeapAlloc(heap_100577e4, 0, size);
    }
    if (result) return result;
    return HeapAlloc(heap_100577e4, 0, round_request(size));
}

// 1002A7E1
void* allocate_with_handler(Word size, std::int32_t retry) {
    if (size > maximum_request) return nullptr;
    do {
        auto* const result = allocate_once(size);
        if (result) return result;
    } while (retry != 0 && call_new_handler(size));
    return nullptr;
}

Word minimum_size(Word a, Word b) { return a < b ? a : b; }

void* resize_small_once(void* allocation, Word& size) {
    void* result = nullptr;
    SmallHeader* owner;
    rendserv_crt_lock_1002c5d7(heap_lock);
    {
    auto _nr_finally_2 = ::nr::make_scope_exit([&]() {
        rendserv_crt_unlock_1002c638(heap_lock);
    });
        owner = find_small(allocation);
        if (owner) {
            if (size <= threshold_100577e0) {
                if (resize_small(owner, allocation, size)) result = allocation;
                else if ((result = allocate_small(size)) != nullptr) {
                    std::memmove(result, allocation, minimum_size(word(addr(allocation) - 4) - 1, size));
                    owner = find_small(allocation);
                    free_small(owner, allocation);
                }
            }
            if (!result) {
                size = round_request(size);
                result = HeapAlloc(heap_100577e4, 0, size);
                if (result) {
                    std::memmove(result, allocation, minimum_size(word(addr(allocation) - 4) - 1, size));
                    free_small(owner, allocation);
                }
            }
        }
    }
    if (!owner) {
        size = round_request(size);
        result = HeapReAlloc(heap_100577e4, 0, allocation, size);
    }
    return result;
}

void* resize_old_once(void* allocation, Word size) {
    void* result = nullptr;
    rendserv_crt_lock_1002c5d7(heap_lock);
    {
    auto _nr_finally_3 = ::nr::make_scope_exit([&]() {
        rendserv_crt_unlock_1002c638(heap_lock);
    });
        OldHeader* owner;
        Word page;
        if (auto* const tag = find_old(allocation, &owner, &page)) {
            if (size < old_threshold_10041394) {
                if (resize_old(owner, page, tag, size >> 4)) result = allocation;
                else if ((result = allocate_old(size >> 4)) != nullptr) {
                    std::memmove(result, allocation, minimum_size(static_cast<Word>(*tag) << 4, size));
                    free_old(owner, page, tag);
                }
            }
            if (!result && (result = HeapAlloc(heap_100577e4, 0, size)) != nullptr) {
                std::memmove(result, allocation, minimum_size(static_cast<Word>(*tag) << 4, size));
                free_old(owner, page, tag);
            }
        } else {
            result = HeapReAlloc(heap_100577e4, 0, allocation, size);
        }
    }
    return result;
}

void uppercase_ascii(char* text) {
    for (; *text; ++text) if (*text >= 'a' && *text <= 'z') *text -= 'a' - 'A';
}

// 10031AA9, specialized to its base-10 call before locale initialization.
std::int32_t read_heap_number(const char* text) {
    while (*text == ' ' || (*text >= '\t' && *text <= '\r')) ++text;
    const bool negative = *text == '-';
    if (negative || *text == '+') ++text;
    const Word limit = negative ? 0x80000000u : 0x7fffffffu;
    Word value = 0;
    while (*text >= '0' && *text <= '9') {
        const Word digit = *text++ - '0';
        if (value > 214748364u || (value == 214748364u && digit > (negative ? 8u : 7u))) {
            while (*text >= '0' && *text <= '9') ++text;
            *rendserv_crt_errno_10032ffb() = 34;
            value = limit;
            break;
        }
        value = value * 10 + digit;
    }
    return static_cast<std::int32_t>(negative ? 0u - value : value);
}

// 1002E1CF. GetModuleHandleA(nullptr) selects the host EXE, not this DLL.
Word host_linker_version() {
    const Word image = addr(GetModuleHandleA(nullptr));
    if (*reinterpret_cast<const std::uint16_t*>(image) != IMAGE_DOS_SIGNATURE) return 0;
    const Word nt = word(image + 0x3c);
    if (!nt) return 0;
    return byte(image + nt + 0x1a) | static_cast<Word>(byte(image + nt + 0x1b)) << 8;
}

// 1002E1FC
std::int32_t select_heap() {
    OSVERSIONINFOA os;
    NR_ASSERT_LAYOUT_32((sizeof(os) == 0x94 && offsetof(OSVERSIONINFOA, dwPlatformId) == 0x10), "");
    os.dwOSVersionInfoSize = sizeof(os);
#pragma warning(suppress: 4996)
    if (GetVersionExA(&os) && os.dwPlatformId == VER_PLATFORM_WIN32_NT && os.dwMajorVersion >= 5)
        return 1;

    char selection[0x1090];
    if (GetEnvironmentVariableA("__MSVCRT_HEAP_SELECT", selection, sizeof(selection))) {
        uppercase_ascii(selection);
        char* entry = selection;
        if (std::strncmp(selection, "__GLOBAL_HEAP_SELECTED", 0x16) != 0) {
            char module[0x104];
            GetModuleFileNameA(nullptr, module, sizeof(module));
            uppercase_ascii(module);
            entry = std::strstr(selection, module);
        }
        if (entry) {
            if (auto* const comma = std::strchr(entry, ',')) {
                char* const number = comma + 1;
                if (auto* const separator = std::strchr(number, ';')) *separator = '\0';
                const auto mode = read_heap_number(number);
                if (mode >= 1 && mode <= 3) return mode;
            }
        }
    }
    return (host_linker_version() & 0xffu) < 6 ? 2 : 3;
}

DWORD tls_index_1003f2a0 = TLS_OUT_OF_INDEXES;
Word exception_actions_100413e0[10][3]{
    {0xc0000005, 11, 0}, {0xc000001d, 4, 0}, {0xc0000096, 4, 0},
    {0xc000008d, 8, 0}, {0xc000008e, 8, 0}, {0xc000008f, 8, 0}, {0xc0000090, 8, 0},
    {0xc0000091, 8, 0}, {0xc0000092, 8, 0}, {0xc0000093, 8, 0},
};

// 1002DC7D
void init_thread_fields(void* record) {
    word(addr(record) + 0x50) = addr(exception_actions_100413e0);
    word(addr(record) + 0x14) = 1;
}

void init_thread_id(void* record) {
    const auto id = GetCurrentThreadId();
    word(addr(record) + 4) = ~0u;
    word(addr(record)) = id;
}

} // namespace

extern "C" std::int32_t __cdecl rendserv_crt_initialize_heap_1002e344(std::int32_t serialize) {
    const auto heap = HeapCreate(serialize == 0 ? HEAP_NO_SERIALIZE : 0, 0x1000, 0);
    heap_100577e4 = heap;
    if (!heap) return 0;
    const auto selected = select_heap();
    mode_100577e8 = selected;
    if ((selected == 3 && !init_small(0x3f8)) || (selected == 2 && !create_old_region())) {
        HeapDestroy(heap_100577e4);
        return 0;
    }
    return 1;
}

extern "C" void __cdecl rendserv_crt_destroy_heap_1002e3a1() {
    const auto mode = mode_100577e8;
    if (mode == 3) {
        if (static_cast<std::int32_t>(count_100577d8) > 0) {
            auto* header = headers_100577dc;
            std::int32_t index = 0;
            do {
                VirtualFree(pointer(header->reservation), small_reservation, MEM_DECOMMIT);
                VirtualFree(pointer(header->reservation), 0, MEM_RELEASE);
                HeapFree(heap_100577e4, 0, header->region);
                ++header;
                ++index;
            } while (index < static_cast<std::int32_t>(count_100577d8));
        }
        HeapFree(heap_100577e4, 0, headers_100577dc);
    } else if (mode == 2) {
        auto* const head = &old_head_1003f370;
        auto* header = head;
        do {
            if (header->reservation != 0) VirtualFree(pointer(header->reservation), 0, MEM_RELEASE);
            header = header->next;
        } while (header != head);
    }
    HeapDestroy(heap_100577e4);
}

extern "C" void* __cdecl rendserv_crt_allocate_1002a7cf(Word size) {
    return allocate_with_handler(size, new_mode_10042fc4);
}

extern "C" Word __cdecl rendserv_crt_allocation_size_1002a6e1(void* allocation) {
    const auto mode = mode_100577e8;
    if (mode == 3) {
        bool owned;
        Word size;
        rendserv_crt_lock_1002c5d7(heap_lock);
        {
    auto _nr_finally_4 = ::nr::make_scope_exit([&]() { rendserv_crt_unlock_1002c638(heap_lock); });
            owned = find_small(allocation) != nullptr;
            if (owned) size = word(addr(allocation) - 4) - 9;
        }
        if (owned) return size;
    } else if (mode == 2) {
        Byte* tag;
        Word size;
        rendserv_crt_lock_1002c5d7(heap_lock);
        {
    auto _nr_finally_5 = ::nr::make_scope_exit([&]() { rendserv_crt_unlock_1002c638(heap_lock); });
            OldHeader* owner;
            Word page;
            tag = find_old(allocation, &owner, &page);
            if (tag) size = static_cast<Word>(*tag) << 4;
        }
        if (tag) return size;
    }
    return static_cast<Word>(HeapSize(heap_100577e4, 0, allocation));
}

extern "C" void __cdecl rendserv_crt_free_100307e5(void* allocation) {
    if (!allocation) return;
    const auto mode = mode_100577e8;
    bool owned = false;
    if (mode == 3) {
        rendserv_crt_lock_1002c5d7(heap_lock);
        {
    auto _nr_finally_6 = ::nr::make_scope_exit([&]() { rendserv_crt_unlock_1002c638(heap_lock); });
            if (auto* const owner = find_small(allocation)) {
                owned = true;
                free_small(owner, allocation);
            }
        }
    } else if (mode == 2) {
        rendserv_crt_lock_1002c5d7(heap_lock);
        {
    auto _nr_finally_7 = ::nr::make_scope_exit([&]() { rendserv_crt_unlock_1002c638(heap_lock); });
            OldHeader* owner;
            Word page;
            if (auto* const tag = find_old(allocation, &owner, &page)) {
                owned = true;
                free_old(owner, page, tag);
            }
        }
    }
    if (!owned) HeapFree(heap_100577e4, 0, allocation);
}

extern "C" void* __cdecl rendserv_crt_reallocate_1002a3b2(void* allocation, Word size) {
    if (!allocation) return rendserv_crt_allocate_1002a7cf(size);
    if (!size) {
        rendserv_crt_free_100307e5(allocation);
        return nullptr;
    }
    const auto mode = mode_100577e8;
    if (mode == 2 && size <= maximum_request) size = round_request(size);
    do {
        if (size <= maximum_request) {
            void* result;
            if (mode == 3) result = resize_small_once(allocation, size);
            else if (mode == 2) result = resize_old_once(allocation, size);
            else {
                size = round_request(size);
                result = HeapReAlloc(heap_100577e4, 0, allocation, size);
            }
            if (result) return result;
        }
    } while (new_mode_10042fc4 != 0 && call_new_handler(size));
    return nullptr;
}

extern "C" void* __cdecl rendserv_crt_callocate_1002c914(Word count, Word bytes) {
    const Word requested = count * bytes;
    const Word size = requested <= maximum_request ? round_request(requested) : requested;
    do {
        if (size <= maximum_request) {
            void* result = nullptr;
            const auto mode = mode_100577e8;
            if (mode == 3 && requested <= threshold_100577e0) {
                rendserv_crt_lock_1002c5d7(heap_lock);
                {
    auto _nr_finally_8 = ::nr::make_scope_exit([&]() { rendserv_crt_unlock_1002c638(heap_lock); }); result = allocate_small(requested); }
                if (result) return std::memset(result, 0, requested);
            } else if (mode == 2 && size <= old_threshold_10041394) {
                rendserv_crt_lock_1002c5d7(heap_lock);
                {
    auto _nr_finally_9 = ::nr::make_scope_exit([&]() { rendserv_crt_unlock_1002c638(heap_lock); }); result = allocate_old(size >> 4); }
                if (result) return std::memset(result, 0, size);
            }
            result = HeapAlloc(heap_100577e4, HEAP_ZERO_MEMORY, size);
            if (result) return result;
        }
    } while (new_mode_10042fc4 != 0 && call_new_handler(size));
    return nullptr;
}

extern "C" std::int32_t __cdecl rendserv_crt_init_tls_1002dc0b() {
    rendserv_crt_init_locks_1002c542();
    tls_index_1003f2a0 = TlsAlloc();
    if (tls_index_1003f2a0 == TLS_OUT_OF_INDEXES) return 0;
    auto* const record = rendserv_crt_callocate_1002c914(1, 0x74);
    if (!record || !TlsSetValue(tls_index_1003f2a0, record)) return 0;
    init_thread_fields(record);
    init_thread_id(record);
    return 1;
}

extern "C" void __cdecl rendserv_crt_delete_tls_1002dc5f() {
    rendserv_crt_delete_locks_1002c56b();
    if (tls_index_1003f2a0 != TLS_OUT_OF_INDEXES) {
        TlsFree(tls_index_1003f2a0);
        tls_index_1003f2a0 = TLS_OUT_OF_INDEXES;
    }
}

extern "C" void* __cdecl rendserv_crt_get_thread_data_1002dc90() {
    const auto last_error = GetLastError();
    auto* record = TlsGetValue(tls_index_1003f2a0);
    if (!record) {
        record = rendserv_crt_callocate_1002c914(1, 0x74);
        if (!record || !TlsSetValue(tls_index_1003f2a0, record)) rendserv_crt_fatal_10029ee0(16);
        else {
            init_thread_fields(record);
            init_thread_id(record);
        }
    }
    SetLastError(last_error);
    return record;
}

extern "C" std::int32_t* __cdecl rendserv_crt_errno_10032ffb() {
    return reinterpret_cast<std::int32_t*>(addr(rendserv_crt_get_thread_data_1002dc90()) + 8);
}

extern "C" std::uint32_t* __cdecl rendserv_crt_doserrno_10033004() {
    return reinterpret_cast<std::uint32_t*>(addr(rendserv_crt_get_thread_data_1002dc90()) + 0xc);
}

extern "C" void __cdecl rendserv_crt_free_thread_data_1002dcf7(void* record) {
    if (tls_index_1003f2a0 == TLS_OUT_OF_INDEXES) return;
    if (!record) record = TlsGetValue(tls_index_1003f2a0);
    if (record) {
        const Word base = addr(record);
        constexpr Word owned_fields[]{0x24, 0x28, 0x30, 0x38, 0x40, 0x44};
        for (const Word offset : owned_fields) {
            if (const auto block = word(base + offset)) rendserv_crt_free_100307e5(pointer(block));
        }
        const Word actions = word(base + 0x50);
        if (actions != addr(exception_actions_100413e0)) rendserv_crt_free_100307e5(pointer(actions));
        rendserv_crt_free_100307e5(record);
    }
    TlsSetValue(tls_index_1003f2a0, nullptr);
}
} // namespace nr::graphics
#endif
