#include "ogl_small_lifetime.h"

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
