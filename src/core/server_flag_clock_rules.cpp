#include "../platform/msvc_alias.h"
#include "game_server_track_wrap.h"
#include "server_flag_rule_common.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

namespace nr2003::core {
extern std::uint8_t track_response_first_00bdaa4c[];
}

namespace nr2003::server {
struct StartupFlagFields;
struct StartupTrackRules;
struct StartupSession;
extern StartupFlagFields *volatile model_reset_interface_00bdaa48;
extern Rule startup_flag_rule_0086cad8[], startup_flag_rule_0086ea38[];
extern Rule startup_flag_rule_0086de98[], startup_flag_rule_0086c3e0[];
extern Rule startup_flag_rule_0086db38[];
extern Rule track_range_directory_00bdae08[];
extern Rule rule_model_records_00acbaa0[];
StartupTrackRules *__cdecl race_interface_005385f0();
StartupTrackRules *__cdecl track_session_rules_00415210();
StartupSession *__cdecl server_session_interface_005385d0();
std::uint32_t __fastcall query_session_lane_0053b1b0(StartupSession *, void *,
                                                    std::uint32_t);
std::uint32_t __fastcall mark_session_lane_0053b060(StartupSession *, void *,
                                                   std::uint32_t);
Rule *__cdecl get_track_model_rules_00413e20();
std::int32_t __cdecl race_mode_005094c0();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
long double __cdecl race_clock_00509530();
long double __cdecl track_position_wrap_00516b1a(std::uint32_t);
long double __cdecl track_pair_forward_wrap_005168ba(std::uint32_t, std::uint32_t);

namespace {
using Word = std::uint32_t;
using Index = std::int32_t;
using core::X87Order;
using core::binding_add_double;
using core::binding_add_float;
using core::binding_compare_double;
using core::binding_compare_float;
using core::binding_load_double;
using core::binding_load_float;
using core::binding_store_double;
using core::binding_subtract_from_double;

constexpr double zero = 0.0, half = 0.5;
constexpr float zero_float = 0.0f;
constexpr Word unset_high = 0xbff00000u;

#ifdef _WIN32
template <class T> struct [[gnu::packed, gnu::may_alias]] Cell { T value; };
#else
template <class T> struct [[gnu::may_alias]] Cell { T value; };
#endif
template <class T> const volatile T &field(const void *object, Word offset) {
  return reinterpret_cast<const volatile Cell<T> *>(
             static_cast<const Rule *>(object) + offset)->value;
}
template <class T> volatile T &field(void *object, Word offset) {
  return reinterpret_cast<volatile Cell<T> *>(
             static_cast<Rule *>(object) + offset)->value;
}

StartupFlagTimer &timer_at(void *object, Word offset) {
  return *reinterpret_cast<StartupFlagTimer *>(static_cast<Rule *>(object) + offset);
}
Rule *timer_value(StartupFlagTimer &timer) {
  return reinterpret_cast<Rule *>(&timer) + 4;
}
void clear_deadline(Rule *value) {
  field<Word>(value, 0) = 0;
  field<Word>(value, 4) = unset_high;
}
void delay_timer(StartupFlagTimer &timer, double delay) {
  binding_store_double(timer_value(timer), binding_add_double(timer_now(timer), &delay));
}
void delay_clock(Rule *deadline, double delay) {
  binding_store_double(deadline, binding_add_double(race_clock_00509530(), &delay));
}
bool clock_expired(const Rule *deadline) {
  return binding_compare_double(race_clock_00509530(), deadline) == X87Order::greater;
}
bool timer_expired(StartupFlagTimer &timer) {
  auto *const value = timer_value(timer);
  if (timer_unset(timer))
    return false;
  if (binding_compare_double(timer_now(timer), value) == X87Order::greater)
    return true;
  return binding_compare_double(binding_subtract_from_double(timer_now(timer), value),
                                &zero) == X87Order::equal;
}
bool timer_pending(StartupFlagTimer &timer) {
  auto *const value = timer_value(timer);
  return !timer_unset(timer) &&
         binding_compare_double(timer_now(timer), value) != X87Order::greater &&
         binding_compare_double(binding_subtract_from_double(timer_now(timer), value),
                                &zero) == X87Order::greater;
}

const Rule *lane_pose(Word lane) {
  return field<const Rule *>(rule_model_records_00acbaa0 + 0x2214u * lane, 0x5ae);
}
bool lane_blocked(Word lane) {
  return field<Rule>(model_reset_interface_00bdaa48, 0x3cd + lane) != 0;
}
volatile Word &lane_word(Rule *self, Word lane) {
  return field<Word>(self, 4 + 4 * lane);
}
void update_kind_bit(Rule *self, Word lane) {
  const auto kind = rule_methods(self)->has_kind(self, lane);
  auto &word = lane_word(self, lane);
  word = (word & ~0x20000u) | ((kind & 1u) << 17);
}
void publish_kind(Rule *self, Word lane, Word kind, Word amount = 0) {
  set_flag_word(&lane_word(self, lane), kind, amount);
  update_kind_bit(self, lane);
}
void issue_race_penalty(Rule *self, Word lane) {
  auto *const rules = model_reset_interface_00bdaa48;
  using Issue = void(__thiscall *)(StartupFlagFields *, Rule *, Word, Word);
  field<const Issue *>(rules, 0)[3](rules, self + 4 + 4 * lane, 3, 1);
}
void notify_model_rules(Word lane) {
  auto *const rules = get_track_model_rules_00413e20();
  field<const RuleLane *>(rules, 0)[0x2c / 4](rules, lane);
}
void initialize_lanes(Rule *self) {
  for (Word lane = 0; lane != 48; ++lane)
    rule_methods(self)->initialize_lane(self, lane);
}
void install_timers(Rule *self, Word offset) {
  for (Word i = 0; i != 48; ++i)
    field<const StartupFlagClock *>(self, offset + 12 * i) =
        startup_flag_timer_methods_006ebcf0;
}

struct ClockMethods {
  RuleMethods base;
  Rule(__thiscall *session_gate)(Rule *);
  RuleLane issue;
};
NR_ASSERT_LAYOUT_32((sizeof(ClockMethods) == 0x48), "");
const ClockMethods *clock_methods(const Rule *self) {
  return field<const ClockMethods *>(self, 0);
}

// Server 00535E90/00535F80 use 100 track units when a boundary is unset.
bool range_window(Word position, Word segment, bool after) {
  const auto *const range = track_range_directory_00bdae08 + 0x394u * segment;
  auto limit = field<Word>(range, after ? 0x23 : 0x1f);
  if (binding_compare_float(__builtin_bit_cast(float, limit), zero_float) == X87Order::less) {
    const auto boundary = binding_load_float(field<float>(range, after ? 0x1b : 0x17));
    const float shift = after ? 100.0f : -100.0f;
    const volatile float shifted = static_cast<float>(binding_add_float(boundary, shift));
    const volatile float wrapped = static_cast<float>(
        track_position_wrap_00516b1a(__builtin_bit_cast(Word, static_cast<float>(shifted))));
    limit = __builtin_bit_cast(Word, static_cast<float>(wrapped));
  }
  const Word first = after ? field<Word>(range, 0x1b) : limit;
  const volatile float distance = static_cast<float>(track_pair_forward_wrap_005168ba(first, position));
  const Word last = after ? limit : field<Word>(range, 0x17);
  if (binding_compare_float(track_pair_forward_wrap_005168ba(first, last), distance) != X87Order::greater)
    return false;
  if (!after)
    return true;
  const auto endpoint = __builtin_bit_cast(float, position);
  return binding_compare_float(binding_load_float(field<float>(range, 0x1b)),
                               endpoint) != X87Order::equal;
}

StartupFlagTimer &entry_timer(Rule *self, Word lane) { return timer_at(self, 0x277 + 12 * lane); }
StartupFlagTimer &exit_timer(Rule *self, Word lane) { return timer_at(self, 0x4b7 + 12 * lane); }
void reset_two_clock_lane(Rule *self, Word lane) {
  field<Word>(self, 0xf7 + 4 * lane) = 0;
  clear_deadline(timer_value(entry_timer(self, lane)));
  clear_deadline(timer_value(exit_timer(self, lane)));
  field<Rule>(self, 0x6f7 + lane) = 1;
}
void __thiscall initialize_two_clock_lane_0041f270(Rule *self, Word lane) {
  rule_methods(self)->clear_lane(self, lane);
  reset_two_clock_lane(self, lane);
}
void __thiscall finish_two_clock_lane_0041f2c0(Rule *self, Word lane) {
  finish_rule_lane_00534e80(self, lane);
  reset_two_clock_lane(self, lane);
}
void __thiscall reset_two_clock_rule_0041f310(Rule *self) {
  clear_rule_lane_kinds(self);
  if (!field<Rule>(self, 0xc4))
    return;
  for (Word lane = 0; lane != 48; ++lane) {
    rule_methods(self)->initialize_lane(self, lane);
    clear_deadline(timer_value(entry_timer(self, lane)));
    clear_deadline(timer_value(exit_timer(self, lane)));
    field<Word>(self, 0xf7 + 4 * lane) = 0;
    field<Rule>(self, 0x6f7 + lane) = 1;
  }
}
void __thiscall update_two_clock_rule_0041f380(Rule *self) {
  if (field<Rule>(self, 0xc4) && game_server_model_mode_00509670(-1) == 4)
    update_rule_models(self);
}
Rule __thiscall race_gate_0041f3e0(Rule *) {
  return field<Index>(track_session_rules_00415210(), 0x3f54) == 7;
}
Rule __thiscall non_race_gate_0041f430(Rule *) {
  return field<Index>(track_session_rules_00415210(), 0x3f54) != 7;
}
void __thiscall issue_two_clock_0041f400(Rule *self, Word lane) {
  if (clock_methods(self)->session_gate(self))
    issue_race_penalty(self, lane);
}
void __thiscall issue_paired_two_clock_0041f450(Rule *self, Word lane) {
  if (!clock_methods(self)->session_gate(self) || field<Rule>(rule_model(lane), 0x59b))
    return;
  set_flag_word(&lane_word(self, lane), 2, 0);
  notify_model_rules(lane);
}
X87Order compare_race_reference(Word lane) {
  double reference;
  binding_store_double(&reference, binding_load_double(
      reinterpret_cast<const Rule *>(race_interface_005385f0()) + 0x45c + 8 * lane));
  const auto elapsed = race_clock_00509530() - static_cast<long double>(reference);
  return binding_compare_double(elapsed, &half);
}
void __thiscall update_two_clock_lane_0041f4a0(Rule *self, Word lane) {
  const auto *const model = rule_model(lane);
  auto &state = field<Word>(self, 0xf7 + 4 * lane);
  auto &saved = field<Word>(self, 0x1b7 + 4 * lane);
  auto &recent = field<Rule>(self, 0x6f7 + lane);
  auto &entry = entry_timer(self, lane);
  auto &exit = exit_timer(self, lane);
  const auto phase = state;
  if (phase > 3)
    return;
  Index selected;
  const auto *const pose = field<const Rule *>(model, 0x5ae);
  switch (phase) {
  case 0:
    if (select_directional_rule_range(pose, selected) && compare_race_reference(lane) == X87Order::less) {
      delay_timer(entry, 2);
      saved = static_cast<Word>(selected);
      state = 1;
    }
    break;
  case 1:
    if (timer_expired(entry)) {
      field<Word>(timer_value(entry), 4) = unset_high;
      field<Word>(timer_value(exit), 4) = unset_high;
      field<Word>(timer_value(entry), 0) = 0;
      field<Word>(timer_value(exit), 0) = 0;
      state = 2;
      recent = 0;
    } else if (!select_directional_rule_range(pose, selected) ||
               compare_race_reference(lane) == X87Order::greater) {
      state = 0;
    }
    break;
  case 2: {
    const auto segment = saved;
    const bool inside = range_contains(__builtin_bit_cast(Index, segment), field<float>(pose, 0x3c));
    if (inside || range_window(field<Word>(pose, 0x3c), segment, true)) {
      if (!inside)
        recent = 1;
      // Native 0041FBD0 and 0041F220 both return false, without reading inputs.
      if (compare_race_reference(lane) == X87Order::greater)
        delay_timer(exit, inside ? 5 : 10);
      else if (timer_expired(exit))
        clear_deadline(timer_value(exit));
      const auto excluded = [&] {
        if (inside)
          return select_directional_rule_range(pose, selected);
        // Three independent native predicates reload the position kind.
        if (const auto kind = field<Word>(pose, 0x50); kind == 3 || kind == 5)
          return true;
        if (field<Word>(pose, 0x50) == 4)
          return true;
        const auto kind = field<Word>(pose, 0x50);
        return kind == 2 || kind == 4;
      };
      if (excluded() || timer_pending(exit))
        clear_deadline(timer_value(entry));
      else if (timer_unset(entry))
        delay_timer(entry, inside ? 5 : 2);
    } else if (range_window(field<Word>(pose, 0x3c), segment, false)) {
      if (timer_unset(entry))
        delay_timer(entry, 1);
    } else {
      field<Word>(timer_value(entry), 0) = 0;
      state = 0;
      field<Word>(timer_value(entry), 4) = unset_high;
      return;
    }
    if (lane_blocked(lane))
      clear_deadline(timer_value(entry));
    else if (timer_expired(entry)) {
      clock_methods(self)->issue(self, lane);
      update_kind_bit(self, lane);
      state = 3;
      clear_deadline(timer_value(entry));
    }
    break;
  }
  case 3:
    if (range_contains(__builtin_bit_cast(Index, static_cast<Word>(saved)), field<float>(pose, 0x3c)))
      clear_deadline(timer_value(entry));
    else if (timer_unset(entry))
      delay_timer(entry, 2);
    else if (timer_expired(entry))
      state = 0;
    break;
  }
}

StartupFlagTimer &rollback_timer(Rule *self, Word lane) { return timer_at(self, 0x1bf + 12 * lane); }
void reset_rollback_lane(Rule *self, Word lane) {
  field<Word>(self, 0xff + 4 * lane) = 0xc3fa0000u;
  clear_deadline(timer_value(rollback_timer(self, lane)));
}
void __thiscall initialize_rollback_lane_00420cc0(Rule *self, Word lane) {
  rule_methods(self)->clear_lane(self, lane);
  reset_rollback_lane(self, lane);
}
void __thiscall finish_rollback_lane_00420d00(Rule *self, Word lane) {
  finish_rule_lane_00534e80(self, lane);
  reset_rollback_lane(self, lane);
}
void __thiscall reset_rollback_rule_00420d40(Rule *self) {
  clear_rule_lane_kinds(self);
  if (field<Rule>(self, 0xc4)) {
    initialize_lanes(self);
    field<Word>(self, 0xf7) = 0x42480000u;
    field<Word>(self, 0xfb) = 0x41200000u;
  }
}
void __thiscall update_rollback_rule_00420d80(Rule *self) {
  if (field<Rule>(self, 0xc4))
    update_rule_models(self);
}
void __thiscall update_rollback_lane_00420dd0(Rule *self, Word lane) {
  const auto offset = 0xff + 4 * lane;
  auto &baseline = field<Word>(self, offset);
  auto &timer = rollback_timer(self, lane);
  if (lane_blocked(lane)) {
    const auto distance = field<Word>(lane_pose(lane), 0x3c);
    field<Word>(timer_value(timer), 0) = 0;
    baseline = distance;
    field<Word>(timer_value(timer), 4) = unset_high;
  }
  if (field<Rule>(self, 4 + 4 * lane) & 0xf)
    return;
  auto *pose = lane_pose(lane);
  constexpr double no_baseline = -500.0;
  const auto baseline_unset = [&] {
    return binding_compare_double(binding_load_float(field<float>(self, offset)),
                                  &no_baseline) == X87Order::equal;
  };
  if (binding_compare_double(binding_load_float(field<float>(pose, 0x44)), &zero) == X87Order::less &&
      baseline_unset())
    baseline = field<Word>(pose, 0x3c);
  if (baseline_unset())
    return;
  const auto distance = field<Word>(pose, 0x3c);
  if (binding_compare_double(track_pair_wrap_0051684a(distance, baseline), &zero) == X87Order::less) {
    reset_rollback_lane(self, lane);
    return;
  }
  pose = lane_pose(lane);
  constexpr float backward = -2.0f;
  constexpr double forward = 8.94;
  if (binding_compare_float(binding_load_float(field<float>(pose, 0x44)), backward) == X87Order::less) {
    if (timer_unset(timer))
      delay_timer(timer, field<float>(self, 0xfb));
  } else if (!timer_unset(timer) &&
             binding_compare_double(binding_load_float(field<float>(pose, 0x44)), &forward) == X87Order::greater) {
    clear_deadline(timer_value(timer));
  }
  const auto saved = static_cast<Word>(baseline);
  const auto current = field<Word>(lane_pose(lane), 0x3c);
  if (binding_compare_float(track_pair_wrap_0051684a(current, saved), field<float>(self, 0xf7)) != X87Order::greater ||
      !timer_expired(timer))
    return;
  if (race_mode_005094c0() != 7)
    publish_kind(self, lane, 9);
  else if (game_server_model_mode_00509670(-1) == 5 &&
           !static_cast<Rule>(query_session_lane_0053b1b0(server_session_interface_005385d0(), nullptr, lane)))
    publish_kind(self, lane, 4, field<Word>(core::track_response_first_00bdaa4c, 0));
  else if (game_server_model_mode_00509670(-1) != 6)
    publish_kind(self, lane, 8);
}

void __thiscall initialize_pit_clock_lane_00421080(Rule *self, Word lane) {
  rule_methods(self)->clear_lane(self, lane);
  field<Word>(self, 0xf7 + 4 * lane) = 0;
}
void __thiscall finish_pit_clock_lane_004210a0(Rule *self, Word lane) {
  rule_methods(self)->initialize_lane(self, lane);
}
void __thiscall reset_pit_clock_rule_004210b0(Rule *self) {
  clear_rule_lane_kinds(self);
  for (Index i = 0; i < track_range_count(); ++i) {
    clear_deadline(self + 0x3f7 + 8 * i);
    clear_deadline(self + 0x407 + 8 * i);
  }
  initialize_lanes(self);
}
void __thiscall update_pit_clock_rule_00421110(Rule *self) {
  if (!field<Rule>(self, 0xc4) || game_server_model_mode_00509670(-1) != 4)
    return;
  constexpr double threshold = 0.10000000149011612, unset = -1.0;
  for (Index i = 0; i < track_range_count(); ++i) {
    auto &timer = timer_at(race_interface_005385f0(), 0x85 + 12 * i);
    long double remaining = -1;
    if (!timer_unset(timer)) {
      auto *const value = timer_value(timer);
      if (binding_compare_double(timer_now(timer), value) == X87Order::greater)
        remaining = 0;
      else
        remaining = binding_subtract_from_double(timer_now(timer), value);
    }
    const auto comparison = binding_compare_double(remaining, &threshold);
    auto *const started = self + 0x407 + 8 * i;
    binding_store_double(self + 0x3f7 + 8 * i, remaining);
    if (comparison == X87Order::greater || comparison == X87Order::unordered ||
        binding_compare_double(remaining, &unset) == X87Order::equal)
      clear_deadline(started);
    else if (binding_compare_double(binding_load_double(started), &zero) == X87Order::less)
      binding_store_double(started, race_clock_00509530());
  }
  update_rule_models(self);
}
void __thiscall update_pit_clock_lane_00421260(Rule *self, Word lane) {
  auto &state = field<Word>(self, 0xf7 + 4 * lane);
  auto &entry = field<Word>(self, 0x1b7 + 4 * lane);
  auto &active = field<Rule>(self, 0x417 + lane);
  auto *const deadline = self + 0x277 + 8 * lane;
  const auto ready = [&] {
    const auto order = binding_compare_double(binding_load_double(self + 0x407 + 8 * entry), &zero);
    return !(static_cast<unsigned>(order) & 0x100u);
  };
  Index segment = -1;
  const auto inside = [&] { return select_directional_rule_range(lane_pose(lane), segment); };
  switch (state) {
  case 0:
    if (inside()) {
      state = 1;
      const double grace = 1;
      const auto due = binding_add_double(race_clock_00509530(), &grace);
      entry = static_cast<Word>(segment);
      binding_store_double(deadline, due);
      active = ready();
    }
    break;
  case 1:
    if (clock_expired(deadline))
      state = 2;
    else if (!inside())
      state = 0;
    break;
  case 2:
    if (!active && ready()) {
      active = 1;
      const auto *const pose = lane_pose(lane);
      double projected;
      binding_store_double(&projected, binding_add_float(
          binding_load_float(field<float>(pose, 0x44)) * 1.5L, field<float>(pose, 0x3c)));
      const auto *const range = track_range_directory_00bdae08 + 0xc + 0x394u * entry;
      const auto order = binding_compare_double(binding_load_float(field<float>(range, 0xf)), &projected);
      if (order == X87Order::less) {
        const double delay = 3;
        const auto due = binding_add_double(race_clock_00509530(), &delay);
        state = 3;
        binding_store_double(deadline, due);
      }
    } else if (!inside()) {
      if (!ready())
        state = 0;
      else {
        state = 4;
        delay_clock(deadline, 3);
      }
    }
    break;
  case 3:
    if (!clock_expired(deadline))
      break;
    if (!inside())
      state = 0;
    else {
      active = ready();
      state = 2;
    }
    break;
  case 4:
    if (clock_expired(deadline)) {
      if (!inside() && ready() && !field<Rule>(rule_model(lane), 0x59b)) {
        publish_kind(self, lane, 2);
        notify_model_rules(lane);
        state = 0;
      }
      state = 0;
    } else if (inside()) {
      active = ready();
      state = 2;
    }
    break;
  }
}

void reset_box_lane(Rule *self, Word lane) {
  field<Word>(self, 0x11b + 4 * lane) = 0;
  field<Word>(self, 0x1db + 8 * lane) = 0;
  field<Word>(self, 0x1df + 8 * lane) = 0;
}
void __thiscall initialize_box_lane_00421650(Rule *self, Word lane) {
  rule_methods(self)->clear_lane(self, lane);
  reset_box_lane(self, lane);
}
void __thiscall finish_box_lane_00421680(Rule *self, Word lane) {
  finish_rule_lane_00534e80(self, lane);
  reset_box_lane(self, lane);
}
void __thiscall reset_box_rule_00421950(Rule *self) {
  clear_rule_lane_kinds(self);
  initialize_lanes(self);
}
void __thiscall update_box_rule_00421970(Rule *self) {
  if (field<Index>(self, 0x117) && field<Rule>(self, 0xc4) &&
      game_server_model_mode_00509670(-1) == 4)
    update_rule_models(self);
}
bool in_box_004219e0(Rule *self, Word lane) {
  const auto count = field<Index>(self, 0x117);
  const auto *const pose = lane_pose(lane);
  for (Index i = 0; i < count; ++i) {
    const auto *const box = self + 0xf7 + 16 * i;
    if (binding_compare_float(binding_load_float(field<float>(pose, 0x3c)), field<float>(box, 0)) == X87Order::greater &&
        binding_compare_float(binding_load_float(field<float>(pose, 0x3c)), field<float>(box, 4)) == X87Order::less &&
        binding_compare_float(binding_load_float(field<float>(pose, 0x40)), field<float>(box, 8)) == X87Order::greater &&
        binding_compare_float(binding_load_float(field<float>(pose, 0x40)), field<float>(box, 12)) == X87Order::less)
      return true;
  }
  return false;
}
void __thiscall update_box_lane_00421a60(Rule *self, Word lane) {
  const auto inside = in_box_004219e0(self, lane);
  auto &state = field<Word>(self, 0x11b + 4 * lane);
  auto *const deadline = self + 0x1db + 8 * lane;
  switch (state) {
  case 0:
    if (inside) {
      state = 1;
      delay_clock(deadline, half);
    }
    break;
  case 1:
    if (!inside)
      state = 0;
    else if (clock_expired(deadline)) {
      state = 2;
      clear_deadline(deadline);
    }
    break;
  case 2:
    if (!inside) {
      state = 3;
      delay_clock(deadline, 1);
    } else {
      const auto *const pose = lane_pose(lane);
      const auto z = binding_load_float(field<float>(pose, 0x14));
      const auto y = binding_load_float(field<float>(pose, 0x10));
      const auto x = binding_load_float(field<float>(pose, 0xc));
      if (binding_compare_double((x * x + y * y) + z * z, &half) != X87Order::less)
        clear_deadline(deadline);
      else if (binding_compare_double(binding_load_double(deadline), &zero) == X87Order::less)
        delay_clock(deadline, half);
      else if (clock_expired(deadline))
        state = 4;
    }
    break;
  case 3:
    if (inside) {
      state = 2;
      clear_deadline(deadline);
    } else if (clock_expired(deadline)) {
      state = 4;
      if (race_mode_005094c0() == 4)
        mark_session_lane_0053b060(server_session_interface_005385d0(), nullptr, lane);
      else if (race_mode_005094c0() == 5 || race_mode_005094c0() == 6)
        publish_kind(self, lane, 9);
      else if (race_mode_005094c0() == 7) {
        issue_race_penalty(self, lane);
        update_kind_bit(self, lane);
      }
    }
    break;
  case 4:
    if (!inside) {
      state = 5;
      delay_clock(deadline, 20);
    }
    break;
  case 5:
    if (inside)
      state = 4;
    else if (clock_expired(deadline))
      state = 0;
    break;
  }
}

template <Word Address, Word Kind> Word __thiscall has_kind(Rule *self, Word lane) {
  return (lane_word(self, lane) & 0xf) == Kind;
}
// Stock entries 00422A70 and 00422C40 both clear only AL.
template <Word Address> Word __thiscall no_kind(Rule *, Word) {
  return 0;
}
void __thiscall configure_two_clock_00422a40(Rule *self, Index mode, Word option) {
  disable_rule(self);
  if (!static_cast<Rule>(option) && mode >= 6 && mode <= 7)
    field<Rule>(self, 0xc4) = 1;
}
void __thiscall configure_pit_clock_00422c50(Rule *self, Index mode, Word option) {
  disable_rule(self);
  if (!static_cast<Rule>(option) && mode == 7)
    field<Rule>(self, 0xc4) = 1;
}
template <Word Address> void __thiscall configure_box_or_rollback(Rule *self, Index mode, Word) {
  disable_rule(self);
  if (mode >= 4 && mode <= 7)
    field<Rule>(self, 0xc4) = 1;
}
constexpr RuleMethods methods(RuleLane initialize, RuleLane finish,
                              RuleAction reset, RuleAction update, RuleLane tick,
                              decltype(RuleMethods::has_kind) kind,
                              decltype(RuleMethods::configure) configure) {
  return {reject_rule_filter, notify_rule_lane, rule_label, zero_rule_label_id,
          initialize, finish, reset, disable_rule, update, tick,
          rule_kind_eight_or_nine, rule_kind_nine, kind, configure,
          clear_damage_rule_lane, rule_supports_lane};
}
constexpr auto two_clock_base = methods(initialize_two_clock_lane_0041f270,
    finish_two_clock_lane_0041f2c0, reset_two_clock_rule_0041f310, update_two_clock_rule_0041f380,
    update_two_clock_lane_0041f4a0, has_kind<0x422a20, 3>, configure_two_clock_00422a40);
constexpr auto paired_two_clock_base = [] {
  auto base = two_clock_base;
  base.has_kind = no_kind<0x422a70>;
  return base;
}();
constexpr ClockMethods two_clock_methods_006ec260{two_clock_base,
    race_gate_0041f3e0, issue_two_clock_0041f400};
constexpr ClockMethods paired_two_clock_methods_006ec2a8{paired_two_clock_base,
    non_race_gate_0041f430, issue_paired_two_clock_0041f450};
constexpr auto rollback_methods_006ec4c0 = methods(initialize_rollback_lane_00420cc0,
    finish_rollback_lane_00420d00, reset_rollback_rule_00420d40, update_rollback_rule_00420d80,
    update_rollback_lane_00420dd0, has_kind<0x422c00, 5>, configure_box_or_rollback<0x422c20>);
constexpr auto pit_clock_methods_006ec500 = methods(initialize_pit_clock_lane_00421080,
    finish_pit_clock_lane_004210a0, reset_pit_clock_rule_004210b0, update_pit_clock_rule_00421110,
    update_pit_clock_lane_00421260, no_kind<0x422c40>, configure_pit_clock_00422c50);
constexpr auto box_methods_006ec540 = methods(initialize_box_lane_00421650,
    finish_box_lane_00421680, reset_box_rule_00421950, update_box_rule_00421970,
    update_box_lane_00421a60, has_kind<0x422c70, 3>, configure_box_or_rollback<0x422c90>);

void construct_clock_rule(Rule *self, const RuleMethods &table, Word label) {
  field<const RuleMethods *>(self, 0) = &table;
  initialize_rule_label(self, label);
}
void construct_two_clock(Rule *self) {
  install_timers(self, 0x277);
  install_timers(self, 0x4b7);
  construct_clock_rule(self, two_clock_methods_006ec260.base, 0x52af);
}
} // namespace

void __cdecl cpp_initializer_0041b9f0() {
  construct_two_clock(startup_flag_rule_0086cad8);
}
void __cdecl cpp_initializer_0041ba80() {
  auto *const self = startup_flag_rule_0086ea38;
  construct_two_clock(self);
  construct_clock_rule(self, paired_two_clock_methods_006ec2a8.base, 0x52af);
}
void __cdecl cpp_initializer_0041be70() {
  auto *const self = startup_flag_rule_0086de98;
  install_timers(self, 0x1bf);
  construct_clock_rule(self, rollback_methods_006ec4c0, 0x52b5);
}
void __cdecl cpp_initializer_0041bee0() {
  construct_clock_rule(startup_flag_rule_0086c3e0, pit_clock_methods_006ec500, 0x52b6);
}
void __cdecl cpp_initializer_0041bf40() {
  construct_clock_rule(startup_flag_rule_0086db38, box_methods_006ec540, 0x52b7);
}
} // namespace nr2003::server
