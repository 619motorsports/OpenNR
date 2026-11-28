#include "layout_multiline.h"
#include "bff_draw.h"
#include "bff_metrics.h"
#include "../graphics/main_bitmap.h"
#include "../core/task_clock_math.h"

namespace nr2003::menus {
using pump_detail::field;
using core::_ftol;

// NR2003.exe 005FD470..005FD5FA.
__declspec(noinline) void __fastcall draw_multiline_text_005fd470(void* sprite, void*, std::uint32_t, std::uint32_t) {
    struct Scratch {
        std::uint8_t color[4];
        std::uint32_t rows, baseline, row, converted, advance;
    } scratch;
    static_assert(sizeof(Scratch) == 24);
    static_assert(offsetof(Scratch, converted) == 16);
    struct Capture { void* sprite; void* font; void* node; std::uint32_t alignment, x, y; } volatile saved;
    saved.sprite = sprite;
    saved.font = field<void*>(saved.sprite, 0x6F);
    if (!saved.font) return;
    scratch.baseline = field<std::uint32_t>(saved.font, 0xC);
    scratch.advance = field<std::uint32_t>(saved.font, 0x10) + scratch.baseline;
    scratch.advance += field<std::uint32_t>(saved.sprite, 0x7B) + 1u;
    scratch.rows = field<std::uint32_t>(saved.sprite, 0x53);
    scratch.row = field<std::uint32_t>(saved.sprite, 0x5F);
    if (static_cast<std::int32_t>(scratch.row) > 0) scratch.rows += scratch.row * 4u;
    if (scratch.row == field<std::uint32_t>(saved.sprite, 0x63)) return;
    do {
        saved.node = *reinterpret_cast<void* volatile*>(scratch.rows);
        for (std::uint32_t channel = 0; channel != 4; ++channel) {
            scratch.converted = field<std::uint8_t>(saved.node, 4 + channel);
            std::uint32_t value;
            __asm {
                fild dword ptr scratch.converted
                mov eax, saved.sprite
                fmul dword ptr [eax + 32h]
                call _ftol
                mov value, eax
            }
            scratch.color[channel] = static_cast<std::uint8_t>(value);
        }
        const auto mode = field<std::uint32_t>(saved.node, 8);
        saved.alignment = 0;
        if (mode == 1 || mode == 2) {
            const auto text = field<const std::uint16_t*>(saved.node, 0);
            const auto width = text_width_005fa4d0(static_cast<BffResource*>(saved.font), nullptr, text, 0, 0);
            if (mode == 2) {
                const auto left = field<std::uint32_t>(saved.sprite, 8);
                const auto right = field<std::uint32_t>(saved.sprite, 0x10);
                const auto available = right - left + 1u;
                saved.alignment = static_cast<std::uint32_t>(static_cast<std::int32_t>(available) / 2 - width / 2);
            } else {
                const auto right = field<std::uint32_t>(saved.sprite, 0x10);
                const auto left = field<std::uint32_t>(saved.sprite, 8);
                saved.alignment = right - left - static_cast<std::uint32_t>(width) + 1u;
            }
        }
        // The text and copied color stay pending across the second origin call.
        __asm {
            mov ecx, saved.sprite
            call layout_draw_origin_005fdb50
            mov scratch.converted, eax
            mov eax, saved.node
            mov eax, [eax]
            mov ecx, saved.sprite
            mov edx, [ecx + 6Fh]
            mov saved.font, edx
            push eax
            push ecx
            lea edx, scratch.color
            mov ecx, esp
            push edx
            call BitmapColorView::copy_bitmap_color_00446e70
            mov ecx, saved.sprite
            call layout_draw_origin_005fdb50
            mov eax, [eax + 4]
            mov saved.y, eax
            mov edx, [ebp + 0Ch]
            mov saved.x, edx
        }
        saved.y += saved.x;
        saved.y += scratch.baseline;
        __asm {
            mov edx, [ebp + 8]
            mov saved.x, edx
        }
        saved.x += saved.alignment;
        saved.x += *reinterpret_cast<volatile std::uint32_t*>(scratch.converted);
        __asm {
            push saved.y
            mov ecx, saved.font
            push saved.x
            call draw_bff_text_005fa340
        }
        scratch.baseline += scratch.advance;
        scratch.rows += 4u;
        ++scratch.row;
    } while (scratch.row != field<std::uint32_t>(saved.sprite, 0x63));
}
}
