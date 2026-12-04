#include "layout_text_control_internal.h"

#include "core/crt_locale.h"
#include "layout_control_lifetime.h"
#include "layout_controls.h"
#include "layout_multiline.h"
#include "view_manager_pump.h"
#include "view_object_initialize.h"
#include "view_tables.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00600100.
__declspec(noinline) std::uint8_t __cdecl
accept_layout_text_control_byte_00600100(std::uint32_t, std::uint32_t) {
  return 1;
}

std::uint32_t __cdecl
accept_layout_text_control_alpha_00600110(std::uint32_t,
                                          std::uint32_t character) {
  return core::is_alpha_006c4bfe(static_cast<std::uint8_t>(character)) != 0;
}

std::uint32_t __cdecl
accept_layout_text_control_numeric_00600130(std::uint32_t index,
                                            std::uint32_t character) {
  const auto byte = static_cast<std::uint8_t>(character);
  return core::is_digit_006c4c7c(byte) != 0 ||
         (index == 0 && (byte == '-' || byte == '+')) || byte == '.';
}

// 00600600..00600639.
__declspec(noinline) void __fastcall
set_layout_text_control_predicate_00600600(void *control, void *,
                                           std::uint32_t mode) {
  if (mode == 0x64) {
    field<void *>(control, 0x1D9) =
        reinterpret_cast<void *>(&accept_layout_text_control_byte_00600100);
  } else if (mode == 0x65) {
    field<void *>(control, 0x1D9) =
        reinterpret_cast<void *>(&accept_layout_text_control_alpha_00600110);
  } else if (mode == 0x66) {
    field<void *>(control, 0x1D9) =
        reinterpret_cast<void *>(&accept_layout_text_control_numeric_00600130);
  }
}

namespace {
void init_vector_tuple(void *control, std::size_t storage_offset,
                       std::uint32_t alloc_bytes) {
  field<std::uint32_t>(control, storage_offset - 0x0C) = 0;
  field<std::uint32_t>(control, storage_offset - 0x08) = 4;
  field<std::uint32_t>(control, storage_offset - 0x04) = 4;
  void **slot = const_cast<void **>(&field<void *>(control, storage_offset));
  if (!mem_allocate_005cfce4(slot, alloc_bytes)) {
    *slot = nullptr;
  }
}
} // namespace

// 00600170..006005F5: ECX is the 2B1h allocation, p1..p15 are fifteen dwords.
__declspec(noinline) void *__fastcall initialize_layout_control_00600170(
    void *control, void *, std::uint32_t p1, std::uint32_t p2, std::uint32_t p3,
    std::uint32_t p4, std::uint32_t p5, std::uint32_t p6, std::uint32_t p7,
    std::uint32_t p8, std::uint32_t p9, std::uint32_t p10, std::uint32_t p11,
    std::uint32_t p12, std::uint32_t p13, std::uint32_t p14,
    std::uint32_t p15) {
  initialize_layout_values_00609af0(
      control, nullptr, reinterpret_cast<const char *>(p1), 4, p14, p2, p3, p15);

  field<void *const *>(control, 0) = layout_button_base_table_006f94f8;
  field<std::uint8_t>(control, 0x1AD) = 0;
  field<std::uint8_t>(control, 0x8F) = 1;
  for (std::size_t off = 0x1DD; off <= 0x1F9; off += 4) {
    field<std::uint32_t>(control, off) = 0;
  }

  for (std::size_t home = 0x209; home <= 0x279; home += 0x10) {
    init_vector_tuple(control, home, 0x10);
  }

  field<void *>(control, 0x27D) = static_cast<std::uint8_t *>(control) + 0x12;
  init_vector_tuple(control, 0x29D, 4);
  init_vector_tuple(control, 0x2AD, 4);

  field<void *const *>(control, 0) = layout_text_control_table_006f9460;
  auto max_len = static_cast<std::int32_t>(p6);
  if (max_len < 0) max_len = 0;
  auto max_width = static_cast<std::int32_t>(p7);
  if (max_width < 0) max_width = 0;

  field<std::int32_t>(control, 0x1AE) = max_len;
  void *alloc_saved = nullptr;
  auto *saved_buf =
      mem_allocate_005cfce4(&alloc_saved, static_cast<std::uint32_t>(max_len + 1))
          ? static_cast<char *>(alloc_saved)
          : nullptr;
  field<char *>(control, 0x1BA) = saved_buf;

  void *alloc_edit = nullptr;
  auto *edit_buf =
      mem_allocate_005cfce4(&alloc_edit, static_cast<std::uint32_t>(max_len + 1))
          ? static_cast<char *>(alloc_edit)
          : nullptr;
  field<char *>(control, 0x1BE) = edit_buf;

  void *alloc_wide = nullptr;
  auto *wide_buf = mem_allocate_005cfce4(&alloc_wide, 0x22)
                       ? static_cast<std::uint16_t *>(alloc_wide)
                       : nullptr;
  field<std::uint16_t *>(control, 0x1C2) = wide_buf;

  if (!saved_buf || !edit_buf || !wide_buf) {
    return control;
  }

  field<std::uint32_t>(control, 0x1D4) = 5;
  field<std::uint32_t>(control, 0x1C6) = 1;
  field<std::uint32_t>(control, 0x1D0) = 1;
  field<void *>(control, 0x1D9) = nullptr;
  field<std::uint32_t>(control, 0x281) = p10;
  field<std::uint32_t>(control, 0x285) = p11;
  field<std::uint32_t>(control, 0x289) = p12;
  field<std::uint32_t>(control, 0x28D) = p13;
  *saved_buf = '\0';
  *wide_buf = 0;

  void *alloc_sprite = nullptr;
  void *sprite = mem_allocate_005cfce4(&alloc_sprite, 0x8A) ? alloc_sprite : nullptr;
  if (sprite) {
    initialize_layout_text_sprite_00615260(
        sprite, nullptr, p2, p3, 0, 0, p8, 0, reinterpret_cast<const char *>(p9));
    field<std::int32_t>(sprite, 0x6C) = max_len;
    field<std::uint8_t>(sprite, 0x6B) = 0;
    field<std::int32_t>(sprite, 0x70) = max_width;
    field<std::int32_t>(sprite, 0x74) = -1;
    field<std::uint32_t>(sprite, 0x78) = 0;
    field<std::uint32_t>(sprite, 0x3A) = p5;
    field<void *>(sprite, 0x7C) = nullptr;
    field<void *>(sprite, 0x80) = nullptr;
    field<std::uint32_t>(sprite, 0x85) = 0;
    field<std::uint8_t>(sprite, 0x89) = 0;
    field<void *const *>(sprite, 0) = layout_text_control_sprite_table_006f93c8;
    field<std::uint32_t>(sprite, 0x36) = p4;
    reflow_layout_text_control_sprite_005ffc00(sprite, nullptr);
  }

  *field<void **>(control, 0x27D) = sprite;
  if (sprite) {
    using VoidMethod = void(__thiscall *)(void *);
    auto invalidate_child = [](void *c) {
      reinterpret_cast<VoidMethod>(field<void **>(c, 0)[2])(c);
    };
    auto reflow_child = [](void *c) {
      reinterpret_cast<VoidMethod>(field<void **>(c, 0)[0x90 / 4])(c);
    };

    invalidate_child(sprite);
    field<char *>(sprite, 0x7C) = field<char *>(control, 0x1BE);
    reflow_child(sprite);
    invalidate_child(sprite);

    sprite = *field<void **>(control, 0x27D);
    invalidate_child(sprite);
    field<std::uint16_t *>(sprite, 0x80) = field<std::uint16_t *>(control, 0x1C2);
    reflow_child(sprite);
    invalidate_child(sprite);

    sprite = *field<void **>(control, 0x27D);
    invalidate_child(sprite);
    field<std::uint8_t>(sprite, 0x84) = 0;
    reflow_child(sprite);
    invalidate_child(sprite);

    std::size_t len = 0;
    while (saved_buf[len] != '\0') ++len;
    field<std::uint32_t>(control, 0x1B2) = static_cast<std::uint32_t>(len);
    field<std::uint32_t>(control, 0x1B6) = static_cast<std::uint32_t>(len);
    auto *dst = field<char *>(control, 0x1BE);
    for (std::size_t i = 0; i <= len; ++i) {
      dst[i] = saved_buf[i];
    }

    auto *child = *field<void **>(control, 0x27D);
    set_layout_text_sprite_cursor_00600020(child, nullptr, -1);
    trim_layout_text_sprite_005ffc90(child, nullptr);
    invalidate_child(child);
  }

  set_layout_text_control_predicate_00600600(control, nullptr, 0x64);
  field<std::uint32_t>(control, 0x1CA) = 0;
  return control;
}

// Distinct registered element-release entries. Stock bodies are exactly RET 8;
// vector storage is released by the caller, not by either entry.
__declspec(noinline) void __fastcall
release_layout_text_control_observer_elements_00602e50(void *, void *, void *,
                                                       std::uint32_t) {}

// 00602E60: return the output slot in EAX.
__declspec(noinline) std::uint8_t **__fastcall
layout_text_control_byte_vector_end_00602e60(void *vec, void *,
                                             std::uint8_t **out) {
  *out = field<std::uint8_t *>(vec, 0x0C) + field<std::int32_t>(vec, 0);
  return out;
}

__declspec(noinline) void __fastcall
release_layout_text_control_byte_elements_00602e70(void *, void *, void *,
                                                   std::uint32_t) {}

// 00600680..006008AE: shared by selector 4 and selector 23.
__declspec(noinline) void __fastcall
dispose_layout_text_control_00600680(void *control, void *) {
  auto **child_home = field<void **>(control, 0x27D);
  field<void *const *>(control, 0) = layout_text_control_table_006f9460;
  if (auto *child = *child_home) {
    reinterpret_cast<void *(__thiscall *)(void *, std::uint32_t)>(
        field<void **>(child, 0)[1])(child, 1);
    *child_home = nullptr;
  }

  static constexpr std::size_t buffer_offsets[] = {0x1BA, 0x1BE, 0x1C2};
  for (std::size_t off : buffer_offsets) {
    if (auto *ptr = field<void *>(control, off)) {
      mem_free_005cfccc(ptr);
      field<void *>(control, off) = nullptr;
    }
  }

  // 006006ED..0060074A: registered byte-element release, last first.
  static constexpr std::size_t byte_vec_offsets[] = {0x2A1, 0x291};
  for (std::size_t off : byte_vec_offsets) {
    auto *vec = static_cast<std::uint8_t *>(control) + off;
    if (auto *storage = field<void *>(vec, 0x0C)) {
      release_layout_text_control_byte_elements_00602e70(
          vec, nullptr, storage, field<std::uint32_t>(vec, 0));
      mem_free_005cfccc(field<void *>(vec, 0x0C));
      field<void *>(vec, 0x0C) = nullptr;
      field<std::uint32_t>(vec, 0) = 0;
      field<std::uint32_t>(vec, 4) = 0;
    }
  }

  // 0060074B..00600835: five observer-release calls; reload storage after each call.
  for (std::size_t off = 0x26D; off >= 0x22D; off -= 0x10) {
    auto *vec = static_cast<std::uint8_t *>(control) + off;
    if (auto *storage = field<void *>(vec, 0x0C)) {
      release_layout_text_control_observer_elements_00602e50(
          vec, nullptr, storage, field<std::uint32_t>(vec, 0));
      mem_free_005cfccc(field<void *>(vec, 0x0C));
      field<void *>(vec, 0x0C) = nullptr;
      field<std::uint32_t>(vec, 0) = 0;
      field<std::uint32_t>(vec, 4) = 0;
    }
  }

  // 00600836..006008A4: the three earliest tuples have no release call.
  static constexpr std::size_t raw_vec_offsets[] = {0x21D, 0x20D, 0x1FD};
  for (std::size_t off : raw_vec_offsets) {
    auto *vec = static_cast<std::uint8_t *>(control) + off;
    if (auto *storage = field<void *>(vec, 0x0C)) {
      mem_free_005cfccc(storage);
      field<void *>(vec, 0x0C) = nullptr;
      field<std::uint32_t>(vec, 0) = 0;
      field<std::uint32_t>(vec, 4) = 0;
    }
  }

  dispose_layout_button_base_0061ac20(control, nullptr);
}

// NR2003.exe 00602B80.
__declspec(noinline) void *__fastcall
destroy_layout_text_control_sprite_00602b80(void *sprite, void *,
                                            std::uint32_t flags) {
  dispose_layout_text_00615300(sprite, nullptr);
  if ((flags & 1u) && sprite) {
    mem_free_005cfccc(sprite);
  }
  return sprite;
}

// NR2003.exe 00602BB0.
__declspec(noinline) void *__fastcall
destroy_layout_text_control_00602bb0(void *control, void *,
                                     std::uint32_t flags) {
  dispose_layout_text_control_00600680(control, nullptr);
  if ((flags & 1u) && control) {
    mem_free_005cfccc(control);
  }
  return control;
}

} // namespace nr2003::menus
