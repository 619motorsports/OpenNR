#pragma once
#include "task_thread.h"

namespace nr2003::core {
void __cdecl release_foreground_track_session_00573bc0(void *, void *);
}

namespace nr2003::core::background_detail {
template <class T>
volatile T &background_field(std::uint8_t *base, unsigned offset) {
  return *reinterpret_cast<volatile T *>(base + offset);
}

// Main 005B6F60 / Server 005B6A70. Close the handles before unmapping the view.
inline void release_voice_state(std::uint8_t *state) {
  for (unsigned offset = 0x380; offset != 0x398; offset += 4)
    CloseHandle(background_field<HANDLE>(state, offset));
  UnmapViewOfFile(background_field<void *>(state, 0x398));

  constexpr unsigned fields[]{
      0x3c4, 0x3c8, 0x3d8, 0x3dc, 0x3d4, 0x3cc, 0x3d0,
      0x3a0, 0x3a4, 0x3b4, 0x3b8, 0x3b0, 0x3a8, 0x3ac,
      0x398, 0x380, 0x384, 0x388, 0x38c, 0x390, 0x394,
  };
  for (const auto offset : fields)
    background_field<std::uint32_t>(state, offset) = 0;
}

template <class Method>
Method foreground_method(void *object, unsigned offset) {
  auto *const table =
      background_field<std::uint8_t *>(static_cast<std::uint8_t *>(object), 0);
  return background_field<Method>(table, offset);
}

inline void release_foreground_object(void *object) {
  if (object)
    foreground_method<void(__thiscall *)(void *)>(object, 4)(object);
}

inline void release_foreground_slot(void *volatile &slot) {
  if (auto *const object = slot) {
    release_foreground_object(object);
    slot = nullptr;
  }
}

// Main 00573480 / Server 00572F90 hold the original range while callbacks run.
template <class Free>
void release_scene_objects(std::uint8_t *members, Free free) {
  auto &count = background_field<std::uint32_t>(members, 0);
  auto &table = background_field<std::uint8_t *>(members, 12);
  const auto size = count * 4u;
  auto *const entries = table;
  for (unsigned offset = 0; offset != size; offset += 4) {
    auto *const row = background_field<std::uint8_t *>(entries, offset);
    release_foreground_object(background_field<void *>(row, 0x10));
    release_foreground_object(background_field<void *>(row, 0x14));
    free(row);
  }
  if (auto *const allocation = size ? table : entries) {
    free(allocation);
    table = nullptr;
    count = 0;
    background_field<std::uint32_t>(members, 4) = 0;
  }
}

// Main 00585510 / Server 00585020 clear the marks, then skip markers set by a
// release.
inline void reset_scene_driver_slots(std::uint8_t *rows, std::uint8_t *flags) {
  for (unsigned offset = 0x20; offset != 0x40; offset += 4)
    background_field<std::uint32_t>(flags, offset) = 0;
  auto &count = background_field<std::int32_t>(flags, 0x40);
  for (std::int32_t index = 0; index != 32; ++index, rows += 0x20a) {
    if (background_field<std::uint8_t>(flags, 0x20 + index))
      continue;
    auto &active = background_field<std::uint8_t>(flags, index);
    if (active)
      release_foreground_slot(background_field<void *>(rows, 0x18));
    active = 0;
    if (count > index)
      count = index;
  }
}

// Main 00525870 / Server 00525380 visit both banks in each of 11 model groups.
inline void release_track_model_banks(std::uint8_t *bank, std::uint8_t *last) {
  for (unsigned index = 0; index != 11; ++index, bank += 0x370) {
    constexpr unsigned roots[]{0x40, 0x116};
    for (auto root : roots) {
      for (unsigned offset = root + 4; offset != root + 0xc4; offset += 4) {
        auto &slot = background_field<void *>(bank, offset);
        release_foreground_object(slot);
        slot = nullptr;
      }
      auto &owner = background_field<void *>(bank, root);
      release_foreground_object(owner);
      owner = nullptr;
      for (unsigned offset = root + 0xc4; offset != root + 0xd4; offset += 4)
        background_field<std::uint32_t>(bank, offset) = 0;
    }
  }
  auto &owner = background_field<void *>(last, 0);
  release_foreground_object(owner);
  owner = nullptr;
}

// 0042B0C0 closes the class view and leaves borrowed slots intact.
inline void release_class_view(std::uint8_t *view, std::uint8_t *scene) {
  if (background_field<std::uint32_t>(view, 0x64)) {
    if (auto *const owner = background_field<void *>(scene, 0))
      foreground_method<void(__thiscall *)(void *, std::uint32_t)>(owner, 0x24)(
          owner, 0);
  }
  for (unsigned offset = 0x2a8; offset != 0x2b8; offset += 4) {
    release_foreground_object(background_field<void *>(view, offset + 0x20));
    release_foreground_object(background_field<void *>(view, offset));
  }
  constexpr unsigned cleared[]{0x68, 0x10, 0x14};
  for (unsigned offset : cleared) {
    auto &slot = background_field<void *>(view, offset);
    release_foreground_object(slot);
    slot = nullptr;
  }
  release_foreground_object(background_field<void *>(view, 4));
  release_foreground_object(background_field<void *>(view, 8));
  release_foreground_object(background_field<void *>(view, 0x18));
  background_field<void *>(view, 0x18) = nullptr;
  background_field<void *>(view, 4) = nullptr;
}

inline void release_class_resource(void *object) {
  auto &refs =
      background_field<std::uint32_t>(static_cast<std::uint8_t *>(object), 4);
  const auto remaining = refs - 1u;
  refs = remaining;
  if (static_cast<std::int32_t>(remaining) <= 0)
    foreground_method<void(__thiscall *)(void *, unsigned)>(object, 0)(object,
                                                                       1);
}

// 0042AF60 reads the current count again after each release.
inline void release_class_resources(std::uint8_t *first, std::uint8_t *second,
                                    std::uint8_t *counts) {
  auto &count = background_field<std::int32_t>(counts, 0);
  auto release_list = [&](std::uint8_t *rows) {
    for (std::int32_t index = 0; index < count; ++index) {
      auto &slot =
          background_field<void *>(rows, static_cast<unsigned>(index) * 4u);
      if (auto *const object = slot)
        release_class_resource(object);
      slot = nullptr;
    }
  };
  release_list(first);
  release_list(second);
  auto *const first_owner = background_field<void *>(counts, 4);
  count = 0;
  if (first_owner)
    release_class_resource(first_owner);
  auto *const second_owner = background_field<void *>(counts, 12);
  background_field<void *>(counts, 4) = nullptr;
  if (second_owner)
    release_class_resource(second_owner);
  auto *const third_owner = background_field<void *>(counts, 8);
  background_field<void *>(counts, 12) = nullptr;
  if (third_owner)
    release_class_resource(third_owner);
  auto *const fourth_owner = background_field<void *>(counts, 16);
  background_field<void *>(counts, 8) = nullptr;
  if (fourth_owner)
    release_class_resource(fourth_owner);
  background_field<void *>(counts, 16) = nullptr;
}

// Main 00574960 / Server 00574470 defer six owners while the view is locked.
inline void remove_foreground_driver(std::uint8_t *row, unsigned index,
                                     bool locked, std::uint8_t *deferred,
                                     volatile std::uint32_t &count) {
  auto *const owners = row + 0xb6;
  if (locked) {
    const auto destination = count;
    auto *const request = deferred + destination * 28u;
    background_field<std::uint32_t>(request, 0) =
        background_field<std::uint32_t>(owners, 0);
    count = destination + 1u;
    for (unsigned offset = 4; offset != 24; offset += 4)
      background_field<std::uint32_t>(request, offset) =
          background_field<std::uint32_t>(owners, offset);
    background_field<std::uint32_t>(request, 24) = index;
  } else {
    for (unsigned offset = 0; offset != 24; offset += 4)
      release_foreground_object(background_field<void *>(owners, offset));
    const auto driver = [row]() -> std::uint8_t * {
      return (background_field<std::uint8_t>(row, 0) ||
              background_field<std::uint8_t>(row, 1))
                 ? row + 7
                 : nullptr;
    };
    background_field<std::uint8_t>(row, 3) =
        driver() && background_field<std::uint32_t>(driver(), 0x94);
    background_field<std::uint8_t>(row, 2) = 1;
    background_field<std::uint8_t>(row, 4) = 0;
    background_field<std::uint8_t>(row, 5) = 0;
  }
  constexpr unsigned cleared[]{20, 16, 12, 0, 4, 8};
  for (unsigned offset : cleared)
    background_field<void *>(owners, offset) = nullptr;
}
} // namespace nr2003::core::background_detail

namespace nr2003::core {

bool __cdecl foreground_running_005f7c80();
bool __cdecl clock_smash_pending_005f7c20();
void __cdecl clear_clock_smash_005f7c40();
std::int32_t __cdecl task_signal_pending_005f8f5c(volatile LONG *);
std::uint64_t __cdecl expected_task_wake_005f7ff0();
std::uint32_t __cdecl game_control_word_005676f0();
void __cdecl reset_game_control_word_00567704(std::uint32_t rounding,
                                              std::uint32_t precision);
bool check_game_background_signals();

extern char game_background_begin_text_0074deb8[];
extern char game_background_end_text_0074debc[];
extern std::uint8_t game_background_wake_00c06d32[];
extern std::uint8_t *volatile game_background_context_00c08194;
extern void(__cdecl *volatile game_background_bind_queue_0074daf8)(
    std::uint32_t, void *, ...);
void __cdecl initialize_game_background_0055d0e0();
void __cdecl reset_game_background_clock_0055d060();
std::int32_t __cdecl game_background_phase_0055a5a0();
const void *__cdecl active_background_player_packet_0055ab40();
std::uint8_t *__cdecl refresh_connection_quality_0055ac50();
void __cdecl set_game_wake_0055a620(std::uint64_t);
std::uint64_t __cdecl game_wake_0055a640();
void __cdecl drain_task_updates_005f8ec0();
void __cdecl update_game_session_0057abc0();
void __cdecl update_game_background_0055c830();
void __cdecl update_game_background_views_005743f0();
struct BackgroundFirstObject {
  void __thiscall update_0053ab70();
  void __thiscall update_0053add0();
};
struct BackgroundSecondObject {
  void __thiscall update_0053c440();
};
BackgroundFirstObject *__cdecl background_first_object_00538b00();
BackgroundSecondObject *__cdecl background_second_object_00538b10();
void __cdecl publish_game_background_0055d390();
void __cdecl update_game_states_0059b650();
void __cdecl close_game_background_0055d430();
std::int32_t __cdecl set_game_background_index_0055ab30(std::int32_t);
void __cdecl set_game_background_phase_0055a4f0(std::int32_t);

} // namespace nr2003::core

namespace nr2003::server {

std::uint64_t __cdecl game_wake_0055a150();
std::int32_t __cdecl background_track_key_0055a200();

} // namespace nr2003::server
