#include "layout_layered_methods.h"
#include "bff_draw.h"
#include "../graphics/main_bitmap.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00616D20..00616DCA draws each enabled text layer at its offset position.
__declspec(noinline) void __fastcall draw_layered_text_00616d20(
    void* sprite, void*, std::uint32_t offset_x, std::uint32_t offset_y) {
    using DrawBffTextFn = void(__fastcall*)(
        void*, void*, std::int32_t, std::int32_t, std::uint32_t, const std::uint16_t*);
    std::uint32_t index = 0;
    if (field<std::int32_t>(sprite, 0x47) <= 0) return;
    do {
        const auto flags = field<std::uintptr_t>(sprite, 0x4B);
        if (field<std::uint8_t>(reinterpret_cast<void*>(flags), index)) {
            const auto fonts = field<std::uintptr_t>(sprite, 0x5F);
            void* font = field<void*>(reinterpret_cast<void*>(fonts), index * 4u);
            if (font) {
                void* origin = layout_draw_origin_005fdb50(sprite, nullptr);
                const auto* text = field<const std::uint16_t*>(sprite, 0x7B);
                const auto* color_ptr = reinterpret_cast<const void*>(
                    field<std::uintptr_t>(sprite, 0x63) + index * 4u);
                std::uint32_t color = 0;
                reinterpret_cast<BitmapColorView*>(&color)->copy_bitmap_color_00446e70(color_ptr);
                const auto top = layout_font_top_006029c0(font, nullptr);
                const auto ys = field<std::uintptr_t>(sprite, 0x53);
                const auto layer_y = field<std::uint32_t>(reinterpret_cast<void*>(ys), index * 4u);
                const auto origin_y = field<std::uint32_t>(origin, 4);
                const auto local_y = field<std::uint32_t>(sprite, 0x3A);
                const auto y = offset_y + top + layer_y + origin_y + local_y;
                const auto xs = field<std::uintptr_t>(sprite, 0x4F);
                const auto local_x = field<std::uint32_t>(sprite, 0x36);
                const auto layer_x = field<std::uint32_t>(reinterpret_cast<void*>(xs), index * 4u);
                const auto origin_x = field<std::uint32_t>(origin, 0);
                const auto x = offset_x + layer_x + origin_x + local_x;
                reinterpret_cast<DrawBffTextFn>(draw_bff_text_005fa340)(
                    font, nullptr, static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), color, text);
            }
        }
        const auto count = field<std::int32_t>(sprite, 0x47);
        ++index;
        if (static_cast<std::int32_t>(index) >= count) return;
    } while (true);
}
}
