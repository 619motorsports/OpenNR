#include "../platform/msvc_alias.h"
#include "layout_tiled_button.h"
#include "layout_control_lifetime.h"
#include "layout_text_methods.h"
#include <intrin.h>
#include <cstddef>
#include <initializer_list>
#include "bff_draw.h"
#include "graphics/main_bitmap.h"
#include "graphics/startup_window.h"
#include "view_manager.h"
#include <cstdint>
#include "layout_button_shared.h"
#include "button_audio_input.h"
#include "layout_control_state.h"
#include "layout_control_list.h"
#include "layout_multiline_events.h"
#include "window_dialog_commands.h"
#include "layout_layered_methods.h"

// === src/menus/layout_tiled_button.cpp ===
namespace nr2003::menus {
using pump_detail::field;
namespace {
void* load_font(const char* name) {
    return load_layout_font_00612040(resource_manager_00611db0(), nullptr, name);
}
void* load_bitmap(const char* name) {
    return load_bitmap_name_00611f50(resource_manager_00611db0(), nullptr, name);
}
void release_resource(void* resource) {
    resource_manager_00611db0()->release_00612950(resource);
}
void append_path(char* path, const char* name, unsigned state) {
    auto* output = reinterpret_cast<volatile char*>(path);
    for (;;) {
        const auto byte = *reinterpret_cast<const volatile char*>(name++);
        *output++ = byte;
        if (!byte) break;
    }
    std::uint8_t captured_tail = 0;
    std::uint16_t captured_high = 0;
    if (state == 1) captured_high = static_cast<const volatile std::uint16_t&>(tiled_pressed_suffix_007564b4);
    else if (state == 0) captured_tail = static_cast<const volatile std::uint8_t&>(tiled_first_suffix_007564ae);
    else if (state == 2) captured_tail = static_cast<const volatile std::uint8_t&>(tiled_hover_suffix_007564be);
    else captured_tail = static_cast<const volatile std::uint8_t&>(tiled_disabled_suffix_007564c6);
    auto* end = reinterpret_cast<volatile char*>(path);
    std::uint32_t remaining = UINT32_MAX;
    while (remaining) { --remaining; if (!*end++) break; }
    auto* suffix = const_cast<char*>(end - 1);
    if (state == 0) {
        const auto tail = captured_tail;
        const auto low = static_cast<const volatile std::uint32_t&>(tiled_first_suffix_007564a8);
        const auto high = static_cast<const volatile std::uint16_t&>(tiled_first_suffix_007564ac);
        field<std::uint32_t>(suffix, 0) = low; field<std::uint16_t>(suffix, 4) = high; suffix[6] = tail;
    } else if (state == 1) {
        const auto high = captured_high;
        const auto low = static_cast<const volatile std::uint32_t&>(tiled_pressed_suffix_007564b0);
        const auto tail = static_cast<const volatile std::uint8_t&>(tiled_pressed_suffix_007564b6);
        field<std::uint32_t>(suffix, 0) = low; field<std::uint16_t>(suffix, 4) = high; suffix[6] = tail;
    } else if (state == 2) {
        const auto tail = captured_tail;
        const auto low = static_cast<const volatile std::uint32_t&>(tiled_hover_suffix_007564b8);
        const auto high = static_cast<const volatile std::uint16_t&>(tiled_hover_suffix_007564bc);
        field<std::uint32_t>(suffix, 0) = low; field<std::uint16_t>(suffix, 4) = high; suffix[6] = tail;
    } else {
        const auto tail = captured_tail;
        const auto low = static_cast<const volatile std::uint32_t&>(tiled_disabled_suffix_007564c0);
        const auto high = static_cast<const volatile std::uint16_t&>(tiled_disabled_suffix_007564c4);
        field<std::uint32_t>(suffix, 0) = low; field<std::uint16_t>(suffix, 4) = high; suffix[6] = tail;
    }
}
}
__declspec(noinline) void* __fastcall initialize_layout_control_0060c6e0(void* button, void*, LayoutCursor*) {
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* original = button;
    auto* cursor = reinterpret_cast<LayoutCursor*>(incoming[0]);
    initialize_layout_button_list_0060ac10(original, nullptr, cursor);
    auto* record = field<char*>(cursor, 4);
    field<void* const*>(original, 0) = layout_tiled_button_table_006f9f20;
    field<std::uint8_t>(original, 0x16) = 0;
    auto* first_font_name = record + 0x305;
    for (unsigned i = 0; i != 4; ++i) {
        auto* font = load_font(i == 2 ? record + 0x316 : first_font_name);
        field<void*>(original, 0x1ee + i * 8) = font;
        auto* color = parse_layout_color_005fa970(const_cast<std::uint32_t*>(incoming), record + 0x1cc + i * 0x21);
        field<std::uint32_t>(original, 0x1f2 + i * 8) = field<std::uint32_t>(color, 0);
    }
    for (unsigned offset = 0x1da; offset != 0x1ea; offset += 4) field<void*>(original, offset) = nullptr;
    if (load_tiled_button_surfaces_0060c930(original, nullptr, record)) {
        void* child = nullptr;
        if (mem_allocate_005cfce4(reinterpret_cast<void**>(const_cast<std::uint32_t*>(incoming)), 0x63) && incoming[0]) {
            child = initialize_tiled_sprite_0060aa60(reinterpret_cast<void*>(incoming[0]), nullptr,
                field<std::uint32_t>(record, 0x104), field<std::uint32_t>(record, 0x108),
                field<std::uint32_t>(record, 0x435), field<std::uint32_t>(record, 0x439),
                field<std::uint32_t>(record, 0x327), first_font_name, field<void*>(original, 0x1da));
        }
        field<void*>(original, 0x12) = child;
        if (child) {
            field<void*>(original, 0x20e) = child;
            field<std::uint8_t>(original, 0x16) = 1;
            return original;
        }
        release_tiled_button_surfaces_0060cd00(original, nullptr);
    }
    return original;
}
__declspec(noinline) std::uint32_t __fastcall load_tiled_button_surfaces_0060c930(void* button, void*, void* input) {
    if (!field<void*>(button, 0x1ee)) return 0;
    auto* record = static_cast<char*>(input);
    // Native path bytes overlap the translated text after sixteen characters.
    struct Scratch { volatile std::uint32_t width; void* volatile button; char path[16]; std::uint16_t text[4096]; } scratch;
    NR_ASSERT_LAYOUT_32((offsetof(Scratch, text) - offsetof(Scratch, path) == 16), "");
    scratch.button = button; scratch.width = 0;
    if (translate_layout_text_005f9730(layout_text_catalog_00f72794, nullptr,
            field<std::uint32_t>(record, 0x327), scratch.text, 0xfff))
        scratch.width = layout_text_length_005fa9d0(scratch.text);
    auto* first_output = &field<void*>(button, 0x1da);
    const auto first_byte = field<std::uint8_t>(record, 0x250);
    *first_output = nullptr;
    if (!first_byte) return 0;
    for (unsigned state = 0; state != 4; ++state) {
        const unsigned record_offsets[] = {0x250, 0x292, 0x271, 0x2b3};
        const unsigned field_offsets[] = {0x1da, 0x1e2, 0x1de, 0x1e6};
        auto* output = state ? &field<void*>(scratch.button, field_offsets[state]) : first_output;
        auto* name = record + record_offsets[state];
        const auto present = state ? field<std::uint8_t>(name, 0) : first_byte;
        if (state) *output = nullptr;
        if (!present) continue;
        append_path(scratch.path, name, state);
        auto* resource = load_bitmap(scratch.path);
        if (resource) {
            auto* bitmap = field<void*>(resource, 0xc);
            const auto height = bitmap_height_0061a8d0(bitmap);
            if (allocate_tiled_surface_0061a9f0(const_cast<void**>(output), 3, scratch.width, height, 0)) {
                tile_button_surface_0060cc60(*output, bitmap);
                if (!state) release_resource(resource);
            }
            if (state) release_resource(resource);
        }
    }
    return 1;
}
void __fastcall release_tiled_button_surfaces_0060cd00(void* button, void*) {
    for (unsigned offset : {0x1e2u, 0x1dau, 0x1deu, 0x1e6u}) {
        auto* surface = field<void*>(button, offset);
        if (surface) free_tiled_surface_0061a9e0(surface);
    }
}
void __fastcall dispose_tiled_button_0060c870(void* button, void*) {
    auto* original = button;
    auto* first = field<void*>(original, 0x1ee);
    field<void* const*>(original, 0) = layout_tiled_button_table_006f9f20;
    if (first) release_resource(first);
    for (unsigned offset : {0x1f6u, 0x1feu, 0x206u}) {
        auto* font = field<void*>(original, offset);
        if (font) release_resource(font);
    }
    if (field<std::uint8_t>(original, 0x16)) {
        auto* child = field<void*>(original, 0x12);
        if (child) reinterpret_cast<void*(__thiscall*)(void*, std::uint32_t)>(field<void**>(child, 0)[1])(child, 1);
        field<void*>(original, 0x12) = nullptr;
        field<void*>(original, 0x20e) = nullptr;
        release_tiled_button_surfaces_0060cd00(original, nullptr);
    }
    field<void* const*>(original, 0) = layout_button_list_table_006f9cf8;
    auto* array = field<void*>(original, 0x1d6);
    if (array) {
        mem_free_005cfccc(array);
        field<void*>(original, 0x1d6) = nullptr;
        field<std::uint32_t>(original, 0x1ca) = 0;
        field<std::uint32_t>(original, 0x1ce) = 0;
    }
    dispose_layout_button_base_0061ac20(original, nullptr);
}
__declspec(noinline) void* __fastcall destroy_tiled_button_0060d410(void* button, void*, std::uint32_t) {
    auto* original = button;
    auto* incoming = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_tiled_button_0060c870(original, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(incoming) & 1) && original) mem_free_005cfccc(original);
    return original;
}
}

// === src/menus/layout_tiled_draw.cpp ===
namespace nr2003::menus {

// NR2003.exe 0060CC60..0060CCEB.
__declspec(noinline) void __cdecl tile_button_surface_0060cc60(void *dst, void *src) {
  const auto src_w = static_cast<std::int32_t>(bitmap_width_0061a8c0(src));
  const auto src_h = static_cast<std::int32_t>(bitmap_height_0061a8d0(src));
  const auto dst_w = static_cast<std::int32_t>(bitmap_width_0061a8c0(dst));
  const auto dst_h = static_cast<std::int32_t>(bitmap_height_0061a8d0(dst));
  clear_tiled_surface_0061a9d0(dst, 0xFF000000u);
  if (dst_h <= 0) return;
  std::int32_t x = 0;
  for (std::int32_t y = 0; y < dst_h; y += src_h) {
    for (; x < dst_w; x += src_w) {
      copy_tiled_surface_0061a910(dst, static_cast<std::uint32_t>(x),
                                  static_cast<std::uint32_t>(y), src);
    }
  }
}

// NR2003.exe 0060AB30..0060ABC1.
__declspec(noinline) void __fastcall
draw_tiled_sprite_0060ab30(void *sprite, void *, std::uint32_t x, std::uint32_t y) {
  draw_scaled_tiled_bitmap_0061a920(
      field<std::uint32_t>(sprite, 0x08) + x,
      field<std::uint32_t>(sprite, 0x0C) + y,
      field<void *>(sprite, 0x5F), 0, 0, 0, 0, 0);
  const auto *text = field<const std::uint16_t *>(sprite, 0x4F);
  if (!text || !*text) return;
  auto *first_origin = layout_draw_origin_005fdb50(sprite, nullptr);
  std::uint32_t color = 0;
  reinterpret_cast<BitmapColorView *>(&color)->copy_bitmap_color_00446e70(
      static_cast<const std::uint8_t *>(sprite) + 0x5B);
  auto *second_origin = layout_draw_origin_005fdb50(sprite, nullptr);
  const auto top = layout_font_top_006029c0(field<void *>(sprite, 0x57), nullptr);
  const auto draw_y = field<std::uint32_t>(second_origin, 4) + top +
                      field<std::uint32_t>(sprite, 0x4B) +
                      field<std::uint32_t>(sprite, 0x3A) + y;
  const auto draw_x = field<std::uint32_t>(sprite, 0x47) +
                      field<std::uint32_t>(sprite, 0x36) +
                      field<std::uint32_t>(first_origin, 0) + x;
  using DrawBffTextFn = void(__fastcall *)(BffResource *, void *, std::int32_t,
                                           std::int32_t, std::uint32_t,
                                           const std::uint16_t *);
  reinterpret_cast<DrawBffTextFn>(&draw_bff_text_005fa340)(
      field<BffResource *>(sprite, 0x57), nullptr,
      static_cast<std::int32_t>(draw_x), static_cast<std::int32_t>(draw_y),
      color, text);
}

// NR2003.exe 0061A920..0061A990.
__declspec(noinline) void __cdecl
draw_scaled_tiled_bitmap_0061a920(std::uint32_t x, std::uint32_t y, void *surface,
                                  std::uint32_t a3, std::uint32_t a4, std::uint32_t a5,
                                  std::uint32_t a6, std::uint32_t a7) {
  const float scale_x = field<float>(get_view_manager_0060ebc0(), 0x16);
  const float scale_y = field<float>(get_view_manager_0060ebc0(), 0x1A);
  const auto scaled_a7 = static_cast<std::int32_t>(
      static_cast<double>(static_cast<std::int32_t>(a7)) * static_cast<double>(scale_y));
  const auto scaled_a6 = static_cast<std::int32_t>(
      static_cast<double>(static_cast<std::int32_t>(a6)) * static_cast<double>(scale_x));
  std::uint32_t color = 0;
  nr2003::graphics::construct_startup_color_00465b80(
      reinterpret_cast<std::uint8_t *>(&color), nullptr, 0xFF, 0xFF, 0xFF, 0xFF);
  const float scaled_x = static_cast<float>(
      static_cast<double>(static_cast<std::int32_t>(x)) * static_cast<double>(scale_x));
  const float scaled_y = static_cast<float>(
      static_cast<double>(static_cast<std::int32_t>(y)) * static_cast<double>(scale_y));
  using DrawSurfaceFn = void(__thiscall *)(void *, std::uint32_t, float, float,
                                           std::uint32_t, float, float, std::uint32_t,
                                           std::uint32_t, std::uint32_t,
                                           std::int32_t, std::int32_t);
  reinterpret_cast<DrawSurfaceFn>(field<void **>(surface, 0)[2])(
      surface, a3, scaled_x, scaled_y, color, scale_x, scale_y, 0, a4, a5,
      scaled_a6, scaled_a7);
}

// These complete native services intentionally provide no surface backend.
__declspec(noinline) void __cdecl
copy_tiled_surface_0061a910(void *, std::uint32_t, std::uint32_t, void *) {}
__declspec(noinline) void __cdecl clear_tiled_surface_0061a9d0(void *, std::uint32_t) {}
__declspec(noinline) void __cdecl free_tiled_surface_0061a9e0(void *) {}
__declspec(noinline) std::uint32_t __cdecl
allocate_tiled_surface_0061a9f0(void **, std::uint32_t, std::uint32_t,
                                std::uint32_t, std::uint32_t) {
  return 0;
}
} // namespace nr2003::menus

// === src/menus/layout_tiled_tables.cpp ===
namespace nr2003::menus {

// Main .data 007564A8..007564C7: four distinct dword-aligned slots.
// Each supplies the same "16.pbf" bytes in the native 4 + 2 + 1 load widths.
#pragma section(".data$tiled_button_suffixes", read, write)
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint32_t tiled_first_suffix_007564a8 = 0x702E3631;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint16_t tiled_first_suffix_007564ac = 0x6662;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint8_t tiled_first_suffix_007564ae = 0;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint32_t tiled_pressed_suffix_007564b0 = 0x702E3631;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint16_t tiled_pressed_suffix_007564b4 = 0x6662;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint8_t tiled_pressed_suffix_007564b6 = 0;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint32_t tiled_hover_suffix_007564b8 = 0x702E3631;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint16_t tiled_hover_suffix_007564bc = 0x6662;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint8_t tiled_hover_suffix_007564be = 0;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint32_t tiled_disabled_suffix_007564c0 = 0x702E3631;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint16_t tiled_disabled_suffix_007564c4 = 0x6662;
__declspec(allocate(".data$tiled_button_suffixes")) const std::uint8_t tiled_disabled_suffix_007564c6 = 0;

void* const layout_tiled_button_table_006f9f20[34] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_tiled_button_0060d410),
    reinterpret_cast<void*>(dispatch_button_input_0060b1a0),
    reinterpret_cast<void*>(enter_button_pointer_0060b230),
    reinterpret_cast<void*>(leave_button_pointer_0060b2a0),
    reinterpret_cast<void*>(acquire_button_control_focus_0060b200),
    reinterpret_cast<void*>(release_button_control_focus_0060b210),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_button_control_view_0060adc0),
    reinterpret_cast<void*>(refresh_button_control_0060adf0),
    reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(clear_button_payload_00602a90),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_button_control_0060ad80),
    reinterpret_cast<void*>(disable_button_control_0060ad50),
    reinterpret_cast<void*>(clear_layout_control_state_00609e20),
    reinterpret_cast<void*>(set_layout_control_state_00609e40),
    reinterpret_cast<void*>(multiline_state_005fda00),
    reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(multiline_has_focus_children_005fda20),
    reinterpret_cast<void*>(multiline_focus_event_005fda30),
    reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(layout_child_bounds_00609f30),
    reinterpret_cast<void*>(offset_multiline_control_005fda40),
    reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(set_control_list_parameter_0060d160),
    reinterpret_cast<void*>(append_control_list_value_0060d170),
    reinterpret_cast<void*>(remove_control_list_value_0060d250),
    reinterpret_cast<void*>(apply_tiled_button_state_0060cd60),
    reinterpret_cast<void*>(set_tiled_button_text_0060ceb0),
};
void* const layout_tiled_sprite_table_006f9c90[26] = {
    reinterpret_cast<void*>(view_resource_ready_005fc800),
    reinterpret_cast<void*>(destroy_tiled_sprite_0060d130),
    reinterpret_cast<void*>(invalidate_view_resource_006150b0),
    reinterpret_cast<void*>(set_view_resource_order_006151b0),
    reinterpret_cast<void*>(view_resource_order_005fc7d0),
    reinterpret_cast<void*>(hide_view_resource_006151e0),
    reinterpret_cast<void*>(show_view_resource_00615200),
    reinterpret_cast<void*>(move_view_resource_006150d0),
    reinterpret_cast<void*>(view_resource_notify_005fc7e0),
    reinterpret_cast<void*>(resize_view_resource_00615140),
    reinterpret_cast<void*>(view_resource_live_005fc7f0),
    reinterpret_cast<void*>(view_resource_entry_11_005fc820),
    reinterpret_cast<void*>(view_resource_entry_12_005fc810),
    reinterpret_cast<void*>(view_resource_entry_13_005fc830),
    reinterpret_cast<void*>(view_resource_entry_14_005fc850),
    reinterpret_cast<void*>(view_resource_entry_15_005fc840),
    reinterpret_cast<void*>(view_resource_entry_16_005fc860),
    reinterpret_cast<void*>(view_resource_entry_17_005fc870),
    reinterpret_cast<void*>(view_resource_entry_18_005fc880),
    reinterpret_cast<void*>(view_resource_entry_19_005fc890),
    reinterpret_cast<void*>(view_resource_entry_20_005fc8a0),
    reinterpret_cast<void*>(draw_tiled_sprite_0060ab30),
    reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(view_resource_entry_25_005fc900),
};
}
