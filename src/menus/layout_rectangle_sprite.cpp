#include "core/crt_curve_math.h"
#include "layout_controls.h"
#include "view_manager.h"
#include "view_manager_pump.h"
#include "view_registry_renderer.h"
#include "view_tables.h"
#include <intrin.h>

namespace nr2003::menus {

// Binds the public ST0 -> EDX:EAX entry, not the imported MSVCRT __ftol.
extern "C" std::int64_t __cdecl ftol_006c5018();

namespace {
using Word = std::uint32_t;
using pump_detail::field;

// Main [00615690,00615760). ECX is the sprite; RET 8 removes the two origin
// words.
__declspec(noinline) void __fastcall
draw_layout_rectangle_sprite_00615690(void *sprite, void *, Word, Word) {
  const Word original_left = field<Word>(sprite, 0x08);
  const Word original_top = field<Word>(sprite, 0x0C);
  [[maybe_unused]] const Word original_right = field<Word>(sprite, 0x10);
  [[maybe_unused]] const Word original_bottom = field<Word>(sprite, 0x14);

  const Word scale_x = field<Word>(get_view_manager_0060ebc0(), 0x16);
  const Word scale_y = field<Word>(get_view_manager_0060ebc0(), 0x1A);

  // Subtract and add as DWORDs; FILD interprets each wrapped result as signed.
  const Word bottom = field<Word>(sprite, 0x14);
  const Word top = field<Word>(sprite, 0x0C);
  using core::crt_ceil_006c510e;
  const Word height_extent = bottom - top + 1u;
  std::int32_t height;
  __asm {
        fild height_extent
        fmul scale_y
        sub esp, 8
        fstp qword ptr [esp]
        call crt_ceil_006c510e
        add esp, 8
        call ftol_006c5018
        mov height, eax
  }
  const Word left = field<Word>(sprite, 0x08);
  const Word right = field<Word>(sprite, 0x10);
  const Word width_extent = right - left + 1u;
  std::int32_t width;
  __asm {
        fild width_extent
        fmul scale_x
        sub esp, 8
        fstp qword ptr [esp]
        call crt_ceil_006c510e
        add esp, 8
        call ftol_006c5018
        mov width, eax
  }

  auto *const home =
      static_cast<volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word y_origin = home[1] + original_top;
  std::int32_t y;
  __asm {
        fild y_origin
        fmul scale_y
        call ftol_006c5018
        mov y, eax
  }
  // Stock reuses the incoming x home as the signed FILD operand.
  home[0] = home[0] + original_left;
  std::int32_t x;
  __asm {
        mov eax, home
        fild dword ptr [eax]
        fmul scale_x
        call ftol_006c5018
        mov x, eax
  }
  fill_registry_renderer_005d4180(x, y, width, height,
                                  static_cast<std::uint8_t *>(sprite) + 0x47);
}

__declspec(naked) std::uint32_t __fastcall
set_layout_rectangle_sprite_color_00616fb0(void *, void *, Word) {
  __asm {
        mov eax, dword ptr [esp + 4]
        mov dword ptr [ecx + 47h], eax
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 8]
        ret 4
  }
}

__declspec(naked) std::uint8_t *__fastcall
get_layout_rectangle_sprite_color_00616fc0(void *, void *, std::uint8_t *) {
  // Keep the native read/write order when the destination aliases the sprite.
  __asm {
        mov eax, dword ptr [esp + 4]
        mov dl, byte ptr [ecx + 47h]
        mov byte ptr [eax], dl
        mov dl, byte ptr [ecx + 48h]
        mov byte ptr [eax + 1], dl
        mov dl, byte ptr [ecx + 49h]
        mov cl, byte ptr [ecx + 4Ah]
        mov byte ptr [eax + 2], dl
        mov byte ptr [eax + 3], cl
        ret 4
  }
}

__declspec(naked) std::uint8_t __fastcall
layout_rectangle_sprite_ready_00616fe0(void *, void *) {
  __asm {
        mov al, 1
        ret
  }
}

__declspec(naked) void *__fastcall
destroy_layout_rectangle_sprite_00616ff0(void *, void *, Word) {
  __asm {
        push esi
        mov esi, ecx
        call dispose_view_resource_base_00615080
        test byte ptr [esp + 8], 1
        jz done
        test esi, esi
        jz done
        push esi
        call mem_free_005cfccc
        add esp, 4
    done:
        mov eax, esi
        pop esi
        ret 4
  }
}
} // namespace

// Main [006FA5C0,006FA630), constructor vptr operand at 00615679.
void *const layout_rectangle_sprite_table_006fa5c0[28] = {
    reinterpret_cast<void *>(layout_rectangle_sprite_ready_00616fe0),
    reinterpret_cast<void *>(destroy_layout_rectangle_sprite_00616ff0),
    reinterpret_cast<void *>(invalidate_view_resource_006150b0),
    reinterpret_cast<void *>(set_view_resource_order_006151b0),
    reinterpret_cast<void *>(view_resource_order_005fc7d0),
    reinterpret_cast<void *>(hide_view_resource_006151e0),
    reinterpret_cast<void *>(show_view_resource_00615200),
    reinterpret_cast<void *>(move_view_resource_006150d0),
    reinterpret_cast<void *>(view_resource_notify_005fc7e0),
    reinterpret_cast<void *>(resize_view_resource_00615140),
    reinterpret_cast<void *>(view_resource_live_005fc7f0),
    reinterpret_cast<void *>(view_resource_entry_11_005fc820),
    reinterpret_cast<void *>(view_resource_entry_12_005fc810),
    reinterpret_cast<void *>(view_resource_entry_13_005fc830),
    reinterpret_cast<void *>(view_resource_entry_14_005fc850),
    reinterpret_cast<void *>(view_resource_entry_15_005fc840),
    reinterpret_cast<void *>(view_resource_entry_16_005fc860),
    reinterpret_cast<void *>(view_resource_entry_17_005fc870),
    reinterpret_cast<void *>(view_resource_entry_18_005fc880),
    reinterpret_cast<void *>(view_resource_entry_19_005fc890),
    reinterpret_cast<void *>(view_resource_entry_20_005fc8a0),
    reinterpret_cast<void *>(draw_layout_rectangle_sprite_00615690),
    reinterpret_cast<void *>(view_resource_contains_005fc8b0),
    reinterpret_cast<void *>(attach_view_resource_registry_00615220),
    reinterpret_cast<void *>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void *>(view_resource_entry_25_005fc900),
    reinterpret_cast<void *>(set_layout_rectangle_sprite_color_00616fb0),
    reinterpret_cast<void *>(get_layout_rectangle_sprite_color_00616fc0),
};
} // namespace nr2003::menus
