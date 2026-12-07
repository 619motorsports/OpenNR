#include "../platform/msvc_alias.h"
#include "layout_text_control_internal.h"

#include "core/crt_strings.h"
#include "core/task_thread.h"
#include "layout_controls.h"
#include "profile_layout.h"
#include "view_manager_pump.h"
#include "view_tables.h"

#include <cstddef>
#include <cstring>

namespace nr2003::menus {
using core::copy_n_006c4b00;
using core::find_character_006c6190;
using pump_detail::field;
using profile_detail::invoke;

NR_ASSERT_LAYOUT_32((offsetof(LayoutCursor, current) == 4), "");

// NR2003.exe 00602D10.
std::uint32_t __fastcall
read_layout_cursor_record_00602d10(LayoutCursor *cursor, void *) {
  return cursor->current;
}

// NR2003.exe 00601BF0. Parse colors and initialize the decimal control.
void *__fastcall
initialize_layout_control_00601bf0(void *control, void *, LayoutCursor *cursor) {
  auto *record = reinterpret_cast<void *>(read_layout_cursor_record_00602d10(cursor, nullptr));
  const auto p15 = field<std::uint32_t>(record, 0x32B);
  const auto p14 = field<std::uint32_t>(record, 0x114);

  std::uint32_t p13 = 0;
  parse_layout_color_005fa970(
      &p13, reinterpret_cast<const char *>(read_layout_cursor_record_00602d10(cursor, nullptr)) + 0x22F);
  std::uint32_t p12 = 0;
  parse_layout_color_005fa970(
      &p12, reinterpret_cast<const char *>(read_layout_cursor_record_00602d10(cursor, nullptr)) + 0x20E);
  std::uint32_t p11 = 0;
  parse_layout_color_005fa970(
      &p11, reinterpret_cast<const char *>(read_layout_cursor_record_00602d10(cursor, nullptr)) + 0x1ED);
  std::uint32_t p10 = 0;
  parse_layout_color_005fa970(
      &p10, reinterpret_cast<const char *>(read_layout_cursor_record_00602d10(cursor, nullptr)) + 0x1CC);

  const auto p9 = read_layout_cursor_record_00602d10(cursor, nullptr) + 0x305u;
  const auto p8 = field<std::uint32_t>(reinterpret_cast<void *>(read_layout_cursor_record_00602d10(cursor, nullptr)), 0x431);
  const auto p7 = field<std::uint32_t>(reinterpret_cast<void *>(read_layout_cursor_record_00602d10(cursor, nullptr)), 0x10C);
  const auto p6 = field<std::uint32_t>(reinterpret_cast<void *>(read_layout_cursor_record_00602d10(cursor, nullptr)), 0x43D);
  const auto p5 = field<std::uint32_t>(reinterpret_cast<void *>(read_layout_cursor_record_00602d10(cursor, nullptr)), 0x439);
  const auto p4 = field<std::uint32_t>(reinterpret_cast<void *>(read_layout_cursor_record_00602d10(cursor, nullptr)), 0x435);
  const auto p3 = field<std::uint32_t>(reinterpret_cast<void *>(read_layout_cursor_record_00602d10(cursor, nullptr)), 0x108);
  const auto p2 = field<std::uint32_t>(reinterpret_cast<void *>(read_layout_cursor_record_00602d10(cursor, nullptr)), 0x104);
  const auto p1 = read_layout_cursor_record_00602d10(cursor, nullptr);

  initialize_layout_control_00600170(
      control, nullptr, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15);

  field<void *const *>(control, 0) = layout_decimal_control_table_006f9570;
  const auto alloc_size = field<std::uint32_t>(control, 0x1AE) + 3u;
  void *buffer = nullptr;
  field<void *>(control, 0x2B1) = mem_allocate_005cfce4(&buffer, alloc_size) ? buffer : nullptr;
  return control;
}

// NR2003.exe 00602D20. The shared disposer runs before the original flag byte is read.
void *__fastcall
destroy_layout_decimal_control_00602d20(void *control, void *, std::uint32_t flags) {
  field<void *const *>(control, 0) = layout_decimal_control_table_006f9570;
  if (auto *buffer = field<void *>(control, 0x2B1)) {
    mem_free_005cfccc(buffer);
    field<void *>(control, 0x2B1) = nullptr;
  }
  dispose_layout_text_control_00600680(control, nullptr);
  if (flags & 1u) {
    mem_free_005cfccc(control);
  }
  return control;
}

// NR2003.exe 00601D20. Copy, normalize the decimal point, sync the edit buffer, then invalidate.
void __fastcall
set_layout_decimal_control_text_00601d20(void *control, void *, const char *source) {
  const auto max_length = field<std::int32_t>(control, 0x1AE);
  auto *destination = field<char *>(control, 0x1BA);
  copy_n_006c4b00(destination, source, static_cast<std::uint32_t>(max_length));
  destination[max_length] = '\0';

  if (!find_character_006c6190(source, '.')) {
    const auto length = static_cast<std::int32_t>(std::strlen(destination));
    if (length < max_length) {
      destination[length + 1] = '\0';
      destination[length] = destination[length - 1];
      destination[length - 1] = destination[length - 2];
      destination[length - 2] = '.';
    }
  }

  auto *edit_buffer = field<char *>(control, 0x1BE);
  std::strcpy(edit_buffer, destination);

  const auto final_length = static_cast<std::int32_t>(std::strlen(destination));
  field<std::int32_t>(control, 0x1B6) = final_length;
  field<std::int32_t>(control, 0x1B2) = final_length;
  if (field<std::uint8_t>(control, 9) != 0) {
    auto *sprite_holder = field<void **>(control, 0x27D);
    set_layout_text_sprite_cursor_00600020(*sprite_holder, nullptr, final_length);
  }
  auto *sprite_holder = field<void **>(control, 0x27D);
  trim_layout_text_sprite_005ffc90(*sprite_holder, nullptr);
  invoke<void>(control, 0x70);
}

// NR2003.exe 00601DE0. Omit dots and pad or trim relative to the last dot, not the first.
char *__fastcall layout_decimal_control_text_00601de0(void *control, void *) {
  const volatile char *source = field<char *>(control, 0x1BA);
  auto *const result = field<char *>(control, 0x2B1);
  volatile char *output = result;
  const volatile char *last_dot = nullptr;
  for (;;) {
    const auto c = *source;
    if (!c)
      break;
    if (c == '.')
      last_dot = source;
    else
      *output++ = c;
    ++source;
  }

  // Use distance 1 when the input has no dot.
  const auto distance = last_dot ? source - last_dot : 1;
  if (distance < 3) {
    for (auto n = distance; n < 3; ++n)
      *output++ = '0';
  } else if (distance > 3) {
    --output;
    for (auto n = distance; n > 3; --n)
      *output-- = '\0';
  }
  *output = '\0';
  return result;
}
} // namespace nr2003::menus
