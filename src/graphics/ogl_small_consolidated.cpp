#include "ogl_small_allocation.h"
#include "ogl_small_lifetime.h"

// === src/graphics/ogl_small_allocate.cpp ===
namespace nr::graphics {
// rend_ogl.dll 100606FA, 777 bytes.
void* __cdecl allocate_ogl_small_block_100606fa(std::uint32_t requested) {
    const auto count = static_cast<std::uint32_t>(ogl_small_count_101943d8);
    const auto headers = reinterpret_cast<std::uintptr_t>(ogl_small_headers_101943dc);
    const auto end = headers + count * 20;
    const auto rounded = (requested + 0x17) & 0xfffffff0u;
    const auto category = (static_cast<std::int32_t>(rounded) >> 4) - 1;
    const auto lower_mask = category < 32 ? 0xffffffffu >> (static_cast<std::uint32_t>(category) & 31) : 0;
    const auto upper_mask = category < 32 ? 0xffffffffu : 0xffffffffu >> ((static_cast<std::uint32_t>(category) - 32) & 31);
    const auto current = reinterpret_cast<std::uintptr_t>(ogl_small_current_101943d0);
    const auto eligible = [lower_mask, upper_mask](std::uintptr_t fields, unsigned lower, unsigned upper) {
        const auto high = ogl_small_word(fields, upper);
        const auto low = ogl_small_word(fields, lower);
        return ((high & upper_mask) | (low & lower_mask)) != 0;
    };
    auto header = current;
    while (header < end && !eligible(header, 0, 4)) header += 20;
    if (header == end) {
        header = headers;
        while (header < current && !eligible(header, 0, 4)) header += 20;
        if (header == current) {
            while (header < end && !ogl_small_word(header, 8)) header += 20;
            if (header == end) {
                header = headers;
                while (header < current && !ogl_small_word(header, 8)) header += 20;
                if (header == current) {
                    header = reinterpret_cast<std::uintptr_t>(create_ogl_small_region_10060a03());
                    if (!header) return nullptr;
                }
            }
            const auto selected = commit_ogl_small_group_10060ab4(reinterpret_cast<void*>(header));
            ogl_small_word(ogl_small_word(header, 16)) = static_cast<std::uint32_t>(selected);
            if (ogl_small_word(ogl_small_word(header, 16)) == 0xffffffffu) return nullptr;
        }
    }
    ogl_small_current_101943d0 = reinterpret_cast<std::uint8_t*>(header);
    const auto control = ogl_small_word(header, 16);
    auto group = ogl_small_word(control);
    if (group == 0xffffffffu || !eligible(control, 0x44 + group * 4, 0xc4 + group * 4)) {
        group = 0;
        while (!eligible(control, 0x44 + group * 4, 0xc4 + group * 4)) ++group;
    }
    const auto lists = control + group * 0x204 + 0x144;
    auto selected_mask = ogl_small_word(control, 0x44 + group * 4) & lower_mask;
    std::int32_t selected_class = 0;
    if (!selected_mask) { selected_mask = ogl_small_word(control, 0xc4 + group * 4) & upper_mask; selected_class = 32; }
    while (static_cast<std::int32_t>(selected_mask) >= 0) { selected_mask <<= 1; ++selected_class; }
    auto block = ogl_small_word(lists, static_cast<std::uint32_t>(selected_class) * 8 + 4);
    const auto remaining = ogl_small_word(block) - rounded;
    auto remainder_class = (static_cast<std::int32_t>(remaining) >> 4) - 1;
    if (remainder_class > 63) remainder_class = 63;
    if (remainder_class != selected_class) {
        const auto next = ogl_small_word(block, 4);
        if (next == ogl_small_word(block, 8)) {
            const auto upper = selected_class >= 32;
            const auto bit = ~(0x80000000u >> ((static_cast<std::uint32_t>(selected_class) - (upper ? 32 : 0)) & 31));
            ogl_small_word(control, (upper ? 0xc4 : 0x44) + group * 4) &= bit;
            const auto old = ogl_small_byte(control, static_cast<std::uint32_t>(selected_class) + 4);
            const auto value = static_cast<std::uint8_t>(old - 1);
            ogl_small_byte(control, static_cast<std::uint32_t>(selected_class) + 4) = value;
            if (!value) ogl_small_word(header, upper ? 4 : 0) &= bit;
        }
        auto previous = ogl_small_word(block, 8);
        auto following = ogl_small_word(block, 4);
        ogl_small_word(previous, 4) = following;
        following = ogl_small_word(block, 4);
        previous = ogl_small_word(block, 8);
        ogl_small_word(following, 8) = previous;
        if (remaining) {
            const auto head = lists + static_cast<std::uint32_t>(remainder_class) * 8;
            ogl_small_word(block, 4) = ogl_small_word(head, 4);
            ogl_small_word(block, 8) = head;
            ogl_small_word(head, 4) = block;
            following = ogl_small_word(block, 4);
            ogl_small_word(following, 8) = block;
            following = ogl_small_word(block, 4);
            if (following == ogl_small_word(block, 8)) {
                const auto old = ogl_small_byte(control, static_cast<std::uint32_t>(remainder_class) + 4);
                const auto upper = remainder_class >= 32;
                ogl_small_byte(control, static_cast<std::uint32_t>(remainder_class) + 4) = static_cast<std::uint8_t>(old + 1);
                const auto bit = 0x80000000u >> ((static_cast<std::uint32_t>(remainder_class) - (upper ? 32 : 0)) & 31);
                if (!old) ogl_small_word(header, upper ? 4 : 0) |= bit;
                ogl_small_word(control, (upper ? 0xc4 : 0x44) + group * 4) |= bit;
            }
        }
    }
    if (remaining) {
        ogl_small_word(block) = remaining;
        ogl_small_word(block + remaining - 4) = remaining;
    }
    block += remaining;
    ogl_small_word(block) = rounded + 1;
    ogl_small_word(block + rounded - 4) = rounded + 1;
    const auto old = ogl_small_word(lists);
    ogl_small_word(lists) = old + 1;
    if (!old && header == ogl_small_field_101943d4 && group == ogl_small_group_101943cc) ogl_small_field_101943d4 &= 0;
    ogl_small_word(control) = group;
    return reinterpret_cast<void*>(block + 4);
}
}

// === src/graphics/ogl_small_region.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10060A03, 177 bytes.
void* __cdecl create_ogl_small_region_10060a03() {
    auto count = static_cast<std::uint32_t>(ogl_small_count_101943d8);
    const auto capacity = ogl_small_capacity_101943c8;
    if (count == capacity) {
        auto resized = static_cast<std::uint8_t*>(HeapReAlloc(*static_cast<HANDLE volatile*>(&ogl_heap_handle_101943e4), 0, ogl_small_headers_101943dc, (capacity * 5 + 0x50) * 4));
        if (!resized) return nullptr;
        ogl_small_capacity_101943c8 += 16;
        ogl_small_headers_101943dc = resized;
        count = static_cast<std::uint32_t>(ogl_small_count_101943d8);
    }
    const auto header = reinterpret_cast<std::uintptr_t>(ogl_small_headers_101943dc) + count * 20;
    auto control = HeapAlloc(*static_cast<HANDLE volatile*>(&ogl_heap_handle_101943e4), 8, 0x41c4);
    ogl_small_word(header, 16) = reinterpret_cast<std::uintptr_t>(control);
    if (!control) return nullptr;
    auto pages = VirtualAlloc(nullptr, 0x100000, 0x2000, 4);
    ogl_small_word(header, 12) = reinterpret_cast<std::uintptr_t>(pages);
    if (!pages) {
        HeapFree(*static_cast<HANDLE volatile*>(&ogl_heap_handle_101943e4), 0, reinterpret_cast<void*>(ogl_small_word(header, 16)));
        return nullptr;
    }
    ogl_small_word(header, 8) |= 0xffffffffu;
    ogl_small_word(header) = 0;
    ogl_small_word(header, 4) = 0;
    ogl_small_count_101943d8 = static_cast<std::int32_t>(static_cast<std::uint32_t>(ogl_small_count_101943d8) + 1);
    ogl_small_word(ogl_small_word(header, 16)) |= 0xffffffffu;
    return reinterpret_cast<void*>(header);
}

// rend_ogl.dll 10060AB4, 251 bytes.
std::int32_t __cdecl commit_ogl_small_group_10060ab4(void* region) {
    const auto header = reinterpret_cast<std::uintptr_t>(region);
    const auto control = ogl_small_word(header, 16);
    auto available = ogl_small_word(header, 8);
    std::uint32_t group = 0;
    while (static_cast<std::int32_t>(available) >= 0) { available <<= 1; ++group; }
    const auto lists = control + group * 0x204 + 0x144;
    auto head = lists;
    for (unsigned index = 0; index < 63; ++index) {
        ogl_small_word(head, 8) = head;
        ogl_small_word(head, 4) = head;
        head += 8;
    }
    const auto pages = ogl_small_word(header, 12) + (group << 15);
    if (!VirtualAlloc(reinterpret_cast<void*>(pages), 0x8000, 0x1000, 4)) return -1;
    const auto last = pages + 0x7000;
    if (pages <= last) {
        auto cursor = pages + 16;
        do {
            ogl_small_word(cursor - 8) |= 0xffffffffu;
            ogl_small_word(cursor, 0xfec) |= 0xffffffffu;
            ogl_small_word(cursor - 4) = 0xff0;
            ogl_small_word(cursor) = cursor + 0xffc;
            ogl_small_word(cursor, 4) = cursor - 0x1004;
            ogl_small_word(cursor, 0xfe8) = 0xff0;
            cursor += 0x1000;
        } while (cursor - 16 <= last);
    }
    const auto large_head = lists + 0x1f8;
    ogl_small_word(large_head, 4) = pages + 12;
    ogl_small_word(pages + 12, 8) = large_head;
    ogl_small_word(large_head, 8) = last + 12;
    ogl_small_word(last + 12, 4) = large_head;
    ogl_small_word(control, 0x44 + group * 4) &= 0;
    ogl_small_word(control, 0xc4 + group * 4) = 1;
    const auto old = ogl_small_byte(control, 0x43);
    ogl_small_byte(control, 0x43) = static_cast<std::uint8_t>(old + 1);
    if (!old) ogl_small_word(header, 4) |= 1;
    ogl_small_word(header, 8) &= ~(0x80000000u >> (group & 31));
    return static_cast<std::int32_t>(group);
}
}

// === src/graphics/ogl_small_allocation_data.cpp ===
namespace nr::graphics {
volatile std::uint32_t ogl_small_group_101943cc;
}

// === src/graphics/ogl_small_free.cpp ===
namespace nr::graphics {
// rend_ogl.dll 100603A6, 43 bytes.
void* __cdecl find_ogl_small_block_100603a6(const void* pointer) {
    const auto count = static_cast<std::uint32_t>(ogl_small_count_101943d8);
    auto header = reinterpret_cast<std::uintptr_t>(ogl_small_headers_101943dc);
    const auto end = header + count * 20;
    while (header < end) {
        if (reinterpret_cast<std::uintptr_t>(pointer) - ogl_small_word(header, 12) < 0x100000u) return reinterpret_cast<void*>(header);
        header += 20;
    }
    return nullptr;
}

// rend_ogl.dll 100603D1, 809 bytes.
void __cdecl free_ogl_small_block_100603d1(void* region, void* pointer) {
    auto header = reinterpret_cast<std::uintptr_t>(region);
    const auto address = reinterpret_cast<std::uintptr_t>(pointer);
    const auto control = ogl_small_word(header, 16);
    auto block = address - 4;
    const auto group = (address - ogl_small_word(header, 12)) >> 15;
    const auto lists = control + group * 0x204 + 0x144;
    auto size = ogl_small_word(block) - 1;
    if (size & 1) return;
    const auto next_block = block + size;
    const auto next_size = ogl_small_word(next_block);
    const auto previous_size = ogl_small_word(block - 4);
    if (!(next_size & 1)) {
        ogl_small_erase(header, control, group, ogl_small_free_class(next_size), next_block);
        size += next_size;
    }
    auto category = ogl_small_free_class(size);
    std::uint32_t previous_category = 0;
    if (!(previous_size & 1)) {
        block -= previous_size;
        previous_category = ogl_small_free_class(previous_size);
        size += previous_size;
        category = ogl_small_free_class(size);
        if (previous_category != category) ogl_small_erase(header, control, group, previous_category, block);
    }
    if ((previous_size & 1) || previous_category != category) ogl_small_insert(header, control, group, category, lists, block);
    ogl_small_word(block) = size;
    ogl_small_word(block + size - 4) = size;
    const auto old = ogl_small_word(lists);
    const auto value = old - 1;
    ogl_small_word(lists) = value;
    if (value) return;
    auto pending = ogl_small_field_101943d4;
    if (pending) {
        auto selected = ogl_small_group_101943cc;
        const auto pages = ogl_small_word(pending, 12) + (selected << 15);
        VirtualFree(reinterpret_cast<void*>(pages), 0x8000, 0x4000);
        selected = ogl_small_group_101943cc;
        pending = ogl_small_field_101943d4;
        ogl_small_word(pending, 8) |= 0x80000000u >> (selected & 31);
        pending = ogl_small_field_101943d4;
        selected = ogl_small_group_101943cc;
        ogl_small_word(ogl_small_word(pending, 16), 0xc4 + selected * 4) &= 0;
        pending = ogl_small_field_101943d4;
        auto fields = ogl_small_word(pending, 16);
        const auto count = ogl_small_byte(fields, 0x43);
        ogl_small_byte(fields, 0x43) = static_cast<std::uint8_t>(count - 1);
        pending = ogl_small_field_101943d4;
        fields = ogl_small_word(pending, 16);
        if (!ogl_small_byte(fields, 0x43)) {
            ogl_small_word(pending, 4) &= 0xfffffffeu;
            pending = ogl_small_field_101943d4;
        }
        if (ogl_small_word(pending, 8) == 0xffffffffu) {
            VirtualFree(reinterpret_cast<void*>(ogl_small_word(pending, 12)), 0, 0x8000);
            pending = ogl_small_field_101943d4;
            HeapFree(*static_cast<HANDLE volatile*>(&ogl_heap_handle_101943e4), 0, reinterpret_cast<void*>(ogl_small_word(pending, 16)));
            const auto entries = static_cast<std::uint32_t>(ogl_small_count_101943d8);
            const auto headers = reinterpret_cast<std::uintptr_t>(ogl_small_headers_101943dc);
            pending = ogl_small_field_101943d4;
            move_ogl_memory_10060020(reinterpret_cast<void*>(pending), reinterpret_cast<void*>(pending + 20), entries * 20 - pending + headers - 20);
            ogl_small_count_101943d8 = static_cast<std::int32_t>(static_cast<std::uint32_t>(ogl_small_count_101943d8) - 1);
            if (header > ogl_small_field_101943d4) header -= 20;
            ogl_small_current_101943d0 = ogl_small_headers_101943dc;
        }
    }
    ogl_small_group_101943cc = group;
    ogl_small_field_101943d4 = header;
}
}

// === src/graphics/ogl_small_resize.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10060BAF, 758 bytes.
int __cdecl resize_ogl_small_block_10060baf(void* region, void* pointer, std::uint32_t requested) {
    const auto header = reinterpret_cast<std::uintptr_t>(region);
    const auto address = reinterpret_cast<std::uintptr_t>(pointer);
    const auto rounded = (requested + 0x17) & 0xfffffff0u;
    const auto group = (address - ogl_small_word(header, 12)) >> 15;
    const auto control = ogl_small_word(header, 16);
    const auto lists = control + group * 0x204 + 0x144;
    const auto size = ogl_small_word(address - 4) - 1;
    const auto next_block = address + size - 4;
    const auto next_size = ogl_small_word(next_block);
    if (static_cast<std::int32_t>(rounded) > static_cast<std::int32_t>(size)) {
        if ((next_size & 1) || static_cast<std::int32_t>(rounded) > static_cast<std::int32_t>(next_size + size)) return 0;
        ogl_small_erase(header, control, group, ogl_small_free_class(next_size), next_block);
        const auto remainder = next_size + size - rounded;
        if (static_cast<std::int32_t>(remainder) > 0) {
            const auto block = address + rounded - 4;
            ogl_small_insert(header, control, group, ogl_small_free_class(remainder), lists, block);
            ogl_small_word(block) = remainder;
            ogl_small_word(block + remainder - 4) = remainder;
        }
        ogl_small_word(address - 4) = rounded + 1;
        ogl_small_word(address + rounded - 8) = rounded + 1;
    } else if (static_cast<std::int32_t>(rounded) < static_cast<std::int32_t>(size)) {
        auto remainder = size - rounded;
        ogl_small_word(address - 4) = rounded + 1;
        const auto block = address + rounded - 4;
        ogl_small_word(block - 4) = rounded + 1;
        if (!(next_size & 1)) {
            ogl_small_erase(header, control, group, ogl_small_free_class(next_size), next_block);
            remainder += next_size;
        }
        ogl_small_insert(header, control, group, ogl_small_free_class(remainder), lists, block);
        ogl_small_word(block) = remainder;
        ogl_small_word(block + remainder - 4) = remainder;
    }
    return 1;
}
}
