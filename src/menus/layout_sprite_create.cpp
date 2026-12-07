#include "../platform/msvc_alias.h"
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
void __fastcall dispose_layout_empty_sprite_006139c0(void *sprite, void *edx) {
  field<void *const *>(sprite, 0) = layout_empty_sprite_table_006fa0c8;
  field<Word>(sprite, 0x47) = 0;
  dispose_view_resource_base_00615080(sprite, edx);
}

// Main [006144C0, 006144E2).
__declspec(noinline) void *__fastcall
destroy_layout_empty_sprite_006144c0(void *sprite, void *edx, Word flags) {
  dispose_layout_empty_sprite_006139c0(sprite, edx);
  if ((flags & 1u) != 0 && sprite != nullptr)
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
NR_ASSERT_LAYOUT_32((offsetof(EmptySpriteDrawFrame, flags) == 0x08 &&
              offsetof(EmptySpriteDrawFrame, position) == 0x0c &&
              offsetof(EmptySpriteDrawFrame, bounds) == 0x14), "");

// Main [006139E0, 00613BA8). ECX is the sprite; RET 8 removes the two position
// words.
__declspec(noinline) void __fastcall
render_layout_empty_sprite_006139e0(void *sprite, void *, Word pos_x,
                                    Word pos_y) {
  auto *const attachment = field<void *>(sprite, 0x47);
  if (!attachment)
    return;

  EmptySpriteDrawFrame frame{};
  frame.position[0] = pos_x;
  frame.position[1] = pos_y;
  frame.flags = field<Word>(sprite, 0x4B);
  frame.bounds[0] = field<Word>(sprite, 0x08);
  frame.bounds[1] = field<Word>(sprite, 0x0C);
  frame.bounds[2] = field<Word>(sprite, 0x10);
  frame.bounds[3] = field<Word>(sprite, 0x14);

  if (frame.flags & 1u) {
    const float scale_x = field<float>(get_view_manager_0060ebc0(), 0x16);
    const float scale_y = field<float>(get_view_manager_0060ebc0(), 0x1A);
    frame.position[0] = static_cast<Word>(core::crt_ftol_double(
        static_cast<double>(static_cast<SignedWord>(frame.position[0])) *
        static_cast<double>(scale_x)));
    frame.position[1] = static_cast<Word>(core::crt_ftol_double(
        static_cast<double>(static_cast<SignedWord>(frame.position[1])) *
        static_cast<double>(scale_y)));
    frame.bounds[0] = static_cast<Word>(core::crt_ftol_double(
        static_cast<double>(static_cast<SignedWord>(frame.bounds[0])) *
        static_cast<double>(scale_x)));
    frame.bounds[1] = static_cast<Word>(core::crt_ftol_double(
        static_cast<double>(static_cast<SignedWord>(frame.bounds[1])) *
        static_cast<double>(scale_y)));
    frame.bounds[2] =
        static_cast<Word>(core::crt_ftol_double(core::crt_ceil_006c510e(
            static_cast<double>(static_cast<SignedWord>(frame.bounds[2]) + 1) *
            static_cast<double>(scale_x)))) -
        1u;
    frame.bounds[3] =
        static_cast<Word>(core::crt_ftol_double(core::crt_ceil_006c510e(
            static_cast<double>(static_cast<SignedWord>(frame.bounds[3]) + 1) *
            static_cast<double>(scale_y)))) -
        1u;

    if (auto *const surface = get_renderer_surface_005d35f0()) {
      auto *const vtable = field<void *const *>(surface, 0);
      using QueryDim = Word(__thiscall *)(void *);
      Word width = reinterpret_cast<QueryDim>(vtable[0])(surface);
      const Word height = reinterpret_cast<QueryDim>(vtable[1])(surface);

      const double aspect =
          static_cast<double>(static_cast<SignedWord>(width)) /
          static_cast<double>(static_cast<SignedWord>(height));
      const double aspect_limit =
          *reinterpret_cast<const double *>(&empty_sprite_aspect_limit_006f85d0);
      // FCOMP sets C0 for less-than and for unordered; !(C0) means aspect >= limit.
      if (aspect >= aspect_limit)
        width = static_cast<Word>(static_cast<SignedWord>(4u * height) / 3);

      const Word right = width - 1u;
      const Word bottom = height - 1u;
      const bool keep_x =
          !frame.bounds[0] && static_cast<SignedWord>(frame.bounds[2] + 1u) >=
                                  static_cast<SignedWord>(right);
      if (static_cast<SignedWord>(frame.position[0] + frame.bounds[2]) >
          static_cast<SignedWord>(right))
        frame.bounds[2] = right - frame.position[0];
      if (static_cast<SignedWord>(frame.position[1] + frame.bounds[3]) >
          static_cast<SignedWord>(bottom))
        frame.bounds[3] = bottom - frame.position[1];
      if (!keep_x)
        frame.position[0] +=
            field<Word>(get_view_manager_0060ebc0(), 0x26) - 1u;
    }
  }

  auto *const vtable = field<void *const *>(attachment, 0);
  using Render = void(__thiscall *)(void *, Word *, Word *, Word);
  reinterpret_cast<Render>(vtable[0])(attachment, frame.position, frame.bounds,
                                      frame.flags);
}

// Main 00617060..0061706B.
Word __fastcall bitmap_sprite_ready_00617060(void *sprite, void *) {
  return field<Word>(sprite, 0x47) != 0 ? 1u : 0u;
}

// Main 00617070..0061707B.
Word __fastcall bitmap_sprite_has_tile_region_00617070(void *sprite, void *) {
  return field<Word>(sprite, 0x68) != 0 ? 1u : 0u;
}

// Main 00617080..0061708E.
Word __fastcall bitmap_sprite_has_transform_00617080(void *sprite, void *) {
  return field<Word>(sprite, 0x9A) != 0 ? 1u : 0u;
}

// Main [00617090, 0061709A).
void __fastcall bitmap_sprite_set_draw_flags_00617090(void *sprite, void *,
                                                      Word flags) {
  field<Word>(sprite, 0x4B) = flags;
}

// Main [006170A0, 006170C2).
void *__fastcall destroy_layout_bitmap_sprite_006170a0(void *sprite, void *edx,
                                                       Word flags) {
  dispose_view_resource_base_00615080(sprite, edx);
  if ((flags & 1u) != 0 && sprite != nullptr)
    mem_free_005cfccc(sprite);
  return sprite;
}

// Main [00615A00, 00615A0A).
void __fastcall bitmap_sprite_set_draw_byte_00615a00(void *sprite, void *,
                                                     Word value) {
  field<std::uint8_t>(sprite, 0x4F) = static_cast<std::uint8_t>(value);
}

using core::task_flag_00f728fc;

// Main [006167C0, 00616824).
void __fastcall draw_layout_bitmap_sprite_006167c0(void *sprite, void *,
                                                   Word origin_x,
                                                   Word origin_y) {
  if (task_flag_00f728fc != 0) {
    auto *const vtable = field<void *const *>(sprite, 0);
    using Query = std::uint32_t(__thiscall *)(void *);
    if (static_cast<std::uint8_t>(reinterpret_cast<Query>(vtable[0x48 / 4])(
            sprite)) != 0) {
      auto *const vtable2 = field<void *const *>(sprite, 0);
      if (static_cast<std::uint8_t>(reinterpret_cast<Query>(vtable2[0x44 / 4])(
              sprite)) == 0) {
        return;
      }
    }
  }
  const Word left = field<Word>(sprite, 0x08);
  const Word top = field<Word>(sprite, 0x0C);
  const Word width = field<Word>(sprite, 0x10) - left + 1u;
  const Word height = field<Word>(sprite, 0x14) - top + 1u;
  const Word draw_byte =
      (left & 0xffffff00u) | field<std::uint8_t>(sprite, 0x4F);
  draw_scaled_tiled_bitmap_0061a920(
      field<Word>(sprite, 0x08) + origin_x, field<Word>(sprite, 0x0C) + origin_y,
      field<void *>(sprite, 0x47), field<Word>(sprite, 0x54),
      field<Word>(sprite, 0x4B), draw_byte, width, height);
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
                                            std::uint32_t color) {
  initialize_view_resource_base_00614fd0(sprite, nullptr, x, y, width, height,
                                         0, 0);
  field<std::uint8_t>(sprite, 0x47) = static_cast<std::uint8_t>(color);
  field<std::uint8_t>(sprite, 0x48) = static_cast<std::uint8_t>(color >> 8);
  field<std::uint8_t>(sprite, 0x49) = static_cast<std::uint8_t>(color >> 16);
  field<std::uint8_t>(sprite, 0x4A) = static_cast<std::uint8_t>(color >> 24);
  field<void *const *>(sprite, 0) = layout_rectangle_sprite_table_006fa5c0;
  field<const char *>(sprite, 4) = layout_rectangle_sprite_name_00756620;
  return sprite;
}

// NR2003.exe 00615260..006152FF.
__declspec(noinline) void *__fastcall initialize_layout_text_sprite_00615260(
    void *sprite, void *, std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t mode, std::uint32_t text_id,
    const char *font_name) {
  initialize_view_resource_base_00614fd0(sprite, nullptr, x, y, width, height,
                                         0, 0);
  field<std::uint32_t>(sprite, 0x57) = x;
  field<std::uint32_t>(sprite, 0x5B) = y;
  field<std::uint32_t>(sprite, 0x5F) = mode;
  field<std::uint32_t>(sprite, 0x67) = 0;
  field<void *const *>(sprite, 0) = layout_text_sprite_table_006fa528;
  field<void *>(sprite, 0x47) = nullptr;
  field<std::uint32_t>(sprite, 0x4B) = 0;
  field<void *>(sprite, 0x4F) =
      load_layout_font_00612040(resource_manager_00611db0(), nullptr, font_name);
  field<std::uint32_t>(sprite, 0x63) = 0;
  field<std::uint32_t>(sprite, 0x53) = 0;
  set_layout_text_id_006153b0(sprite, nullptr, text_id);
  if (width == 0 || height == 0) {
    auto_size_layout_text_00615520(sprite, nullptr);
  }
  field<const char *>(sprite, 4) = layout_text_sprite_name_0075660c;
  return sprite;
}

// NR2003.exe 00615880..00615939.
__declspec(noinline) void *__fastcall
initialize_layout_bitmap_sprite_00615880(void *sprite, void *, std::uint32_t x,
                                         std::uint32_t y,
                                         std::uint32_t origin_x,
                                         std::uint32_t origin_y, void *bitmap) {
  const std::uint32_t height = bitmap_height_0061a8d0(bitmap);
  const std::uint32_t width = bitmap_width_0061a8c0(bitmap);
  initialize_view_resource_base_00614fd0(sprite, nullptr, x, y, width, height,
                                         origin_x, origin_y);
  field<std::uint32_t>(sprite, 0x7A) = 0;
  field<std::uint32_t>(sprite, 0x7E) = 0;
  field<std::uint32_t>(sprite, 0x82) = 0;
  field<std::uint32_t>(sprite, 0x86) = 0;
  field<std::uint32_t>(sprite, 0xB3) = 0;
  field<std::uint32_t>(sprite, 0xB7) = 0;
  field<std::uint32_t>(sprite, 0xBB) = 0xBF800000;
  field<std::uint32_t>(sprite, 0xBF) = 0xBF800000;
  field<std::uint32_t>(sprite, 0xC3) = 0xBF800000;
  field<std::uint32_t>(sprite, 0xC7) = 0xBF800000;
  field<std::uint32_t>(sprite, 0xCB) = 0;
  field<std::uint32_t>(sprite, 0xCF) = 0;
  field<std::uint32_t>(sprite, 0xD3) = 0;
  field<std::uint32_t>(sprite, 0xD7) = 0;
  field<std::uint32_t>(sprite, 0xDB) = 0;
  field<std::uint32_t>(sprite, 0xDF) = 0;
  field<std::uint32_t>(sprite, 0xE3) = 0;
  field<std::uint32_t>(sprite, 0xE7) = 0;
  field<void *>(sprite, 0x47) = bitmap;
  field<void *const *>(sprite, 0) = layout_bitmap_sprite_table_006fa698;
  field<const char *>(sprite, 4) = layout_bitmap_sprite_name_0075662c;
  for (std::uint32_t i = 0; i < 14; ++i)
    field<std::uint32_t>(sprite, 0x50 + i * 4u) = 0;
  field<std::uint16_t>(sprite, 0x88) = 0;
  for (std::uint32_t i = 0; i < 25; ++i)
    field<std::uint32_t>(sprite, 0x8A + i * 4u) = 0;
  field<std::uint16_t>(sprite, 0xEE) = 0;
  field<std::uint32_t>(sprite, 0x4B) = 0;
  field<std::uint8_t>(sprite, 0x4F) = 0;
  return sprite;
}

// NR2003.exe 00615940..006159F3.
__declspec(noinline) void *__fastcall
initialize_layout_scaled_bitmap_sprite_00615940(
    void *sprite, void *, std::uint32_t x, std::uint32_t y,
    std::uint32_t origin_x, std::uint32_t origin_y, void *bitmap,
    std::uint32_t width, std::uint32_t height) {
  initialize_view_resource_base_00614fd0(sprite, nullptr, x, y, width, height,
                                         origin_x, origin_y);
  field<std::uint32_t>(sprite, 0x7A) = 0;
  field<std::uint32_t>(sprite, 0x7E) = 0;
  field<std::uint32_t>(sprite, 0x82) = 0;
  field<std::uint32_t>(sprite, 0x86) = 0;
  field<std::uint32_t>(sprite, 0xB3) = 0;
  field<std::uint32_t>(sprite, 0xB7) = 0;
  field<std::uint32_t>(sprite, 0xBB) = 0xBF800000;
  field<std::uint32_t>(sprite, 0xBF) = 0xBF800000;
  field<std::uint32_t>(sprite, 0xC3) = 0xBF800000;
  field<std::uint32_t>(sprite, 0xC7) = 0xBF800000;
  field<std::uint32_t>(sprite, 0xCB) = 0;
  field<std::uint32_t>(sprite, 0xCF) = 0;
  field<std::uint32_t>(sprite, 0xD3) = 0;
  field<std::uint32_t>(sprite, 0xD7) = 0;
  field<std::uint32_t>(sprite, 0xDB) = 0;
  field<std::uint32_t>(sprite, 0xDF) = 0;
  field<std::uint32_t>(sprite, 0xE3) = 0;
  field<std::uint32_t>(sprite, 0xE7) = 0;
  field<void *>(sprite, 0x47) = bitmap;
  field<void *const *>(sprite, 0) = layout_bitmap_sprite_table_006fa698;
  field<const char *>(sprite, 4) = layout_scaled_bitmap_sprite_name_0075663c;
  for (std::uint32_t i = 0; i < 14; ++i)
    field<std::uint32_t>(sprite, 0x50 + i * 4u) = 0;
  field<std::uint16_t>(sprite, 0x88) = 0;
  for (std::uint32_t i = 0; i < 25; ++i)
    field<std::uint32_t>(sprite, 0x8A + i * 4u) = 0;
  field<std::uint16_t>(sprite, 0xEE) = 0;
  field<std::uint32_t>(sprite, 0x4B) = 3;
  field<std::uint8_t>(sprite, 0x4F) = 0;
  return sprite;
}
} // namespace nr2003::menus
