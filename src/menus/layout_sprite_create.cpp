#include "core/crt_curve_math.h"
#include "core/game_main.h"
#include "layout_button_shared.h"
#include "layout_controls.h"
#include "layout_tiled_button.h"
#include "view_manager.h"
#include "view_registry_geometry.h"
#include "view_tables.h"
#include <intrin.h>

namespace nr2003::menus {
using pump_detail::field;

// The track-frame lowering publishes the recovered ST0 -> EDX:EAX entry
// as _ftol_006c5018, distinct from the legacy MSVCRT __ftol import.
extern "C" std::int64_t __cdecl ftol_006c5018();

std::uint32_t __fastcall bitmap_sprite_reset_00615be0(void *, void *);
void __fastcall bitmap_sprite_set_tile_region_00615b10(
    void *, void *, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t); // RET 24h
void __fastcall bitmap_sprite_apply_tiling_00615d80(void *, void *,
                                                    std::uint32_t);
std::uint32_t __fastcall bitmap_sprite_release_tiles_00615ec0(void *, void *);
std::uint32_t __fastcall bitmap_sprite_update_transform_00615da0(
    void *, void *, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t,
    std::uint32_t); // RET 44h
std::uint8_t __fastcall bitmap_sprite_set_tiling_00616750(void *, void *,
                                                          std::uint32_t);

namespace {
using Word = std::uint32_t;
using SignedWord = std::int32_t;

// Main [006139C0, 006139D2).
__declspec(naked) void __fastcall dispose_layout_empty_sprite_006139c0(void *,
                                                                       void *) {
  __asm {
        mov dword ptr [ecx], offset layout_empty_sprite_table_006fa0c8
        mov dword ptr [ecx + 47h], 0
        jmp dispose_view_resource_base_00615080
  }
}

// Main [006144C0, 006144E2).
__declspec(noinline) void *__fastcall
destroy_layout_empty_sprite_006144c0(void *sprite, void *, Word) {
  dispose_layout_empty_sprite_006139c0(sprite, nullptr);
  const auto *flag =
      static_cast<const volatile std::uint8_t *>(_AddressOfReturnAddress()) + 4;
  if ((*flag & 1u) && sprite)
    mem_free_005cfccc(sprite);
  return sprite;
}

const std::uint64_t empty_sprite_aspect_limit_006f85d0 = 0x3ff570a3d70a3d71ULL;

// Contiguous native locals starting at [ESP+8] after the stock push ESI.
struct EmptySpriteDrawFrame {
  Word scale_y;
  Word scratch;
  Word flags;
  Word position[2];
  Word bounds[4];
};
static_assert(offsetof(EmptySpriteDrawFrame, flags) == 0x08 &&
              offsetof(EmptySpriteDrawFrame, position) == 0x0c &&
              offsetof(EmptySpriteDrawFrame, bounds) == 0x14);

// Main [006139E0, 00613BA8). ECX is the sprite; RET 8 removes the two position
// words.
__declspec(noinline) void __fastcall
render_layout_empty_sprite_006139e0(void *sprite, void *, Word, Word) {
  auto *const attachment = field<void *>(sprite, 0x47);
  if (!attachment)
    return;

  auto *const home =
      static_cast<volatile Word *>(_AddressOfReturnAddress()) + 1;
  EmptySpriteDrawFrame frame;
  frame.position[0] = home[0];
  frame.position[1] = home[1];
  frame.flags = field<Word>(sprite, 0x4B);
  frame.bounds[0] = field<Word>(sprite, 0x08);
  frame.bounds[1] = field<Word>(sprite, 0x0C);
  frame.bounds[2] = field<Word>(sprite, 0x10);
  frame.bounds[3] = field<Word>(sprite, 0x14);

  if (frame.flags & 1u) {
    using core::crt_ceil_006c510e;
    // The first caller argument home is reused for scale X, then Y+1,
    // then the first renderer query result. Keep the original home live.
    home[0] = field<Word>(get_view_manager_0060ebc0(), 0x16);
    __asm {
            lea esi, frame
            mov edi, home
            call get_view_manager_0060ebc0
            fild dword ptr [esi + 0Ch]
            mov edx, dword ptr [eax + 1Ah]
            mov dword ptr [esi], edx
            fmul dword ptr [edi]
            call ftol_006c5018
            fild dword ptr [esi + 10h]
            mov dword ptr [esi + 0Ch], eax
            fmul dword ptr [esi]
            call ftol_006c5018
            fild dword ptr [esi + 14h]
            mov dword ptr [esi + 10h], eax
            fmul dword ptr [edi]
            call ftol_006c5018
            fild dword ptr [esi + 18h]
            mov dword ptr [esi + 14h], eax
            fmul dword ptr [esi]
            call ftol_006c5018
            mov dword ptr [esi + 18h], eax

          // Both cdecl ceil calls take rounded binary64 stack arguments.
          // The first conversion runs with the common argument slot still live.
            mov eax, dword ptr [esi + 1Ch]
            inc eax
            sub esp, 8
            mov dword ptr [esi + 4], eax
            fild dword ptr [esi + 4]
            fmul dword ptr [edi]
            fstp qword ptr [esp]
            call crt_ceil_006c510e
            call ftol_006c5018
            mov ecx, dword ptr [esi + 20h]
            dec eax
            inc ecx
            mov dword ptr [esi + 1Ch], eax
            mov dword ptr [edi], ecx
            fild dword ptr [edi]
            fmul dword ptr [esi]
            fstp qword ptr [esp]
            call crt_ceil_006c510e
            add esp, 8
            call ftol_006c5018
            dec eax
            mov dword ptr [esi + 20h], eax
    }

    if (auto *const surface = get_renderer_surface_005d35f0()) {
      Word width;
      std::uint16_t status;
      __asm {
                mov edi, home
                mov eax, surface
                mov ecx, eax
                mov edx, dword ptr [eax]
                call dword ptr [edx]
                mov esi, eax
                mov ecx, surface
                mov eax, dword ptr [ecx]
                mov dword ptr [edi], esi
                call dword ptr [eax + 4]
                fild dword ptr [edi]
                mov width, esi
                lea esi, frame
                mov dword ptr [esi + 4], eax
                fild dword ptr [esi + 4]
                fdivp st(1), st
                fcomp qword ptr [empty_sprite_aspect_limit_006f85d0]
                fnstsw ax
                mov status, ax
      }

      const Word height = frame.scratch;
      // FCOMP sets C0 for less-than and for unordered. Wrap the
      // multiplication before interpreting its result as signed.
      if (!(status & 0x100u))
        width = static_cast<SignedWord>(4u * height) / 3;

      const Word right = width - 1u;
      const Word bottom = height - 1u;
      const bool keep_x =
          !frame.position[0] && static_cast<SignedWord>(frame.bounds[2] + 1u) >=
                                    static_cast<SignedWord>(right);
      if (static_cast<SignedWord>(frame.bounds[0] + frame.bounds[2]) >
          static_cast<SignedWord>(right))
        frame.bounds[2] = right - frame.bounds[0];
      if (static_cast<SignedWord>(frame.bounds[1] + frame.bounds[3]) >
          static_cast<SignedWord>(bottom))
        frame.bounds[3] = bottom - frame.bounds[1];
      if (!keep_x)
        frame.position[0] +=
            field<Word>(get_view_manager_0060ebc0(), 0x26) - 1u;
    }
  }

  // Slot 0 takes the position and bounds pointers, then the flag word,
  // with the bounds pointer also live in EDX.
  __asm {
        lea esi, frame
        mov ecx, attachment
        mov eax, dword ptr [ecx]
        push dword ptr [esi + 8]
        lea edx, [esi + 14h]
        lea esi, [esi + 0Ch]
        push edx
        push esi
        call dword ptr [eax]
  }
}

// Main 00617060/70/80 return a full Boolean in EAX and the tested DWORD in EDX.
__declspec(naked) Word __fastcall bitmap_sprite_ready_00617060(void *, void *) {
  __asm {
        mov edx, dword ptr [ecx + 47h]
        xor eax, eax
        test edx, edx
        setne al
        _emit 0xC3
  }
}

__declspec(naked) Word __fastcall
bitmap_sprite_has_tile_region_00617070(void *, void *) {
  __asm {
        mov edx, dword ptr [ecx + 68h]
        xor eax, eax
        test edx, edx
        setne al
        _emit 0xC3
  }
}

__declspec(naked) Word __fastcall bitmap_sprite_has_transform_00617080(void *,
                                                                       void *) {
  __asm {
        mov edx, dword ptr [ecx + 9Ah]
        xor eax, eax
        test edx, edx
        setne al
        _emit 0xC3
  }
}

// Main [00617090, 0061709A). The stored DWORD remains in EAX.
__declspec(naked) void __fastcall
bitmap_sprite_set_draw_flags_00617090(void *, void *, Word) {
  __asm {
        mov eax, dword ptr [esp + 4]
        mov dword ptr [ecx + 4Bh], eax
        ret 4
  }
}

// Main [006170A0, 006170C2). The base disposer sees incoming EDX. Read the
// caller's deletion flag byte only after disposal, and return the original ECX.
__declspec(naked) void *__fastcall
destroy_layout_bitmap_sprite_006170a0(void *, void *, Word) {
  __asm {
        push esi
        mov esi, ecx
        call dispose_view_resource_base_00615080
        test byte ptr [esp + 8], 1
        je done
        test esi, esi
        je done
        push esi
        call mem_free_005cfccc
        add esp, 4
      done:
        mov eax, esi
        pop esi
        ret 4
  }
}

// Main [00615A00, 00615A0A). Only AL changes, but RET 4 consumes a full word.
__declspec(naked) void __fastcall
bitmap_sprite_set_draw_byte_00615a00(void *, void *, Word) {
  __asm {
        mov al, byte ptr [esp + 4]
        mov byte ptr [ecx + 4Fh], al
        ret 4
  }
}

using core::task_flag_00f728fc;

// Main [006167C0, 00616824). Slot +48h sees incoming EDX; slot +44h sees
// the freshly loaded vptr in EDX. Both query results are tested in AL.
__declspec(naked) void __fastcall
draw_layout_bitmap_sprite_006167c0(void *, void *, Word, Word) {
  __asm {
        mov al, byte ptr [task_flag_00f728fc]
        push esi
        test al, al
        mov esi, ecx
        je draw
        mov eax, dword ptr [esi]
        call dword ptr [eax + 48h]
        test al, al
        je draw
        mov edx, dword ptr [esi]
        mov ecx, esi
        call dword ptr [edx + 44h]
        test al, al
        je done
      draw:
        mov eax, dword ptr [esi + 14h]
        mov ecx, dword ptr [esi + 0Ch]
        mov edx, dword ptr [esi + 8]
        sub eax, ecx
        mov ecx, dword ptr [esi + 10h]
        inc eax
        sub ecx, edx
           // The +4Fh byte replaces only the low byte of the initial left
           // DWORD.
        mov dl, byte ptr [esi + 4Fh]
        inc ecx
           // Push height, width, merged word, +4Bh, +54h, +47h, then Y and X,
           // using fresh top/left reads and the two caller argument homes.
        push eax
        mov eax, dword ptr [esi + 4Bh]
        push ecx
        mov ecx, dword ptr [esi + 54h]
        push edx
        mov edx, dword ptr [esi + 47h]
        push eax
        mov eax, dword ptr [esi + 0Ch]
        push ecx
        mov ecx, dword ptr [esi + 8]
        mov esi, dword ptr [esp + 1Ch]
        push edx
        mov edx, dword ptr [esp + 24h]
        add eax, edx
        add ecx, esi
        push eax
        push ecx
        call draw_scaled_tiled_bitmap_0061a920
        add esp, 20h
      done:
        pop esi
        ret 8
  }
}
} // namespace

// Main [006FA0C8, 006FA130).
void *const layout_empty_sprite_table_006fa0c8[26] = {
    reinterpret_cast<void *>(view_resource_ready_005fc800),
    reinterpret_cast<void *>(destroy_layout_empty_sprite_006144c0),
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
    reinterpret_cast<void *>(render_layout_empty_sprite_006139e0),
    reinterpret_cast<void *>(view_resource_contains_005fc8b0),
    reinterpret_cast<void *>(attach_view_resource_registry_00615220),
    reinterpret_cast<void *>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void *>(view_resource_entry_25_005fc900),
};

// Main [006FA698, 006FA700).
void *const layout_bitmap_sprite_table_006fa698[26] = {
    reinterpret_cast<void *>(bitmap_sprite_ready_00617060),
    reinterpret_cast<void *>(destroy_layout_bitmap_sprite_006170a0),
    reinterpret_cast<void *>(invalidate_view_resource_006150b0),
    reinterpret_cast<void *>(set_view_resource_order_006151b0),
    reinterpret_cast<void *>(view_resource_order_005fc7d0),
    reinterpret_cast<void *>(hide_view_resource_006151e0),
    reinterpret_cast<void *>(show_view_resource_00615200),
    reinterpret_cast<void *>(move_view_resource_006150d0),
    reinterpret_cast<void *>(view_resource_notify_005fc7e0),
    reinterpret_cast<void *>(resize_view_resource_00615140),
    reinterpret_cast<void *>(view_resource_live_005fc7f0),
    reinterpret_cast<void *>(bitmap_sprite_reset_00615be0),
    reinterpret_cast<void *>(bitmap_sprite_set_tile_region_00615b10),
    reinterpret_cast<void *>(bitmap_sprite_apply_tiling_00615d80),
    reinterpret_cast<void *>(bitmap_sprite_release_tiles_00615ec0),
    reinterpret_cast<void *>(bitmap_sprite_update_transform_00615da0),
    reinterpret_cast<void *>(bitmap_sprite_set_tiling_00616750),
    reinterpret_cast<void *>(bitmap_sprite_has_tile_region_00617070),
    reinterpret_cast<void *>(bitmap_sprite_has_transform_00617080),
    reinterpret_cast<void *>(bitmap_sprite_set_draw_flags_00617090),
    reinterpret_cast<void *>(bitmap_sprite_set_draw_byte_00615a00),
    reinterpret_cast<void *>(draw_layout_bitmap_sprite_006167c0),
    reinterpret_cast<void *>(view_resource_contains_005fc8b0),
    reinterpret_cast<void *>(attach_view_resource_registry_00615220),
    reinterpret_cast<void *>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void *>(view_resource_entry_25_005fc900),
};

const char layout_text_sprite_name_0075660c[] = "TextSprite";
const char layout_rectangle_sprite_name_00756620[] = "RectSprite";
const char layout_bitmap_sprite_name_0075662c[] = "BitmapSprite";
const char layout_scaled_bitmap_sprite_name_0075663c[] = "BitmapSprite";

// NR2003.exe 00613980..006139BB.
__declspec(noinline) void *__fastcall
initialize_layout_empty_sprite_00613980(void *sprite, void *, std::uint32_t x,
                                        std::uint32_t y, std::uint32_t width,
                                        std::uint32_t height) {
  struct Capture {
    void *sprite;
  };
  volatile Capture saved;
  saved.sprite = sprite;
  initialize_view_resource_base_00614fd0(saved.sprite, nullptr, x, y, width,
                                         height, 0, 0);
  field<std::uint32_t>(saved.sprite, 0x47) = 0;
  field<std::uint32_t>(saved.sprite, 0x4B) = 0;
  field<void *const *>(saved.sprite, 0) = layout_empty_sprite_table_006fa0c8;
  return saved.sprite;
}

// NR2003.exe 00615640..00615689.
__declspec(noinline) void *__fastcall
initialize_layout_rectangle_sprite_00615640(void *sprite, void *,
                                            std::uint32_t x, std::uint32_t y,
                                            std::uint32_t width,
                                            std::uint32_t height,
                                            std::uint32_t) {
  struct Capture {
    void *sprite;
    std::uint32_t color;
  };
  volatile Capture saved;
  saved.sprite = sprite;
  initialize_view_resource_base_00614fd0(saved.sprite, nullptr, x, y, width,
                                         height, 0, 0);
  __asm {
        mov eax, dword ptr [ebp+18h]
        mov saved.color, eax
  }
  field<std::uint8_t>(saved.sprite, 0x47) =
      static_cast<std::uint8_t>(saved.color);
  field<std::uint8_t>(saved.sprite, 0x48) =
      static_cast<std::uint8_t>(saved.color >> 8);
  __asm {
        movzx eax, word ptr [ebp+1Ah]
        mov saved.color, eax
  }
  field<std::uint8_t>(saved.sprite, 0x49) =
      static_cast<std::uint8_t>(saved.color);
  field<std::uint8_t>(saved.sprite, 0x4A) =
      static_cast<std::uint8_t>(saved.color >> 8);
  field<void *const *>(saved.sprite, 0) =
      layout_rectangle_sprite_table_006fa5c0;
  field<const char *>(saved.sprite, 4) = layout_rectangle_sprite_name_00756620;
  return saved.sprite;
}

// NR2003.exe 00615260..006152FF.
__declspec(noinline) void *__fastcall initialize_layout_text_sprite_00615260(
    void *sprite, void *, std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t, std::uint32_t, const char *) {
  struct Capture {
    void *sprite;
    std::uint32_t y, width, x, mode, text, height, text_result;
    const char *font;
    void *font_resource;
  };
  volatile Capture saved;
  saved.y = y;
  saved.width = width;
  saved.sprite = sprite;
  initialize_view_resource_base_00614fd0(saved.sprite, nullptr, x, saved.y,
                                         saved.width, height, 0, 0);
  __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.x, eax
        mov eax, dword ptr [ebp+20h]
        mov saved.font, eax
        mov eax, dword ptr [ebp+18h]
        mov saved.mode, eax
  }
  field<std::uint32_t>(saved.sprite, 0x57) = saved.x;
  field<std::uint32_t>(saved.sprite, 0x5B) = saved.y;
  field<std::uint32_t>(saved.sprite, 0x5F) = saved.mode;
  field<std::uint32_t>(saved.sprite, 0x67) = 0;
  field<void *const *>(saved.sprite, 0) = layout_text_sprite_table_006fa528;
  field<void *>(saved.sprite, 0x47) = nullptr;
  field<std::uint32_t>(saved.sprite, 0x4B) = 0;
  __asm {
        mov eax, saved.font
        push eax
        call resource_manager_00611db0
        mov ecx, eax
        call load_layout_font_00612040
        mov saved.font_resource, eax
  }
  field<void *>(saved.sprite, 0x4F) = saved.font_resource;
  __asm {
        mov eax, dword ptr [ebp+1Ch]
        mov saved.text, eax
        mov byte ptr [ebp+8], 0
        mov byte ptr [ebp+9], 0
        mov byte ptr [ebp+0Ah], 0
        mov byte ptr [ebp+0Bh], 0
        mov eax, dword ptr [ebp+8]
        mov saved.x, eax
  }
  field<std::uint32_t>(saved.sprite, 0x63) = 0;
  field<std::uint32_t>(saved.sprite, 0x53) = saved.x;
  saved.text_result =
      set_layout_text_id_006153b0(saved.sprite, nullptr, saved.text);
  bool resize = !saved.width;
  if (!resize) {
    __asm {
            mov eax, dword ptr [ebp+14h]
            mov saved.height, eax
    }
    resize = !saved.height;
  }
  if (resize) {
    __asm {
            mov ecx, saved.sprite
            mov eax, saved.text_result
            call auto_size_layout_text_00615520
    }
  }
  field<const char *>(saved.sprite, 4) = layout_text_sprite_name_0075660c;
  return saved.sprite;
}

// NR2003.exe 00615880..00615939.
__declspec(noinline) void *__fastcall
initialize_layout_bitmap_sprite_00615880(void *sprite, void *, std::uint32_t,
                                         std::uint32_t, std::uint32_t,
                                         std::uint32_t, void *) {
  struct Capture {
    void *sprite;
    void *bitmap;
  };
  volatile Capture saved;
  saved.sprite = sprite;
  // The two origin words and height stay pending across both bitmap callbacks.
  __asm {
        mov eax, dword ptr [ebp+14h]
        mov ecx, dword ptr [ebp+10h]
        mov edi, dword ptr [ebp+18h]
        mov saved.bitmap, edi
        push eax
        push ecx
        push edi
        call bitmap_height_0061a8d0
        add esp, 4
        push eax
        push edi
        call bitmap_width_0061a8c0
        mov edx, dword ptr [ebp+0Ch]
        add esp, 4
        mov ecx, saved.sprite
        push eax
        mov eax, dword ptr [ebp+8]
        push edx
        push eax
        call initialize_view_resource_base_00614fd0
  }
  field<std::uint32_t>(saved.sprite, 0x7A) = 0;
  field<std::uint32_t>(saved.sprite, 0x7E) = 0;
  field<std::uint32_t>(saved.sprite, 0x82) = 0;
  field<std::uint32_t>(saved.sprite, 0x86) = 0;
  field<std::uint32_t>(saved.sprite, 0xB3) = 0;
  field<std::uint32_t>(saved.sprite, 0xB7) = 0;
  field<std::uint32_t>(saved.sprite, 0xBB) = 0xBF800000;
  field<std::uint32_t>(saved.sprite, 0xBF) = 0xBF800000;
  field<std::uint32_t>(saved.sprite, 0xC3) = 0xBF800000;
  field<std::uint32_t>(saved.sprite, 0xC7) = 0xBF800000;
  field<std::uint32_t>(saved.sprite, 0xCB) = 0;
  field<std::uint32_t>(saved.sprite, 0xCF) = 0;
  field<std::uint32_t>(saved.sprite, 0xD3) = 0;
  field<std::uint32_t>(saved.sprite, 0xD7) = 0;
  field<std::uint32_t>(saved.sprite, 0xDB) = 0;
  field<std::uint32_t>(saved.sprite, 0xDF) = 0;
  field<std::uint32_t>(saved.sprite, 0xE3) = 0;
  field<std::uint32_t>(saved.sprite, 0xE7) = 0;
  field<void *>(saved.sprite, 0x47) = saved.bitmap;
  field<void *const *>(saved.sprite, 0) = layout_bitmap_sprite_table_006fa698;
  field<const char *>(saved.sprite, 4) = layout_bitmap_sprite_name_0075662c;
  for (std::uint32_t i = 0; i < 14; ++i)
    field<std::uint32_t>(saved.sprite, 0x50 + i * 4u) = 0;
  field<std::uint16_t>(saved.sprite, 0x88) = 0;
  for (std::uint32_t i = 0; i < 25; ++i)
    field<std::uint32_t>(saved.sprite, 0x8A + i * 4u) = 0;
  field<std::uint16_t>(saved.sprite, 0xEE) = 0;
  field<std::uint32_t>(saved.sprite, 0x4B) = 0;
  field<std::uint8_t>(saved.sprite, 0x4F) = 0;
  return saved.sprite;
}

// NR2003.exe 00615940..006159F3.
__declspec(noinline) void *__fastcall
initialize_layout_scaled_bitmap_sprite_00615940(
    void *sprite, void *, std::uint32_t x, std::uint32_t y,
    std::uint32_t origin_x, std::uint32_t origin_y, void *, std::uint32_t width,
    std::uint32_t height) {
  struct Capture {
    void *sprite;
    void *bitmap;
  };
  volatile Capture saved;
  saved.sprite = sprite;
  initialize_view_resource_base_00614fd0(saved.sprite, nullptr, x, y, width,
                                         height, origin_x, origin_y);
  field<std::uint32_t>(saved.sprite, 0x7A) = 0;
  field<std::uint32_t>(saved.sprite, 0x7E) = 0;
  field<std::uint32_t>(saved.sprite, 0x82) = 0;
  field<std::uint32_t>(saved.sprite, 0x86) = 0;
  field<std::uint32_t>(saved.sprite, 0xB3) = 0;
  field<std::uint32_t>(saved.sprite, 0xB7) = 0;
  field<std::uint32_t>(saved.sprite, 0xBB) = 0xBF800000;
  field<std::uint32_t>(saved.sprite, 0xBF) = 0xBF800000;
  field<std::uint32_t>(saved.sprite, 0xC3) = 0xBF800000;
  field<std::uint32_t>(saved.sprite, 0xC7) = 0xBF800000;
  __asm {
        mov eax, dword ptr [ebp+18h]
        mov saved.bitmap, eax
  }
  field<std::uint32_t>(saved.sprite, 0xCB) = 0;
  field<std::uint32_t>(saved.sprite, 0xCF) = 0;
  field<std::uint32_t>(saved.sprite, 0xD3) = 0;
  field<std::uint32_t>(saved.sprite, 0xD7) = 0;
  field<std::uint32_t>(saved.sprite, 0xDB) = 0;
  field<std::uint32_t>(saved.sprite, 0xDF) = 0;
  field<std::uint32_t>(saved.sprite, 0xE3) = 0;
  field<std::uint32_t>(saved.sprite, 0xE7) = 0;
  field<void *>(saved.sprite, 0x47) = saved.bitmap;
  field<void *const *>(saved.sprite, 0) = layout_bitmap_sprite_table_006fa698;
  field<const char *>(saved.sprite, 4) =
      layout_scaled_bitmap_sprite_name_0075663c;
  for (std::uint32_t i = 0; i < 14; ++i)
    field<std::uint32_t>(saved.sprite, 0x50 + i * 4u) = 0;
  field<std::uint16_t>(saved.sprite, 0x88) = 0;
  for (std::uint32_t i = 0; i < 25; ++i)
    field<std::uint32_t>(saved.sprite, 0x8A + i * 4u) = 0;
  field<std::uint16_t>(saved.sprite, 0xEE) = 0;
  field<std::uint32_t>(saved.sprite, 0x4B) = 3;
  field<std::uint8_t>(saved.sprite, 0x4F) = 0;
  return saved.sprite;
}
} // namespace nr2003::menus
