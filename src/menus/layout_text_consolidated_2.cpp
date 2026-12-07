#include "../platform/ptr32.h"
#include "layout_text_methods.h"
#include "layout_text_control_internal.h"
#include "bff_draw.h"
#include "bff_metrics.h"
#include "core/crt_curve_math.h"
#include "core/crt_heap_startup.h"
#include "graphics/main_bitmap.h"
#include "view_manager_pump.h"
#include "view_registry_renderer.h"

// === src/menus/layout_text_strings.cpp ===
namespace nr2003::menus {
// NR2003.exe 005FA9D0..005FA9E5.
__declspec(noinline) std::uint32_t __cdecl layout_text_length_005fa9d0(const std::uint16_t* text) {
    struct Capture { const volatile std::uint16_t* cursor; std::uint32_t count; }; volatile Capture saved;
    saved.cursor = text;
    saved.count = 0;
    while (*saved.cursor) { saved.cursor += 1; ++saved.count; }
    return saved.count;
}

// NR2003.exe 005FA9F0..005FAA17.
__declspec(noinline) std::uint16_t* __cdecl copy_layout_text_005fa9f0(std::uint16_t* output, const std::uint16_t* input) {
    struct Capture { std::uint16_t* output; std::uint16_t value; std::uint32_t delta; }; volatile Capture saved;
    saved.output = output;
    saved.value = *reinterpret_cast<const volatile std::uint16_t*>(input);
    if (saved.value) {
        saved.delta = nr::platform::ptr_to_u32(input) - nr::platform::ptr_to_u32(saved.output);
        do {
            *reinterpret_cast<volatile std::uint16_t*>(saved.output) = saved.value;
            saved.value = *reinterpret_cast<const volatile std::uint16_t*>(saved.delta + nr::platform::ptr_to_u32(saved.output) + 2u);
            saved.output += 1;
        } while (saved.value);
    }
    *reinterpret_cast<volatile std::uint16_t*>(saved.output) = 0;
    return saved.output;
}

// NR2003.exe 005FAA90..005FAADF.
__declspec(noinline) std::uint32_t __cdecl equal_layout_text_005faa90(const std::uint16_t* left, const std::uint16_t* right) {
    if (left == right) return 1;
    if (!left || !right) return 0;
    const auto length = layout_text_length_005fa9d0(left);
    if (length != layout_text_length_005fa9d0(right)) return 0;
    const auto* first_byte = reinterpret_cast<const std::uint8_t*>(left);
    const auto* second_byte = reinterpret_cast<const std::uint8_t*>(right);
    const std::uint32_t bytes = length * 2u;
    for (std::uint32_t i = 0; i < bytes; ++i) {
        if (first_byte[i] != second_byte[i]) return 0;
    }
    return 1;
}
}

// === src/menus/layout_text_control_sprite.cpp ===
namespace nr2003::menus {
using core::crt_ceil_006c510e;
using core::crt_stack_probe_006c5af0;
using pump_detail::field;

extern "C" std::int64_t __cdecl ftol_006c5018();
std::uint32_t __fastcall set_layout_draw_rectangle_top_006029d0(void*, void*, std::uint32_t);
void __cdecl draw_registry_renderer_line_005d4280(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t, const void*);

// Main 00755E78: initialized writable DWORD; draw consumes only its low word.
std::uint32_t layout_text_mask_00755e78 = 0x2a;

// Main [006C5A98,006C5AC2). Forward UCS-2 append, including the source NUL.
std::uint16_t* __cdecl append_layout_wide_006c5a98(std::uint16_t* destination,
                                                  const std::uint16_t* suffix) {
    volatile std::uint16_t* end = destination;
    const volatile std::uint16_t* source = suffix;
    while (*end != 0) ++end;
    std::uint16_t unit;
    do {
        unit = *source++;
        *end++ = unit;
    } while (unit != 0);
    return destination;
}

// Main [005FFC00,005FFC6E), child +90. Capture width before virtual resize;
// reload alignment and the position vptr afterwards.
__declspec(noinline) void __fastcall reflow_layout_text_control_sprite_005ffc00(void* sprite, void*) {
    auto* font = field<void*>(sprite, 0x4F);
    const auto width = field<std::int32_t>(sprite, 0x70);
    const auto height = field<std::uint32_t>(font, 0x10) + field<std::uint32_t>(font, 0x0C) + 1u;
    reinterpret_cast<void(__thiscall*)(void*, std::int32_t, std::uint32_t)>(
        field<void**>(sprite, 0)[0x24 / 4])(sprite, width, height);
    using MoveFn = void(__thiscall*)(void*, std::int32_t, std::int32_t);
    const auto mode = field<std::uint32_t>(sprite, 0x5F);
    if (mode == 0) {
        reinterpret_cast<MoveFn>(field<void**>(sprite, 0)[0x1C / 4])(
            sprite, field<std::int32_t>(sprite, 0x57), field<std::int32_t>(sprite, 0x5B));
    } else if (mode == 1) {
        reinterpret_cast<MoveFn>(field<void**>(sprite, 0)[0x1C / 4])(
            sprite, field<std::int32_t>(sprite, 0x57) - width, field<std::int32_t>(sprite, 0x5B));
    } else if (mode == 2) {
        const auto half = width / 2;
        reinterpret_cast<MoveFn>(field<void**>(sprite, 0)[0x1C / 4])(
            sprite, field<std::int32_t>(sprite, 0x57) - half, field<std::int32_t>(sprite, 0x5B));
    }
}

// Main [005FFC90,005FFCEF). Trim the aliased byte buffer, not the wide suffix.
__declspec(noinline) void __fastcall trim_layout_text_sprite_005ffc90(void* sprite, void*) {
    const auto max_width = field<std::int32_t>(sprite, 0x70);
    if (max_width == 0) return;
    auto* text = field<char*>(sprite, 0x7C);
    std::size_t length = 0;
    while (text[length] != '\0') ++length;
    auto* font = field<BffResource*>(sprite, 0x4F);
    auto width = byte_text_width_005fa7b0(font, nullptr, text, 0, 0);
    if (width <= max_width) return;
    std::size_t index = length - 1;
    do {
        width -= byte_advance_005fa4c0(font, nullptr, static_cast<std::int8_t>(text[index]));
        text[index] = '\0';
        if (index == 0) break;
        --index;
    } while (width > max_width);
}

// Main [005FFCF0,00600015), child +54.
__declspec(noinline) void __fastcall draw_layout_text_control_sprite_005ffcf0(
    void* sprite, void*, std::int32_t draw_x, std::int32_t draw_y) {
    std::uint16_t wide_buf[4096];
    const auto* text = field<const char*>(sprite, 0x7C);
    if (field<std::uint8_t>(sprite, 0x84) == 0) {
        widen_font_bytes_005faa60(wide_buf, reinterpret_cast<const std::uint8_t*>(text));
        append_layout_wide_006c5a98(wide_buf, field<const std::uint16_t*>(sprite, 0x80));
    } else {
        const auto mask_unit = static_cast<std::uint16_t>(layout_text_mask_00755e78);
        std::size_t i = 0;
        while (text[i] != '\0' && i < 4095) {
            wide_buf[i] = mask_unit;
            ++i;
        }
        wide_buf[i] = 0;
    }

    const float scale_x = field<float>(get_view_manager_0060ebc0(), 0x16);
    const float scale_y = field<float>(get_view_manager_0060ebc0(), 0x1A);

    const auto src_left = field<std::int32_t>(sprite, 0x08);
    const auto src_top = field<std::int32_t>(sprite, 0x0C);
    const auto src_right = field<std::int32_t>(sprite, 0x10);
    const auto src_bottom = field<std::int32_t>(sprite, 0x14);
    std::int32_t rect[4];
    rect[0] = draw_x + src_left + field<std::int32_t>(sprite, 0x36);
    rect[1] = src_top;
    rect[2] = rect[0] + (src_right - src_left);
    rect[3] = src_bottom;
    set_layout_draw_rectangle_top_006029d0(
        rect, nullptr, static_cast<std::uint32_t>(field<std::int32_t>(sprite, 0x3A) + draw_y + src_top));

    const auto vp_w = rect[2] - rect[0] + 1;
    const auto vp_h = rect[3] - rect[1] + 1;
    const auto scaled_h = static_cast<std::int32_t>(crt_ceil_006c510e(static_cast<double>(vp_h) * static_cast<double>(scale_y)));
    const auto scaled_w = static_cast<std::int32_t>(crt_ceil_006c510e(static_cast<double>(vp_w) * static_cast<double>(scale_x)));
    const auto scaled_y = static_cast<std::int32_t>(static_cast<double>(rect[1]) * static_cast<double>(scale_y));
    const auto scaled_x = static_cast<std::int32_t>(static_cast<double>(rect[0]) * static_cast<double>(scale_x));
    set_registry_renderer_viewport_005d4380(scaled_x, scaled_y, scaled_w, scaled_h);

    std::int32_t align_offset = 0;
    const auto align_mode = field<std::uint32_t>(sprite, 0x5F);
    if (align_mode == 1) {
        auto* font = field<BffResource*>(sprite, 0x4F);
        const auto suffix_w = text_width_005fa4d0(font, nullptr, field<const std::uint16_t*>(sprite, 0x80), 0, 0);
        const auto text_w = byte_text_width_005fa7b0(font, nullptr, text, 0, 0);
        align_offset = field<std::int32_t>(sprite, 0x70) - suffix_w - text_w;
    } else if (align_mode == 2) {
        auto* font = field<BffResource*>(sprite, 0x4F);
        const auto suffix_w = text_width_005fa4d0(font, nullptr, field<const std::uint16_t*>(sprite, 0x80), 0, 0);
        const auto text_w = byte_text_width_005fa7b0(font, nullptr, text, 0, 0);
        align_offset = (field<std::int32_t>(sprite, 0x70) - suffix_w - text_w) / 2;
    }
    field<std::int32_t>(sprite, 0x85) = align_offset;

    if (field<std::uint8_t>(sprite, 0x6B) != 0) {
        const auto cursor_x = field<std::int32_t>(sprite, 0x74);
        if (field<std::int32_t>(sprite, 0x85) + cursor_x < 0) {
            field<std::int32_t>(sprite, 0x85) = -cursor_x;
        }
        const auto max_w = field<std::int32_t>(sprite, 0x70);
        if (field<std::int32_t>(sprite, 0x85) + cursor_x >= max_w) {
            field<std::int32_t>(sprite, 0x85) = max_w - cursor_x - 1;
        }
    }

    auto* color_ptr = static_cast<std::uint8_t*>(sprite) + 0x78;
    auto* first_origin = layout_draw_origin_005fdb50(sprite, nullptr);
    const auto scroll_x = field<std::int32_t>(sprite, 0x85);
    auto* font = field<BffResource*>(sprite, 0x4F);
    const auto local_x = field<std::int32_t>(sprite, 0x36);
    std::uint32_t packed_color = 0;
    reinterpret_cast<BitmapColorView*>(&packed_color)->copy_bitmap_color_00446e70(color_ptr);
    auto* second_origin = layout_draw_origin_005fdb50(sprite, nullptr);
    const auto font_top = static_cast<std::int32_t>(layout_font_top_006029c0(field<void*>(sprite, 0x4F), nullptr));
    const auto text_y = field<std::int32_t>(second_origin, 4) + font_top + field<std::int32_t>(sprite, 0x3A) + draw_y;
    const auto text_x = local_x + scroll_x + draw_x + field<std::int32_t>(first_origin, 0);
    using DrawBffTextFn = void(__fastcall*)(BffResource*, void*, std::int32_t, std::int32_t, std::uint32_t, const std::uint16_t*);
    reinterpret_cast<DrawBffTextFn>(&draw_bff_text_005fa340)(font, nullptr, text_x, text_y, packed_color, wide_buf);

    if (field<std::uint8_t>(sprite, 0x6B) != 0 && field<std::uint8_t>(sprite, 0x89) != 0) {
        const auto caret_x_raw = field<std::int32_t>(sprite, 0x74) + scroll_x + local_x + draw_x + field<std::int32_t>(sprite, 0x08);
        const auto caret_x = static_cast<std::int32_t>(crt_ceil_006c510e(static_cast<double>(caret_x_raw) * static_cast<double>(scale_x)));
        const auto caret_y_top_raw = field<std::int32_t>(sprite, 0x0C) + field<std::int32_t>(sprite, 0x3A) + draw_y;
        const auto caret_y_bot_raw = field<std::int32_t>(font, 0x10) + field<std::int32_t>(font, 0x0C) + caret_y_top_raw;
        const auto caret_y_bot = static_cast<std::int32_t>(crt_ceil_006c510e(static_cast<double>(caret_y_bot_raw) * static_cast<double>(scale_y)));
        const auto caret_y_top = static_cast<std::int32_t>(static_cast<double>(caret_y_top_raw) * static_cast<double>(scale_y));
        draw_registry_renderer_line_005d4280(caret_x, caret_y_top, caret_x, caret_y_bot, color_ptr);
    }
}

// Main [00600020,006000A0). Negative cursor skips measurement; zero stores
// zero. The 512-byte mask scratch receives at most 511 literal bytes and no
// terminator in stock (distinct from the writable UCS-2 mask in draw).
__declspec(noinline) void __fastcall set_layout_text_sprite_cursor_00600020(
    void* sprite, void*, std::int32_t cursor) {
    char mask_buf[512];
    field<std::int32_t>(sprite, 0x74) = cursor;
    if (cursor >= 0) {
        const char* measure_text = field<const char*>(sprite, 0x7C);
        if (field<std::uint8_t>(sprite, 0x84) != 0) {
            std::size_t i = 0;
            while (measure_text[i] != '\0' && i < 511) {
                mask_buf[i] = '*';
                ++i;
            }
            measure_text = mask_buf;
        }
        std::int32_t px = 0;
        if (cursor != 0) {
            px = byte_text_width_005fa7b0(field<BffResource*>(sprite, 0x4F), nullptr, measure_text, cursor, 0);
        }
        if (px != 0) --px;
        field<std::int32_t>(sprite, 0x74) = px;
    }
    reinterpret_cast<void(__thiscall*)(void*)>(field<void**>(sprite, 0)[2])(sprite);
}

// Main [006000A0,006000DA). Second home is untouched; hit-test unmasked
// bytes, then run the cursor update and an additional +08 invalidation.
__declspec(noinline) std::int32_t __fastcall hit_layout_text_sprite_006000a0(
    void* sprite, void*, std::int32_t x, std::int32_t) {
    const auto local_x = x - field<std::int32_t>(sprite, 0x85) - field<std::int32_t>(sprite, 0x08);
    const auto pos = byte_text_position_005fa760(
        field<BffResource*>(sprite, 0x4F), nullptr, field<const char*>(sprite, 0x7C), local_x);
    set_layout_text_sprite_cursor_00600020(sprite, nullptr, pos);
    reinterpret_cast<void(__thiscall*)(void*)>(field<void**>(sprite, 0)[2])(sprite);
    return pos;
}

// Main [00602B70,00602B7A), child +78. No comparison or invalidation.
std::uint32_t __fastcall set_layout_text_control_sprite_color_00602b70(
    void* child, void*, std::uint32_t color) {
    field<std::uint32_t>(child, 0x78) = color;
    return color;
}
} // namespace nr2003::menus
