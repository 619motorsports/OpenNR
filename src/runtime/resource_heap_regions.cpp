#include <cstdint>
#include <windows.h>
#include <intrin.h>

extern "C" {
extern LPVOID (WINAPI* volatile papyres_heap_alloc_import)(HANDLE, DWORD, SIZE_T);
extern LPVOID (WINAPI* volatile papyres_heap_realloc_import)(HANDLE, DWORD, LPVOID, SIZE_T);
extern BOOL (WINAPI* volatile papyres_heap_free_import)(HANDLE, DWORD, LPVOID);
extern LPVOID (WINAPI* volatile papyres_virtual_alloc_import)(LPVOID, SIZE_T, DWORD, DWORD);
extern BOOL (WINAPI* volatile papyres_virtual_free_import)(LPVOID, SIZE_T, DWORD);
}
#pragma comment(linker, "/alternatename:_papyres_heap_alloc_import=__imp__HeapAlloc@12")
#pragma comment(linker, "/alternatename:_papyres_heap_realloc_import=__imp__HeapReAlloc@16")
#pragma comment(linker, "/alternatename:_papyres_heap_free_import=__imp__HeapFree@12")
#pragma comment(linker, "/alternatename:_papyres_virtual_alloc_import=__imp__VirtualAlloc@16")
#pragma comment(linker, "/alternatename:_papyres_virtual_free_import=__imp__VirtualFree@12")

static_assert(sizeof(void*) == 4);
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::runtime::resource {
extern std::uint8_t image_data_10006000[];
// The memory routines below retain their original CRT call boundaries.
void* __cdecl move_bytes_10004740(void*, const void*, std::uint32_t);
void* __cdecl fill_bytes_10003fc0(void*, std::int32_t, std::uint32_t);
std::uint32_t __cdecl create_region_10003644();
std::int32_t __cdecl commit_group_100036f5(std::uint32_t);
std::uint32_t __cdecl create_page_region_100037f0();
void __cdecl release_page_region_10003934(std::uint32_t);
void __cdecl trim_pages_1000398a(std::int32_t);
std::uint32_t __cdecl allocate_page_run_10003cf0(std::uint32_t, std::uint32_t, std::uint32_t);
namespace {
using U = std::uint32_t;
using I = std::int32_t;
U image(U native) { return reinterpret_cast<U>(image_data_10006000) + native - 0x10006000u; }
volatile U& w(U at) { return *reinterpret_cast<volatile U*>(at); }
volatile std::uint8_t& b(U at) { return *reinterpret_cast<volatile std::uint8_t*>(at); }
void decrement_byte(U at) { auto& cell = b(at); cell = static_cast<std::uint8_t>(cell - 1u); }
volatile U& g(U native) { return w(image(native)); }
void* pointer(U at) { return reinterpret_cast<void*>(at); }
HANDLE heap() { return reinterpret_cast<HANDLE>(g(0x10008fe8)); }
U bit(U index) { return 0x80000000u >> (index & 31u); }
U free_bin(U size) {
    const U index = static_cast<U>((static_cast<I>(size) >> 4) - 1);
    return index > 63u ? 63u : index;
}
// List links are reloaded after each write because the link homes can alias.
void unlink(U node) {
    const U previous = w(node + 8);
    const U next = w(node + 4);
    w(previous + 4) = next;
    const U reloaded_next = w(node + 4);
    const U reloaded_previous = w(node + 8);
    w(reloaded_next + 8) = reloaded_previous;
}
void remove_bin(U region, U metadata, U group, U index) {
    const U mask = ~bit(index);
    const U bitmap = metadata + (index < 32u ? 0x44u : 0xc4u) + group * 4u;
    w(bitmap) &= mask;
    decrement_byte(metadata + 4u + index);
    if (b(metadata + 4u + index) == 0) w(region + (index < 32u ? 0u : 4u)) &= mask;
}
}

// 10002F9F..10002FE6. Publish the failed allocation before returning zero.
__declspec(noinline) U __cdecl initialize_regions_10002f9f(U) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U table = reinterpret_cast<U>(papyres_heap_alloc_import(heap(), 0, 0x140));
    g(0x10008dac) = table;
    if (table == 0) return 0;
    const U mode = homes[0];
    g(0x10008da4) &= 0u;
    g(0x10008da8) &= 0u;
    g(0x10008da0) = table;
    g(0x10008db0) = mode;
    g(0x10008d98) = 16;
    return 1;
}

// 10002FE7..10003011. The end and table base are captured once.
__declspec(noinline) U __cdecl find_region_10002fe7(U address) {
    const U count = g(0x10008da8);
    U cursor = g(0x10008dac);
    const U end = cursor + count * 20u;
    while (cursor < end) {
        if (address - w(cursor + 12) < 0x100000u) return cursor;
        cursor += 20u;
    }
    return 0;
}

// 10003012..1000333A. Free boundary-tag blocks and retain one empty group.
__declspec(noinline) void __cdecl release_region_block_10003012(U, U) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U region = homes[0];
    const U user = homes[1];
    const U metadata = w(region + 16);
    U node = user - 4u;
    const U group = (user - w(region + 12)) >> 15;
    const U lists = metadata + 0x144u + group * 0x204u;
    U size = w(node) - 1u;
    if ((size & 1u) != 0) return;
    const U next_size = w(node + size);
    const U previous_size = w(node - 4);
    const U next = node + size;
    homes[1] = next;
    if ((next_size & 1u) == 0) {
        const U index = free_bin(next_size);
        if (w(next + 4) == w(next + 8)) remove_bin(region, metadata, group, index);
        size += next_size;
        unlink(next);
    }
    U index = free_bin(size);
    U old_index = region;
    if ((previous_size & 1u) == 0) {
        node -= previous_size;
        homes[1] = node;
        old_index = free_bin(previous_size);
        size += previous_size;
        index = free_bin(size);
        if (old_index != index) {
            if (w(node + 4) == w(node + 8)) remove_bin(region, metadata, group, old_index);
            unlink(node);
        }
    }
    if ((previous_size & 1u) != 0 || old_index != index) {
        const U head = lists + index * 8u;
        w(node + 4) = w(head + 4);
        w(node + 8) = head;
        w(head + 4) = node;
        w(w(node + 4) + 8) = node;
        if (w(node + 4) == w(node + 8)) {
            const auto count = b(metadata + 4u + index);
            b(reinterpret_cast<U>(homes) + 7u) = count;
            b(metadata + 4u + index) = static_cast<std::uint8_t>(count + 1u);
            if (b(reinterpret_cast<U>(homes) + 7u) == 0) w(homes[0] + (index < 32u ? 0u : 4u)) |= bit(index);
            w(metadata + (index < 32u ? 0x44u : 0xc4u) + group * 4u) |= bit(index);
        }
    }
    w(node) = size;
    w(node + size - 4u) = size;
    w(lists) -= 1u;
    if (w(lists) != 0) return;
    U empty = g(0x10008da4);
    if (empty != 0) {
        const auto release = papyres_virtual_free_import;
        const U slot = g(0x10008d9c);
        release(pointer(w(empty + 12) + (slot << 15)), 0x8000, MEM_DECOMMIT);
        const U reloaded_slot = g(0x10008d9c);
        empty = g(0x10008da4);
        w(empty + 8) |= bit(reloaded_slot);
        empty = g(0x10008da4);
        const U bitmap_slot = g(0x10008d9c);
        w(w(empty + 16) + 0xc4u + bitmap_slot * 4u) &= 0u;
        empty = g(0x10008da4);
        decrement_byte(w(empty + 16) + 0x43u);
        empty = g(0x10008da4);
        if (b(w(empty + 16) + 0x43u) == 0) {
            w(empty + 4) &= 0xfffffffeu;
            empty = g(0x10008da4);
        }
        if (w(empty + 8) == 0xffffffffu) {
            release(pointer(w(empty + 12)), 0, MEM_RELEASE);
            empty = g(0x10008da4);
            papyres_heap_free_import(heap(), 0, pointer(w(empty + 16)));
            const U count = g(0x10008da8);
            const U base = g(0x10008dac);
            empty = g(0x10008da4);
            move_bytes_10004740(pointer(empty), pointer(empty + 20u), count * 20u - empty + base - 20u);
            g(0x10008da8) -= 1u;
            if (homes[0] > g(0x10008da4)) homes[0] -= 20u;
            g(0x10008da0) = g(0x10008dac);
        }
    }
    const U current = homes[0];
    g(0x10008d9c) = group;
    g(0x10008da4) = current;
}

// 1000333B..10003643. Search two bitmap halves, then split from the block's end.
__declspec(noinline) U __cdecl allocate_region_block_1000333b(U) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U count = g(0x10008da8);
    const U base = g(0x10008dac);
    const U end = base + count * 20u;
    const U size = (homes[0] + 23u) & ~15u;
    const I requested_bin = (static_cast<I>(size) >> 4) - 1;
    const U low = requested_bin < 32 ? 0xffffffffu >> (static_cast<U>(requested_bin) & 31u) : 0u;
    const U high = requested_bin < 32 ? 0xffffffffu : 0xffffffffu >> ((static_cast<U>(requested_bin) - 32u) & 31u);
    const U start = g(0x10008da0);
    U region = start;
    homes[0] = region;
    auto available = [low, high](U r) { const U hi = w(r + 4); const U lo = w(r); return ((hi & high) | (lo & low)) != 0; };
    while (region < end && !available(region)) { region += 20u; homes[0] = region; }
    if (region == end) {
        region = base; homes[0] = region;
        while (region < start && !available(region)) { region += 20u; homes[0] = region; }
        if (region == start) {
            while (region < end && w(region + 8) == 0) { region += 20u; homes[0] = region; }
            if (region == end) {
                region = base; homes[0] = region;
                while (region < start && w(region + 8) == 0) { region += 20u; homes[0] = region; }
                if (region == start) { region = create_region_10003644(); homes[0] = region; if (region == 0) return 0; }
            }
            const I committed = commit_group_100036f5(region);
            w(w(region + 16)) = static_cast<U>(committed);
            if (w(w(region + 16)) == 0xffffffffu) return 0;
        }
    }
    g(0x10008da0) = region;
    const U metadata = w(region + 16);
    U group = w(metadata);
    if (group == 0xffffffffu || ((w(metadata + 0xc4u + group * 4u) & high) | (w(metadata + 0x44u + group * 4u) & low)) == 0) {
        group = 0;
        while (((w(metadata + 0xc4u + group * 4u) & high) | (w(metadata + 0x44u + group * 4u) & low)) == 0) ++group;
    }
    const U lists = metadata + 0x144u + group * 0x204u;
    U selected = 0;
    U bitmap = w(metadata + 0x44u + group * 4u) & low;
    if (bitmap == 0) { bitmap = w(metadata + 0xc4u + group * 4u) & high; selected = 32; }
    while (static_cast<I>(bitmap) >= 0) { bitmap <<= 1; ++selected; }
    U node = w(lists + selected * 8u + 4u);
    const U remainder = w(node) - size;
    I remainder_bin = (static_cast<I>(remainder) >> 4) - 1;
    if (remainder_bin > 63) remainder_bin = 63;
    const U target = static_cast<U>(remainder_bin);
    if (target != selected) {
        if (w(node + 4) == w(node + 8)) remove_bin(region, metadata, group, selected);
        unlink(node);
        if (remainder != 0) {
            const U head = lists + target * 8u;
            w(node + 4) = w(head + 4); w(node + 8) = head; w(head + 4) = node;
            w(w(node + 4) + 8) = node;
            if (w(node + 4) == w(node + 8)) {
                const auto old = b(metadata + target + 4u);
                b(reinterpret_cast<U>(homes) + 3u) = old;
                b(metadata + target + 4u) = static_cast<std::uint8_t>(old + 1u);
                if (b(reinterpret_cast<U>(homes) + 3u) == 0) w(region + (remainder_bin < 32 ? 0u : 4u)) |= bit(target);
                w(metadata + (remainder_bin < 32 ? 0x44u : 0xc4u) + group * 4u) |= bit(target);
            }
        }
    }
    if (remainder != 0) { w(node) = remainder; w(node + remainder - 4u) = remainder; }
    node += remainder;
    w(node) = size + 1u; w(node + size - 4u) = size + 1u;
    const U used = w(lists); w(lists) = used + 1u;
    if (used == 0 && region == g(0x10008da4) && group == g(0x10008d9c)) g(0x10008da4) &= 0u;
    w(metadata) = group;
    return node + 4u;
}

// 10003644..100036F4. Moving the table does not repair the old search cursor here.
__declspec(noinline) U __cdecl create_region_10003644() {
    U count = g(0x10008da8);
    const U capacity = g(0x10008d98);
    if (count == capacity) {
        const U replacement = reinterpret_cast<U>(papyres_heap_realloc_import(heap(), 0, pointer(g(0x10008dac)), (capacity * 5u + 0x50u) * 4u));
        if (replacement == 0) return 0;
        g(0x10008d98) += 16u;
        g(0x10008dac) = replacement;
        count = g(0x10008da8);
    }
    const U region = g(0x10008dac) + count * 20u;
    const U metadata = reinterpret_cast<U>(papyres_heap_alloc_import(heap(), HEAP_ZERO_MEMORY, 0x41c4));
    w(region + 16) = metadata;
    if (metadata == 0) return 0;
    const U reserved = reinterpret_cast<U>(papyres_virtual_alloc_import(nullptr, 0x100000, MEM_RESERVE, PAGE_READWRITE));
    w(region + 12) = reserved;
    if (reserved == 0) { papyres_heap_free_import(heap(), 0, pointer(w(region + 16))); return 0; }
    w(region + 8) |= 0xffffffffu;
    w(region) = 0; w(region + 4) = 0;
    g(0x10008da8) += 1u;
    w(w(region + 16)) |= 0xffffffffu;
    return region;
}

// 100036F5..100037EF. Initialize 63 empty bins before the commit call.
__declspec(noinline) I __cdecl commit_group_100036f5(U) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U region = homes[0];
    const U metadata = w(region + 16);
    U bitmap = w(region + 8), group = 0;
    while (static_cast<I>(bitmap) >= 0) { bitmap <<= 1; ++group; }
    const U lists = metadata + 0x144u + group * 0x204u;
    for (U i = 0; i < 63u; ++i) { const U head = lists + i * 8u; w(head + 8) = head; w(head + 4) = head; }
    const U start = w(region + 12) + (group << 15);
    if (papyres_virtual_alloc_import(pointer(start), 0x8000, MEM_COMMIT, PAGE_READWRITE) == nullptr) return -1;
    const U last = start + 0x7000u;
    if (start <= last) {
        U cursor = start + 16u;
        do {
            w(cursor - 8) |= 0xffffffffu; w(cursor + 0xfecu) |= 0xffffffffu;
            w(cursor - 4) = 0xff0; w(cursor) = cursor + 0xffcu; w(cursor + 4) = cursor - 0x1004u;
            w(cursor + 0xfe8u) = 0xff0;
            cursor += 0x1000u;
        } while (cursor - 16u <= last);
    }
    const U head = lists + 0x1f8u;
    w(head + 4) = start + 12u; w(start + 20u) = head;
    w(head + 8) = last + 12u; w(last + 16u) = head;
    w(metadata + 0x44u + group * 4u) &= 0u;
    w(metadata + 0xc4u + group * 4u) = 1;
    const auto count = b(metadata + 0x43u);
    b(metadata + 0x43u) = static_cast<std::uint8_t>(count + 1u);
    if (count == 0) w(homes[0] + 4) |= 1u;
    w(homes[0] + 8) &= ~bit(group);
    return static_cast<I>(group);
}

// 100037F0..10003933. The static first descriptor and the circular list share image data.
__declspec(noinline) U __cdecl create_page_region_100037f0() {
    const U anchor = image(0x10006340);
    U region = anchor;
    if (g(0x10006350) != 0xffffffffu) {
        region = reinterpret_cast<U>(papyres_heap_alloc_import(heap(), 0, 0x2020));
        if (region == 0) return 0;
    }
    const auto allocate = papyres_virtual_alloc_import;
    U start = reinterpret_cast<U>(allocate(nullptr, 0x400000, MEM_RESERVE, PAGE_READWRITE));
    if (start != 0) {
        if (allocate(pointer(start), 0x10000, MEM_COMMIT, PAGE_READWRITE) != nullptr) {
            if (region == anchor) {
                if (w(anchor) == 0) w(anchor) = anchor;
                if (w(anchor + 4) == 0) w(anchor + 4) = anchor;
            } else {
                w(region) = anchor; w(region + 4) = w(anchor + 4); w(anchor + 4) = region;
                w(w(region + 4)) = region;
            }
            w(region + 20) = start + 0x400000u;
            w(region + 12) = region + 0x98u;
            w(region + 16) = start; w(region + 8) = region + 24u;
            for (U i = 0; i < 0x400u; ++i) { w(region + 24u + i * 8u) = i < 16u ? 0xf0u : 0xffffffffu; w(region + 28u + i * 8u) = 0xf1; }
            fill_bytes_10003fc0(pointer(start), 0, 0x10000);
            while (start < w(region + 16) + 0x10000u) {
                b(start + 0xf8u) |= 0xffu; w(start) = start + 8u; w(start + 4) = 0xf0;
                start += 0x1000u;
            }
            return region;
        }
        papyres_virtual_free_import(pointer(start), 0, MEM_RELEASE);
    }
    if (region != anchor) papyres_heap_free_import(heap(), 0, pointer(region));
    return 0;
}

// 10003934..10003989. Unlink even when VirtualFree reports failure.
__declspec(noinline) void __cdecl release_page_region_10003934(U region) {
    papyres_virtual_free_import(pointer(w(region + 16)), 0, MEM_RELEASE);
    if (g(0x10008360) == region) g(0x10008360) = w(region + 4);
    if (region != image(0x10006340)) {
        w(w(region + 4)) = w(region);
        w(w(region) + 4) = w(region + 4);
        papyres_heap_free_import(heap(), 0, pointer(region));
        return;
    }
    g(0x10006350) |= 0xffffffffu;
}

// 1000398A..10003A4B. Scan backward and count only successful decommits.
__declspec(noinline) void __cdecl trim_pages_1000398a(I) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    U region = g(0x10006344);
    do {
        U previous = region;
        if (w(region + 16) != 0xffffffffu) {
            U released = 0;
            U entry = region + 0x2010u;
            I offset = 0x3ff000;
            do {
                if (w(entry) == 0xf0u && papyres_virtual_free_import(pointer(w(region + 16) + static_cast<U>(offset)), 0x1000, MEM_DECOMMIT) != 0) {
                    w(entry) |= 0xffffffffu; g(0x10008c04) -= 1u;
                    const U first = w(region + 12);
                    if (first == 0 || first > entry) w(region + 12) = entry;
                    ++released; homes[0] -= 1u;
                    if (homes[0] == 0) break;
                }
                offset -= 0x1000; entry -= 8u;
            } while (offset >= 0);
            previous = w(region + 4);
            if (released != 0 && w(region + 24) == 0xffffffffu) {
                U i = 1, cursor = region + 32u;
                while (i < 0x400u && w(cursor) == 0xffffffffu) { ++i; cursor += 8u; }
                if (i == 0x400u) release_page_region_10003934(region);
            }
        }
        if (previous == g(0x10006344) || static_cast<I>(homes[0]) <= 0) return;
        region = previous;
    } while (true);
}

// 10003A4C..10003AA2. Output homes can alias each other or the descriptor.
__declspec(noinline) U __cdecl find_page_block_10003a4c(U address, U* region_out, U* page_out) {
    const U anchor = image(0x10006340);
    U region = anchor;
    while (address <= w(region + 16) || address >= w(region + 20)) {
        region = w(region);
        if (region == anchor) return 0;
    }
    if ((address & 15u) != 0 || (address & 0xfffu) < 0x100u) return 0;
    *static_cast<volatile U*>(region_out) = region;
    const U page = address & 0xfffff000u;
    *static_cast<volatile U*>(page_out) = page;
    return static_cast<U>(static_cast<I>(address - page - 0x100u) >> 4) + page + 8u;
}

// 10003AA3..10003AE7. Clear the byte before testing the possibly aliased total.
__declspec(noinline) void __cdecl release_page_block_10003aa3(U region, U page, std::uint8_t* marker) {
    const U entry = region + 24u + static_cast<U>(static_cast<I>(page - w(region + 16)) >> 12) * 8u;
    w(entry) += *static_cast<volatile std::uint8_t*>(marker);
    *static_cast<volatile std::uint8_t*>(marker) &= 0u;
    const U total = w(entry);
    w(entry + 4) = 0xf1;
    if (total == 0xf0u) {
        g(0x10008c04) += 1u;
        if (g(0x10008c04) == 32u) trim_pages_1000398a(16);
    }
}

// 10003AE8..10003CEF. Sizes here are 16-byte units, not byte counts.
__declspec(noinline) U __cdecl allocate_page_block_10003ae8(U units) {
    U region = g(0x10008360);
    do {
        if (w(region + 16) != 0xffffffffu) {
            U entry = w(region + 8);
            U page = w(region + 16) + (static_cast<U>(static_cast<I>(entry - region - 24u) >> 3) << 12);
            const U end = region + 0x2018u;
            while (entry < end) {
                const U total = w(entry);
                if (static_cast<I>(total) >= static_cast<I>(units) && w(entry + 4) > units) {
                    const U result = allocate_page_run_10003cf0(page, total, units);
                    if (result != 0) { g(0x10008360) = region; w(entry) -= units; w(region + 8) = entry; return result; }
                    w(entry + 4) = units;
                }
                entry += 8u; page += 0x1000u;
            }
            const U stop = w(region + 8);
            page = w(region + 16); entry = region + 24u;
            while (entry < stop) {
                const U total = w(entry);
                if (static_cast<I>(total) >= static_cast<I>(units) && w(entry + 4) > units) {
                    const U result = allocate_page_run_10003cf0(page, total, units);
                    if (result != 0) { g(0x10008360) = region; w(entry) -= units; w(region + 8) = entry; return result; }
                    w(entry + 4) = units;
                }
                page += 0x1000u; entry += 8u;
            }
        }
        region = w(region);
    } while (region != g(0x10008360));
    const U anchor = image(0x10006340);
    region = anchor;
    while (w(region + 16) == 0xffffffffu || w(region + 12) == 0) {
        region = w(region);
        if (region == anchor) {
            region = create_page_region_100037f0();
            if (region == 0) return 0;
            const U page = w(region + 16);
            b(page + 8) = static_cast<std::uint8_t>(units);
            g(0x10008360) = region; w(page) = page + units + 8u; w(page + 4) = 0xf0u - units;
            w(region + 24) -= units & 0xffu;
            return page + 0x100u;
        }
    }
    const U first = w(region + 12);
    const U page = w(region + 16) + (static_cast<U>(static_cast<I>(first - region - 24u) >> 3) << 12);
    U cursor = first, pages = 0;
    U value = w(first);
    while (value == 0xffffffffu && pages < 16u) { cursor += 8u; ++pages; value = w(cursor); }
    const U bytes = pages << 12;
    if (reinterpret_cast<U>(papyres_virtual_alloc_import(pointer(page), bytes, MEM_COMMIT, PAGE_READWRITE)) != page) return 0;
    // The native call really has a zero count. Do not turn this into a clear.
    fill_bytes_10003fc0(pointer(page), static_cast<I>(bytes), 0);
    cursor = first;
    U page_cursor = page;
    for (U i = 0; i < pages; ++i) {
        b(page_cursor + 0xf8u) |= 0xffu; w(page_cursor) = page_cursor + 8u; w(page_cursor + 4) = 0xf0;
        w(cursor) = 0xf0; w(cursor + 4) = 0xf1;
        page_cursor += 0x1000u; cursor += 8u;
    }
    g(0x10008360) = region;
    const U end = region + 0x2018u;
    while (cursor < end && w(cursor) != 0xffffffffu) cursor += 8u;
    w(region + 12) = cursor < end ? cursor : 0;
    b(page + 8) = static_cast<std::uint8_t>(units);
    w(region + 8) = first; w(first) -= units; w(page + 4) -= units; w(page) = page + units + 8u;
    return page + 0x100u;
}

// 10003CF0..10003E13. Genuine dependency: scan the page's byte run map.
__declspec(noinline) U __cdecl allocate_page_run_10003cf0(U page, U remaining, U units) {
    const U cached = w(page);
    const U limit = page + 0xf8u;
    U available = w(page + 4);
    if (available >= units) {
        b(cached) = static_cast<std::uint8_t>(units);
        if (cached + units < limit) { w(page) += units; w(page + 4) -= units; }
        else { w(page + 4) &= 0u; w(page) = page + 8u; }
        return (cached + 8u) * 16u - page * 15u;
    }
    U cursor = cached;
    if (b(cached + available) != 0) cursor = cached + available;
    bool wrapped = false;
    for (;;) {
        if (!wrapped && cursor + units >= limit) { cursor = page + 8u; wrapped = true; }
        if (wrapped && (cursor >= cached || cursor + units >= limit)) return 0;
        const U occupied = b(cursor);
        if (occupied != 0) { cursor += occupied; continue; }
        U run = 1, after = cursor + 1u;
        while (b(after) == 0) { ++after; ++run; }
        if (run >= units) {
            if (cursor + units < limit) { w(page) = cursor + units; w(page + 4) = run - units; }
            else { w(page + 4) &= 0u; w(page) = page + 8u; }
            b(cursor) = static_cast<std::uint8_t>(units);
            return (cursor + 8u) * 16u - page * 15u;
        }
        if (!wrapped && cursor == cached) w(page + 4) = run;
        else { remaining -= run; if (remaining < units) return 0; }
        cursor = after;
    }
}

// 10003FC0..10004017. Byte prefix, aligned words, then byte tail.
// The x86 ABI requires a clear direction flag on entry and return.
__declspec(noinline) void* __cdecl fill_bytes_10003fc0(void*, I, U) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    U count = homes[2];
    const U destination = homes[0];
    if (count == 0) return pointer(homes[0]);
    const auto value = static_cast<std::uint8_t>(homes[1]);
    U cursor = destination;
    if (count >= 4u) {
        U prefix = (0u - destination) & 3u;
        count -= prefix;
        while (prefix != 0) { b(cursor) = value; ++cursor; --prefix; }
        const U pattern = static_cast<U>(value) * 0x01010101u;
        U words = count >> 2;
        count &= 3u;
        while (words != 0) { w(cursor) = pattern; cursor += 4u; --words; }
    }
    while (count != 0) { b(cursor) = value; ++cursor; --count; }
    return pointer(homes[0]);
}

// 10004740..10004A74, with six embedded jump tables. No replacement CRT call.
// Preserve the native byte/word access order for both overlap directions.
__declspec(noinline) void* __cdecl move_bytes_10004740(void*, const void*, U) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    U source = homes[1];
    U count = homes[2];
    U destination = homes[0];
    const U end = source + count;
    if (destination > source && destination < end) {
        source += count - 4u;
        destination += count - 4u;
        if ((destination & 3u) != 0 && count >= 4u) {
            U prefix = destination & 3u;
            count -= prefix;
            while (prefix != 0) {
                b(destination + 3u) = b(source + 3u);
                --source; --destination; --prefix;
            }
        }
        U words = count >> 2;
        count &= 3u;
        while (words != 0) {
            w(destination) = w(source);
            source -= 4u; destination -= 4u; --words;
        }
        while (count != 0) {
            b(destination + 3u) = b(source + 3u);
            --source; --destination; --count;
        }
    } else {
        if ((destination & 3u) != 0 && count >= 4u) {
            U prefix = 4u - (destination & 3u);
            count -= prefix;
            while (prefix != 0) {
                b(destination) = b(source);
                ++source; ++destination; --prefix;
            }
        }
        U words = count >> 2;
        count &= 3u;
        while (words != 0) {
            w(destination) = w(source);
            source += 4u; destination += 4u; --words;
        }
        while (count != 0) {
            b(destination) = b(source);
            ++source; ++destination; --count;
        }
    }
    return pointer(homes[0]);
}

// 10002880..10002BB4. A second genuine body with the same native move algorithm.
// Its separate entry retains its own return-home reload and payload access order.
__declspec(noinline) void* __cdecl move_memory_10002880(void*, const void*, U) {
    const auto* homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    U source = homes[1];
    U count = homes[2];
    U destination = homes[0];
    const U end = source + count;
    if (destination > source && destination < end) {
        source += count - 4u;
        destination += count - 4u;
        if ((destination & 3u) != 0 && count >= 4u) {
            U prefix = destination & 3u;
            count -= prefix;
            while (prefix != 0) {
                b(destination + 3u) = b(source + 3u);
                --source; --destination; --prefix;
            }
        }
        U words = count >> 2;
        count &= 3u;
        while (words != 0) {
            w(destination) = w(source);
            source -= 4u; destination -= 4u; --words;
        }
        while (count != 0) {
            b(destination + 3u) = b(source + 3u);
            --source; --destination; --count;
        }
    } else {
        if ((destination & 3u) != 0 && count >= 4u) {
            U prefix = 4u - (destination & 3u);
            count -= prefix;
            while (prefix != 0) {
                b(destination) = b(source);
                ++source; ++destination; --prefix;
            }
        }
        U words = count >> 2;
        count &= 3u;
        while (words != 0) {
            w(destination) = w(source);
            source += 4u; destination += 4u; --words;
        }
        while (count != 0) {
            b(destination) = b(source);
            ++source; ++destination; --count;
        }
    }
    return pointer(homes[0]);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
