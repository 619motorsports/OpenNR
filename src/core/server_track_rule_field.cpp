#include "../physics/damage_classification.h"
#include "random.h"
#include "x87_integer.h"
#include "x87_trig.h"

#include <cstdint>

#pragma STDC FENV_ACCESS ON

namespace nr2003::server {
struct StartupModel;
struct StartupTrackRules;

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t rule_model_records_00acbaa0[];
extern std::uint8_t track_range_directory_00bdae08[];
extern std::uint8_t startup_flag_rule_0086d200[];
extern void *active_model_head_00acba94;
extern void *selected_model_0075fba8;

StartupModel *__cdecl model_interface_005385c0();
StartupTrackRules *__cdecl race_interface_005385f0();
StartupTrackRules *__cdecl track_session_rules_00415210();
std::uint8_t *__cdecl get_track_model_rules_00413e20();
std::int32_t __cdecl race_mode_005094c0();
std::int32_t __cdecl server_session_laps_00509510();
long double __cdecl race_clock_00509530();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
std::int32_t __cdecl task_get_rate_005f7760();
float __cdecl track_length_0051692a();
long double __cdecl track_pair_forward_wrap_005168ba(std::uint32_t,
                                                     std::uint32_t);
bool __cdecl compare_track_path_range_0052edd0(float, float, float);
std::uint8_t __cdecl valid_model_range_0053a170(StartupModel *, std::uint32_t);
unsigned __cdecl packet_damage_level_00547ff0(const void *, unsigned);
double __cdecl crt_floor_006c4b4f(double);
void __thiscall publish_track_rule_mode_00417fd0(StartupTrackRules *,
                                                 std::uint32_t, std::uint8_t);

namespace {
using Byte = std::uint8_t;
using Half = std::uint16_t;
using Word = std::uint32_t;
using Index = std::int32_t;
using core::binding_add_double;
using core::binding_compare_double;
using core::binding_compare_float;
using core::binding_load_double;
using core::binding_load_float;
using core::binding_store_double;
using core::binding_subtract_from_double;
using core::X87Order;

constexpr Word lane_count = 48;
constexpr Word model_stride = 0x2214;
constexpr Word segment_stride = 0x394;
constexpr Word mode_offset = 0x3f54;
constexpr Word phase_lap_offset = 0x3f60;
constexpr Word first_lane_offset = 0x43d3;
constexpr Word second_lane_offset = 0x43d7;
constexpr Word damage_baseline_offset = 0x3f65;
constexpr Word range_state_offset = 0x4333;
constexpr float unbounded_time = 999999.875f;
constexpr float long_interval = 900000.0f;
constexpr float start_distance =
    0.0f; // 0074A0D0, initialized zero with no stock writes.
constexpr double second = 1.0;
constexpr double zero = 0.0;
constexpr float zero_float = 0.0f;
constexpr float ten = 10.0f;

// Several stock objects and their timer/float fields are unaligned.
template <class T> struct [[gnu::packed, gnu::may_alias]] Field {
  T value;
};

template <class T>
const volatile Field<T> &field(const void *base, Word offset) {
  return *reinterpret_cast<const volatile Field<T> *>(
      static_cast<const Byte *>(base) + offset);
}

template <class T> T load(const void *base, Word offset) {
  return field<T>(base, offset).value;
}

template <class T> void store(void *base, Word offset, T value) {
  reinterpret_cast<volatile Field<T> *>(static_cast<Byte *>(base) + offset)
      ->value = value;
}

long double load_float(const void *base, Word offset) {
  long double result;
  __asm__ volatile("flds %1" : "=t"(result) : "m"(field<float>(base, offset)));
  return result;
}

X87Order compare_float(long double left, const void *base, Word offset) {
  Half status;
  __asm__ volatile("fcomps %2; fnstsw %%ax"
                   : "=a"(status)
                   : "t"(left), "m"(field<float>(base, offset))
                   : "st");
  return static_cast<X87Order>(status & 0x4500u);
}

long double subtract_double(long double left, const void *right) {
  __asm__ volatile(
      "fsubl %1"
      : "+t"(left)
      : "m"(*static_cast<const volatile core::X87DoubleBytes *>(right)));
  return left;
}

template <class R, class... Args>
R invoke(void *self, Word slot, Args... args) {
  using Method = R(__thiscall *)(void *, Args...);
  return load<Method>(load<const void *>(self, 0), slot)(self, args...);
}

Byte *bytes(void *object) { return static_cast<Byte *>(object); }

Byte *state(Word address) {
  return server_zero_state_00760000 + (address - 0x00760000);
}

Index signed_word(Word word) { return __builtin_bit_cast(Index, word); }
Index add(Index a, Index b) {
  return signed_word(static_cast<Word>(a) + static_cast<Word>(b));
}
Index subtract(Index a, Index b) {
  return signed_word(static_cast<Word>(a) - static_cast<Word>(b));
}

Index truncate(long double value) {
  return signed_word(static_cast<Word>(core::binding_truncate_integer(value)));
}

X87Order compare_extended(long double left, long double right) {
  Half status;
  __asm__ volatile("fcompp; fnstsw %%ax"
                   : "=a"(status)
                   : "t"(left), "u"(right)
                   : "st", "st(1)");
  return static_cast<X87Order>(status & 0x4500u);
}

float round_float(long double value) {
  float rounded;
  core::binding_store_float(&rounded, value);
  return rounded;
}

float float_magnitude(float value) {
  return __builtin_bit_cast(float,
                            __builtin_bit_cast(Word, value) & 0x7fffffffu);
}

Byte *model(Index lane) {
  return reinterpret_cast<Byte *>(
      reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
      static_cast<Word>(lane) * model_stride); // 004F5480
}

Byte *selected_model() {
  return static_cast<Byte *>(
      static_cast<void *volatile &>(selected_model_0075fba8));
}

Index selected_lap() { return load<Index>(selected_model(), 0x1a8a); }

Index phase(StartupTrackRules *self) { return load<Index>(self, mode_offset); }

// 00543EF0 copies +0x24 to a dead scratch word before returning +0x20.
Index grid_lap() {
  const auto *const records = invoke<void *>(model_interface_005385c0(), 0x30);
  [[maybe_unused]] const auto scratch = load<Word>(records, 0x24);
  return load<Index>(records, 0x20);
}

Index model_interface_mode() {
  return load<Index>(model_interface_005385c0(), 0x127e);
} // 005393E0

bool damage_rule_enabled() {
  return (load<Word>(state(0x00beadf4), 0) & 0x100000) != 0;
}

Index first_ordered_lane(Index group) {
  return invoke<Index>(get_track_model_rules_00413e20(), 0x24, group);
}

bool has_order(const Byte *rules, Index lane) {
  const Word offset = 13u * static_cast<Word>(lane);
  return lane != -1 && load<Index>(rules, offset + 0x18c) != -1 &&
         load<Index>(rules, offset + 0x188) != -1;
}

bool has_order(Index lane) {
  return has_order(get_track_model_rules_00413e20(), lane);
}

bool model_progress_precedes(Index first, Index second_lane, float margin) {
  auto *const rules = get_track_model_rules_00413e20();
  auto *const trailing = model(second_lane);
  return invoke<Byte>(rules, 0x40, model(first), trailing, margin) != 0;
}

bool timer_unset(const Byte *timer) {
  return load<Word>(timer, 4) == 0 && load<Word>(timer, 8) == 0xbff00000u;
}

long double timer_now(Byte *timer) { return invoke<long double>(timer, 0); }

void clear_timer(Byte *timer) {
  store(timer, 4, Word{0});
  store(timer, 8, Word{0xbff00000});
}

long double time_remaining(Byte *timer) {
  if (timer_unset(timer))
    return -1.0L;
  if (binding_compare_double(timer_now(timer), timer + 4) == X87Order::greater)
    return 0.0L;
  return binding_subtract_from_double(timer_now(timer), timer + 4);
}

void start_timer(Byte *timer, double interval) {
  binding_store_double(timer + 4,
                       binding_add_double(timer_now(timer), &interval));
}

void start_timer(Byte *timer, float interval) {
  binding_store_double(timer + 4,
                       core::binding_add_float(timer_now(timer), interval));
}

// 004172E0: retain the separate 00534FC0, 00535020 and 00535040 pose checks.
bool pair_lane_valid_004172e0(StartupTrackRules *self, Index lane) {
  auto *const record = model(lane);
  if (!record)
    return false;
  const auto *const pose = load<const Byte *>(record, 0x5ae);
  constexpr float minimum_speed = 5.0f;
  if (!pose || binding_compare_float(load_float(pose, 0x44), minimum_speed) ==
                   X87Order::less)
    return false;
  const auto type = load<Index>(pose, 0x50);
  if (type != 3 && type != 5) {
    const auto *const refreshed = load<const Byte *>(model(lane), 0x5ae);
    if ((!refreshed || load<Index>(refreshed, 0x50) != 5) &&
        load<Index>(pose, 0x50) != 1)
      return false;
  }
  double deadline;
  binding_store_double(
      &deadline,
      binding_add_double(binding_load_double(bytes(self) + 0x45c + 8u * lane),
                         &second));
  if (binding_compare_double(race_clock_00509530(), &deadline) ==
      X87Order::greater)
    return false;
  // Only the +0x59B branch of 0052A6A0 is reached here.
  return !load<Byte>(record, 0x59b) ||
         !invoke<Byte>(load<void *>(record, 0x13a7), 0x28, record);
}

// 00420330 uses the actual paired startup flag and its own timer at +0xF7.
void update_pair_timer_00420330(Byte *rule, Index first, Index second_lane) {
  if (!load<Byte>(rule, 0xc4) || race_mode_005094c0() != 7 ||
      phase(track_session_rules_00415210()) != 7)
    return;
  const auto *session = bytes(track_session_rules_00415210());
  double reference;
  binding_store_double(&reference,
                       binding_load_double(session + 0x45c + 8u * second_lane));
  const auto now = race_clock_00509530();
  auto *const timer = rule + 0xf7;
  constexpr float pair_margin = __builtin_bit_cast(float, Word{0x4120cec4});
  if (compare_extended(
          binding_add_double(binding_load_double(&reference), &second), now) !=
          X87Order::greater ||
      load<Byte>(track_session_rules_00415210(), 0x4061u + first) ||
      first == -1 || second_lane == -1 || !model(first) ||
      !load<void *>(model(first), 0x5ae) || !model(second_lane) ||
      !load<void *>(model(second_lane), 0x5ae) ||
      (!model_progress_precedes(second_lane, first, pair_margin) &&
       has_order(second_lane))) {
    store(timer, 8, Word{0xbff00000});
    store(timer, 4, Word{0});
    return;
  }
  if (!timer_unset(timer) &&
      (binding_compare_double(timer_now(timer), timer + 4) ==
           X87Order::greater ||
       binding_compare_double(
           binding_subtract_from_double(timer_now(timer), timer + 4), &zero) ==
           X87Order::equal)) {
    const Word offset = 4 + 4u * second_lane;
    store(rule, offset, (load<Word>(rule, offset) & ~0xfu) | 3u);
    store(rule, offset,
          (load<Word>(rule, offset) & 0xffff000fu) | 0x10u); // 00534CF0
    const auto kind = invoke<Word>(rule, 0x30, static_cast<Word>(second_lane));
    store(rule, offset,
          (load<Word>(rule, offset) & ~0x20000u) | ((kind & 1u) << 17));
    store(timer, 8, Word{0xbff00000});
    store(timer, 4, Word{0});
  } else if (timer_unset(timer)) {
    start_timer(timer, second);
  }
}

// 0054AE50. Keep each quantized term in ST0 until its own 006C4B28.
Index damage_score_0054ae50(const void *damage) {
  Index result = 0;
  for (unsigned i = 0; i != 11; ++i)
    result += static_cast<Index>(packet_damage_level_00547ff0(damage, i));
  for (unsigned i = 0; i != 4; ++i)
    result += 2 * ((load<Half>(damage, 2) >> (2u * i)) & 3);
  const auto component = [](Index code, float scale) {
    constexpr float unit = 1.0f / 3.0f;
    return truncate(core::binding_multiply_float(
        core::binding_multiply_float(code, unit), scale));
  };
  const Index first = component(load<Half>(damage, 0) >> 14, 20.0f); // 00548420
  const Index second_term =
      component(load<Half>(damage, 2) >> 14, -20.0f); // 00548300
  const Index third =
      component((load<Half>(damage, 2) >> 12) & 3u, -10.0f); // 00548470
  return result + first - second_term - third;
}

Index model_damage_score(const Byte *row) {
  return damage_score_0054ae50(
      get_model_damage_00567120(load<Index>(row, 0x5b2)));
}

void adjust_damage_baselines_004184f0(StartupTrackRules *self,
                                      Index allowance) {
  if (allowance != -1)
    allowance =
        signed_word(static_cast<Word>(truncate(track_length_0051692a())) *
                    static_cast<Word>(allowance)) /
        100;
  for (Word lane = 0; lane < lane_count && allowance != 0; ++lane) {
    const auto *const row = model(static_cast<Index>(lane));
    if (!load<Byte>(row, 0x59a))
      continue;
    const auto score = model_damage_score(row);
    const Word offset = damage_baseline_offset + 4 * lane;
    if (allowance < 0) {
      store(self, offset, score);
      continue;
    }
    const auto baseline = load<Index>(self, offset);
    const auto increase = subtract(score, baseline);
    if (score > baseline && increase >= allowance) {
      store(self, offset, add(baseline, allowance));
      allowance = 0;
    } else {
      store(self, offset, score);
      if (score > baseline)
        allowance = subtract(allowance, increase);
    }
  }
}

void adjust_each_damage_baseline_00418590(StartupTrackRules *self,
                                          Index allowance) {
  for (Word lane = 0; lane < lane_count; ++lane) {
    const auto *const row = model(static_cast<Index>(lane));
    if (!load<Byte>(row, 0x59a))
      continue;
    const auto score = model_damage_score(row);
    const Word offset = damage_baseline_offset + 4 * lane;
    const auto baseline = load<Index>(self, offset);
    store(self, offset,
          score > baseline && subtract(score, baseline) >= allowance
              ? add(baseline, allowance)
              : score);
  }
}

bool excess_damage_004186c0(StartupTrackRules *self) {
  Index total = 0;
  Index maximum = 0;
  for (Word lane = 0; lane < lane_count; ++lane) {
    const auto *const row = model(static_cast<Index>(lane));
    if (!load<Byte>(row, 0x59a) || !load<Byte>(row, 0x1233))
      continue;
    const Index score = model_damage_score(row);
    const Word offset = damage_baseline_offset + 4 * lane;
    if (score < load<Index>(self, offset))
      store(self, offset, score);
    if (valid_model_range_0053a170(model_interface_005385c0(), lane)) {
      const auto *const interface = model_interface_005385c0();
      // 0053A240 copies two credit words to scratch before testing the byte.
      [[maybe_unused]] const auto low_credit =
          load<Word>(interface, 0x290f6 + 8 * lane);
      [[maybe_unused]] const auto high_credit =
          load<Word>(interface, 0x290fa + 8 * lane);
      if (!load<Byte>(interface, 0x290c6 + lane))
        store(self, offset, score);
    }
    const auto increase = subtract(score, load<Index>(self, offset));
    if (increase > maximum)
      maximum = increase;
    total = add(total, increase);
  }
  if (total > 50 || maximum > 10)
    return true;
  const auto lap = grid_lap();
  constexpr float metres_to_km = 0.001f;
  const auto track_km = round_float(
      core::binding_multiply_float(track_length_0051692a(), metres_to_km));
  const auto start_lap = load<Index>(self, 0x3f58);
  if (lap <= add(start_lap, 10))
    return false;
  // The stock roll is an odd 31-bit integer times 2^-31, exactly representable
  // in binary64.
  const auto roll = core::server_random_uniform_005f51c0(0);
  constexpr float chance_per_lap_km = 2.0e-8f;
  const auto chance = core::binding_multiply_float(
      core::binding_multiply_float(subtract(lap, start_lap), track_km),
      chance_per_lap_km);
  return compare_extended(chance, roll) == X87Order::greater;
}

bool caution_gate_004185f0(StartupTrackRules *self, Byte &damage,
                           bool immediate) {
  const bool enabled = damage_rule_enabled();
  damage = 0;
  if (!enabled)
    return false;
  damage = excess_damage_004186c0(self);
  if (damage) {
    bool reset = immediate;
    if (!reset && binding_compare_float(load_float(self, 0x3f5c), zero_float) ==
                      X87Order::greater) {
      const auto now = race_clock_00509530();
      reset = compare_extended(load_float(self, 0x3f5c) + 300.0f, now) ==
              X87Order::less;
    }
    if (reset) {
      damage = 0;
      adjust_damage_baselines_004184f0(self, -1);
    }
  }
  const auto mask_offset =
      model_interface_mode() == 5 ? 0x9dcu : 0x9d8u; // 0053D530 / 0053D480
  return damage || load<Word>(race_interface_005385f0(), mask_offset) ||
         load<Byte>(self, 0x12b);
}

const Byte *range(Index index) {
  return track_range_directory_00bdae08 + 0xc +
         segment_stride * static_cast<Word>(index); // 00535D70
}

Index range_count() {
  return load<Index>(track_range_directory_00bdae08, 0);
} // 00535C70

float selected_speed() {
  const auto rate = task_get_rate_005f7760();
  return round_float(static_cast<long double>(rate) *
                     load<float>(selected_model(), 0x1872));
}

bool model_near_range_end_00418800(Index index) {
  auto &head = static_cast<void *volatile &>(active_model_head_00acba94);
  for (auto *record = bytes(head); record;) {
    const auto *const pose = load<const Byte *>(record, 0x5ae);
    const auto target = load<Word>(range(index), 0xf);
    const auto distance = round_float(
        track_pair_forward_wrap_005168ba(load<Word>(pose, 0x3c), target));
    if (has_order(load<Index>(record, 0x5b2))) {
      const auto type = load<Index>(pose, 0x50); // 00535000
      if (type != 2 && type != 4 && distance < 50.0f && distance > ten)
        return true;
    }
    auto *const link = load<Byte *>(record, 4);
    record = link ? link - 4 : nullptr;
    if (record == head)
      break;
  }
  return false;
}

bool is_unbounded_proposal(float proposed) {
  return binding_compare_float(binding_load_float(proposed), unbounded_time) ==
         X87Order::equal;
}

bool is_unbounded_remaining(float remaining) {
  return binding_compare_float(binding_load_float(remaining), long_interval) ==
         X87Order::greater;
}

bool range_timer_drifted(float proposed, float remaining,
                         bool unbounded_remaining) {
  constexpr float one = 1.0f;
  if (unbounded_remaining ||
      binding_compare_float(binding_load_float(remaining), one) !=
          X87Order::greater)
    return false;
  const auto difference = float_magnitude(round_float(
      core::binding_subtract_float(binding_load_float(proposed), remaining)));
  return binding_compare_float(binding_load_float(difference), one) ==
         X87Order::greater;
}

// 004188E0: keep an already-expired timer while a ranked model is approaching
// the range end.
void scan_range_ends_004188e0(StartupTrackRules *self) {
  for (Index index = 0; index < range_count(); ++index) {
    auto *const timer = bytes(self) + 0x85 + 12u * index;
    if ((game_server_model_mode_00509670(-1) == 3 && selected_lap() < 1) ||
        phase(self) == 7 ||
        (race_mode_005094c0() == 7 &&
         game_server_model_mode_00509670(-1) == 6)) {
      if (!timer_unset(timer))
        clear_timer(timer);
      continue;
    }
    const auto position = load<Word>(selected_model(), 0x186a);
    const auto speed = selected_speed();
    const auto target = load<Word>(range(index), 0xf);
    constexpr float minimum_speed = 1.0f;
    const bool moving =
        binding_compare_float(binding_load_float(speed), minimum_speed) ==
        X87Order::greater;
    const auto proposed =
        moving ? round_float(core::binding_divide_float(
                     track_pair_forward_wrap_005168ba(position, target), speed))
               : unbounded_time;
    const auto remaining = round_float(time_remaining(timer));
    const bool unbounded_proposal = is_unbounded_proposal(proposed);
    const bool unbounded_remaining = is_unbounded_remaining(remaining);
    if (timer_unset(timer) || unbounded_proposal != unbounded_remaining ||
        (binding_compare_float(binding_load_float(remaining), zero_float) ==
             X87Order::equal &&
         !model_near_range_end_00418800(index)) ||
        range_timer_drifted(proposed, remaining, unbounded_remaining)) {
      start_timer(timer, proposed);
    }
  }
}

// 00418B00 uses a separate deadline/state row and the corresponding 004FFA80
// pit record.
void scan_range_starts_00418b00(StartupTrackRules *self) {
  auto *const first_timer = bytes(self) + 0x9d;
  for (Index index = 0; index < range_count(); ++index) {
    auto *const timer = first_timer + 12u * index;
    const Word status_offset = range_state_offset + 4u * index;
    if (game_server_model_mode_00509670(-1) == 3) {
      constexpr double threshold = 900000.0;
      if (compare_extended(time_remaining(timer), threshold) == X87Order::less)
        start_timer(timer, static_cast<double>(unbounded_time));
      store(self, status_offset, Index{0});
      continue;
    }
    if (phase(self) == 7 || (race_mode_005094c0() == 7 &&
                             game_server_model_mode_00509670(-1) == 6)) {
      if (!timer_unset(timer))
        clear_timer(timer);
      store(self, status_offset, Index{2});
      continue;
    }
    const auto precise_remaining = time_remaining(timer);
    auto remaining = round_float(precise_remaining);
    const bool expired =
        binding_compare_float(precise_remaining, zero_float) == X87Order::equal;
    const bool unset = timer_unset(timer);
    const auto shift =
        index == 1 && compare_float(load_float(range(1), 0xb), range(0), 0xb) ==
                          X87Order::less
            ? 1
            : 0;
    const auto adjusted_mode = subtract(phase(self), shift);
    if (adjusted_mode <= 0) {
      constexpr float restart_below = 100.0f;
      if (unset || binding_compare_float(binding_load_float(remaining),
                                         restart_below) == X87Order::less)
        start_timer(timer, static_cast<double>(unbounded_time));
      store(self, status_offset, Index{0});
      continue;
    }
    if (adjusted_mode > 2) {
      if (!expired)
        binding_store_double(timer + 4, timer_now(timer));
      store(self, status_offset, Index{2});
      continue;
    }
    const bool waiting =
        !unset && binding_compare_float(binding_load_float(remaining),
                                        zero_float) != X87Order::greater;
    if (waiting) {
      const auto status = load<Index>(self, status_offset);
      if (status == 0) {
        store(self, status_offset,
              model_interface_mode() == 5 ? Index{2} : Index{1});
        continue;
      }
      if (status >= 2)
        continue;
    }
    const auto position = load<Word>(selected_model(), 0x186a);
    const auto speed = selected_speed();
    const auto *const pit_record = state(0x00b6e4f0) + 0x40u * index;
    constexpr float minimum_speed = 1.0f;
    const bool moving =
        binding_compare_float(binding_load_float(speed), minimum_speed) ==
        X87Order::greater;
    if (waiting && !moving)
      continue;
    const auto travel_time =
        moving ? core::binding_divide_float(
                     track_pair_forward_wrap_005168ba(
                         position,
                         __builtin_bit_cast(
                             Word, round_float(load_float(pit_record, 0x34)))),
                     speed)
               : unbounded_time;
    if (waiting) {
      constexpr float close_time = 3.0f;
      if (binding_compare_float(travel_time, close_time) == X87Order::less)
        store(self, status_offset, Index{2});
      continue;
    }
    const auto proposed = moving ? round_float(travel_time) : unbounded_time;
    const bool unbounded_proposal = !moving || is_unbounded_proposal(proposed);
    const bool unbounded_remaining = is_unbounded_remaining(remaining);
    bool replace =
        unset || unbounded_proposal != unbounded_remaining ||
        range_timer_drifted(proposed, remaining, unbounded_remaining);
    auto interval = proposed;
    if (replace)
      remaining = proposed;
    if (index > 0 &&
        compare_extended(remaining, time_remaining(first_timer)) ==
            X87Order::less &&
        remaining < ten) {
      interval = round_float(time_remaining(first_timer));
      replace = true;
    }
    if (replace)
      start_timer(timer, interval);
  }
}

// 00419030, 004190D0, 00419120 and 00419140: mode 6 release gates.
bool first_lane_clear_00419030() {
  if (first_ordered_lane(0) == -1 ||
      binding_compare_float(load_float(model(first_ordered_lane(0)), 0x186a),
                            start_distance) != X87Order::greater)
    return false;
  const auto selected = load<Index>(selected_model(), 0x5b2);
  auto *const lookup = get_track_model_rules_00413e20();
  auto *const comparison = get_track_model_rules_00413e20();
  auto *const trailing = model(selected);
  return invoke<Byte>(comparison, 0x40,
                      model(invoke<Index>(lookup, 0x24, Index{0})), trailing,
                      0.0f) != 0;
}

bool no_recent_other_lane_004190d0(StartupTrackRules *self) {
  constexpr double recent = 10.0;
  for (Word lane = 0; lane < lane_count; ++lane) {
    const auto now = race_clock_00509530();
    if (compare_extended(
            binding_add_double(
                binding_load_double(bytes(self) + 0x15c + 8 * lane), &recent),
            now) == X87Order::greater) {
      auto *const selected = selected_model();
      if (model(static_cast<Index>(lane)) != selected)
        return false;
    }
  }
  return true;
}

bool both_lanes_missing_00419120(StartupTrackRules *self) {
  return load<Index>(self, first_lane_offset) == -1 &&
         load<Index>(self, second_lane_offset) == -1;
}

bool lane_passed_boundary_00419140(StartupTrackRules *self) {
  auto lane = load<Index>(self, first_lane_offset);
  if (lane == -1)
    lane = load<Index>(self, second_lane_offset);
  if (lane == -1)
    return false;
  const auto length = track_length_0051692a();
  const auto boundary = load<float>(self, 0x43cf);
  return compare_track_path_range_0052edd0(load<float>(model(lane), 0x186a),
                                           boundary, length);
}

bool within_caution_advance() {
  if (model_interface_mode() != 5)
    return false;
  const auto *const selected = selected_model();
  const auto *const advance = state(0x00bdd2d0); // road_caution_advance_dlong
  return compare_float(load_float(selected, 0x186a), advance, 0) ==
             X87Order::greater &&
         compare_float(load_float(advance, 0) + 100.0f, selected, 0x186a) ==
             X87Order::greater;
}

void reenter_mode_four(StartupTrackRules *self) {
  store(self, phase_lap_offset, subtract(selected_lap(), 1));
  publish_track_rule_mode_00417fd0(self, 4, 0);
}
} // namespace

bool __thiscall track_rule_pair_valid_00417f50(StartupTrackRules *self) {
  const auto first = load<Index>(self, first_lane_offset);
  return first != -1 && has_order(first) &&
         load<Index>(self, second_lane_offset) != -1 &&
         pair_lane_valid_004172e0(self, first) &&
         pair_lane_valid_004172e0(self, load<Index>(self, second_lane_offset));
}

// Server 004191C0..0041963E; phase jump table at 00419640.
void __thiscall update_track_rule_field_004191c0(StartupTrackRules *self) {
  const auto lap = grid_lap();
  scan_range_ends_004188e0(self);
  scan_range_starts_00418b00(self);
  if (phase(self) != 7) {
    store(self, first_lane_offset, first_ordered_lane(0));
    store(self, second_lane_offset, first_ordered_lane(1));
  } else if (track_rule_pair_valid_00417f50(self)) {
    const auto other = load<Index>(self, second_lane_offset);
    update_pair_timer_00420330(startup_flag_rule_0086d200,
                               load<Index>(self, first_lane_offset), other);
  } else {
    store(self, first_lane_offset, Index{-1});
    store(self, second_lane_offset, Index{-1});
  }

  Byte damage = 0;
  switch (phase(self)) {
  case 2:
    if (selected_lap() <= load<Index>(self, phase_lap_offset))
      return;
    if (caution_gate_004185f0(self, damage, true)) {
      store(self, phase_lap_offset,
            add(load<Index>(self, phase_lap_offset), 1));
    } else {
      publish_track_rule_mode_00417fd0(self, 3, 0);
      adjust_damage_baselines_004184f0(self, 50);
    }
    return;
  case 3:
  case 4:
    if (add(lap, 2) >= server_session_laps_00509510())
      return;
    if (selected_lap() > add(load<Index>(self, phase_lap_offset), 1)) {
      if (caution_gate_004185f0(self, damage, true)) {
        store(self, phase_lap_offset,
              add(load<Index>(self, phase_lap_offset), 1));
      } else {
        publish_track_rule_mode_00417fd0(self, 5, 0);
        adjust_damage_baselines_004184f0(self, 50);
      }
    } else if (within_caution_advance() &&
               !caution_gate_004185f0(self, damage, true)) {
      publish_track_rule_mode_00417fd0(self, 5, 0);
    }
    return;
  case 5: {
    const auto distance =
        static_cast<long double>(track_length_0051692a()) * 0.6f;
    auto lower = round_float(distance);
    if (binding_compare_float(distance, start_distance) == X87Order::greater)
      lower = start_distance;
    if (add(lap, 1) >= server_session_laps_00509510())
      return;
    if (caution_gate_004185f0(self, damage, true) && damage_rule_enabled()) {
      reenter_mode_four(self);
      return;
    }
    const auto *const selected = selected_model();
    if (binding_compare_float(load_float(selected, 0x186a), lower) ==
            X87Order::greater &&
        compare_float(static_cast<long double>(track_length_0051692a()) * 0.9f,
                      selected, 0x186a) == X87Order::greater) {
      publish_track_rule_mode_00417fd0(self, 6, 0);
    }
    return;
  }
  case 6: {
    if (add(lap, 1) >= server_session_laps_00509510())
      return;
    auto *const timer = bytes(self) + 0x49;
    const bool other_lanes_clear = no_recent_other_lane_004190d0(self);
    if (other_lanes_clear && timer_unset(timer)) {
      start_timer(timer, 2.0);
      return;
    }
    if (damage_rule_enabled()) {
      if (load<Word>(timer, 4) != 0)
        return;
      if (load<Word>(timer, 8) == 0xbff00000u &&
          (caution_gate_004185f0(self, damage, true) ||
           first_lane_clear_00419030() || both_lanes_missing_00419120(self))) {
        reenter_mode_four(self);
        return;
      }
    }
    if (timer_unset(timer) && lane_passed_boundary_00419140(self))
      start_timer(timer, 2.0);
    return;
  }
  case 7: {
    if (caution_gate_004185f0(self, damage, false)) {
      publish_track_rule_mode_00417fd0(self, 0, damage);
      return;
    }
    auto *const timestamp = bytes(self) + 0x43df;
    if (binding_compare_double(
            subtract_double(race_clock_00509530(), timestamp), &second) ==
        X87Order::greater) {
      double elapsed;
      binding_store_double(&elapsed,
                           subtract_double(race_clock_00509530(), timestamp));
      const auto allowance = truncate(crt_floor_006c4b4f(elapsed));
      binding_store_double(timestamp, binding_add_double(allowance, timestamp));
      adjust_each_damage_baseline_00418590(self, allowance);
    }
    return;
  }
  }
}
} // namespace nr2003::server
