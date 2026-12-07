#include "../core/scope_exit.h"
#include "../core/crt_old_small_heap.h"
#include "../core/crt_small_heap.h"

#include <intrin.h>

namespace nr::graphics {
using nr2003::core::CrtOldSmallHeader;
using nr2003::core::CrtOldSmallPage;
using nr2003::core::CrtSmallHeader;
using Word = std::uint32_t;

void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
void* __cdecl dxg_crt_get_thread_data_1008c7ef();
void* __cdecl dxg_crt_allocate_small_1008dec0(Word);
void __cdecl dxg_crt_free_small_1008db97(CrtSmallHeader*, void*);
std::int32_t __cdecl dxg_crt_resize_small_1008e375(CrtSmallHeader*, void*, Word);
void* __cdecl dxg_crt_allocate_old_small_1008e963(Word);
void __cdecl dxg_crt_trim_old_small_1008e805(std::int32_t);

using DxgNewHandler = std::int32_t (__cdecl*)(Word);
volatile std::int32_t dxg_crt_new_mode_100c7f8c;
DxgNewHandler volatile dxg_crt_new_handler_100c7f90;
HANDLE volatile dxg_crt_heap_100e17a4;
volatile std::int32_t dxg_crt_heap_mode_100e17a8;
volatile Word dxg_crt_small_limit_100e17a0;
volatile Word dxg_crt_small_capacity_100e1788;
volatile Word dxg_crt_deferred_group_100e178c;
CrtSmallHeader* volatile dxg_crt_small_cursor_100e1790;
CrtSmallHeader* volatile dxg_crt_deferred_region_100e1794;
volatile std::int32_t dxg_crt_small_count_100e1798;
CrtSmallHeader* volatile dxg_crt_small_headers_100e179c;
volatile Word dxg_crt_old_small_limit_100b44cc = 0x1e0;
volatile Word dxg_crt_old_empty_pages_100c7eec;
CrtOldSmallHeader dxg_crt_old_header_100b24a8{
    &dxg_crt_old_header_100b24a8, &dxg_crt_old_header_100b24a8,
    dxg_crt_old_header_100b24a8.pages, dxg_crt_old_header_100b24a8.pages,
    reinterpret_cast<std::uint8_t*>(UINTPTR_MAX), reinterpret_cast<std::uint8_t*>(UINTPTR_MAX), {{240, 241}}, {}};
CrtOldSmallHeader* volatile dxg_crt_old_cursor_100b44c8 = &dxg_crt_old_header_100b24a8;

namespace {
constexpr Word max_request = 0xffffffe0u;
constexpr Word small_region_size = 0x100000u;
constexpr Word old_region_size = 0x400000u;
constexpr Word old_page_size = 0x1000u;
constexpr Word old_first_commit = 0x10000u;

constexpr char heap_override_name_100a0028[] = "__MSVCRT_HEAP_SELECT";
constexpr char global_heap_override_100a0010[] = "__GLOBAL_HEAP_SELECTED";

void upper_heap_rule(char* text) {
    for (; *text; ++text)
        if (*text >= 'a' && *text <= 'z') *text -= 'a' - 'A';
}

bool begins_with(const char* text, const char* prefix) {
    for (; *prefix; ++prefix, ++text)
        if (*text != *prefix) return false;
    return true;
}

char* find_heap_rule(char* rules, const char* module) {
    if (!*module) return rules;
    for (; *rules; ++rules)
        if (*rules == *module && begins_with(rules + 1, module + 1)) return rules;
    return nullptr;
}

// 1008CD2E. Query the process image, not the DirectX module.
void read_linker_version_1008cd2e(Word* version) {
    auto* result = static_cast<volatile Word*>(version);
    *result = 0;
    const auto* image = reinterpret_cast<const volatile std::uint8_t*>(GetModuleHandleA(nullptr));
    if (*reinterpret_cast<const volatile std::uint16_t*>(image) != IMAGE_DOS_SIGNATURE) return;
    if (const auto offset = *reinterpret_cast<const volatile Word*>(image + 0x3c)) {
        auto* bytes = reinterpret_cast<volatile std::uint8_t*>(version);
        bytes[0] = image[offset + 0x1a];
        bytes[1] = image[offset + 0x1b];
    }
}

// 1008CE76 calls strtol in the initial C locale, before thread and locale startup.
std::int32_t parse_attach_heap_mode(const char* text) {
    while (*text == ' ' || (*text >= '\t' && *text <= '\r')) ++text;
    const bool negative = *text == '-';
    if (negative || *text == '+') ++text;
    const Word limit = negative ? 0x80000000u : 0x7fffffffu;
    Word mode = 0;
    bool overflow = false;
    for (; *text >= '0' && *text <= '9'; ++text) {
        const auto digit = static_cast<Word>(*text - '0');
        if (mode > limit / 10u || (mode == limit / 10u && digit > limit % 10u)) {
            overflow = true;
        } else {
            mode = mode * 10u + digit;
        }
    }
    if (overflow) {
        auto* data = static_cast<std::uint8_t*>(dxg_crt_get_thread_data_1008c7ef());
        *reinterpret_cast<volatile std::int32_t*>(data + 8) = 34;
    }
    return !negative && !overflow && mode <= 3 ? static_cast<std::int32_t>(mode) : 0;
}

Word __cdecl address(const void* pointer) { return reinterpret_cast<Word>(pointer); }

void initialize_old_page(Word page) {
    *reinterpret_cast<volatile std::uint8_t*>(page + 0xf8u) |= 0xffu;
    *reinterpret_cast<volatile Word*>(page) = page + 8u;
    *reinterpret_cast<volatile Word*>(page + 4u) = 240;
}

Word rounded_size(Word bytes) { return ((bytes ? bytes : 1u) + 15u) & ~15u; }

// 10090BEB. Read the current handler for each attempt.
bool retry_allocation(Word bytes) {
    const auto handler = dxg_crt_new_handler_100c7f90;
    return handler && handler(bytes) != 0;
}

// 1008DB6C. The range check is unsigned and excludes the next region.
CrtSmallHeader* find_small_region(void* pointer) {
    const auto count = dxg_crt_small_count_100e1798;
    auto cursor = address(dxg_crt_small_headers_100e179c);
    const auto end = cursor + static_cast<Word>(count) * sizeof(CrtSmallHeader);
    for (; cursor < end; cursor += sizeof(CrtSmallHeader)) {
        auto* header = reinterpret_cast<CrtSmallHeader*>(cursor);
        if (address(pointer) - address(static_cast<volatile CrtSmallHeader*>(header)->reservation) < small_region_size) return header;
    }
    return nullptr;
}

// 1008E8C7. Old pages keep one allocation byte per 16-byte unit.
volatile std::uint8_t* find_old_allocation(void* pointer, CrtOldSmallHeader** region, Word* page) {
    auto* const head = &dxg_crt_old_header_100b24a8;
    const auto target = address(pointer);
    auto* header = static_cast<volatile CrtOldSmallHeader*>(head);
    do {
        if (target > address(header->reservation) && target < address(header->end)) {
            const auto offset = target & 0xfffu;
            if ((target & 15u) || offset < 0x100u) return nullptr;
            *region = const_cast<CrtOldSmallHeader*>(header);
            const auto page_base = target & ~0xfffu;
            *page = page_base;
            return reinterpret_cast<volatile std::uint8_t*>(page_base + 8u + (offset - 0x100u) / 16u);
        }
        header = header->next;
    } while (header != head);
    return nullptr;
}

// 1008E91E. Trim after the 32nd page becomes empty.
void release_old_allocation(CrtOldSmallHeader* region, Word page, volatile std::uint8_t* entry) {
    auto* header = static_cast<volatile CrtOldSmallHeader*>(region);
    const auto offset = static_cast<std::int32_t>(page - address(header->reservation));
    auto& record = header->pages[offset >> 12];
    record.free_units += *entry;
    *entry = 0;
    const auto free_units = record.free_units;
    record.largest_free = 241;
    if (free_units == 240) {
        ++dxg_crt_old_empty_pages_100c7eec;
        if (dxg_crt_old_empty_pages_100c7eec == 32) dxg_crt_trim_old_small_1008e805(16);
    }
}

// 1008EC8F. Old allocations grow into adjacent empty 16-byte units.
bool resize_old_allocation(CrtOldSmallHeader* region, Word page, volatile std::uint8_t* entry, Word units) {
    const Word previous = *entry;
    auto& record = region->pages[(page - address(region->reservation)) >> 12];
    if (previous > units) {
        *entry = static_cast<std::uint8_t>(units);
        record.free_units += previous - units;
        record.largest_free = 241;
        return true;
    }
    if (previous == units) return false;
    const auto limit = page + 0xf8u;
    const auto start = reinterpret_cast<Word>(entry);
    const auto end = start + units;
    if (end > limit) return false;
    for (auto cursor = start + previous; cursor != end; ++cursor)
        if (*reinterpret_cast<volatile std::uint8_t*>(cursor)) return false;
    *entry = static_cast<std::uint8_t>(units);
    auto* words = reinterpret_cast<volatile Word*>(page);
    const auto next = words[0];
    if (start <= next && end > next) {
        if (end < limit) {
            words[0] = end;
            Word run = 0;
            while (!*reinterpret_cast<volatile std::uint8_t*>(end + run)) ++run;
            words[1] = run;
        } else {
            words[1] = 0;
            words[0] = page + 8u;
        }
    }
    record.free_units += previous - units;
    return true;
}

void copy_heap_bytes(void* destination, void* source, Word old_size, Word new_size) {
    __movsb(static_cast<unsigned char*>(destination), static_cast<unsigned char*>(source),
        old_size < new_size ? old_size : new_size);
}

void* try_new_small(Word bytes) {
    void* memory;
    dxg_crt_lock_1008b1f1(9);
    {
    auto _nr_finally_0 = ::nr::make_scope_exit([&]() { dxg_crt_unlock_1008b252(9); }); memory = dxg_crt_allocate_small_1008dec0(bytes); }
    return memory;
}

void* try_old_small(Word rounded) {
    void* memory;
    dxg_crt_lock_1008b1f1(9);
    {
    auto _nr_finally_1 = ::nr::make_scope_exit([&]() { dxg_crt_unlock_1008b252(9); }); memory = dxg_crt_allocate_old_small_1008e963(rounded >> 4); }
    return memory;
}

// 100880B3. The new small heap sees the original size; the old heap sees units.
void* allocate_once(Word bytes) {
    const auto mode = dxg_crt_heap_mode_100e17a8;
    if (mode == 3 && bytes <= dxg_crt_small_limit_100e17a0) {
        if (auto* memory = try_new_small(bytes)) return memory;
    }
    const auto size = rounded_size(bytes);
    if (mode == 2 && size <= dxg_crt_old_small_limit_100b44cc) {
        if (auto* memory = try_old_small(size)) return memory;
    }
    return HeapAlloc(dxg_crt_heap_100e17a4, 0, size);
}
}

// 10088075 and 10088087. malloc captures _newmode before trying the allocation.
void* __cdecl dxg_crt_allocate_10088075(Word size) {
    const auto new_mode = dxg_crt_new_mode_100c7f8c;
    if (size > max_request) return nullptr;
    do {
        if (auto* memory = allocate_once(size)) return memory;
    } while (new_mode && retry_allocation(size));
    return nullptr;
}

// 100881AF. The product wraps at 32 bits. The retry handler sees the rounded size.
void* __cdecl dxg_crt_calloc_100881af(Word count, Word size) {
    const auto requested = count * size;
    const auto rounded = requested <= max_request ? rounded_size(requested) : requested;
    do {
        if (rounded <= max_request) {
            const auto mode = dxg_crt_heap_mode_100e17a8;
            if (mode == 3 && requested <= dxg_crt_small_limit_100e17a0) {
                if (auto* memory = try_new_small(requested)) {
                    __stosb(static_cast<unsigned char*>(memory), 0, requested);
                    return memory;
                }
            } else if (mode == 2 && rounded <= dxg_crt_old_small_limit_100b44cc) {
                if (auto* memory = try_old_small(rounded)) {
                    __stosb(static_cast<unsigned char*>(memory), 0, rounded);
                    return memory;
                }
            }
            if (auto* memory = HeapAlloc(dxg_crt_heap_100e17a4, HEAP_ZERO_MEMORY, rounded)) return memory;
        }
    } while (dxg_crt_new_mode_100c7f8c && retry_allocation(rounded));
    return nullptr;
}

// 10087447. Unlock before calling HeapFree for pointers outside a small region.
void __cdecl dxg_crt_free_10087447(void* pointer) {
    if (!pointer) return;
    const auto mode = dxg_crt_heap_mode_100e17a8;
    if (mode == 2 || mode == 3) {
        bool found;
        dxg_crt_lock_1008b1f1(9);
        {
    auto _nr_finally_2 = ::nr::make_scope_exit([&]() { dxg_crt_unlock_1008b252(9); });
            if (mode == 3) {
                auto* region = find_small_region(pointer);
                found = region != nullptr;
                if (found) dxg_crt_free_small_1008db97(region, pointer);
            } else {
                CrtOldSmallHeader* region;
                Word page;
                auto* entry = find_old_allocation(pointer, &region, &page);
                found = entry != nullptr;
                if (found) release_old_allocation(region, page, entry);
            }
        }
        if (found) return;
    }
    HeapFree(dxg_crt_heap_100e17a4, 0, pointer);
}

// 1008878B. Keep the selected heap lane across calls to the new handler.
void* __cdecl dxg_crt_reallocate_1008878b(void* pointer, Word bytes) {
    if (!pointer) return dxg_crt_allocate_10088075(bytes);
    if (!bytes) { dxg_crt_free_10087447(pointer); return nullptr; }
    const auto mode = dxg_crt_heap_mode_100e17a8;
    if (mode == 2 && bytes <= max_request) bytes = rounded_size(bytes);
    do {
        if (bytes <= max_request) {
            void* memory = nullptr;
            if (mode == 3) {
                CrtSmallHeader* region;
                dxg_crt_lock_1008b1f1(9);
                {
    auto _nr_finally_3 = ::nr::make_scope_exit([&]() { dxg_crt_unlock_1008b252(9); });
                    region = find_small_region(pointer);
                    if (region) {
                        if (bytes <= dxg_crt_small_limit_100e17a0) {
                            if (dxg_crt_resize_small_1008e375(region, pointer, bytes)) memory = pointer;
                            else if ((memory = dxg_crt_allocate_small_1008dec0(bytes))) {
                                copy_heap_bytes(memory, pointer, reinterpret_cast<const Word*>(pointer)[-1] - 1, bytes);
                                dxg_crt_free_small_1008db97(find_small_region(pointer), pointer);
                            }
                        }
                        if (!memory) {
                            bytes = rounded_size(bytes);
                            memory = HeapAlloc(dxg_crt_heap_100e17a4, 0, bytes);
                            if (memory) {
                                copy_heap_bytes(memory, pointer, reinterpret_cast<const Word*>(pointer)[-1] - 1, bytes);
                                dxg_crt_free_small_1008db97(region, pointer);
                            }
                        }
                    }
                }
                if (!region) {
                    bytes = rounded_size(bytes);
                    memory = HeapReAlloc(dxg_crt_heap_100e17a4, 0, pointer, bytes);
                }
            } else if (mode == 2) {
                dxg_crt_lock_1008b1f1(9);
                {
    auto _nr_finally_4 = ::nr::make_scope_exit([&]() { dxg_crt_unlock_1008b252(9); });
                    CrtOldSmallHeader* region;
                    Word page;
                    if (auto* entry = find_old_allocation(pointer, &region, &page)) {
                        if (bytes < dxg_crt_old_small_limit_100b44cc) {
                            if (resize_old_allocation(region, page, entry, bytes >> 4)) memory = pointer;
                            else memory = dxg_crt_allocate_old_small_1008e963(bytes >> 4);
                        }
                        if (!memory) memory = HeapAlloc(dxg_crt_heap_100e17a4, 0, bytes);
                        if (memory && memory != pointer) {
                            copy_heap_bytes(memory, pointer, static_cast<Word>(*entry) << 4, bytes);
                            release_old_allocation(region, page, entry);
                        }
                    } else memory = HeapReAlloc(dxg_crt_heap_100e17a4, 0, pointer, bytes);
                }
            } else {
                bytes = rounded_size(bytes);
                memory = HeapReAlloc(dxg_crt_heap_100e17a4, 0, pointer, bytes);
            }
            if (memory) return memory;
        }
    } while (dxg_crt_new_mode_100c7f8c && retry_allocation(bytes));
    return nullptr;
}

// 10088ABA. New small tags include eight bytes of block overhead.
Word __cdecl dxg_crt_allocation_size_10088aba(void* pointer) {
    const auto mode = dxg_crt_heap_mode_100e17a8;
    if (mode == 2 || mode == 3) {
        bool found = false;
        Word size;
        dxg_crt_lock_1008b1f1(9);
        {
    auto _nr_finally_5 = ::nr::make_scope_exit([&]() { dxg_crt_unlock_1008b252(9); });
            if (mode == 3) {
                found = find_small_region(pointer) != nullptr;
                if (found) size = reinterpret_cast<const Word*>(pointer)[-1] - 9;
            } else {
                CrtOldSmallHeader* region;
                Word page;
                if (auto* entry = find_old_allocation(pointer, &region, &page)) {
                    size = static_cast<Word>(*entry) << 4;
                    found = true;
                }
            }
        }
        if (found) return size;
    }
    return static_cast<Word>(HeapSize(dxg_crt_heap_100e17a4, 0, pointer));
}

// 1008DB24. A failed allocation only publishes the null header table.
std::int32_t __cdecl dxg_crt_initialize_small_1008db24(volatile Word threshold) {
    auto* headers = static_cast<CrtSmallHeader*>(HeapAlloc(dxg_crt_heap_100e17a4, 0, 0x140));
    dxg_crt_small_headers_100e179c = headers;
    if (!headers) return 0;
    const auto limit = threshold;
    (void)dxg_crt_deferred_region_100e1794;
    dxg_crt_deferred_region_100e1794 = nullptr;
    (void)dxg_crt_small_count_100e1798;
    dxg_crt_small_count_100e1798 = 0;
    dxg_crt_small_cursor_100e1790 = headers;
    dxg_crt_small_limit_100e17a0 = limit;
    dxg_crt_small_capacity_100e1788 = 16;
    return 1;
}

// 1008E66B. Grow the old heap in 4 MB regions, with 16 pages committed first.
CrtOldSmallHeader* __cdecl dxg_crt_create_old_region_1008e66b() {
    auto* const head = &dxg_crt_old_header_100b24a8;
    auto* volatile_head = static_cast<volatile CrtOldSmallHeader*>(head);
    auto* header = head;
    if (address(volatile_head->reservation) != UINTPTR_MAX) {
        header = static_cast<CrtOldSmallHeader*>(HeapAlloc(dxg_crt_heap_100e17a4, 0, sizeof(CrtOldSmallHeader)));
        if (!header) return nullptr;
    }
    auto* const allocate_pages = &VirtualAlloc;
    const auto memory = address(allocate_pages(nullptr, old_region_size, MEM_RESERVE, PAGE_READWRITE));
    if (memory) {
        if (allocate_pages(reinterpret_cast<void*>(memory), old_first_commit, MEM_COMMIT, PAGE_READWRITE)) {
            auto* region = static_cast<volatile CrtOldSmallHeader*>(header);
            if (header == head) {
                if (!volatile_head->next) volatile_head->next = head;
                if (!volatile_head->previous) volatile_head->previous = head;
            } else {
                region->next = head;
                region->previous = volatile_head->previous;
                volatile_head->previous = header;
                static_cast<volatile CrtOldSmallHeader*>(region->previous)->next = header;
            }
            region->end = reinterpret_cast<std::uint8_t*>(memory + old_region_size);
            region->commit_page = &header->pages[16];
            region->reservation = reinterpret_cast<std::uint8_t*>(memory);
            region->current_page = header->pages;
            for (unsigned i = 0; i != 1024; ++i) {
                region->pages[i].free_units = i < 16 ? 240 : -1;
                region->pages[i].largest_free = 241;
            }
            __stosb(reinterpret_cast<unsigned char*>(memory), 0, old_first_commit);
            for (auto page = memory; page < address(region->reservation) + old_first_commit; page += old_page_size)
                initialize_old_page(page);
            return header;
        }
        VirtualFree(reinterpret_cast<void*>(memory), 0, MEM_RELEASE);
    }
    if (header != head) HeapFree(dxg_crt_heap_100e17a4, 0, header);
    return nullptr;
}

namespace {
// 1008E7AF. The static head remains in the list when its reservation is released.
void release_old_region(CrtOldSmallHeader* region) {
    auto* header = static_cast<volatile CrtOldSmallHeader*>(region);
    VirtualFree(header->reservation, 0, MEM_RELEASE);
    if (dxg_crt_old_cursor_100b44c8 == region) dxg_crt_old_cursor_100b44c8 = header->previous;
    if (region == &dxg_crt_old_header_100b24a8) {
        (void)header->reservation;
        header->reservation = reinterpret_cast<std::uint8_t*>(UINTPTR_MAX);
        return;
    }
    auto* previous = header->previous;
    previous->next = header->next;
    auto* next = header->next;
    static_cast<volatile CrtOldSmallHeader*>(next)->previous = header->previous;
    HeapFree(dxg_crt_heap_100e17a4, 0, region);
}

Word old_page_address(const volatile CrtOldSmallHeader* region, const volatile CrtOldSmallPage* record,
    Word reservation) {
    const auto index = static_cast<std::int32_t>(
        reinterpret_cast<Word>(record) - reinterpret_cast<Word>(region) - 0x18u) >> 3;
    return reservation + static_cast<Word>(index) * old_page_size;
}

void* scan_old_pages(CrtOldSmallHeader* region, volatile CrtOldSmallPage* record,
    volatile CrtOldSmallPage* limit, Word page, Word units) {
    auto* header = static_cast<volatile CrtOldSmallHeader*>(region);
    for (; record < limit; ++record, page += old_page_size) {
        const auto free_units = record->free_units;
        if (free_units < static_cast<std::int32_t>(units) || static_cast<Word>(record->largest_free) <= units) continue;
        // The 1008EB6B page routine matches Main's stateless 006D2722.
        if (auto* memory = nr2003::core::allocate_old_small_page_006d2722(
                reinterpret_cast<void*>(page), static_cast<Word>(free_units), units)) {
            dxg_crt_old_cursor_100b44c8 = region;
            record->free_units = static_cast<std::int32_t>(static_cast<Word>(record->free_units) - units);
            header->current_page = const_cast<CrtOldSmallPage*>(record);
            return memory;
        }
        record->largest_free = static_cast<std::int32_t>(units);
    }
    return nullptr;
}
}

// 1008E805. Trim from high to low pages and release an entirely empty region.
void __cdecl dxg_crt_trim_old_small_1008e805(volatile std::int32_t budget) {
    auto* head = static_cast<volatile CrtOldSmallHeader*>(&dxg_crt_old_header_100b24a8);
    auto* region = head->previous;
    do {
        auto* header = static_cast<volatile CrtOldSmallHeader*>(region);
        if (address(header->reservation) == UINTPTR_MAX) break;
        unsigned released = 0;
        for (unsigned i = 1024; i-- != 0;) {
            auto& record = header->pages[i];
            if (record.free_units != 240 ||
                !VirtualFree(reinterpret_cast<void*>(address(header->reservation) + i * old_page_size),
                             old_page_size, MEM_DECOMMIT)) continue;
            record.free_units |= -1;
            --dxg_crt_old_empty_pages_100c7eec;
            auto* earliest = header->commit_page;
            if (!earliest || earliest > &record) header->commit_page = const_cast<CrtOldSmallPage*>(&record);
            ++released;
            const auto remaining = static_cast<Word>(budget) - 1u;
            budget = static_cast<std::int32_t>(remaining);
            if (!remaining) break;
        }
        auto* current = region;
        region = header->previous;
        if (released && header->pages[0].free_units == -1) {
            unsigned i = 1;
            while (i < 1024 && header->pages[i].free_units == -1) ++i;
            if (i == 1024) release_old_region(current);
        }
    } while (region != head->previous && budget > 0);
}

// 1008E963. Search committed pages before committing more or reserving a new region.
void* __cdecl dxg_crt_allocate_old_small_1008e963(volatile Word requested) {
    auto* region = dxg_crt_old_cursor_100b44c8;
    Word units;
    do {
        auto* header = static_cast<volatile CrtOldSmallHeader*>(region);
        const auto reservation = address(header->reservation);
        units = requested;
        if (reservation != UINTPTR_MAX) {
            auto* first = header->current_page;
            auto* const end = header->pages + 1024;
            if (auto* memory = scan_old_pages(region, first, end, old_page_address(header, first, reservation), units)) return memory;
            first = header->current_page;
            if (auto* memory = scan_old_pages(region, header->pages, first, address(header->reservation), units)) return memory;
        }
        region = header->next;
    } while (region != dxg_crt_old_cursor_100b44c8);

    auto* head = &dxg_crt_old_header_100b24a8;
    region = head;
    do {
        auto* header = static_cast<volatile CrtOldSmallHeader*>(region);
        if (address(header->reservation) != UINTPTR_MAX && header->commit_page) {
            auto* const first = static_cast<volatile CrtOldSmallPage*>(header->commit_page);
            const auto page = old_page_address(header, first, address(header->reservation));
            Word count = 0;
            while (first[count].free_units == -1 && count < 16) ++count;
            auto* const committed = reinterpret_cast<void*>(page);
            if (VirtualAlloc(committed, count * old_page_size, MEM_COMMIT, PAGE_READWRITE) != committed) return nullptr;
            for (Word i = 0; i < count; ++i) {
                initialize_old_page(page + i * old_page_size);
                first[i].free_units = 240;
                first[i].largest_free = 241;
            }
            dxg_crt_old_cursor_100b44c8 = region;
            auto* next = first + count;
            const auto* end = header->pages + 1024;
            while (next < end && next->free_units != -1) ++next;
            header->commit_page = next < end ? const_cast<CrtOldSmallPage*>(next) : nullptr;
            units = requested;
            *reinterpret_cast<volatile std::uint8_t*>(page + 8u) = static_cast<std::uint8_t>(units);
            header->current_page = const_cast<CrtOldSmallPage*>(first);
            first->free_units -= static_cast<std::int32_t>(units);
            *reinterpret_cast<volatile Word*>(page + 4u) -= units;
            *reinterpret_cast<volatile Word*>(page) = page + units + 8u;
            return reinterpret_cast<void*>(page + 0x100u);
        }
        region = header->next;
    } while (region != head);

    region = dxg_crt_create_old_region_1008e66b();
    if (!region) return nullptr;
    auto* header = static_cast<volatile CrtOldSmallHeader*>(region);
    const auto page = address(header->reservation);
    const auto tag = static_cast<std::uint8_t>(units);
    *reinterpret_cast<volatile std::uint8_t*>(page + 8u) = tag;
    dxg_crt_old_cursor_100b44c8 = region;
    *reinterpret_cast<volatile Word*>(page) = page + units + 8u;
    *reinterpret_cast<volatile Word*>(page + 4u) = 240u - units;
    header->pages[0].free_units -= tag;
    return reinterpret_cast<void*>(page + 0x100u);
}

// 1008CD5B. Newer NT does not read the two legacy override rules.
std::int32_t __cdecl dxg_crt_select_heap_1008cd5b() {
    OSVERSIONINFOA windows;
    windows.dwOSVersionInfoSize = sizeof(windows);
    #pragma warning(suppress : 4996)
    if (GetVersionExA(&windows) && windows.dwPlatformId == VER_PLATFORM_WIN32_NT && windows.dwMajorVersion >= 5)
        return 1;

    char overrides[0x1090];
    if (GetEnvironmentVariableA(heap_override_name_100a0028, overrides, sizeof(overrides))) {
        upper_heap_rule(overrides);
        char* rule = overrides;
        if (!begins_with(overrides, global_heap_override_100a0010)) {
            char module[MAX_PATH];
            GetModuleFileNameA(nullptr, module, sizeof(module));
            upper_heap_rule(module);
            rule = find_heap_rule(overrides, module);
        }
        if (rule) {
            for (; *rule && *rule != ','; ++rule) {}
            if (*rule) {
                auto* value = rule + 1;
                auto* end = value;
                for (; *end && *end != ';'; ++end) {}
                if (*end) *end = 0;
                if (const auto mode = parse_attach_heap_mode(value)) return mode;
            }
        }
    }
    Word linker = 0;
    read_linker_version_1008cd2e(&linker);
    return (linker & 0xffu) < 6 ? 2 : 3;
}

// 1008CEA3 and 1008CF00. The DLL owns its own Windows heap and region lists.
std::int32_t __cdecl dxg_crt_initialize_heap_1008cea3(std::int32_t serialize) {
    const auto heap = HeapCreate(serialize ? 0 : HEAP_NO_SERIALIZE, 0x1000, 0);
    dxg_crt_heap_100e17a4 = heap;
    if (!heap) return 0;
    const auto mode = dxg_crt_select_heap_1008cd5b();
    dxg_crt_heap_mode_100e17a8 = mode;
    if ((mode == 3 && !dxg_crt_initialize_small_1008db24(0x3f8)) ||
        (mode == 2 && !dxg_crt_create_old_region_1008e66b())) {
        HeapDestroy(dxg_crt_heap_100e17a4);
        return 0;
    }
    return 1;
}

void __cdecl dxg_crt_destroy_heap_1008cf00() {
    const auto mode = dxg_crt_heap_mode_100e17a8;
    if (mode == 3) {
        if (dxg_crt_small_count_100e1798 > 0) {
            auto* header = static_cast<volatile CrtSmallHeader*>(dxg_crt_small_headers_100e179c);
            std::int32_t i = 0;
            do {
                VirtualFree(header->reservation, small_region_size, MEM_DECOMMIT);
                VirtualFree(header->reservation, 0, MEM_RELEASE);
                HeapFree(dxg_crt_heap_100e17a4, 0, header->region);
                ++header;
            } while (++i < dxg_crt_small_count_100e1798);
        }
        HeapFree(dxg_crt_heap_100e17a4, 0, dxg_crt_small_headers_100e179c);
    } else if (mode == 2) {
        auto* const head = &dxg_crt_old_header_100b24a8;
        auto* header = static_cast<volatile CrtOldSmallHeader*>(head);
        do {
            if (auto* memory = header->reservation) VirtualFree(memory, 0, MEM_RELEASE);
            header = header->next;
        } while (header != head);
    }
    HeapDestroy(dxg_crt_heap_100e17a4);
}
}
