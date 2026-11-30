#include "layout_text_methods.h"
#include "../core/crt_formatted_output.h"
#include "bff_metrics.h"

namespace nr2003::menus {
using core::format_wide_006c5990;
using pump_detail::field;

// Main [00756618,0075661E), passed at 00615613.
const std::uint16_t layout_integer_format_00756618[3] = {'%', 'S', 0};

static __declspec(noinline) std::uint32_t __cdecl
replace_layout_text_body(void *sprite, const std::uint16_t *text,
                         std::uint32_t *incoming, std::uint32_t raw) {
  struct Capture {
    void *sprite;
    const std::uint16_t *text;
    const std::uint16_t *old;
    std::uint32_t *incoming;
    std::uint32_t result;
  };
  volatile Capture saved;
  saved.sprite = sprite;
  saved.text = text;
  saved.incoming = incoming;
  saved.result = raw;
  saved.old = field<const std::uint16_t *>(saved.sprite, 0x47);
  __asm {
        mov eax, saved.result
        push saved.old
        push saved.text
        call equal_layout_text_005faa90
        add esp, 8
        mov saved.result, eax
  }
  if (static_cast<std::uint8_t>(saved.result)) return saved.result;
  if (saved.old) {
    __asm {
            mov ecx, saved.sprite
            mov eax, dword ptr [ecx]
            call dword ptr [eax+8]
    }
    saved.result = field<std::uint32_t>(saved.sprite, 0x47);
    if (saved.result) {
      __asm {
                push saved.result
                call mem_free_005cfccc
                add esp, 4
                mov saved.result, eax
      }
    }
    field<void *>(saved.sprite, 0x47) = nullptr;
  }
  __asm {
        mov ecx, saved.sprite
        mov edx, dword ptr [ecx]
        mov eax, saved.result
        call dword ptr [edx+90h]
        mov saved.result, eax
  }
  if (!saved.text || !*reinterpret_cast<const volatile std::uint16_t *>(
                         saved.text)) return saved.result;
  // The length argument stays pending while allocation writes the original
  // caller word.
  __asm {
        push saved.text
        call layout_text_length_005fa9d0
        lea eax, [eax+eax+2]
        push eax
        mov eax, saved.incoming
        push eax
        call mem_allocate_005cfce4
        mov ecx, saved.incoming
        mov edx, dword ptr [ecx]
        add esp, 0Ch
        neg eax
        sbb eax, eax
        and eax, edx
        mov saved.result, eax
  }
  field<std::uint32_t>(saved.sprite, 0x47) = saved.result;
  if (!saved.result)
    return saved.result;
  __asm {
        push saved.text
        push saved.result
        call copy_layout_text_005fa9f0
        mov ecx, saved.sprite
        mov edx, dword ptr [ecx]
        add esp, 8
        call dword ptr [edx+90h]
        mov ecx, saved.sprite
        mov eax, dword ptr [ecx]
        call dword ptr [eax+8]
        mov saved.result, eax
  }
  return saved.result;
}

// NR2003.exe 00615450..006154E9. The allocator receives the actual incoming
// word.
__declspec(naked) std::uint32_t __fastcall
replace_layout_text_00615450(void *, void *, const std::uint16_t *) {
  __asm {
        push eax
        lea eax, [esp+8]
        push eax
        push dword ptr [esp+0Ch]
        push ecx
        call replace_layout_text_body
        add esp, 10h
        ret 4
  }
}

// NR2003.exe 00615400..00615442.
__declspec(noinline) std::uint32_t __fastcall
set_layout_byte_text_00615400(void *sprite, void *, const std::uint8_t *input) {
  struct Capture {
    void *sprite;
    const std::uint8_t *input;
    std::uint32_t result;
  };
  volatile Capture saved;
  std::uint16_t text[4096];
  saved.sprite = sprite;
  saved.input = input;
  text[0] = 0;
  if (saved.input)
    widen_font_bytes_005faa60(text, saved.input);
  __asm {
        mov ecx, saved.sprite
        mov edx, dword ptr [ecx]
        lea eax, text
        push eax
        call dword ptr [edx+68h]
        mov saved.result, eax
  }
  return saved.result;
}

static __declspec(noinline) std::uint32_t __cdecl
set_layout_font_body(void *sprite, void *font, std::uint32_t raw) {
  struct Capture {
    void *sprite;
    void *font;
    std::uint32_t result;
    const volatile std::uintptr_t *table;
  };
  volatile Capture saved;
  saved.sprite = sprite;
  saved.font = font;
  saved.result = raw;
  if (field<void *>(saved.sprite, 0x4F) == saved.font)
    return saved.result;
  __asm {
        mov ecx, saved.sprite
        mov eax, dword ptr [ecx]
        call dword ptr [eax+8]
        mov saved.result, eax
  }
  saved.table = field<const volatile std::uintptr_t *>(saved.sprite, 0);
  field<void *>(saved.sprite, 0x4F) = saved.font;
  __asm {
        mov edx, saved.table
        mov ecx, saved.sprite
        mov eax, saved.result
        call dword ptr [edx+90h]
        mov ecx, saved.sprite
        mov eax, dword ptr [ecx]
        call dword ptr [eax+8]
        mov saved.result, eax
  }
  return saved.result;
}

// NR2003.exe 006154F0..0061551A.
__declspec(naked) std::uint32_t __fastcall
set_layout_font_006154f0(void *, void *, void *) {
  __asm {
        push eax
        push dword ptr [esp+8]
        push ecx
        call set_layout_font_body
        add esp, 0Ch
        ret 4
  }
}

static __declspec(noinline) std::uint32_t __cdecl
layout_text_fits_body(void *sprite, const std::uint16_t *text,
                      std::uint32_t raw) {
  struct Capture {
    void *sprite;
    const std::uint16_t *text;
    BffResource *font;
    std::uint32_t result;
  };
  volatile Capture saved;
  saved.sprite = sprite;
  saved.text = text;
  saved.result = raw & 0xFFFFFF00u;
  saved.font = field<BffResource *>(saved.sprite, 0x4F);
  if (!saved.font)
    return saved.result;
  auto width = text_width_005fa4d0(saved.font, nullptr, saved.text, 0, 0);
  auto limit = field<std::int32_t>(saved.sprite, 0x67);
  return (static_cast<std::uint32_t>(width) & 0xFFFFFF00u) |
         static_cast<std::uint32_t>(width <= limit);
}

// NR2003.exe 006155D0..006155F3.
__declspec(naked) std::uint32_t __fastcall
layout_text_fits_006155d0(void *, void *, const std::uint16_t *) {
  __asm {
        push eax
        push dword ptr [esp+8]
        push ecx
        call layout_text_fits_body
        add esp, 0Ch
        ret 4
  }
}

// NR2003.exe 00615600..00615638.
__declspec(noinline) std::uint32_t __fastcall
layout_integer_fits_00615600(void *sprite, void *, std::int32_t value) {
  struct Capture {
    void *sprite;
    std::uint32_t result;
  };
  volatile Capture saved;
  std::uint16_t text[512];
  saved.sprite = sprite;
  format_wide_006c5990(text, layout_integer_format_00756618, value);
  __asm {
        mov ecx, saved.sprite
        mov edx, dword ptr [ecx]
        lea eax, text
        push eax
        call dword ptr [edx+88h]
        mov saved.result, eax
  }
  return saved.result;
}

// NR2003.exe 00616F60..00616F75.
__declspec(noinline) std::uint32_t __fastcall
set_layout_text_color_00616f60(void *sprite, void *, std::uint32_t color) {
  struct Capture {
    void *sprite;
    std::uint32_t result;
  };
  volatile Capture saved;
  saved.sprite = sprite;
  saved.result = color;
  if (field<std::uint32_t>(saved.sprite, 0x53) == saved.result)
    return saved.result;
  field<std::uint32_t>(saved.sprite, 0x53) = saved.result;
  __asm {
        mov ecx, saved.sprite
        mov eax, dword ptr [ecx]
        call dword ptr [eax+8]
        mov saved.result, eax
  }
  return saved.result;
}
} // namespace nr2003::menus
