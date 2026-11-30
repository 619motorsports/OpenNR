#include "x87_trig.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr2003::server {
struct StartupTrackRules;
struct StartupModel;
struct StartupSession;
struct StartupLapRecords;

extern void *selected_model_0075fba8;
extern std::uint8_t rule_model_records_00acbaa0[];
extern const void *const track_model_rule_methods_006ebb64[2];
extern const void *const track_model_rule_base_methods_006ebb6c[2];
std::uint8_t *__cdecl get_track_model_rules_00413e20();
StartupTrackRules *__cdecl track_session_rules_00415210();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
StartupModel *__cdecl model_interface_005385c0();
StartupSession *__cdecl server_session_interface_005385d0();
std::int32_t __thiscall lap_count_00543ed0(const StartupLapRecords *,
                                           std::int32_t);
extern unsigned char startup_flag_rule_0086b908[], startup_flag_rule_0086f900[];
std::int32_t __cdecl race_mode_005094c0();
std::uint32_t __fastcall query_session_lane_0053b1b0(StartupSession *, void *,
                                                     std::uint32_t);
bool __cdecl excludes_pit_pose_00535000(const void *);
bool __thiscall track_rule_completion_ready_004168d0(StartupTrackRules *);
void __thiscall publish_track_rule_mode_00417fd0(StartupTrackRules *,
                                                 std::uint32_t, std::uint8_t);
void __thiscall update_timed_rule_lane_00420680(unsigned char *, std::int32_t,
                                                std::uint32_t);
void __thiscall update_timed_rule_lane_00420a10(unsigned char *, std::int32_t,
                                                std::uint32_t);

namespace {
using Byte = std::uint8_t;
using Index = std::int32_t;
using Word = std::uint32_t;
using core::X87Order;
constexpr Index missing = -1;
constexpr Index model_count = 48;
constexpr Word group_offset = 0x188;
constexpr Word position_offset = 0x18c;

#pragma pack(push, 1)
struct ModelRule {
  const void *const *methods;
  Index group;
  Index position;
  Byte pinned;
};
template <class T> struct PackedField {
  T value;
};
#pragma pack(pop)
static_assert(sizeof(ModelRule) == 13 && offsetof(ModelRule, pinned) == 12);

template <class T>
volatile PackedField<T> &live_field(const void *obj, Word offset) {
  return *reinterpret_cast<volatile PackedField<T> *>(
      reinterpret_cast<std::uintptr_t>(obj) + offset);
}

template <class T> T load(const void *obj, Word offset = 0) {
  T value;
  std::memcpy(&value, static_cast<const Byte *>(obj) + offset, sizeof value);
  return value;
}

template <class T> void store(void *obj, Word offset, T value) {
  std::memcpy(static_cast<Byte *>(obj) + offset, &value, sizeof value);
}

template <class R, class... Args>
R invoke(void *receiver, Word slot, Args... args) {
  using Method = R(__thiscall *)(void *, Args...);
  return load<Method>(load<void *>(receiver), slot)(receiver, args...);
}

Byte *model_row(Index lane) { // 004F5480: unchecked signed index.
  return reinterpret_cast<Byte *>(
      reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
      static_cast<Word>(lane) * 0x2214u);
}

Byte *next_model(const Byte *row) {
  auto *const link = load<Byte *>(row, 4);
  return link ? link - 4 : nullptr;
}

const void *point(const Byte *row) { return load<const void *>(row, 0x5ae); }

X87Order compare_progress(const void *left, const void *right) {
  const auto &a = *reinterpret_cast<const volatile float *>(
      static_cast<const Byte *>(left) + 0x3c);
  const auto &b = *reinterpret_cast<const volatile float *>(
      static_cast<const Byte *>(right) + 0x3c);
  return core::binding_compare_float(core::binding_load_float(a), b);
}

bool assigned(Index lane) {
  const auto *const rules = get_track_model_rules_00413e20();
  const Word offset = 13u * lane;
  return lane != missing &&
         live_field<Index>(rules, position_offset + offset).value != missing &&
         live_field<Index>(rules, group_offset + offset).value != missing;
}

Index rule_coordinate(Index lane, Word offset) {
  const auto *const rules = get_track_model_rules_00413e20();
  return lane >= 0 && lane < model_count
             ? live_field<Index>(rules, offset + 13u * lane).value
             : missing;
}

Index grid_model(const Byte *rules, Index position, Index group) {
  return load<Index>(rules, 4u + 8u * position + 4u * group);
}

Index model_lap(Index lane) {
  const auto *const records =
      invoke<const StartupLapRecords *>(model_interface_005385c0(), 0x30);
  return lap_count_00543ed0(records, lane);
}

Index choose_group(Index lane) {
  if (game_server_model_mode_00509670(-1) == 3) {
    // 00539390 returns the address of the model interface's embedded grid
    // entries.
    const auto *const entries =
        reinterpret_cast<const Byte *>(model_interface_005385c0()) + 0x106c;
    return invoke<Index>(get_track_model_rules_00413e20(), 0x18, entries, lane);
  }
  const auto leader = load<Index>(server_session_interface_005385d0(), 0x2c);
  const auto leader_lap = model_lap(leader);
  auto lap = model_lap(lane);
  if (leader != missing && point(model_row(leader)) &&
      compare_progress(point(model_row(leader)), point(model_row(lane))) ==
          X87Order::less) {
    lap = static_cast<Index>(static_cast<Word>(lap) + 1u);
  }
  return load<Index>(get_track_model_rules_00413e20(), 0x3f4) != 1 &&
                 lap < leader_lap
             ? 1
             : 0;
}

Index append_position(Index group) {
  const auto *const rules = get_track_model_rules_00413e20();
  if (group >= load<Index>(rules, 0x3f4))
    return missing;
  for (Index pos = model_count - 1; pos >= 0; --pos)
    if (grid_model(rules, pos, group) != missing)
      return pos + 1;
  return 0;
}

Index find_position(StartupTrackRules *self, Byte *target, Index group) {
  Byte occupied[model_count]{};
  for (auto *row = next_model(target); row != target; row = next_model(row)) {
    const auto lane = load<Index>(row, 0x5b2);
    if (assigned(lane) && rule_coordinate(lane, group_offset) == group &&
        invoke<Byte>(get_track_model_rules_00413e20(), 0x40, row, target,
                     0.0f)) {
      occupied[rule_coordinate(lane, position_offset)] = 1;
    }
  }
  Index candidate = missing;
  for (Index pos = 0; pos < model_count; ++pos) {
    if (occupied[pos]) {
      candidate = missing;
      continue;
    }
    const auto *const rules = get_track_model_rules_00413e20();
    const auto lane = group >= 0 && group < load<Index>(rules, 0x3f4)
                          ? grid_model(rules, pos, group)
                          : missing;
    if (lane == missing)
      return candidate >= 0 ? candidate : pos;
    if (!load<Byte>(self, 0x4061u + lane) && load<void *>(model_row(lane), 4))
      return pos;
    candidate = pos;
  }
  return candidate;
}
} // namespace

// Server 00416860: thiscall, three stack arguments; lane is read after the
// first getter.
void __thiscall place_track_rule_lane_00416860(StartupTrackRules *self,
                                               Index lane, Index group,
                                               Index position) {
  ModelRule descriptor;
  volatile ModelRule &rule = descriptor;
  rule.methods = track_model_rule_methods_006ebb64;
  rule.pinned = 0;
  rule.position = position;
  rule.group = group;

  auto *const window = get_track_model_rules_00413e20();
  const Index lane_index = static_cast<const volatile Index &>(lane);
  rule.pinned = invoke<Byte>(window, 0x28, lane_index);
  auto *const placement_window = get_track_model_rules_00413e20();
  invoke<void>(placement_window, 0x14, lane_index, &descriptor);

  auto *const flags = reinterpret_cast<volatile Byte *>(
      reinterpret_cast<std::uintptr_t>(self) + static_cast<Word>(lane_index));
  flags[0x3ef0] = 0;
  flags[0x3f20] = 0;
}

// Server 00416EA0: cdecl, one stack argument and no receiver.
void __cdecl rotate_track_rule_lane_00416ea0(Index lane_home) {
  const auto *const coordinates = get_track_model_rules_00413e20();
  const Index lane = static_cast<const volatile Index &>(lane_home);
  const bool valid = lane >= 0 && lane < model_count;
  const Word offset = 0x184u + 13u * static_cast<Word>(lane);
  const Index position =
      valid ? reinterpret_cast<const volatile ModelRule *>(coordinates + offset)
                  ->position
            : missing;
  const auto *const groups = get_track_model_rules_00413e20();
  const Index group =
      valid
          ? reinterpret_cast<const volatile ModelRule *>(groups + offset)->group
          : missing;
  if (position < 0)
    return;

  Word remaining = static_cast<Word>(position) + 1u;
  do {
    const auto *const head_window = get_track_model_rules_00413e20();
    const Index head = group >= 0 && group < load<Index>(head_window, 0x3f4)
                           ? grid_model(head_window, 0, group)
                           : missing;
    const Index tail = append_position(0);
    auto *const placement_window = get_track_model_rules_00413e20();

    ModelRule descriptor;
    volatile ModelRule &scratch = descriptor;
    scratch.methods = track_model_rule_methods_006ebb64;
    scratch.position = tail;
    const auto *const row = reinterpret_cast<const volatile ModelRule *>(
        reinterpret_cast<std::uintptr_t>(placement_window) + 0x184u +
        13u * static_cast<Word>(head));
    const Index head_group = row->group;
    scratch.pinned = row->pinned;
    scratch.group = head_group;
    invoke<void>(placement_window, 0x14, head, &descriptor);
    --remaining;
    scratch.methods = track_model_rule_base_methods_006ebb6c;
  } while (remaining != 0);
}

// Server 00416F90: thiscall, one stack argument; comparisons use stock x87
// ordering.
void __thiscall restore_track_rule_lane_00416f90(StartupTrackRules *self,
                                                 Index lane) {
  const auto *const selected =
      static_cast<void *volatile &>(selected_model_0075fba8);
  const auto selected_lane = load<Index>(selected, 0x5b2);
  auto *const target = model_row(lane);
  ModelRule rule{track_model_rule_methods_006ebb64, missing, missing, 0};
  rule.pinned = invoke<Byte>(get_track_model_rules_00413e20(), 0x28, lane);
  rule.group = choose_group(lane);

  Index baseline = 0;
  if (assigned(selected_lane)) {
    const auto ordering = compare_progress(
        point(target), point(static_cast<const Byte *>(selected)));
    baseline =
        static_cast<Index>(static_cast<Word>(load<Index>(selected, 0x1a8a)) -
                           (ordering == X87Order::greater ? 1u : 0u));
  }
  if (load<Index>(target, 0x1a8a) > baseline) {
    rule.position = append_position(rule.group);
  } else {
    store(target, 0x1a8a, baseline);
    rule.position = find_position(self, target, rule.group);
  }
  invoke<void>(get_track_model_rules_00413e20(), 0x14, lane, &rule);
  store(self, 0x3ef0u + lane, Byte{0});
  store(self, 0x3f20u + lane, Byte{0});
}

// Server 00416940: thiscall, one stack argument.
void __thiscall complete_track_rule_lane_00416940(StartupTrackRules *self,
                                                  Index lane_home) {
  const Index race_mode = race_mode_005094c0();
  const Index lane = static_cast<const volatile Index &>(lane_home);
  const auto field = [self](Word offset) {
    return reinterpret_cast<volatile Byte *>(
        reinterpret_cast<std::uintptr_t>(self) + offset);
  };
  const auto selected = []() {
    return static_cast<void *volatile &>(selected_model_0075fba8);
  };
  const auto adjust_count = [lane](Word delta) {
    auto &count = live_field<Word>(model_row(lane), 0x1a8a);
    count.value = count.value + delta;
  };

  if (!(race_mode == 7 &&
        (game_server_model_mode_00509670(missing) == 4 ||
         (game_server_model_mode_00509670(missing) == 5 &&
          static_cast<Byte>(query_session_lane_0053b1b0(
              server_session_interface_005385d0(), nullptr, lane)))))) {
    if (race_mode_005094c0() != 7)
      return;
    const bool remove_mode = live_field<Index>(self, 0x3f54).value == 7;
    if (!remove_mode && game_server_model_mode_00509670(missing) == 3)
      adjust_count(1);
    if (game_server_model_mode_00509670(missing) != 5 || *field(0x4025u + lane))
      return;
    if (!remove_mode) {
      adjust_count(1);
      if (live_field<Byte>(model_row(lane), 0x1233).value) {
        update_timed_rule_lane_00420680(startup_flag_rule_0086b908, lane, 1);
        update_timed_rule_lane_00420a10(startup_flag_rule_0086f900, lane, 1);
      }
    }
    *field(0x4025u + lane) = 1;
    return;
  }

  const Index initial_mode = live_field<Index>(self, 0x3f54).value;
  if (initial_mode == 7) {
    if (assigned(lane)) {
      invoke<void>(get_track_model_rules_00413e20(), 0x10, lane);
      live_field<Word>(model_row(lane), 0x1a8a).value = 0;
    }
    return;
  }

  adjust_count(1);
  const Index selected_lane = live_field<Index>(selected(), 0x5b2).value;
  if (excludes_pit_pose_00535000(
          live_field<const void *>(model_row(lane), 0x5ae).value)) {
    if (model_row(lane) != selected() && initial_mode == 0)
      adjust_count(Word{0} - 1u);
  } else {
    const Index lap = model_lap(lane);
    const auto rotate_if_ahead = [&]() {
      const Index position = rule_coordinate(lane, position_offset);
      const Index selected_position =
          rule_coordinate(selected_lane, position_offset);
      if (position >= selected_position)
        return false;
      rotate_track_rule_lane_00416ea0(lane);
      return true;
    };
    const auto record_lap_flag = [&]() {
      *field(0x433bu + lane) = lap >= live_field<Index>(self, 0x436b).value;
    };
    if (assigned(lane) && assigned(selected_lane) && rotate_if_ahead())
      record_lap_flag();

    switch (live_field<Index>(self, 0x3f54).value) {
    case 0:
      if (lane == selected_lane)
        break;
      if (lane != live_field<Index>(server_session_interface_005385d0(), 0x28)
                      .value &&
          !*field(0xfbu + lane)) {
        adjust_count(Word{0} - 1u);
        place_track_rule_lane_00416860(self, lane, 0, append_position(0));
        *field(0x433bu + lane) = 0;
      } else {
        live_field<Index>(self, 0x436b).value = lap;
        publish_track_rule_mode_00417fd0(self, 1, 0);
        if (assigned(lane)) {
          place_track_rule_lane_00416860(
              self, selected_lane, 0, rule_coordinate(lane, position_offset));
        } else {
          place_track_rule_lane_00416860(self, selected_lane, 0,
                                         append_position(0));
          place_track_rule_lane_00416860(self, lane, 0, append_position(0));
        }
        *field(0x433bu + lane) = 1;
      }
      break;
    case 1:
      if (lane == selected_lane &&
          live_field<Index>(selected(), 0x1a8a).value > 0) {
        if (track_rule_completion_ready_004168d0(self)) {
          auto &remaining = live_field<Word>(self, 0x3f60);
          remaining.value = remaining.value - 1u;
          publish_track_rule_mode_00417fd0(self, 3, 0);
        } else {
          publish_track_rule_mode_00417fd0(self, 2, 0);
        }
      }
      if (!assigned(lane)) {
        restore_track_rule_lane_00416f90(self, lane);
        rotate_if_ahead();
      }
      record_lap_flag();
      break;
    default:
      if (!assigned(lane))
        restore_track_rule_lane_00416f90(self, lane);
      break;
    }
  }
  if (model_row(lane) != selected())
    *field(0xfbu + lane) = 1;
}

// Server 0041ADE0: ignores the session receiver and copies the lane before
// calling the getter. The completion leaf pops that copy, not the original.
__declspec(naked) void __thiscall complete_session_lane_0041ade0(
    StartupSession *, Index) {
  __asm {
    mov eax, dword ptr [esp + 4]
    push eax
    call track_session_rules_00415210
    mov ecx, eax
    call complete_track_rule_lane_00416940
    ret 4
  }
}
} // namespace nr2003::server
