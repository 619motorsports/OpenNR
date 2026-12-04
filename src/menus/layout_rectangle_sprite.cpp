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
draw_layout_rectangle_sprite_00615690(void *sprite, void *, Word origin_x, Word origin_y) {
  const Word original_left = field<Word>(sprite, 0x08);
  const Word original_top = field<Word>(sprite, 0x0C);

  const float scale_x = field<float>(get_view_manager_0060ebc0(), 0x16);
  const float scale_y = field<float>(get_view_manager_0060ebc0(), 0x1A);

  // Subtract and add as DWORDs; convert wrapped results as signed 32-bit integers.
  const Word bottom = field<Word>(sprite, 0x14);
  const Word top = field<Word>(sprite, 0x0C);
  const auto height_extent = static_cast<std::int32_t>(bottom - top + 1u);
  const auto height = static_cast<std::int32_t>(
      core::crt_ceil_006c510e(static_cast<double>(height_extent) * static_cast<double>(scale_y)));

  const Word left = field<Word>(sprite, 0x08);
  const Word right = field<Word>(sprite, 0x10);
  const auto width_extent = static_cast<std::int32_t>(right - left + 1u);
  const auto width = static_cast<std::int32_t>(
      core::crt_ceil_006c510e(static_cast<double>(width_extent) * static_cast<double>(scale_x)));

  const auto y_origin = static_cast<std::int32_t>(origin_y + original_top);
  const auto y = static_cast<std::int32_t>(static_cast<double>(y_origin) * static_cast<double>(scale_y));

  const auto x_origin = static_cast<std::int32_t>(origin_x + original_left);
  const auto x = static_cast<std::int32_t>(static_cast<double>(x_origin) * static_cast<double>(scale_x));

  fill_registry_renderer_005d4180(x, y, width, height,
                                  static_cast<std::uint8_t *>(sprite) + 0x47);
}

// Main 00616FB0 sets the rectangle sprite color and invalidates it.
std::uint32_t __fastcall
set_layout_rectangle_sprite_color_00616fb0(void *sprite, void *, Word color) {
  field<Word>(sprite, 0x47) = color;
  auto *table = field<const volatile std::uintptr_t *>(sprite, 0);
  return reinterpret_cast<std::uint32_t(__thiscall *)(void *)>(table[2])(sprite);
}

// Main 00616FC0 reads the four color bytes in native order.
std::uint8_t *__fastcall
get_layout_rectangle_sprite_color_00616fc0(void *sprite, void *, std::uint8_t *out) {
  // Keep the native read/write order when the destination aliases the sprite.
  out[0] = field<std::uint8_t>(sprite, 0x47);
  out[1] = field<std::uint8_t>(sprite, 0x48);
  const auto b2 = field<std::uint8_t>(sprite, 0x49);
  const auto b3 = field<std::uint8_t>(sprite, 0x4A);
  out[2] = b2;
  out[3] = b3;
  return out;
}

// Main 00616FE0 reports ready.
std::uint8_t __fastcall
layout_rectangle_sprite_ready_00616fe0(void *, void *) {
  return 1;
}

// Main 00616FF0 scalar deleting destructor for rectangle sprite.
void *__fastcall
destroy_layout_rectangle_sprite_00616ff0(void *sprite, void *, Word flags) {
  dispose_view_resource_base_00615080(sprite, nullptr);
  if ((flags & 1u) && sprite) {
    mem_free_005cfccc(sprite);
  }
  return sprite;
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
