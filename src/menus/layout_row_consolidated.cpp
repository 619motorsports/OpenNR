#include "../platform/ptr32.h"
#include "layout_row_list_construction.h"
#include "application_profile.h"
#include <intrin.h>
#include "layout_row_drawing.h"
#include "view_registry_renderer.h"
#include "view_manager.h"
#include "bff_draw.h"
#include "layout_text_methods.h"
#include "layout_tiled_button.h"
#include "core/task_clock_math.h"
#include "core/crt_curve_math.h"

// === src/menus/layout_row_list_construction.cpp ===
namespace nr2003::menus {
char row_list_up_name_00756468[22] = "widgets\\sm_arrow_up_n";
char row_list_down_name_00756480[22] = "widgets\\sm_arrow_dn_n";
// Main 00604B10..00604C92 keeps style reads interleaved with public stores.
#pragma runtime_checks("", off)
__declspec(noinline) void* __fastcall initialize_row_list_00604b10(void* control, void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t, const std::uint32_t*, std::uint32_t, void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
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
    *reinterpret_cast<volatile Word*>(self) = nr::platform::ptr_to_u32(layout_row_list_table_006f9768);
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
    const Word font = nr::platform::ptr_to_u32(load_layout_font_00612040(manager, nullptr, reinterpret_cast<const char*>(font_name)));
    const Word mode = homes[5];
    *reinterpret_cast<volatile Word*>(self + 0x93u) = font;
    if (mode == 1) {
        manager = resource_manager_00611db0();
        const Word up = nr::platform::ptr_to_u32(load_bitmap_name_00611f50(manager, nullptr, row_list_up_name_00756468));
        *reinterpret_cast<volatile Word*>(self + 0xc3u) = up;
        manager = resource_manager_00611db0();
        const Word down = nr::platform::ptr_to_u32(load_bitmap_name_00611f50(manager, nullptr, row_list_down_name_00756480));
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
    const Word self = nr::platform::ptr_to_u32(control);
    const Word font = *reinterpret_cast<const volatile Word*>(self + 0x93u);
    *reinterpret_cast<volatile Word*>(self) = nr::platform::ptr_to_u32(layout_row_list_table_006f9768);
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
#pragma runtime_checks("", restore)

// === src/menus/layout_row_drawing.cpp ===
namespace nr2003::menus {
// Main 006050D0..00605506 draws the row list background, visible rows, selection highlight, and scroll arrows.
std::uint32_t __fastcall draw_row_list_006050d0(
    void* list, void*, std::uint32_t origin_x, std::uint32_t origin_y) {
    using pump_detail::field;
    using DrawBffTextFn = void(__fastcall*)(
        void*, void*, std::int32_t, std::int32_t, std::uint32_t, const std::uint16_t*);

    std::uint32_t vp_x = 0, vp_y = 0, vp_w = 0, vp_h = 0;
    get_row_renderer_viewport_005d43a0(&vp_x, &vp_y, &vp_w, &vp_h);

    const float scale_x = field<float>(get_view_manager_0060ebc0(), 0x16);
    const float scale_y = field<float>(get_view_manager_0060ebc0(), 0x1A);

    const std::uint32_t clip_x = vp_x;
    const std::uint32_t clip_y = vp_y;
    const std::uint32_t clip_h = vp_h;
    std::int32_t clip_w = static_cast<std::int32_t>(vp_w) -
        static_cast<std::int32_t>(static_cast<double>(scale_x) * static_cast<double>(row_scrollbar_width_006f97d8));

    const auto mode = field<std::uint32_t>(list, 0x97);
    if (mode == 1 && field<std::int32_t>(list, 0x6F) == 0) {
        return 0;
    }

    std::int32_t width_px = field<std::int32_t>(list, 0x10) - field<std::int32_t>(list, 0x8) + 1;
    if (mode == 1 && field<std::int32_t>(list, 0x6F) <= field<std::int32_t>(list, 0x63)) {
        width_px -= 14;
        clip_w += static_cast<std::int32_t>(
            static_cast<double>(scale_x) * static_cast<double>(row_scrollbar_width_006f97d8));
    }

    const auto bg_w = static_cast<std::int32_t>(core::crt_ceil_006c510e(
        static_cast<double>(width_px) * static_cast<double>(scale_x)));
    const auto bg_x = static_cast<std::int32_t>(
        static_cast<double>(field<std::int32_t>(list, 0x8) + static_cast<std::int32_t>(origin_x)) *
        static_cast<double>(scale_x));
    fill_registry_renderer_005d4180(
        bg_x, static_cast<std::int32_t>(vp_y), bg_w, static_cast<std::int32_t>(vp_h),
        static_cast<std::uint8_t*>(list) + 0x8F);

    const std::int32_t text_x_base = field<std::int32_t>(list, 0x8) + 4;
    const std::int32_t right_limit = field<std::int32_t>(list, 0x10) - 0x11;
    std::int32_t row_y = field<std::int32_t>(list, 0xC) + 1;
    const std::int32_t total_rows = field<std::int32_t>(list, 0x6F);
    if (total_rows <= 0) return 0;

    auto** row_ptr = field<const std::uint16_t**>(list, 0x7B);
    auto** const row_end = row_ptr + total_rows;
    std::int32_t row_index = 0;
    while (row_ptr != row_end && *row_ptr != nullptr && row_index < field<std::int32_t>(list, 0x5F)) {
        ++row_ptr;
        ++row_index;
    }

    const std::int32_t max_row = field<std::int32_t>(list, 0x63) + field<std::int32_t>(list, 0x5F);
    set_registry_renderer_viewport_005d4380(
        static_cast<std::int32_t>(clip_x), static_cast<std::int32_t>(clip_y),
        clip_w, static_cast<std::int32_t>(clip_h));
    if (row_ptr == row_end) return 0;

    while (row_ptr != row_end && *row_ptr != nullptr && row_index < max_row) {
        const auto sx = static_cast<std::int32_t>(origin_x);
        const auto sy = static_cast<std::int32_t>(origin_y);
        const std::int32_t text_x = text_x_base + sx;
        void* font = field<void*>(list, 0x93);
        std::uint32_t color = 0;

        if (row_index == field<std::int32_t>(list, 0x5B)) {
            const std::int32_t hl_left = text_x - 2;
            const std::int32_t hl_right = right_limit + sx + 1;
            std::int32_t y0 = static_cast<std::int32_t>(
                static_cast<double>(row_y + sy) * static_cast<double>(scale_y));
            std::int32_t y1 = static_cast<std::int32_t>(
                static_cast<double>(row_y + field<std::int32_t>(list, 0x53) + sy) * static_cast<double>(scale_y));
            bool draw_hl = true;
            if (y0 < static_cast<std::int32_t>(clip_y)) {
                if (y1 < static_cast<std::int32_t>(clip_y)) {
                    draw_hl = false;
                } else {
                    y0 = static_cast<std::int32_t>(clip_y);
                }
            }
            if (draw_hl) {
                if (y1 < static_cast<std::int32_t>(clip_y)) {
                    y1 = static_cast<std::int32_t>(clip_y);
                }
                const std::int32_t hl_h = y1 - y0 + 1;
                const auto hl_w = static_cast<std::int32_t>(core::crt_ceil_006c510e(
                    static_cast<double>(hl_right - hl_left + 1) * static_cast<double>(scale_x)));
                const auto hl_x = static_cast<std::int32_t>(
                    static_cast<double>(hl_left) * static_cast<double>(scale_x));
                fill_registry_renderer_005d4180(hl_x, y0, hl_w, hl_h, static_cast<std::uint8_t*>(list) + 0x8B);
            }
            parse_layout_color_005fa970(&color, field<const char*>(list, 0x87));
        } else {
            parse_layout_color_005fa970(&color, field<const char*>(list, 0x83));
        }

        const auto top = static_cast<std::int32_t>(layout_font_top_006029c0(font, nullptr));
        reinterpret_cast<DrawBffTextFn>(draw_bff_text_005fa340)(
            font, nullptr, text_x, top + row_y + sy, color, *row_ptr);

        if (field<std::uint32_t>(list, 0x97) == 1) {
            void* up_res = field<void*>(list, 0xC3);
            void* down_res = field<void*>(list, 0xC7);
            if (up_res && down_res) {
                const std::int32_t first_row = field<std::int32_t>(list, 0x5F);
                if (row_index == first_row && first_row != 0) {
                    set_registry_renderer_viewport_005d4380(
                        static_cast<std::int32_t>(vp_x), static_cast<std::int32_t>(vp_y),
                        static_cast<std::int32_t>(vp_w), static_cast<std::int32_t>(vp_h));
                    void* bmp = field<void*>(up_res, 0xC);
                    const auto bw = static_cast<std::int32_t>(bitmap_width_0061a8c0(bmp));
                    const auto ax = static_cast<std::uint32_t>(field<std::int32_t>(list, 0x10) + sx - bw + 1);
                    const auto ay = static_cast<std::uint32_t>(field<std::int32_t>(list, 0xC) + sy);
                    draw_scaled_tiled_bitmap_0061a920(ax, ay, bmp, 0, 0, 0, 0, 0);
                    set_registry_renderer_viewport_005d4380(
                        static_cast<std::int32_t>(clip_x), static_cast<std::int32_t>(clip_y),
                        clip_w, static_cast<std::int32_t>(clip_h));
                }
                if (row_index == max_row - 1 && max_row != field<std::int32_t>(list, 0x6F)) {
                    set_registry_renderer_viewport_005d4380(
                        static_cast<std::int32_t>(vp_x), static_cast<std::int32_t>(vp_y),
                        static_cast<std::int32_t>(vp_w), static_cast<std::int32_t>(vp_h));
                    void* bmp = field<void*>(down_res, 0xC);
                    const auto bw = static_cast<std::int32_t>(bitmap_width_0061a8c0(bmp));
                    const auto ax = static_cast<std::uint32_t>(field<std::int32_t>(list, 0x10) + sx - bw + 1);
                    const auto ay = static_cast<std::uint32_t>(row_y + sy);
                    draw_scaled_tiled_bitmap_0061a920(ax, ay, bmp, 0, 0, 0, 0, 0);
                    set_registry_renderer_viewport_005d4380(
                        static_cast<std::int32_t>(clip_x), static_cast<std::int32_t>(clip_y),
                        clip_w, static_cast<std::int32_t>(clip_h));
                }
            }
        }

        row_y += field<std::int32_t>(list, 0x53);
        ++row_index;
        ++row_ptr;
    }
    return 0;
}

// Main 005D43A0 queries the renderer viewport through vtable slot +0x54.
std::uint32_t __cdecl get_row_renderer_viewport_005d43a0(
    std::uint32_t* x, std::uint32_t* y, std::uint32_t* w, std::uint32_t* h) {
    void* renderer = renderer_00f5e874;
    auto* table = pump_detail::field<const volatile std::uintptr_t*>(renderer, 0);
    return reinterpret_cast<std::uint32_t(__thiscall*)(
        void*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*)>(
        table[0x54 / 4])(renderer, x, y, w, h);
}
}
