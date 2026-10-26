#include "layout_row_list_construction.h"
#include "application_profile.h"
#include <intrin.h>
namespace nr2003::menus {
char row_list_up_name_00756468[22] = "widgets\\sm_arrow_up_n";
char row_list_down_name_00756480[22] = "widgets\\sm_arrow_dn_n";
// Main 00604B10..00604C92 keeps style reads interleaved with public stores.
#pragma runtime_checks("", off)
__declspec(noinline) void* __fastcall initialize_row_list_00604b10(void* control, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, const std::uint32_t*, std::uint32_t, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(control);
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word third = homes[2];
    const Word fourth = homes[3];
    const Word first = homes[0];
    const Word second = homes[1];
    initialize_view_resource_base_00614fd0(control, reinterpret_cast<void*>(first),
        static_cast<std::int32_t>(first), static_cast<std::int32_t>(second),
        static_cast<std::int32_t>(third), static_cast<std::int32_t>(fourth), 0, 0);
    const Word first_output = self + 0x7bu;
    *reinterpret_cast<volatile Word*>(self + 0x6fu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x73u) = 4;
    *reinterpret_cast<volatile Word*>(self + 0x77u) = 4;
    if (!mem_allocate_005cfce4(reinterpret_cast<void**>(first_output), 16))
        *reinterpret_cast<volatile Word*>(first_output) = 0;
    const Word second_output = self + 0xbbu;
    *reinterpret_cast<volatile Word*>(self + 0xafu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0xb3u) = 4;
    *reinterpret_cast<volatile Word*>(self + 0xb7u) = 4;
    if (!mem_allocate_005cfce4(reinterpret_cast<void**>(second_output), 16))
        *reinterpret_cast<volatile Word*>(second_output) = 0;
    const Word style = homes[4];
    *reinterpret_cast<volatile Word*>(self) = reinterpret_cast<Word>(layout_row_list_table_006f9768);
    *reinterpret_cast<volatile Word*>(self + 0xa7u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0xabu) = 0;
    const Word style_first = *reinterpret_cast<const volatile Word*>(style);
    const Word style_second = *reinterpret_cast<const volatile Word*>(style + 4u);
    *reinterpret_cast<volatile Word*>(self + 0x7fu) = style_first;
    const Word style_third = *reinterpret_cast<const volatile Word*>(style + 8u);
    *reinterpret_cast<volatile Word*>(self + 0x83u) = style_second;
    const Word style_fourth = *reinterpret_cast<const volatile Word*>(style + 12u);
    const Word style_fifth = *reinterpret_cast<const volatile Word*>(style + 16u);
    *reinterpret_cast<volatile Word*>(self + 0x87u) = style_third;
    const Word current_third = homes[2];
    *reinterpret_cast<volatile Word*>(self + 0x8bu) = style_fourth;
    const Word context = homes[6];
    *reinterpret_cast<volatile Word*>(self + 0x8fu) = style_fifth;
    const Word font_name = *reinterpret_cast<const volatile Word*>(self + 0x7fu);
    *reinterpret_cast<volatile Word*>(self + 0x57u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x5bu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x5fu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x47u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x67u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x6bu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0xcbu) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x4bu) = current_third;
    *reinterpret_cast<volatile Word*>(self + 0x4fu) = fourth;
    *reinterpret_cast<volatile Word*>(self + 0xbfu) = context;
    auto* manager = resource_manager_00611db0();
    const Word font = reinterpret_cast<Word>(load_layout_font_00612040(manager, nullptr, reinterpret_cast<const char*>(font_name)));
    const Word mode = homes[5];
    *reinterpret_cast<volatile Word*>(self + 0x93u) = font;
    if (mode == 1) {
        manager = resource_manager_00611db0();
        const Word up = reinterpret_cast<Word>(load_bitmap_name_00611f50(manager, nullptr, row_list_up_name_00756468));
        *reinterpret_cast<volatile Word*>(self + 0xc3u) = up;
        manager = resource_manager_00611db0();
        const Word down = reinterpret_cast<Word>(load_bitmap_name_00611f50(manager, nullptr, row_list_down_name_00756480));
        *reinterpret_cast<volatile Word*>(self + 0xc7u) = down;
    }
    if (font) {
        const Word ascent = *reinterpret_cast<const volatile Word*>(font + 0x10u);
        const Word descent = *reinterpret_cast<const volatile Word*>(font + 0x0cu);
        *reinterpret_cast<volatile Word*>(self + 0x53u) = ascent + descent + 1u;
    } else {
        *reinterpret_cast<volatile Word*>(self + 0x53u) = 0;
    }
    const Word numerator = fourth - 2u;
    const Word current_mode = homes[5];
    const auto divisor = *reinterpret_cast<const volatile std::int32_t*>(self + 0x53u);
    const volatile auto rows = static_cast<std::int32_t>(numerator) / divisor;
    const Word final_third = homes[2];
    *reinterpret_cast<volatile Word*>(self + 0x97u) = current_mode;
    *reinterpret_cast<volatile Word*>(self + 0xa3u) = fourth;
    *reinterpret_cast<volatile Word*>(self + 0x9fu) = final_third;
    *reinterpret_cast<volatile Word*>(self + 0x63u) = 0xffffffffu;
    *reinterpret_cast<volatile Word*>(self + 0x9bu) = static_cast<Word>(rows);
    resize_file_list_rows_00604dd0(control, reinterpret_cast<void*>(final_third));
    return control;
}
#pragma runtime_checks("", restore)
// Main 00604CA0..00604DCF keeps the captured text end and live child-list retries.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall dispose_row_list_00604ca0(void* control, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(control);
    const Word font = *reinterpret_cast<const volatile Word*>(self + 0x93u);
    *reinterpret_cast<volatile Word*>(self) = reinterpret_cast<Word>(layout_row_list_table_006f9768);
    if (font) {
        auto* manager = resource_manager_00611db0();
        manager->release_00612950(reinterpret_cast<Resource*>(font));
    }
    const Word up = *reinterpret_cast<const volatile Word*>(self + 0xc3u);
    if (up) {
        auto* manager = resource_manager_00611db0();
        manager->release_00612950(reinterpret_cast<Resource*>(up));
    }
    const Word down = *reinterpret_cast<const volatile Word*>(self + 0xc7u);
    if (down) {
        auto* manager = resource_manager_00611db0();
        manager->release_00612950(reinterpret_cast<Resource*>(down));
    }
    const Word text_count = *reinterpret_cast<const volatile Word*>(self + 0x6fu);
    Word text = *reinterpret_cast<const volatile Word*>(self + 0x7bu);
    const Word text_end = text + text_count * 4u;
    while (text != text_end) {
        const Word allocation = *reinterpret_cast<const volatile Word*>(text);
        if (allocation) mem_free_005cfccc(reinterpret_cast<void*>(allocation));
        text += 4u;
    }
    if (*reinterpret_cast<const volatile std::int32_t*>(self + 0xafu) > 0) {
        do {
            const Word cursor = *reinterpret_cast<const volatile Word*>(self + 0xbbu);
            const Word initial_count = *reinterpret_cast<const volatile Word*>(self + 0xafu);
            const Word initial_end = cursor + initial_count * 4u;
            if (cursor != initial_end) {
                const Word identity = *reinterpret_cast<const volatile Word*>(cursor);
                const Word view = *reinterpret_cast<const volatile Word*>(self + 0xbfu);
                unbind_view_identity_bridge_006137a0(reinterpret_cast<void*>(view),
                    reinterpret_cast<void*>(identity), reinterpret_cast<void*>(identity));
                const Word child = *reinterpret_cast<const volatile Word*>(cursor);
                if (child) {
                    const Word table = *reinterpret_cast<const volatile Word*>(child);
                    const Word method = *reinterpret_cast<const volatile Word*>(table + 4u);
                    using Destroy = void* (__thiscall*)(void*, Word);
                    reinterpret_cast<Destroy>(method)(reinterpret_cast<void*>(child), 1);
                }
                const Word count = *reinterpret_cast<const volatile Word*>(self + 0xafu);
                if (count) {
                    const Word buffer = *reinterpret_cast<const volatile Word*>(self + 0xbbu);
                    Word source = cursor + 4u;
                    const Word end = buffer + count * 4u;
                    if (source != end) {
                        const Word delta = cursor - source;
                        do {
                            const Word value = *reinterpret_cast<const volatile Word*>(source);
                            *reinterpret_cast<volatile Word*>(delta + source) = value;
                            source += 4u;
                        } while (source != end);
                    }
                    *reinterpret_cast<volatile Word*>(self + 0xafu) = count - 1u;
                }
            }
        } while (*reinterpret_cast<const volatile std::int32_t*>(self + 0xafu) > 0);
    }
    const Word children = *reinterpret_cast<const volatile Word*>(self + 0xbbu);
    if (children) {
        mem_free_005cfccc(reinterpret_cast<void*>(children));
        *reinterpret_cast<volatile Word*>(self + 0xbbu) = 0;
        *reinterpret_cast<volatile Word*>(self + 0xafu) = 0;
        *reinterpret_cast<volatile Word*>(self + 0xb3u) = 0;
    }
    const Word strings = *reinterpret_cast<const volatile Word*>(self + 0x7bu);
    if (strings) {
        mem_free_005cfccc(reinterpret_cast<void*>(strings));
        *reinterpret_cast<volatile Word*>(self + 0x7bu) = 0;
        *reinterpret_cast<volatile Word*>(self + 0x6fu) = 0;
        *reinterpret_cast<volatile Word*>(self + 0x73u) = 0;
    }
    dispose_view_resource_base_00615080(control, nullptr);
}
// Main 006072C0..006072E1 reads only the late delete-flag BYTE.
__declspec(noinline) void* __fastcall destroy_row_list_006072c0(void* control, void*, std::uint32_t) {
    const auto* home = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    dispose_row_list_00604ca0(control, nullptr);
    if ((*home & 1u) != 0 && control) mem_free_005cfccc(control);
    return control;
}
#pragma runtime_checks("", restore)

}
