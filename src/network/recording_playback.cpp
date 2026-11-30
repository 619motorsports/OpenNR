#if !defined(NR2003_EXTENDED_X87)
#error This unit requires the extended x87 compiler rule.
#endif
#include "recording_playback.h"
#include "core/background_configuration_file.h"
#include "core/crt_startup.h"
#include "core/game_server_track_extended.h"
#include "core/game_server_track_initialize.h"
#include "core/startup_ratios.h"
#include "core/task_scheduler.h"
#include "core/vehicle_state_startup.h"
#include "core/x87_trig.h"
#include "driving_view_configuration.h"
#include "menus/menu_voice_lifecycle.h"
#include "physics/pit_lane_query.h"
#include "physics/track_coordinates.h"
#include "recording_handler_startup.h"
#include "recording_lifecycle.h"
#include "recording_playback_reset.h"
#include "recording_replay_effects.h"
#include "replay_observer_shared.h"
#include "session_activation.h"
#include "socket_service.h"
#include <atomic>

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384,
              "x87 extended format required");

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
// This address returns ST0 despite its integer-only declaration in the reaction
// bindings.
long double __cdecl incident_track_wrap(std::uint32_t, std::uint32_t) __asm__(
    "?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z");
} // namespace nr2003::core

namespace nr2003::network {
extern "C" {
__declspec(dllimport) extern void(__cdecl *volatile clrDebugWin)();
__declspec(dllimport) extern void(__cdecl *volatile XYdprintf)(std::uint32_t,
                                                               std::uint32_t,
                                                               const char *,
                                                               ...);
}

// NR2003.exe 005ACFE0..005AD029. RTS exports both callback slots as data.
__declspec(noinline) void __cdecl recording_callback_005acfe0(std::uint32_t,
                                                              std::uint32_t,
                                                              void *,
                                                              std::uint32_t) {
  auto *const homes = reinterpret_cast<const char *const volatile *>(
      static_cast<const unsigned char *>(__builtin_frame_address(0)) + 8);
  auto &clear = recording_byte(
      reinterpret_cast<std::uintptr_t>(recording_descriptor_00e73430) + 0x70u);
  auto &row = recording_word(recording_descriptor_00e73430 + 0x6cu);
  if (clear != 0) {
    clrDebugWin();
    clear = 0;
  }
  const auto *text = homes[2];
  const auto index = row;
  std::atomic_signal_fence(std::memory_order_seq_cst);
  const auto print = XYdprintf;
  print(0, index, text);
  const auto next = row + 1u;
  row = next;
  if (static_cast<std::int32_t>(next) > 23)
    row = 0;
}

extern std::uint8_t recording_sound_pool_00bf8d68[];

namespace {
constexpr std::uint32_t stationary_velocity_006f5a98[3]{};

// Main 005573F0: this exit callback only returns.
void __cdecl finish_recorded_sound_pool_005573f0() {}

// Main 00557530..0055755C. Retire the node before returning it to the free
// list.
void __cdecl release_recorded_sound_00557530(void *node) {
  const auto address = reinterpret_cast<std::uintptr_t>(node);
  const auto finish = recording_word(reinterpret_cast<void *>(address + 0x58u));
  if (finish != 0)
    reinterpret_cast<void(__cdecl *)()>(finish)();
  recording_word(node) = recording_word(recording_sound_pool_00bf8d68);
  recording_word(recording_sound_pool_00bf8d68) = address;
}
} // namespace

// Main 00557480..00557523. The position argument also holds the temporary
// voice.
__declspec(noinline) std::uint32_t __cdecl play_recorded_sound_00557480(
    std::uint32_t, const void *, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
  const auto slot = recording_word(recording_sound_pool_00bf8d68);
  if (slot == 0)
    return 0;
  recording_word(recording_sound_pool_00bf8d68) =
      recording_word(reinterpret_cast<void *>(slot));
  auto *const homes = reinterpret_cast<std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  auto *const node = reinterpret_cast<void *>(slot);
  const auto position = recording_word(homes + 1);
  if (position != 0) {
    core::write_track_position_005f58d0(
        node, reinterpret_cast<const void *>(position));
    core::write_track_velocity_005f59f0(node, stationary_velocity_006f5a98);
  }
  const auto finish = recording_word(homes + 8);
  const auto flags = recording_word(homes + 9);
  recording_word(reinterpret_cast<void *>(slot + 0x58u)) = finish;
  const auto arg6 = recording_word(homes + 5);
  const auto arg5 = recording_word(homes + 4);
  const auto arg4 = recording_word(homes + 3);
  const auto arg3 = recording_word(homes + 2);
  const auto resource = recording_word(homes);
  menus::create_menu_voice_holder_004ed0d0(
      reinterpret_cast<void **>(homes + 1), nullptr, resource,
      position == 0 ? 0 : slot, arg3, arg4, arg5, arg6, flags,
      reinterpret_cast<std::uintptr_t>(&release_recorded_sound_00557530), slot,
      0);
  const auto voice = recording_word(homes + 1);
  if (voice != 0) {
    const auto output = recording_word(homes + 6);
    const auto channel = recording_word(homes + 7);
    recording_word(reinterpret_cast<void *>(voice + 0x34u)) = output;
    const auto current = recording_word(homes + 1);
    recording_word(reinterpret_cast<void *>(current + 0x38u)) = channel;
  }
  release_session_object_holder_004ed160(reinterpret_cast<void **>(homes + 1));
  return voice != 0;
}

// Main 00557380, 00557390..005573D4 and 005573E0..005573EB. Table slot
// 0071D6F8.
void __cdecl start_recorded_sound_pool_00557380() {
  auto *const pool = recording_sound_pool_00bf8d68;
  auto cursor = reinterpret_cast<std::uintptr_t>(pool) + 0x10u;
  const auto end = cursor + 25u * 0x5cu;
  auto stride = 0x5cu;
  recording_word(pool + 4) = cursor;
  recording_word(pool + 8) = 25u * stride;
  recording_word(pool + 12) = stride;
  do {
    recording_word(reinterpret_cast<void *>(cursor)) = cursor + stride;
    stride = recording_word(pool + 12);
    cursor += stride;
  } while (cursor < end);
  recording_word(reinterpret_cast<void *>(cursor - stride)) = 0;
  recording_word(pool) = recording_word(pool + 4);
  core::register_exit_006c4f40(finish_recorded_sound_pool_005573f0);
}

// Main 00523DE0..00523F78. Copy the frame, then blend the planar pose if
// requested.
__declspec(noinline) void __cdecl set_recorded_frame_row_00523de0(
    void *row, const void *, const void *, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
  auto *const homes = reinterpret_cast<std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  auto *const output = static_cast<std::uint8_t *>(row);
  const auto *state =
      reinterpret_cast<const std::uint8_t *>(recording_word(homes + 1));
  recording_word(output) = 0;
  if (state == nullptr)
    return;
  const auto *frame =
      reinterpret_cast<const std::uint8_t *>(recording_word(homes + 2));
  if (frame == nullptr)
    return;
  const auto selector = recording_word(homes + 9);
  const auto mask = 1u << (selector & 31u);
  const auto frame_modes = recording_word(state + 8);
  recording_word(output) = 1;
  if (((frame_modes >> 20) & mask) != 0)
    recording_word(output) = 3;
  if ((recording_word(state + 4) & 0x10000000u) != 0)
    recording_word(output) |= 4u;
  for (unsigned i = 0; i != 12; i += 4)
    recording_word(output + 4 + i) = recording_word(frame + i);
  recording_word(output + 0x10) = recording_word(homes + 3);
  for (unsigned i = 0; i != 12; i += 4)
    recording_word(output + 0x14 + i) = recording_word(frame + 0x24 + i);
  recording_word(output + 0x20) = recording_word(homes + 7);
  recording_word(output + 0x24) = recording_word(homes + 8);
  const auto low_mode = recording_word(state + 8) & 0xffu;
  recording_word(output + 0x30) = selector;
  recording_word(output + 0x2c) = low_mode;
  recording_word(output + 0x28) = 0;
  if ((recording_word(state + 12) & mask & 0xfffu) != 0)
    recording_word(output + 0x28) = 1;
  if (((recording_word(state + 12) >> 12) & mask & 0xfffu) != 0)
    recording_word(output + 0x28) |= 2u;

  const auto real = [](const void *field)->volatile float & {
    return *static_cast<volatile float *>(const_cast<void *>(field));
  };
  auto &factor = real(homes + 7);
  if (!(static_cast<long double>(factor) >
        real(&nr::physics::track_zero_006ea454)))
    return;
  long double inverse = real(&nr::physics::track_one_006e97d8);
  inverse -= factor;
  for (unsigned i = 0; i != 2; ++i) {
    auto &position = real(output + 4 + i * 4);
    const long double to = inverse * position;
    const long double from =
        static_cast<long double>(real(homes + 4 + i)) * factor;
    position = static_cast<float>(to + from);
  }
  const auto &turn = real(core::auxiliary_turn_006ee484);
  const auto &pi = real(core::track_frame_angle_006f4a4c);
  auto &base_angle = real(homes + 3);
  const long double lower = static_cast<long double>(base_angle) - pi;
  real(homes) = static_cast<float>(lower);
  long double angle = real(homes + 6);
  const long double rounded_lower = real(homes);
  while (angle < rounded_lower)
    angle += turn;
  const long double upper = static_cast<long double>(base_angle) + pi;
  while (angle > upper)
    angle -= turn;
  const long double base = inverse * base_angle;
  angle *= factor;
  real(output + 0x10) = static_cast<float>(base + angle);
}

namespace recording_extended_abi {
// Regcall passes ST0 and reads only the imported helper's EAX result.
std::uint32_t __attribute__((regcall)) ftol_low(long double) __asm__("__ftol");
} // namespace recording_extended_abi

namespace {
std::uint32_t live_transition_state() {
  const auto *transition = reinterpret_cast<const std::uint8_t *>(
      default_session_transition_0055a610());
  return recording_word(transition + 4);
}

std::uint32_t live_transition_model_index() {
  const auto *transition = reinterpret_cast<const std::uint8_t *>(
      default_session_transition_0055a610());
  const auto model = recording_word(transition + 0xc);
  return model != 0
             ? recording_word(reinterpret_cast<const void *>(model + 0x5b2u))
             : 0xffffffffu;
}

// Main 00502210..0050225D. Walk backward first and prefer its result on a tie.
std::uint32_t replay_record_index_00502210(std::uint32_t record) {
  if (record == 0)
    return 0;
  auto next = record;
  std::uint32_t steps = 0;
  do {
    if (next == 0)
      return recording_word(recording_record_count_00b8e586) - steps;
    ++steps;
    record = previous_record_00501ee0(record);
    next = next_controller_record_00501ea0(next);
  } while (record != 0);
  return steps - 1u;
}

void update_marker_seek_effects(std::int32_t direction) {
  std::uint32_t step_bits;
  __asm__ volatile("fildl %1; fmuls %2; fstps %0"
                   : "=m"(step_bits)
                   : "m"(direction),
                     "m"(recording_word(recording_initial_step_00b715c0))
                   : "st");
  update_replay_effects_00507c90(step_bits, 1);
}

// Main 00502260..00502457. Scan away from the requested record, then
// reconstruct the interval after the last eligible marker in reverse.
// Keep the four cdecl stack homes even under internal argument elimination.
__attribute__((used, noinline)) void __cdecl
seek_playback_marker_00502260(std::uint32_t, std::uint32_t, std::uint32_t,
                              std::uint32_t) {
  auto *const homes = reinterpret_cast<std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  auto &pending = recording_byte(
      reinterpret_cast<std::uintptr_t>(recording_pending_00b8e5b3));
  auto &playing = recording_word(&nr::physics::default_model_enabled_00b8e59a);
  auto &cursor = recording_word(recording_playback_cursor_00b8e59e);
  auto &speed = recording_word(recording_speed_00b8e5aa);
  auto &reciprocal = recording_byte(
      reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae));
  auto &countdown = recording_word(recording_countdown_00b8e5a6);
  recording_byte(
      reinterpret_cast<std::uintptr_t>(recording_configuration_00b8e921)) = 0;
  pending = 1;
  clear_recorded_seek_effects_00507890();

  auto remaining = recording_word(homes);
  const auto index = recording_word(homes + 2);
  const auto count = recording_word(recording_record_count_00b8e586);
  const auto target = remaining + index;
  const std::int32_t direction =
      static_cast<std::int32_t>(target) > static_cast<std::int32_t>(count) &&
              static_cast<std::int32_t>(target - count) <
                  static_cast<std::int32_t>(index)
          ? -1
          : 1;
  auto current = recording_word(homes + 1);
  playing = 1;
  speed = static_cast<std::uint32_t>(direction);
  reciprocal = 0;
  cursor = current;
  recording_word(recording_playback_remaining_00b8e5a2) = index;
  countdown = 0xffffffffu;
  if (current != 0) {
    const bool advanced = advance_controller_playback_00503480(0);
    current = cursor;
    if (!advanced)
      speed = 0;
  }

  std::uint32_t retained = 0;
  auto active_speed = speed;
  while (active_speed != 0 && static_cast<std::int32_t>(remaining) > 0 &&
         current != 0) {
    update_marker_seek_effects(direction);
    if (!advance_controller_playback_00503480(direction)) {
      speed = 0;
      break;
    }
    if (recording_byte(reinterpret_cast<std::uintptr_t>(homes + 3)) == 0 &&
        (recording_byte(current + 6u) & 1u) != 0) {
      remaining = recording_word(homes);
      retained = 0;
    } else {
      ++retained;
    }
    active_speed = speed;
    current = cursor;
    --remaining;
  }

  clear_recorded_seek_effects_00507890();
  current = cursor;
  const auto reverse = -direction;
  playing = 1;
  recording_word(homes + 3) = static_cast<std::uint32_t>(reverse);
  speed = static_cast<std::uint32_t>(reverse);
  reciprocal = 0;
  countdown = 0xffffffffu;
  if (current != 0) {
    update_marker_seek_effects(
        static_cast<std::int32_t>(recording_word(homes + 3)));
    if (!advance_controller_playback_00503480(0))
      speed = 0;
  }
  while (retained != 0) {
    const auto reverse_speed = speed;
    --retained;
    if (reverse_speed == 0 || cursor == 0)
      break;
    update_marker_seek_effects(
        static_cast<std::int32_t>(recording_word(homes + 3)));
    if (!advance_controller_playback_00503480(reverse)) {
      speed = 0;
      break;
    }
  }

  clear_recorded_seek_effects_00507890();
  pending = 0;
  playing = 1;
  speed = 1;
  current = cursor;
  reciprocal = 0;
  countdown = 0xffffffffu;
  if (current != 0 && !advance_controller_playback_00503480(0))
    speed = 0;
}
} // namespace

// Main 00501F70..005020D1. Native reuses the incoming record word as the
// active-model iterator, while retaining the original record in EDI.
__declspec(noinline) void __cdecl
set_recording_position_00501f70(std::uint32_t, std::uint32_t, std::uint32_t) {
  auto *const homes = reinterpret_cast<std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  reset_recorded_state_005020e0(0);
  const auto record = recording_word(homes);
  if (record == 0)
    return;

  if (core::game_background_phase_0055a5a0() != 1) {
    bool save = core::game_background_request_0055a5c0() != 3 &&
                live_transition_state() != 0;
    if (!save && core::game_background_request_0055a5c0() == 3 &&
        live_transition_state() != 0) {
      const auto state = live_transition_state();
      if (state != replay_driving_view_00411520()) {
        save = true;
      } else {
        const auto index = live_transition_model_index();
        save = index != static_cast<std::uint32_t>(
                            core::selected_server_model_0055ab00());
      }
    }
    if (save) {
      recording_word(recording_model_pending_00b8e915) =
          live_transition_state();
      recording_word(recording_selected_model_00b8e919) =
          live_transition_model_index();
    }
    default_session_transition_0055a610()->set_linked_00568d10(0, 0, 0.0f);
  }
  const auto selected = recording_word(recording_selected_model_00b8e919);
  auto *const model = static_cast<std::int32_t>(selected) < 0
                          ? nullptr
                          : recorded_model_at_005aa360(selected);
  const auto state = recording_word(recording_model_pending_00b8e915);
  recording_transition_00503470()->set_00568e20(state != 0 ? state : 0x13u, 0,
                                                0.0f, model);

  auto index = recording_word(homes + 1);
  if (static_cast<std::int32_t>(index) < 0)
    index = replay_record_index_00502210(record);
  recording_word(homes) = 0;
  while (next_active_recorded_model_005aa650(reinterpret_cast<void **>(homes)))
    reset_model_packet_00563080(reinterpret_cast<void *>(recording_word(homes)),
                                1);
  seek_playback_marker_00502260(0x24, record, index, recording_word(homes + 2));
}

// Main 00502690..0050271A, 139 bytes. Keep all public homes live across the
// timing providers.
__declspec(noinline) void __cdecl
seek_recording_backward_00502690(std::uint32_t, std::uint32_t, float) {
  auto *incoming = reinterpret_cast<const volatile std::uint32_t *>(
      static_cast<const unsigned char *>(__builtin_frame_address(0)) + 8);
  const auto rate = task_rate_005f7c50();
  long double interval = static_cast<long double>(rate);
  interval = interval * *reinterpret_cast<const volatile float *>(incoming + 2);
  auto steps =
      static_cast<std::int32_t>(recording_extended_abi::ftol_low(interval));
  const auto count = recording_word(recording_record_count_00b8e586);
  if (steps >= static_cast<std::int32_t>(count)) {
    const auto oldest = recording_word(recording_oldest_00b70dbc);
    set_recording_position_00501f70(oldest, 0, 0);
    return;
  }
  auto current = incoming[0];
  auto index = incoming[1];
  std::uint32_t previous = 0;
  if (current != 0) {
    while (steps > 0) {
      previous = current;
      current = previous_record_00501ee0(current);
      --steps;
      --index;
      if (current == 0)
        break;
    }
  }
  if (current == 0) {
    current = previous;
    ++index;
  }
  set_recording_position_00501f70(current, index, 0);
}

// Main 00503480..00503694, 533 bytes. Float stores retain the native rounding
// boundaries.
__declspec(noinline) bool __cdecl
advance_controller_playback_00503480(std::int32_t) {
  auto *direction = reinterpret_cast<const volatile std::int32_t *>(
      static_cast<const unsigned char *>(__builtin_frame_address(0)) + 8);
  auto current = recording_word(recording_playback_cursor_00b8e59e);
  std::int32_t selected_direction;
  for (;;) {
    selected_direction = *direction;
    if (selected_direction > 0) {
      const auto next = next_controller_record_00501ea0(current);
      if (next == 0)
        return false;
      const auto old = recording_word(recording_playback_cursor_00b8e59e);
      if ((recording_byte(old + 6u) & 1u) != 0) {
        reset_recorded_state_005020e0(1);
        const auto fresh = recording_word(recording_playback_cursor_00b8e59e);
        const auto linked = (recording_byte(fresh + 6u) & 4u) == 0;
        auto *transition = recording_transition_00503470();
        const auto state =
            recording_word(reinterpret_cast<std::uint8_t *>(transition) + 4u);
        transition->set_linked_00568d10(state, linked, 0.1f);
      }
      recording_word(recording_playback_remaining_00b8e5a2) =
          recording_word(recording_playback_remaining_00b8e5a2) + 1u;
      current = next;
      recording_word(recording_playback_cursor_00b8e59e) = current;
    } else if (selected_direction < 0) {
      const auto previous = previous_record_00501ee0(current);
      if (previous == 0)
        return false;
      if ((recording_byte(previous + 6u) & 1u) != 0) {
        reset_recorded_state_005020e0(1);
        const auto linked = (recording_byte(previous + 6u) & 4u) == 0;
        auto *transition = recording_transition_00503470();
        const auto state =
            recording_word(reinterpret_cast<std::uint8_t *>(transition) + 4u);
        transition->set_linked_00568d10(state, linked, 0.1f);
      }
      recording_word(recording_playback_remaining_00b8e5a2) =
          recording_word(recording_playback_remaining_00b8e5a2) - 1u;
      current = previous;
      recording_word(recording_playback_cursor_00b8e59e) = current;
    }
    if (selected_direction == 0)
      break;
    if (current == 0)
      return false;
    if ((recording_byte(current + 6u) & 2u) == 0)
      break;
  }
  if (current == 0)
    return false;

  float time;
  const auto speed = recording_word(recording_speed_00b8e5aa);
  if (speed == 0) {
    const auto numerator = *direction;
    const float rounded =
        static_cast<float>(static_cast<long double>(numerator));
    const auto rate = task_rate_005f7c50();
    const long double divisor = static_cast<long double>(rate);
    time = static_cast<float>(static_cast<long double>(rounded) / divisor);
  } else {
    const auto reciprocal = recording_byte(
        reinterpret_cast<std::uintptr_t>(recording_reciprocal_00b8e5ae));
    const auto fresh_speed =
        static_cast<std::int32_t>(recording_word(recording_speed_00b8e5aa));
    long double value = static_cast<long double>(fresh_speed);
    if (reciprocal != 0) {
      const auto one = *static_cast<const volatile float *>(
          &nr::physics::track_one_006e97d8);
      value = static_cast<long double>(one) / value;
    }
    time = static_cast<float>(value);
  }
  const auto time_bits = __builtin_bit_cast(std::uint32_t, time);
  begin_recorded_step_005ab450(time_bits);
  current = recording_word(recording_playback_cursor_00b8e59e);
  const auto tick = recording_half(current + 4u) & 0x3ffu;
  auto remaining = static_cast<std::uint32_t>(recording_half(current)) - 8u;
  auto event = current + 8u;
  set_recorded_tick_005aa680(tick);
  const bool had_events = static_cast<std::int32_t>(remaining) > 0;
  while (static_cast<std::int32_t>(remaining) > 0) {
    if (event == recording_word(&recording_end_address_00b70db8))
      event = recording_word(&nr::physics::default_model_word_00b70db0);
    const auto kind = recording_half(event);
    if (has_recorded_handler_005ab230(kind)) {
      const auto length =
          static_cast<std::uint32_t>(recording_half(event + 2u)) - 4u;
      const auto current_kind = recording_half(event);
      const auto handler = recorded_handler_005ab350(current_kind);
      handler(current_kind, length, reinterpret_cast<void *>(event + 4u),
              time_bits);
    }
    const auto size_address = event + 2u;
    const auto padding = controller_event_alignment_005ad630(
        event + recording_half(size_address));
    const auto removed =
        static_cast<std::uint32_t>(recording_half(size_address)) + padding;
    const auto advanced =
        static_cast<std::uint32_t>(recording_half(size_address)) + padding;
    remaining -= removed;
    event += advanced;
  }
  if (had_events)
    selected_direction = *direction;
  end_recorded_step_005ab480(time_bits);
  update_recorded_models_00503700(selected_direction);
  update_recording_deadline_005036a0();
  return true;
}

// NR2003.exe 00507B90..00507BC8, 57 bytes. Read the wanted WORD only after
// first success.
__declspec(noinline) std::uint8_t __cdecl
find_recorded_effect_kind_00507b90(std::uint32_t *cursor, std::uint32_t) {
  if (next_recorded_effect_00508050(cursor) == 0)
    return 0;
  auto *homes = reinterpret_cast<volatile std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  const auto wanted =
      recording_half(reinterpret_cast<std::uintptr_t>(homes + 1));
  for (;;) {
    const auto current = recording_word(cursor);
    const auto descriptor =
        recording_word(reinterpret_cast<void *>(current + 4u));
    if (recording_half(descriptor) == wanted)
      return 1;
    if (next_recorded_effect_00508050(cursor) == 0)
      return 0;
  }
}

// NR2003.exe 00508600..0050863A, 59 bytes. Zero the real output before the
// first real next.
__declspec(noinline) std::uint8_t __cdecl
find_recorded_resource_00508600(std::uint32_t *cursor, std::uint32_t) {
  recording_word(cursor) = 0;
  if (next_recorded_resource_005086b0(cursor) == 0)
    return 0;
  auto *homes = reinterpret_cast<volatile std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  const auto wanted = homes[1];
  for (;;) {
    const auto current = recording_word(cursor);
    if (recording_word(reinterpret_cast<void *>(current + 4u)) == wanted)
      return 1;
    if (next_recorded_resource_005086b0(cursor) == 0)
      return 0;
  }
}
} // namespace nr2003::network

namespace nr2003::network {
namespace {
void *effect_pointer(std::uint32_t address) {
  return reinterpret_cast<void *>(address);
}
} // namespace

// NR2003.exe 00507A90..00507AD6, 71 bytes. Clear the native private holder
// before reading arg1.
__declspec(noinline) void __cdecl
complete_recorded_effect_reference_00507a90(void *) {
  auto *home = reinterpret_cast<std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  std::uint32_t temporary;
  const auto holder = clear_session_object_holder_004ed0c0(
      reinterpret_cast<void **>(&temporary));
  const auto record = recording_word(home);
  const auto previous = recording_word(effect_pointer(record + 12u));
  if (previous != recording_word(effect_pointer(holder))) {
    if (previous != 0) {
      const auto count = recording_word(effect_pointer(previous + 4u)) - 1u;
      recording_word(effect_pointer(previous + 4u)) = count;
      if (count == 0) {
        const auto table = recording_word(effect_pointer(previous));
        const auto target = recording_word(effect_pointer(table));
        reinterpret_cast<void(__thiscall *)(void *, std::uint32_t)>(target)(
            effect_pointer(previous), 1);
      }
    }
    const auto replacement = recording_word(effect_pointer(holder));
    recording_word(effect_pointer(record + 12u)) = replacement;
    if (replacement != 0)
      recording_word(effect_pointer(replacement + 4u)) =
          recording_word(effect_pointer(replacement + 4u)) + 1u;
  }
  release_session_object_holder_004ed160(reinterpret_cast<void **>(&temporary));
}

// NR2003.exe 00507B40..00507B8E, 79 bytes. The real incoming arg1 home is the
// cleared holder.
__declspec(noinline) void __cdecl
release_recorded_effect_reference_00507b40(void *slot) {
  auto *home = reinterpret_cast<std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  const auto record = reinterpret_cast<std::uintptr_t>(slot);
  recording_word(effect_pointer(record)) = 0;
  recording_word(effect_pointer(record + 4u)) = 0;
  const auto holder =
      clear_session_object_holder_004ed0c0(reinterpret_cast<void **>(home));
  const auto previous = recording_word(effect_pointer(record + 12u));
  if (previous != recording_word(effect_pointer(holder))) {
    if (previous != 0) {
      const auto count = recording_word(effect_pointer(previous + 4u)) - 1u;
      recording_word(effect_pointer(previous + 4u)) = count;
      if (count == 0) {
        const auto table = recording_word(effect_pointer(previous));
        const auto target = recording_word(effect_pointer(table));
        reinterpret_cast<void(__thiscall *)(void *, std::uint32_t)>(target)(
            effect_pointer(previous), 1);
      }
    }
    const auto replacement = recording_word(effect_pointer(holder));
    recording_word(effect_pointer(record + 12u)) = replacement;
    if (replacement != 0)
      recording_word(effect_pointer(replacement + 4u)) =
          recording_word(effect_pointer(replacement + 4u)) + 1u;
  }
  release_session_object_holder_004ed160(reinterpret_cast<void **>(home));
}

// Main 00507AE0..00507B30. Read both argument homes once, after the first live
// slot.
__attribute__((used, noinline)) void __cdecl
remove_recording_range_00507ae0(std::uint32_t, std::uint32_t) {
  auto *const homes =
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8;
  std::uint32_t cursor = 0;
  if (next_recorded_effect_00508050(&cursor) == 0)
    return;
  const auto begin = recording_word(homes);
  const auto end = recording_word(homes + 4);
  do {
    const auto slot = recording_word(&cursor);
    const auto event = recording_word(effect_pointer(slot + 4u));
    if (event >= begin && event < end)
      release_recorded_effect_reference_00507b40(effect_pointer(slot));
  } while (next_recorded_effect_00508050(&cursor) != 0);
}

namespace {
constexpr auto *recording_resource_free_00b725f6 =
    core::main_zero_state_00761000 + (0x00b725f6u - 0x00761000u);

// Main 005085F0..005085F8. Keep the scheduler's two cdecl argument homes under
// the virtual tail jump.
__declspec(naked) void __cdecl
foreground_release_recorded_resource_005085f0(void *, void *) {
  __asm {
        mov ecx, dword ptr [esp + 8]
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 4]
  }
}

// Main 005085D0..005085E9. Use the scheduler even when the callback can run on
// this thread.
__attribute__((used, noinline)) std::uint32_t __cdecl
release_recorded_resource_005085d0(void *resource) {
  core::request_foreground_action_005f79a0(
      foreground_release_recorded_resource_005085f0, nullptr, resource);
  return 1;
}
} // namespace

// Main 005084F0..005085CB. Keep the end argument and the iterator cursor live
// across release.
__attribute__((used, noinline)) void __cdecl
remove_recording_events_005084f0(std::uint32_t, std::uint32_t) {
  auto *const homes =
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8;
  std::uint32_t cursor = 0;
  std::uint32_t previous = 0;
  if (next_recorded_resource_005086b0(&cursor) == 0)
    return;
  const auto begin = recording_word(homes);
  do {
    auto node = recording_word(&cursor);
    const auto event = recording_word(effect_pointer(node + 4u));
    if (event < begin || event >= recording_word(homes + 4)) {
      previous = node;
      continue;
    }

    const auto kind = recording_half(event);
    if (kind == 0x13u || kind == 0x14u) {
      const auto resource = recording_word(effect_pointer(node + 8u));
      if (resource != 0) {
        if (kind == 0x13u) {
          release_recorded_resource_005085d0(effect_pointer(resource));
          node = recording_word(&cursor);
        } else if (recording_word(effect_pointer(node + 12u)) == 0) {
          const auto table = recording_word(effect_pointer(resource));
          const auto target = recording_word(effect_pointer(table));
          reinterpret_cast<void(__thiscall *)(void *, std::uint32_t)>(target)(
              effect_pointer(resource), 1);
          node = recording_word(&cursor);
        }
        recording_word(effect_pointer(node + 8u)) = 0;
        node = recording_word(&cursor);
      }
    }

    recording_word(effect_pointer(node)) = 0;
    recording_word(effect_pointer(recording_word(&cursor) + 4u)) = 0;
    const auto next =
        recording_word(effect_pointer(recording_word(&cursor) + 0x10u));
    if (previous == 0)
      recording_word(recording_resource_head_00b725f2) = next;
    else
      recording_word(effect_pointer(previous + 0x10u)) = next;
    const auto removed = recording_word(&cursor);
    const auto free_head = recording_word(recording_resource_free_00b725f6);
    recording_word(effect_pointer(removed + 0x10u)) = free_head;
    recording_word(recording_resource_free_00b725f6) = recording_word(&cursor);
    recording_word(&cursor) = previous;
  } while (next_recorded_resource_005086b0(&cursor) != 0);
}
} // namespace nr2003::network

namespace nr2003::network {
// NR2003.exe 00508810..00508829, 26 bytes. Payload home precedes the fresh
// playback-cursor read.
__declspec(noinline) void __cdecl recording_callback_00508810(std::uint32_t,
                                                              std::uint32_t,
                                                              void *,
                                                              std::uint32_t) {
  auto *homes = reinterpret_cast<volatile std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  const auto payload = homes[2];
  const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
  (void)insert_recorded_effect_00507900(
      record_cursor, reinterpret_cast<void *>(payload - 4u), 0);
}

// NR2003.exe 00508830..00508849, 26 bytes.
__declspec(noinline) void __cdecl recording_callback_00508830(std::uint32_t,
                                                              std::uint32_t,
                                                              void *,
                                                              std::uint32_t) {
  auto *homes = reinterpret_cast<volatile std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  const auto payload = homes[2];
  const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
  (void)insert_recorded_effect_00507900(
      record_cursor, reinterpret_cast<void *>(payload - 4u), 0);
}

// NR2003.exe 00508850..00508869, 26 bytes.
__declspec(noinline) void __cdecl recording_callback_00508850(std::uint32_t,
                                                              std::uint32_t,
                                                              void *,
                                                              std::uint32_t) {
  auto *homes = reinterpret_cast<volatile std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  const auto payload = homes[2];
  const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
  (void)insert_recorded_effect_00507900(
      record_cursor, reinterpret_cast<void *>(payload - 4u), 0);
}

// NR2003.exe 00508AC0..00508AD9, 26 bytes.
__declspec(noinline) void __cdecl recording_callback_00508ac0(std::uint32_t,
                                                              std::uint32_t,
                                                              void *,
                                                              std::uint32_t) {
  auto *homes = reinterpret_cast<volatile std::uint32_t *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  const auto payload = homes[2];
  const auto record_cursor = recording_word(recording_playback_cursor_00b8e59e);
  (void)insert_recorded_effect_00507900(
      record_cursor, reinterpret_cast<void *>(payload - 4u), 0);
}
} // namespace nr2003::network

namespace nr2003::network {
void __cdecl prime_incident_damage_packets_005ad330();
void __cdecl clear_incident_damage_packets_005ad350();
bool __cdecl match_damage_incident_005ad370(std::uintptr_t, std::uint8_t,
                                            volatile std::uint32_t &);
bool __cdecl match_short_model_incident_005ad220(std::uintptr_t, std::uint32_t,
                                                 std::uintptr_t, std::uint32_t,
                                                 volatile std::uint32_t &);
bool __cdecl match_selected_incident_005ad150(std::uintptr_t, std::uintptr_t,
                                              volatile std::uint32_t &);

namespace {
using ReplayObserverMethod = void(__thiscall *)(void *);
constexpr float replay_normal_reverse_006f3fe4 = -0x1.fff2e4p-1f;
constexpr float replay_clock_margin_006f3fe8 = 0x1.a36e2ep-14f;
constexpr float replay_normal_forward_006f3fec = 0x1.fff2e4p-1f;
constexpr float incident_distance_conversion_006f3f98 =
    __builtin_bit_cast(float, 0x4051eb85u);
constexpr float incident_max_speed_006f3fdc =
    __builtin_bit_cast(float, 0x4800e800u);
constexpr float incident_time_conversion_006f3fe0 =
    __builtin_bit_cast(float, 0x3991a2b4u);
constexpr auto *replay_incident_observer_00b6fb38 =
    core::main_zero_state_00761000 + (0x00b6fb38u - 0x00761000u);

__forceinline void close_replay_observer(void *receiver) {
  const auto table = recording_word(receiver);
  const auto close = recording_word(reinterpret_cast<const void *>(table + 8u));
  reinterpret_cast<ReplayObserverMethod>(close)(receiver);
}

__forceinline void set_replay_observer_mode() {
  auto &marker_tail =
      static_cast<volatile std::uint8_t &>(recording_marker_cursor_00b8e5b5[3]);
  auto &marker = recording_word(recording_marker_skipped_00b8e5b4);
  const auto tail = marker_tail;
  const auto head = marker;
  set_recording_mode_00502b50(1);
  marker = head;
  marker_tail = tail;
}
} // namespace

// Main 00504D60 returns a full EAX flag; its predicate returns AL.
__declspec(noinline) std::uint32_t __cdecl scan_replay_records_00504d60(
    volatile std::uint32_t &result_record, volatile std::uint32_t &result_index,
    std::uint32_t &result_event, std::uint32_t record, std::uint32_t index,
    std::int32_t direction, replay_observer::Predicate accept, void *context,
    std::int32_t limit) {
  return replay_observer::scan(
      result_record, result_index, result_event, record, index, direction,
      accept, context, limit,
      recording_word(&nr::physics::default_model_word_00b70db0),
      recording_word(&recording_end_address_00b70db8),
      controller_event_alignment_005ad630, previous_record_00501ee0,
      next_controller_record_00501ea0);
}

namespace {

__declspec(noinline) void __thiscall
attach_replay_observer_00504e90(void *receiver, std::int32_t direction,
                                std::uint32_t limit) {
  replay_observer::attach(receiver, direction, limit,
                          recording_word(recording_playback_cursor_00b8e59e),
                          recording_word(recording_playback_remaining_00b8e5a2),
                          recording_word(recording_record_count_00b8e586),
                          recording_word(recording_observer_00b8e91d),
                          last_controller_record_00501f20);
}

__declspec(noinline) void __thiscall
detach_replay_observer_00504ee0(void *receiver) {
  replay_observer::detach(receiver,
                          recording_word(recording_observer_00b8e91d));
}

// Main 00500860 returns ST0, rereading the signed speed on the direct path.
__declspec(noinline) long double __cdecl replay_clock_multiplier_00500860() {
  if (static_cast<std::uint8_t>(nr::physics::check_default_model_00502460()) ==
      0)
    return core::binding_load_float(nr::physics::track_zero_006ea454);
  const auto speed = recording_word(recording_speed_00b8e5aa);
  if (speed == 0)
    return core::binding_load_float(nr::physics::track_zero_006ea454);
  long double value;
  if (recording_byte(reinterpret_cast<std::uintptr_t>(
          recording_reciprocal_00b8e5ae)) == 0) {
    __asm__ volatile("fildl %1"
                     : "=t"(value)
                     : "m"(recording_word(recording_speed_00b8e5aa)));
  } else {
    const auto adjusted =
        speed + (static_cast<std::int32_t>(speed) < 0 ? -1u : 1u);
    __asm__ volatile("fildl %1; fdivrs %2"
                     : "=t"(value)
                     : "m"(adjusted), "m"(nr::physics::track_one_006e97d8));
  }
  return value;
}

__declspec(noinline) bool __cdecl
match_replay_lap_00505610(std::uint32_t record, std::uint32_t event,
                          std::int32_t direction, void *context) {
  return replay_observer::match_lap(record, event, direction, context);
}

template <bool AboveSaved>
__forceinline bool
replay_clock_outside_margin(const volatile core::X87FloatBytes &saved) {
  const auto current = replay_clock_multiplier_00500860();
  unsigned short status;
  if constexpr (AboveSaved) {
    __asm__ volatile("flds %2; fadds %3; fcompp; fnstsw %%ax"
                     : "=a"(status)
                     : "t"(current), "m"(saved),
                       "m"(replay_clock_margin_006f3fe8)
                     : "st");
    return (status & 0x0500u) == 0x0100u;
  } else {
    __asm__ volatile("flds %2; fsubs %3; fcompp; fnstsw %%ax"
                     : "=a"(status)
                     : "t"(current), "m"(saved),
                       "m"(replay_clock_margin_006f3fe8)
                     : "st");
    return (status & 0x4100u) == 0;
  }
}

__declspec(noinline) void __thiscall
update_replay_lap_search_005053c0(void *receiver) {
  auto *const bytes = static_cast<std::uint8_t *>(receiver);
  auto &record = recording_word(bytes + 8u);
  auto &index = recording_word(bytes + 0xcu);
  const auto limit = static_cast<std::int32_t>(recording_word(bytes + 0x14u));
  const auto direction =
      static_cast<std::int32_t>(recording_word(bytes + 0x10u));
  const auto start_index = index;
  const auto start_record = record;
  std::uint32_t event;
  if (!scan_replay_records_00504d60(
          record, index, event, start_record, start_index, direction,
          match_replay_lap_00505610, bytes + 0x18u, limit)) {
    if (record != 0 || recording_word(bytes + 0x10u) != 0xffffffffu)
      return;
  }
  if (record == 0) {
    const auto oldest = recording_word(recording_oldest_00b70dbc);
    index = 0;
    record = oldest;
  }
  set_replay_observer_mode();

  const auto seek_direction =
      static_cast<std::int32_t>(recording_word(bytes + 0x10u));
  // The native event-out stack slot becomes the seek lead.
  auto &lead = recording_word(&event);
  lead = 0;
  if (seek_direction >= 0)
    lead = 0x3e4ccccdu;
  const auto lead_bits = lead;
  const auto seek_index = index;
  const auto seek_record = record;
  seek_recording_backward_00502690(seek_record, seek_index,
                                   __builtin_bit_cast(float, lead_bits));

  const auto &saved =
      *reinterpret_cast<const volatile core::X87FloatBytes *>(bytes + 0x21u);
  unsigned short sign;
  long double value;
  __asm__ volatile("flds %2; fcomps %3; flds %2; fnstsw %%ax"
                   : "=a"(sign), "=t"(value)
                   : "m"(saved), "m"(nr::physics::track_zero_006ea454));
  if ((sign & 0x4100u) == 0) {
    if (core::binding_compare_float(value, replay_normal_forward_006f3fec) ==
        core::X87Order::greater) {
      while (replay_clock_outside_margin<false>(saved))
        accelerate_replay_forward_00502a50();
    } else {
      while (replay_clock_outside_margin<true>(saved))
        slow_replay_005029a0();
    }
  } else if (core::binding_compare_float(value,
                                         nr::physics::track_zero_006ea454) ==
             core::X87Order::less) {
    accelerate_replay_reverse_00502ad0();
    unsigned short reverse;
    __asm__ volatile("flds %1; fcomps %2; fnstsw %%ax"
                     : "=a"(reverse)
                     : "m"(saved), "m"(replay_normal_reverse_006f3fe4)
                     : "st");
    if ((reverse & 0x0500u) == 0x0100u) {
      while (replay_clock_outside_margin<true>(saved))
        accelerate_replay_reverse_00502ad0();
    } else {
      while (replay_clock_outside_margin<false>(saved))
        slow_replay_005029a0();
    }
  } else {
    change_recording_playback_005024a0(0.0f, 0, 1);
  }
  close_replay_observer(receiver);
}

// Main 00508F20 is a single RET in the state-two slot.
__declspec(naked) void __thiscall update_replay_lap_terminal_00508f20(void *) {
  __asm { ret }
}

const ReplayObserverMethod replay_lap_methods_006f3fd0[]{
    update_replay_lap_search_005053c0,
    update_replay_lap_terminal_00508f20,
    detach_replay_observer_00504ee0,
};
static_assert(sizeof(replay_lap_methods_006f3fd0) == 0xcu);

struct IncidentScanContext {
  volatile std::uint32_t selected_packet, short_packets, short_size, model;
};

__declspec(noinline) bool __cdecl
match_replay_incident_005052f0(std::uint32_t, std::uint32_t event,
                               std::int32_t direction, void *context) {
  auto &observed = *static_cast<IncidentScanContext *>(context);
  const auto packet = event + 4u;
  switch (recording_half(event)) {
  case 1: {
    const auto previous = observed.selected_packet;
    if (previous &&
        match_selected_incident_005ad150(packet, previous, observed.model))
      return true;
    observed.selected_packet = packet;
    return false;
  }
  case 3: {
    const auto previous = observed.short_packets;
    const auto size =
        static_cast<std::uint32_t>(recording_half(event + 2u)) - 4u;
    if (previous && match_short_model_incident_005ad220(packet, size, previous,
                                                        observed.short_size,
                                                        observed.model))
      return true;
    observed.short_size = size;
    observed.short_packets = packet;
    return false;
  }
  case 0xa:
    return match_damage_incident_005ad370(packet, direction == -1,
                                          observed.model);
  default:
    return false;
  }
}

__forceinline volatile std::uint32_t &incident_word(std::uintptr_t model,
                                                    unsigned offset) {
  return recording_word(reinterpret_cast<const void *>(model + offset));
}

__forceinline void select_incident_model(std::uintptr_t model) {
  const auto state = recording_word(recording_transition_00b8e5bd + 4u);
  reinterpret_cast<SessionTransition *>(recording_transition_00b8e5bd)
      ->set_00568e20(state, 0, 0.0f, reinterpret_cast<void *>(model));
}

__declspec(noinline) void __thiscall
stop_replay_incident_search_00504fe0(void *receiver) {
  detach_replay_observer_00504ee0(receiver);
  clear_incident_damage_packets_005ad350();
}

__declspec(noinline) void __thiscall
find_replay_incident_00504ff0(void *receiver) {
  auto *const bytes = static_cast<std::uint8_t *>(receiver);
  IncidentScanContext observed{};
  auto &record = recording_word(bytes + 8u);
  auto &index = recording_word(bytes + 0xcu);
  const auto direction =
      static_cast<std::int32_t>(recording_word(bytes + 0x10u));
  const auto limit = static_cast<std::int32_t>(recording_word(bytes + 0x14u));
  const auto start_index = index;
  const auto start_record = record;
  std::uint32_t event;
  if (!scan_replay_records_00504d60(
          record, index, event, start_record, start_index, direction,
          match_replay_incident_005052f0, &observed, limit))
    return;
  recording_word(bytes + 0x18u) = observed.model;
  set_replay_observer_mode();
  const auto seek_index = index;
  const auto seek_record = record;
  seek_recording_backward_00502690(seek_record, seek_index, 5.0f);

  const auto model = recording_word(bytes + 0x18u);
  if (!incident_word(model, 4))
    return;
  select_incident_model(model);
  recording_word(recording_speed_00b8e5aa) = 1;
  recording_word(&nr::physics::default_model_enabled_00b8e59a) = 1;
  recording_word(bytes + 4u) = 2;
}

__forceinline float incident_track_gap(std::uint32_t first,
                                       std::uint32_t second) {
  float gap;
  core::binding_store_float(&gap, core::incident_track_wrap(first, second));
  return __builtin_bit_cast(float, __builtin_bit_cast(std::uint32_t, gap) &
                                       0x7fffffffu);
}

__forceinline bool incident_below_speed(std::uint32_t speed,
                                        const volatile float &feet_per_hour) {
  const auto threshold = core::binding_multiply_float(
      core::binding_divide_float(core::binding_load_float(feet_per_hour),
                                 incident_distance_conversion_006f3f98),
      incident_time_conversion_006f3fe0);
  const auto speed_float = __builtin_bit_cast(float, speed);
  return core::binding_compare_float(threshold, speed_float) ==
         core::X87Order::greater;
}

__forceinline std::uint32_t incident_link_distance(std::uint32_t link) {
  const auto model = link ? link - 4u : 0u;
  return incident_word(incident_word(model, 0x5aeu), 0x3cu);
}

__declspec(noinline) void __thiscall
finish_replay_incident_search_005050c0(void *receiver) {
  auto *const bytes = static_cast<std::uint8_t *>(receiver);
  const auto model = recording_word(bytes + 0x18u);
  auto &distance = recording_word(bytes + 0x1cu);
  auto &elapsed = recording_word(bytes + 0x20u);
  auto &slow_elapsed = recording_word(bytes + 0x24u);
  std::uint32_t speed = 0;
  if (incident_word(model, 4)) {
    const auto position = incident_word(model, 0x5aeu);
    speed = incident_word(position, 0x44u);
    distance = incident_word(position, 0x3cu);
    ++elapsed;
    if (incident_below_speed(speed, core::startup_ratio_006e97e0))
      ++slow_elapsed;
    else
      slow_elapsed = 0;
  }

  const auto primary_link = incident_word(model, 4);
  std::uint32_t chosen = 0;
  if (primary_link) {
    const auto elapsed_ticks = static_cast<std::int32_t>(elapsed);
    if (elapsed_ticks <
        static_cast<std::int32_t>(recording_word(bytes + 0x28u)))
      return;
    if (static_cast<std::int32_t>(slow_elapsed) <=
        static_cast<std::int32_t>(recording_word(bytes + 0x2cu))) {
      if (elapsed_ticks <=
          static_cast<std::int32_t>(recording_word(bytes + 0x30u)))
        return;
      if (!incident_below_speed(speed, incident_max_speed_006f3fdc)) {
        close_replay_observer(receiver);
        return;
      }
    }
    const auto primary =
        incident_word(incident_word(primary_link, 0x5aau), 0x3cu);
    const auto secondary = incident_link_distance(incident_word(model, 8));
    const auto first_gap = incident_track_gap(primary, distance);
    const auto second_gap = incident_track_gap(distance, secondary);
    unsigned short status;
    __asm__ volatile("flds %1; flds %2; fcompp; fnstsw %%ax"
                     : "=a"(status)
                     : "m"(first_gap), "m"(second_gap)
                     : "st", "st(1)");
    const auto current = recording_word(bytes + 0x18u);
    const auto link = incident_word(current, (status & 0x4100u) == 0 ? 4u : 8u);
    if (link)
      chosen = link - 4u;
  } else {
    void *candidate = nullptr;
    float best = -1.0f;
    while (next_active_recorded_model_005aa650(&candidate)) {
      const auto active = reinterpret_cast<std::uintptr_t>(candidate);
      if (!incident_word(active, 4))
        continue;
      const auto linked = incident_link_distance(incident_word(active, 8));
      const auto gap = incident_track_gap(distance, linked);
      if (!chosen ||
          core::binding_compare_float(core::binding_load_float(gap), best) ==
              core::X87Order::less) {
        best = gap;
        chosen = reinterpret_cast<std::uintptr_t>(candidate);
      }
    }
  }
  if (chosen)
    select_incident_model(chosen);
  close_replay_observer(receiver);
}

const ReplayObserverMethod replay_incident_methods_006f3fc4[]{
    find_replay_incident_00504ff0,
    finish_replay_incident_search_005050c0,
    stop_replay_incident_search_00504fe0,
};
static_assert(sizeof(replay_incident_methods_006f3fc4) == 0xcu);
} // namespace

void __cdecl initialize_replay_lap_observer_00500390() {
  recording_word(core::main_zero_state_00761000 + (0x00b6fad0u - 0x00761000u)) =
      reinterpret_cast<std::uintptr_t>(replay_lap_methods_006f3fd0);
}

// ECX holds the receiver; the three explicit stack arguments are callee-popped.
__declspec(noinline) void __fastcall
start_replay_lap_search_00505390(void *receiver, void *, std::int32_t,
                                 std::int32_t, std::uint32_t) {
  auto *const homes = reinterpret_cast<const volatile std::uint32_t *>(
      static_cast<const std::uint8_t *>(__builtin_frame_address(0)) + 8);
  attach_replay_observer_00504e90(receiver, static_cast<std::int32_t>(homes[0]),
                                  0x800);
  const auto lap = homes[1];
  const auto elapsed = homes[2];
  auto *const bytes = static_cast<std::uint8_t *>(receiver);
  recording_word(bytes + 0x18u) = lap;
  recording_word(bytes + 0x1cu) = elapsed;
  static_cast<volatile std::uint8_t &>(bytes[0x20]) = 0;
  core::binding_store_float(bytes + 0x21u, replay_clock_multiplier_00500860());
}

void __cdecl initialize_replay_incident_observer_00500370() {
  recording_word(replay_incident_observer_00b6fb38) =
      reinterpret_cast<std::uintptr_t>(replay_incident_methods_006f3fc4);
}

// Main 00504F80 uses three independent task-rate reads and primes the table
// after attaching.
__declspec(noinline) void __fastcall
start_replay_incident_search_00504f80(void *receiver, void *,
                                      std::int32_t direction) {
  attach_replay_observer_00504e90(receiver, direction, 0x438);
  auto *const bytes = static_cast<std::uint8_t *>(receiver);
  recording_word(bytes + 0x1cu) = 0xbf800000u;
  recording_word(bytes + 0x20u) = 0;
  recording_word(bytes + 0x24u) = 0;
  recording_word(bytes + 0x28u) =
      static_cast<std::uint32_t>(task_rate_005f7c50()) * 15u;
  recording_word(bytes + 0x2cu) =
      static_cast<std::uint32_t>(task_rate_005f7c50()) * 5u;
  recording_word(bytes + 0x30u) =
      static_cast<std::uint32_t>(task_rate_005f7c50()) * 25u;
  prime_incident_damage_packets_005ad330();
}

void __cdecl seek_replay_incident_forward_00504f40() {
  notify_recording_observer_00504f30();
  start_replay_incident_search_00504f80(replay_incident_observer_00b6fb38,
                                        nullptr, 1);
}

void __cdecl seek_replay_incident_backward_00504f60() {
  notify_recording_observer_00504f30();
  start_replay_incident_search_00504f80(replay_incident_observer_00b6fb38,
                                        nullptr, -1);
}
} // namespace nr2003::network
