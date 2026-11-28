#include "bink_crt_heap.h"

#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <windows.h>

namespace bink {

int crt_errno_3004f240;

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;

static_assert(sizeof(void*) == 4);

constexpr Word max_request = 0xffffffe0u;
constexpr Word page_size = 0x1000;
constexpr Word no_bits = UINT32_MAX;
constexpr Word small_limit = 0x3f8;
constexpr Word small_group_size = 0x8000;
constexpr Word small_region_size = 0x100000;
constexpr Word last_bin = 63;
constexpr Word free_page_block_size = 0xff0;
constexpr Word header_growth = 16;
constexpr Word old_limit = 0x1e0;
constexpr Word old_region_size = 0x400000;
constexpr Word old_page_count = old_region_size / page_size;
constexpr Word old_commit_pages = 16;
constexpr int old_page_units = 240;
constexpr Word old_payload_offset = 0x100;
constexpr Word no_reservation = UINT32_MAX;

enum class HeapMode : int { win32 = 1, old_small = 2, small = 3 };

struct FreeLinks {
    Byte* next;
    Byte* previous;
};

struct SmallGroup {
    Word allocations;
    FreeLinks bins[64];
};

struct SmallRegion {
    int active_group;
    Byte bin_group_counts[64];
    Word first_bins[32];
    Word second_bins[32];
    SmallGroup groups[32];
};

struct SmallHeader {
    Word first_bins;
    Word second_bins;
    Word uncommitted_groups;
    Byte* reservation;
    SmallRegion* region;
};

struct OldPage {
    int free_units;
    Word largest_free;
};

struct OldRegion {
    OldRegion* next;
    OldRegion* previous;
    OldPage* active_page;
    OldPage* first_uncommitted;
    volatile Word reservation;
    Word end;
    OldPage pages[old_page_count];
    Byte trailing[8];
};

struct OldPageHeader {
    Word next_tag;
    Word free_run;
    Byte tags[old_page_units];
    Byte end_tag;
};

static_assert(sizeof(SmallGroup) == 0x204);
static_assert(sizeof(SmallRegion) == 0x41c4);
static_assert(offsetof(SmallRegion, first_bins) == 0x44);
static_assert(offsetof(SmallRegion, second_bins) == 0xc4);
static_assert(offsetof(SmallRegion, groups) == 0x144);
static_assert(sizeof(SmallHeader) == 0x14);
static_assert(offsetof(SmallHeader, reservation) == 0x0c);
static_assert(offsetof(SmallHeader, region) == 0x10);
static_assert(sizeof(OldRegion) == 0x2020);
static_assert(offsetof(OldRegion, reservation) == 0x10);
static_assert(offsetof(OldRegion, pages) == 0x18);
static_assert(offsetof(OldPageHeader, tags) == 8);
static_assert(offsetof(OldPageHeader, end_tag) == 0xf8);

HANDLE heap_3004f750;
HeapMode mode_3004f754;
SmallHeader* small_headers;
Word small_count;
Word small_capacity;
Word small_cursor;
SmallHeader* deferred_region;
Word deferred_group;
OldRegion old_head{&old_head, &old_head, old_head.pages, old_head.pages,
    no_reservation, no_reservation, {{old_page_units, old_page_units + 1}}, {}};
OldRegion* old_cursor = &old_head;
Word old_empty_pages;

Word address(const void* pointer) { return reinterpret_cast<Word>(pointer); }
Byte* bytes_at(Word value) { return reinterpret_cast<Byte*>(value); }

void uppercase_ascii(char* text) {
    for (; *text; ++text) {
        if (*text >= 'a' && *text <= 'z') *text -= 'a' - 'A';
    }
}

// 3002F153 uses a signed decimal prefix in the initial C locale.
int parse_heap_rule(const char* text) {
    while (*text == ' ' || (*text >= '\t' && *text <= '\r')) ++text;
    const bool negative = *text == '-';
    if (negative || *text == '+') ++text;
    const Word limit = negative ? 0x80000000u : 0x7fffffffu;
    Word value = 0;
    for (; *text >= '0' && *text <= '9'; ++text) {
        const Word digit = *text - '0';
        if (value > limit / 10 || (value == limit / 10 && digit > limit % 10)) {
            crt_errno_3004f240 = 34;
            return 0;
        }
        value = value * 10 + digit;
    }
    return !negative && value <= 3 ? static_cast<int>(value) : 0;
}

// 3002C410 reads the main executable's PE linker version, not Bink's.
Byte process_linker_major() {
    const auto* base = reinterpret_cast<const Byte*>(GetModuleHandleA(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || !dos->e_lfanew) return 0;
    return base[dos->e_lfanew + 0x1a];
}

// 3002C43D skips all legacy environment rules on NT 5 and later.
HeapMode select_heap_mode() {
    OSVERSIONINFOA version;
    version.dwOSVersionInfoSize = sizeof(version);
    #pragma warning(suppress : 4996)
    if (GetVersionExA(&version) && version.dwPlatformId == VER_PLATFORM_WIN32_NT && version.dwMajorVersion >= 5)
        return HeapMode::win32;

    constexpr char global_rule[] = "__GLOBAL_HEAP_SELECTED";
    char rules[0x1090];
    const auto length = GetEnvironmentVariableA("__MSVCRT_HEAP_SELECT", rules, sizeof(rules));
    if (length && length < sizeof(rules)) {
        uppercase_ascii(rules);
        char* rule = rules;
        if (std::strncmp(rules, global_rule, sizeof(global_rule) - 1) != 0) {
            char module[MAX_PATH + 1];
            const auto path_length = GetModuleFileNameA(nullptr, module, MAX_PATH);
            rule = nullptr;
            if (path_length) {
                module[path_length] = '\0';
                uppercase_ascii(module);
                rule = std::strstr(rules, module);
            }
        }
        if (rule) {
            if (auto* comma = std::strchr(rule, ',')) {
                if (auto* end = std::strchr(comma + 1, ';')) *end = '\0';
                if (const int value = parse_heap_rule(comma + 1)) return static_cast<HeapMode>(value);
            }
        }
    }
    return process_linker_major() < 6 ? HeapMode::old_small : HeapMode::small;
}

Word mask_bit(Word index) { return 0x80000000u >> (index & 31u); }

Word highest_bit_index(Word mask) {
    unsigned long highest;
    _BitScanReverse(&highest, mask);
    return 31u - highest;
}

Word size_bin(Word size) {
    const Word index = (size >> 4) - 1;
    return index < last_bin ? index : last_bin;
}

Word& tag(Byte* block) { return *reinterpret_cast<Word*>(block); }
FreeLinks& links(Byte* block) { return *reinterpret_cast<FreeLinks*>(block + sizeof(Word)); }

// A list head sits one word before its links, just as a free block does.
Byte* bin_head(SmallRegion& region, Word group, Word bin) {
    const auto base = address(&region.groups[group]);
    return bytes_at(base + bin * sizeof(FreeLinks));
}

Word& group_mask(SmallRegion& region, Word group, Word bin) {
    return bin < 32 ? region.first_bins[group] : region.second_bins[group];
}

Word& region_mask(SmallHeader& header, Word bin) {
    return bin < 32 ? header.first_bins : header.second_bins;
}

void unlink_block(SmallHeader& header, Word group, Word bin, Byte* block) {
    auto& region = *header.region;
    auto& link = links(block);
    if (link.next == link.previous) {
        const auto clear = ~mask_bit(bin);
        group_mask(region, group, bin) &= clear;
        if (--region.bin_group_counts[bin] == 0) region_mask(header, bin) &= clear;
    }
    links(link.previous).next = link.next;
    links(link.next).previous = link.previous;
}

void insert_block(SmallHeader& header, Word group, Word bin, Byte* block) {
    auto& region = *header.region;
    auto* head = bin_head(region, group, bin);
    auto& entry = links(block);
    entry.next = links(head).next;
    entry.previous = head;
    links(head).next = block;
    links(entry.next).previous = block;
    if (entry.next == entry.previous) {
        const auto bit = mask_bit(bin);
        if (region.bin_group_counts[bin]++ == 0) region_mask(header, bin) |= bit;
        group_mask(region, group, bin) |= bit;
    }
}

void write_tags(Byte* block, Word size, Word allocated) {
    tag(block) = size + allocated;
    tag(block + size - sizeof(Word)) = size + allocated;
}

// 3002C68A. Regions are reserved only when the first group is needed.
bool initialize_small_heap() {
    small_headers = static_cast<SmallHeader*>(HeapAlloc(heap_3004f750, 0, header_growth * sizeof(SmallHeader)));
    if (!small_headers) return false;
    deferred_region = nullptr;
    small_count = 0;
    small_cursor = 0;
    small_capacity = header_growth;
    return true;
}

// 3002CD2F. Grow the header table before reserving another region.
SmallHeader* create_small_region() {
    if (small_count == small_capacity) {
        auto* headers = static_cast<SmallHeader*>(HeapReAlloc(heap_3004f750, 0,
            small_headers, (small_capacity + header_growth) * sizeof(SmallHeader)));
        if (!headers) return nullptr;
        small_capacity += header_growth;
        small_headers = headers;
    }
    auto* header = small_headers + small_count;
    header->region = static_cast<SmallRegion*>(HeapAlloc(heap_3004f750, HEAP_ZERO_MEMORY, sizeof(SmallRegion)));
    if (!header->region) return nullptr;
    header->reservation = static_cast<Byte*>(VirtualAlloc(nullptr, small_region_size, MEM_RESERVE, PAGE_READWRITE));
    if (!header->reservation) {
        HeapFree(heap_3004f750, 0, header->region);
        return nullptr;
    }
    header->uncommitted_groups = no_bits;
    header->first_bins = header->second_bins = 0;
    ++small_count;
    header->region->active_group = -1;
    return header;
}

// 3002CDE0. Each committed group starts with eight free page blocks.
int commit_small_group(SmallHeader& header) {
    auto& region = *header.region;
    const Word group = highest_bit_index(header.uncommitted_groups);
    for (Word bin = 0; bin < last_bin; ++bin) {
        auto* head = bin_head(region, group, bin);
        links(head) = {head, head};
    }
    auto* pages = header.reservation + group * small_group_size;
    if (!VirtualAlloc(pages, small_group_size, MEM_COMMIT, PAGE_READWRITE)) return -1;
    auto* head = bin_head(region, group, last_bin);
    auto* previous = head;
    for (Word offset = 0; offset < small_group_size; offset += page_size) {
        auto* page = pages + offset;
        auto* block = page + 12;
        tag(page + 8) = no_bits;
        tag(page + page_size - sizeof(Word)) = no_bits;
        write_tags(block, free_page_block_size, 0);
        links(previous).next = block;
        links(block).previous = previous;
        previous = block;
    }
    links(previous).next = head;
    links(head).previous = previous;
    region.first_bins[group] = 0;
    region.second_bins[group] = 1;
    if (region.bin_group_counts[last_bin]++ == 0) header.second_bins |= 1;
    header.uncommitted_groups &= ~mask_bit(group);
    return static_cast<int>(group);
}

// 3002C92A. Leave one empty group committed for reuse.
void defer_empty_group(SmallHeader* header, Word group) {
    if (auto* old = deferred_region) {
        VirtualFree(old->reservation + deferred_group * small_group_size, small_group_size, MEM_DECOMMIT);
        old->uncommitted_groups |= mask_bit(deferred_group);
        old->region->second_bins[deferred_group] = 0;
        if (--old->region->bin_group_counts[last_bin] == 0) old->second_bins &= ~1u;
        if (old->uncommitted_groups == no_bits) {
            VirtualFree(old->reservation, 0, MEM_RELEASE);
            HeapFree(heap_3004f750, 0, old->region);
            const auto tail_count = small_headers + small_count - (old + 1);
            std::memmove(old, old + 1, tail_count * sizeof(SmallHeader));
            --small_count;
            if (header > old) --header;
            small_cursor = 0;
        }
    }
    deferred_group = group;
    deferred_region = header;
}

// 3002CA26. Check committed bins before taking an uncommitted group.
void* allocate_small(Word size) {
    const Word total = (size + 23u) & ~15u;
    const Word start_bin = size_bin(total);
    const Word first_mask = start_bin < 32 ? no_bits >> start_bin : 0;
    const Word second_mask = start_bin < 32 ? no_bits : no_bits >> (start_bin - 32);
    const auto fits = [=](const SmallHeader& entry) {
        return (entry.first_bins & first_mask) || (entry.second_bins & second_mask);
    };
    auto* first = small_headers;
    auto* end = first + small_count;
    auto* cursor = first + small_cursor;
    auto* header = cursor;
    while (header < end && !fits(*header)) ++header;
    if (header == end) {
        header = first;
        while (header < cursor && !fits(*header)) ++header;
        if (header == cursor) {
            while (header < end && !header->uncommitted_groups) ++header;
            if (header == end) {
                header = first;
                while (header < cursor && !header->uncommitted_groups) ++header;
                if (header == cursor) header = create_small_region();
            }
            if (!header) return nullptr;
            header->region->active_group = commit_small_group(*header);
            if (header->region->active_group == -1) return nullptr;
        }
    }
    small_cursor = static_cast<Word>(header - small_headers);
    auto& region = *header->region;
    const auto group_fits = [&](Word group) {
        return (region.first_bins[group] & first_mask) || (region.second_bins[group] & second_mask);
    };
    Word group = static_cast<Word>(region.active_group);
    if (group == no_bits || !group_fits(group)) {
        group = 0;
        while (!group_fits(group)) ++group;
    }
    const Word first_available = region.first_bins[group] & first_mask;
    const Word bin = first_available ? highest_bit_index(first_available) : 32u + highest_bit_index(region.second_bins[group] & second_mask);
    auto* block = region.groups[group].bins[bin].next;
    const Word remainder = tag(block) - total;
    const Word next_bin = size_bin(remainder);
    if (!remainder || next_bin != bin) {
        unlink_block(*header, group, bin, block);
        if (remainder) insert_block(*header, group, next_bin, block);
    }
    if (remainder) write_tags(block, remainder, 0);
    auto* allocated = block + remainder;
    write_tags(allocated, total, 1);
    if (region.groups[group].allocations++ == 0 && header == deferred_region && group == deferred_group)
        deferred_region = nullptr;
    region.active_group = static_cast<int>(group);
    return allocated + sizeof(Word);
}

// 3002C6D2. Unsigned distance excludes pointers outside each reservation.
SmallHeader* find_small_region(void* pointer) {
    for (Word i = 0; i < small_count; ++i) {
        auto& header = small_headers[i];
        if (address(pointer) - address(header.reservation) < small_region_size) return &header;
    }
    return nullptr;
}

// 3002C6FD. Join adjacent free blocks before recording an empty group.
void release_small(SmallHeader* header, void* pointer) {
    const Word group = (address(pointer) - address(header->reservation)) / small_group_size;
    auto* block = static_cast<Byte*>(pointer) - sizeof(Word);
    Word size = tag(block) - 1;
    if (size & 1u) return;
    auto* next = block + size;
    const Word next_size = tag(next);
    const Word previous_size = tag(block - sizeof(Word));
    if (!(next_size & 1u)) {
        unlink_block(*header, group, size_bin(next_size), next);
        size += next_size;
    }
    Word bin = size_bin(size);
    bool insert = true;
    if (!(previous_size & 1u)) {
        block -= previous_size;
        size += previous_size;
        const Word previous_bin = size_bin(previous_size);
        bin = size_bin(size);
        insert = previous_bin != bin;
        if (insert) unlink_block(*header, group, previous_bin, block);
    }
    if (insert) insert_block(*header, group, bin, block);
    write_tags(block, size, 0);
    if (--header->region->groups[group].allocations == 0) defer_empty_group(header, group);
}

Byte* old_page_address(const OldRegion& region, const OldPage* page) {
    return bytes_at(region.reservation) + (page - region.pages) * page_size;
}

void initialize_old_page(Byte* page) {
    auto& header = *reinterpret_cast<OldPageHeader*>(page);
    header.next_tag = address(header.tags);
    header.free_run = old_page_units;
    header.end_tag = 0xff;
}

// 3002CEDB. The first region uses the static head, then later regions use the heap.
OldRegion* create_old_region() {
    auto* region = &old_head;
    if (old_head.reservation != no_reservation) {
        region = static_cast<OldRegion*>(HeapAlloc(heap_3004f750, 0, sizeof(OldRegion)));
        if (!region) return nullptr;
    }
    auto* pages = static_cast<Byte*>(VirtualAlloc(nullptr, old_region_size, MEM_RESERVE, PAGE_READWRITE));
    if (!pages || !VirtualAlloc(pages, old_commit_pages * page_size, MEM_COMMIT, PAGE_READWRITE)) {
        if (pages) VirtualFree(pages, 0, MEM_RELEASE);
        if (region != &old_head) HeapFree(heap_3004f750, 0, region);
        return nullptr;
    }
    if (region != &old_head) {
        region->next = &old_head;
        region->previous = old_head.previous;
        old_head.previous = region;
        region->previous->next = region;
    }
    region->end = address(pages) + old_region_size;
    region->first_uncommitted = region->pages + old_commit_pages;
    region->reservation = address(pages);
    region->active_page = region->pages;
    for (Word i = 0; i < old_page_count; ++i)
        region->pages[i] = {i < old_commit_pages ? old_page_units : -1, old_page_units + 1};
    std::memset(pages, 0, old_commit_pages * page_size);
    for (Word i = 0; i < old_commit_pages; ++i) initialize_old_page(pages + i * page_size);
    return region;
}

// 3002D01F. The sentinel stays linked even when its reservation is gone.
void release_old_region(OldRegion* region) {
    VirtualFree(bytes_at(region->reservation), 0, MEM_RELEASE);
    if (old_cursor == region) old_cursor = region->previous;
    if (region == &old_head) {
        region->reservation = no_reservation;
    } else {
        region->previous->next = region->next;
        region->next->previous = region->previous;
        HeapFree(heap_3004f750, 0, region);
    }
}

// 3002D075. Trim empty pages in reverse order, up to the given budget.
void trim_old_pages(int budget) {
    auto* region = old_head.previous;
    do {
        // The native sentinel branch leaves the cursor at this record.
        if (region->reservation == no_reservation) continue;
        bool released = false;
        for (Word i = old_page_count; i-- != 0;) {
            auto* record = &region->pages[i];
            if (record->free_units != old_page_units ||
                !VirtualFree(old_page_address(*region, record), page_size, MEM_DECOMMIT)) continue;
            record->free_units = -1;
            --old_empty_pages;
            if (!region->first_uncommitted || region->first_uncommitted > record) region->first_uncommitted = record;
            released = true;
            if (--budget == 0) break;
        }
        auto* candidate = region;
        region = region->previous;
        if (released) {
            auto* first = candidate->pages;
            const auto* end = first + old_page_count;
            while (first < end && first->free_units == -1) ++first;
            if (first == end) release_old_region(candidate);
        }
    } while (region != old_head.previous && budget > 0);
}

// 3002D3DB. Find one run of 16-byte units within a committed page.
Byte* allocate_old_page(Byte* page, Word remaining, Word units) {
    auto& header = *reinterpret_cast<OldPageHeader*>(page);
    auto* const first = page + offsetof(OldPageHeader, tags);
    auto* const limit = page + offsetof(OldPageHeader, end_tag);
    auto* const cursor = bytes_at(header.next_tag);
    const auto take = [&](Byte* start, Word run) {
        *start = static_cast<Byte>(units);
        if (start + units < limit) {
            header.next_tag = address(start + units);
            header.free_run = run - units;
        } else {
            header.free_run = 0;
            header.next_tag = address(first);
        }
        return page + old_payload_offset + (start - first) * 16;
    };
    const Word contiguous = header.free_run;
    if (contiguous >= units) return take(cursor, contiguous);

    auto* start = cursor;
    if (cursor[contiguous]) start += contiguous;
    while (start + units < limit) {
        if (*start) {
            start += *start;
        } else {
            auto* end = start + 1;
            while (!*end) ++end;
            const Word run = static_cast<Word>(end - start);
            if (run >= units) return take(start, run);
            if (start == cursor) header.free_run = run;
            else if ((remaining -= run) < units) return nullptr;
            start = end;
        }
    }
    for (start = first; start < cursor && start + units < limit;) {
        if (*start) {
            start += *start;
        } else {
            auto* end = start + 1;
            while (!*end) ++end;
            const Word run = static_cast<Word>(end - start);
            if (run >= units) return take(start, run);
            if ((remaining -= run) < units) return nullptr;
            start = end;
        }
    }
    return nullptr;
}

void* scan_old_pages(OldRegion* region, OldPage* first, OldPage* end, Word units) {
    for (auto* page = first; page < end; ++page) {
        if (page->free_units < static_cast<int>(units) || page->largest_free <= units) continue;
        if (auto* block = allocate_old_page(old_page_address(*region, page), page->free_units, units)) {
            old_cursor = region;
            page->free_units -= static_cast<int>(units);
            region->active_page = page;
            return block;
        }
        page->largest_free = units;
    }
    return nullptr;
}

Byte* take_first_old_block(OldRegion* region, OldPage* page, Byte* memory, Word units) {
    auto& header = *reinterpret_cast<OldPageHeader*>(memory);
    header.tags[0] = static_cast<Byte>(units);
    old_cursor = region;
    region->active_page = page;
    page->free_units -= static_cast<int>(units);
    header.free_run -= units;
    header.next_tag = address(header.tags) + units;
    return memory + old_payload_offset;
}

// 3002D1D3. Reuse committed pages, commit more, then reserve a new region.
void* allocate_old_small(Word units) {
    auto* region = old_cursor;
    do {
        if (region->reservation != no_reservation) {
            auto* first = region->active_page;
            if (auto* block = scan_old_pages(region, first, region->pages + old_page_count, units)) return block;
            if (auto* block = scan_old_pages(region, region->pages, first, units)) return block;
        }
        region = region->next;
    } while (region != old_cursor);

    region = &old_head;
    do {
        if (region->reservation != no_reservation && region->first_uncommitted) {
            auto* first = region->first_uncommitted;
            auto* memory = old_page_address(*region, first);
            auto* end = region->pages + old_page_count;
            Word count = 0;
            while (count < old_commit_pages && first + count != end && first[count].free_units == -1) ++count;
            if (VirtualAlloc(memory, count * page_size, MEM_COMMIT, PAGE_READWRITE) != memory) return nullptr;
            // The native fill at 3002D322 has a count of zero.
            for (Word i = 0; i < count; ++i) {
                initialize_old_page(memory + i * page_size);
                first[i] = {old_page_units, old_page_units + 1};
            }
            auto* next = first + count;
            while (next < end && next->free_units != -1) ++next;
            region->first_uncommitted = next < end ? next : nullptr;
            return take_first_old_block(region, first, memory, units);
        }
        region = region->next;
    } while (region != &old_head);

    region = create_old_region();
    return region ? take_first_old_block(region, region->pages, bytes_at(region->reservation), units) : nullptr;
}

// 3002D137 and 3002D18E. A tag stores the allocation size in 16-byte units.
bool release_old(void* pointer) {
    const auto target = address(pointer);
    auto* region = &old_head;
    do {
        const Word base = region->reservation;
        if (target > base && target < region->end) {
            const Word offset = target & (page_size - 1);
            if ((target & 15u) || offset < old_payload_offset) return false;
            const Word page = target - offset;
            auto& meta = region->pages[(page - base) / page_size];
            auto& entry = reinterpret_cast<OldPageHeader*>(page)->tags[(offset - old_payload_offset) / 16u];
            meta.free_units += entry;
            entry = 0;
            meta.largest_free = old_page_units + 1;
            if (meta.free_units == old_page_units && ++old_empty_pages == 32) trim_old_pages(16);
            return true;
        }
        region = region->next;
    } while (region != &old_head);
    return false;
}

} // namespace

// 3002C585. CRT process attach passes zero for HEAP_NO_SERIALIZE.
bool __cdecl init_crt_heap_3002c585(int serialize) {
    heap_3004f750 = HeapCreate(serialize ? 0 : HEAP_NO_SERIALIZE, 0x1000, 0);
    if (!heap_3004f750) return false;
    mode_3004f754 = select_heap_mode();
    if ((mode_3004f754 == HeapMode::small && !initialize_small_heap()) ||
        (mode_3004f754 == HeapMode::old_small && !create_old_region())) {
        HeapDestroy(heap_3004f750);
        return false;
    }
    return true;
}

// 3002C5E2. Release virtual memory before destroying the private heap.
void __cdecl destroy_crt_heap_3002c5e2() {
    if (mode_3004f754 == HeapMode::small) {
        for (Word i = 0; i < small_count; ++i) {
            const auto& header = small_headers[i];
            VirtualFree(header.reservation, small_region_size, MEM_DECOMMIT);
            VirtualFree(header.reservation, 0, MEM_RELEASE);
            HeapFree(heap_3004f750, 0, header.region);
        }
        HeapFree(heap_3004f750, 0, small_headers);
    } else if (mode_3004f754 == HeapMode::old_small) {
        auto* region = &old_head;
        do {
            if (const auto reservation = region->reservation) VirtualFree(bytes_at(reservation), 0, MEM_RELEASE);
            region = region->next;
        } while (region != &old_head);
    }
    HeapDestroy(heap_3004f750);
}

// 3002B857. The retry mode and callback cells have no writer in stock Bink.
void* __cdecl allocate_crt(std::size_t bytes) {
    if (bytes > max_request) return nullptr;
    if (mode_3004f754 == HeapMode::small && bytes <= small_limit) {
        if (auto* memory = allocate_small(static_cast<Word>(bytes))) return memory;
    }
    const auto rounded = ((bytes ? bytes : 1u) + 15u) & ~std::size_t{15};
    if (mode_3004f754 == HeapMode::old_small && rounded <= old_limit) {
        if (auto* memory = allocate_old_small(static_cast<Word>(rounded >> 4))) return memory;
    }
    return HeapAlloc(heap_3004f750, 0, rounded);
}

// 3002B909. Virtual region owners take precedence over HeapFree.
void __cdecl free_crt(void* pointer) {
    if (!pointer) return;
    if (mode_3004f754 == HeapMode::small) {
        if (auto* owner = find_small_region(pointer)) {
            release_small(owner, pointer);
            return;
        }
    } else if (mode_3004f754 == HeapMode::old_small && release_old(pointer)) {
        return;
    }
    HeapFree(heap_3004f750, 0, pointer);
}

} // namespace bink
