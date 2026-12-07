#include "../platform/msvc_alias.h"
#include "race_crash_providers.h"

#include "embedded_car_interface.h"
#include "game_server_frame_decode.h"
#include "game_server_session_step.h"
#include "game_server_track_extended.h"
#include "game_server_track_initialize.h"
#include "physics/ai_blowover_aero.h"
#include "physics/coefficient_table.h"
#include "physics/model_initialize.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

namespace nr2003::session_stage {
void __fastcall change_vehicle_state(void *, void *, void *);
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
namespace nr2003::server {
#define PIT_CRASH_RESTORE                                                      \
  "?can_restore_previous_state@CrashRestoreState@server@nr2003@@QAE_NXZ"
#define PIT_CRASH_STORAGE "?server_zero_state_00760000@server@nr2003@@3PAEA"
#define PIT_CRASH_OFFSET 0x46e87c
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __cdecl server_simulation_tick_00546350();
void __cdecl write_track_position_005f53e0(void *, const void *);
std::uint32_t __cdecl set_track_velocity_005f55d0(std::uint32_t, const void *,
                                                  const void *);
#else
namespace nr2003::core {
#define PIT_CRASH_RESTORE                                                      \
  "?can_restore_previous_state@CrashRestoreState@core@nr2003@@QAE_NXZ"
#define PIT_CRASH_STORAGE "?main_zero_state_00761000@core@nr2003@@3PAEA"
#define PIT_CRASH_OFFSET 0x46e80c
extern std::uint8_t main_zero_state_00761000[0x84f000];
#endif

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using core::binding_compare_float;
using core::binding_load_float;
using core::binding_multiply_float;
using core::binding_store_float;
using core::binding_subtract_from_float;
using core::X87Order;

using Action = void(__thiscall *)(void *, Byte *);
using AngleAction = Word(__thiscall *)(void *, Byte *);

#ifdef _WIN32
template <class T> struct [[gnu::packed, gnu::may_alias]] Packed {
#else
template <class T> struct [[gnu::may_alias]] Packed {
#endif
  T value;
};
template <class T> volatile T &field(void *base, Word offset = 0) {
  return reinterpret_cast<volatile Packed<T> *>(static_cast<Byte *>(base) +
                                                offset)
      ->value;
}

constexpr Word sample_stride = 0x32c;
constexpr Word delay_bits = 0x42900000;
constexpr Word step_bits = 0x3ce38e39;
constexpr float settled_speed_squared = __builtin_bit_cast(float, 0x3c23d70au);
constexpr float gravity = __builtin_bit_cast(float, 0x411ccccdu);
constexpr float negative_gravity = -gravity;
constexpr float coasting_ticks = 18.0f;
constexpr unsigned idle_power_row = 14;

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
constexpr auto *auxiliary_bank =
    server_zero_state_00760000 + (0x00b31e90 - 0x00760000);
constexpr auto *crashing = server_zero_state_00760000 + PIT_CRASH_OFFSET;
constexpr auto &idle_power = coefficient_records_00749ad8[idle_power_row];
using BankModel = CrashTrackModel;
constexpr auto activate_bank = &BankModel::activate_bank_0052dbb0;
constexpr auto capture = &CrashFrameAuxiliary::capture_0059fdc0;
constexpr auto tick_now = server_simulation_tick_00546350;
// 005F5540 is a tail jump to the position writer.
constexpr auto write_position = write_track_position_005f53e0;
constexpr auto set_velocity = set_track_velocity_005f55d0;
constexpr auto extract_angles = extract_track_frame_angles_005f6fd0;
constexpr auto reset_ai_flap = nr::physics::server_reset_ai_roof_flap;
constexpr auto compute_ai_aero = nr::physics::server_compute_ai_blowover_aero_wrench;
#else
constexpr auto *auxiliary_bank = &nr::physics::model_aux_records_00b32e20[0][0];
constexpr auto *crashing = main_zero_state_00761000 + PIT_CRASH_OFFSET;
constexpr auto &idle_power =
    nr::physics::coefficient_records_0074aa70[idle_power_row];
using BankModel = TrackFrameModel;
constexpr auto activate_bank = &BankModel::activate_bank_0052e0a0;
constexpr auto capture = &CrashFrameAuxiliary::capture_005a02b0;
constexpr auto tick_now = server_simulation_tick_00546840;
constexpr auto write_position = forward_track_position_005f5a30;
constexpr auto set_velocity = set_track_velocity_005f5ac0;
constexpr auto extract_angles = extract_track_frame_angles_005f74c0;
constexpr auto reset_ai_flap = nr::physics::reset_ai_roof_flap;
constexpr auto compute_ai_aero = nr::physics::compute_ai_blowover_aero_wrench;
#endif

Byte *auxiliary(Word offset) {
  return reinterpret_cast<Byte *>(
      reinterpret_cast<std::uintptr_t>(auxiliary_bank) + offset);
}
Byte *sample(Word offset) { return auxiliary(offset + 0xccu); }

template <bool ResetAge> void suspend_model(Byte *car) {
  const auto flags = field<Word>(car, 0x139f);
  const auto index = field<Word>(car, 0x5b2);
  field<Word>(car, 0x139f) = flags & ~0x200u;
  field<Word>(car, 0x1b16) = 0;
  if constexpr (ResetAge)
    field<Word>(car, 0x1b0e) = 0;
  activate_session_model_00434780(index, 0);
  (reinterpret_cast<BankModel *>(car)->*activate_bank)(delay_bits);
}

long double square_component(Byte *frame, Word offset) {
  const auto &component = field<float>(frame, offset);
  return binding_multiply_float(binding_load_float(component), component);
}
} // namespace

// Main 0051D250 / Server 0051CD60.
void __thiscall enter_crashing(void *, Byte *car) {
  suspend_model<true>(car);
  auto *output = sample(field<Word>(car, 0x5b2) * sample_stride);
  auto *input = output + 0x98;
  __builtin_memcpy(output, input, 38u * sizeof(Word));
  field<Byte>(car, 0x1b32) = 0;
}

// Main 0051D2D0 / Server 0051CDE0.
Word __thiscall leave_crash_state(void *, Byte *car) {
  const auto index = field<Word>(car, 0x5b2);
  reset_ai_flap(index);
  activate_session_model_00434780(index, 1);
  field<Word>(car, 0x18ba) = 0;
  field<Word>(car, 0x18be) = 0;
  field<Word>(car, 0x1b0e) = 0;
  return 0;
}

// Main 0051D300 / Server 0051CE10.
__declspec(noinline) void __thiscall finish_crashing(void *state, Byte *car) {
  // Crashed calls this with the Crashing receiver in ECX.
  (void)state;
  const auto age = field<Word>(car, 0x1b0e);
  field<Word>(car, 0x1b12) = 0x48;
  field<Word>(car, 0x1b0e) = age + 1u;
  auto *const frame = field<Byte *>(car, 0x1a76);
  auto angular = square_component(frame, 0x94);
  angular += square_component(frame, 0x90);
  angular += square_component(frame, 0x8c);
  auto linear = square_component(frame, 0x14);
  linear += square_component(frame, 0x10);
  linear += square_component(frame, 0x0c);
  if (binding_compare_float(angular + linear, settled_speed_squared) ==
      X87Order::less) {
    const auto ticks = field<Word>(car, 0x1b16);
    field<Word>(car, 0x1b16) = ticks + 1u;
  } else {
    field<Word>(car, 0x1b16) = 0;
  }
  if (reinterpret_cast<CrashRestoreState *>(car)
          ->can_restore_previous_state()) {
    auto *const stage = field<void *>(car, 0x13a3);
    field<Action>(field<void *>(stage), 4)(stage, car);
  }
}

// Main 0051D3A0 / Server 0051CEB0.
Word __thiscall update_crash_frame(void *state, Byte *car) {
  const auto index = field<Word>(car, 0x5b2);
  const auto offset = index * sample_stride;
  auto *const row = sample(offset);

  auto impulse = binding_load_float(field<float>(row, 0x178));
  const auto x = field<Word>(row, 0x160);
  const auto y = field<Word>(row, 0x164);
  const auto z = field<Word>(row, 0x168);
  impulse = binding_multiply_float(impulse, negative_gravity);
  const auto roll = field<Word>(row, 0x16c);
  const auto pitch = field<Word>(row, 0x170);
  const auto yaw = field<Word>(row, 0x174);

  float aero_f1[3] = {0.0f, 0.0f, 0.0f};
  float aero_t1[3] = {0.0f, 0.0f, 0.0f};
  const float step_dt = __builtin_bit_cast(float, step_bits);
  const bool have_aero1 = compute_ai_aero(
      car, reinterpret_cast<const float *>(row + 0x58),
      reinterpret_cast<const float *>(row + 0x0c),
      reinterpret_cast<const float *>(row + 0x8c), aero_f1, aero_t1, true,
      step_dt, false);
  if (have_aero1) {
    binding_store_float(row + 0x160, binding_load_float(aero_f1[0]));
    binding_store_float(row + 0x164, binding_load_float(aero_f1[1]));
    binding_store_float(row + 0x168, impulse + binding_load_float(aero_f1[2]));
    binding_store_float(row + 0x16c, binding_load_float(aero_t1[0]));
    binding_store_float(row + 0x170, binding_load_float(aero_t1[1]));
    binding_store_float(row + 0x174, binding_load_float(aero_t1[2]));
  } else {
    binding_store_float(row + 0x168, impulse);
    field<Word>(row, 0x160) = 0;
    field<Word>(row, 0x164) = 0;
    field<Word>(row, 0x16c) = 0;
    field<Word>(row, 0x170) = 0;
    field<Word>(row, 0x174) = 0;
  }
  core::advance_car_samples_005f60c0(row, step_bits);

  const auto gravity_step = binding_multiply_float(
      binding_load_float(field<float>(row, 0x178)), gravity);
  float aero_f2[3] = {0.0f, 0.0f, 0.0f};
  float aero_t2[3] = {0.0f, 0.0f, 0.0f};
  const bool have_aero2 = compute_ai_aero(
      car, reinterpret_cast<const float *>(row + 0xf0),
      reinterpret_cast<const float *>(row + 0xa4),
      reinterpret_cast<const float *>(row + 0x124), aero_f2, aero_t2, false,
      0.0f, false);
  if (have_aero2) {
    binding_store_float(row + 0x160, binding_load_float(field<float>(row, 0x160)) +
                                         binding_load_float(aero_f2[0]));
    binding_store_float(row + 0x164, binding_load_float(field<float>(row, 0x164)) +
                                         binding_load_float(aero_f2[1]));
    binding_store_float(
        row + 0x168,
        binding_subtract_from_float(gravity_step, field<float>(row, 0x168)) +
            binding_load_float(aero_f2[2]));
    binding_store_float(row + 0x16c, binding_load_float(field<float>(row, 0x16c)) +
                                         binding_load_float(aero_t2[0]));
    binding_store_float(row + 0x170, binding_load_float(field<float>(row, 0x170)) +
                                         binding_load_float(aero_t2[1]));
    binding_store_float(row + 0x174, binding_load_float(field<float>(row, 0x174)) +
                                         binding_load_float(aero_t2[2]));
  } else {
    binding_store_float(row + 0x168, binding_subtract_from_float(
                                         gravity_step, field<float>(row, 0x168)));
  }
  core::apply_car_samples_005f6320(row, step_bits);
  field<Word>(row, 0x160) = x;
  field<Word>(row, 0x164) = y;
  field<Word>(row, 0x168) = z;
  field<Word>(row, 0x16c) = roll;
  field<Word>(row, 0x170) = pitch;
  field<Word>(row, 0x174) = yaw;

  write_position(field<void *>(car, 0x1a76), row + 0x98);
  set_velocity(field<Word>(car, 0x1a76), row + 0xa4, row + 0x124);
  field<AngleAction>(field<void *>(state), 0x10)(state, car);
  const auto tick = tick_now();
  const auto mode = field<Word>(car, 0x21ec);
  const auto *frame = field<const void *>(car, 0x1a76);
  // Both receivers use the same cached stride; capture takes the raw index.
  (reinterpret_cast<CrashFrameAuxiliary *>(auxiliary(offset))->*capture)(
      index, frame, tick, mode);
  field<Word>(row, 0x19c) = 1;

  const auto age = static_cast<long double>(field<std::int32_t>(car, 0x1b0e));
  if (binding_compare_float(age, coasting_ticks) == X87Order::greater) {
    field<Word>(car, 0x1876) = 0xbbf7caa7u;
    field<Word>(car, 0x1902) = __builtin_bit_cast(
        Word, static_cast<const volatile float &>(idle_power.value));
  } else {
    field<Word>(car, 0x1876) = 0;
  }
  field<Word>(car, 0x188e) = 0;
  return 0;
}

// Main 0051D550 / Server 0051D060.
Word __thiscall update_crash_angles(void *, Byte *car) {
  auto *const row = sample(field<Word>(car, 0x5b2) * sample_stride);
  core::write_track_quaternion_005f5a60(field<void *>(car, 0x1a76),
                                        row + 0x114);
  const auto result =
      extract_angles(car + 0x18aa, car + 0x18ca, car + 0x18ce, row + 0xf0);
  const auto pitch = field<Word>(car, 0x18ca);
  const auto roll = field<Word>(car, 0x18ce);
  field<Word>(car, 0x18d6) = pitch;
  field<Word>(car, 0x18de) = roll;
  return result;
}

// Main 0051D5C0 / Server 0051D0D0.
void __thiscall enter_crashed(void *, Byte *car) {
  suspend_model<false>(car);
  field<Byte>(car, 0x1b32) = 0;
}

// Main 0051D610 / Server 0051D120.
void __thiscall finish_crashed(void *, Byte *car) {
  finish_crashing(crashing, car);
  if (!field<Word>(car, 0x1b16))
    session_stage::change_vehicle_state(car, nullptr, crashing);
}

// Main 0051F7F0 / Server 0051F300.
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
Byte __cdecl dispatch_crash_if_pit_motion_cannot_continue_0051f300(Byte *car) {
#else
Byte __cdecl dispatch_crash_if_pit_motion_cannot_continue_0051f7f0(Byte *car) {
#endif
  if (reinterpret_cast<CrashRestoreState *>(car)
          ->can_restore_previous_state()) {
    return 0;
  }
  session_stage::change_vehicle_state(car, nullptr, crashing);
  auto *const state = field<void *>(car, 0x13a7);
  field<Action>(field<void *>(state), 0x0c)(state, car);
  return 1;
}
#undef PIT_CRASH_OFFSET
#undef PIT_CRASH_STORAGE
#undef PIT_CRASH_RESTORE
}
