#include "race_crash_providers.h"

#include "embedded_car_interface.h"
#include "game_server_frame_decode.h"
#include "game_server_session_step.h"
#include "game_server_track_extended.h"
#include "game_server_track_initialize.h"
#include "physics/coefficient_table.h"
#include "physics/model_initialize.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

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

template <class T> struct [[gnu::packed, gnu::may_alias]] Packed {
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
  Word count = 38;
  __asm__ volatile("rep movsl"
                   : "+D"(output), "+S"(input), "+c"(count)
                   :
                   : "memory");
  field<Byte>(car, 0x1b32) = 0;
}

// Main 0051D2D0 / Server 0051CDE0.
Word __thiscall leave_crash_state(void *, Byte *car) {
  activate_session_model_00434780(field<Word>(car, 0x5b2), 1);
  field<Word>(car, 0x18ba) = 0;
  field<Word>(car, 0x18be) = 0;
  field<Word>(car, 0x1b0e) = 0;
  return 0;
}

// Main 0051D300 / Server 0051CE10.
__declspec(noinline) void __thiscall finish_crashing(void *state, Byte *car) {
  // Crashed calls this with the Crashing receiver in ECX.
  __asm__ volatile("" : : "c"(state));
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
  binding_store_float(row + 0x168, impulse);
  const auto yaw = field<Word>(row, 0x174);
  field<Word>(row, 0x160) = 0;
  field<Word>(row, 0x164) = 0;
  field<Word>(row, 0x16c) = 0;
  field<Word>(row, 0x170) = 0;
  field<Word>(row, 0x174) = 0;
  core::advance_car_samples_005f60c0(row, step_bits);

  const auto gravity_step = binding_multiply_float(
      binding_load_float(field<float>(row, 0x178)), gravity);
  binding_store_float(row + 0x168, binding_subtract_from_float(
                                       gravity_step, field<float>(row, 0x168)));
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

  unsigned short age_status;
  __asm__ volatile("fildl %1; fcomps %2; fnstsw %%ax"
                   : "=a"(age_status)
                   : "m"(field<std::int32_t>(car, 0x1b0e)), "m"(coasting_ticks)
                   : "st");
  if ((age_status & 0x4100u) == 0) {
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

// Main 0051F7F0 / Server 0051F300. Keep upper EAX from the predicate or
// callback.
#define PIT_STRINGIFY_INNER(value) #value
#define PIT_STRINGIFY(value) PIT_STRINGIFY_INNER(value)
#define PIT_CRASH_PUSH                                                         \
  "pushl $\"" PIT_CRASH_STORAGE "\"+" PIT_STRINGIFY(PIT_CRASH_OFFSET) "\n\t"
#define PIT_CRASH_TRANSITION                                                   \
  "calll \"?change_vehicle_state@session_stage@nr2003@@YIXPAX00@Z\"\n\t"
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
__declspec(naked) Byte __cdecl
dispatch_crash_if_pit_motion_cannot_continue_0051f300(Byte *) {
#else
__declspec(naked) Byte __cdecl
dispatch_crash_if_pit_motion_cannot_continue_0051f7f0(Byte *) {
#endif
  __asm__ volatile("pushl %esi\n\t"
                   "movl 8(%esp), %esi\n\t"
                   "movl %esi, %ecx\n\t"
                   "calll \"" PIT_CRASH_RESTORE "\"\n\t"
                   "testb %al, %al\n\t"
                   "jne 1f\n\t" PIT_CRASH_PUSH
                   "movl %esi, %ecx\n\t" PIT_CRASH_TRANSITION
                   "movl 0x13a7(%esi), %ecx\n\t"
                   "pushl %esi\n\t"
                   "movl (%ecx), %eax\n\t"
                   "calll *0xc(%eax)\n\t"
                   "movb $1, %al\n\t"
                   "popl %esi\n\t"
                   "retl\n"
                   "1:\n\t"
                   "xorb %al, %al\n\t"
                   "popl %esi\n\t"
                   "retl");
}
#undef PIT_CRASH_TRANSITION
#undef PIT_CRASH_PUSH
#undef PIT_STRINGIFY
#undef PIT_STRINGIFY_INNER
#undef PIT_CRASH_OFFSET
#undef PIT_CRASH_STORAGE
#undef PIT_CRASH_RESTORE
}
