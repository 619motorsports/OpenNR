#include "ogl_small_allocation.h"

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
