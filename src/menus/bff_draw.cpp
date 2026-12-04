#include "bff_draw.h"
#include "view_manager.h"
#include "graphics/main_bitmap.h"

namespace nr2003::menus {

namespace {

using DrawGlyphBitmapFn = void(__thiscall*)(void*, std::uint32_t, float, float, std::uint32_t,
    float, float, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

inline void* bff_bitmap(BffResource* resource) {
    return *reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(resource) + 0x30);
}

inline DrawGlyphBitmapFn bff_bitmap_draw_fn(void* bitmap) {
    auto* vtable = *reinterpret_cast<const std::uintptr_t* const*>(bitmap);
    return reinterpret_cast<DrawGlyphBitmapFn>(vtable[2]);
}

} // namespace

// NR2003.exe 005FA2B0..005FA335.
void __fastcall draw_bff_glyph_005fa2b0(BffResource* resource, void*,
    std::int32_t x, std::int32_t y, std::uint32_t color, std::uint32_t character) {
    const float fx = static_cast<float>(x);
    const float fy = static_cast<float>(y);
    const float scale_x = get_view_manager_0060ebc0()->scale_x;
    const float scale_y = get_view_manager_0060ebc0()->scale_y;
    void* bitmap = bff_bitmap(resource);
    DrawGlyphBitmapFn draw = bff_bitmap_draw_fn(bitmap);

    std::uint32_t copied_color = 0;
    reinterpret_cast<BitmapColorView*>(&copied_color)->copy_bitmap_color_00446e70(&color);
    const float scaled_y = scale_y * fy;
    const float scaled_x = scale_x * fx;
    const std::uint32_t glyph_index = bff_glyph_index_005fa180(resource, nullptr, character);
    draw(bff_bitmap(resource), glyph_index, scaled_x, scaled_y, copied_color,
        scale_x, scale_y, 0u, 0u, 0u, 0u, 0u);
}

// NR2003.exe 005FA340..005FA490.
// Note: The 3rd stack slot holds the 32-bit color value and the 4th holds the UTF-16 text pointer
// (matching the existing header signature and native callers).
void __fastcall draw_bff_text_005fa340(BffResource* resource, void*,
    std::int32_t x, std::int32_t y, const std::uint16_t* color_slot, std::uint32_t text_slot) {
    const auto* text = reinterpret_cast<const std::uint16_t*>(static_cast<std::uintptr_t>(text_slot));
    float pen_x = 0.0f;
    const std::uint16_t* prev = nullptr;
    const float scale_x = get_view_manager_0060ebc0()->scale_x;
    const float scale_y = get_view_manager_0060ebc0()->scale_y;
    if (!text) return;

    const std::uint16_t* cursor = text;
    while (*cursor != 0) {
        const std::uint16_t ch = *cursor;
        BffGlyph current_glyph{};
        copy_bff_glyph_005fa1a0(resource, nullptr, &current_glyph, ch);

        double pen_x_acc = pen_x;
        if (prev != nullptr && current_glyph.pair_count != 0) {
            BffGlyph prev_glyph{};
            copy_bff_glyph_005fa1a0(resource, nullptr, &prev_glyph, *prev);
            const std::uint32_t pair_count = prev_glyph.pair_count;
            if (pair_count > 0) {
                const auto* pair = static_cast<const std::uint8_t*>(prev_glyph.pairs);
                for (std::uint32_t i = 0; i < pair_count; ++i) {
                    if (*reinterpret_cast<const std::uint16_t*>(pair) == ch) {
                        pen_x_acc += *reinterpret_cast<const float*>(pair + 2);
                    }
                    pair += 6;
                }
                pen_x = static_cast<float>(pen_x_acc);
            }
        }
        if (cursor != text) {
            pen_x_acc += current_glyph.metric_02;
            pen_x = static_cast<float>(pen_x_acc);
        }

        const float draw_x = static_cast<float>(static_cast<double>(x) + pen_x_acc);
        const float draw_y = static_cast<float>(y);
        void* bitmap = bff_bitmap(resource);
        DrawGlyphBitmapFn draw = bff_bitmap_draw_fn(bitmap);

        std::uint32_t copied_color = 0;
        reinterpret_cast<BitmapColorView*>(&copied_color)->copy_bitmap_color_00446e70(&color_slot);
        const float scaled_y = draw_y * scale_y;
        const float scaled_x = draw_x * scale_x;
        const std::uint32_t glyph_index = bff_glyph_index_005fa180(resource, nullptr, *cursor);
        draw(bff_bitmap(resource), glyph_index, scaled_x, scaled_y, copied_color,
            scale_x, scale_y, 0u, 0u, 0u, 0u, 0u);

        pen_x = static_cast<float>(static_cast<double>(current_glyph.metric_06) + static_cast<double>(pen_x));
        prev = cursor;
        ++cursor;
    }
}

} // namespace nr2003::menus
