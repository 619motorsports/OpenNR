#include "../platform/msvc_alias.h"
#include "../menus/layout_controls.h"
#include "../network/session_result_native_construction.h"
#include "../physics/model_damage_totals.h"
#include "../physics/model_wear.h"
#include "../physics/pit_lane_query.h"
#include "../physics/track_coordinates.h"
#include "game_server_session_step.h"
#include "game_server_session_transition.h"
#include "game_server_status_packets.h"
#include "game_server_track_controller.h"
#include "game_server_track_geometry.h"
#include "short_model_reset.h"
#include "x87_trig.h"

#include <cstddef>
#include <cstdint>

namespace nr::physics {

// Clang requires free functions for naked bodies. Bind them to the member
// symbols.
std::int32_t __thiscall pit_lane_count_00536160(PitLaneMap *) NR_MSVC_ALIAS(
    "?count_00536160@PitLaneMap@physics@nr@@QAEHXZ");
std::uint8_t __thiscall
contains_range_00536510(PitLaneMap *, float, std::int32_t) NR_MSVC_ALIAS(
    "?contains_range_00536510@PitLaneMap@physics@nr@@QAEEMH@Z");
std::uint8_t __thiscall find_directional_segment_005365c0(
    PitLaneMap *, const void *,
    std::int32_t *) NR_MSVC_ALIAS("?find_directional_segment_005365c0@PitLaneMap@"
                            "physics@nr@@QAEEPBXPAH@Z");

// Main [00536510, 00536579): raw wrapped index, and a separate argument-home
// load for each x87 comparison that is reached.
std::uint8_t __thiscall
contains_range_00536510(PitLaneMap *self, float value, std::int32_t index) {
  auto *const entry = reinterpret_cast<const std::uint8_t *>(self) +
                      static_cast<std::uint32_t>(index) * 0x394u;
  const auto mode = entry[0x16];
  const auto &start = *reinterpret_cast<const volatile float *>(entry + 0x17);
  const auto &end = *reinterpret_cast<const volatile float *>(entry + 0x1b);
  auto is_le_end = [&]() {
    const auto order = nr2003::core::binding_compare_float(
        nr2003::core::binding_load_float(value), end);
    return order == nr2003::core::X87Order::less ||
           order == nr2003::core::X87Order::equal;
  };
  if (mode == 0) {
    if (nr2003::core::binding_compare_float(
            nr2003::core::binding_load_float(value), start) !=
        nr2003::core::X87Order::greater) {
      return 0;
    }
    return is_le_end() ? 1 : 0;
  }
  if (mode == 1) {
    if (nr2003::core::binding_compare_float(
            nr2003::core::binding_load_float(value), start) ==
        nr2003::core::X87Order::greater) {
      return 1;
    }
    return is_le_end() ? 1 : 0;
  }
  return 0;
}

// Main [005365C0, 00536651): scan pit-lane segments matching pose kind, range,
// and lateral side.
std::uint8_t __thiscall
find_directional_segment_005365c0(PitLaneMap *self, const void *pose,
                                  std::int32_t *out_index) {
  if (!pose)
    return 0;
  if (pit_lane_count_00536160(self) <= 0)
    return 0;
  const auto *const pose_bytes = static_cast<const std::uint8_t *>(pose);
  const auto kind = *reinterpret_cast<const std::uint32_t *>(pose_bytes + 0x50);
  const auto *const self_bytes = reinterpret_cast<const std::uint8_t *>(self);
  std::int32_t index = 0;
  for (;;) {
    if (kind == 2 || kind == 4) {
      const auto pos = *reinterpret_cast<const float *>(pose_bytes + 0x3c);
      if (contains_range_00536510(self, pos, index)) {
        const auto &lateral =
            *reinterpret_cast<const volatile float *>(pose_bytes + 0x40);
        const auto order = nr2003::core::binding_compare_float(
            nr2003::core::binding_load_float(lateral), track_zero_006ea454);
        const auto side =
            self_bytes[0x14u + static_cast<std::uint32_t>(index) * 0x394u];
        const bool matches = side == 0 ? (order == nr2003::core::X87Order::greater)
                                       : (order == nr2003::core::X87Order::less);
        if (matches) {
          if (out_index)
            *out_index = index;
          return 1;
        }
      }
    }
    ++index;
    if (index >= pit_lane_count_00536160(self))
      return 0;
  }
}

} // namespace nr::physics

namespace nr2003::core {
using nr::physics::find_directional_segment_005365c0;
using nr::physics::pit_lane_map_00bdbd98;

// Main [0052E780, 0052E79E): a clear car+4 gate skips the live pose load.
std::uint8_t __thiscall
pit_exit_direction_allowed_0052e780(std::uint8_t *car) {
  if (*reinterpret_cast<const std::uint32_t *>(car + 4) == 0)
    return 1;
  const auto *const pose = *reinterpret_cast<const void *const *>(car + 0x5ae);
  return find_directional_segment_005365c0(&pit_lane_map_00bdbd98, pose,
                                           nullptr);
}

extern unsigned char main_zero_state_00761000[0x84f000];

long double __cdecl remaining_rules_track_wrap(
    std::uint32_t,
    std::uint32_t) NR_MSVC_ALIAS("?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z");
long double __cdecl
remaining_rules_model_time() NR_MSVC_ALIAS("?model_time_00509a20@physics@nr@@YAXXZ");
long double __cdecl
remaining_track_length() NR_MSVC_ALIAS("?track_length_00516e1a@physics@nr@@YAMXZ");
long double __cdecl
remaining_track_forward_wrap(std::uint32_t, std::uint32_t) NR_MSVC_ALIAS(
    "?track_pair_forward_wrap_00516daa@core@nr2003@@YAXII@Z");
long double __cdecl remaining_track_position_wrap(std::uint32_t) NR_MSVC_ALIAS(
    "?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");
struct StageTrackRules {
  std::uint32_t __thiscall restrict_lap_count_00415a30(std::uint32_t);
};
namespace {
using Byte = unsigned char;
using Word = std::uint32_t;
using Index = std::int32_t;
using Lane = void(__thiscall *)(Byte *, Word);
using Test = Byte(__thiscall *)(Byte *, Word);
using Action = void(__thiscall *)(Byte *);

struct RuleMethods {
  Test filter;
  Lane notify;
  Byte *(__thiscall *label)(Byte *);
  Word(__thiscall *label_id)(Byte *);
  Lane initialize_lane;
  Lane finish_lane;
  Action reset;
  Action disable;
  Action update;
  Lane update_lane;
  Test kind_eight_or_nine;
  Test kind_nine;
  Word(__thiscall *has_kind)(Byte *, Word);
  void(__thiscall *configure)(Byte *, Index, Word);
  Lane clear_lane;
  Test supports_lane;
};
NR_ASSERT_LAYOUT_32((sizeof(RuleMethods) == 0x40), "");
NR_ASSERT_LAYOUT_32((offsetof(RuleMethods, clear_lane) == 0x38), "");

#ifdef _WIN32
template <class T> struct __attribute__((packed)) Field {
#else
template <class T> struct  Field {
#endif
  T value;
};
template <class T> volatile Field<T> &cell(void *receiver, Word offset) {
  return *reinterpret_cast<volatile Field<T> *>(static_cast<Byte *>(receiver) +
                                                offset);
}

Byte *home(Word address) {
  return main_zero_state_00761000 + (address - 0x00761000u);
}
const RuleMethods *methods(Byte *self) {
  return cell<const RuleMethods *>(self, 0).value;
}
auto &lane_word(Byte *self, Word lane) {
  return cell<Word>(self, 4 + 4 * lane);
}

Byte __thiscall reject_00422840(Byte *, Word) { return 0; }
void __thiscall notify_00422850(Byte *, Word) {}
Byte *__thiscall label_00422870(Byte *self) { return self + 0xc5; }
Word __thiscall label_id_00535350(Byte *) { return 0; }
void __thiscall disable_00535380(Byte *self) {
  cell<Byte>(self, 0xc4).value = 0;
}
Byte __thiscall kind_eight_or_nine_0041c920(Byte *self, Word lane) {
  const auto kind = lane_word(self, lane).value & 0xf;
  return kind == 8 || kind == 9;
}
Byte __thiscall kind_nine_0041c940(Byte *self, Word lane) {
  return (cell<Byte>(self, 4 + 4 * lane).value & 0xf) == 9;
}
Byte __thiscall supports_00422860(Byte *, Word) { return 1; }

// 005351E0 with amount zero still performs both stores.
void set_lane_kind(Byte *self, Word lane, Word kind) {
  auto &word = lane_word(self, lane);
  const auto original = word.value;
  word.value = (original & ~0xfu) | kind;
  word.value = (original & 0xffff0000u) | kind;
}
void __thiscall clear_lane_00535310(Byte *self, Word lane) {
  set_lane_kind(self, lane, 0);
  auto &word = lane_word(self, lane);
  word.value = word.value & ~0x10000u;
}
void clear_lane_kinds(Byte *self) {
  for (Word lane = 0; lane < 48; ++lane) {
    auto &word = lane_word(self, lane);
    word.value = word.value & ~0xfu;
  }
}
void initialize_lanes(Byte *self) {
  for (Word lane = 0; lane < 48; ++lane)
    methods(self)->initialize_lane(self, lane);
}
void __thiscall finish_lane_00535370(Byte *, Word) {}

void construct_rule(Byte *self, const RuleMethods &table, Word label_id) {
  std::uint16_t text[0x100];
  cell<const RuleMethods *>(self, 0).value = &table;
  menus::translate_layout_text_005f9730(home(0x00f72794), nullptr, label_id,
                                        text, 0x100);
  Word i = 0;
  // 006C51DD copies up to 24 words and pads the remaining words.
  while (i < 24) {
    const auto word = text[i];
    cell<std::uint16_t>(self, 0xc5 + 2 * i++).value = word;
    if (!word)
      break;
  }
  for (; i + 1 < 24; i += 2)
    cell<Word>(self, 0xc5 + 2 * i).value = 0;
  if (i < 24)
    cell<std::uint16_t>(self, 0xc5 + 2 * i).value = 0;
  cell<std::uint16_t>(self, 0xf5).value = 0;
}

void update_active_lanes(Byte *self) {
  auto &head_slot = cell<Byte *>(server_active_model_head_00acca24, 0);
  auto *head = head_slot.value;
  auto *model = head;
  while (model) {
    if (cell<Byte>(model, 0x1233).value) {
      methods(self)->update_lane(self, cell<Word>(model, 0x122e).value);
      head = head_slot.value;
    }
    auto *link = cell<Byte *>(model, 4).value;
    model = link ? link - 4 : nullptr;
    if (model == head)
      break;
  }
}

X87Order compare_float_cell(long double left, void *receiver, Word offset) {
  const float right = cell<float>(receiver, offset).value;
  return binding_compare_float(left, right);
}

void set_penalty(Byte *self, Word lane, Word kind, Word amount) {
  auto &word = lane_word(self, lane);
  const auto with_kind = (word.value & ~0xfu) | kind;
  word.value = with_kind;
  word.value = __builtin_bit_cast(Index, amount) > 0xfff
                   ? with_kind | 0xfff0u
                   : (with_kind & 0xffff000fu) | ((amount & 0xfffu) << 4);
}
Word kind_bit(Byte *self, Word lane) {
  return (methods(self)->has_kind(self, lane) & 1u) << 17;
}
void publish_penalty(Byte *self, Word lane, Word kind, Word amount = 0) {
  set_penalty(self, lane, kind, amount);
  const auto bit = kind_bit(self, lane);
  auto &word = lane_word(self, lane);
  word.value = (word.value & ~0x20000u) | bit;
}

Byte *rollback_timer(Byte *self, Word lane) { return self + 0x1bf + 12 * lane; }
void clear_timer(Byte *timer) {
  cell<Word>(timer, 4).value = 0;
  cell<Word>(timer, 8).value = 0xbff00000u;
}
bool timer_unset(Byte *timer) {
  return cell<Word>(timer, 4).value == 0 &&
         cell<Word>(timer, 8).value == 0xbff00000u;
}
long double timer_now(Byte *timer) {
  using Clock = long double(__thiscall *)(Byte *);
  return cell<Clock>(cell<Byte *>(timer, 0).value, 0).value(timer);
}

void __thiscall finish_rollback_lane_00420d00(Byte *self, Word lane) {
  cell<Word>(self, 0xff + 4 * lane).value = 0xc3fa0000u;
  clear_timer(rollback_timer(self, lane));
}
void __thiscall initialize_rollback_lane_00420cc0(Byte *self, Word lane) {
  methods(self)->clear_lane(self, lane);
  finish_rollback_lane_00420d00(self, lane);
}
void __thiscall reset_rollback_rule_00420d40(Byte *self) {
  clear_lane_kinds(self);
  if (cell<Byte>(self, 0xc4).value) {
    initialize_lanes(self);
    cell<Word>(self, 0xf7).value = 0x42480000u;
    cell<Word>(self, 0xfb).value = 0x41200000u;
  }
}
void __thiscall update_rollback_rule_00420d80(Byte *self) {
  if (cell<Byte>(self, 0xc4).value)
    update_active_lanes(self);
}
void __thiscall update_rollback_lane_00420dd0(Byte *self, Word lane) {
  const auto offset = 0xff + 4 * lane;
  auto &baseline = cell<Word>(self, offset);
  auto *timer = rollback_timer(self, lane);
  auto &pose_slot =
      cell<Byte *>(nr::physics::model_records_00acca30[lane], 0x5ae);
  auto *rules = cell<Byte *>(model_reset_interface_00bdb9d8, 0).value;
  if (cell<Byte>(rules, 0x3cd + lane).value) {
    const auto distance = cell<Word>(pose_slot.value, 0x3c).value;
    cell<Word>(timer, 4).value = 0;
    baseline.value = distance;
    cell<Word>(timer, 8).value = 0xbff00000u;
  }
  if (cell<Byte>(self, 4 + 4 * lane).value & 0xf)
    return;
  auto *pose = pose_slot.value;
  constexpr double zero = 0.0;
  constexpr double no_baseline = -500.0;
  const auto baseline_unset = [&] {
    return binding_compare_double(cell<float>(self, offset).value,
                                  &no_baseline) == X87Order::equal;
  };
  if (binding_compare_double(cell<float>(pose, 0x44).value, &zero) ==
          X87Order::less &&
      baseline_unset())
    baseline.value = cell<Word>(pose, 0x3c).value;
  if (baseline_unset())
    return;
  if (binding_compare_double(remaining_rules_track_wrap(
                                 cell<Word>(pose, 0x3c).value, baseline.value),
                             &zero) == X87Order::less) {
    finish_rollback_lane_00420d00(self, lane);
    return;
  }
  pose = pose_slot.value;
  constexpr float backward = -2.0f;
  constexpr double forward =
      __builtin_bit_cast(double, std::uint64_t{0x4021e147ae147ae1ull});
  if (binding_compare_float(cell<float>(pose, 0x44).value, backward) ==
      X87Order::less) {
    if (timer_unset(timer)) {
      const double delay = cell<float>(self, 0xfb).value;
      binding_store_double(timer + 4,
                           binding_add_double(timer_now(timer), &delay));
    }
  } else if (!timer_unset(timer) &&
             binding_compare_double(cell<float>(pose, 0x44).value, &forward) ==
                 X87Order::greater) {
    clear_timer(timer);
  }
  const auto distance = cell<Word>(pose_slot.value, 0x3c).value;
  if (compare_float_cell(remaining_rules_track_wrap(distance, baseline.value),
                         self, 0xf7) != X87Order::greater ||
      timer_unset(timer))
    return;
  if (binding_compare_double(timer_now(timer), timer + 4) !=
          X87Order::greater &&
      binding_compare_double(
          binding_subtract_from_double(timer_now(timer), timer + 4), &zero) !=
          X87Order::equal)
    return;
  if (nr::physics::race_mode_005099b0() != 7) {
    publish_penalty(self, lane, 9);
    return;
  }
  if (game_server_model_mode_00509b60(-1) == 5 &&
      !static_cast<Byte>(
          static_cast<SessionResetAccess *>(server_session_interface_00538ac0())
              ->query_0053b6a0(lane))) {
    publish_penalty(self, lane, 4, cell<Word>(home(0x00bdb9dc), 0).value);
    return;
  }
  if (game_server_model_mode_00509b60(-1) != 6)
    publish_penalty(self, lane, 8);
}
Word __thiscall rollback_has_kind_00422c00(Byte *self, Word lane) {
  return (lane_word(self, lane).value & 0xf) == 5;
}
void __thiscall configure_rollback_rule_00422c20(Byte *self, Index mode, Word) {
  disable_00535380(self);
  if (mode >= 4 && mode <= 7)
    cell<Byte>(self, 0xc4).value = 1;
}

constexpr RuleMethods rollback_methods_006ed4c0{
    reject_00422840,
    notify_00422850,
    label_00422870,
    label_id_00535350,
    initialize_rollback_lane_00420cc0,
    finish_rollback_lane_00420d00,
    reset_rollback_rule_00420d40,
    disable_00535380,
    update_rollback_rule_00420d80,
    update_rollback_lane_00420dd0,
    kind_eight_or_nine_0041c920,
    kind_nine_0041c940,
    rollback_has_kind_00422c00,
    configure_rollback_rule_00422c20,
    clear_lane_00535310,
    supports_00422860,
};

void __thiscall finish_box_lane_00421680(Byte *self, Word lane) {
  cell<Word>(self, 0x11b + 4 * lane).value = 0;
  cell<Word>(self, 0x1db + 8 * lane).value = 0;
  cell<Word>(self, 0x1df + 8 * lane).value = 0;
}
void __thiscall initialize_box_lane_00421650(Byte *self, Word lane) {
  methods(self)->clear_lane(self, lane);
  finish_box_lane_00421680(self, lane);
}
void __thiscall reset_box_rule_00421950(Byte *self) {
  clear_lane_kinds(self);
  initialize_lanes(self);
}
void __thiscall update_box_rule_00421970(Byte *self) {
  if (cell<Index>(self, 0x117).value != 0 && cell<Byte>(self, 0xc4).value &&
      game_server_model_mode_00509b60(-1) == 4)
    update_active_lanes(self);
}
bool in_rule_box_004219e0(Byte *self, Word lane) {
  const auto count = cell<Index>(self, 0x117).value;
  auto *pose =
      cell<Byte *>(nr::physics::model_records_00acca30[lane], 0x5ae).value;
  for (Index i = 0; i < count; ++i) {
    const Word offset = 0xf7 + 16 * static_cast<Word>(i);
    if (compare_float_cell(cell<float>(pose, 0x3c).value, self, offset) ==
            X87Order::greater &&
        compare_float_cell(cell<float>(pose, 0x3c).value, self, offset + 4) ==
            X87Order::less &&
        compare_float_cell(cell<float>(pose, 0x40).value, self, offset + 8) ==
            X87Order::greater &&
        compare_float_cell(cell<float>(pose, 0x40).value, self, offset + 12) ==
            X87Order::less)
      return true;
  }
  return false;
}
void __thiscall update_box_lane_00421a60(Byte *self, Word lane) {
  const bool inside = in_rule_box_004219e0(self, lane);
  auto &state = cell<Word>(self, 0x11b + 4 * lane);
  auto *deadline = self + 0x1db + 8 * lane;
  const auto expired = [&] {
    return binding_compare_double(remaining_rules_model_time(), deadline) ==
           X87Order::greater;
  };
  const auto delay = [&](double seconds) {
    binding_store_double(
        deadline, binding_add_double(remaining_rules_model_time(), &seconds));
  };
  const auto clear_deadline = [&] {
    cell<Word>(deadline, 0).value = 0;
    cell<Word>(deadline, 4).value = 0xbff00000u;
  };
  switch (state.value) {
  case 0:
    if (inside) {
      state.value = 1;
      delay(0.5);
    }
    break;
  case 1:
    if (!inside)
      state.value = 0;
    else if (expired()) {
      state.value = 2;
      clear_deadline();
    }
    break;
  case 2:
    if (!inside) {
      state.value = 3;
      delay(1.0);
    } else {
      auto *pose =
          cell<Byte *>(nr::physics::model_records_00acca30[lane], 0x5ae).value;
      const long double x = cell<float>(pose, 0xc).value;
      const long double y = cell<float>(pose, 0x10).value;
      const long double z = cell<float>(pose, 0x14).value;
      constexpr double limit = 0.5, zero = 0.0;
      if (binding_compare_double(x * x + y * y + z * z, &limit) !=
          X87Order::less)
        clear_deadline();
      else if (binding_compare_double(binding_load_double(deadline), &zero) ==
               X87Order::less)
        delay(0.5);
      else if (expired())
        state.value = 4;
    }
    break;
  case 3:
    if (inside) {
      state.value = 2;
      clear_deadline();
    } else if (expired()) {
      state.value = 4;
      if (nr::physics::race_mode_005099b0() == 4) {
        static_cast<ServerStepInterface *>(server_session_interface_00538ac0())
            ->mark_model_0053b550(lane);
      } else if (nr::physics::race_mode_005099b0() == 5 ||
                 nr::physics::race_mode_005099b0() == 6) {
        publish_penalty(self, lane, 9);
      } else if (nr::physics::race_mode_005099b0() == 7) {
        using Issue = void(__thiscall *)(void *, void *, Word, Word);
        auto *rules = cell<Byte *>(model_reset_interface_00bdb9d8, 0).value;
        auto &word = lane_word(self, lane);
        cell<Issue>(cell<Byte *>(rules, 0).value, 0xc)
            .value(rules, self + 4 + 4 * lane, 3, 1);
        const auto has_kind = methods(self)->has_kind(self, lane);
        word.value = (word.value & ~0x20000u) | ((has_kind & 1u) << 17);
      }
    }
    break;
  case 4:
    if (!inside) {
      state.value = 5;
      delay(20.0);
    }
    break;
  case 5:
    if (inside)
      state.value = 4;
    else if (expired())
      state.value = 0;
    break;
  }
}
Word __thiscall box_has_kind_00422c70(Byte *self, Word lane) {
  return (lane_word(self, lane).value & 0xf) == 3;
}
void __thiscall configure_box_rule_00422c90(Byte *self, Index mode, Word) {
  disable_00535380(self);
  if (mode >= 4 && mode <= 7)
    cell<Byte>(self, 0xc4).value = 1;
}
constexpr RuleMethods box_methods_006ed540{
    reject_00422840,
    notify_00422850,
    label_00422870,
    label_id_00535350,
    initialize_box_lane_00421650,
    finish_box_lane_00421680,
    reset_box_rule_00421950,
    disable_00535380,
    update_box_rule_00421970,
    update_box_lane_00421a60,
    kind_eight_or_nine_0041c920,
    kind_nine_0041c940,
    box_has_kind_00422c70,
    configure_box_rule_00422c90,
    clear_lane_00535310,
    supports_00422860,
};

// 0041BD20: this rule has one timer after the label, shared by every lane.
void __thiscall initialize_shared_timer_lane_004202b0(Byte *self, Word lane) {
  methods(self)->clear_lane(self, lane);
  cell<Word>(self, 0xfb).value = 0;
  cell<Word>(self, 0xff).value = 0xbff00000u;
}
void __thiscall reset_shared_timer_rule_004202f0(Byte *self) {
  clear_lane_kinds(self);
  cell<Word>(self, 0xff).value = 0xbff00000u;
  cell<Word>(self, 0xfb).value = 0;
  initialize_lanes(self);
}
void __thiscall update_shared_timer_rule_00420320(Byte *) {}
void __thiscall update_shared_timer_lane_00535390(Byte *, Word) {}
Word __thiscall shared_timer_has_kind_00422b40(Byte *self, Word lane) {
  return (lane_word(self, lane).value & 0xf) != 0;
}
void __thiscall configure_shared_timer_rule_00422b60(Byte *self, Index mode,
                                                     Word option) {
  disable_00535380(self);
  if (static_cast<Byte>(option) == 0 && mode == 7)
    cell<Byte>(self, 0xc4).value = 1;
}

constexpr RuleMethods shared_timer_methods_006ed400{
    reject_00422840,
    notify_00422850,
    label_00422870,
    label_id_00535350,
    initialize_shared_timer_lane_004202b0,
    finish_lane_00535370,
    reset_shared_timer_rule_004202f0,
    disable_00535380,
    update_shared_timer_rule_00420320,
    update_shared_timer_lane_00535390,
    kind_eight_or_nine_0041c920,
    kind_nine_0041c940,
    shared_timer_has_kind_00422b40,
    configure_shared_timer_rule_00422b60,
    clear_lane_00535310,
    supports_00422860,
};

// 0041BFA0: no catalog call; the constructor writes only the vptr and
// terminator.
Byte __thiscall filter_pit_exit_00421e30(Byte *self, Word lane) {
  return cell<Word>(self, 0xfb + 4 * lane).value == 3;
}
void __thiscall notify_pit_exit_00421e50(Byte *self, Word lane) {
  cell<Word>(self, 0xfb + 4 * lane).value = 0;
  methods(self)->clear_lane(self, lane);
}
void __thiscall initialize_pit_exit_lane_00421d00(Byte *self, Word lane) {
  methods(self)->clear_lane(self, lane);
  cell<Word>(self, 0xfb + 4 * lane).value = 0;
}
void __thiscall reset_pit_exit_rule_00421da0(Byte *self) {
  clear_lane_kinds(self);
  initialize_lanes(self);
}
void __thiscall update_pit_exit_rule_00421dc0(Byte *self) {
  if (cell<Index>(self, 0xf7).value == -1 || !cell<Byte>(self, 0xc4).value ||
      game_server_model_mode_00509b60(-1) != 4)
    return;
  update_active_lanes(self);
}
void __thiscall update_pit_exit_lane_00421e70(Byte *self, Word lane) {
  auto *model =
      nr::physics::get_model_record_004f5970(__builtin_bit_cast(Index, lane));
  auto &map = nr::physics::pit_lane_map_00bdbd98;
  const auto target = cell<Index>(self, 0xf7).value;
  Index remainder = 0;
  Index actual;
  const bool in_target = map.select_00536180(cell<Index>(model, 0x1397).value,
                                             &remainder) == target &&
                         map.find_directional_segment_005365c0(
                             cell<Byte *>(model, 0x5ae).value, &actual) &&
                         actual == target;
  auto &state = cell<Word>(self, 0xfb + 4 * lane);
  switch (state.value) {
  case 0:
    if (in_target) {
      state.value = 1;
      publish_penalty(self, lane, 6);
    }
    break;
  case 1:
    if (!in_target)
      state.value = 3;
    else {
      const auto entry = cell<Index>(model, 0x1397).value;
      if (static_cast<Byte>(
              map.slow_entry_00536960(cell<Byte *>(model, 0x5ae).value, entry)))
        state.value = 2;
    }
    break;
  case 2:
    if (!in_target)
      notify_pit_exit_00421e50(self, lane);
    break;
  }
}
Word __thiscall pit_exit_has_kind_00422cb0(Byte *, Word) { return 0; }
void __thiscall configure_pit_exit_rule_00422cc0(Byte *self, Index mode, Word) {
  disable_00535380(self);
  if (mode == 6 || mode == 7)
    cell<Byte>(self, 0xc4).value = 1;
}

constexpr RuleMethods pit_exit_methods_006ed580{
    filter_pit_exit_00421e30,
    notify_pit_exit_00421e50,
    label_00422870,
    label_id_00535350,
    initialize_pit_exit_lane_00421d00,
    finish_lane_00535370,
    reset_pit_exit_rule_00421da0,
    disable_00535380,
    update_pit_exit_rule_00421dc0,
    update_pit_exit_lane_00421e70,
    kind_eight_or_nine_0041c920,
    kind_nine_0041c940,
    pit_exit_has_kind_00422cb0,
    configure_pit_exit_rule_00422cc0,
    clear_lane_00535310,
    supports_00422860,
};

Byte *pair_timer(Byte *self, Word lane) { return self + 0xf7 + 12 * lane; }
void __thiscall finish_pair_lane_0041ff80(Byte *self, Word lane) {
  clear_timer(pair_timer(self, lane));
}
void __thiscall initialize_pair_lane_0041ff50(Byte *self, Word lane) {
  methods(self)->clear_lane(self, lane);
  finish_pair_lane_0041ff80(self, lane);
}
void __thiscall reset_pair_rule_0041ffb0(Byte *self) {
  clear_lane_kinds(self);
  initialize_lanes(self);
}
void __thiscall update_pair_rule_0041ffd0(Byte *self) {
  if (!cell<Byte>(self, 0xc4).value || nr::physics::race_mode_005099b0() != 7 ||
      track_session_rules_00415210()->mode_00417fc0() != 7)
    return;
  Index bank = 0;
  auto *rules = get_track_model_rules_00413e20();
  while (bank < cell<Index>(rules, 0x3f4).value) {
    for (Word offset = 0xc + 4 * static_cast<Word>(bank);; offset += 8) {
      rules = get_track_model_rules_00413e20();
      if (bank >= cell<Index>(rules, 0x3f4).value ||
          cell<Word>(rules, offset).value == UINT32_MAX)
        break;
      rules = get_track_model_rules_00413e20();
      const auto lane = bank < cell<Index>(rules, 0x3f4).value
                            ? cell<Word>(rules, offset).value
                            : UINT32_MAX;
      methods(self)->update_lane(self, lane);
    }
    ++bank;
    rules = get_track_model_rules_00413e20();
  }
}
Byte *pair_rule_pose(Index lane) {
  return nr::physics::get_model_record_004f5970(lane)
             ? cell<Byte *>(nr::physics::get_model_record_004f5970(lane), 0x5ae)
                   .value
             : nullptr;
}
void __thiscall update_pair_lane_00420080(Byte *self, Word lane) {
  if (!cell<Byte>(self, 0xc4).value)
    return;
  using GetPair = Index(__thiscall *)(Byte *, Word);
  auto *rules = get_track_model_rules_00413e20();
  const auto paired =
      cell<GetPair>(cell<Byte *>(rules, 0).value, 0x20).value(rules, lane);
  const auto mode =
      cell<Word>(nr::physics::race_configuration_00544bf0(), 0x4c).value;
  const long double sign = (mode & 0xf000u) == 0x1000u ? 1 : -1;
  if (paired == -1)
    return;
  auto *pose = pair_rule_pose(__builtin_bit_cast(Index, lane));
  auto *other = pair_rule_pose(paired);
  auto *session = reinterpret_cast<Byte *>(track_session_rules_00415210());
  double reference;
  binding_store_double(&reference,
                       binding_load_double(session + 0x45c + 8 * lane));
  constexpr double grace = 1.0, delay = 0.5, zero = 0.0;
  constexpr float minimum = 100.0f;
  constexpr float maximum_gap = __builtin_bit_cast(float, Word{0x4120cec4u});
  const auto now = remaining_rules_model_time();
  auto *timer = pair_timer(self, lane);
  if (!(binding_add_double(binding_load_double(&reference), &grace) > now) ||
      !pose || !other ||
      binding_compare_float(cell<float>(other, 0x3c).value, minimum) !=
          X87Order::greater ||
      compare_float_cell(cell<float>(pose, 0x3c).value, other, 0x3c) !=
          X87Order::greater ||
      compare_float_cell(
          binding_add_float(cell<float>(other, 0x3c).value, maximum_gap), pose,
          0x3c) != X87Order::greater ||
      compare_float_cell(cell<float>(pose, 0x44).value, other, 0x44) !=
          X87Order::greater ||
      !(sign * cell<float>(other, 0x40).value <
        sign * cell<float>(pose, 0x40).value)) {
    clear_timer(timer);
    return;
  }
  if (!timer_unset(timer) &&
      (binding_compare_double(timer_now(timer), timer + 4) ==
           X87Order::greater ||
       binding_compare_double(
           binding_subtract_from_double(timer_now(timer), timer + 4), &zero) ==
           X87Order::equal)) {
    set_penalty(self, lane, 3, 1);
    const auto bit = kind_bit(self, lane);
    auto &word = lane_word(self, lane);
    const auto with_bit = (word.value & ~0x20000u) | bit;
    clear_timer(timer);
    word.value = with_bit;
    return;
  }
  if (timer_unset(timer))
    binding_store_double(timer + 4,
                         binding_add_double(timer_now(timer), &delay));
}
Word __thiscall pair_has_kind_00422b00(Byte *self, Word lane) {
  return (lane_word(self, lane).value & 0xf) != 0;
}
void __thiscall configure_pair_rule_00422b20(Byte *self, Index mode,
                                             Word option) {
  disable_00535380(self);
  if (static_cast<Byte>(option) == 0 && mode == 7)
    cell<Byte>(self, 0xc4).value = 1;
}
constexpr RuleMethods pair_methods_006ed3c0{
    reject_00422840,
    notify_00422850,
    label_00422870,
    label_id_00535350,
    initialize_pair_lane_0041ff50,
    finish_pair_lane_0041ff80,
    reset_pair_rule_0041ffb0,
    disable_00535380,
    update_pair_rule_0041ffd0,
    update_pair_lane_00420080,
    kind_eight_or_nine_0041c920,
    kind_nine_0041c940,
    pair_has_kind_00422b00,
    configure_pair_rule_00422b20,
    clear_lane_00535310,
    supports_00422860,
};

auto &pit_visit_mask(Byte *self, Word lane) {
  return cell<Word>(self, 0xf8 + 4 * (lane / 32));
}
void clear_pit_visit_masks(Byte *self) {
  cell<Word>(self, 0xf8).value = 0;
  cell<Word>(self, 0xfc).value = 0;
}
void __thiscall initialize_visit_lane_0041fca0(Byte *self, Word lane) {
  methods(self)->clear_lane(self, lane);
  cell<Byte>(self, 0x100 + lane).value = 0;
}
void __thiscall reset_visit_rule_0041fbe0(Byte *self) {
  clear_lane_kinds(self);
  clear_pit_visit_masks(self);
  initialize_lanes(self);
}
void capture_pit_visit_masks(Byte *self) {
  clear_pit_visit_masks(self);
  for (Word lane = 0; lane < 48; ++lane) {
    auto *record = nr::physics::model_records_00acca30[lane];
    if (!cell<Word>(record, 0xd).value || !cell<Byte>(record, 0x123c).value)
      continue;
    if (!pit_lane_map_00bdbd98.find_directional_segment_005365c0(
            cell<Byte *>(record, 0x5ae).value, nullptr))
      continue;
    auto &mask = pit_visit_mask(self, lane);
    mask.value = mask.value | (1u << (lane % 32));
  }
}
void __thiscall update_visit_rule_0041fc10(Byte *self) {
  auto &captured = cell<Byte>(self, 0xf7);
  if (track_session_rules_00415210()->mode_00417fc0() == 7 ||
      game_server_model_mode_00509b60(-1) != 4) {
    captured.value = 0;
    return;
  }
  if (!captured.value) {
    capture_pit_visit_masks(self);
    captured.value = 1;
  }
  update_active_lanes(self);
}
void __thiscall update_visit_lane_0041fd50(Byte *self, Word lane) {
  auto *model =
      nr::physics::get_model_record_004f5970(__builtin_bit_cast(Index, lane));
  if (cell<Byte>(model, 0x59b).value ||
      cell<Byte>(track_session_rules_00415210(), 0x3ef0 + lane).value)
    return;
  auto &inside = cell<Byte>(self, 0x100 + lane);
  auto &mask = pit_visit_mask(self, lane);
  const Word bit = 1u << (lane % 32);
  auto *record = nr::physics::model_records_00acca30[lane];
  auto *pose = cell<Byte *>(record, 0x5ae).value;
  const bool in_pit =
      pit_lane_map_00bdbd98.find_directional_segment_005365c0(pose, nullptr);
  auto *deadline = self + 0x130 + 8 * lane;
  if (inside.value) {
    if (!in_pit ||
        cell<Byte>(cell<Byte *>(model_reset_interface_00bdb9d8, 0).value,
                   0x3cd + lane)
            .value) {
      inside.value = 0;
      return;
    }
    if (binding_compare_double(remaining_rules_model_time(), deadline) !=
            X87Order::greater ||
        !static_cast<Byte>(
            nr::physics::pit_lane_map_00bdbd98.slow_entry_00536960(
                pose, cell<Index>(record, 0x1397).value)))
      return;
    publish_penalty(self, lane, 2);
    using Notify = void(__thiscall *)(Byte *, Word);
    auto *rules = get_track_model_rules_00413e20();
    cell<Notify>(cell<Byte *>(rules, 0).value, 0x2c).value(rules, lane);
    mask.value = mask.value | bit;
    inside.value = 0;
  } else if (!in_pit) {
    mask.value = mask.value & ~bit;
  } else if (!(mask.value & bit) &&
             !static_cast<Byte>(reinterpret_cast<StageTrackRules *>(
                                    track_session_rules_00415210())
                                    ->restrict_lap_count_00415a30(lane))) {
    inside.value = 1;
    constexpr double delay = 2.0;
    binding_store_double(
        deadline, binding_add_double(remaining_rules_model_time(), &delay));
  }
}
Word __thiscall no_rule_kind(Byte *, Word) { return 0; }
constexpr RuleMethods pit_visit_methods_006ed380{
    reject_00422840,
    notify_00422850,
    label_00422870,
    label_id_00535350,
    initialize_visit_lane_0041fca0,
    finish_lane_00535370,
    reset_visit_rule_0041fbe0,
    disable_00535380,
    update_visit_rule_0041fc10,
    update_visit_lane_0041fd50,
    kind_eight_or_nine_0041c920,
    kind_nine_0041c940,
    no_rule_kind,
    configure_pair_rule_00422b20,
    clear_lane_00535310,
    supports_00422860,
};

void __thiscall initialize_pit_clock_lane_00421080(Byte *self, Word lane) {
  methods(self)->clear_lane(self, lane);
  cell<Word>(self, 0xf7 + 4 * lane).value = 0;
}
void __thiscall finish_pit_clock_lane_004210a0(Byte *self, Word lane) {
  methods(self)->initialize_lane(self, lane);
}
void clear_pit_clock(Byte *clock) {
  cell<Word>(clock, 0).value = 0;
  cell<Word>(clock, 4).value = 0xbff00000;
}
void __thiscall reset_pit_clock_rule_004210b0(Byte *self) {
  clear_lane_kinds(self);
  auto &map = nr::physics::pit_lane_map_00bdbd98;
  for (Index i = 0; i < map.count_00536160(); ++i) {
    clear_pit_clock(self + 0x3f7 + 8 * static_cast<Word>(i));
    clear_pit_clock(self + 0x407 + 8 * static_cast<Word>(i));
  }
  initialize_lanes(self);
}
void __thiscall update_pit_clock_rule_00421110(Byte *self) {
  if (!cell<Byte>(self, 0xc4).value || game_server_model_mode_00509b60(-1) != 4)
    return;
  constexpr double threshold = 0.10000000149011612, zero = 0.0;
  auto &map = nr::physics::pit_lane_map_00bdbd98;
  for (Index i = 0; i < map.count_00536160(); ++i) {
    auto *timer = static_cast<Byte *>(nr::physics::race_interface_00be0e34) +
                  0x85 + 12 * i;
    long double remaining = -1;
    if (!timer_unset(timer)) {
      if (binding_compare_double(timer_now(timer), timer + 4) ==
          X87Order::greater)
        remaining = 0;
      else
        remaining = binding_subtract_from_double(timer_now(timer), timer + 4);
    }
    binding_store_double(self + 0x3f7 + 8 * i, remaining);
    auto *clock = self + 0x407 + 8 * i;
    const auto comparison = binding_compare_double(remaining, &threshold);
    if (comparison == X87Order::greater || comparison == X87Order::unordered ||
        remaining == -1)
      clear_pit_clock(clock);
    else if (binding_compare_double(binding_load_double(clock), &zero) ==
             X87Order::less)
      binding_store_double(clock, remaining_rules_model_time());
  }
  update_active_lanes(self);
}
void __thiscall update_pit_clock_lane_00421260(Byte *self, Word lane) {
  auto &state = cell<Word>(self, 0xf7 + 4 * lane);
  auto &entry = cell<Word>(self, 0x1b7 + 4 * lane);
  auto &active = cell<Byte>(self, 0x417 + lane);
  auto *deadline = self + 0x277 + 8 * lane;
  constexpr double zero = 0, grace = 1, delay = 3;
  const auto ready = [&] {
    const auto order = binding_compare_double(
        binding_load_double(self + 0x407 + 8 * entry.value), &zero);
    return (static_cast<unsigned>(order) & 0x100u) == 0;
  };
  const auto expired = [&] {
    return binding_compare_double(remaining_rules_model_time(), deadline) ==
           X87Order::greater;
  };
  const auto pose = [&] {
    return cell<Byte *>(nr::physics::model_records_00acca30[lane], 0x5ae).value;
  };
  auto &map = pit_lane_map_00bdbd98;
  Index segment = -1;
  switch (state.value) {
  case 0:
    if (map.find_directional_segment_005365c0(pose(), &segment)) {
      state.value = 1;
      const auto now = remaining_rules_model_time();
      entry.value = static_cast<Word>(segment);
      binding_store_double(deadline, binding_add_double(now, &grace));
      active.value = ready();
    }
    break;
  case 1:
    if (expired())
      state.value = 2;
    else if (!map.find_directional_segment_005365c0(pose(), &segment))
      state.value = 0;
    break;
  case 2:
    if (!active.value && ready()) {
      active.value = 1;
      auto *position = pose();
      constexpr double projection = 1.5;
      double distance;
      binding_store_double(
          &distance, binding_add_float(static_cast<long double>(
                                           cell<float>(position, 0x44).value) *
                                           projection,
                                       cell<float>(position, 0x3c).value));
      auto *range =
          map.segment_00536260(__builtin_bit_cast(Index, entry.value));
      if (const auto order =
              binding_compare_double(cell<float>(range, 0xf).value, &distance);
          order == X87Order::less || order == X87Order::equal) {
        const auto now = remaining_rules_model_time();
        state.value = 3;
        binding_store_double(deadline, binding_add_double(now, &delay));
      }
    } else if (!map.find_directional_segment_005365c0(pose(), &segment)) {
      if (!ready())
        state.value = 0;
      else {
        state.value = 4;
        binding_store_double(
            deadline, binding_add_double(remaining_rules_model_time(), &delay));
      }
    }
    break;
  case 3:
    if (!expired())
      break;
    if (!map.find_directional_segment_005365c0(pose(), &segment))
      state.value = 0;
    else {
      active.value = ready();
      state.value = 2;
    }
    break;
  case 4:
    if (expired()) {
      if (!map.find_directional_segment_005365c0(pose(), &segment) && ready() &&
          !cell<Byte>(nr::physics::get_model_record_004f5970(
                          __builtin_bit_cast(Index, lane)),
                      0x59b)
               .value) {
        publish_penalty(self, lane, 2);
        using Notify = void(__thiscall *)(Byte *, Word);
        auto *rules = get_track_model_rules_00413e20();
        cell<Notify>(cell<Byte *>(rules, 0).value, 0x2c).value(rules, lane);
        state.value = 0;
      }
      state.value = 0;
    } else if (map.find_directional_segment_005365c0(pose(), &segment)) {
      active.value = ready();
      state.value = 2;
    }
    break;
  }
}
constexpr RuleMethods pit_clock_methods_006ed500{
    reject_00422840,
    notify_00422850,
    label_00422870,
    label_id_00535350,
    initialize_pit_clock_lane_00421080,
    finish_pit_clock_lane_004210a0,
    reset_pit_clock_rule_004210b0,
    disable_00535380,
    update_pit_clock_rule_00421110,
    update_pit_clock_lane_00421260,
    kind_eight_or_nine_0041c920,
    kind_nine_0041c940,
    no_rule_kind,
    configure_pair_rule_00422b20,
    clear_lane_00535310,
    supports_00422860,
};

void __thiscall initialize_aggregate_lane_00421fb0(Byte *self, Word lane) {
  methods(self)->clear_lane(self, lane);
  cell<Index>(self, 0xf7 + 4 * lane).value = -1;
}
void __thiscall reset_aggregate_rule_00421fe0(Byte *self) {
  clear_lane_kinds(self);
  if (cell<Byte>(self, 0xc4).value)
    initialize_lanes(self);
}
void __thiscall update_aggregate_rule_00422010(Byte *self) {
  if (cell<Byte>(self, 0xc4).value)
    update_active_lanes(self);
}
Index aggregate_lap_count(Word lane) {
  auto *model = static_cast<Byte *>(nr::physics::model_interface_00538ab0());
  using Records = nr::physics::ModelLapRecords *(__thiscall *)(Byte *);
  return cell<Records>(cell<Byte *>(model, 0).value, 0x30)
      .value(model)
      ->lap_count_005443c0(__builtin_bit_cast(Index, lane));
}
constexpr Word aggregate_member_homes[]{
    0x0086d188, 0x0086e390, 0x00870100, 0x0086da68, 0x0086d7b8,
    0x0086f688, 0x0086e190, 0x0086c898, 0x00870890, 0x0086ee28,
    0x0086d370, 0x0086eac8, 0x0086e298,
};
bool excludes_pit_pose(Word lane) {
  auto *pose =
      cell<Byte *>(nr::physics::model_records_00acca30[lane], 0x5ae).value;
  if (!pose)
    return false;
  const auto kind = cell<Word>(pose, 0x50).value;
  return kind == 2 || kind == 4;
}
void __thiscall update_aggregate_lane_00422060(Byte *self, Word lane) {
  if (lane_word(self, lane).value & 0xf)
    return;
  Byte flag;
  auto *race =
      static_cast<ServerRaceFlags *>(nr::physics::race_interface_00538ae0());
  if (!(*race->read_flag_0053d5f0(&flag, __builtin_bit_cast(Index, lane)) &
        1)) {
    for (Word offset = 0xf7; offset <= 0x337; offset += 0xc0)
      cell<Index>(self, offset + 4 * lane).value = -1;
    return;
  }
  if (game_server_model_mode_00509b60(-1) >= 5)
    return;
  constexpr Word extra_homes[]{0x0086cfc8, 0x0086f490, 0x0086bfa8};
  for (Word i = 0; i < 3; ++i) {
    auto &lap = cell<Index>(self, 0x1b7 + 0xc0 * i + 4 * lane);
    if (!(lane_word(home(extra_homes[i]), lane).value & 0xf))
      lap.value = -1;
    else if (lap.value == -1)
      lap.value = aggregate_lap_count(lane) + 4;
  }
  bool member_has_kind = false;
  for (auto address : aggregate_member_homes) {
    auto *member = home(address);
    if (methods(member)->has_kind(member, lane) & 0xff) {
      member_has_kind = true;
      break;
    }
  }
  auto &lap = cell<Index>(self, 0xf7 + 4 * lane);
  if (!member_has_kind)
    lap.value = -1;
  else if (lap.value == -1) {
    const auto base =
        track_session_rules_00415210()->mode_00417fc0() == 7
            ? aggregate_lap_count(lane)
            : cell<Index>(track_session_rules_00415210(), 0x9d0).value;
    lap.value = base + 4;
  }
  const auto target = lap.value;
  if (target != -1 && target <= aggregate_lap_count(lane) &&
      track_session_rules_00415210()->mode_00417fc0() == 7) {
    if (cell<Index>(track_session_rules_00415210(), 0x9cc).value > 0 &&
        cell<Index>(track_session_rules_00415210(), 0x9d0).value >=
            target - 4) {
      const auto completed =
          cell<Index>(track_session_rules_00415210(), 0x9d0).value;
      const auto elapsed = completed + 4 - lap.value;
      lap.value = aggregate_lap_count(lane) + 5 - elapsed;
    } else if (!excludes_pit_pose(lane))
      publish_penalty(self, lane, 8);
  }
  if (excludes_pit_pose(lane))
    return;
  for (Word offset = 0x1b7; offset <= 0x337; offset += 0xc0) {
    const auto limit = cell<Index>(self, offset + 4 * lane).value;
    if (limit != -1 && limit <= aggregate_lap_count(lane))
      publish_penalty(self, lane, 8);
  }
}
void __thiscall configure_aggregate_rule_00422cf0(Byte *self, Index mode,
                                                  Word) {
  disable_00535380(self);
  if (mode == 4 || (mode > 5 && mode <= 7))
    cell<Byte>(self, 0xc4).value = 1;
}
constexpr RuleMethods aggregate_methods_006ed5c0{
    reject_00422840,
    notify_00422850,
    label_00422870,
    label_id_00535350,
    initialize_aggregate_lane_00421fb0,
    finish_lane_00535370,
    reset_aggregate_rule_00421fe0,
    disable_00535380,
    update_aggregate_rule_00422010,
    update_aggregate_lane_00422060,
    kind_eight_or_nine_0041c920,
    kind_nine_0041c940,
    no_rule_kind,
    configure_aggregate_rule_00422cf0,
    clear_lane_00535310,
    supports_00422860,
};

template <class T> void write_cut_field(Byte *self, Word offset, T value) {
  cell<T>(self, offset).value = value;
}
struct CutMethods {
  RuleMethods base;
  Byte(__thiscall *session_gate)(Byte *);
  Lane issue;
};
NR_ASSERT_LAYOUT_32((sizeof(CutMethods) == 0x48), "");
const CutMethods *track_cut_methods(Byte *self) {
  return cell<const CutMethods *>(self, 0).value;
}
void reset_track_cut_sample(Byte *sample) {
  write_cut_field(sample, 0x40d, std::uint8_t{1});
  write_cut_field(sample, 0x40b, std::uint8_t{0});
  write_cut_field(sample, 0x40c, std::uint8_t{0});
}

void __thiscall initialize_track_cut_lane(Byte *self, std::uint32_t lane) {
  methods(self)->clear_lane(self, lane);
  write_cut_field(self, 0xf7 + 4 * lane, std::uint32_t{0});
  write_cut_field(self, 0x1b7 + 8 * lane, std::uint32_t{0});
  write_cut_field(self, 0x1bb + 8 * lane, std::uint32_t{0});
  write_cut_field(self, 0x40d + 19 * lane, std::uint8_t{1});
  write_cut_field(self, 0x40b + 19 * lane, std::uint8_t{0});
  write_cut_field(self, 0x40c + 19 * lane, std::uint8_t{0});
}

void __thiscall finish_track_cut_lane(Byte *self, std::uint32_t lane) {
  methods(self)->initialize_lane(self, lane);
  write_cut_field(self, 0x1b7 + 8 * lane,
                  static_cast<double>(remaining_rules_model_time() + 10.0));
  reset_track_cut_sample(self + 19 * lane);
}

void __thiscall update_track_cut_rule(Byte *self) {
  if (!cell<std::uint8_t>(self, 0xc4).value ||
      game_server_model_mode_00509b60(-1) != 4)
    return;
  for (unsigned i = 0; i != 4; ++i) {
    if (cell<std::uint8_t>(self, 0x367 + 0x31 * i).value) {
      update_active_lanes(self);
      return;
    }
  }
}

std::uint8_t __thiscall track_cut_filter(Byte *self, std::uint32_t lane) {
  return cell<std::uint32_t>(self, 0xf7 + 4 * lane).value == 10;
}

void __thiscall notify_track_cut(Byte *self, std::uint32_t lane) {
  write_cut_field(self, 0xf7 + 4 * lane, std::uint32_t{1});
  methods(self)->clear_lane(self, lane);
}

void __thiscall issue_track_cut(Byte *self, std::uint32_t lane) {
  if (!track_cut_methods(self)->session_gate(self))
    return;
  set_penalty(self, lane, 4, 30);
}

void __thiscall issue_paired_track_cut(Byte *self, std::uint32_t lane) {
  if (!track_cut_methods(self)->session_gate(self) ||
      cell<std::uint8_t>(nr::physics::get_model_record_004f5970(
                             __builtin_bit_cast(Index, lane)),
                         0x59b)
          .value)
    return;
  set_penalty(self, lane, 2, 0);
  auto *const rules = get_track_model_rules_00413e20();
  cell<Lane>(cell<Byte *>(rules, 0).value, 0x2c).value(rules, lane);
}

// The segment predicate is circular in longitude but not in lateral position.
long double track_cut_longitudinal_delta(long double value, long double base,
                                         long double half, float length) {
  if (__builtin_fabsl(value - base) > half) {
    if (value < base)
      value += length;
    else
      base += length;
  }
  return value - base;
}

// 0041E820: disabled gates accept; enabled gates test the bounds and four
// edges.
bool track_cut_contains(Byte *point, Byte *gate) {
  if (!cell<std::uint8_t>(gate, 0x30).value)
    return true;
  const auto x = cell<float>(point, 0x40).value;
  const auto s_coord = cell<float>(point, 0x3c).value;
  const auto lo = cell<float>(gate, 0x28).value;
  const auto hi = cell<float>(gate, 0x2c).value;
  if (x < cell<float>(gate, 0x20).value || x > cell<float>(gate, 0x24).value)
    return false;
  if (lo > hi ? (s_coord < lo && s_coord > hi) : (s_coord < lo || s_coord > hi))
    return false;

  const long double full_length = remaining_track_length();
  const volatile float length = static_cast<float>(full_length);
  const auto half = full_length * 0.5;
  for (unsigned i = 0; i != 4; ++i) {
    const auto a = 8 * i;
    const auto b = 8 * ((i + 1) & 3);
    const auto a_s = cell<float>(gate, a + 4).value;
    const auto b_s = cell<float>(gate, b + 4).value;
    const auto ds = track_cut_longitudinal_delta(b_s, a_s, half, length);
    const auto a_x = cell<float>(gate, a).value;
    const auto b_x = cell<float>(gate, b).value;
    const auto dx = static_cast<long double>(a_x) - b_x;
    const auto ps = track_cut_longitudinal_delta(s_coord, a_s, half, length);
    const volatile float px =
        static_cast<float>(static_cast<long double>(x) - a_x);
    if (ps * dx + static_cast<long double>(px) * ds < 0.0)
      return false;
  }
  return true;
}

bool near_track_cut(Byte *self, float coordinate) {
  const auto point = __builtin_bit_cast(std::uint32_t, coordinate);
  for (unsigned i = 0; i != 2; ++i) {
    auto *const gate = self + 0x367 + 0x31 * i;
    const bool first = cell<std::uint8_t>(gate, 0).value != 0;
    if (!first && !cell<std::uint8_t>(gate, 0x62).value)
      continue;
    const long double first_a = remaining_track_forward_wrap(
        cell<std::uint32_t>(gate - 8, 0).value, point);
    const volatile float first_b =
        static_cast<float>(remaining_track_forward_wrap(
            cell<std::uint32_t>(gate - 4, 0).value, point));
    if (first && (!(remaining_track_length() * 0.5L > first_a) ||
                  !(remaining_track_length() * 0.5L > first_b)))
      continue;
    if (cell<std::uint8_t>(gate, 0x62).value) {
      const volatile float second_a =
          static_cast<float>(remaining_track_forward_wrap(
              point, cell<std::uint32_t>(gate, 0x5a).value));
      const volatile float second_b =
          static_cast<float>(remaining_track_forward_wrap(
              point, cell<std::uint32_t>(gate, 0x5e).value));
      if (!(remaining_track_length() * 0.5L > second_a) ||
          !(remaining_track_length() * 0.5L > second_b))
        continue;
    }
    return true;
  }
  return false;
}

bool track_cut_sample_valid(Byte *point) {
  if (!(cell<float>(point, 0x44).value > 0.894))
    return true;
  const long double x = cell<float>(point, 0xc).value;
  const long double y = cell<float>(point, 0x10).value;
  const long double z = cell<float>(point, 0x14).value;
  const auto dot = (cell<float>(point, 0x70).value * z +
                    cell<float>(point, 0x64).value * y) +
                   cell<float>(point, 0x58).value * x;
  const auto norm = __builtin_elementwise_sqrt((x * x + y * y) + z * z);
  return !(dot / norm <= 0.5f);
}

void sample_track_cut(Byte *self, std::uint32_t lane) {
  if (!nr::physics::get_model_record_004f5970(
          __builtin_bit_cast(Index, lane)) ||
      !cell<Byte *>(nr::physics::get_model_record_004f5970(
                        __builtin_bit_cast(Index, lane)),
                    0x5ae)
           .value)
    return;
  const bool valid = track_cut_sample_valid(
      cell<Byte *>(nr::physics::get_model_record_004f5970(
                       __builtin_bit_cast(Index, lane)),
                   0x5ae)
          .value);
  auto *const sample = self + 19 * lane;
  const bool enabled = cell<std::uint8_t>(sample, 0x40d).value != 0;
  const bool previous = cell<std::uint8_t>(sample, 0x40b).value != 0;
  if (enabled && valid) {
    if (!previous)
      return;
    if (!cell<std::uint8_t>(sample, 0x40c).value) {
      write_cut_field(sample, 0x40c, std::uint8_t{1});
      write_cut_field(sample, 0x403,
                      static_cast<double>(remaining_rules_model_time()));
    } else if (remaining_rules_model_time() -
                   cell<double>(sample, 0x403).value >
               0.75) {
      write_cut_field(sample, 0x40c, std::uint8_t{0});
      write_cut_field(sample, 0x40b, std::uint8_t{0});
    }
    return;
  }
  if (enabled)
    write_cut_field(sample, 0x40c, std::uint8_t{0});
  else if (!valid) {
    if (previous)
      write_cut_field(sample, 0x40b, std::uint8_t{0});
    return;
  }
  if (!previous) {
    write_cut_field(sample, 0x3fb,
                    static_cast<double>(remaining_rules_model_time()));
    write_cut_field(sample, 0x40b, std::uint8_t{1});
  } else if (remaining_rules_model_time() - cell<double>(sample, 0x3fb).value >
             (enabled ? 0.3 : 0.75)) {
    write_cut_field(sample, 0x40d, static_cast<std::uint8_t>(!enabled));
    write_cut_field(sample, 0x40c, std::uint8_t{0});
    write_cut_field(sample, 0x40b, std::uint8_t{0});
  }
}

void __thiscall update_track_cut_lane(Byte *self, std::uint32_t lane) {
  auto *const point = cell<Byte *>(nr::physics::get_model_record_004f5970(
                                       __builtin_bit_cast(Index, lane)),
                                   0x5ae)
                          .value;
  sample_track_cut(self, lane);
  const auto state_offset = 0xf7 + 4 * lane;
  const auto deadline = 0x1b7 + 8 * lane;
  const auto kind = point ? cell<std::int32_t>(point, 0x50).value : 0;
  const bool road = kind == 2 || kind == 4;
  const bool edge = kind == 3 || kind == 5;
  const bool exit = kind == 1 || edge;
  const auto enable_sample = [&] {
    return cell<std::uint8_t>(self, 0x40d + 19 * lane).value != 0;
  };
  const auto set_state = [&](std::uint32_t state) {
    write_cut_field(self, state_offset, state);
  };
  const auto set_timed = [&](std::uint32_t state, double duration) {
    set_state(state);
    write_cut_field(
        self, deadline,
        static_cast<double>(remaining_rules_model_time() + duration));
  };
  const auto elapsed = [&] {
    return remaining_rules_model_time() > cell<double>(self, deadline).value;
  };
  const auto in_gate_bank = [&](unsigned offset) {
    std::int32_t i = 0;
    for (; i < nr::physics::pit_lane_map_00bdbd98.count_00536160(); ++i)
      if (track_cut_contains(point, self + offset + 0x31u * i))
        break;
    return i < nr::physics::pit_lane_map_00bdbd98.count_00536160();
  };
  std::int32_t range = -1;
  switch (cell<std::uint32_t>(self, state_offset).value) {
  case 0:
    if (elapsed() && exit)
      set_state(1);
    break;
  case 1:
    // 0041F220 is identically false; 005365C0 is still called here.
    if (road && enable_sample()) {
      pit_lane_map_00bdbd98.find_directional_segment_005365c0(point, &range);
      set_timed(2, 2.0);
    } else if (in_gate_bank(0x337)) {
      set_state(5);
    } else if (!enable_sample()) {
      if (road)
        set_state(7);
      else if (edge && near_track_cut(self, cell<float>(point, 0x3c).value))
        set_state(5);
    }
    break;
  case 2:
  case 6: {
    const bool second = cell<std::uint32_t>(self, state_offset).value == 6;
    if (!pit_lane_map_00bdbd98.find_directional_segment_005365c0(point,
                                                                 &range)) {
      set_state(second ? 5 : 1);
    } else if (elapsed()) {
      set_state(3);
      if (!(lane_word(self, lane).value & 0xf)) {
        track_cut_methods(self)->issue(self, lane);
        if (second)
          set_state(3);
      }
    }
    break;
  }
  case 3:
    if (exit)
      set_timed(4, 1.0);
    break;
  case 4:
    if (!enable_sample() || (exit && elapsed()))
      set_state(10);
    else if (!exit)
      set_state(3);
    break;
  case 5:
    if (!road && !edge)
      set_timed(8, 3.0);
    else if (in_gate_bank(0x399) || (road && !enable_sample()))
      set_state(7);
    else if (pit_lane_map_00bdbd98.find_directional_segment_005365c0(point,
                                                                     &range))
      set_timed(6, 2.0);
    break;
  case 7:
    if (!road && cell<std::int32_t>(point, 0x50).value != 5)
      set_timed(9, 2.0);
    break;
  case 8:
    if (road || edge)
      set_state(5);
    else if (elapsed())
      set_state(1);
    break;
  case 9:
    if (road || cell<std::int32_t>(point, 0x50).value == 5)
      set_state(7);
    else if (elapsed())
      set_state(1);
    break;
  }
}

void __thiscall reset_cut_rule(Byte *self) {
  clear_lane_kinds(self);
  initialize_lanes(self);
}
Byte __thiscall cut_race_gate(Byte *) {
  return track_session_rules_00415210()->mode_00417fc0() == 7;
}
Byte __thiscall cut_non_race_gate(Byte *) {
  return track_session_rules_00415210()->mode_00417fc0() != 7;
}
void __thiscall configure_cut_rule(Byte *self, Index mode, Word option) {
  disable_00535380(self);
  if (!static_cast<Byte>(option) && (mode == 6 || mode == 7))
    cell<Byte>(self, 0xc4).value = 1;
}
constexpr RuleMethods track_cut_base_methods{
    track_cut_filter,
    notify_track_cut,
    label_00422870,
    label_id_00535350,
    initialize_track_cut_lane,
    finish_track_cut_lane,
    reset_cut_rule,
    disable_00535380,
    update_track_cut_rule,
    update_track_cut_lane,
    kind_eight_or_nine_0041c920,
    kind_nine_0041c940,
    no_rule_kind,
    configure_cut_rule,
    clear_lane_00535310,
    supports_00422860,
};
constexpr CutMethods cut_methods_006ed2f0{track_cut_base_methods, cut_race_gate,
                                          issue_track_cut};
constexpr CutMethods paired_cut_methods_006ed338{
    track_cut_base_methods, cut_non_race_gate, issue_paired_track_cut};

Byte *entry_timer(Byte *self, Word lane) { return self + 0x277 + 12 * lane; }
Byte *exit_timer(Byte *self, Word lane) { return self + 0x4b7 + 12 * lane; }
void reset_two_clock_lane(Byte *self, Word lane) {
  cell<Word>(self, 0xf7 + 4 * lane).value = 0;
  clear_timer(entry_timer(self, lane));
  clear_timer(exit_timer(self, lane));
  cell<Byte>(self, 0x6f7 + lane).value = 1;
}
void __thiscall initialize_two_clock_lane_0041f270(Byte *self, Word lane) {
  methods(self)->clear_lane(self, lane);
  reset_two_clock_lane(self, lane);
}
void __thiscall finish_two_clock_lane_0041f2c0(Byte *self, Word lane) {
  reset_two_clock_lane(self, lane);
}
void __thiscall reset_two_clock_rule_0041f310(Byte *self) {
  clear_lane_kinds(self);
  if (cell<Byte>(self, 0xc4).value) {
    for (Word lane = 0; lane < 48; ++lane) {
      methods(self)->initialize_lane(self, lane);
      clear_timer(entry_timer(self, lane));
      clear_timer(exit_timer(self, lane));
      cell<Word>(self, 0xf7 + 4 * lane).value = 0;
      cell<Byte>(self, 0x6f7 + lane).value = 1;
    }
  }
}
void __thiscall update_two_clock_rule_0041f380(Byte *self) {
  if (cell<Byte>(self, 0xc4).value && game_server_model_mode_00509b60(-1) == 4)
    update_active_lanes(self);
}
bool pit_lateral_window(float position, Word segment, bool after) {
  auto *map = &nr::physics::pit_lane_map_00bdbd98;
  const auto offset = 0x394u * segment;
  const auto boundary = cell<float>(map, offset + (after ? 0x1b : 0x17)).value;
  auto limit = cell<float>(map, offset + (after ? 0x23 : 0x1f)).value;
  constexpr float zero = 0.0f;
  if (binding_compare_float(limit, zero) == X87Order::less) {
    const float shift = after ? 100.0f : -100.0f;
    const volatile float shifted =
        static_cast<float>(binding_add_float(boundary, shift));
    limit = static_cast<float>(remaining_track_position_wrap(
        __builtin_bit_cast(Word, static_cast<float>(shifted))));
  }
  const auto from = __builtin_bit_cast(Word, after ? boundary : limit);
  const auto to = __builtin_bit_cast(Word, after ? limit : boundary);
  const volatile float delta = static_cast<float>(
      remaining_track_forward_wrap(from, __builtin_bit_cast(Word, position)));
  return binding_compare_float(remaining_track_forward_wrap(from, to), delta) ==
             X87Order::greater &&
         (!after || !binding_equal_float(boundary, position));
}
bool two_clock_expired(Byte *timer) {
  constexpr double zero = 0;
  return !timer_unset(timer) &&
         (binding_compare_double(timer_now(timer), timer + 4) ==
              X87Order::greater ||
          binding_compare_double(
              binding_subtract_from_double(timer_now(timer), timer + 4),
              &zero) == X87Order::equal);
}
bool two_clock_pending(Byte *timer) {
  constexpr double zero = 0;
  return !timer_unset(timer) &&
         binding_compare_double(timer_now(timer), timer + 4) !=
             X87Order::greater &&
         binding_compare_double(
             binding_subtract_from_double(timer_now(timer), timer + 4),
             &zero) == X87Order::greater;
}
X87Order compare_two_clock_reference(Word lane) {
  double reference;
  binding_store_double(
      &reference,
      binding_load_double(
          static_cast<Byte *>(nr::physics::race_interface_00538ae0()) + 0x45c +
          8 * lane));
  constexpr double half = 0.5;
  const auto elapsed = remaining_rules_model_time() - reference;
  return binding_compare_double(elapsed, &half);
}
void set_two_clock_deadline(Byte *timer, double delay) {
  binding_store_double(timer + 4, binding_add_double(timer_now(timer), &delay));
}
void __thiscall update_two_clock_lane_0041f4a0(Byte *self, Word lane) {
  auto *model =
      nr::physics::get_model_record_004f5970(__builtin_bit_cast(Index, lane));
  auto &state = cell<Word>(self, 0xf7 + 4 * lane);
  auto &saved = cell<Word>(self, 0x1b7 + 4 * lane);
  auto &recent = cell<Byte>(self, 0x6f7 + lane);
  auto *entry = entry_timer(self, lane);
  auto *exit = exit_timer(self, lane);
  if (state.value > 3)
    return;
  auto *pose = cell<Byte *>(model, 0x5ae).value;
  auto &map = pit_lane_map_00bdbd98;
  Index segment;
  switch (state.value) {
  case 0:
    if (map.find_directional_segment_005365c0(pose, &segment) &&
        compare_two_clock_reference(lane) == X87Order::less) {
      set_two_clock_deadline(entry, 2);
      saved.value = static_cast<Word>(segment);
      state.value = 1;
    }
    break;
  case 1:
    if (two_clock_expired(entry)) {
      cell<Word>(entry, 8).value = 0xbff00000;
      cell<Word>(exit, 8).value = 0xbff00000;
      cell<Word>(entry, 4).value = 0;
      cell<Word>(exit, 4).value = 0;
      state.value = 2;
      recent.value = 0;
    } else if (!map.find_directional_segment_005365c0(pose, nullptr) ||
               compare_two_clock_reference(lane) == X87Order::greater)
      state.value = 0;
    break;
  case 2: {
    const auto position = cell<float>(pose, 0x3c).value;
    const auto index = saved.value;
    const bool inside =
        map.contains_range_00536510(position, __builtin_bit_cast(Index, index));
    if (inside || pit_lateral_window(position, index, true)) {
      if (!inside)
        recent.value = 1;
      if (compare_two_clock_reference(lane) == X87Order::greater)
        set_two_clock_deadline(exit, inside ? 5 : 10);
      else if (two_clock_expired(exit))
        clear_timer(exit);
      const auto excluded = [&] {
        if (inside)
          return map.find_directional_segment_005365c0(pose, nullptr) != 0;
        const auto kind = cell<Word>(pose, 0x50).value;
        return kind >= 2 && kind <= 5;
      };
      if (excluded() || two_clock_pending(exit))
        clear_timer(entry);
      else if (timer_unset(entry))
        set_two_clock_deadline(entry, inside ? 5 : 2);
    } else if (pit_lateral_window(position, index, false)) {
      if (timer_unset(entry))
        set_two_clock_deadline(entry, 1);
    } else {
      cell<Word>(entry, 4).value = 0;
      state.value = 0;
      cell<Word>(entry, 8).value = 0xbff00000;
      return;
    }
    if (cell<Byte>(cell<Byte *>(model_reset_interface_00bdb9d8, 0).value,
                   0x3cd + lane)
            .value)
      clear_timer(entry);
    else if (two_clock_expired(entry)) {
      track_cut_methods(self)->issue(self, lane);
      const auto bit = kind_bit(self, lane);
      auto &word = lane_word(self, lane);
      word.value = (word.value & ~0x20000u) | bit;
      state.value = 3;
      clear_timer(entry);
    }
    break;
  }
  case 3:
    if (map.contains_range_00536510(cell<float>(pose, 0x3c).value,
                                    __builtin_bit_cast(Index, saved.value)))
      clear_timer(entry);
    else if (timer_unset(entry))
      set_two_clock_deadline(entry, 2);
    else if (two_clock_expired(entry))
      state.value = 0;
    break;
  }
}
Word __thiscall two_clock_has_kind_00422a20(Byte *self, Word lane) {
  return (lane_word(self, lane).value & 0xf) == 3;
}
void __thiscall issue_two_clock_0041f400(Byte *self, Word lane) {
  if (!track_cut_methods(self)->session_gate(self))
    return;
  auto *rules = cell<Byte *>(model_reset_interface_00bdb9d8, 0).value;
  using Issue = void(__thiscall *)(Byte *, volatile Field<Word> *, Word, Word);
  cell<Issue>(cell<Byte *>(rules, 0).value, 0xc)
      .value(rules, &lane_word(self, lane), 3, 1);
}
constexpr RuleMethods two_clock_base_methods{
    reject_00422840,
    notify_00422850,
    label_00422870,
    label_id_00535350,
    initialize_two_clock_lane_0041f270,
    finish_two_clock_lane_0041f2c0,
    reset_two_clock_rule_0041f310,
    disable_00535380,
    update_two_clock_rule_0041f380,
    update_two_clock_lane_0041f4a0,
    kind_eight_or_nine_0041c920,
    kind_nine_0041c940,
    two_clock_has_kind_00422a20,
    configure_cut_rule,
    clear_lane_00535310,
    supports_00422860,
};
constexpr auto paired_two_clock_base_methods = [] {
  auto table = two_clock_base_methods;
  table.has_kind = no_rule_kind;
  return table;
}();
constexpr CutMethods two_clock_methods_006ed260{
    two_clock_base_methods, cut_race_gate, issue_two_clock_0041f400};
constexpr CutMethods paired_two_clock_methods_006ed2a8{
    paired_two_clock_base_methods,
    cut_non_race_gate,
    issue_paired_track_cut,
};

void install_two_clock_tables(Byte *self) {
  for (Word lane = 0; lane < 48; ++lane)
    cell<const void *>(entry_timer(self, lane), 0).value =
        network::value_table_006eccf0;
  for (Word lane = 0; lane < 48; ++lane)
    cell<const void *>(exit_timer(self, lane), 0).value =
        network::value_table_006eccf0;
}
} // namespace

void __cdecl initialize_rollback_rule_0041be70() {
  auto *self = home(0x0086ee28);
  for (Word lane = 0; lane < 48; ++lane)
    cell<const void *>(rollback_timer(self, lane), 0).value =
        network::value_table_006eccf0;
  construct_rule(self, rollback_methods_006ed4c0, 0x52b5);
}

void __cdecl initialize_pit_clock_rule_0041bee0() {
  construct_rule(home(0x0086d370), pit_clock_methods_006ed500, 0x52b6);
}

void __cdecl initialize_aggregate_rule_0041bfd0() {
  construct_rule(home(0x0086cbd0), aggregate_methods_006ed5c0, 0x52b8);
}

void __cdecl initialize_track_cut_rule_0041bb50() {
  construct_rule(home(0x00870100), cut_methods_006ed2f0.base, 0x52ae);
}
void __cdecl initialize_paired_track_cut_rule_0041bbb0() {
  auto *self = home(0x00870bc8);
  construct_rule(self, cut_methods_006ed2f0.base, 0x52ae);
  construct_rule(self, paired_cut_methods_006ed338.base, 0x52ae);
}

void __cdecl initialize_two_clock_rule_0041b9f0() {
  auto *self = home(0x0086da68);
  install_two_clock_tables(self);
  construct_rule(self, two_clock_methods_006ed260.base, 0x52af);
}
void __cdecl initialize_paired_two_clock_rule_0041ba80() {
  auto *self = home(0x0086f9c8);
  install_two_clock_tables(self);
  construct_rule(self, two_clock_methods_006ed260.base, 0x52af);
  construct_rule(self, paired_two_clock_methods_006ed2a8.base, 0x52af);
}

void __cdecl initialize_box_rule_0041bf40() {
  construct_rule(home(0x0086eac8), box_methods_006ed540, 0x52b7);
}

void __cdecl initialize_pair_rule_0041bcb0() {
  auto *self = home(0x0086f688);
  for (Word lane = 0; lane < 48; ++lane)
    cell<const void *>(pair_timer(self, lane), 0).value =
        network::value_table_006eccf0;
  construct_rule(self, pair_methods_006ed3c0, 0x52b1);
}

void __cdecl initialize_pit_visit_rule_0041bc50() {
  construct_rule(home(0x0086d7b8), pit_visit_methods_006ed380, 0x52b0);
}

void __cdecl initialize_shared_timer_rule_0041bd20() {
  auto *self = home(0x0086e190);
  cell<const void *>(self, 0xf7).value = network::value_table_006eccf0;
  construct_rule(self, shared_timer_methods_006ed400, 0x52b2);
}

void __cdecl initialize_pit_exit_rule_0041bfa0() {
  auto *self = home(0x00871858);
  cell<const RuleMethods *>(self, 0).value = &pit_exit_methods_006ed580;
  cell<std::uint16_t>(self, 0xc5).value = 0;
}
} // namespace nr2003::core
