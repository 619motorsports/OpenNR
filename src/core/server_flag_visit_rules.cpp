#include "server_flag_rule_common.h"

namespace nr2003::session_stage {
using Word = std::uint32_t;
}

namespace nr2003::server {

using session_stage::Word;

struct StartupFlagFields;
struct StartupTrackRules;
struct StageTrackRules {
  Word __thiscall restrict_lap_count_00415a30(Word);
};

extern Rule startup_flag_rule_0086c1f8[], startup_flag_rule_0086c038[],
    startup_flag_rule_0086b018[], startup_flag_rule_0086e500[],
    startup_flag_rule_0086d400[], startup_flag_rule_0086f170[],
    startup_flag_rule_0086cad8[], startup_flag_rule_0086c828[],
    startup_flag_rule_0086e6f8[], startup_flag_rule_0086d200[],
    startup_flag_rule_0086b908[], startup_flag_rule_0086f900[],
    startup_flag_rule_0086de98[], startup_flag_rule_0086c3e0[],
    startup_flag_rule_0086db38[], startup_flag_rule_0086d308[],
    startup_flag_rule_0086bc40[];
extern Rule track_range_directory_00bdae08[];
extern StartupFlagFields *volatile model_reset_interface_00bdaa48;
StartupTrackRules *__cdecl track_session_rules_00415210();
StartupTrackRules *__cdecl race_interface_005385f0();
std::uint8_t *__thiscall read_lane_race_flags_0053d100(
    const StartupTrackRules *, std::uint8_t *, std::uint32_t);
Rule *__cdecl get_track_model_rules_00413e20();
Rule *__cdecl race_configuration_00544700();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
std::int32_t __cdecl race_mode_005094c0();
long double __cdecl race_clock_00509530();

namespace {

using Index = std::int32_t;

template <class T> struct [[gnu::packed]] Cell { T value; };
template <class T> T load(const void *base, Word offset) {
  return reinterpret_cast<const volatile Cell<T> *>(
             static_cast<const Rule *>(base) + offset)->value;
}
template <class T> void store(void *base, Word offset, T value) {
  reinterpret_cast<volatile Cell<T> *>(static_cast<Rule *>(base) + offset)
      ->value = value;
}

} // namespace

// Server 00535000 returns the pose predicate in AL.
bool __cdecl excludes_pit_pose_00535000(const void *pose) {
  if (!pose)
    return false;
  const auto kind = load<Word>(pose, 0x50);
  return kind == 2 || kind == 4;
}

namespace {

constexpr Word enabled = 0xc4;
constexpr Word lane_word(Word lane) { return 4 + 4 * lane; }
Index session_mode() { return load<Index>(track_session_rules_00415210(), 0x3f54); }
Index session_completed_laps() {
  return load<Index>(track_session_rules_00415210(), 0x3f58);
}
void initialize_lanes(Rule *self) {
  for (Word lane = 0; lane != 48; ++lane)
    rule_methods(self)->initialize_lane(self, lane);
}
void *model_pose(const Rule *model) { return load<void *>(model, 0x5ae); }

Word penalty_with_kind_bit(Rule *self, Word lane, Word kind, Word amount) {
  const auto offset = lane_word(lane);
  set_flag_word(reinterpret_cast<volatile Word *>(self + offset), kind, amount);
  const Word bit = rule_methods(self)->has_kind(self, lane) & 1u;
  return (load<Word>(self, offset) & ~0x20000u) | (bit << 17);
}
void publish_penalty(Rule *self, Word lane, Word kind) {
  store(self, lane_word(lane), penalty_with_kind_bit(self, lane, kind, 0));
}

constexpr Word visit_mask(Word lane) { return 0xf8 + 4 * (lane / 32); }
constexpr Word visit_bit(Word lane) { return 1u << (lane % 32); }
void clear_visit_masks(Rule *self) {
  store(self, 0xf8, Word{0});
  store(self, 0xfc, Word{0});
}
bool in_visit_range(const void *pose) {
  Index ignored;
  return select_directional_rule_range(pose, ignored);
}
void __thiscall initialize_visit_lane_0041fca0(Rule *self, Word lane) {
  rule_methods(self)->clear_lane(self, lane);
  store(self, 0x100 + lane, Rule{0});
}
void __thiscall finish_visit_lane_0041fcc0(Rule *self, Word lane) {
  finish_rule_lane_00534e80(self, lane);
}
void __thiscall reset_visit_rule_0041fbe0(Rule *self) {
  clear_rule_lane_kinds(self);
  clear_visit_masks(self);
  initialize_lanes(self);
}
void __thiscall update_visit_rule_0041fc10(Rule *self) {
  if (session_mode() == 7 || game_server_model_mode_00509670(-1) != 4) {
    store(self, 0xf7, Rule{0});
    return;
  }
  if (!load<Rule>(self, 0xf7)) {
    clear_visit_masks(self);
    for (Word lane = 0; lane != 48; ++lane) {
      const auto *model = rule_model(lane);
      if (load<Word>(model, 4) && load<Rule>(model, 0x1233) &&
          in_visit_range(model_pose(model))) {
        const auto mask = visit_mask(lane);
        store(self, mask, load<Word>(self, mask) | visit_bit(lane));
      }
    }
    store(self, 0xf7, Rule{1});
  }
  update_rule_models(self);
}
void __thiscall update_visit_lane_0041fd50(Rule *self, Word lane) {
  const auto *model = rule_model(lane);
  if (load<Rule>(model, 0x59b) ||
      load<Rule>(track_session_rules_00415210(), 0x3ef0 + lane))
    return;
  const auto inside = 0x100 + lane;
  const auto deadline = 0x130 + 8 * lane;
  const auto mask = visit_mask(lane);
  const auto bit = visit_bit(lane);
  if (load<Rule>(self, inside)) {
    if (!in_visit_range(model_pose(model)) ||
        load<Rule>(model_reset_interface_00bdaa48, 0x3cd + lane)) {
      store(self, inside, Rule{0});
      return;
    }
    const auto now = race_clock_00509530();
    if (!(now > load<double>(self, deadline)))
      return;
    const auto index = load<Index>(model, 0x1397);
    if (!test_slow_range_00536470(
            reinterpret_cast<TrackRangeDirectory *>(track_range_directory_00bdae08),
            model_pose(model), index))
      return;
    publish_penalty(self, lane, 2);
    auto *rules = get_track_model_rules_00413e20();
    load<const RuleLane *>(rules, 0)[0x2c / 4](rules, lane);
    store(self, mask, load<Word>(self, mask) | bit);
    store(self, inside, Rule{0});
  } else if (!in_visit_range(model_pose(model))) {
    store(self, mask, load<Word>(self, mask) & ~bit);
  } else if (!(load<Word>(self, mask) & bit) &&
             !static_cast<Rule>(reinterpret_cast<StageTrackRules *>(
                 track_session_rules_00415210())->restrict_lap_count_00415a30(lane))) {
    store(self, inside, Rule{1});
    store(self, deadline, static_cast<double>(race_clock_00509530() + 2.0));
  }
}
Word __thiscall visit_has_kind_00422ad0(Rule *, Word) { return 0; }
void __thiscall configure_visit_rule_00422ae0(Rule *self, Index mode, Word option) {
  store(self, enabled, Rule{0});
  if (static_cast<Rule>(option) == 0 && mode == 7)
    store(self, enabled, Rule{1});
}

StartupFlagTimer &pair_timer(Rule *self, Word lane) {
  return *reinterpret_cast<StartupFlagTimer *>(self + 0xf7 + 12 * lane);
}
void __thiscall initialize_pair_lane_0041ff50(Rule *self, Word lane) {
  rule_methods(self)->clear_lane(self, lane);
  set_timer_deadline(pair_timer(self, lane), -1.0);
}
void __thiscall finish_pair_lane_0041ff80(Rule *self, Word lane) {
  finish_rule_lane_00534e80(self, lane);
  set_timer_deadline(pair_timer(self, lane), -1.0);
}
void __thiscall reset_pair_rule_0041ffb0(Rule *self) {
  clear_rule_lane_kinds(self);
  initialize_lanes(self);
}
void __thiscall update_pair_rule_0041ffd0(Rule *self) {
  if (!load<Rule>(self, enabled) || race_mode_005094c0() != 7 ||
      session_mode() != 7)
    return;
  for (Index bank = 0; bank < load<Index>(get_track_model_rules_00413e20(), 0x3f4);
       ++bank) {
    const auto first = 0xc + 4 * static_cast<Word>(bank);
    for (auto offset = first;; offset += 8) {
      const auto *rules = get_track_model_rules_00413e20();
      if (static_cast<Index>(first) < 0xc || bank >= load<Index>(rules, 0x3f4) ||
          load<Word>(rules, offset) == UINT32_MAX)
        break;
      rules = get_track_model_rules_00413e20();
      const auto lane = bank < load<Index>(rules, 0x3f4)
                            ? load<Word>(rules, offset) : UINT32_MAX;
      rule_methods(self)->update_lane(self, lane);
    }
  }
}
const void *pair_pose(Word lane) {
  auto *model = rule_model(lane);
  return model ? model_pose(model) : nullptr;
}
void __thiscall update_pair_lane_00420080(Rule *self, Word lane) {
  if (!load<Rule>(self, enabled))
    return;
  using GetPair = Word(__thiscall *)(Rule *, Word);
  auto *rules = get_track_model_rules_00413e20();
  const auto paired = load<GetPair>(load<const void *>(rules, 0), 0x20)(rules, lane);
  const auto mode = load<Word>(race_configuration_00544700(), 0x4c);
  const long double sign = (mode & 0xf000u) == 0x1000u ? 1 : -1;
  if (paired == UINT32_MAX)
    return;
  const auto *pose = pair_pose(lane);
  const auto *other = pair_pose(paired);
  const auto reference = load<double>(track_session_rules_00415210(), 0x45c + 8 * lane);
  const auto now = race_clock_00509530();
  auto &timer = pair_timer(self, lane);
  constexpr float maximum_gap = __builtin_bit_cast(float, Word{0x4120cec4});
  if (!(static_cast<long double>(reference) + 1.0 > now) || !pose || !other ||
      !(load<float>(other, 0x3c) > 100.0f) ||
      !(load<float>(pose, 0x3c) > load<float>(other, 0x3c)) ||
      !(static_cast<long double>(load<float>(other, 0x3c)) + maximum_gap >
        load<float>(pose, 0x3c)) ||
      !(load<float>(pose, 0x44) > load<float>(other, 0x44)) ||
      !(sign * load<float>(other, 0x40) < sign * load<float>(pose, 0x40))) {
    set_timer_deadline(timer, -1.0);
    return;
  }
  if (!timer_unset(timer)) {
    const auto first = timer_now(timer);
    const bool expired = first > timer_deadline(timer);
    bool exact = false;
    if (!expired) {
      const auto second = timer_now(timer);
      exact = static_cast<long double>(timer_deadline(timer)) - second == 0.0;
    }
    if (expired || exact) {
      const auto word = penalty_with_kind_bit(self, lane, 3, 1);
      set_timer_deadline(timer, -1.0);
      store(self, lane_word(lane), word);
      return;
    }
  }
  if (timer_unset(timer))
    set_timer_deadline(timer, static_cast<double>(timer_now(timer) + 0.5));
}
Word __thiscall pair_has_kind_00422b00(Rule *self, Word lane) {
  return (load<Rule>(self, lane_word(lane)) & 0xfu) != 0;
}
void __thiscall configure_pair_rule_00422b20(Rule *self, Index mode, Word option) {
  store(self, enabled, Rule{0});
  if (static_cast<Rule>(option) == 0 && mode == 7)
    store(self, enabled, Rule{1});
}

// Server 00720B98; this excludes the aggregate receiver itself and the extra banks.
Rule *const aggregate_members_00720b98[]{
    startup_flag_rule_0086c1f8, startup_flag_rule_0086d400,
    startup_flag_rule_0086f170, startup_flag_rule_0086cad8,
    startup_flag_rule_0086c828, startup_flag_rule_0086e6f8,
    startup_flag_rule_0086d200, startup_flag_rule_0086b908,
    startup_flag_rule_0086f900, startup_flag_rule_0086de98,
    startup_flag_rule_0086c3e0, startup_flag_rule_0086db38,
    startup_flag_rule_0086d308, nullptr};
Rule *const aggregate_extra[]{startup_flag_rule_0086c038,
                              startup_flag_rule_0086e500,
                              startup_flag_rule_0086b018};
constexpr Word lap_offset(Word lane, Word bank) { return 0xf7 + 4 * lane + 0xc0 * bank; }
Index lap_add(Index lhs, Index rhs) {
  return __builtin_bit_cast(Index, static_cast<Word>(lhs) + static_cast<Word>(rhs));
}
Index lap_subtract(Index lhs, Index rhs) {
  return __builtin_bit_cast(Index, static_cast<Word>(lhs) - static_cast<Word>(rhs));
}
void __thiscall initialize_aggregate_lane_00421fb0(Rule *self, Word lane) {
  rule_methods(self)->clear_lane(self, lane);
  store(self, lap_offset(lane, 0), Index{-1});
}
void __thiscall finish_aggregate_lane_00421fd0(Rule *self, Word lane) {
  finish_rule_lane_00534e80(self, lane);
}
void __thiscall reset_aggregate_rule_00421fe0(Rule *self) {
  clear_rule_lane_kinds(self);
  if (load<Rule>(self, enabled))
    initialize_lanes(self);
}
void __thiscall update_aggregate_rule_00422010(Rule *self) {
  if (load<Rule>(self, enabled))
    update_rule_models(self);
}
void __thiscall update_aggregate_lane_00422060(Rule *self, Word lane) {
  if (load<Rule>(self, lane_word(lane)) & 0xfu)
    return;
  Rule flags;
  if (!(*read_lane_race_flags_0053d100(race_interface_005385f0(), &flags, lane) & 1u)) {
    for (Word bank = 0; bank != 4; ++bank)
      store(self, lap_offset(lane, bank), Index{-1});
    return;
  }
  if (game_server_model_mode_00509670(-1) >= 5)
    return;
  for (Word bank = 0; bank != 3; ++bank) {
    const auto offset = lap_offset(lane, bank + 1);
    if (!(load<Rule>(aggregate_extra[bank], lane_word(lane)) & 0xfu))
      store(self, offset, Index{-1});
    else if (load<Index>(self, offset) == -1)
      store(self, offset, lap_add(damage_rule_lap(lane), 4));
  }
  auto member = aggregate_members_00720b98;
  for (; *member; ++member) {
    if (static_cast<Rule>(rule_methods(*member)->has_kind(*member, lane)))
      break;
  }
  const auto offset = lap_offset(lane, 0);
  if (!*member)
    store(self, offset, Index{-1});
  else if (load<Index>(self, offset) == -1) {
    const auto base = session_mode() == 7 ? damage_rule_lap(lane) : session_completed_laps();
    store(self, offset, lap_add(base, 4));
  }
  const auto target = load<Index>(self, offset);
  if (target != -1 && target <= damage_rule_lap(lane) && session_mode() == 7) {
    if (load<Index>(track_session_rules_00415210(), 0x9cc) > 0 &&
        session_completed_laps() >= lap_subtract(target, 4)) {
      const auto completed = session_completed_laps();
      const auto elapsed = lap_add(completed, lap_subtract(4, load<Index>(self, offset)));
      store(self, offset, lap_add(damage_rule_lap(lane), lap_subtract(5, elapsed)));
    } else if (!excludes_pit_pose_00535000(model_pose(rule_model(lane)))) {
      publish_penalty(self, lane, 8);
    }
  }
  if (excludes_pit_pose_00535000(model_pose(rule_model(lane))))
    return;
  for (Word bank = 1; bank != 4; ++bank) {
    const auto limit = load<Index>(self, lap_offset(lane, bank));
    if (limit != -1 && limit <= damage_rule_lap(lane))
      publish_penalty(self, lane, 8);
  }
}
Word __thiscall aggregate_has_kind_00422ce0(Rule *, Word) { return 0; }
void __thiscall configure_aggregate_rule_00422cf0(Rule *self, Index mode, Word) {
  store(self, enabled, Rule{0});
  if (mode == 4 || (mode > 5 && mode <= 7))
    store(self, enabled, Rule{1});
}

constexpr RuleMethods pit_visit_methods_006ec380{
    reject_rule_filter, notify_rule_lane, rule_label, zero_rule_label_id,
    initialize_visit_lane_0041fca0, finish_visit_lane_0041fcc0,
    reset_visit_rule_0041fbe0, disable_rule, update_visit_rule_0041fc10,
    update_visit_lane_0041fd50, rule_kind_eight_or_nine, rule_kind_nine,
    visit_has_kind_00422ad0, configure_visit_rule_00422ae0,
    clear_damage_rule_lane, rule_supports_lane};
constexpr RuleMethods pair_methods_006ec3c0{
    reject_rule_filter, notify_rule_lane, rule_label, zero_rule_label_id,
    initialize_pair_lane_0041ff50, finish_pair_lane_0041ff80,
    reset_pair_rule_0041ffb0, disable_rule, update_pair_rule_0041ffd0,
    update_pair_lane_00420080, rule_kind_eight_or_nine, rule_kind_nine,
    pair_has_kind_00422b00, configure_pair_rule_00422b20,
    clear_damage_rule_lane, rule_supports_lane};
constexpr RuleMethods aggregate_methods_006ec5c0{
    reject_rule_filter, notify_rule_lane, rule_label, zero_rule_label_id,
    initialize_aggregate_lane_00421fb0, finish_aggregate_lane_00421fd0,
    reset_aggregate_rule_00421fe0, disable_rule, update_aggregate_rule_00422010,
    update_aggregate_lane_00422060, rule_kind_eight_or_nine, rule_kind_nine,
    aggregate_has_kind_00422ce0, configure_aggregate_rule_00422cf0,
    clear_damage_rule_lane, rule_supports_lane};

} // namespace

void __cdecl initialize_pit_visit_rule_0041bc50() {
  auto *self = startup_flag_rule_0086c828;
  store(self, 0, &pit_visit_methods_006ec380);
  initialize_rule_label(self, 0x52b0);
}
void __cdecl initialize_pair_rule_0041bcb0() {
  auto *self = startup_flag_rule_0086e6f8;
  for (Word lane = 0; lane != 48; ++lane)
    pair_timer(self, lane).methods = startup_flag_timer_methods_006ebcf0;
  store(self, 0, &pair_methods_006ec3c0);
  initialize_rule_label(self, 0x52b1);
}
void __cdecl initialize_aggregate_rule_0041bfd0() {
  auto *self = startup_flag_rule_0086bc40;
  store(self, 0, &aggregate_methods_006ec5c0);
  initialize_rule_label(self, 0x52b8);
}

} // namespace nr2003::server
