#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "../graphics/main_model_render_selection.h"
#include "../network/communication.h"
#include "../network/context_protected_values.h"
#include "../network/context_protocol.h"
#include "../network/model_auxiliary_math.h"
#include "../network/record_bank_insertion.h"
#include "../network/record_controller_finish.h"
#include "../network/session_protected_double.h"
#include "../physics/pit_lane_query.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_frame.h"
#include "../physics/track_initialization.h"
#include "../physics/track_path_startup_state.h"
#include "crt_floor.h"
#include "game_main.h"
#include "game_server_frame_decode.h"
#include "game_server_session_step.h"
#include "game_server_status_packets.h"
#include "game_server_track_initialize.h"
#include "task_scheduler.h"
#include "x87_integer.h"
#include "x87_trig.h"

#if defined(NR2003_SERVER_FRAME_POSITION)
#include "menus/audio_tick.h"
#include "recorded_model_activation.h"
#include "short_model_decode.h"
#endif
#if defined(NR2003_SERVER_FRAME_POSITION)
#include "session_model_geometry.h"
#else
#include "../physics/model_initialize.h"
#include "game_server_track_reactions.h"
#include "vehicle_state_startup.h"
#endif

#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__))
#error Track velocity requires the Clang i386 extended precision rule.
#endif
#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

namespace nr2003 {
#if defined(NR2003_SERVER_FRAME_POSITION)
namespace server {
void __cdecl derive_controller_coefficients(void *, const void *);
void __cdecl build_controller_response(void *, const void *);
void __cdecl build_corrected_controller_response(void *, const void *);
bool __cdecl in_background_005f8380();
std::int32_t __cdecl race_mode_005094c0();
std::int32_t __cdecl race_phase_00544970();
std::uint8_t *__cdecl background_recorder_00538630();
double __cdecl crt_ceil_006c4c1e(double);
double __cdecl crt_floor_006c4b4f(double);
std::uint32_t __cdecl server_simulation_tick_00546350();
std::uint32_t __cdecl count10_005ce6c0(std::uint32_t);
void __cdecl write_track_position_005f53e0(void *, const void *);
std::uint32_t __cdecl set_track_velocity_005f55d0(std::uint32_t, const void *,
                                                  const void *);
extern std::uint8_t server_zero_state_00760000[0x84f000];
} // namespace server
#else
namespace core {
void __cdecl derive_controller_coefficients(void *, const void *);
void __cdecl build_controller_response(void *, const void *);
void __cdecl build_corrected_controller_response(void *, const void *);
} // namespace core
#endif

namespace {
using ControllerWord = std::uint32_t;
using Byte = std::uint8_t;

template <class T = ControllerWord>
volatile T &controller_field(const void *base, unsigned offset = 0) {
#ifdef _WIN32
  struct [[gnu::packed, gnu::may_alias]] Cell {
#else
  struct [[gnu::may_alias]] Cell {
#endif
    T value;
  };
  return reinterpret_cast<volatile Cell *>(
             reinterpret_cast<std::uintptr_t>(base) + offset)
      ->value;
}

template <bool Subtract>
__forceinline void
store_pit_motion_lane(void *destination, const volatile ControllerWord &first,
                      const volatile float &first_coefficient,
                      const volatile ControllerWord &second,
                      const volatile float &second_coefficient) {
  const long double first_prod =
      static_cast<long double>(
          __builtin_bit_cast(float, static_cast<ControllerWord>(first))) *
      first_coefficient;
  const long double second_prod =
      static_cast<long double>(
          __builtin_bit_cast(float, static_cast<ControllerWord>(second))) *
      second_coefficient;
  controller_field<float>(destination) = static_cast<float>(
      Subtract ? (first_prod - second_prod) : (first_prod + second_prod));
}

template <bool CounterRotate>
__forceinline void rotate_pit_motion_components(const void *car, void *dst_a,
                                                void *dst_b, ControllerWord a,
                                                ControllerWord b) {
  const auto &diagonal = controller_field<float>(car, 0x1aa2);
  const auto &cross = controller_field<float>(car, 0x1a9e);
  store_pit_motion_lane<CounterRotate>(dst_a, a, diagonal, b, cross);
  if constexpr (CounterRotate)
    store_pit_motion_lane<false>(dst_b, a, cross, b, diagonal);
  else
    store_pit_motion_lane<true>(dst_b, b, diagonal, a, cross);
}

template <auto Rotate>
__forceinline void call_pit_motion_rotation(const void *car, void *dst_a,
                                            void *dst_b, ControllerWord a,
                                            ControllerWord b) {
  Rotate(car, dst_a, dst_b, a, b);
}

template <auto Rotate>
__forceinline void apply_pit_motion_correction(Byte *car) {
  const auto correction_b = controller_field(car, 0x194e);
  const auto correction_a = controller_field(car, 0x194a);
  call_pit_motion_rotation<Rotate>(car, car + 0x1956, car + 0x195a,
                                   correction_a, correction_b);

  const ControllerWord motion_b = controller_field(car, 0x188a);
  const ControllerWord motion_a = controller_field(car, 0x1872);
  controller_field<float>(car, 0x1956) = static_cast<float>(
      static_cast<long double>(controller_field<float>(car, 0x1d4e)) +
      controller_field<float>(car, 0x1956));
  call_pit_motion_rotation<Rotate>(car, car + 0x187e, car + 0x189e, motion_a,
                                   motion_b);
}

template <auto Rotate>
__forceinline void counter_rotate_pit_car_motion(Byte *car) {
  const auto b = controller_field(car, 0x18a2);
  const auto a = controller_field(car, 0x1882);
  call_pit_motion_rotation<Rotate>(car, car + 0x1876, car + 0x188e, a, b);
}

// Main 00541600 / Server 00541110. Each record leaves its nine-byte tail alone.
__forceinline void *reset_initial_history(void *history) {
  controller_field(history) = 0xde7ad7e3u;
  controller_field(history, 4) = 0x71c33234u;
  for (unsigned offset = 8; offset <= 0x18; offset += 4)
    controller_field(history, offset) = 0;

  auto cursor = reinterpret_cast<std::uintptr_t>(history) + 0x24u;
#pragma clang loop unroll(disable)
  for (unsigned count = 6; count != 0; --count, cursor += 0x19u) {
    const auto *record = reinterpret_cast<const void *>(cursor - 8u);
    controller_field(record) = 0;
    controller_field(record, 4) = 0xbff00000u;
    controller_field(record, 8) = 0;
    controller_field(record, 12) = 0x3ff00000u;
  }
  return reinterpret_cast<void *>(cursor);
}

// Main 00541640 / Server 00541150. The record can overlap the incoming stack
// homes.
__forceinline void *write_initial_history(void *history, const void *homes) {
  const auto index = controller_field(homes);
  const auto low1 = controller_field(homes, 4);
  auto *const slot = reinterpret_cast<void *>(
      reinterpret_cast<std::uintptr_t>(history) + index * 25u);
  const auto high1 = controller_field(homes, 8);
  controller_field(slot, 0x1c) = low1;
  const auto low2 = controller_field(homes, 12);
  controller_field(slot, 0x20) = high1;
  const auto high2 = controller_field(homes, 16);
  controller_field(slot, 0x24) = low2;
  const auto low3 = controller_field(homes, 20);
  controller_field(slot, 0x28) = high2;
  const auto high3 = controller_field(homes, 24);
  controller_field(slot, 0x2c) = low3;
  controller_field(slot, 0x30) = high3;
  controller_field<Byte>(slot, 0x34) = 0;
  return slot;
}

// Main 00541820 / Server 00541330. Read the original stack homes rather
// than cached arguments: reset and record writes precede some of the loads.
#if defined(NR2003_SERVER_FRAME_POSITION)
constexpr auto &stage_history_one = server::track_constant_006e8808;
#else
constexpr auto &stage_history_one = nr::physics::track_constant_006e9808;
#endif

#if defined(NR2003_SERVER_FRAME_POSITION)
extern "C" void *__thiscall stage_history_writer(void *, std::uint32_t, std::uint64_t,
                                                 std::uint64_t, std::uint64_t) NR_MSVC_ALIAS(
    "?write_00541150@TrackInitialHistory@server@nr2003@@QAEPAXI_K00@Z");
#else
extern "C" void *__thiscall stage_history_writer(void *, std::uint32_t, std::uint64_t,
                                                 std::uint64_t, std::uint64_t) NR_MSVC_ALIAS(
    "?write_00541640@TrackInitialHistory@core@nr2003@@QAEPAXI_K00@Z");
#endif

__forceinline void write_stage_history_slot(void *destination,
                                            ControllerWord index,
                                            ControllerWord low,
                                            ControllerWord high) {
  const std::uint64_t time_bits =
      (static_cast<std::uint64_t>(high) << 32) | static_cast<std::uint64_t>(low);
  stage_history_writer(destination, index, time_bits, 0x3ff0000000000000ULL,
                       0ULL);
}

template <auto Reset, auto Ceil, auto Floor, class History>
__forceinline std::int32_t build_stage_history(const void *receiver,
                                               History *destination,
                                               const void *homes) {
  (destination->*Reset)();
  const auto initial_count = controller_field<std::int32_t>(homes);
  if (initial_count <= 0)
    return initial_count;

  const auto axis_mode = controller_field<Byte>(receiver, 0xe8);
  std::int32_t index = 0;
  if (controller_field<Byte>(homes, 0xc)) {
    const auto high = controller_field(receiver, 0x7c);
    const auto low = controller_field(receiver, 0x78);
    write_stage_history_slot(destination, 0, low, high);
    index = 1;
  }

  double timestamp = 0.0;
  double interval = 0.0;
  std::int32_t count;
  if (axis_mode) {
    count = controller_field<std::int32_t>(homes);
    // The native LEA/TEST observes the signed interpretation after wrapping.
    if (__builtin_bit_cast(std::int32_t,
                           ControllerWord(count) + ControllerWord(index)) > 0) {
      const double ratio = static_cast<double>(
          static_cast<long double>(controller_field<double>(receiver, 8)) /
              controller_field<double>(receiver, 0x68) -
          controller_field<double>(&stage_history_one));
      const long double rounded = Ceil(ratio);
      count = controller_field<std::int32_t>(homes);
      timestamp = controller_field<double>(receiver, 0x78);
      const auto divisor = __builtin_bit_cast(
          std::int32_t, ControllerWord(count) - ControllerWord(index));
      interval = static_cast<double>(
          (rounded * controller_field<double>(receiver, 0x68)) /
          static_cast<long double>(divisor));
    } else {
      count = controller_field<std::int32_t>(homes);
      controller_field<std::int32_t>(destination, 0x18) = count;
      return count;
    }
  } else {
    count = controller_field<std::int32_t>(homes);
    timestamp = controller_field<double>(receiver, 0x78);
    const auto divisor = __builtin_bit_cast(
        std::int32_t, ControllerWord(count) - ControllerWord(index) + 1u);
    interval = static_cast<double>(
        static_cast<long double>(controller_field<double>(receiver, 8)) /
        static_cast<long double>(divisor));
  }

  const double limit_interval = controller_field<double>(homes, 4);
  if (interval > limit_interval) {
    interval = limit_interval;
  }

  const auto limit = count < 5 ? count : 5;
  for (; index < limit; ++index) {
    timestamp = static_cast<double>(static_cast<long double>(timestamp) +
                                    interval);
    const double origin = controller_field<double>(receiver, 0x70);
    const double floor_input = static_cast<double>(
        static_cast<long double>(timestamp) +
        controller_field<double>(&stage_history_one) - origin);
    const double record_value = static_cast<double>(
        static_cast<long double>(Floor(floor_input)) +
        controller_field<double>(receiver, 0x70));
    const std::uint64_t record_bits =
        __builtin_bit_cast(std::uint64_t, record_value);
    write_stage_history_slot(destination, index,
                             static_cast<ControllerWord>(record_bits),
                             static_cast<ControllerWord>(record_bits >> 32));
  }

  count = controller_field<std::int32_t>(homes);
  controller_field<std::int32_t>(destination, 0x18) = count;
  return count;
}

#if defined(NR2003_SERVER_FRAME_POSITION)
namespace controller_lane = server;
constexpr auto controller_lock = server::lock_protected_005f53a0;
constexpr auto controller_unlock = server::unlock_protected_005f53b0;
constexpr auto controller_timestamp = server::rdtsc_005cf80c;
constexpr auto controller_refill = server::refill_key_004f63d0;
constexpr auto controller_relocate = server::relocate_protected_0051c0e0;
constexpr auto controller_in_background = server::in_background_005f8380;
constexpr auto controller_race_mode = server::race_mode_005094c0;
constexpr auto controller_insert_bank =
    network::insert_outer_record_bank_00540690;
constexpr auto controller_recorder = server::background_recorder_00538630;
const float controller_enabled_006e87d8 = 1.0f;
const float controller_disabled_006e9454 = 0.0f;
const float controller_scale = 700.0f; // 006F373C

constexpr Byte *controller_server_cell(ControllerWord address) {
  return server::server_zero_state_00760000 + (address - 0x00760000u);
}
auto *const controller_mask = controller_server_cell(0x00f71188);
auto *const controller_fault = controller_server_cell(0x00f7119c);
const auto &controller_enabled = controller_enabled_006e87d8;
const auto &controller_disabled = controller_disabled_006e9454;

std::int32_t controller_background_kind() {
  // 00566D90 reads the selected row even if 0055A210 returns null.
  auto *const selection = controller_server_cell(0x00c05848);
  const void *row = nullptr;
  if (controller_field(selection) != 0xffffffffu) {
    const auto index = controller_field(selection);
    row = reinterpret_cast<const void *>(
        reinterpret_cast<std::uintptr_t>(controller_server_cell(0x00c05a05)) +
        index * 8u);
  }
  return static_cast<std::int32_t>(
      *static_cast<const volatile std::int16_t *>(row));
}

std::int32_t controller_background_stage() {
  return controller_field<std::int32_t>(
      controller_server_cell(0x00c05850)); // 00566DF0 -> 0055A240
}

std::int32_t controller_foreground_stage() {
  // 00509670 with -1 refreshes the race phase and returns the phase word.
  server::race_phase_00544970();
  return controller_field<std::int32_t>(controller_server_cell(0x00beae61));
}

const void *selected_track_controller() {
  // 00519B10 reselects the model and adds 0xC even if the model is null.
  const auto model = server::model_render_record_00562a80(
      server::selected_model_index_0055a610());
  return reinterpret_cast<const void *>(
      reinterpret_cast<std::uintptr_t>(model) + 0xc);
}
#else
namespace controller_lane = core;
constexpr auto controller_lock = network::lock_protected_005f5890;
constexpr auto controller_unlock = network::unlock_protected_005f58a0;
constexpr auto controller_timestamp = core::rdtsc_005cfcfc;
constexpr auto controller_refill = network::refill_key_004f68c0;
constexpr auto controller_relocate = network::relocate_protected_0051c5d0;
constexpr auto controller_in_background = core::in_background_005f8870;
constexpr auto controller_race_mode = nr::physics::race_mode_005099b0;
constexpr auto controller_background_kind =
    network::selected_session_kind_00567280;
constexpr auto controller_background_stage =
    network::controller_stage_thunk_005672e0;
constexpr auto selected_track_controller =
    network::selected_double_controller_0051a000;
constexpr auto controller_insert_bank =
    network::insert_outer_record_bank_00540b80;
constexpr auto controller_recorder = core::server_background_interface_00538b20;
constexpr auto *controller_mask = &network::protected_mask_00f72118;
constexpr auto *controller_fault = &network::protected_fault_00f7212c;
const auto &controller_enabled = nr::physics::track_one_006e97d8;
const auto &controller_disabled = nr::physics::track_zero_006ea454;
const float controller_scale = 700.0f; // 006F473C

std::int32_t controller_foreground_stage() {
  return core::game_server_model_mode_00509b60(-1);
}
#endif

template <bool DirectCheck>
void write_controller_float(Byte *record, ControllerWord &decoded,
                            const ControllerWord &input) {
  auto *const lock = record + 0xc;
  const auto xor_word = [&](void *output, const void *left, const void *right) {
    network::xor_bytes_00425e80(record, nullptr, output, left, right, 4);
  };
  const auto draw = [] {
    return static_cast<ControllerWord>(controller_timestamp());
  };
  controller_lock(lock);
  const auto *check = controller_field<const void *>(record, 4);
  if constexpr (DirectCheck) {
    const auto mask = controller_field(controller_mask);
    decoded = controller_field(check) ^ mask;
  } else {
    xor_word(&decoded, check, controller_mask);
  }
  const auto *plain = controller_field<const void *>(record);
  if (decoded != controller_field(plain)) {
    ControllerWord fault;
    do {
      fault = draw();
      controller_field(controller_fault) = fault;
    } while (fault == 0);
  }

  if ((draw() & 0x3f) == 0)
    controller_refill(record, nullptr, controller_field<void *>(record, 8), 4);
  const auto *key = controller_field<const void *>(record, 8);
  auto *data = controller_field<void *>(record);
  xor_word(data, &input, key);
  data = controller_field<void *>(record);
  auto *encoded = controller_field<void *>(record, 4);
  xor_word(encoded, controller_mask, data);

  const auto relocate = [&](unsigned offset) {
    auto *previous = controller_field<void *>(record, offset);
    controller_field<void *>(record, offset) =
        controller_relocate(record, nullptr, previous);
  };
  if ((draw() & 0x3ff) == 0)
    relocate(8);
  if ((draw() & 0x1ff) == 0)
    relocate(0);
  if ((draw() & 0x7ff) == 0)
    relocate(4);
  controller_unlock(lock);
}

void initialize_track_controller(Byte *controller, ControllerWord environment) {
  using namespace controller_lane;
  const auto configuration = [&] {
    return controller_field<const void *>(controller, 0x56a);
  };
  const auto *config = configuration();
  const auto initial = controller_field(config, 0x2c);
  controller_field(controller, 0x478) = environment;
  controller_field(controller, 0x438) = initial;
  controller_field(controller, 0x10) = 0;
  controller_field(controller, 0x14) = 0x3ba3d70a;
  controller_field(controller, 0x18) = 0x80;
  controller_field(controller, 0x224) = 0;
  controller_field(controller, 0x228) = 0x3ba3d70a;
  controller_field(controller, 0x22c) = 0x80;
  derive_controller_coefficients(controller, config);

  ControllerWord decoded;
  ControllerWord input = 0x42ba0000;
  write_controller_float<true>(controller + 0x4a4, decoded, input);
  build_controller_response(controller, configuration());
  build_corrected_controller_response(controller, configuration());

  config = configuration();
  input = 0;
  const auto response = controller_field(config, 0x34);
  controller_field(controller, 0x4d0) = 0x402e2650;
  controller_field(controller, 0x4a0) = response;
  controller_field(controller, 0x49c) = controller_field(config, 0x38);
  write_controller_float<false>(controller + 0x4d4, decoded, input);

  config = configuration();
  controller_field(controller, 0x43c) = controller_field(config, 0x3c);
  controller_field(controller, 0x440) = controller_field(config, 0x40);
  controller_field(controller, 0x508) = 0;
  controller_field(controller, 0x558) = 0;
  auto &flags = controller_field(controller, 0x548);
  flags = flags & ~0x3fu;
  controller_field(controller, 0x504) = 0x415ccccd;

  const auto mode = controller_in_background() ? controller_background_kind()
                                               : controller_race_mode();
  const auto stage = controller_in_background() ? controller_background_stage()
                                                : controller_foreground_stage();
  if (mode == 7 && stage < 2)
    flags = (flags & ~2u) ^ 2u;
  else
    flags = flags | 0x22u;

  const auto use_scale = (flags & 0x20u) != 0;
  controller_field(controller, 0x54c) = 0xffffffffu;
  controller_field(controller, 0x550) = 0x3e800000;
  const auto scale = core::binding_load_float(use_scale ? controller_enabled
                                                        : controller_disabled);
  controller_field<float>(controller, 0x554) = static_cast<float>(scale);
  const long double scaled = scale * controller_scale;
  controller_field(controller, 0x55c) = 0x488d9a00;
  controller_field(controller, 0x560) = 0;
  controller_field(controller, 0x494) = 0;
  controller_field(controller, 0x498) = 0;
  controller_field(controller, 0x48c) = 0;
  controller_field(controller, 0x490) = 0;
  controller_field<float>(controller, 0x484) = static_cast<float>(scaled);
  controller_field<Byte>(controller, 0x564) = 0;
  controller_field<Byte>(controller, 0x565) = 0;

  if (selected_track_controller() == controller) {
    auto *recorder = static_cast<Byte *>(controller_recorder());
    controller_insert_bank(recorder, nullptr, 3, controller, 0x470, 0);
  }
}

template <auto Convert, class Truncate>
__forceinline void write_frame_position(void *volatile &output,
                                        const void *volatile &input,
                                        Truncate truncate) {
  using Word = std::uint32_t;
  const auto *source = static_cast<const volatile Word *>(input);
  auto *destination = static_cast<unsigned char *>(output);
  auto *words = reinterpret_cast<volatile Word *>(destination);
  words[0] = source[0];
  words[1] = source[1];
  const auto z = source[2];
  const auto bank = words[0x54 / 4];
  words[2] = z;

  const auto input_z = source[2];
  const auto input_y = source[1];
  const auto input_x = source[0];
  auto *const along_home = reinterpret_cast<volatile Word *>(&input);
  auto *const across_home = reinterpret_cast<volatile Word *>(&output);
  const auto state =
      Convert(destination + 0x3c, destination + 0x40, destination + 0x18,
              destination + 0x1c, destination + 0x20, destination + 0x30,
              destination + 0x24, destination + 0x28, destination + 0x2c,
              destination + 0x34, destination + 0x38, along_home, across_home,
              input_x, input_y, input_z, bank);

  const auto along = __builtin_bit_cast(float, *along_home);
  words[0x54 / 4] = state;
  const auto along_integer = truncate(along);
  const auto across = __builtin_bit_cast(float, *across_home);
  words[0x4c / 4] = along_integer;
  words[0x50 / 4] = truncate(across);
}
} // namespace
} // namespace nr2003

// Main 0051DC80..0051DD8F / Server 0051D790..0051D89F (end exclusive).
#if defined(NR2003_SERVER_FRAME_POSITION)
namespace nr2003::server {
extern const std::uint8_t track_child_update_speed_bias_006eee48[4];
#define PIT_MOTION_OUTPUT_SCALE track_child_update_speed_bias_006eee48
void *__cdecl write_pit_motion_outputs_0051d790
#else
namespace nr2003::core {
extern const std::uint8_t track_child_update_speed_bias_006efe48[4];
#define PIT_MOTION_OUTPUT_SCALE track_child_update_speed_bias_006efe48
void *__cdecl write_pit_motion_outputs_0051dc80
#endif
    (const void *car_arg, void *vel_out_arg, void *acc_out_arg) {
  const auto *car = static_cast<const Byte *>(car_arg);
  auto *vel_out = static_cast<volatile float *>(vel_out_arg);
  auto *acc_out = static_cast<volatile float *>(acc_out_arg);
  const float scale = controller_field<float>(PIT_MOTION_OUTPUT_SCALE);

  const auto *frame_vel = controller_field<const Byte *>(car, 0x1a76) + 0xc;
  vel_out[0] = static_cast<float>(
      static_cast<long double>(controller_field<float>(frame_vel, 0)) * scale);
  vel_out[1] = static_cast<float>(
      static_cast<long double>(controller_field<float>(frame_vel, 4)) * scale);
  vel_out[2] = static_cast<float>(
      static_cast<long double>(controller_field<float>(frame_vel, 8)) * scale);

  const long double along_acc = controller_field<float>(car, 0x1876);
  acc_out[0] = static_cast<float>(along_acc * controller_field<float>(car, 0x1aa6));
  acc_out[1] = static_cast<float>(along_acc * controller_field<float>(car, 0x1aaa));
  acc_out[2] = static_cast<float>(along_acc * controller_field<float>(car, 0x1aae));

  const long double lat_acc = controller_field<float>(car, 0x188e);
  const float lat_tmp[3] = {
      static_cast<float>(lat_acc * controller_field<float>(car, 0x1ab2)),
      static_cast<float>(lat_acc * controller_field<float>(car, 0x1ab6)),
      static_cast<float>(lat_acc * controller_field<float>(car, 0x1aba)),
  };
  const long double sum1_x = static_cast<long double>(acc_out[0]) + lat_tmp[0];
  const long double sum1_y = static_cast<long double>(acc_out[1]) + lat_tmp[1];
  const long double sum1_z = static_cast<long double>(acc_out[2]) + lat_tmp[2];
  acc_out[0] = static_cast<float>(sum1_x);
  acc_out[1] = static_cast<float>(sum1_y);
  acc_out[2] = static_cast<float>(sum1_z);

  const auto *frame_normal = controller_field<const Byte *>(car, 0x1a76) + 0x24;
  const long double norm_acc = controller_field<float>(car, 0x18be);
  const float norm_tmp[3] = {
      static_cast<float>(norm_acc * controller_field<float>(frame_normal, 0)),
      static_cast<float>(norm_acc * controller_field<float>(frame_normal, 4)),
      static_cast<float>(norm_acc * controller_field<float>(frame_normal, 8)),
  };
  const long double sum2_x = static_cast<long double>(acc_out[0]) + norm_tmp[0];
  const long double sum2_y = static_cast<long double>(acc_out[1]) + norm_tmp[1];
  const long double sum2_z = static_cast<long double>(acc_out[2]) + norm_tmp[2];
  acc_out[0] = static_cast<float>(sum2_x);
  acc_out[1] = static_cast<float>(sum2_y);
  acc_out[2] = static_cast<float>(sum2_z);

  return acc_out_arg;
}
#undef PIT_MOTION_OUTPUT_SCALE
} // namespace nr2003::{core,server}

// Main 0051DD90..0051E0BF / Server 0051D8A0..0051DBCF (end exclusive).
#if defined(NR2003_SERVER_FRAME_POSITION)
#define PIT_TAIL_EDITION(main, server) server
#define PIT_TAIL_AUXILIARY_RECORDS (server_zero_state_00760000 + 0x3d1e90)
namespace nr2003::server {
#else
#define PIT_TAIL_EDITION(main, server) main
#define PIT_TAIL_AUXILIARY_RECORDS nr::physics::model_aux_records_00b32e20
namespace nr2003::core {
using nr::physics::track_constant_006e97f8;
using nr::physics::track_constant_006f4638;
using nr::physics::track_half_006ea44c;
extern const std::uint8_t auxiliary_turn_006ee484[4];
extern const std::uint8_t track_child_forward_scale_006f410c[4];
extern const std::uint8_t track_child_update_speed_margin_006f4988[4];
extern const std::uint8_t track_pair_small_006e9814[4];
#endif

namespace {
// Paired image words with no separate recovered owner.
const std::uint32_t pit_heading_gain = 0x3cfcd6ea;    // 006F4990 / 006F3990
const std::uint32_t pit_heading_damping = 0x3e638e39; // 006F498C / 006F398C

#if defined(NR2003_SERVER_FRAME_POSITION)
// Use Server's own operands, not relocations into Main's scalar owners.
const std::uint64_t pit_pi_006e87f8 = 0x400921fb54441c5fULL;
const std::uint64_t pit_negative_pi_006f3638 = 0xc00921fb54441c5fULL;
const std::uint32_t pit_turn_006ed484 = 0x40c90fdb;
const std::uint32_t pit_velocity_scale_006f310c = 0x42100000;
const std::uint32_t pit_angular_step_006f3988 = 0x3c638e39;
const std::uint32_t pit_distance_bias_006e8814 = 0xbbf7caa7;
#endif

extern "C" std::uint32_t __thiscall pit_motion_capture_abi(void *, std::uint32_t,
                                                           const void *, std::uint32_t,
                                                           std::uint32_t)
    NR_MSVC_ALIAS(PIT_TAIL_EDITION(
        "?capture_005a02b0@CrashFrameAuxiliary@core@nr2003@@QAEIIPBXII@Z",
        "?capture_0059fdc0@CrashFrameAuxiliary@server@nr2003@@QAEIIPBXII@Z"));
} // namespace

std::uint32_t __cdecl
PIT_TAIL_EDITION(update_pit_motion_tail_0051dd90,
                 update_pit_motion_tail_0051d8a0)(std::uint8_t *car,
                                                  std::uint32_t flag) {
  float vel[3];
  auto *acc = reinterpret_cast<volatile float *>(car + 0x1916);
  PIT_TAIL_EDITION(write_pit_motion_outputs_0051dc80,
                   write_pit_motion_outputs_0051d790)(car, vel, car + 0x1916);

  const float half = controller_field<float>(
      &PIT_TAIL_EDITION(track_half_006ea44c, session_half_006e944c));
  float delta_pos[3] = {
      static_cast<float>(static_cast<long double>(acc[0]) * half),
      static_cast<float>(static_cast<long double>(acc[1]) * half),
      static_cast<float>(static_cast<long double>(acc[2]) * half),
  };
  {
    const long double dx = static_cast<long double>(vel[0]) + delta_pos[0];
    const long double dy = static_cast<long double>(vel[1]) + delta_pos[1];
    const long double dz = static_cast<long double>(vel[2]) + delta_pos[2];
    delta_pos[0] = static_cast<float>(dx);
    delta_pos[1] = static_cast<float>(dy);
    delta_pos[2] = static_cast<float>(dz);
  }

  if (static_cast<std::uint8_t>(flag) != 0) {
    const double pi = controller_field<double>(
        &PIT_TAIL_EDITION(track_constant_006e97f8, pit_pi_006e87f8));
    const double neg_pi = controller_field<double>(
        &PIT_TAIL_EDITION(track_constant_006f4638, pit_negative_pi_006f3638));
    const float turn = controller_field<float>(
        &PIT_TAIL_EDITION(auxiliary_turn_006ee484, pit_turn_006ed484));
    long double diff =
        static_cast<long double>(controller_field<float>(car, 0x1b58)) -
        controller_field<float>(car, 0x18aa);
    if (diff > pi) {
      do {
        diff -= turn;
      } while (diff > pi);
    } else if (diff < neg_pi) {
      do {
        diff += turn;
      } while (diff < neg_pi);
    }
    const long double gain =
        static_cast<long double>(__builtin_bit_cast(float, pit_heading_gain));
    const long double damping = static_cast<long double>(
        __builtin_bit_cast(float, pit_heading_damping));
    const long double step =
        diff * gain -
        static_cast<long double>(controller_field<float>(car, 0x18ae)) *
            damping;
    controller_field<float>(car, 0x18b2) = static_cast<float>(step);
    controller_field<float>(car, 0x18ae) =
        static_cast<float>(step + controller_field<float>(car, 0x18ae));
  }

  auto *frame = controller_field<Byte *>(car, 0x1a76);
  float new_pos[3];
  {
    const long double px =
        static_cast<long double>(controller_field<float>(frame, 0)) +
        delta_pos[0];
    const long double py =
        static_cast<long double>(controller_field<float>(frame, 4)) +
        delta_pos[1];
    const long double pz =
        static_cast<long double>(controller_field<float>(frame, 8)) +
        delta_pos[2];
    new_pos[0] = static_cast<float>(px);
    new_pos[1] = static_cast<float>(py);
    new_pos[2] = static_cast<float>(pz);
  }

  float new_vel[3];
  {
    const long double vx = static_cast<long double>(vel[0]) + acc[0];
    const long double vy = static_cast<long double>(vel[1]) + acc[1];
    const long double vz = static_cast<long double>(vel[2]) + acc[2];
    new_vel[0] = static_cast<float>(vx);
    new_vel[1] = static_cast<float>(vy);
    new_vel[2] = static_cast<float>(vz);
  }

  const float vel_scale = controller_field<float>(&PIT_TAIL_EDITION(
      track_child_forward_scale_006f410c, pit_velocity_scale_006f310c));
  new_vel[0] = static_cast<float>(static_cast<long double>(new_vel[0]) * vel_scale);
  new_vel[1] = static_cast<float>(static_cast<long double>(new_vel[1]) * vel_scale);
  new_vel[2] = static_cast<float>(static_cast<long double>(new_vel[2]) * vel_scale);
  PIT_TAIL_EDITION(forward_track_position_005f5a30,
                   write_track_position_005f53e0)(
      controller_field<void *>(car, 0x1a76), new_pos);

  float ang_vel[3];
  ang_vel[0] = 0.0f;
  const auto *scale_frame =
      controller_field<const nr::physics::TrackSurfaceFrame *>(car, 0x1a76);
  const long double dist_scale = PIT_TAIL_EDITION(
      nr::physics::track_surface_distance_scale_00516e5a,
      track_surface_distance_scale_0051696a)(scale_frame);
  ang_vel[1] = static_cast<float>(
      dist_scale * controller_field<float>(car, 0x1a96) *
      controller_field<float>(car, 0x1872) * vel_scale);
  ang_vel[2] = static_cast<float>(
      static_cast<long double>(controller_field<float>(car, 0x18ae)) *
      vel_scale);
  PIT_TAIL_EDITION(set_track_velocity_005f5ac0, set_track_velocity_005f55d0)(
      controller_field<ControllerWord>(car, 0x1a76), new_vel, ang_vel);

  const float ang_step = controller_field<float>(&PIT_TAIL_EDITION(
      track_child_update_speed_margin_006f4988, pit_angular_step_006f3988));
  float scaled_ang[3] = {
      static_cast<float>(static_cast<long double>(ang_vel[0]) * ang_step),
      static_cast<float>(static_cast<long double>(ang_vel[1]) * ang_step),
      static_cast<float>(static_cast<long double>(ang_vel[2]) * ang_step),
  };
  float q_delta[4];
  auto *frame_q = reinterpret_cast<float *>(
      controller_field<Byte *>(car, 0x1a76) + 0x7c);
  network::auxiliary_quaternion_delta_005f7150(q_delta, frame_q, scaled_ang);

  auto *cur_q = controller_field<Byte *>(car, 0x1a76) + 0x7c;
  float q_new[4] = {
      static_cast<float>(static_cast<long double>(q_delta[0]) +
                         controller_field<float>(cur_q, 0)),
      static_cast<float>(static_cast<long double>(q_delta[1]) +
                         controller_field<float>(cur_q, 4)),
      static_cast<float>(static_cast<long double>(q_delta[2]) +
                         controller_field<float>(cur_q, 8)),
      static_cast<float>(static_cast<long double>(q_delta[3]) +
                         controller_field<float>(cur_q, 0xc)),
  };
  network::normalize_auxiliary_quaternion_005f6ff0(q_new);
  core::write_track_quaternion_005f5a60(
      controller_field<void *>(car, 0x1a76), q_new);

  auto *child = controller_field<Byte *>(car, 0x13a7);
  using ChildUpdateFn = std::uint32_t(__thiscall *)(void *, void *);
  std::uint32_t result = controller_field<ChildUpdateFn>(
      controller_field<const void *>(child, 0), 0x10)(child, car);

  if ((controller_field<Byte>(car, 0x139f) & 0x10u) == 0) {
    const auto raw_tick = PIT_TAIL_EDITION(server_simulation_tick_00546840,
                                           server_simulation_tick_00546350)();
    const auto index = controller_field<ControllerWord>(car, 0x5b2);
    const auto extra = controller_field<ControllerWord>(car, 0x21ec);
    const auto tick =
        PIT_TAIL_EDITION(network::count10_005cebb0, count10_005ce6c0)(raw_tick);
    auto *aux_record = reinterpret_cast<Byte *>(PIT_TAIL_AUXILIARY_RECORDS) +
                       index * 0x32cu;
    result = pit_motion_capture_abi(
        aux_record, index, controller_field<const void *>(car, 0x1a76), tick,
        extra);
  }

  const float distance_bias = controller_field<float>(
      &PIT_TAIL_EDITION(track_pair_small_006e9814, pit_distance_bias_006e8814));
  controller_field<float>(car, 0x191e) = static_cast<float>(
      static_cast<long double>(controller_field<float>(car, 0x191e)) -
      distance_bias);
  return result;
}
} // namespace nr2003::{core,server}
#undef PIT_TAIL_AUXILIARY_RECORDS
#undef PIT_TAIL_EDITION

#if defined(NR2003_SERVER_FRAME_POSITION)
namespace nr2003::server {
__declspec(noinline) void __cdecl
rotate_pit_motion_components_0051d6e0(const void *car, void *dst_a, void *dst_b,
                                      ControllerWord a, ControllerWord b) {
  rotate_pit_motion_components<false>(car, dst_a, dst_b, a, b);
}

__declspec(noinline) void __cdecl
apply_pit_motion_correction_0051d680(Byte *car) {
  apply_pit_motion_correction<rotate_pit_motion_components_0051d6e0>(car);
}

__declspec(noinline) void __cdecl counter_rotate_pit_motion_components_0051d750(
    const void *car, void *dst_a, void *dst_b, ControllerWord a,
    ControllerWord b) {
  rotate_pit_motion_components<true>(car, dst_a, dst_b, a, b);
}

__declspec(noinline) void __cdecl
counter_rotate_pit_car_motion_0051d720(Byte *car) {
  counter_rotate_pit_car_motion<counter_rotate_pit_motion_components_0051d750>(
      car);
}

// Server 00519B30 uses ECX for the controller and consumes one stack word.
void __thiscall TrackInitialController::initialize_00519b30(
    std::uint32_t environment) {
  initialize_track_controller(reinterpret_cast<Byte *>(this), environment);
}

void *__thiscall TrackInitialHistory::reset_00541110() {
  return reset_initial_history(this);
}

__declspec(noinline) void *__thiscall TrackInitialHistory::write_00541150(
    std::uint32_t, std::uint64_t, std::uint64_t, std::uint64_t) {
  return write_initial_history(
      this, static_cast<const Byte *>(__builtin_frame_address(0)) + 8);
}

__declspec(noinline)
std::int32_t __thiscall TrackStageHistoryBuilder::build_00541330(
    TrackInitialHistory *destination, std::int32_t, double, std::uint8_t) {
  return build_stage_history<&TrackInitialHistory::reset_00541110,
                             crt_ceil_006c4c1e, crt_floor_006c4b4f>(
      this, destination,
      static_cast<const Byte *>(__builtin_frame_address(0)) + 0xc);
}

std::uint32_t __cdecl convert_track_position_0051321a(
    void *, void *, void *, void *, void *, void *, void *, void *, void *,
    void *, void *, volatile std::uint32_t *, volatile std::uint32_t *,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

// Server 005F53E0 uses the Server coordinate solver and the same caller slots
// as Main.
__declspec(noinline) void __cdecl
write_track_position_005f53e0(void *output, const void *input) {
  write_frame_position<convert_track_position_0051321a>(
      output, input, [](long double value) {
        return static_cast<std::uint32_t>(
            core::binding_truncate_integer(value));
      });
}

// The paired entries use the same stack words and return the same EAX values.
__declspec(noinline) std::uint32_t __cdecl
write_track_angles_005f55a0(void *frame, std::uint32_t first,
                            std::uint32_t second, std::uint32_t third) {
  [[clang::musttail]] return core::write_track_angles_005f5a90(frame, first,
                                                               second, third);
}

__declspec(noinline) std::uint32_t __cdecl
set_track_velocity_005f55d0(std::uint32_t frame, const void *linear,
                            const void *angular) {
  [[clang::musttail]] return core::set_track_velocity_005f5ac0(frame, linear,
                                                               angular);
}

__declspec(noinline) std::uint32_t __cdecl
transform_replay_vector_005f6830(float *output, const float *matrix,
                                 const float *input) {
  [[clang::musttail]] return menus::transform_audio_voice_vector_005f6d20(
      output, matrix, input);
}
} // namespace nr2003::server
#else

namespace nr2003::core {
__declspec(noinline) void __cdecl
rotate_pit_motion_components_0051dbd0(const void *car, void *dst_a, void *dst_b,
                                      ControllerWord a, ControllerWord b) {
  rotate_pit_motion_components<false>(car, dst_a, dst_b, a, b);
}

__declspec(noinline) void __cdecl
apply_pit_motion_correction_0051db70(Byte *car) {
  apply_pit_motion_correction<rotate_pit_motion_components_0051dbd0>(car);
}

__declspec(noinline) void __cdecl counter_rotate_pit_motion_components_0051dc40(
    const void *car, void *dst_a, void *dst_b, ControllerWord a,
    ControllerWord b) {
  rotate_pit_motion_components<true>(car, dst_a, dst_b, a, b);
}

__declspec(noinline) void __cdecl
counter_rotate_pit_car_motion_0051dc10(Byte *car) {
  counter_rotate_pit_car_motion<counter_rotate_pit_motion_components_0051dc40>(
      car);
}

// Main 0051A020 uses ECX for the controller and consumes one stack word.
void __thiscall TrackInitialController::initialize_0051a020(
    std::uint32_t environment) {
  initialize_track_controller(reinterpret_cast<Byte *>(this), environment);
}

namespace track_velocity_abi {
void __cdecl calculate_track_frame_words(
    std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) NR_MSVC_ALIAS("?calculate_track_frame_005f5960@physics@nr@@"
                           "YAXPAXMMM@Z");
}

// Main 005F5A40..005F5A5C. Pass the raw words to the native frame provider.
__declspec(noinline) void __cdecl set_track_pose_005f5a40(std::uint32_t,
                                                          std::uint32_t,
                                                          std::uint32_t,
                                                          std::uint32_t) {
  const auto *homes = reinterpret_cast<const volatile std::uint32_t *>(
      static_cast<const unsigned char *>(__builtin_frame_address(0)) + 8);
  const auto height = homes[3];
  const auto lateral = homes[2];
  const auto distance = homes[1];
  const auto frame = homes[0];
  [[clang::musttail]] return track_velocity_abi::calculate_track_frame_words(
      frame, distance, lateral, height);
}

// Main 0052C540..0052C63A. The geometry callback writes the angle into the
// model argument home.
__declspec(noinline) void __cdecl prepare_track_pose_0052c540(void *) {
  using Word = std::uint32_t;
  struct Scratch {
    Word distance, offset;
    union {
      float cosine;
      Word frame;
    };
    Word input, output;
    float vector[3];
  };
  NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 32), "");
  volatile Scratch scratch;
  auto *const model_home = reinterpret_cast<volatile Word *>(
      static_cast<unsigned char *>(__builtin_frame_address(0)) + 8);
  auto *const model = reinterpret_cast<unsigned char *>(*model_home);
  auto *geometry = server_packet_field<std::uint8_t *>(model, 0x13a3);
  using Prepare = void(__thiscall *)(void *, void *, volatile Word *,
                                     volatile Word *, volatile Word *);
  const auto method = server_packet_field<Prepare>(
      server_packet_field<std::uint8_t *>(geometry, 0), 0x14);
  method(geometry, model, &scratch.distance, &scratch.offset, model_home);

  const auto offset = scratch.offset;
  const auto distance = scratch.distance;
  auto *const frame = reinterpret_cast<volatile float *>(model + 0x1bf2);
  track_velocity_abi::calculate_track_frame_words(nr::platform::ptr_to_u32(frame),
                                                  distance, offset, 0);
  const long double heading_y = frame[14];
  const long double heading_x = frame[13];
  const long double heading = binding_atan(heading_y, heading_x);
  auto *offsets = server_packet_field<unsigned char *>(model, 0x21e8);
  const auto *selected = *static_cast<void *const volatile *>(
      &nr::physics::selected_model_00760b38);
  const long double angle = heading + __builtin_bit_cast(float, *model_home);
  scratch.cosine = static_cast<float>(binding_cos(angle));
  const long double sine = binding_sin(angle);
  auto *values = reinterpret_cast<const volatile float *>(offsets);
  long double x = values[5];
  long double y = values[6];
  if (model == selected) {
    x = values[7];
    y = values[8];
  }

  const long double x_cosine = x * scratch.cosine;
  const long double y_sine = y * sine;
  auto *const vector = const_cast<float *>(scratch.vector);
  scratch.vector[2] = 0.0f;
  scratch.input = nr::platform::ptr_to_u32(vector);
  const long double rotated_x = x_cosine - y_sine;
  scratch.output = nr::platform::ptr_to_u32(vector);
  scratch.vector[0] = static_cast<float>(rotated_x);
  const long double x_sine = x * sine;
  const long double y_cosine = y * scratch.cosine;
  scratch.frame = nr::platform::ptr_to_u32(frame);
  scratch.vector[1] = static_cast<float>(x_sine + y_cosine);

  auto *const output = reinterpret_cast<volatile float *>(scratch.output);
  const auto *const input =
      reinterpret_cast<const volatile float *>(scratch.input);
  const auto *const origin =
      reinterpret_cast<const volatile float *>(scratch.frame);
  const long double world_x = static_cast<long double>(input[0]) + origin[0];
  const long double world_y = static_cast<long double>(input[1]) + origin[1];
  const long double world_z = static_cast<long double>(input[2]) + origin[2];
  output[0] = static_cast<float>(world_x);
  output[1] = static_cast<float>(world_y);
  output[2] = static_cast<float>(world_z);
  write_track_position_005f58d0(model + 0x1c4a, vector);
}

// Main 005F58D0..005F5952. The converter writes both public argument homes.
__declspec(noinline) void __cdecl
write_track_position_005f58d0(void *output, const void *input) {
  write_frame_position<convert_track_position_0051370a>(
      output, input, [](long double value) {
        return nr::physics::x87_abi::legacy_ftol_006c5018(value).low;
      });
}

void *__thiscall TrackInitialHistory::reset_00541600() {
  return reset_initial_history(this);
}

__declspec(noinline) void *__thiscall TrackInitialHistory::write_00541640(
    std::uint32_t, std::uint64_t, std::uint64_t, std::uint64_t) {
  return write_initial_history(
      this, static_cast<const Byte *>(__builtin_frame_address(0)) + 8);
}

__declspec(noinline)
std::int32_t __thiscall TrackStageHistoryBuilder::build_00541820(
    TrackInitialHistory *destination, std::int32_t, double, std::uint8_t) {
  return build_stage_history<&TrackInitialHistory::reset_00541600,
                             crt_ceil_006c510e, crt_floor_006c503f>(
      this, destination,
      static_cast<const Byte *>(__builtin_frame_address(0)) + 0xc);
}
} // namespace nr2003::core
#endif
