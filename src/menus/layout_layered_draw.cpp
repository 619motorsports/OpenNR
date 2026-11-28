#include "layout_layered_methods.h"
#include "bff_draw.h"
#include "../graphics/main_bitmap.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 00616D20..00616DCA retains pending text and color across the font call.
__declspec(noinline) void __fastcall draw_layered_text_00616d20(void* sprite, void*, std::uint32_t, std::uint32_t) {
    struct Capture { void* sprite; void* font; void* origin; const std::uint16_t* text; std::uintptr_t color; std::uint32_t top, x, y; }; volatile Capture saved;
    saved.sprite = sprite;
    std::uint32_t index = 0;
    if (field<std::int32_t>(saved.sprite, 0x47) <= 0) return;
    do {
        const auto flags = field<std::uintptr_t>(saved.sprite, 0x4B);
        if (field<std::uint8_t>(reinterpret_cast<void*>(flags), index)) {
            const auto fonts = field<std::uintptr_t>(saved.sprite, 0x5F);
            if (field<void*>(reinterpret_cast<void*>(fonts), index * 4u)) {
                saved.font = field<void*>(reinterpret_cast<void*>(fonts), index * 4u);
                saved.origin = layout_draw_origin_005fdb50(saved.sprite, nullptr);
                saved.text = field<const std::uint16_t*>(saved.sprite, 0x7B);
                saved.color = field<std::uintptr_t>(saved.sprite, 0x63) + index * 4u;
                __asm {
                    push saved.text
                    push saved.text
                    mov ecx, esp
                    push saved.color
                    call BitmapColorView::copy_bitmap_color_00446e70
                    mov ecx, saved.font
                    call layout_font_top_006029c0
                    mov saved.top, eax
                }
                const auto ys = field<std::uintptr_t>(saved.sprite, 0x53);
                const auto layer_y = field<std::uint32_t>(reinterpret_cast<void*>(ys), index * 4u);
                const auto origin_y = field<std::uint32_t>(saved.origin, 4);
                const auto local_y = field<std::uint32_t>(saved.sprite, 0x3A);
                __asm {
                    mov eax, [ebp+0Ch]
                    mov saved.y, eax
                }
                saved.y += saved.top + layer_y + origin_y + local_y;
                const auto xs = field<std::uintptr_t>(saved.sprite, 0x4F);
                const auto local_x = field<std::uint32_t>(saved.sprite, 0x36);
                __asm { push saved.y }
                const auto layer_x = field<std::uint32_t>(reinterpret_cast<void*>(xs), index * 4u);
                const auto origin_x = field<std::uint32_t>(saved.origin, 0);
                __asm {
                    mov eax, [ebp+8]
                    mov saved.x, eax
                }
                saved.x += layer_x + origin_x + local_x;
                __asm {
                    push saved.x
                    mov ecx, saved.font
                    call draw_bff_text_005fa340
                }
            }
        }
        const auto count = field<std::int32_t>(saved.sprite, 0x47);
        ++index;
        if (static_cast<std::int32_t>(index) >= count) return;
    } while (true);
}
}
