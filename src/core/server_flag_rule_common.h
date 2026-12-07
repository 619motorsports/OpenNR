#pragma once
#include "../platform/msvc_alias.h"

#include <cstdint>

namespace nr2003::server {

using Rule = std::uint8_t;
using RuleTest = std::uint8_t(__thiscall *)(Rule *, std::uint32_t);
using RuleLane = void(__thiscall *)(Rule *, std::uint32_t);
using RuleAction = void(__thiscall *)(Rule *);

struct RuleMethods {
  RuleTest filter;
  RuleLane notify;
  Rule *(__thiscall *label)(Rule *);
  std::uint32_t(__thiscall *label_id)(Rule *);
  RuleLane initialize_lane, finish_lane;
  RuleAction reset, disable, update;
  RuleLane update_lane;
  RuleTest kind_eight_or_nine, kind_nine;
  std::uint32_t(__thiscall *has_kind)(Rule *, std::uint32_t);
  void(__thiscall *configure)(Rule *, std::int32_t, std::uint32_t);
  RuleLane clear_lane;
  RuleTest supports_lane;
};
NR_ASSERT_LAYOUT_32((sizeof(RuleMethods) == 0x40), "");

const RuleMethods *rule_methods(const Rule *);
std::uint8_t __thiscall reject_rule_filter(Rule *, std::uint32_t);
void __thiscall notify_rule_lane(Rule *, std::uint32_t);
Rule *__thiscall rule_label(Rule *);
std::uint32_t __thiscall zero_rule_label_id(Rule *);
void __thiscall disable_rule(Rule *);
std::uint8_t __thiscall rule_kind_eight_or_nine(Rule *, std::uint32_t);
std::uint8_t __thiscall rule_kind_nine(Rule *, std::uint32_t);
void __thiscall clear_damage_rule_lane(Rule *, std::uint32_t);
void __thiscall finish_rule_lane_00534e80(Rule *, std::uint32_t);
std::uint8_t __thiscall rule_supports_lane(Rule *, std::uint32_t);
void clear_rule_lane_kinds(Rule *);
void update_rule_models(Rule *);
void initialize_rule_label(Rule *, std::uint32_t);
std::int32_t damage_rule_lap(std::uint32_t);
void set_flag_word(volatile std::uint32_t *, std::uint32_t, std::uint32_t);
extern std::uint8_t track_range_directory_00bdae08[];
std::uint8_t __thiscall select_directional_rule_range_005360d0(
    const std::uint8_t *directory, const void *pose, std::int32_t *selected);
std::uint8_t __thiscall pit_exit_direction_allowed_0052e290(std::uint8_t *car);
bool select_directional_rule_range(const void *, std::int32_t &);
const std::uint8_t *rule_model(std::uint32_t);
std::int32_t track_range_count();
bool range_contains(std::int32_t, float);

struct TrackRangeDirectory;
std::uint32_t __thiscall test_slow_range_00536470(TrackRangeDirectory *,
                                                  const void *, std::int32_t);

struct StartupFlagTimer;
using StartupFlagClock = long double(__thiscall *)(StartupFlagTimer *);
struct [[gnu::packed]] StartupFlagTimer {
  const StartupFlagClock *methods;
  std::uint32_t time_words[2];
};
NR_ASSERT_LAYOUT_32((sizeof(StartupFlagTimer) == 0xc), "");
extern const StartupFlagClock startup_flag_timer_methods_006ebcf0[1];
double timer_deadline(const StartupFlagTimer &);
bool timer_unset(const StartupFlagTimer &);
void set_timer_deadline(StartupFlagTimer &, double);
long double timer_now(StartupFlagTimer &);

} // namespace nr2003::server
