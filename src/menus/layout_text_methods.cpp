#include "layout_text_methods.h"
#include "../core/crt_formatted_output.h"
#include "bff_metrics.h"

namespace nr2003::menus {
using core::format_wide_006c5990;
using pump_detail::field;

// Main [00756618,0075661E), passed at 00615613.
const std::uint16_t layout_integer_format_00756618[3] = {'%', 'S', 0};

// NR2003.exe 00615450..006154E9.
__declspec(noinline) std::uint32_t __fastcall
replace_layout_text_00615450(void *sprite, void *, const std::uint16_t *text) {
  auto *old = field<const std::uint16_t *>(sprite, 0x47);
  std::uint32_t result = equal_layout_text_005faa90(text, old);
  if (static_cast<std::uint8_t>(result)) return result;
  if (old) {
    reinterpret_cast<void(__thiscall *)(void *)>(field<void **>(sprite, 0)[2])(sprite);
    if (auto *existing = field<void *>(sprite, 0x47)) {
      mem_free_005cfccc(existing);
    }
    field<void *>(sprite, 0x47) = nullptr;
  }
  result = reinterpret_cast<std::uint32_t(__thiscall *)(void *)>(
      field<void **>(sprite, 0)[0x90 / 4])(sprite);
  if (!text || !*text) return result;
  const auto bytes = layout_text_length_005fa9d0(text) * 2u + 2u;
  void *allocated = nullptr;
  auto *buffer = mem_allocate_005cfce4(&allocated, bytes)
                     ? static_cast<std::uint16_t *>(allocated)
                     : nullptr;
  field<std::uint16_t *>(sprite, 0x47) = buffer;
  if (!buffer) return 0;
  copy_layout_text_005fa9f0(buffer, text);
  reinterpret_cast<void(__thiscall *)(void *)>(
      field<void **>(sprite, 0)[0x90 / 4])(sprite);
  return reinterpret_cast<std::uint32_t(__thiscall *)(void *)>(
      field<void **>(sprite, 0)[2])(sprite);
}

// NR2003.exe 00615400..00615442.
__declspec(noinline) std::uint32_t __fastcall
set_layout_byte_text_00615400(void *sprite, void *, const std::uint8_t *input) {
  std::uint16_t text[4096];
  text[0] = 0;
  if (input)
    widen_font_bytes_005faa60(text, input);
  return reinterpret_cast<std::uint32_t(__thiscall *)(
      void *, const std::uint16_t *)>(field<void **>(sprite, 0)[0x68 / 4])(
      sprite, text);
}

// NR2003.exe 006154F0..0061551A.
__declspec(noinline) std::uint32_t __fastcall
set_layout_font_006154f0(void *sprite, void *, void *font) {
  if (field<void *>(sprite, 0x4F) == font)
    return 0;
  reinterpret_cast<void(__thiscall *)(void *)>(field<void **>(sprite, 0)[2])(
      sprite);
  auto *table = field<void **>(sprite, 0);
  field<void *>(sprite, 0x4F) = font;
  reinterpret_cast<void(__thiscall *)(void *)>(table[0x90 / 4])(sprite);
  return reinterpret_cast<std::uint32_t(__thiscall *)(void *)>(
      field<void **>(sprite, 0)[2])(sprite);
}

// NR2003.exe 006155D0..006155F3.
__declspec(noinline) std::uint32_t __fastcall
layout_text_fits_006155d0(void *sprite, void *, const std::uint16_t *text) {
  auto *font = field<BffResource *>(sprite, 0x4F);
  if (!font)
    return 0;
  const auto width = text_width_005fa4d0(font, nullptr, text, 0, 0);
  const auto limit = field<std::int32_t>(sprite, 0x67);
  return (static_cast<std::uint32_t>(width) & 0xFFFFFF00u) |
         static_cast<std::uint32_t>(width <= limit);
}

// NR2003.exe 00615600..00615638.
__declspec(noinline) std::uint32_t __fastcall
layout_integer_fits_00615600(void *sprite, void *, std::int32_t value) {
  std::uint16_t text[512];
  format_wide_006c5990(text, layout_integer_format_00756618, value);
  return reinterpret_cast<std::uint32_t(__thiscall *)(
      void *, const std::uint16_t *)>(field<void **>(sprite, 0)[0x88 / 4])(
      sprite, text);
}

// NR2003.exe 00616F60..00616F75.
__declspec(noinline) std::uint32_t __fastcall
set_layout_text_color_00616f60(void *sprite, void *, std::uint32_t color) {
  if (field<std::uint32_t>(sprite, 0x53) == color)
    return color;
  field<std::uint32_t>(sprite, 0x53) = color;
  return reinterpret_cast<std::uint32_t(__thiscall *)(void *)>(
      field<void **>(sprite, 0)[2])(sprite);
}
} // namespace nr2003::menus
