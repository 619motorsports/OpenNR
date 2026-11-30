#include "game_server_track_dependencies.h"
#include "game_main.h"
#include "graphics/main_model_render_selection.h"
#include "network/session_protected_double.h"
#include "physics/coefficient_table.h"
#include "physics/damage_condition_input.h"
#include "physics/damage_update.h"
#include "physics/track_coordinates.h"
#include "physics/track_surface_population.h"
#include "random.h"
#include "recorded_model_activation.h"
#include "session_model_geometry.h"
#include "vehicle_state_startup.h"
#include "x87_integer.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON

namespace nr2003 {
#if defined(NR2003_SERVER_FOREGROUND)
namespace server {
std::uint32_t auxiliary_loss_divisors_0071e168[27] = {
#else
namespace core {
std::uint32_t auxiliary_loss_divisors_0071f168[27] = {
#endif
    0x3c23d70a, 0x3c23d70a, 0x3c23d70a, 0x3c23d70a, 0x3c4ccccd, 0x3c23d70a,
    0x3c4ccccd, 0x3c4ccccd, 0x3c4ccccd, 0x3c4ccccd, 0x3c360b61, 0x3aa3d70a,
    0x3c888889, 0x3c888889, 0x3ccccccd, 0x3ccccccd, 0x3ccccccd, 0x3d088889,
    0x3d088889, 0x3c888889, 0x3c888889, 0x3c888889, 0x3c888889, 0x3c360b61,
    0x3c360b61, 0x3c360b61, 0x3c360b61};
}

namespace {
using Word = std::uint32_t;

template <class T> volatile T &word_at(const void *base, unsigned offset = 0) {
  struct [[gnu::packed, gnu::may_alias]] Cell {
    T value;
  };
  return reinterpret_cast<volatile Cell *>(
             static_cast<std::uint8_t *>(const_cast<void *>(base)) + offset)
      ->value;
}

template <auto Cycle, auto Lock, auto Unlock, auto Relocate = nullptr>
void write_protected_double(void *record, const void *input,
                            network::ProtectedPool *pool, void *storage,
                            volatile Word *mask, volatile std::uint8_t &ready,
                            volatile Word &fault, bool mask_first) {
  auto *const lock = static_cast<std::uint8_t *>(record) + 0xc;
  Lock(lock);
  auto *coded = word_at<Word *>(record, 4);
  const auto decode = [&](unsigned index) {
    if (mask_first) {
      const auto salt = mask[index];
      return salt ^ word_at<Word>(coded, 4 * index);
    } else {
      const auto code = word_at<Word>(coded, 4 * index);
      return code ^ mask[index];
    }
  };
  const auto first = decode(0);
  const auto second = decode(1);
  auto *data = word_at<Word *>(record);
  if (first != word_at<Word>(data) || second != word_at<Word>(data, 4)) {
    Word sample;
    do {
      sample = static_cast<Word>(Cycle());
      fault = sample;
    } while (!sample);
  }
  if ((Cycle() & 0x3f) == 0) {
    auto *const key = word_at<Word *>(record, 8);
    word_at<Word>(key) = static_cast<Word>(Cycle());
    word_at<Word>(key, 4) = static_cast<Word>(Cycle());
  }
  auto *const key = word_at<Word *>(record, 8);
  if constexpr (Relocate != nullptr)
    data = word_at<Word *>(record);
  for (unsigned offset = 0; offset != 8; offset += 4) {
    const auto bits = word_at<Word>(input, offset);
    word_at<Word>(data, offset) = bits ^ word_at<Word>(key, offset);
  }
  if constexpr (Relocate != nullptr)
    data = word_at<Word *>(record);
  coded = word_at<Word *>(record, 4);
  for (unsigned offset = 0; offset != 8; offset += 4) {
    const auto salt = mask[offset / 4];
    word_at<Word>(coded, offset) = salt ^ word_at<Word>(data, offset);
  }

  const auto relocate = [&](unsigned offset, Word *previous) {
    if constexpr (Relocate != nullptr) {
      word_at<Word *>(record, offset) =
          static_cast<Word *>(Relocate(record, nullptr, previous));
    } else {
      if (!ready) {
        core::initialize_background_double_pool_0040c1f0(pool, nullptr, storage,
                                                         0x1800, 5);
        ready = 1;
        mask[0] = static_cast<Word>(Cycle());
        mask[1] = static_cast<Word>(Cycle());
      }
      const auto low = word_at<Word>(previous);
      const auto high = word_at<Word>(previous, 4);
      auto *const next = core::allocate_background_double_cell_0040c090(pool);
      core::return_background_double_cell_0040c120(pool, nullptr, previous);
      word_at<Word>(next) = low;
      word_at<Word>(next, 4) = high;
      word_at<Word *>(record, offset) = next;
    }
  };
  if ((Cycle() & 0x3ff) == 0)
    relocate(8, Relocate != nullptr ? word_at<Word *>(record, 8) : key);
  if ((Cycle() & 0x1ff) == 0)
    relocate(0, word_at<Word *>(record));
  if ((Cycle() & 0x7ff) == 0)
    relocate(4, word_at<Word *>(record, 4));
  Unlock(lock);
}

template <auto Selected, auto Mode, auto Controller, auto Write>
std::uint8_t *initialize_selected_double(const void *configuration) {
  const auto *source = word_at<const void *>(Selected(), 0x58a);
  const bool use_setup = static_cast<std::uint16_t>(Mode()) == 2;
  const auto bits = use_setup ? word_at<Word>(configuration, 0x31 * 4)
                              : word_at<Word>(source, 0x24);
  auto *const controller = Controller();
  const volatile double value = __builtin_bit_cast(float, bits);
  Write(controller + 0x50c, const_cast<const double *>(&value), !use_setup);
  word_at<Word>(controller, 0x538) = 0;
  word_at<Word>(controller, 0x53c) = 0xbff00000;
  return controller;
}

// Main 00521160 / Server 00520C70 use the same three weight chains.
long double auxiliary_total(const void *fields, Word mode,
                            const volatile float &reference) {
  volatile long double lower_weight = 0.5L;
  volatile long double upper_weight = 0.5L;
  float first_weight = 0.3f;
  switch (mode) {
  case 0:
    lower_weight = 0.45f;
    first_weight = 0.05f;
    break;
  case 1:
    lower_weight = 0.4f;
    upper_weight = 0.45f;
    first_weight = 0.15f;
    break;
  case 2:
    lower_weight = 0.45f;
    upper_weight = 0.4f;
    first_weight = 0.35f;
    break;
  case 3:
    lower_weight = 0.55f;
    upper_weight = 0.4f;
    first_weight = 0.45f;
    break;
  case 4:
    lower_weight = 0.75f;
    upper_weight = 0.4f;
    first_weight = 0.65f;
    break;
  }
  volatile long double baseline = upper_weight + lower_weight;
  baseline = baseline + first_weight;
  const auto sample = [&](unsigned index) -> long double {
    return word_at<float>(fields, 4 * index);
  };
  const auto clamp = [&](unsigned index) -> long double {
    const auto value = sample(index);
    return value > 1.0L ? 1.0L : value;
  };
  const auto divisor = [](long double value, float coefficient) -> long double {
    volatile long double product = value * coefficient;
    return 1.0L - product;
  };
  volatile long double first = first_weight / divisor(clamp(0), 0.1f);
  for (unsigned index = 1; index < 4; ++index)
    first = first / divisor(clamp(index), index == 1 ? 0.1f : 0.07f);

  auto fourth = sample(4);
  if (fourth > 1.001f)
    fourth = 1.0L;
  else if (fourth >= 0.5L) {
    fourth = fourth * 4.0L;
    volatile long double adjustment = 1.0L / divisor(fourth, 0.1f);
    lower_weight = lower_weight * adjustment;
    upper_weight = upper_weight * adjustment;
  }
  first = first / divisor(fourth, 0.1f);
  for (unsigned index = 5; index < 10; ++index) {
    const auto coefficient = index == 5 ? 0.1f : index == 6 ? 0.03f : 0.07f;
    first = first / divisor(clamp(index), coefficient);
  }
  const auto last_first = clamp(10);
  volatile long double upper = upper_weight;
  for (unsigned index = 17; index < 27; ++index)
    upper = upper / divisor(sample(index), index < 23 ? 0.3f : 0.5f);
  volatile long double lower = lower_weight;
  for (unsigned index = 11; index < 17; ++index) {
    const auto coefficient = index == 11 ? 0.75f : index < 14 ? 0.4f : 0.8f;
    lower = lower / divisor(sample(index), coefficient);
  }
  volatile long double combined = upper + lower;
  const volatile long double adjusted_first =
      first / divisor(last_first, 0.07f);
  combined = combined + adjusted_first;
  combined = combined - baseline;
  return combined * reference;
}

// Main 00520FB0 / Server 00520AC0. Each FCOMP and FSUB reloads the current
// float.
__forceinline long double
sum_switch_value_loss(const void *switches, const volatile float &zero,
                      const volatile float (&thresholds)[27],
                      const Word (&divisors)[27]) {
  const auto owner = word_at<Word>(switches);
  auto sum = core::binding_load_float(zero);
  if (!owner)
    return sum;

  constexpr unsigned c0_c3 = 0x4100;
  const auto *current = static_cast<const std::uint8_t *>(switches) + 0xf;
  for (unsigned i = 0; i != 27; ++i, current += 4) {
    const auto &value = word_at<float>(current);
    const auto &old = word_at<float>(current, 0xd8);
    const auto old_order =
        core::binding_compare_float(core::binding_load_float(value), old);
    if (static_cast<unsigned>(old_order) & c0_c3)
      continue;

    const auto limit_order = core::binding_compare_float(
        core::binding_load_float(value), thresholds[i]);
    // Native TEST AH,41h; JP rejects both greater and unordered.
    const auto limit_bits = static_cast<unsigned>(limit_order) & c0_c3;
    if (limit_bits == 0 || limit_bits == c0_c3)
      continue;

    const auto difference =
        core::binding_subtract_float(core::binding_load_float(value), old);
    const auto loss =
        core::binding_divide_float(difference, word_at<float>(&divisors[i]));
    __asm__ volatile("faddp" : "=t"(sum) : "0"(loss), "u"(sum) : "st(1)");
  }
  return sum;
}

// Main 00520910 / Server 00520420. Read the index after the virtual lookup.
float switch_sample(const void *switches, const volatile Word *args) {
  auto *const owner = word_at<void *>(switches);
  if (!owner)
    return 0.0f;
  auto *descriptor = reinterpret_cast<const void *>(args[1]);
  if (!descriptor) {
    using CurrentDescriptor = const void *(__thiscall *)(void *);
    const auto *const methods = word_at<const void *>(owner);
    descriptor = word_at<CurrentDescriptor>(methods, 4)(owner);
    if (!descriptor)
      return 0.0f;
  }
  const auto index = args[0];
  constexpr std::uint8_t offsets[] = {0x18, 0x1c, 0x20, 0x24, 0x28, 0x14,
                                      0x10, 0x34, 0x30, 0x2c, 0x38, 0x58,
                                      0x60, 0x5c, 0x54, 0x4c, 0x50};
  if (index < 17)
    return word_at<float>(descriptor, offsets[index]);
  if (index < 19)
    return (word_at<Word>(descriptor, 0xc) >> (index + 12)) & 1u ? 1.0f : 0.0f;
  if (index < 23)
    return word_at<float>(descriptor, 4 * index - 0x10);
  if (index >= 27)
    return 0.0f;
  constexpr float levels[]{0.0f, 0.33f, 0.67f, 1.0f};
  const auto flags = word_at<std::uint16_t>(descriptor);
  return levels[(flags >> (6 + 2 * (index - 23))) & 3u];
}

// Main 00521000 / Server 00520B10. Keep each call's ST0 result unrounded
// until the native store, and use the same binary32 scratch in all three paths.
template <auto Sample, auto Scale, class Switches, class One, class Quarter>
__forceinline void
refresh_auxiliary_samples(Switches *switches, const float *factors,
                          const float *limits, const One &one,
                          const Quarter &quarter) {
  if (word_at<std::uint8_t>(switches, 9))
    return;

  float scratch;
  auto *current = reinterpret_cast<std::uint8_t *>(switches) + 0xf;
  for (Word index = 0; index != 27; ++index, current += 4) {
    auto &value = word_at<float>(current);
    auto &peak = word_at<float>(current, 0x6c);
    auto &adjusted = word_at<float>(current, 0xd8);
#if defined(NR2003_SERVER_FOREGROUND)
    const auto sample = Sample(switches, nullptr, index, nullptr);
#else
    const auto sample = Sample(switches, index, nullptr);
#endif
    unsigned short status;
    // The compare must see the unrounded sample, and the nonpopping
    // store must happen before the status read.
    __asm__ volatile("fcoms %[peak]\n\t"
                     "fsts %[value]\n\t"
                     "fnstsw %%ax\n\t"
                     "testw $0x4100, %%ax\n\t"
                     "jnz 1f\n\t"
                     "fstps %[peak]\n\t"
                     "jmp 2f\n"
                     "1:\n\t"
                     "fstp %%st(0)\n"
                     "2:"
                     : "=&a"(status), [peak] "+m"(peak), [value] "=m"(value)
                     : "t"(sample)
                     : "cc", "st");
    if (status & 0x4100)
      continue;

    const auto first_scale = Scale();
    __asm__ volatile("flds %[one]\n\t"
                     "fsubs %[factor]\n\t"
                     "fmulp %%st, %%st(1)\n\t"
                     "fsubrs %[one]\n\t"
                     "fmuls %[value]\n\t"
                     "fstps %[scratch]"
                     : [scratch] "=m"(scratch)
                     : "t"(first_scale), [one] "m"(one),
                       [factor] "m"(factors[index]), [value] "m"(value)
                     : "st");

    const auto second_scale = Scale();
    __asm__ volatile("flds %[one]\n\t"
                     "fsubs %[limit]\n\t"
                     "fmulp %%st, %%st(1)\n\t"
                     "fsubrs %[one]\n\t"
                     "flds %[scratch]\n\t"
                     "fcomp %%st(1)\n\t"
                     "fnstsw %%ax\n\t"
                     "testw $0x4100, %%ax\n\t"
                     "jnz 1f\n\t"
                     "fstps %[scratch]\n\t"
                     "jmp 2f\n"
                     "1:\n\t"
                     "fstp %%st(0)\n"
                     "2:\n\t"
                     "flds %[value]\n\t"
                     "fsubs %[scratch]\n\t"
                     "fstps %[adjusted]"
                     : [scratch] "+m"(scratch), [adjusted] "=m"(adjusted)
                     : "t"(second_scale), [one] "m"(one),
                       [limit] "m"(limits[index]), [value] "m"(value)
                     : "ax", "cc", "st");

    if (index > 10)
      continue;

    const auto third_scale = Scale();
    __asm__ volatile(
        "fmuls %[quarter]\n\t"
        "fstps %[scratch]\n\t"
        "flds %[adjusted]\n\t"
        "fcomps %[scratch]\n\t"
        "fnstsw %%ax\n\t"
        "testb $5, %%ah\n\t"
        "jp 2f\n\t"
        "flds %[value]\n\t"
        "flds %[scratch]\n\t"
        "fcomp %%st(1)\n\t"
        "fnstsw %%ax\n\t"
        "testb $5, %%ah\n\t"
        "jp 1f\n\t"
        "fstp %%st(0)\n\t"
        "flds %[scratch]\n"
        "1:\n\t"
        "fstps %[adjusted]\n"
        "2:"
        : [scratch] "=m"(scratch), [adjusted] "+m"(adjusted)
        : "t"(third_scale), [quarter] "m"(quarter), [value] "m"(value)
        : "ax", "cc", "st");
  }
}

// Main 00520330 / Server 0051FE40.
template <class Sample, class Active>
void activate_auxiliary_switches(void *switches,
                                 const volatile std::uint8_t *requested,
                                 Sample sample, Active active) {
  auto *control = word_at<void *>(switches, 5);
  if (!word_at<std::uint8_t>(control, 0x10d) ||
      !word_at<std::uint8_t>(control, 0x111)) {
    word_at<std::uint8_t>(switches, 0xa) = 0;
    return;
  }
  for (Word i = 0; i < 27; ++i)
    word_at<float>(switches, 0xf + 4 * i) = sample(i);
  if (active()) {
    word_at<std::uint8_t>(switches, 0xa) = 1;
    return;
  }
  const auto enabled = word_at<std::uint8_t>(switches, 9);
  const auto value = *requested;
  const auto previous = word_at<std::uint8_t>(switches, 0xa);
  word_at<std::uint8_t>(switches, 0xa) = value;
  if (enabled && ((previous != 0) != (value != 0))) {
    control = word_at<void *>(switches, 5);
    const auto count = word_at<std::uint8_t>(control, 0xb3f);
    word_at<std::uint8_t>(control, 0xb3f) =
        static_cast<std::uint8_t>(count + (value ? 1 : -1));
  }
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern volatile std::uint32_t auxiliary_setup_defaults_007475bc[13];
extern const std::uint32_t material_force_quarter_006e950c;

float auxiliary_refresh_factors_0071e1d8[27] = {
    0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f,
    0.75f, 1.0f,  0.5f,  1.0f,  1.0f,  1.0f,  1.0f,  1.0f,  1.0f,
    1.0f,  1.0f,  1.0f,  1.0f,  1.0f,  1.0f,  1.0f,  1.0f,  1.0f};

float auxiliary_refresh_limits_0071e248[27] = {
    0.5f, 0.5f, 0.5f,  0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.75f,
    0.5f, 1.0f, 0.25f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f,  1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f};

float auxiliary_activity_thresholds_0071e2b8[27] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 0.0f, __builtin_bit_cast(float, 0x3f333333u),
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f};

// Server 00520AC0.
__declspec(noinline) long double __fastcall
sum_switch_value_loss_00520ac0(const void *switches) {
  return sum_switch_value_loss(switches, word_at<float>(&session_zero_006e9454),
                               auxiliary_activity_thresholds_0071e2b8,
                               auxiliary_loss_divisors_0071e168);
}

struct StartupModel;
struct StartupSession;
struct StartupSimulation;
StartupSession *__cdecl server_session_interface_005385d0();
extern StartupSimulation *volatile simulation_interface_00bdfea0;
StartupModel *__cdecl model_interface_005385c0();
std::uint8_t *__cdecl get_model_damage_00567120(std::int32_t);
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
std::int32_t __cdecl race_phase_00544970();
std::int32_t __cdecl race_mode_005094c0();
std::uint32_t __cdecl interrupt_count_005f77e0();
bool __cdecl is_socket_context_005c2800(const void *);
std::int32_t __cdecl context_index_005c2920(const std::uint8_t *);
std::uint8_t *__cdecl race_configuration_00544700();
const std::uint8_t *__cdecl background_configuration_0055a190();
bool __cdecl in_server_005f83a0();
bool __cdecl in_background_005f8380();
std::int32_t __cdecl track_name_index_00594fe0(const char *);
void __fastcall reset_garage_neighbor_events_0052afd0(std::uint8_t *);
void __fastcall finalize_auxiliary_preparation_004f69a0(std::uint8_t *);

namespace {
constexpr auto auxiliary_weight_mode = 0x00bdad70 - 0x00760000;
constexpr auto auxiliary_reference = 0x00b8eacc - 0x00760000;
} // namespace

__declspec(noinline) long double __stdcall
auxiliary_value_total_00520c70(const void *fields) {
  const auto mode =
      word_at<Word>(server_zero_state_00760000, auxiliary_weight_mode);
  return auxiliary_total(
      fields, mode,
      word_at<float>(server_zero_state_00760000, auxiliary_reference));
}

// Server 00520C50 selects the current values.
__declspec(noinline) long double __fastcall
current_total_00520c50(const void *switches) {
  return auxiliary_value_total_00520c70(
      static_cast<const std::uint8_t *>(switches) + 0xf);
}

// Server 00520C60 selects the saved values.
__declspec(noinline) static long double __fastcall
activity_total_00520c60(const void *switches) {
  return auxiliary_value_total_00520c70(
      static_cast<const std::uint8_t *>(switches) + 0xe7);
}

// Server 00520A90. Read the live reference again after computing the total.
std::uint8_t __fastcall relative_switch_activity_00520a90(void *switches) {
  const auto *const model = word_at<const void *>(switches);
  if (!model || !word_at<std::uint8_t>(model, 0x59b))
    return 0;
  const auto total = activity_total_00520c60(switches);
  const long double reference =
      word_at<float>(server_zero_state_00760000, auxiliary_reference);
  return total / reference > 0.1f;
}

std::uint8_t __fastcall any_switch_activity_00520960(void *);

__declspec(noinline) float __fastcall
sample_switch_00520420(const void *switches, void *, Word, const void *) {
  const auto *frame =
      static_cast<const std::uint8_t *>(__builtin_frame_address(0));
  return switch_sample(switches,
                       reinterpret_cast<const volatile Word *>(frame + 8));
}

// Alias the float-declared sample leaf to consume its ST0 return directly.
long double __fastcall
sample_switch_st0(const void *, void *, Word, const void *) __asm__(
    "?sample_switch_00520420@server@nr2003@@YIMPBXPAXI0@Z");

__declspec(noinline) void __fastcall
refresh_auxiliary_samples_00520b10(void *switches) {
  refresh_auxiliary_samples<sample_switch_st0, get_damage_scale_005479d0>(
      switches, auxiliary_refresh_factors_0071e1d8,
      auxiliary_refresh_limits_0071e248, session_one_006e87d8,
      material_force_quarter_006e950c);
}

void __fastcall activate_switches_0051fe40(void *switches, void *,
                                           std::uint8_t) {
  volatile auto sample = &sample_switch_00520420;
  const auto *frame =
      static_cast<const std::uint8_t *>(__builtin_frame_address(0));
  activate_auxiliary_switches(
      switches, frame + 8,
      [&](Word index) { return sample(switches, nullptr, index, nullptr); },
      [&] { return any_switch_activity_00520960(switches); });
}

void *__fastcall relocate_double_cell_0051c360(void *, void *, void *);

template <bool Selected>
static void write_server_protected_double(void *record, const double *input,
                                          bool mask_first) {
  auto *const pool = reinterpret_cast<network::ProtectedPool *>(
      server_zero_state_00760000 + 0x80e178);
  auto *const mask =
      reinterpret_cast<volatile Word *>(server_zero_state_00760000 + 0x811190);
  constexpr auto relocate = Selected ? &relocate_double_cell_0051c360 : nullptr;
  write_protected_double<rdtsc_005cf80c, lock_protected_005f53a0,
                         unlock_protected_005f53b0, relocate>(
      record, input, pool, server_zero_state_00760000 + 0x80e188, mask,
      word_at<std::uint8_t>(server_zero_state_00760000, 0x81119b),
      word_at<Word>(server_zero_state_00760000, 0x81119c), mask_first);
}

// Server 0052F2E0 uses the relocating pool and reads the coded word first.
void __cdecl write_garage_protected_double(void *record, const double *input) {
  write_server_protected_double<true>(record, input, false);
}

// 0040BDE0 reloads the input after unlocking.
double __thiscall update_stage_protected_double_0040bde0(void *record,
                                                         const double *input) {
  write_server_protected_double<false>(record, input, false);
  return word_at<double>(input);
}

static void *selected_double_model() {
  return model_render_record_00562a80(selected_model_index_0055a610());
}

// Server 00519B10 reselects the model before the lock.
std::uint8_t *__cdecl selected_double_controller_00519b10() {
  return static_cast<std::uint8_t *>(selected_double_model()) + 0xc;
}

// Server 0055A1A0 reads the mode word without the null check used by other
// getters.
__declspec(noinline) std::uint16_t __cdecl selected_double_mode_0055a1a0() {
  const auto index =
      word_at<Word>(server_zero_state_00760000, 0x00c05848 - 0x00760000);
  const auto address =
      reinterpret_cast<std::uintptr_t>(server_zero_state_00760000) +
      (0x00c05a05 - 0x00760000) + 8u * index;
  return word_at<std::uint16_t>(reinterpret_cast<const void *>(address));
}

// Server 00550770. The mode selects which single is stored as a protected
// double.
std::uint8_t *__cdecl initialize_selected_double_00550770() {
  return initialize_selected_double<
      selected_double_model, selected_double_mode_0055a1a0,
      selected_double_controller_00519b10, write_server_protected_double<true>>(
      server_zero_state_00760000 + (0x00c04630 - 0x00760000));
}

namespace {
using Byte = std::uint8_t;
using namespace core;

Byte *dedicated_track_cell(Word address) {
  return server_zero_state_00760000 + (address - 0x00760000u);
}

const volatile float &track_coefficient(unsigned index) {
  return static_cast<const volatile nr::physics::CoefficientRecord &>(
             coefficient_records_00749ad8[index])
      .value;
}

// 0053A0A0 matches both the index and the driver's slot identity.
std::int32_t find_track_grid_slot(std::uint32_t model) {
  auto *const receiver = model_interface_005385c0();
  if (!word_at<Byte>(receiver, 0x127c))
    return -1;                                             // 00539360.
  auto *row = reinterpret_cast<Byte *>(receiver) + 0x1074; // 00539390 + 8.
  for (std::int32_t slot = 0; slot != 48; ++slot, row += 10) {
    if (word_at<Byte>(row, 1) == model &&
        word_at<Byte>(row) ==
            word_at<Byte>(dedicated_track_cell(0x00acccca), model * 0x2214u))
      return slot;
  }
  return -1;
}

long double track_sqrt(long double value) {
  __asm__ volatile("fsqrt" : "+t"(value));
  return value;
}

// Server 004F6FC0: sample in reverse table order before recomputing the
// weights.
void reset_model_track_weights(Byte *weights) {
  constexpr float zero = 0.0f, one = 1.0f;
  constexpr float draw_min = -4.0f, draw_max = 4.0f;
  constexpr float attenuation = 0.99f;
  constexpr unsigned samples[] = {13, 12, 11, 10, 9, 8, 2, 1, 0};
  for (const auto sample : samples) {
    const auto offset = 0x30 + sample * 12;
    auto draw = core::server_random_normal_005f51f0(0);
    if (binding_compare_float(binding_load_float(track_coefficient(141)),
                              zero) == X87Order::greater)
      draw = 0.0L;
    while (binding_compare_float(draw, draw_min) == X87Order::less ||
           binding_compare_float(draw, draw_max) == X87Order::greater)
      draw = core::server_random_normal_005f51f0(0);
    const auto scaled =
        binding_multiply_float(draw, word_at<float>(weights, offset + 4));
    binding_store_float(
        weights + offset + 8,
        binding_add_float(scaled, word_at<float>(weights, offset)));
  }
  const auto mode = race_mode_005094c0();
  if (mode >= 5 && mode <= 6) {
    const auto difference = binding_subtract_float(
        binding_load_float(word_at<float>(weights, 0x5c)), one);
    binding_store_float(
        weights + 0x124,
        binding_add_float(
            binding_multiply_float(difference, track_coefficient(99)), one));
    binding_store_float(
        weights + 0x11c,
        binding_add_float(
            binding_multiply_float(difference, track_coefficient(100)), one));
    binding_store_float(
        weights + 0x120,
        binding_add_float(
            binding_multiply_float(difference, track_coefficient(101)), one));
  } else {
    word_at<Word>(weights, 0x124) = 0x3f800000u;
    word_at<Word>(weights, 0x11c) = 0x3f800000u;
    word_at<Word>(weights, 0x120) = 0x3f800000u;
  }
  const auto style = word_at<Word>(dedicated_track_cell(0x00bdad70));
  if (style <= 5) {
    constexpr unsigned inputs[] = {0x74, 0x80, 0x80, 0x80, 0x8c, 0x68};
    constexpr unsigned gains[] = {103, 104, 104, 104, 105, 102};
    const auto difference = binding_subtract_float(
        binding_load_float(word_at<float>(weights, inputs[style])), one);
    binding_store_float(
        weights + 0x128,
        binding_add_float(
            binding_multiply_float(difference, track_coefficient(gains[style])),
            one));
  } else {
    word_at<Word>(weights, 0x128) = 0x3f800000u;
  }
  for (unsigned offset = 0x158; offset <= 0x168; offset += 4)
    word_at<Word>(weights, offset) = 0;
#pragma clang loop unroll(full)
  for (unsigned slot = 0; slot != 13; ++slot) {
    const auto delta = binding_subtract_float(
        binding_load_float(word_at<float>(weights, 0xbc)), one);
    const auto scaled = binding_multiply_float(delta, attenuation);
    binding_store_float(
        weights + 0xe4 + 4 * slot,
        binding_multiply_float(
            binding_subtract_from_float(scaled, one),
            word_at<float>(
                const_cast<const Word *>(auxiliary_setup_defaults_007475bc),
                4 * slot)));
  }
  word_at<Word>(weights, 0x198) = 0;
  finalize_auxiliary_preparation_004f69a0(weights);
}

// 0054AF20 expands the 16 wire bytes to the 104-byte model damage packet.
void expand_model_damage(Word (&packet)[26]) {
  constexpr float third = 0x1.555556p-2f;
  constexpr float one_sixty_third = 0x1.041042p-6f;
  for (unsigned i = 0; i != 11; ++i) {
    const auto mask = i == 10 ? 3u : 7u;
    const auto value = (packet[2] >> (i * 3u)) & mask;
    const auto decoded =
        i < 7 ? (value == mask ? 2.0L
                               : static_cast<long double>(value) / (mask - 1u))
              : static_cast<long double>(value) / mask;
    binding_store_float(packet + 4 + i, decoded);
  }
  const auto pairs = (packet[1] >> 7) & 0xffu;
  for (unsigned i = 0; i != 4; ++i)
    binding_store_float(packet + 15 + i, binding_multiply_float(
                                             (pairs >> (2u * i)) & 3u, third));
  binding_store_float(packet + 19,
                      binding_multiply_float((packet[0] >> 14) & 3u, third));
  binding_store_float(packet + 20,
                      binding_multiply_float((packet[0] >> 28) & 3u, third));
  binding_store_float(packet + 21,
                      binding_multiply_float(packet[0] >> 30, third));
  binding_store_float(
      packet + 22, binding_multiply_float(packet[3] & 0x3fu, one_sixty_third));
  binding_store_float(packet + 23,
                      binding_multiply_float((packet[3] >> 6) & 3u, third));
  binding_store_float(packet + 24,
                      binding_multiply_float((packet[3] >> 8) & 3u, third));
  packet[25] = 0;
}

Word current_damage_session_index() {
  race_phase_00544970(); // 005094A0.
  return word_at<Word>(dedicated_track_cell(0x00beae59));
}
Word current_damage_session_mode() {
  race_phase_00544970(); // 005094B0.
  return word_at<Word>(dedicated_track_cell(0x00beae5d));
}

// 0053E9E0 accepts only the current race/session and a changed damage prefix.
void receive_track_damage_update(StartupSimulation *receiver, Word revision,
                                 Word session, const Word *payload) {
  if (revision != word_at<Word>(dedicated_track_cell(0x00beade8)))
    return;
  if ((static_cast<std::int32_t>(session << 4) >> 4) !=
      static_cast<std::int32_t>(current_damage_session_index()))
    return;
  if ((session >> 28) != current_damage_session_mode())
    return;
  const auto index = word_at<Word>(payload, 4) & 0x7fu;
  auto *const model = dedicated_track_cell(0x00acbaa0 + index * 0x2214u);
  auto *const stored = model + 0x1327;
  unsigned changed = 0;
  while (changed != 4 && word_at<Word>(stored, changed * 4) ==
                             word_at<Word>(payload, changed * 4))
    ++changed;
  if (changed == 4)
    return;

  Word expanded[26];
  for (unsigned i = 0; i != 4; ++i)
    expanded[i] = word_at<Word>(payload, i * 4);
  expand_model_damage(expanded);
  const auto *const live = get_model_damage_00567120(expanded[1] & 0x7fu);
  auto *const live_model =
      dedicated_track_cell(0x00acbaa0 + (expanded[1] & 0x7fu) * 0x2214u);
  if (word_at<Byte>(live_model, 0x59b)) {
    const auto *const expanded_bytes = reinterpret_cast<const Byte *>(expanded);
    unsigned i = 0;
    while (i != 16 && word_at<Byte>(live, i) == expanded_bytes[i])
      ++i;
    if (i != 16)
      apply_damage_conditions_0052dd80(live_model, nullptr,
                                       reinterpret_cast<Word>(live), expanded);
  }
  for (unsigned i = 0; i != 26; ++i)
    word_at<Word>(stored, i * 4) = expanded[i];
  word_at<Word>(model, 0x1323) = interrupt_count_005f77e0();
  word_at<Word>(model, 0x131b) = 0;
  word_at<Word>(model, 0x131f) = 0;
  if (is_socket_context_005c2800(word_at<Byte *>(model, 0x138f))) {
    const auto context = static_cast<Word>(
        context_index_005c2920(word_at<Byte *>(model, 0x138f)));
    auto &mask = word_at<Word>(model, 0x131b + (context >> 5) * 4u);
    mask = mask | (1u << (context & 31u));
  }
  if (race_mode_005094c0() != 7 && race_mode_005094c0() != 5)
    return;
  using QueryDamage = const void *(__thiscall *)(Byte *);
  const auto *const current =
      word_at<QueryDamage>(word_at<void *>(model), 4)(model);
  if ((word_at<Word>(current, 12) & 0xfc00u) == 0)
    return;
  const auto selected = expanded[0] & 0x7fu;
  word_at<Byte>(receiver, 0x8b0 + selected) = 0;
  word_at<Byte>(server_session_interface_005385d0(), 0x308 + selected) =
      0; // 0053B040.
}

// Server 00547AB0. The positive comparisons reduce to tests on the finite
// encoded values; the first ratios above 0.4 are 26/63 and 2/3.
void assign_track_damage_event(Word (&packet)[4], Word event) {
  auto &flags = packet[3];
  if (event == 0x22u) {
    if (flags & 0xfc00u)
      return;
    event = 0x1b;
    Word candidates[35];
    std::int32_t count = 0;
    const auto add = [&](auto... values) {
      ((candidates[count++] = values), ...);
    };
    const auto header = packet[0];
    if ((flags & 0x3fu) == 0x3fu)
      add(4);
    if ((flags & 0x3fu) >= 26u)
      add(5, 5, 5, 7, 7, 7, 10, 10, 10, 11, 9, 6, 9, 6);
    if (flags & 0x00ff0000u)
      add(8);
    if (flags & 0x10000000u)
      add(29);
    if ((flags & 0x01000000u) && (header >> 30))
      add(12);
    if (header >> 30)
      add(14);
    if (flags & 0x80u)
      add(16, 15, 17);
    if (flags & 0x200u)
      add(13);
    if (header & 0xc000u)
      add(18, 19, 20, 21);
    if (header & 0x30000000u)
      add(2, 3);
    for (unsigned shift = 16; shift != 24; shift += 2) {
      const auto pair = (header >> shift) & 3u;
      if (pair == 0)
        continue;
      if (pair == 3)
        add(25);
      else
        add(23, 24);
      break;
    }
    if (packet[1] & 0x5500u)
      add(1);
    if (flags & 0x20000000u)
      add(30);
    if (flags & 0x40000000u)
      add(30);
    if (header & 0x2a80u)
      add(22);
    if (count > 0) {
      const auto draw =
          static_cast<long double>(core::server_random_uniform_005f51c0(0)) *
          count;
      auto index =
          static_cast<std::int32_t>(core::binding_truncate_integer(draw));
      if (index >= count)
        index = count - 1;
      if (index < 0)
        index = 0;
      event = candidates[index];
      if (event != 0x1bu && (flags & 0x02000000u))
        event = 0x1a;
    }
  }
  if (event == 3)
    flags |= 0x08000000u;
  else if (event == 9)
    flags |= 0x04000000u;
  flags = (flags & ~0xfc00u) | ((event << 10) & 0xfc00u);
}

// 005835B0 unlinks a track particle and pushes it back onto the live pool's
// free list.
void release_track_particle(Byte *particle) {
  auto *const pool = dedicated_track_cell(0x00d69648);
  auto &count = word_at<Word>(pool, 4);
  const auto remaining = count - 1u;
  auto &head = word_at<Byte *>(pool, 8);
  auto *const first = head;
  count = remaining;
  auto &tail = word_at<Byte *>(pool, 12);
  if (first == particle) {
    if (tail == particle)
      tail = nullptr;
    auto *const next = word_at<Byte *>(particle, 0xa8);
    head = next;
    if (next)
      word_at<Byte *>(next, 0xac) = nullptr;
  } else {
    auto *const next = word_at<Byte *>(particle, 0xa8);
    auto *const previous = word_at<Byte *>(particle, 0xac);
    word_at<Byte *>(previous, 0xa8) = next;
    if (next)
      word_at<Byte *>(next, 0xac) = word_at<Byte *>(particle, 0xac);
    else
      tail = word_at<Byte *>(particle, 0xac);
  }
  word_at<Word>(particle, 0x28) = 0xffffffffu;
  auto &free = word_at<Byte *>(pool);
  word_at<Byte *>(particle, 0xa8) = free;
  free = particle;
}

// 0050D220 and 0050D290 release short/long rows, then the three separate
// particles.
void __cdecl release_track_pending_0050d220() {
  auto *const pending = dedicated_track_cell(0x00b8e27c);
  for (unsigned index = 0; index != 15; ++index) {
    if (!word_at<Byte>(pending, index))
      continue;
    const auto short_row = index < 13;
    auto *const row =
        dedicated_track_cell(short_row ? 0x00b8e460 + index * 0x50
                                       : 0x00b8e9a0 + (index - 13) * 0x94);
    const auto count = short_row ? 20u : 37u;
    for (unsigned slot = 0; slot != count; ++slot) {
      auto &entry = word_at<Byte *>(row, slot * 4u);
      if (auto *const particle = entry) {
        release_track_particle(particle);
        entry = nullptr;
      }
    }
    word_at<Byte>(pending, index) = 0;
  }
  auto *const slots = dedicated_track_cell(0x00b8eb64);
  auto *current = word_at<Byte *>(slots);
  for (unsigned i = 0; i != 2; ++i) {
    if (current)
      release_track_particle(current);
    current = word_at<Byte *>(slots, (i + 1) * 4);
    word_at<Byte *>(slots, i * 4) = nullptr;
  }
  if (current)
    release_track_particle(current);
  word_at<Byte *>(slots, 8) = nullptr;
}

// 00459380 canonicalizes the directory name before searching the 128-slot map.
Byte *track_target_row() {
  const auto *config = in_server_005f83a0() ? race_configuration_00544700()
                       : in_background_005f8380()
                           ? background_configuration_0055a190()
                           : nullptr;
  if (!config)
    return nullptr;
  const auto index =
      track_name_index_00594fe0(reinterpret_cast<const char *>(config));
  // The controls pass config bit 25 through to wrappers that ignore it.
  (void)word_at<Word>(config, 0x4c);
  const auto &count = word_at<std::int32_t>(dedicated_track_cell(0x00d944d0));
  const auto *name =
      dedicated_track_cell(index >= 0 && index < count
                               ? 0x00d8b4c0 + static_cast<Word>(index) * 0x120u
                               : 0x00d944d5);
  const auto canonical =
      track_name_index_00594fe0(reinterpret_cast<const char *>(name));
  const auto *const map = dedicated_track_cell(0x008b0ec8);
  std::int32_t slot = 0;
  while (slot != 128 && word_at<std::int32_t>(map, slot * 4u) != canonical)
    ++slot;
  if (slot == 128)
    return nullptr;
  const auto *const bank = dedicated_track_cell(0x008b0c70);
  const auto mode = word_at<std::int32_t>(bank);
  const auto limit = mode == -2 ? 0 : mode == -1 ? count : 1;
  return slot < limit ? word_at<Byte *>(bank, 0x55u + slot * 4u) : nullptr;
}

void write_track_target(Word offset, Word bits) {
  if (auto *const row = track_target_row()) {
    word_at<Byte>(dedicated_track_cell(0x008b0c70), 4) = 1;
    word_at<Word>(row, offset) = bits;
  }
}

struct TrackTimingRow {
  float first, first_rate, target, second, second_rate, baseline;
};
static_assert(sizeof(TrackTimingRow) == 0x18);

// 0050EDF0 snapshots both coefficient words before rereading the active row
// count.
std::int32_t average_dedicated_track_timing(float &average) {
  constexpr float zero = 0.0f, lower_factor = 0.75f, upper_factor = 1.5f;
  constexpr float min_target = 0.7f, max_target = 1.15f;
  const auto step = __builtin_bit_cast(
      float, word_at<Word>(&coefficient_records_00749ad8[81].value));
  const auto gain = __builtin_bit_cast(
      float, word_at<Word>(&coefficient_records_00749ad8[80].value));
  auto sum = binding_load_float(zero);
  const auto count = word_at<std::int32_t>(dedicated_track_cell(0x00bd9aa8));
  auto *const rows = reinterpret_cast<volatile TrackTimingRow *>(
      dedicated_track_cell(0x00bd6a90));
  const auto &reference = word_at<float>(dedicated_track_cell(0x00b8eacc));
  std::int32_t selected = 0;
  for (std::int32_t i = 0; i < count; ++i) {
    auto &row = rows[i];
    const auto update = [&](volatile float &value, const volatile float &rate) {
      return binding_subtract_from_float(
          binding_multiply_float(binding_load_float(step), rate), value);
    };
    if (binding_compare_float(binding_load_float(row.first), zero) ==
        X87Order::greater)
      binding_store_float(const_cast<float *>(&row.first),
                          update(row.first, row.first_rate));
    if (binding_compare_float(binding_load_float(row.second), zero) !=
        X87Order::greater)
      continue;
    float second;
    binding_store_float(&second, update(row.second, row.second_rate));
    const auto order = binding_compare_float(binding_load_float(second), zero);
    word_at<Word>(const_cast<float *>(&row.second)) =
        __builtin_bit_cast(Word, second);
    if (order != X87Order::greater)
      continue;
    if (binding_compare_float(
            binding_multiply_float(binding_load_float(reference), lower_factor),
            row.first) != X87Order::less)
      continue;
    if (binding_compare_float(
            binding_multiply_float(binding_load_float(reference), upper_factor),
            row.first) != X87Order::greater)
      continue;
    const auto difference =
        binding_subtract_float(binding_load_float(second), row.first);
    const auto target = binding_add_float(
        binding_multiply_float(difference, gain), row.baseline);
    binding_copy_float(const_cast<float *>(&row.target), target);
    if (binding_compare_float(target, max_target) == X87Order::greater)
      word_at<Word>(const_cast<float *>(&row.target)) = 0x3f933333;
    if (binding_compare_float(binding_load_float(row.target), min_target) ==
        X87Order::less)
      word_at<Word>(const_cast<float *>(&row.target)) = 0x3f333333;
    sum = binding_add_float(sum, row.target);
    ++selected;
  }
  if (selected)
    binding_store_float(&average, sum / selected);
  return selected;
}
} // namespace

// Server 0052DFF0 snapshots the event, the session header, then the packed
// model damage.
void __thiscall publish_car_track_damage_event_0052dff0(Byte *car, Word mode) {
  auto event = word_at<Word>(car, 0x1ca6);
  const auto revision = word_at<Word>(dedicated_track_cell(0x00beade8));
  const auto index = current_damage_session_index() & 0x0fffffffu;
  const auto session = index | (current_damage_session_mode() << 28);
  const auto *const damage =
      get_model_damage_00567120(word_at<std::int32_t>(car, 0x5b2));
  Word payload[4];
  for (unsigned i = 0; i != 4; ++i)
    payload[i] = word_at<Word>(damage, i * 4);
  switch (mode) {
  case 1:
    if (!event || (payload[3] & 0xfc00u))
      return;
    break;
  case 2:
    if (payload[3] & 0xfc00u)
      return;
    if (!event)
      event = 0x22;
    break;
  case 3:
    word_at<Word>(car, 0x1ca6) = 0;
    event = 0;
    break;
  default:
    return;
  }
  assign_track_damage_event(payload, event);
  receive_track_damage_update(simulation_interface_00bdfea0, revision, session,
                              payload);
}

// Server 0050EDF0 always releases the track particle rows, even when timing is
// inactive.
void __cdecl update_session_track_timing_0050edf0() {
  constexpr float percent_scale = 0.01f, percent_units = 100.0f;
  if (word_at<std::int32_t>(dedicated_track_cell(0x00bd9aa8)) > 0 &&
      game_server_model_mode_00509670(-1) >= 5) {
    float average;
    if (average_dedicated_track_timing(average)) {
      const bool special =
          (word_at<Byte>(race_configuration_00544700(), 0x50) & 4u) != 0;
      const auto *const configuration = race_configuration_00544700();
      const auto percent = special ? word_at<Byte>(configuration, 0x64) >> 1
                                   : word_at<Byte>(configuration, 0x5f);
      float desired;
      binding_store_float(&desired,
                          binding_multiply_float(percent, percent_scale));
      const auto *const row = track_target_row();
      Word next = row ? word_at<Word>(row, 0x54) + 1u : 1u;
      if (binding_compare_float(binding_load_float(average), desired) ==
          X87Order::greater)
        next = 1;
      const auto count = static_cast<std::int32_t>(next);
      const long double weight =
          3.0L /
          ((static_cast<long double>(count > 3 ? 3 : count) + 1.0L) * 2.0L);
      const auto correction = binding_multiply_float(1.0L - weight, desired);
      const auto measured = binding_multiply_float(weight, average);
      Word target;
      binding_store_float(
          &target,
          binding_multiply_float(correction + measured, percent_units) + 1.0L);
      write_track_target(0x2c, target);
      write_track_target(0x54, next);
    }
  }
  [[clang::musttail]] return release_track_pending_0050d220();
}

// Server 00529780 uses ECX for the model and ignores the caller's one stack
// word.
void __fastcall prepare_race_track_model_00529780(void *model, void *, void *) {
  auto *const car = static_cast<Byte *>(model);
  const auto put = [car](unsigned offset, Word value) {
    word_at<Word>(car, offset) = value;
  };
  const auto zero = [put](unsigned first, unsigned last) {
    for (auto offset = first; offset <= last; offset += 4)
      put(offset, 0);
  };
  constexpr Word one = 0x3f800000u;
  put(0x5b6, 11); // 005A1240.
  const auto grid = find_track_grid_slot(word_at<Word>(car, 0x5b2));
  if (grid != -1)
    put(0x139b, static_cast<Word>(grid));
  const auto index = word_at<Word>(car, 0x5b2);
  const auto lane = word_at<Word>(model_interface_005385c0(),
                                  0x28e76 + index * 4u); // 0053A090.
  if (lane != 0x7ffffffeu)
    put(0x1397, lane);
  using Reset = void(__thiscall *)(void *);
  word_at<Reset>(word_at<void *>(car), 0x24)(car);

  put(0x139f, 0x10);
  put(0x13b7, 0);
  put(0x1b91, 0);
  zero(0x1862, 0x1876);
  put(0x187a, one);
  zero(0x1886, 0x1896);
  zero(0x18a6, 0x18b2);
  put(0x18b6, 0x3ee9e6ef);
  zero(0x18ba, 0x18be);
  const auto &surface = word_at<float>(dedicated_track_cell(0x00b8e2c8));
  binding_store_float(car + 0x18c2,
                      binding_multiply_float(binding_load_float(surface),
                                             track_coefficient(6)));
  const auto deceleration = binding_multiply_float(
      track_sqrt(binding_load_float(surface)), track_coefficient(7));
  put(0x1af6, one);
  zero(0x18ca, 0x18d2);
  binding_store_float(car + 0x18c6, -deceleration);
  const auto response =
      binding_divide_float(0x1.ef954ep-8f, word_at<float>(car, 0x18c2));
  put(0x18d6, 0);
  put(0x18da, 0x3c8ce704);
  put(0x18de, 0);
  constexpr float response_offset = 0x1.d3cddep-2f;
  const auto bias = binding_add_float(response, response_offset);
  binding_copy_float(car + 0x1aee, bias);
  binding_store_float(car + 0x1af2, bias);
  const auto direction =
      word_at<std::int32_t>(dedicated_track_cell(0x00bdce50));
  put(0x18e2, direction > 0 ? 0xbc87fcb9u : direction < 0 ? 0x3c87fcb9u : 0u);
  zero(0x18e6, 0x18ee);
  put(0x18f2, 0x3ff3a5e3);
  put(0x18f6, 2);
  zero(0x18fa, 0x18fe);
  put(0x1906, 0);
  put(0x1902, 0);
  put(0x190a, 0);
  put(0x190e, 0x440fc000);
  put(0x1912, word_at<Word>(&coefficient_records_00749ad8[21].value));
  put(0x196e, 0x3c39d7fd);
  put(0x1972, 0x3c39d7fd);
  put(0x1ae2, 0x3fc00000);
  put(0x196a, one);
  zero(0x197a, 0x1982);
  const auto sample_window = [put](unsigned offset, Word size, Word inverse) {
    put(offset, size);
    put(offset + 4, inverse);
    put(offset + 8, 0);
  };
  for (unsigned offset = 0x198a; offset <= 0x19ae; offset += 12)
    sample_window(offset, 6, 0x3e2aaaab);
  sample_window(0x19ba, 3, 0x3eaaaaab);
  sample_window(0x19c6, 3, 0x3eaaaaab);
  sample_window(0x19d2, 4, 0x3e800000);
  zero(0x19de, 0x1a72);
  word_at<Byte *>(car, 0x1a76) = car + 0x19de;
  zero(0x1a7a, 0x1a82);
  put(0x1a86, 0x3f6147ae);
  zero(0x1a8e, 0x1a96);
  put(0x1a9a, one);
  put(0x1a9e, 0);
  put(0x1aa2, one);
  put(0x1abe, one);
  put(0x1ac2, one);
  zero(0x1ac6, 0x1ad6);
  put(0x1ada, word_at<Word>(&coefficient_records_00749ad8[23].value));
  put(0x1ade, word_at<Word>(&coefficient_records_00749ad8[23].value));
  put(0x1ae6, word_at<Word>(&coefficient_records_00749ad8[24].value));
  put(0x1aea, 0);
  put(0x59e, one);
  put(0x5a2, one);
  put(0x5a6, one);
  put(0x1afa, 0);
  zero(0x1b06, 0x1b1e);
  zero(0x1b26, 0x1b2e);
  word_at<Byte>(car, 0x1b32) = 0;
  put(0x1b33, 0);
  word_at<Byte>(car, 0x1b37) = 0;
  zero(0x1b38, 0x1b3c);
  zero(0x1b50, 0x1b5c);
  put(0x1986, 0);
  put(0x1b71, 0x3f419652);
  put(0x1b75, 0x3f419652);
  put(0x1b79, word_at<Word>(car, 0x1b71));
  put(0x1b85, 0);
  put(0x1bad, 0);
  put(0x1b89, 0);
  put(0x1bb1, 0);
  const auto first = word_at<Word>(car, 0x1bad);
  put(0x1bd2, first);
  const auto second = word_at<Word>(car, 0x1bb1);
  put(0x1bd6, second);
  put(0x1bce, 0);
  const auto first_again = word_at<Word>(car, 0x1bad);
  put(0x1bb9, first_again);
  const auto second_again = word_at<Word>(car, 0x1bb1);
  put(0x1bbd, second_again);
  put(0x1bc5, 0x41a00000);
  put(0x1bc9, 0x41a00000);
  zero(0x1b95, 0x1b9d);
  put(0x1b8d, 0);
  zero(0x195e, 0x1966);
  put(0x1be6, one);
  put(0x1bea, one);
  put(0x1bee, one);
  reset_garage_neighbor_events_0052afd0(car);
  zero(0x1b40, 0x1b44);
  put(0x1b4c, 0);
  put(0x1b48, 0);
  if (word_at<Byte>(car, 0x59b)) {
    publish_car_track_damage_event_0052dff0(car, 3);
    const auto *const damage =
        get_model_damage_00567120(word_at<std::int32_t>(car, 0x5b2));
    apply_damage_conditions_0052dd80(car, nullptr, 0, damage);
    reset_model_track_weights(car + 0x16be);
  }
  put(0x21f0, 0);
  constexpr float duration_scale = 1.25f;
  const auto duration = binding_multiply_float(
      binding_load_float(word_at<float>(dedicated_track_cell(0x00b8eacc))),
      duration_scale);
  binding_copy_float(car + 0x2208, duration);
  binding_store_float(car + 0x220c, 1.0L / duration);
  for (unsigned offset = 0x21f4; offset <= 0x2204; offset += 4)
    put(offset, word_at<Word>(car, 0x2208));
  put(0x2210, 0);
}
} // namespace server
#else
namespace core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

alignas(4) extern const std::uint8_t controller_smoothing_old_006ea670[4] = {
    0x1f, 0x85, 0x2b, 0x3f};
alignas(4) extern const std::uint8_t controller_smoothing_new_006ea674[4] = {
    0xc3, 0xf5, 0xa8, 0x3e};

__declspec(noinline) long double __stdcall
auxiliary_value_total_00521160(const void *fields) {
  const auto mode =
      word_at<Word>(main_zero_state_00761000, 0x00bdbd00 - 0x00761000);
  return auxiliary_total(
      fields, mode,
      word_at<float>(main_zero_state_00761000, 0x00b8fa5c - 0x00761000));
}

// Main 00520FB0.
__declspec(noinline) long double __thiscall VehicleAuxiliarySwitches::
    sum_switch_value_loss_00520fb0() {
  return sum_switch_value_loss(this, nr::physics::track_zero_006ea454,
                               auxiliary_activity_thresholds_0071f2b8,
                               auxiliary_loss_divisors_0071f168);
}

__declspec(noinline) float __thiscall VehicleAuxiliarySwitches::sample_00520910(
    Word, const void *) {
  const auto *frame =
      static_cast<const std::uint8_t *>(__builtin_frame_address(0));
  return switch_sample(this,
                       reinterpret_cast<const volatile Word *>(frame + 8));
}

long double __thiscall main_auxiliary_sample_st0(
    VehicleAuxiliarySwitches *, Word,
    const void *) __asm__("?sample_00520910@VehicleAuxiliarySwitches@core@"
                          "nr2003@@QAEMIPBX@Z");
long double __cdecl main_auxiliary_damage_scale_st0() __asm__(
    "?get_damage_scale_00547ec0@physics@nr@@YAMXZ");

__declspec(noinline) void __thiscall VehicleAuxiliarySwitches::
    refresh_samples_00521000() {
  refresh_auxiliary_samples<main_auxiliary_sample_st0,
                            main_auxiliary_damage_scale_st0>(
      this, auxiliary_refresh_factors_0071f1d8,
      auxiliary_refresh_limits_0071f248, nr::physics::track_one_006e97d8,
      nr::physics::surface_quarter_006ea50c);
}

static void activate_main_switches(VehicleAuxiliarySwitches *switches,
                                   const volatile std::uint8_t *requested) {
  // Sample reads its original stack words.
  volatile auto sample = &VehicleAuxiliarySwitches::sample_00520910;
  activate_auxiliary_switches(
      switches, requested,
      [&](Word index) { return (switches->*sample)(index, nullptr); },
      [&] { return switches->any_active_00520e50(); });
}

__declspec(noinline) void __thiscall VehicleAuxiliarySwitches::
    activate_00520330(std::uint8_t) {
  const auto *frame =
      static_cast<const std::uint8_t *>(__builtin_frame_address(0));
  activate_main_switches(this, frame + 8);
}

// Main 005237B0 keeps the existing argument home for the switch callback.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::activate_005237b0(
    std::uint8_t) {
  auto *const requested = reinterpret_cast<volatile Word *>(
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8);
  const auto value = *requested;
  *requested = value;
  auto *switches = reinterpret_cast<VehicleAuxiliarySwitches *>(
      reinterpret_cast<std::uint8_t *>(this) + 0x114);
  activate_main_switches(
      switches, reinterpret_cast<const volatile std::uint8_t *>(requested));
}

template <bool Selected>
static void write_main_protected_double(void *record, const void *input,
                                        bool mask_first) {
  constexpr auto relocate =
      Selected ? &network::relocate_double_cell_0051c850 : nullptr;
  write_protected_double<rdtsc_005cfcfc, network::lock_protected_005f5890,
                         network::unlock_protected_005f58a0, relocate>(
      record, input, &network::protected_double_pool_00f6f108,
      network::protected_double_storage_00f6f118,
      network::protected_double_mask_00f72120,
      network::protected_double_ready_00f7212b,
      network::protected_fault_00f7212c, mask_first);
}

double __thiscall TrackStepProtected::replace_0040bde0(const void *input) {
  write_main_protected_double<false>(this, input, false);
  return word_at<double>(input);
}

static std::uint8_t *selected_double_model() {
  return server_model_interface_00562f70(selected_server_model_0055ab00());
}

// Main 00551E10. Re-read the selected model for each field.
void __cdecl write_selected_controller_feedback_00551e10(Word bits,
                                                         Word flags) {
  auto value = static_cast<long double>(__builtin_bit_cast(float, bits));
  if (value < 0.0L)
    value = 0.0L;
  else {
    constexpr float maximum = 1130000.0f; // 006F59D4.
    if (value > maximum)
      value = maximum;
  }
  const auto output = static_cast<float>(
      value * word_at<float>(track_reset_channel_scale_006f51f0));
  word_at<float>(
      server_model_interface_00562f70(selected_server_model_0055ab00()),
      0x1510) = output;
  word_at<Word>(
      server_model_interface_00562f70(selected_server_model_0055ab00()),
      0x1508) = flags;
}
} // namespace core

namespace network {
// Main 00550C60 shares the Server store and keeps the Main pool.
std::uint8_t *__cdecl initialize_selected_double_00550c60() {
  return initialize_selected_double<core::selected_double_model,
                                    selected_double_mode_0055a690,
                                    selected_double_controller_0051a000,
                                    core::write_main_protected_double<true>>(
      protected_double_configuration_00c055c0);
}
} // namespace network
#endif
} // namespace nr2003
