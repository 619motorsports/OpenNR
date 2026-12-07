#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "layout_file_list_construction.h"
#include <intrin.h>
namespace nr2003::menus {
#pragma runtime_checks("", off)
// Main 00605DC0..00605F65 reuses the original argument home as the final allocation output.
__declspec(noinline) void* __fastcall initialize_layout_control_00605dc0(void* control, void* incoming, LayoutCursor*) {
    using Word = std::uint32_t;
    struct StyleWords {
        void* volatile first;
        void* volatile second;
        void* volatile third;
        volatile Word fourth;
        volatile Word fifth;
    } style;
    NR_ASSERT_LAYOUT_32((sizeof(StyleWords) == 20 && sizeof(void*) == 4), "");
    const Word self = nr::platform::ptr_to_u32(control);
    auto* const home = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word initial_cursor = *home;
    initialize_multiline_base_cursor_005fdbb0(control, incoming, reinterpret_cast<LayoutCursor*>(initial_cursor));
    const Word link = self + 0x1B2u;
    *reinterpret_cast<volatile Word*>(link) = nr::platform::ptr_to_u32(layout_file_list_link_base_table_006f9870);
    *reinterpret_cast<volatile Word*>(self + 0x1B7u) = self + 0x12u;
    *reinterpret_cast<volatile Word*>(self + 0x1BBu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x1CBu) = 0;
    const Word first_output = self + 0x1E8u;
    *reinterpret_cast<volatile Word*>(self + 0x1C3u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x1C7u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x1CFu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x1DCu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x1E0u) = 4;
    *reinterpret_cast<volatile Word*>(self + 0x1E4u) = 4;
    if (!mem_allocate_005cfce4(reinterpret_cast<void**>(first_output), 16))
        *reinterpret_cast<volatile Word*>(first_output) = 0;
    const Word second_output = self + 0x1F8u;
    *reinterpret_cast<volatile Word*>(self + 0x1ECu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x1F0u) = 4;
    *reinterpret_cast<volatile Word*>(self + 0x1F4u) = 4;
    if (!mem_allocate_005cfce4(reinterpret_cast<void**>(second_output), 16))
        *reinterpret_cast<volatile Word*>(second_output) = 0;
    const Word cursor = *home;
    *reinterpret_cast<volatile Word*>(self) = nr::platform::ptr_to_u32(layout_file_list_table_006f97e0);
    *reinterpret_cast<volatile Word*>(link) = nr::platform::ptr_to_u32(layout_file_list_link_table_006f97dc);
    const Word parent = *reinterpret_cast<const volatile Word*>(cursor + 4u);
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x16u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x1D3u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x1D4u) = 0;
    style.third = reinterpret_cast<void*>(parent + 0x1EDu);
    style.first = reinterpret_cast<void*>(parent + 0x305u);
    const Word fourth_style = *reinterpret_cast<const volatile Word*>(parent + 0x2F5u);
    style.second = reinterpret_cast<void*>(parent + 0x1CCu);
    const Word fifth_style = *reinterpret_cast<const volatile Word*>(parent + 0x2F9u);
    *reinterpret_cast<volatile Word*>(self + 0x1BFu) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x1D7u) = 1;
    *reinterpret_cast<volatile Word*>(self + 0x1D8u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x1D6u) = 0;
    style.fourth = fourth_style;
    style.fifth = fifth_style;
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x1B6u) = 1;
    Word child = 0;
    if (mem_allocate_005cfce4(reinterpret_cast<void**>(const_cast<Word*>(home)), 0xCFu)) {
        const Word allocation = *home;
        if (allocation) {
            const Word flags = *reinterpret_cast<const volatile Word*>(parent + 0x441u);
            const Word fourth = *reinterpret_cast<const volatile Word*>(parent + 0x110u);
            const Word third = *reinterpret_cast<const volatile Word*>(parent + 0x10Cu);
            const Word second = *reinterpret_cast<const volatile Word*>(parent + 0x108u);
            const Word first = *reinterpret_cast<const volatile Word*>(parent + 0x104u);
            child = nr::platform::ptr_to_u32(initialize_row_list_00604b10(reinterpret_cast<void*>(allocation),
                reinterpret_cast<void*>(second), static_cast<std::int32_t>(first), static_cast<std::int32_t>(second),
                static_cast<std::int32_t>(third + 17u), static_cast<std::int32_t>(fourth),
                reinterpret_cast<const Word*>(&style), flags, nullptr));
        }
    }
    *reinterpret_cast<volatile Word*>(self + 0x12u) = child;
    if (child) {
        const Word table = *reinterpret_cast<const volatile Word*>(child);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 0xCu);
        using Order = void (__fastcall*)(void*, Word, Word);
        reinterpret_cast<Order>(method)(reinterpret_cast<void*>(child), table, 10);
        const Word cell = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
        *reinterpret_cast<volatile Word*>(child + 0x43u) = self;
        *reinterpret_cast<volatile std::uint8_t*>(self + 0x16u) = 1;
        const Word linked_child = *reinterpret_cast<const volatile Word*>(cell);
        *reinterpret_cast<volatile Word*>(linked_child + 0xCBu) = link;
    }
    return control;
}
#pragma runtime_checks("", restore)
}
