#include "../menus/layout_controls.h"
#include "../network/session_result_native_construction.h"
#include "../network/socket_service.h"
#include "../physics/model_damage_input.h"
#include "../physics/model_damage_totals.h"
#include "../physics/model_wear.h"
#include "../physics/pit_lane_query.h"
#include "game_server_status_packets.h"
#include "game_server_track_controller.h"
#include "interface_startup.h"
#include "session_result_gate.h"
#include "x87_trig.h"

#include <cstddef>
#include <initializer_list>

namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];

const void *startup_flag_table_00721b40[22]{
    main_zero_state_00761000 + (0x0086D188 - 0x00761000),
    main_zero_state_00761000 + (0x0086CFC8 - 0x00761000),
    main_zero_state_00761000 + (0x0086BFA8 - 0x00761000),
    main_zero_state_00761000 + (0x0086F490 - 0x00761000),
    main_zero_state_00761000 + (0x0086E390 - 0x00761000),
    main_zero_state_00761000 + (0x0086C160 - 0x00761000),
    main_zero_state_00761000 + (0x00870100 - 0x00761000),
    main_zero_state_00761000 + (0x00870BC8 - 0x00761000),
    main_zero_state_00761000 + (0x0086DA68 - 0x00761000),
    main_zero_state_00761000 + (0x0086F9C8 - 0x00761000),
    main_zero_state_00761000 + (0x0086D7B8 - 0x00761000),
    main_zero_state_00761000 + (0x0086F688 - 0x00761000),
    main_zero_state_00761000 + (0x0086E190 - 0x00761000),
    main_zero_state_00761000 + (0x0086C898 - 0x00761000),
    main_zero_state_00761000 + (0x00870890 - 0x00761000),
    main_zero_state_00761000 + (0x0086EE28 - 0x00761000),
    main_zero_state_00761000 + (0x0086D370 - 0x00761000),
    main_zero_state_00761000 + (0x0086EAC8 - 0x00761000),
    main_zero_state_00761000 + (0x00871858 - 0x00761000),
    main_zero_state_00761000 + (0x0086CBD0 - 0x00761000),
    main_zero_state_00761000 + (0x0086E298 - 0x00761000),
    nullptr,
};

namespace {
using Rule = unsigned char;
using Lane = void(__thiscall *)(Rule *, std::uint32_t);
using Test = std::uint8_t(__thiscall *)(Rule *, std::uint32_t);
using Action = void(__thiscall *)(Rule *);

struct RuleMethods {
  Test filter;
  Lane notify;
  unsigned char *(__thiscall *label)(Rule *);
  std::uint32_t(__thiscall *label_id)(Rule *);
  Lane initialize_lane;
  Lane finish_lane;
  Action reset;
  Action disable;
  Action update;
  Lane update_lane;
  Test kind_eight_or_nine;
  Test kind_nine;
  std::uint32_t(__thiscall *has_kind)(Rule *, std::uint32_t);
  void(__thiscall *configure)(Rule *, std::int32_t, std::uint32_t);
  Lane clear_lane;
  Test supports_lane;
};

struct PitMethods {
  RuleMethods base;
  Lane issue_penalty;
  std::uint8_t(__thiscall *check_track_mode)(Rule *);
};
static_assert(sizeof(RuleMethods) == 0x40);
static_assert(sizeof(PitMethods) == 0x48);
static_assert(offsetof(RuleMethods, clear_lane) == 0x38);

template <class T> struct __attribute__((packed)) RuleField {
  T value;
};
template <class T> auto &cell(Rule *self, std::uint32_t offset) {
  return *reinterpret_cast<volatile RuleField<T> *>(self + offset);
}

Rule *rule_storage(std::uint32_t address) {
  return main_zero_state_00761000 + (address - 0x00761000);
}

const RuleMethods *methods(Rule *self) {
  return cell<const RuleMethods *>(self, 0).value;
}

auto &lane_word(Rule *self, std::uint32_t lane) {
  return cell<std::uint32_t>(self, 4 + 4 * lane);
}

std::uint8_t __thiscall reject_filter_00422840(Rule *, std::uint32_t) {
  return 0;
}
void __thiscall notify_00422850(Rule *, std::uint32_t) {}
unsigned char *__thiscall label_00422870(Rule *self) { return self + 0xc5; }
std::uint32_t __thiscall label_id_00535350(Rule *) { return 0; }
void __thiscall disable_00535380(Rule *self) {
  cell<std::uint8_t>(self, 0xc4).value = 0;
}
std::uint8_t __thiscall supports_lane_00422860(Rule *, std::uint32_t) {
  return 1;
}

std::uint8_t __thiscall kind_eight_or_nine_0041c920(Rule *self,
                                                    std::uint32_t lane) {
  const auto kind = lane_word(self, lane).value & 0xf;
  return kind == 8 || kind == 9;
}

std::uint8_t __thiscall kind_nine_0041c940(Rule *self, std::uint32_t lane) {
  return (cell<std::uint8_t>(self, 4 + 4 * lane).value & 0xf) == 9;
}

// 005351E0 with amount zero writes the kind before clearing the amount.
void set_kind(volatile RuleField<std::uint32_t> &word, std::uint32_t kind) {
  const auto original = word.value;
  word.value = (original & ~0xfu) | kind;
  word.value = (original & 0xffff0000u) | kind;
}

void __thiscall clear_lane_00535310(Rule *self, std::uint32_t lane) {
  auto &word = lane_word(self, lane);
  set_kind(word, 0);
  word.value = word.value & ~0x10000u;
}

void clear_lane_kinds(Rule *self) {
  for (std::uint32_t lane = 0; lane < 48; ++lane) {
    auto &word = lane_word(self, lane);
    word.value = word.value & ~0xfu;
  }
}

void initialize_rule_lanes(Rule *self) {
  for (std::uint32_t lane = 0; lane < 48; ++lane)
    methods(self)->initialize_lane(self, lane);
}

void visit_active_rule_models(Rule *self) {
  auto &head_cell = cell<Rule *>(server_active_model_head_00acca24, 0);
  auto *head = head_cell.value;
  auto *model = head;
  while (model) {
    if (cell<std::uint8_t>(model, 0x1233).value) {
      methods(self)->update_lane(self,
                                 cell<std::uint32_t>(model, 0x122e).value);
      head = head_cell.value;
    }
    auto *link = cell<Rule *>(model, 4).value;
    model = link ? link - 4 : nullptr;
    if (model == head)
      break;
  }
}

std::int32_t rule_lap_count(std::uint32_t lane) {
  using GetRecords = nr::physics::ModelLapRecords *(__thiscall *)(void *);
  auto *model = static_cast<Rule *>(nr::physics::model_interface_00538ab0());
  auto *table = cell<Rule *>(model, 0).value;
  auto *records = cell<GetRecords>(table, 0x30).value(model);
  return records->lap_count_005443c0(__builtin_bit_cast(std::int32_t, lane));
}

void refresh_kind_bit(Rule *self, std::uint32_t lane) {
  const auto kind = methods(self)->has_kind(self, lane);
  auto &word = lane_word(self, lane);
  word.value = (word.value & ~0x20000u) | ((kind & 1u) << 17);
}

void __thiscall finish_damage_lane_0041d220(Rule *self, std::uint32_t lane) {
  cell<std::int32_t>(self, 0xf7 + lane * 4).value = -1;
}

void __thiscall initialize_damage_lane_0041d200(Rule *self,
                                                std::uint32_t lane) {
  methods(self)->clear_lane(self, lane);
  finish_damage_lane_0041d220(self, lane);
}

void __thiscall reset_damage_rule_0041d240(Rule *self) {
  clear_lane_kinds(self);
  if (cell<std::uint8_t>(self, 0xc4).value)
    initialize_rule_lanes(self);
}

void __thiscall update_damage_rule_0041d270(Rule *self) {
  if (cell<std::uint8_t>(self, 0xc4).value)
    visit_active_rule_models(self);
}

// 0041D2C0 feeds the still-extended sum into both comparisons. Only ordered
// values above 0.4f are scaled; 0041D33E rejects an unordered result as well.
bool damage_above_threshold(Rule *damage) {
  static const float upper = 1.0f, lower = 0.4f, scale = 0.75f, zero = 0.0f;
  static const double threshold = 0.4;
  std::uint16_t status;
  __asm__ volatile(
      "flds 0x58(%[damage]); fadds 0x4c(%[damage]); "
      "fcoms %[upper]; fnstsw %%ax; testw $0x4100, %%ax; jnz 1f; "
      "fstp %%st(0); flds %[upper]; jmp 2f; "
      "1: fcoms %[lower]; fnstsw %%ax; testw $0x4100, %%ax; jz 2f; "
      "fstp %%st(0); flds %[zero]; jmp 3f; "
      "2: fmuls %[scale]; 3: fcompl %[threshold]; fnstsw %%ax"
      : "=&a"(status)
      : [damage] "r"(damage), [upper] "m"(upper), [lower] "m"(lower),
        [scale] "m"(scale), [zero] "m"(zero), [threshold] "m"(threshold)
      : "st", "cc", "memory");
  return (status & 0x4100) == 0;
}

void __thiscall update_damage_lane_0041d330(Rule *self, std::uint32_t lane) {
  auto *model = nr::physics::get_model_record_004f5970(
      __builtin_bit_cast(std::int32_t, lane));
  auto *damage = nr::physics::snapshot_model_damage_00567630(
      cell<std::int32_t>(model, 0x5b2).value);
  auto &cached_lap = cell<std::int32_t>(self, 0xf7 + 4 * lane);
  if (!damage_above_threshold(damage)) {
    methods(self)->clear_lane(self, lane);
    cached_lap.value = -1;
    return;
  }
  if (cached_lap.value == -1)
    cached_lap.value = rule_lap_count(lane);
  const auto lap = rule_lap_count(lane);
  const auto next = __builtin_bit_cast(
      std::int32_t, static_cast<std::uint32_t>(cached_lap.value) + 1u);
  if (next >= lap)
    return;
  auto *pose = cell<Rule *>(model, 0x5ae).value;
  static const float limit = 100.0f;
  std::uint16_t status;
  __asm__ volatile("flds 0x3c(%1); fcomps %2; fnstsw %%ax"
                   : "=a"(status)
                   : "r"(pose), "m"(limit)
                   : "st", "memory");
  if ((status & 0x4100) == 0) {
    set_kind(lane_word(self, lane), 1);
    refresh_kind_bit(self, lane);
  }
}

std::uint32_t __thiscall damage_has_kind_00422980(Rule *self,
                                                  std::uint32_t lane) {
  return (lane_word(self, lane).value & 0xf) != 0;
}

void __thiscall configure_damage_rule_004229a0(Rule *self, std::int32_t mode,
                                               std::uint32_t option) {
  disable_00535380(self);
  if (static_cast<std::uint8_t>(option) == 0 && (mode == 6 || mode == 7))
    cell<std::uint8_t>(self, 0xc4).value = 1;
}

void __thiscall finish_pit_lane_0041d490(Rule *self, std::uint32_t lane) {
  cell<std::uint32_t>(self, 0x28b + 12 * lane).value = 0;
  cell<std::uint32_t>(self, 0x28f + 12 * lane).value = 0xbff00000;
  cell<std::uint32_t>(self, 0xf7 + 4 * lane).value = 0;
  cell<std::uint32_t>(self, 0x1b7 + 4 * lane).value = 0;
  cell<std::uint8_t>(self, 0x4c7 + lane).value = 0;
  cell<std::uint32_t>(self, 0x527 + 8 * lane).value = 0;
  cell<std::uint32_t>(self, 0x52b + 8 * lane).value = 0xbff00000;
  for (auto offset : {0x4f7u, 0x6a7u, 0x6d7u, 0x707u})
    cell<std::uint8_t>(self, offset + lane).value = 0;
}

void __thiscall initialize_pit_lane_0041d410(Rule *self, std::uint32_t lane) {
  methods(self)->clear_lane(self, lane);
  finish_pit_lane_0041d490(self, lane);
}

// 0041DE60 initializes both related receivers even if either is disabled.
void reset_related_rule(Rule *self) {
  clear_lane_kinds(self);
  initialize_rule_lanes(self);
}

void __thiscall reset_pit_rule_0041d510(Rule *self) {
  clear_lane_kinds(self);
  if (!cell<std::uint8_t>(self, 0xc4).value)
    return;
  reset_related_rule(rule_storage(0x00870100));
  reset_related_rule(rule_storage(0x00870bc8));
  cell<std::uint32_t>(self, 0x277).value = 0;
  cell<std::uint32_t>(self, 0x27b).value = 0x407f4000;
  cell<std::uint32_t>(self, 0x27f).value = 0;
  cell<std::uint32_t>(self, 0x283).value = 0x407f3400;
  initialize_rule_lanes(self);
}

void __thiscall update_pit_rule_0041d580(Rule *self) {
  if (cell<std::uint8_t>(self, 0xc4).value &&
      game_server_model_mode_00509b60(-1) >= 4)
    visit_active_rule_models(self);
}

std::uint32_t __thiscall pit_has_kind_004229d0(Rule *self, std::uint32_t lane) {
  return (lane_word(self, lane).value & 0xf) != 0;
}

std::uint32_t __thiscall paired_pit_has_kind_00422a10(Rule *, std::uint32_t) {
  return 0;
}

void __thiscall configure_pit_rule_004229f0(Rule *self, std::int32_t mode,
                                            std::uint32_t) {
  disable_00535380(self);
  if (mode >= 5 && mode <= 7)
    cell<std::uint8_t>(self, 0xc4).value = 1;
}

std::uint8_t __thiscall pit_supports_lane_0041dbf0(Rule *self,
                                                   std::uint32_t lane) {
  return !cell<std::uint8_t>(self, 0x6d7 + lane).value &&
         !cell<std::uint8_t>(self, 0x6a7 + lane).value;
}

std::uint8_t __thiscall pit_track_mode_0041dbd0(Rule *) {
  return track_session_rules_00415210()->mode_00417fc0() == 7;
}

std::uint8_t __thiscall paired_pit_track_mode_0041dd50(Rule *) {
  return track_session_rules_00415210()->mode_00417fc0() != 7;
}

const PitMethods *pit_methods(Rule *self) {
  return reinterpret_cast<const PitMethods *>(methods(self));
}

void __thiscall issue_pit_penalty_0041dc20(Rule *self, std::uint32_t lane) {
  if (game_server_model_mode_00509b60(-1) >= 5)
    return;
  auto *session =
      static_cast<SessionResetAccess *>(server_session_interface_00538ac0());
  if (!static_cast<std::uint8_t>(session->query_0053b6a0(lane)))
    return;
  const auto lap = rule_lap_count(lane);
  if (lap >= server_session_laps_00509a00())
    return;
  const bool eligible =
      pit_methods(self)->check_track_mode(self) &&
      !cell<std::uint8_t>(nr::physics::get_model_record_004f5970(
                              __builtin_bit_cast(std::int32_t, lane)),
                          0x59b)
           .value;
  const bool has_started =
      nr::physics::race_mode_005099b0() != 7 && rule_lap_count(lane) >= 0;
  if (!eligible && !has_started)
    return;
  if (nr::physics::race_mode_005099b0() != 7) {
    set_kind(lane_word(self, lane), 9);
    return;
  }
  const bool both = cell<std::uint8_t>(self, 0x6d7 + lane).value &&
                    cell<std::uint8_t>(self, 0x6a7 + lane).value;
  auto *flags =
      reinterpret_cast<Rule *>(startup_word(model_reset_interface_00bdb9d8));
  auto *table = cell<Rule *>(flags, 0).value;
  using UpdateWord =
      void(__thiscall *)(Rule *, void *, std::uint32_t, std::uint32_t);
  cell<UpdateWord>(table, 0xc)
      .value(flags, self + 4 + lane * 4, both ? 3 : 7, both ? 1 : 0);
  refresh_kind_bit(self, lane);
}

void __thiscall issue_paired_pit_penalty_0041dd70(Rule *self,
                                                  std::uint32_t lane) {
  if (!pit_methods(self)->check_track_mode(self))
    return;
  auto *model = nr::physics::get_model_record_004f5970(
      __builtin_bit_cast(std::int32_t, lane));
  if (cell<std::uint8_t>(model, 0x59b).value)
    return;
  set_kind(lane_word(self, lane), 2);
  auto *rules = get_track_model_rules_00413e20();
  auto *table = cell<Rule *>(rules, 0).value;
  cell<Lane>(table, 0x2c).value(rules, lane);
}

// Main 00536510: direction 1 wraps across the track origin.
bool pit_segment_contains(float distance, std::int32_t index) {
  auto *segment = reinterpret_cast<Rule *>(
      nr::physics::pit_lane_map_00bdbd98.segment_00536260(index));
  const auto direction = cell<std::uint8_t>(segment, 0xa).value;
  if (direction > 1)
    return false;
  const float start = cell<float>(segment, 0xb).value;
  if (binding_compare_float(distance, start) == X87Order::greater) {
    if (direction == 1)
      return true;
  } else if (direction == 0) {
    return false;
  }
  const float end = cell<float>(segment, 0xf).value;
  const auto order = binding_compare_float(distance, end);
  return order == X87Order::less || order == X87Order::equal;
}

// Main 005365C0 only overwrites the output index on success.
bool find_pit_segment(Rule *position, std::int32_t &index) {
  auto &map = nr::physics::pit_lane_map_00bdbd98;
  if (!position || map.count_00536160() <= 0)
    return false;
  const auto kind = cell<std::uint32_t>(position, 0x50).value;
  for (std::int32_t i = 0;;) {
    if ((kind == 2 || kind == 4) &&
        pit_segment_contains(cell<float>(position, 0x3c).value, i)) {
      constexpr float zero = 0.0f;
      auto *segment = reinterpret_cast<Rule *>(map.segment_00536260(i));
      const bool left = cell<std::uint8_t>(segment, 8).value != 0;
      if (binding_compare_float(cell<float>(position, 0x40).value, zero) ==
          (left ? X87Order::less : X87Order::greater)) {
        index = i;
        return true;
      }
    }
    if (++i >= map.count_00536160())
      return false;
  }
}

long double pit_timer_now(Rule *timer) {
  using ReadClock = long double(__thiscall *)(Rule *);
  return cell<ReadClock>(cell<Rule *>(timer, 0).value, 0).value(timer);
}

bool pit_timer_unset(Rule *timer) {
  return cell<std::uint32_t>(timer, 4).value == 0 &&
         cell<std::uint32_t>(timer, 8).value == 0xbff00000;
}

long double pit_timer_remaining(Rule *timer) {
  if (pit_timer_unset(timer))
    return -1.0L;
  if (binding_compare_double(pit_timer_now(timer), timer + 4) ==
      X87Order::greater)
    return 0.0L;
  return binding_subtract_from_double(pit_timer_now(timer), timer + 4);
}

// Main 0053D540 dispatch table at 0053D5B0.
long double race_stage_remaining(Rule *race) {
  switch (game_server_model_mode_00509b60(-1)) {
  case 1:
    return pit_timer_remaining(race + 0x25);
  case 2:
    return pit_timer_remaining(race + 0x3d);
  case 4:
    return pit_timer_remaining(race + 0x55);
  case 5:
    return pit_timer_remaining(race + 0x61);
  case 6:
    return pit_timer_remaining(race + 0x6d);
  default:
    return -1.0L;
  }
}
} // namespace

long double __cdecl
pit_model_time() __asm__("?model_time_00509a20@physics@nr@@YAXXZ");
long double __cdecl pit_random_normal(std::uint32_t) __asm__(
    "?random_normal_005f56e0@core@nr2003@@YAXI@Z");

// Main 0041D5E0: detect lane entry, then arm or report a speeding penalty.
void __thiscall update_pit_rule_lane_0041d5e0(Rule *self, std::uint32_t lane) {
  constexpr float zero = 0.0f, clear_threshold = 3.0f;
  constexpr double zero_time = 0.0, entry_delay = 1.0, start_delay = 0.5;
  const auto id = static_cast<std::int32_t>(lane);
  auto *model =
      reinterpret_cast<Rule *>(nr::physics::get_model_record_004f5970(id));
  auto *position = cell<Rule *>(model, 0x5ae).value;
  const float distance = cell<float>(position, 0x3c).value;
  auto &in_pit = cell<std::uint8_t>(self, 0x4c7 + lane).value;
  auto &pending = cell<std::uint8_t>(self, 0x4f7 + lane).value;
  auto &normal_reported = cell<std::uint8_t>(self, 0x6a7 + lane).value;
  auto &alternate_reported = cell<std::uint8_t>(self, 0x6d7 + lane).value;
  auto &alternate = cell<std::uint8_t>(self, 0x707 + lane).value;
  auto *entry_deadline = self + 0x527 + 8 * lane;
  auto *timer = self + 0x287 + 12 * lane;
  auto &map = nr::physics::pit_lane_map_00bdbd98;

  if (pending) {
    const float remaining = static_cast<float>(race_stage_remaining(
        static_cast<Rule *>(nr::physics::race_interface_00538ae0())));
    if (nr::physics::race_mode_005099b0() == 7 &&
        binding_compare_float(remaining, clear_threshold) == X87Order::less) {
      // 0041C910 reads this byte of the Main flag object directly.
      if (cell<std::uint8_t>(startup_flag_object_00871358, 0x9c + lane).value) {
        pending = 0;
        pit_methods(self)->issue_penalty(self, lane);
        return;
      }
    } else {
      if (!(cell<std::uint8_t>(self, 4 + 4 * lane).value & 0xf))
        pit_methods(self)->issue_penalty(self, lane);
      return;
    }
  }

  if (!in_pit) {
    std::int32_t i = 0;
    for (; i < map.count_00536160(); ++i)
      if (pit_segment_contains(distance, i))
        break;
    if (i == map.count_00536160()) {
      binding_store_double(entry_deadline, -1.0L);
      return;
    }
    if (binding_compare_double(binding_load_double(entry_deadline),
                               &zero_time) == X87Order::less) {
      binding_store_double(entry_deadline,
                           binding_add_double(pit_model_time(), &entry_delay));
      return;
    }
    if (binding_compare_double(pit_model_time(), entry_deadline) !=
        X87Order::greater)
      return;
    in_pit = 1;
    alternate = 0;
    alternate_reported = 0;
    normal_reported = 0;
  }

  std::int32_t segment = 0;
  for (; segment < map.count_00536160(); ++segment) {
    if (!pit_segment_contains(distance, segment))
      continue;
    auto *entry = reinterpret_cast<Rule *>(map.segment_00536260(segment));
    if (binding_compare_float(cell<float>(model, 0x1886).value, zero) ==
            X87Order::less &&
        cell<std::uint8_t>(entry, 8).value)
      break;
    if (binding_compare_float(cell<float>(model, 0x1886).value, zero) ==
            X87Order::greater &&
        !cell<std::uint8_t>(entry, 8).value)
      break;
  }
  if (segment >= map.count_00536160()) {
    in_pit = 0;
    binding_store_double(entry_deadline, -1.0L);
    alternate = 0;
    return;
  }

  if (game_server_model_mode_00509b60(-1) >= 5 &&
      !static_cast<std::uint8_t>(
          static_cast<SessionResetAccess *>(server_session_interface_00538ac0())
              ->query_0053b6a0(lane)))
    return;
  // Main 00536360(0) loads the first segment's speed limit at map+37h.
  auto *map_bytes = reinterpret_cast<Rule *>(&map);
  const float initial_limit = cell<float>(map_bytes, 0x37).value;
  const auto limit_sign = binding_compare_float(initial_limit, zero);
  if (limit_sign == X87Order::less || limit_sign == X87Order::equal)
    return;
  if (static_cast<SessionResultGate *>(nr::physics::model_interface_00be0e28)
          ->pit_ready_0053a660(id))
    alternate = 1;

  for (std::int32_t i = 0; i < map.count_00536160(); ++i) {
    auto &state = cell<std::uint32_t>(self, 0xf7 + 4 * lane + 0xc0 * i).value;
    // The predicate at 0041DBC0 always returns false, selecting state 2.
    if (!pit_segment_contains(distance, i))
      state = 0;
    else if (!state)
      state = 2;
  }
  const bool can_report = alternate ? !alternate_reported : !normal_reported;
  position = cell<Rule *>(model, 0x5ae).value;
  if (!find_pit_segment(position, segment) &&
      (cell<std::uint32_t>(rule_storage(0x00870100), 0xf7 + 4 * lane).value !=
           7 ||
       cell<std::uint32_t>(rule_storage(0x00870bc8), 0xf7 + 4 * lane).value !=
           7 ||
       !pit_segment_contains(cell<float>(position, 0x3c).value, segment)))
    return;

  constexpr float limit_bias = 1.01f, random_scale = 5.0f;
  constexpr double speed_scale = 2.237;
  const float limit_value = cell<float>(map_bytes, 0x37).value;
  const float limit =
      static_cast<float>(binding_add_float(limit_value, limit_bias));
  const auto rate = network::task_rate_005f7c50();
  const float velocity = cell<float>(model, 0x1862).value;
  const float speed =
      static_cast<float>(binding_multiply_float(rate, velocity) * speed_scale);
  if (cell<std::uint32_t>(self, 0xf7 + 4 * lane + 0xc0 * segment).value == 1 ||
      !can_report || binding_compare_float(speed, limit) != X87Order::greater) {
    binding_store_double(timer + 4, -1.0L);
    return;
  }
  auto *race = static_cast<Rule *>(nr::physics::race_interface_00538ae0());
  const double started = cell<double>(race, 0x45c + 8 * lane).value;
  if (binding_compare_double(pit_model_time() - started, &start_delay) !=
      X87Order::less) {
    binding_store_double(timer + 4, -1.0L);
    return;
  }
  if (pit_timer_unset(timer)) {
    const double duration = cell<double>(self, 0x277).value;
    binding_store_double(timer + 4,
                         binding_add_double(pit_timer_now(timer), &duration));
    return;
  }
  if (binding_compare_double(pit_timer_remaining(timer), self + 0x27f) !=
      X87Order::less)
    return;
  const auto elapsed =
      binding_subtract_from_double(pit_timer_remaining(timer), self + 0x277);
  const float score =
      static_cast<float>(elapsed * (static_cast<long double>(speed) - limit));
  const float sample = static_cast<float>(pit_random_normal(0));
  std::uint32_t bits;
  __builtin_memcpy(&bits, &sample, sizeof(bits));
  bits &= 0x7fffffffu;
  float magnitude;
  __builtin_memcpy(&magnitude, &bits, sizeof(magnitude));
  if (binding_compare_float(binding_multiply_float(magnitude, random_scale),
                            score) != X87Order::less)
    return;
  pending = 1;
  if (alternate)
    alternate_reported = 1;
  else
    normal_reported = 1;
}

namespace {

constexpr RuleMethods damage_methods_006ed190{reject_filter_00422840,
                                              notify_00422850,
                                              label_00422870,
                                              label_id_00535350,
                                              initialize_damage_lane_0041d200,
                                              finish_damage_lane_0041d220,
                                              reset_damage_rule_0041d240,
                                              disable_00535380,
                                              update_damage_rule_0041d270,
                                              update_damage_lane_0041d330,
                                              kind_eight_or_nine_0041c920,
                                              kind_nine_0041c940,
                                              damage_has_kind_00422980,
                                              configure_damage_rule_004229a0,
                                              clear_lane_00535310,
                                              supports_lane_00422860};

constexpr PitMethods pit_methods_006ed1d0{
    {reject_filter_00422840, notify_00422850, label_00422870, label_id_00535350,
     initialize_pit_lane_0041d410, finish_pit_lane_0041d490,
     reset_pit_rule_0041d510, disable_00535380, update_pit_rule_0041d580,
     update_pit_rule_lane_0041d5e0, kind_eight_or_nine_0041c920,
     kind_nine_0041c940, pit_has_kind_004229d0, configure_pit_rule_004229f0,
     clear_lane_00535310, pit_supports_lane_0041dbf0},
    issue_pit_penalty_0041dc20,
    pit_track_mode_0041dbd0};

constexpr PitMethods paired_pit_methods_006ed218{
    {reject_filter_00422840, notify_00422850, label_00422870, label_id_00535350,
     initialize_pit_lane_0041d410, finish_pit_lane_0041d490,
     reset_pit_rule_0041d510, disable_00535380, update_pit_rule_0041d580,
     update_pit_rule_lane_0041d5e0, kind_eight_or_nine_0041c920,
     kind_nine_0041c940, paired_pit_has_kind_00422a10,
     configure_pit_rule_004229f0, clear_lane_00535310,
     pit_supports_lane_0041dbf0},
    issue_paired_pit_penalty_0041dd70,
    paired_pit_track_mode_0041dd50};

void construct_rule(Rule *self, const RuleMethods &table,
                    std::uint32_t label_id) {
  std::uint16_t text[0x100];
  cell<const RuleMethods *>(self, 0).value = &table;
  menus::translate_layout_text_005f9730(rule_storage(0x00f72794), nullptr,
                                        label_id, text, 0x100);
  // 006C51DD copies 24 words, padding after the first zero.
  std::uint32_t i = 0;
  while (i < 24) {
    const auto word = text[i];
    cell<std::uint16_t>(self, 0xc5 + 2 * i++).value = word;
    if (!word)
      break;
  }
  for (; i + 1 < 24; i += 2)
    cell<std::uint32_t>(self, 0xc5 + 2 * i).value = 0;
  if (i < 24)
    cell<std::uint16_t>(self, 0xc5 + 2 * i).value = 0;
  cell<std::uint16_t>(self, 0xf5).value = 0;
}

void construct_pit_timers(Rule *self) {
  for (std::uint32_t lane = 0; lane < 48; ++lane)
    cell<const void *>(self, 0x287 + lane * 12).value =
        network::value_table_006eccf0;
}
} // namespace

void __cdecl initialize_damage_rule_0041b860() {
  construct_rule(rule_storage(0x0086f490), damage_methods_006ed190, 0x52ab);
}

void __cdecl initialize_pit_rule_0041b8c0() {
  auto *self = rule_storage(0x0086e390);
  construct_pit_timers(self);
  construct_rule(self, pit_methods_006ed1d0.base, 0x52ac);
}

void __cdecl initialize_paired_pit_rule_0041b930() {
  auto *self = rule_storage(0x0086c160);
  construct_pit_timers(self);
  construct_rule(self, pit_methods_006ed1d0.base, 0x52ac);
  construct_rule(self, paired_pit_methods_006ed218.base, 0x52ac);
}

void __cdecl begin_0041c0e0() {
  startup_word(model_reset_interface_00bdb9d8) =
      startup_address(startup_flag_object_00871358);
  reinterpret_cast<StartupFlagFields *>(startup_flag_object_00871358)
      ->bind_00534950(startup_address(startup_flag_table_00721b40));
}

void __cdecl end_0041c100() {
  auto *object = reinterpret_cast<StartupFlagFields *>(
      startup_word(model_reset_interface_00bdb9d8));
  object->clear_005349c0();
  startup_word(model_reset_interface_00bdb9d8) = 0;
}

std::uint32_t __thiscall StartupFlagFields::bind_00534950(std::uint32_t table) {
  auto *object = reinterpret_cast<std::uint8_t *>(this);
  if (!table) {
    startup_word(object + 4) = 0;
    startup_word(object + 8) = 0;
    return 0;
  }
  startup_word(object + 4) = table;
  for (std::uint32_t block = 0; block < 4; ++block)
    for (std::uint32_t i = 0; i < 12; ++i)
      startup_word(object + 0xC + block * 0x30 + i * 4) = 0;
  startup_word(object + 8) = 0;
  const auto reloaded = startup_word(object + 4);
  auto *entries = reinterpret_cast<volatile std::uint32_t *>(reloaded);
  if (entries[0]) {
    do {
      const auto count = startup_word(object + 8) + 1;
      startup_word(object + 8) = count;
      if (!entries[count])
        break;
    } while (true);
  }
  return reloaded;
}

std::uint32_t __thiscall StartupFlagFields::clear_005349c0() {
  auto *object = reinterpret_cast<std::uint8_t *>(this);
  startup_word(object + 8) = 0;
  startup_word(object + 4) = 0;
  return 0;
}
} // namespace nr2003::core
