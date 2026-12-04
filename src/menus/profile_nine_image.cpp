#include "../graphics/main_bitmap.h"
#include "application_profile.h"
#include "layout_slider.h"
#include "view_manager.h"

namespace nr2003::menus {
using pump_detail::field;

extern "C" std::int64_t __cdecl ftol_006c5018();
extern "C" const float main_x87_literal_006ee4d0;

// NR2003.exe 00614750..00614A29.
__declspec(noinline) void *__fastcall
initialize_nine_image_view_00614750(void *view, void *, const char *name,
                                    std::uint32_t order) {
  initialize_view_resource_base_00614fd0(view, nullptr, 0, 0, 0, 0, 0, 0);
  field<std::uint32_t>(view, 0x47) = 0;
  field<std::uint32_t>(view, 0x4B) = 0;
  field<void *const *>(view, 0) = nine_image_view_table_006fa440;
  set_view_resource_order_006151b0(view, nullptr, order);
  auto *bytes = static_cast<std::uint8_t *>(view);
  field<std::uint8_t>(view, 0x87) = 0;
  const std::uint8_t loaded[9] = {
      load_profile_image_006146a0(view, nullptr,
                                  reinterpret_cast<void **>(bytes + 0x4F),
                                  nullptr, name, 0x30),
      load_profile_image_006146a0(view, nullptr,
                                  reinterpret_cast<void **>(bytes + 0x53),
                                  reinterpret_cast<void **>(bytes + 0x57),
                                  name, 0x31),
      load_profile_image_006146a0(view, nullptr,
                                  reinterpret_cast<void **>(bytes + 0x5B),
                                  nullptr, name, 0x32),
      load_profile_image_006146a0(view, nullptr,
                                  reinterpret_cast<void **>(bytes + 0x5F),
                                  reinterpret_cast<void **>(bytes + 0x63),
                                  name, 0x33),
      load_profile_image_006146a0(view, nullptr,
                                  reinterpret_cast<void **>(bytes + 0x67),
                                  nullptr, name, 0x34),
      load_profile_image_006146a0(view, nullptr,
                                  reinterpret_cast<void **>(bytes + 0x6B),
                                  reinterpret_cast<void **>(bytes + 0x6F),
                                  name, 0x35),
      load_profile_image_006146a0(view, nullptr,
                                  reinterpret_cast<void **>(bytes + 0x73),
                                  nullptr, name, 0x36),
      load_profile_image_006146a0(view, nullptr,
                                  reinterpret_cast<void **>(bytes + 0x77),
                                  reinterpret_cast<void **>(bytes + 0x7B),
                                  name, 0x37),
      load_profile_image_006146a0(view, nullptr,
                                  reinterpret_cast<void **>(bytes + 0x7F),
                                  reinterpret_cast<void **>(bytes + 0x83),
                                  name, 0x38),
  };
  bool complete = true;
  for (std::uint8_t flag : loaded) {
    if (!flag) {
      complete = false;
      break;
    }
  }
  field<std::uint8_t>(view, 0x87) = complete;
  if (!complete)
    return view;

  auto check_row_heights = [&](std::uintptr_t off_a, std::uintptr_t off_b,
                               std::uintptr_t off_c) {
    void *a = field<void *>(view, off_a);
    void *b = field<void *>(view, off_b);
    void *c = field<void *>(view, off_c);
    if (bitmap_height_0061a8d0(field<void *>(b, 0xC)) !=
        bitmap_height_0061a8d0(field<void *>(a, 0xC))) {
      field<std::uint8_t>(view, 0x87) = 0;
    }
    if (bitmap_height_0061a8d0(field<void *>(b, 0xC)) !=
        bitmap_height_0061a8d0(field<void *>(c, 0xC))) {
      field<std::uint8_t>(view, 0x87) = 0;
    }
    if (bitmap_height_0061a8d0(field<void *>(c, 0xC)) !=
        bitmap_height_0061a8d0(field<void *>(a, 0xC))) {
      field<std::uint8_t>(view, 0x87) = 0;
    }
  };
  check_row_heights(0x53, 0x4F, 0x5B);
  check_row_heights(0x7F, 0x77, 0x5F);
  check_row_heights(0x6B, 0x73, 0x67);
  return view;
}

// Main [00614A30, 00614B48).
void __fastcall dispose_nine_image_view_00614a30(void *view, void *) {
  field<void *const *>(view, 0) = nine_image_view_table_006fa440;
  const std::uintptr_t bitmap_offsets[5] = {0x57, 0x63, 0x6F, 0x7B, 0x83};
  for (std::uintptr_t offset : bitmap_offsets) {
    if (const auto bitmap = field<std::uint32_t>(view, offset))
      release_slider_bitmap_0061aa10(bitmap);
  }
  const std::uintptr_t resource_offsets[9] = {0x4F, 0x53, 0x5B, 0x5F, 0x67,
                                              0x6B, 0x73, 0x77, 0x7F};
  for (std::uintptr_t offset : resource_offsets) {
    if (void *resource = field<void *>(view, offset))
      resource_manager_00611db0()->release_00612950(resource);
  }
  dispose_linked_view_resource_00614680(view, nullptr);
}

// Main [00614F90, 00614FB2).
void *__fastcall destroy_nine_image_view_00614f90(void *view, void *,
                                                  std::uint32_t flags) {
  dispose_nine_image_view_00614a30(view, nullptr);
  if ((flags & 1u) != 0 && view)
    mem_free_005cfccc(view);
  return view;
}

namespace {
// Main 00614F50.
std::uint8_t __fastcall nine_image_entry_26_00614f50(void *, void *,
                                                     std::uint32_t,
                                                     std::uint32_t,
                                                     std::uint32_t) {
  return 0;
}

// Main 00614F60.
std::uint8_t __fastcall nine_image_entry_27_00614f60(void *, void *,
                                                     std::uint32_t,
                                                     std::uint32_t,
                                                     std::uint32_t) {
  return 0;
}

// Main 00614F70.
std::uint8_t __fastcall nine_image_entry_31_00614f70(void *, void *) {
  return 1;
}

// Main 00614F80.
std::uint8_t __fastcall nine_image_ready_00614f80(void *view, void *) {
  return field<std::uint8_t>(view, 0x87);
}

// Main 00614FC0.
void *__fastcall get_nine_image_raw_bitmap_00614fc0(void *resource, void *) {
  return field<void *>(resource, 0xC);
}

// Main [00614E80, 00614F0E).
void __cdecl draw_nine_image_tile_00614e80(void *bitmap, std::int32_t x,
                                           std::int32_t y, std::int32_t width,
                                           std::int32_t height,
                                           std::uint32_t color) {
  const float fx = static_cast<float>(x);
  const float fy = static_cast<float>(y);
  const auto bmp_width = bitmap_width_0061a8c0(bitmap);
  const float scale_x = static_cast<float>(
      static_cast<double>(width) / static_cast<double>(bmp_width));
  const auto bmp_height = bitmap_height_0061a8d0(bitmap);
  const float scale_y = static_cast<float>(
      static_cast<double>(static_cast<float>(height)) /
      static_cast<double>(bmp_height));
  std::uint32_t copied_color = 0;
  reinterpret_cast<BitmapColorView *>(&copied_color)
      ->copy_bitmap_color_00446e70(&color);
  auto *table = *reinterpret_cast<const std::uintptr_t *const *>(bitmap);
  using DrawCall = void(__thiscall *)(void *, std::uint32_t, float, float,
                                      std::uint32_t, float, float,
                                      std::uint32_t, std::uint32_t,
                                      std::uint32_t, std::uint32_t,
                                      std::uint32_t);
  reinterpret_cast<DrawCall>(table[2])(bitmap, 0u, fx, fy, copied_color,
                                       scale_x, scale_y, 0u, 0u, 0u, 0u, 0u);
}

// Main [00614B50, 00614E79).
void __fastcall draw_nine_image_view_00614b50(void *view, void *,
                                              std::uint32_t offset_x,
                                              std::uint32_t offset_y) {
  if (!field<std::uint8_t>(view, 0x87))
    return;
  const auto left = field<std::int32_t>(view, 8);
  const auto top = field<std::int32_t>(view, 0xC);
  const auto right = field<std::int32_t>(view, 0x10);
  const auto bottom = field<std::int32_t>(view, 0x14);
  const float scale_x = get_view_manager_0060ebc0()->scale_x;
  const float scale_y = get_view_manager_0060ebc0()->scale_y;

  const auto left_w = static_cast<std::int32_t>(
      static_cast<double>(
          bitmap_width_0061a8c0(field<void *>(field<void *>(view, 0x77), 0xC))) *
      static_cast<double>(scale_x));
  const auto right_w = static_cast<std::int32_t>(
      static_cast<double>(
          bitmap_width_0061a8c0(field<void *>(field<void *>(view, 0x5F), 0xC))) *
      static_cast<double>(scale_x));
  const auto total_w = static_cast<std::int32_t>(
      static_cast<double>(right - left + 1) * static_cast<double>(scale_x));
  const auto mid_w = total_w - right_w - left_w;
  const auto x0 = static_cast<std::int32_t>(
      static_cast<double>(static_cast<std::int32_t>(
          static_cast<std::uint32_t>(left) + offset_x)) *
      static_cast<double>(scale_x));
  const auto x1 = x0 + left_w;
  const auto x2 = x1 + mid_w;

  const auto top_h = static_cast<std::int32_t>(
      static_cast<double>(
          bitmap_height_0061a8d0(field<void *>(field<void *>(view, 0x53), 0xC))) *
      static_cast<double>(scale_y));
  const auto bot_h = static_cast<std::int32_t>(
      static_cast<double>(
          bitmap_height_0061a8d0(field<void *>(field<void *>(view, 0x6B), 0xC))) *
      static_cast<double>(scale_y));
  const auto total_h = static_cast<std::int32_t>(
      static_cast<double>(bottom - top + 1) * static_cast<double>(scale_y));
  const auto mid_h = total_h - bot_h - top_h;
  const auto y0 = static_cast<std::int32_t>(
      static_cast<double>(static_cast<std::int32_t>(
          static_cast<std::uint32_t>(top) + offset_y)) *
      static_cast<double>(scale_y));
  const auto y1 = y0 + top_h;
  const auto y2 = y1 + mid_h;

  const auto alpha = static_cast<std::uint8_t>(static_cast<std::int32_t>(
      static_cast<double>(field<float>(view, 0x32)) *
      static_cast<double>(main_x87_literal_006ee4d0)));
  const std::uint32_t color = static_cast<std::uint32_t>(alpha) |
                              (static_cast<std::uint32_t>(alpha) << 8) |
                              (static_cast<std::uint32_t>(alpha) << 16) |
                              (static_cast<std::uint32_t>(alpha) << 24);

  auto draw_slot = [&](std::uintptr_t slot_offset, std::int32_t x,
                       std::int32_t y, std::int32_t w, std::int32_t h) {
    void *raw = get_nine_image_raw_bitmap_00614fc0(
        field<void *>(view, slot_offset), nullptr);
    draw_nine_image_tile_00614e80(raw, x, y, w, h, color);
  };

  draw_slot(0x53, x1, y0, mid_w, top_h);
  draw_slot(0x6B, x1, y2, mid_w, bot_h);
  draw_slot(0x77, x0, y1, left_w, mid_h);
  draw_slot(0x5F, x2, y1, right_w, mid_h);
  draw_slot(0x4F, x0, y0, left_w, top_h);
  draw_slot(0x5B, x2, y0, right_w, top_h);
  draw_slot(0x73, x0, y2, left_w, bot_h);
  draw_slot(0x67, x2, y2, right_w, bot_h);
  draw_slot(0x7F, x1, y1, mid_w, mid_h);
}
} // namespace

// Main [006FA440, 006FA4C0).
void *const nine_image_view_table_006fa440[32] = {
    reinterpret_cast<void *>(nine_image_ready_00614f80),
    reinterpret_cast<void *>(destroy_nine_image_view_00614f90),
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
    reinterpret_cast<void *>(draw_nine_image_view_00614b50),
    reinterpret_cast<void *>(view_resource_contains_005fc8b0),
    reinterpret_cast<void *>(attach_view_resource_registry_00615220),
    reinterpret_cast<void *>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void *>(view_resource_entry_25_005fc900),
    reinterpret_cast<void *>(nine_image_entry_26_00614f50),
    reinterpret_cast<void *>(nine_image_entry_27_00614f60),
    reinterpret_cast<void *>(view_resource_entry_28_005fc910),
    reinterpret_cast<void *>(linked_view_entry_29_00614f10),
    reinterpret_cast<void *>(view_resource_entry_30_005fc920),
    reinterpret_cast<void *>(nine_image_entry_31_00614f70),
};
} // namespace nr2003::menus
