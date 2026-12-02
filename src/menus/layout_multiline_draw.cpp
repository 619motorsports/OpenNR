#include "layout_multiline.h"
#include "bff_draw.h"
#include "bff_metrics.h"
#include "../graphics/main_bitmap.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FD470..005FD5FA.
void __fastcall draw_multiline_text_005fd470(
    void* sprite,
    void*,
    std::uint32_t offset_x,
    std::uint32_t offset_y) {
    // draw_bff_text_005fa340 takes (font, edx, x, y, color, text) at the ABI level
    // even though bff_draw.h declares the last two parameters swapped.
    using DrawBffTextFn = void (__fastcall*)(
        BffResource*, void*, std::int32_t, std::int32_t, std::uint32_t, const std::uint16_t*);

    void* font = field<void*>(sprite, 0x6F);
    if (font == nullptr) {
        return;
    }

    std::uint32_t baseline = field<std::uint32_t>(font, 0xC);
    const std::uint32_t advance =
        field<std::uint32_t>(font, 0x10) + baseline + field<std::uint32_t>(sprite, 0x7B) + 1u;
    auto** rows = field<void**>(sprite, 0x53);
    std::uint32_t row = field<std::uint32_t>(sprite, 0x5F);
    if (static_cast<std::int32_t>(row) > 0) {
        rows += row;
    }
    if (row == field<std::uint32_t>(sprite, 0x63)) {
        return;
    }

    do {
        void* const node = *rows;
        std::uint8_t color[4];
        const float alpha = field<float>(sprite, 0x32);
        for (std::uint32_t channel = 0; channel != 4; ++channel) {
            const auto channel_value = static_cast<std::int32_t>(field<std::uint8_t>(node, 4 + channel));
            color[channel] = static_cast<std::uint8_t>(
                static_cast<std::int32_t>(static_cast<float>(channel_value) * alpha));
        }

        const std::uint32_t mode = field<std::uint32_t>(node, 8);
        std::uint32_t alignment = 0;
        if (mode == 1 || mode == 2) {
            const auto* const text = field<const std::uint16_t*>(node, 0);
            const std::int32_t width =
                text_width_005fa4d0(static_cast<BffResource*>(font), nullptr, text, 0, 0);
            const std::uint32_t left = field<std::uint32_t>(sprite, 8);
            const std::uint32_t right = field<std::uint32_t>(sprite, 0x10);
            if (mode == 2) {
                const std::uint32_t available = right - left + 1u;
                alignment = static_cast<std::uint32_t>(
                    static_cast<std::int32_t>(available) / 2 - width / 2);
            } else {
                alignment = right - left - static_cast<std::uint32_t>(width) + 1u;
            }
        }

        const auto* const origin_x_ptr =
            static_cast<const std::uint32_t*>(layout_draw_origin_005fdb50(sprite, nullptr));
        const auto* const text = field<const std::uint16_t*>(node, 0);
        font = field<void*>(sprite, 0x6F);

        std::uint32_t copied_color = 0;
        reinterpret_cast<BitmapColorView*>(&copied_color)->copy_bitmap_color_00446e70(color);

        const auto* const origin_y_ptr =
            static_cast<const std::uint32_t*>(layout_draw_origin_005fdb50(sprite, nullptr));
        const std::uint32_t y = origin_y_ptr[1] + offset_y + baseline;
        const std::uint32_t x = origin_x_ptr[0] + offset_x + alignment;

        reinterpret_cast<DrawBffTextFn>(draw_bff_text_005fa340)(
            static_cast<BffResource*>(font),
            nullptr,
            static_cast<std::int32_t>(x),
            static_cast<std::int32_t>(y),
            copied_color,
            text);

        baseline += advance;
        ++rows;
        ++row;
    } while (row != field<std::uint32_t>(sprite, 0x63));
}
}
