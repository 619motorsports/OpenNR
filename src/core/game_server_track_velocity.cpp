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

#if !defined(NR2003_EXTENDED_X87) || !defined(__clang__) || !defined(__i386__)
#error Track velocity requires the Clang i386 extended precision rule.
#endif
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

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
  struct [[gnu::packed, gnu::may_alias]] Cell {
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
  // AT&T fsubrp here encodes DE E9: ST(1) minus ST(0), then pop.
  if constexpr (Subtract) {
    __asm__ volatile(
        "flds %[first]; fmuls %[first_coefficient];"
        "flds %[second]; fmuls %[second_coefficient];"
        "fsubrp %%st, %%st(1); fstps %[lane]"
        : [lane] "=m"(controller_field<float>(destination))
        : [first] "m"(first), [first_coefficient] "m"(first_coefficient),
          [second] "m"(second), [second_coefficient] "m"(second_coefficient)
        : "st", "st(1)", "memory");
  } else {
    __asm__ volatile(
        "flds %[first]; fmuls %[first_coefficient];"
        "flds %[second]; fmuls %[second_coefficient];"
        "faddp %%st, %%st(1); fstps %[lane]"
        : [lane] "=m"(controller_field<float>(destination))
        : [first] "m"(first), [first_coefficient] "m"(first_coefficient),
          [second] "m"(second), [second_coefficient] "m"(second_coefficient)
        : "st", "st(1)", "memory");
  }
}

template <bool CounterRotate>
__forceinline void rotate_pit_motion_components(const void *car, void *dst_a,
                                                void *dst_b,
                                                const void *frame) {
  // The first store precedes the second lane's reads from these same homes
  // and packed coefficients. Neither product is rounded to a memory slot.
  const auto &a = controller_field(frame, 0x14);
  const auto &b = controller_field(frame, 0x18);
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
  // Rotate reads the physical homes, not the optimizer's formal parameters.
  ControllerWord eax, ecx, edx;
  __asm__ volatile(
      "pushl %[b]; pushl %[a]; pushl %[dst_b]; pushl %[dst_a]; pushl %[car];"
      "call %P[entry]; addl $20, %%esp"
      : "=a"(eax), "=c"(ecx), "=d"(edx)
      : [b] "r"(b), [a] "r"(a), [dst_b] "r"(dst_b), [dst_a] "r"(dst_a),
        [car] "r"(car), [entry] "i"(Rotate)
      : "cc", "st", "st(1)", "memory");
}

template <auto Rotate>
__forceinline void apply_pit_motion_correction(Byte *car) {
  const auto correction_b = controller_field(car, 0x194e);
  const auto correction_a = controller_field(car, 0x194a);
  call_pit_motion_rotation<Rotate>(car, car + 0x1956, car + 0x195a,
                                   correction_a, correction_b);

  ControllerWord motion_a, motion_b;
  __asm__ volatile("flds %[offset]; movl %[raw_b], %[b]; movl %[raw_a], %[a];"
                   "fadds %[corrected]; fstps %[corrected]"
                   : [b] "=&r"(motion_b), [a] "=&r"(motion_a),
                     [corrected] "+m"(controller_field<float>(car, 0x1956))
                   : [offset] "m"(controller_field<float>(car, 0x1d4e)),
                     [raw_b] "m"(controller_field(car, 0x188a)),
                     [raw_a] "m"(controller_field(car, 0x1872))
                   : "st", "memory");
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
extern "C" void stage_history_writer() __asm__(
    "?write_00541150@TrackInitialHistory@server@nr2003@@QAEPAXI_K00@Z");
#else
extern "C" void stage_history_writer() __asm__(
    "?write_00541640@TrackInitialHistory@core@nr2003@@QAEPAXI_K00@Z");
#endif

// The writer reads its physical homes, which a C++ call can optimize away.
__forceinline void write_stage_history_slot(void *destination,
                                            ControllerWord index,
                                            ControllerWord low,
                                            ControllerWord high) {
  ControllerWord result, scratch;
  __asm__ volatile("pushl $0; pushl $0; pushl $0x3ff00000; pushl $0;"
                   "pushl %[high]; pushl %[low]; pushl %[index]; call %P[entry]"
                   : "+c"(destination), "=a"(result), "=d"(scratch)
                   : [high] "ri"(high), [low] "ri"(low), [index] "ri"(index),
                     [entry] "i"(&stage_history_writer)
                   : "cc", "memory");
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

  ControllerWord timestamp[2];
  ControllerWord interval[2];
  std::int32_t count;
  if (axis_mode) {
    count = controller_field<std::int32_t>(homes);
    // The native LEA/TEST observes the signed interpretation after wrapping.
    if (__builtin_bit_cast(std::int32_t,
                           ControllerWord(count) + ControllerWord(index)) > 0) {
      double rounded;
      __asm__ volatile(
          "fldl %[length]; fdivl %[axis]; fsubl %[one];"
          "subl $8, %%esp; fstpl (%%esp); call %P[ceil]; addl $8, %%esp"
          : "=t"(rounded)
          : [length] "m"(controller_field<double>(receiver, 8)),
            [axis] "m"(controller_field<double>(receiver, 0x68)),
            [one] "m"(stage_history_one), [ceil] "i"(Ceil)
          : "eax", "ecx", "edx", "cc", "memory");
      count = controller_field<std::int32_t>(homes);
      timestamp[0] = controller_field(receiver, 0x78);
      __asm__ volatile("fmull %1"
                       : "+t"(rounded)
                       : "m"(controller_field<double>(receiver, 0x68))
                       : "memory");
      const auto divisor = __builtin_bit_cast(
          std::int32_t, ControllerWord(count) - ControllerWord(index));
      timestamp[1] = controller_field(receiver, 0x7c);
      __asm__ volatile("fildl %2; fdivrp %%st, %%st(1); fstpl %0"
                       : "=m"(interval)
                       : "t"(rounded), "m"(divisor)
                       : "st", "memory");
    } else {
      count = controller_field<std::int32_t>(homes);
      controller_field<std::int32_t>(destination, 0x18) = count;
      return count;
    }
  } else {
    count = controller_field<std::int32_t>(homes);
    timestamp[0] = controller_field(receiver, 0x78);
    const auto divisor = __builtin_bit_cast(
        std::int32_t, ControllerWord(count) - ControllerWord(index) + 1u);
    timestamp[1] = controller_field(receiver, 0x7c);
    __asm__ volatile("fildl %1; fdivrl %2; fstpl %0"
                     : "=m"(interval)
                     : "m"(divisor), "m"(controller_field<double>(receiver, 8))
                     : "st", "memory");
  }

  std::uint16_t status;
  __asm__ volatile("fldl %1; fcompl %2; fnstsw %%ax"
                   : "=a"(status)
                   : "m"(interval), "m"(controller_field<double>(homes, 4))
                   : "st", "memory");
  if ((status & 0x4100) == 0) {
    const auto low = controller_field(homes, 4);
    const auto high = controller_field(homes, 8);
    controller_field(interval) = low;
    controller_field(interval, 4) = high;
  }

  const auto limit = count < 5 ? count : 5;
  for (; index < limit; ++index) {
    // Keep the spilled timestamp locally and stage the floor operand
    // directly in its outgoing home.
    double rounded;
    __asm__ volatile(
        "fldl %[time]; faddl %[interval]; fstpl %[time]; fldl %[time];"
        "faddl %[one]; fsubl %[origin]; subl $8, %%esp; fstpl (%%esp);"
        "call %P[floor]; addl $8, %%esp"
        : "=t"(rounded), [time] "+m"(timestamp)
        : [interval] "m"(interval), [one] "m"(stage_history_one),
          [origin] "m"(controller_field<double>(receiver, 0x70)),
          [floor] "i"(Floor)
        : "eax", "ecx", "edx", "cc", "memory");
    ControllerWord record[2];
    __asm__ volatile("faddl %2; fstpl %0"
                     : "=m"(record)
                     : "t"(rounded),
                       "m"(controller_field<double>(receiver, 0x70))
                     : "st", "memory");
    write_stage_history_slot(destination, index, record[0], record[1]);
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
  std::int32_t kind;
  __asm__ volatile("movswl (%1), %0" : "=r"(kind) : "r"(row) : "memory");
  return kind;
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
  auto scale = core::binding_load_float(use_scale ? controller_enabled
                                                  : controller_disabled);
  // Keep the scale on the x87 stack after writing its single-precision copy.
  __asm__ volatile("fsts %1; fmuls %2"
                   : "+t"(scale),
                     "=m"(controller_field<float>(controller, 0x554))
                   : "m"(controller_scale)
                   : "memory");
  controller_field(controller, 0x55c) = 0x488d9a00;
  controller_field(controller, 0x560) = 0;
  controller_field(controller, 0x494) = 0;
  controller_field(controller, 0x498) = 0;
  controller_field(controller, 0x48c) = 0;
  controller_field(controller, 0x490) = 0;
  __asm__ volatile("fstps %0"
                   : "=m"(controller_field<float>(controller, 0x484))
                   : "t"(scale)
                   : "st", "memory");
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
// .local/paired-pit-motion-output-and-tail-native.json
#if defined(NR2003_SERVER_FRAME_POSITION)
namespace nr2003::server {
extern const std::uint8_t track_child_update_speed_bias_006eee48[4];
#define PIT_MOTION_OUTPUT_SCALE track_child_update_speed_bias_006eee48
__declspec(naked) void *__cdecl write_pit_motion_outputs_0051d790
#else
namespace nr2003::core {
extern const std::uint8_t track_child_update_speed_bias_006efe48[4];
#define PIT_MOTION_OUTPUT_SCALE track_child_update_speed_bias_006efe48
__declspec(naked) void *__cdecl write_pit_motion_outputs_0051dc80
#endif
    (const void *, void *, void *) {
  // Keep the native stack layout: stores may alias input data or argument
  // homes, and the car home is reused as the pointer to the three spills.
  __asm {
    sub esp, 0xc
    mov edx, dword ptr [esp + 0x10]
    mov ecx, dword ptr [esp + 0x14]
    push ebx

        // Scale frame +0xc/+0x10/+0x14, storing each component as it is read.
    mov eax, dword ptr [edx + 0x1a76]
    add eax, 0xc
    fld dword ptr [eax]
    fmul dword ptr [PIT_MOTION_OUTPUT_SCALE]
    fstp dword ptr [ecx]
    fld dword ptr [eax + 4]
    fmul dword ptr [PIT_MOTION_OUTPUT_SCALE]
    fstp dword ptr [ecx + 4]
    fld dword ptr [eax + 8]
    fmul dword ptr [PIT_MOTION_OUTPUT_SCALE]
    mov eax, dword ptr [esp + 0x1c]
    fstp dword ptr [ecx + 8]

    // Keep one extended scalar live across the three basis products.
    fld dword ptr [edx + 0x1876]
    fld st(0)
    fmul dword ptr [edx + 0x1aa6]
    fstp dword ptr [eax]
    fld st(0)
    fmul dword ptr [edx + 0x1aaa]
    fstp dword ptr [eax + 4]
    fmul dword ptr [edx + 0x1aae]
    fstp dword ptr [eax + 8]

    // Round all three products to binary32 before reading the output.
    fld dword ptr [edx + 0x188e]
    fld st(0)
    fmul dword ptr [edx + 0x1ab2]
    lea eax, [esp + 4]
    mov dword ptr [esp + 0x14], eax
    fstp dword ptr [esp + 4]
    fld st(0)
    fmul dword ptr [edx + 0x1ab6]
    fstp dword ptr [esp + 8]
    fmul dword ptr [edx + 0x1aba]
    fstp dword ptr [esp + 0xc]

    // FXCH turns ST(0..2) from Z/Y/X into X/Y/Z before the three stores.
    mov eax, dword ptr [esp + 0x1c]
    mov ebx, dword ptr [esp + 0x1c]
    mov ecx, dword ptr [esp + 0x14]
    fld dword ptr [ebx]
    fadd dword ptr [ecx]
    fld dword ptr [ebx + 4]
    fadd dword ptr [ecx + 4]
    fld dword ptr [ebx + 8]
    fadd dword ptr [ecx + 8]
    fxch st(2)
    fstp dword ptr [eax]
    fstp dword ptr [eax + 4]
    fstp dword ptr [eax + 8]

    // Reload the frame only after the preceding output stores.
    mov eax, dword ptr [edx + 0x1a76]
    lea ecx, [esp + 4]
    fld dword ptr [edx + 0x18be]
    add eax, 0x24
    mov dword ptr [esp + 0x14], ecx
    fld st(0)
    fmul dword ptr [eax]
    fstp dword ptr [esp + 4]
    fld st(0)
    fmul dword ptr [eax + 4]
    fstp dword ptr [esp + 8]
    fmul dword ptr [eax + 8]
    fstp dword ptr [esp + 0xc]

    mov eax, dword ptr [esp + 0x1c]
    mov ebx, dword ptr [esp + 0x1c]
    mov ecx, dword ptr [esp + 0x14]
    fld dword ptr [ebx]
    fadd dword ptr [ecx]
    fld dword ptr [ebx + 4]
    fadd dword ptr [ecx + 4]
    fld dword ptr [ebx + 8]
    fadd dword ptr [ecx + 8]
    fxch st(2)
    fstp dword ptr [eax]
    fstp dword ptr [eax + 4]
    fstp dword ptr [eax + 8]
    pop ebx
    add esp, 0xc
    ret
  }
}
#undef PIT_MOTION_OUTPUT_SCALE
} // namespace nr2003::{core,server}

// Main 0051DD90..0051E0BF / Server 0051D8A0..0051DBCF (end exclusive).
// .local/paired-pit-motion-output-and-tail-native.json
#if defined(NR2003_SERVER_FRAME_POSITION)
#define PIT_TAIL_EDITION(main, server) server
#define PIT_TAIL_AUXILIARY_RECORDS server_zero_state_00760000 + 0x3d1e90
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

// Name the real thiscall entry for inline assembly; no adapter is emitted.
extern "C" void pit_motion_capture_abi() __asm__(PIT_TAIL_EDITION(
    "?capture_005a02b0@CrashFrameAuxiliary@core@nr2003@@QAEIIPBXII@Z",
    "?capture_0059fdc0@CrashFrameAuxiliary@server@nr2003@@QAEIIPBXII@Z"));
} // namespace

__declspec(naked) std::uint32_t __cdecl
PIT_TAIL_EDITION(update_pit_motion_tail_0051dd90,
                 update_pit_motion_tail_0051d8a0)(std::uint8_t *,
                                                  std::uint32_t) {
  __asm {
    // Read the physical incoming homes and preserve the output call's spills.
    sub esp, 0x74
    push ebx
    push esi
    mov esi, dword ptr [esp + 0x80]
    push edi
    lea eax, [esp + 0x48]
    lea edi, [esi + 0x1916]
    push edi
    push eax
    push esi
    call PIT_TAIL_EDITION(write_pit_motion_outputs_0051dc80, write_pit_motion_outputs_0051d790)
    fld dword ptr [edi]
    fmul dword ptr [PIT_TAIL_EDITION(track_half_006ea44c, session_half_006e944c)]
    lea ecx, [esp + 0x3c]
    lea edx, [esp + 0x54]
    lea eax, [esp + 0x3c]
    add esp, 0xc
    mov dword ptr [esp + 0xc], ecx
    mov dword ptr [esp + 0x10], edx
    fstp dword ptr [esp + 0x30]
    fld dword ptr [edi + 4]
    fmul dword ptr [PIT_TAIL_EDITION(track_half_006ea44c, session_half_006e944c)]
    mov dword ptr [esp + 0x14], eax
    fstp dword ptr [esp + 0x34]
    fld dword ptr [edi + 8]
    fmul dword ptr [PIT_TAIL_EDITION(track_half_006ea44c, session_half_006e944c)]
    fstp dword ptr [esp + 0x38]
    mov eax, dword ptr [esp + 0x14]
    mov ebx, dword ptr [esp + 0x10]
    mov ecx, dword ptr [esp + 0xc]
    fld dword ptr [ebx]
    fadd dword ptr [ecx]
    fld dword ptr [ebx + 4]
    fadd dword ptr [ecx + 4]
    fld dword ptr [ebx + 8]
    fadd dword ptr [ecx + 8]
    fxch st(2)
    fstp dword ptr [eax]
    fstp dword ptr [eax + 4]
    fstp dword ptr [eax + 8]

    // Optional heading correction: m64 bounds, m32 wrap and status branches.
    mov al, byte ptr [esp + 0x88]
    test al, al
    je pit_motion_vectors
    fld dword ptr [esi + 0x1b58]
    fsub dword ptr [esi + 0x18aa]
    fcom qword ptr [PIT_TAIL_EDITION(track_constant_006e97f8, pit_pi_006e87f8)]
    fnstsw ax
    and eax, 0x4100
    jne pit_motion_lower_bound
  pit_motion_wrap_positive:
    fsub dword ptr [PIT_TAIL_EDITION(auxiliary_turn_006ee484, pit_turn_006ed484)]
    fcom qword ptr [PIT_TAIL_EDITION(track_constant_006e97f8, pit_pi_006e87f8)]
    fnstsw ax
    and eax, 0x4100
    je pit_motion_wrap_positive
    jmp pit_motion_heading_gain
  pit_motion_lower_bound:
    fcom qword ptr [PIT_TAIL_EDITION(track_constant_006f4638, pit_negative_pi_006f3638)]
    fnstsw ax
    test ah, 5
    jp pit_motion_heading_gain
  pit_motion_wrap_negative:
    fadd dword ptr [PIT_TAIL_EDITION(auxiliary_turn_006ee484, pit_turn_006ed484)]
    fcom qword ptr [PIT_TAIL_EDITION(track_constant_006f4638, pit_negative_pi_006f3638)]
    fnstsw ax
    test ah, 5
    jnp pit_motion_wrap_negative
  pit_motion_heading_gain:
    fmul dword ptr [pit_heading_gain]
    fld dword ptr [esi + 0x18ae]
    fmul dword ptr [pit_heading_damping]
    fsubp st(1), st(0)
    fst dword ptr [esi + 0x18b2]
    fadd dword ptr [esi + 0x18ae]
    fstp dword ptr [esi + 0x18ae]

     // Construct position and linear velocity in the original stack homes.
  pit_motion_vectors:
    mov edx, dword ptr [esi + 0x1a76]
    lea ecx, [esp + 0x30]
    lea eax, [esp + 0x54]
    mov dword ptr [esp + 0x14], ecx
    mov dword ptr [esp + 0x10], edx
    mov dword ptr [esp + 0xc], eax
    mov eax, dword ptr [esp + 0xc]
    mov ebx, dword ptr [esp + 0x10]
    mov ecx, dword ptr [esp + 0x14]
    fld dword ptr [ebx]
    fadd dword ptr [ecx]
    fld dword ptr [ebx + 4]
    fadd dword ptr [ecx + 4]
    fld dword ptr [ebx + 8]
    fadd dword ptr [ecx + 8]
    fxch st(2)
    fstp dword ptr [eax]
    fstp dword ptr [eax + 4]
    fstp dword ptr [eax + 8]
    lea ecx, [esp + 0x48]
    lea edx, [esp + 0x18]
    mov dword ptr [esp + 0x14], edi
    mov dword ptr [esp + 0x10], ecx
    mov dword ptr [esp + 0xc], edx
    mov eax, dword ptr [esp + 0xc]
    mov ebx, dword ptr [esp + 0x10]
    mov ecx, dword ptr [esp + 0x14]
    fld dword ptr [ebx]
    fadd dword ptr [ecx]
    fld dword ptr [ebx + 4]
    fadd dword ptr [ecx + 4]
    fld dword ptr [ebx + 8]
    fadd dword ptr [ecx + 8]
    fxch st(2)
    fstp dword ptr [eax]
    fstp dword ptr [eax + 4]
    fstp dword ptr [eax + 8]
    fld dword ptr [esp + 0x18]
    fmul dword ptr [PIT_TAIL_EDITION(track_child_forward_scale_006f410c, pit_velocity_scale_006f310c)]
    mov ecx, dword ptr [esi + 0x1a76]
    lea eax, [esp + 0x54]
    push eax
    push ecx
    fstp dword ptr [esp + 0x20]
    fld dword ptr [esp + 0x24]
    fmul dword ptr [PIT_TAIL_EDITION(track_child_forward_scale_006f410c, pit_velocity_scale_006f310c)]
    fstp dword ptr [esp + 0x24]
    fld dword ptr [esp + 0x28]
    fmul dword ptr [PIT_TAIL_EDITION(track_child_forward_scale_006f410c, pit_velocity_scale_006f310c)]
    fstp dword ptr [esp + 0x28]
     // Server 005F5540 is a single JMP to its position writer.
    call PIT_TAIL_EDITION(forward_track_position_005f5a30, write_track_position_005f53e0)
    mov edx, dword ptr [esi + 0x1a76]
    mov dword ptr [esp + 0x2c], 0
    push edx
    call PIT_TAIL_EDITION(nr::physics::track_surface_distance_scale_00516e5a, track_surface_distance_scale_0051696a)
    fmul dword ptr [esi + 0x1a96]
    mov edx, dword ptr [esi + 0x1a76]
    lea eax, [esp + 0x30]
    lea ecx, [esp + 0x24]
    push eax
    fmul dword ptr [esi + 0x1872]
    push ecx
    push edx
    fmul dword ptr [PIT_TAIL_EDITION(track_child_forward_scale_006f410c, pit_velocity_scale_006f310c)]
    fstp dword ptr [esp + 0x40]
    fld dword ptr [esi + 0x18ae]
    fmul dword ptr [PIT_TAIL_EDITION(track_child_forward_scale_006f410c, pit_velocity_scale_006f310c)]
    fstp dword ptr [esp + 0x44]
    call PIT_TAIL_EDITION(set_track_velocity_005f5ac0, set_track_velocity_005f55d0)

     // Integrate the quaternion; leave all cdecl arguments until the last call.
    fld dword ptr [esp + 0x3c]
    fmul dword ptr [PIT_TAIL_EDITION(track_child_update_speed_margin_006f4988, pit_angular_step_006f3988)]
    mov ecx, dword ptr [esi + 0x1a76]
    lea eax, [esp + 0x54]
    add ecx, 0x7c
    push eax
    lea edx, [esp + 0x8c]
    push ecx
    fstp dword ptr [esp + 0x5c]
    fld dword ptr [esp + 0x48]
    fmul dword ptr [PIT_TAIL_EDITION(track_child_update_speed_margin_006f4988, pit_angular_step_006f3988)]
    push edx
    fstp dword ptr [esp + 0x64]
    fld dword ptr [esp + 0x50]
    fmul dword ptr [PIT_TAIL_EDITION(track_child_update_speed_margin_006f4988, pit_angular_step_006f3988)]
    fstp dword ptr [esp + 0x68]
    call network::auxiliary_quaternion_delta_005f7150
    mov eax, dword ptr [esi + 0x1a76]
    fld dword ptr [esp + 0x94]
    fadd dword ptr [eax + 0x7c]
    add eax, 0x7c
    fstp dword ptr [esp + 0x84]
    fld dword ptr [esp + 0x98]
    fadd dword ptr [eax + 4]
    fstp dword ptr [esp + 0x88]
    fld dword ptr [esp + 0x9c]
    fadd dword ptr [eax + 8]
    fstp dword ptr [esp + 0x8c]
    fld dword ptr [esp + 0xa0]
    fadd dword ptr [eax + 0xc]
    lea eax, [esp + 0x84]
    push eax
    fstp dword ptr [esp + 0x94]
    call network::normalize_auxiliary_quaternion_005f6ff0
    lea ecx, [esp + 0x88]
    push ecx
    mov edx, dword ptr [esi + 0x1a76]
    push edx
    call core::write_track_quaternion_005f5a60
    mov ecx, dword ptr [esi + 0x13a7]
    add esp, 0x30

     // The virtual call and optional capture each pop their own arguments.
    mov eax, dword ptr [ecx]
    push esi
    call dword ptr [eax + 0x10]
    test byte ptr [esi + 0x139f], 0x10
    jne pit_motion_finish
    call PIT_TAIL_EDITION(server_simulation_tick_00546840, server_simulation_tick_00546350)
    mov edi, dword ptr [esi + 0x5b2]
    mov ebx, dword ptr [esi + 0x21ec]
    push eax
    call PIT_TAIL_EDITION(network::count10_005cebb0, count10_005ce6c0)
    add esp, 4
    mov ecx, dword ptr [esi + 0x1a76]
    push ebx
    push eax
    lea eax, [edi + 4*edi]
    push ecx
    push edi
    lea edx, [eax + 4*eax]
    lea eax, [edi + 4*edx]
    lea ecx, [edi + 2*eax]
    lea ecx, [4*ecx + PIT_TAIL_AUXILIARY_RECORDS]
    call pit_motion_capture_abi

         // Preserve the last callee's EAX on both paths.
  pit_motion_finish:
    fld dword ptr [esi + 0x191e]
    fsub dword ptr [PIT_TAIL_EDITION(track_pair_small_006e9814, pit_distance_bias_006e8814)]
    pop edi
    fstp dword ptr [esi + 0x191e]
    pop esi
    pop ebx
    add esp, 0x74
    ret
  }
}
} // namespace nr2003::{core,server}
#undef PIT_TAIL_AUXILIARY_RECORDS
#undef PIT_TAIL_EDITION

#if defined(NR2003_SERVER_FRAME_POSITION)
namespace nr2003::server {
__declspec(noinline) void __cdecl
rotate_pit_motion_components_0051d6e0(const void *car, void *dst_a, void *dst_b,
                                      ControllerWord, ControllerWord) {
  rotate_pit_motion_components<false>(car, dst_a, dst_b,
                                      __builtin_frame_address(0));
}

__declspec(noinline) void __cdecl
apply_pit_motion_correction_0051d680(Byte *car) {
  apply_pit_motion_correction<rotate_pit_motion_components_0051d6e0>(car);
}

__declspec(noinline) void __cdecl counter_rotate_pit_motion_components_0051d750(
    const void *car, void *dst_a, void *dst_b, ControllerWord, ControllerWord) {
  rotate_pit_motion_components<true>(car, dst_a, dst_b,
                                     __builtin_frame_address(0));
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
                                      ControllerWord, ControllerWord) {
  rotate_pit_motion_components<false>(car, dst_a, dst_b,
                                      __builtin_frame_address(0));
}

__declspec(noinline) void __cdecl
apply_pit_motion_correction_0051db70(Byte *car) {
  apply_pit_motion_correction<rotate_pit_motion_components_0051dbd0>(car);
}

__declspec(noinline) void __cdecl counter_rotate_pit_motion_components_0051dc40(
    const void *car, void *dst_a, void *dst_b, ControllerWord, ControllerWord) {
  rotate_pit_motion_components<true>(car, dst_a, dst_b,
                                     __builtin_frame_address(0));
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
    std::uint32_t) __asm__("?calculate_track_frame_005f5960@physics@nr@@"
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
  static_assert(sizeof(Scratch) == 32);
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
  track_velocity_abi::calculate_track_frame_words(reinterpret_cast<Word>(frame),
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
  scratch.input = reinterpret_cast<Word>(vector);
  const long double rotated_x = x_cosine - y_sine;
  scratch.output = reinterpret_cast<Word>(vector);
  scratch.vector[0] = static_cast<float>(rotated_x);
  const long double x_sine = x * sine;
  const long double y_cosine = y * scratch.cosine;
  scratch.frame = reinterpret_cast<Word>(frame);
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
