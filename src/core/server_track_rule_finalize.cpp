#include <cmath>
#include <cstdint>
#include <cstring>
#include <intrin.h>

#include "network/recording_playback_reset.h"

namespace nr2003::server {
struct StartupTrackRules;
struct StartupFlagFields;
struct StartupSession;
struct StartupModel;

extern StartupFlagFields *volatile model_reset_interface_00bdaa48;
extern std::uint8_t rule_model_records_00acbaa0[];
extern std::uint8_t track_range_directory_00bdae08[];
extern std::uint8_t server_zero_state_00760000[0x84f000];
StartupSession *__cdecl server_session_interface_005385d0();
std::uint32_t __fastcall query_session_lane_0053b1b0(StartupSession *, void *,
                                                     std::uint32_t);
StartupModel *__cdecl model_interface_005385c0();
long double __cdecl race_clock_00509530();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
extern void *active_model_head_00acba94;
extern void *selected_model_0075fba8;
std::int32_t __cdecl race_mode_005094c0();
StartupTrackRules *__cdecl race_interface_005385f0();
std::uint8_t *__cdecl get_track_model_rules_00413e20();
void __thiscall update_timed_rule_lane_00420680(unsigned char *, std::int32_t,
                                                std::uint32_t);
void __thiscall update_timed_rule_lane_00420a10(unsigned char *, std::int32_t,
                                                std::uint32_t);
void __thiscall restore_track_rule_lane_00416f90(StartupTrackRules *,
                                                 std::int32_t);
std::int32_t __cdecl task_get_rate_005f7760();

// Server 00542F50 keeps the REP count in DWORDs.
__declspec(noinline) void __thiscall
clear_grid_row_00542f50(network::RecordedGridView *grid, std::uint32_t) {
  using Word = std::uint32_t;
  const auto object = reinterpret_cast<std::uintptr_t>(grid);
  const Word columns =
      network::recording_word(reinterpret_cast<const void *>(object + 4u));
  const Word output =
      network::recording_word(reinterpret_cast<const void *>(object + 0xcu));
  const auto *const row_home =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word destination = output + 4u * (columns * *row_home);
  __stosd(reinterpret_cast<unsigned long *>(destination), 0, columns);
  grid->reset_00544240();
  grid->recompute_005442c0();
}

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

template <class T> T load(const void *object, Word offset = 0) {
  T value;
  std::memcpy(&value, static_cast<const Byte *>(object) + offset, sizeof value);
  return value;
}

template <class T> void store(void *object, Word offset, T value) {
  std::memcpy(static_cast<Byte *>(object) + offset, &value, sizeof value);
}

template <class R, class... Args>
R invoke(void *receiver, Word slot, Args... args) {
  using Method = R(__thiscall *)(void *, Args...);
  return load<Method>(load<void *>(receiver), slot)(receiver, args...);
}

void *model_row(Word lane) {
  return rule_model_records_00acbaa0 + 0x2214u * lane;
}

// Server 005360D0 with a null optional range-index output.
bool point_crosses_range(const void *point) {
  auto *const directory = track_range_directory_00bdae08;
  for (Int i = 0; i < load<Int>(directory); ++i) {
    const Word type = load<Word>(point, 0x50);
    if (type != 2 && type != 4)
      continue;
    const Byte *const range = directory + 0x394u * i;
    const float along = load<float>(point, 0x3c);
    const Byte mode = load<Byte>(range, 0x16);
    const float lower = load<float>(range, 0x17);
    const float upper = load<float>(range, 0x1b);
    if (mode == 0 ? along > lower && along <= upper
                  : mode == 1 && (along > lower || along <= upper)) {
      const float cross = load<float>(point, 0x40);
      if (load<Byte>(range, 0x14) ? cross < 0.0f : cross > 0.0f)
        return true;
    }
  }
  return false;
}

// 00534A50/AB0/B10 differ only in the per-rule predicate slot.
bool any_active_rule(StartupFlagFields *flags, Word slot, Word lane) {
  for (Int i = 0; i < load<Int>(flags, 8); ++i) {
    auto *const rule = load<void **>(flags, 4)[i];
    if (load<Byte>(rule, 0xc4) && invoke<Byte>(rule, slot, lane))
      return true;
  }
  return false;
}

Int model_lap(Word lane) {
  auto *const grid = invoke<void *>(model_interface_005385c0(), 0x30);
  return load<Int>(load<void *>(grid, 0x10), 16u * lane);
}

void clear_penalty_grid_row(Word lane) {
  // Server 0053B050 forwards the lane with [session+0x24] as the grid.
  auto *const grid = load<network::RecordedGridView *>(
      server_session_interface_005385d0(), 0x24);
  clear_grid_row_00542f50(grid, lane);
}

void stamp(StartupTrackRules *self, Word offset) {
  store(self, offset, static_cast<double>(race_clock_00509530()));
}

long double xyz_squared(const void *point, Word offset) {
  const long double x = load<float>(point, offset);
  const long double y = load<float>(point, offset + 4);
  const long double z = load<float>(point, offset + 8);
  return (x * x + y * y) + z * z;
}
} // namespace

// Server 0053D120, called before the phase dispatch in 004157A0.
void __thiscall refresh_track_rule_models_0053d120(StartupTrackRules *self) {
  invoke<void>(model_reset_interface_00bdaa48, 8);
  for (Word lane = 0; lane < 48; ++lane) {
    const void *const row = model_row(lane);
    if (!load<Word>(row, 4))
      continue;
    store(self, 0x12c + lane, Byte{1});
    stamp(self, 0x15c + lane * 8);
    const void *const point = load<void *>(row, 0x5ae);
    if (!point)
      continue;
    const float speed_squared = static_cast<float>(xyz_squared(point, 0x0c));
    if (speed_squared > 6.0f)
      stamp(self, 0x2dc + lane * 8);

    const bool crossing = point_crosses_range(point);
    if (!load<Byte>(self, 0x8dc + lane) && crossing) {
      const Word settings =
          load<Word>(server_zero_state_00760000, 0x00beadf4 - 0x00760000);
      const Byte previous = load<Byte>(self, 0xcb + lane);
      store(self, 0xcb + lane,
            static_cast<Byte>((settings & 0x100000) &&
                                      (load<std::uint16_t>(self, 0xc9) & 0x108)
                                  ? previous & 0xfb
                                  : previous | 4));
    }
    store(self, 0x8dc + lane, static_cast<Byte>(crossing));
    if (load<float>(point, 0x78) < 0.0f)
      continue;
    const long double angular_limit =
        static_cast<long double>(0x1.1df472p-6f) * 240.0f;
    if (angular_limit * angular_limit < xyz_squared(point, 0x8c))
      continue;
    if (load<float>(point, 0x44) > 6.705) {
      const auto product = [point](Word a, Word b) {
        return static_cast<long double>(load<float>(point, a)) *
               load<float>(point, b);
      };
      const long double dot =
          (product(0x70, 0x14) + product(0x10, 0x64)) + product(0xc, 0x58);
      if (dot / std::sqrt(static_cast<long double>(speed_squared)) < 0.71f)
        continue;
    }
    stamp(self, 0x45c + lane * 8);
  }
  for (Word lane = 0; lane < 48; ++lane) {
    const Word flags = 0xcb + lane;
    store(self, flags, static_cast<Byte>(load<Byte>(self, flags) & 4));
    const void *const row = model_row(lane);
    if (!load<Byte>(row, 0x59a))
      continue;
    if (any_active_rule(model_reset_interface_00bdaa48, 0x28, lane)) {
      store(self, flags, static_cast<Byte>(load<Byte>(self, flags) | 2));
      if (query_session_lane_0053b1b0(server_session_interface_005385d0(),
                                      nullptr, lane))
        store(server_session_interface_005385d0(), 0x308 + lane, Byte{0});
      if (model_lap(lane) > -1 &&
          any_active_rule(model_reset_interface_00bdaa48, 0x2c, lane))
        clear_penalty_grid_row(lane);
    } else if (load<Byte>(row, 0x59a) &&
               any_active_rule(model_reset_interface_00bdaa48, 0x30, lane)) {
      store(self, flags, static_cast<Byte>(load<Byte>(self, flags) | 1));
    }
  }
  if (load<std::uint64_t>(self, 0xb5) == 0x412e847fc0000000ULL &&
      game_server_model_mode_00509670(-1) == 3)
    stamp(self, 0xb5);
}

namespace {
const void *model_point(const void *row) {
  return load<const void *>(row, 0x5ae);
}

bool lane_can_release_004172e0(const StartupTrackRules *self, Word lane) {
  auto *const row = model_row(lane);
  const auto *const point = model_point(row);
  if (!point || load<float>(point, 0x44) < 5.0f)
    return false;
  const Word kind = load<Word>(point, 0x50);
  if (kind != 3 && kind != 5 && kind != 1)
    return false;
  const double time_limit = static_cast<double>(
      static_cast<long double>(load<double>(self, 0x45c + lane * 8)) + 1.0L);
  if (race_clock_00509530() > time_limit)
    return false;
  return !load<Byte>(row, 0x59b) ||
         !invoke<Byte>(load<void *>(row, 0x13a7), 0x28, row);
}
void *first_active_model() {
  return static_cast<void *volatile &>(active_model_head_00acba94);
}

void *next_active_model(void *model) {
  const auto link = load<std::uintptr_t>(model, 4);
  auto *const next = reinterpret_cast<void *>(link ? link - 4 : 0);
  return next == first_active_model() ? nullptr : next;
}

Word point_kind(Int lane) {
  const auto *const point = load<const void *>(model_row(lane), 0x5ae);
  return point ? load<Word>(point, 0x50) : 0;
}

bool ordinary_track_point(Int lane) {
  const Word kind = point_kind(lane);
  return kind == 2 || kind == 4;
}

bool lane_has_rule_positions(Int lane) {
  const auto *const rules = get_track_model_rules_00413e20();
  return lane != -1 && load<Int>(rules, 0x18c + 13u * lane) != -1 &&
         load<Int>(rules, 0x188 + 13u * lane) != -1;
}

bool finalizer_allows_lane(const StartupTrackRules *self, Int lane) {
  return game_server_model_mode_00509670(-1) == 4 ||
         (game_server_model_mode_00509670(-1) == 3 &&
          !load<Byte>(self, 0x4301 + lane));
}

void *finalizer_timer(StartupTrackRules *self, Int lane) {
  return reinterpret_cast<Byte *>(self) + 0x4091 + 12u * lane;
}

void set_finalizer_lane(StartupTrackRules *self, Int lane, Byte state) {
  store(self, 0x4061 + lane, state);
  store(finalizer_timer(self, lane), 4, -1.0);
}

float live_lane_speed_scale() {
  return static_cast<float>(static_cast<long double>(task_get_rate_005f7760()) *
                            60.0f * 0x1.9695dap-7f);
}

Int lane_position(Int lane, Word offset) {
  const auto *const rules = get_track_model_rules_00413e20();
  return lane >= 0 && lane < 48 ? load<Int>(rules, offset + 13u * lane) : -1;
}

Int lane_before(Int rank, Int group) {
  return invoke<Int>(get_track_model_rules_00413e20(), 0x1c, rank, group);
}

bool lane_pair_matches(void *first, void *second, float distance) {
  return invoke<Byte>(get_track_model_rules_00413e20(), 0x40, first, second,
                      distance) != 0;
}

void *selected_model() {
  return static_cast<void *volatile &>(selected_model_0075fba8);
}

void arm_finalizer_timer(void *timer, long double duration) {
  if (load<std::uint64_t>(timer, 4) == 0xbff0000000000000ULL)
    store(timer, 4,
          static_cast<double>(invoke<long double>(timer, 0) + duration));
}

// Server 004173B0.
void __thiscall advance_track_rule_lane_004173b0(StartupTrackRules *self,
                                                 Int lane) {
  auto *const row = model_row(lane);
  const long double threshold =
      static_cast<long double>(live_lane_speed_scale()) * 0x1.419d88p2f;
  if (!lane_has_rule_positions(lane)) {
    store(self, 0x4061 + lane, Byte{1});
    return;
  }
  const Int rank = lane_position(lane, 0x18c);
  const Int group = lane_position(lane, 0x188);
  const Int previous = lane_before(rank, group);
  auto *const timer = finalizer_timer(self, lane);
  if (previous == -1) {
    if (load<Byte>(self, 0x4301 + lane) ||
        (lane_can_release_004172e0(self, lane) &&
         !(threshold > load<float>(model_point(row), 0x44))))
      store(timer, 4, -1.0);
    else
      arm_finalizer_timer(timer, 4.0L);
    return;
  }

  auto *const other = model_row(previous);
  if (!model_point(other) || !lane_pair_matches(other, row, 22.5f) ||
      !(threshold < load<float>(model_point(other), 0x44)) ||
      !(threshold > load<float>(model_point(row), 0x44))) {
    if (lane_can_release_004172e0(self, lane) &&
        (!lane_pair_matches(row, selected_model(), 0.0f) ||
         load<Int>(self, 0x3f54) == 1)) {
      store(timer, 4, -1.0);
      return;
    }
  }
  if (load<std::uint64_t>(timer, 4) == 0xbff0000000000000ULL)
    arm_finalizer_timer(timer, point_kind(lane) == 5 ? 4.0L : 2.0L);
}

// Server 00417640.
void __thiscall reconcile_track_rule_lane_00417640(StartupTrackRules *self,
                                                   Int lane) {
  auto *const row = model_row(lane);
  const float speed_scale = live_lane_speed_scale();
  const Int rank = lane_position(lane, 0x18c);
  const Int group = lane_position(lane, 0x188);
  const Int previous = lane_before(rank, group);
  const auto *rules = get_track_model_rules_00413e20();
  const Int peer = group >= 0 && group < load<Int>(rules, 0x3f4)
                       ? load<Int>(rules, 0xc + 4u * (group + 2u * rank))
                       : -1;
  rules = get_track_model_rules_00413e20();
  Int occupied = -1;
  if (group < load<Int>(rules, 0x3f4)) {
    occupied = 48;
    while (occupied > 0 &&
           load<Int>(rules, 0x4 + 4u * group + 8u * (occupied - 1)) == -1)
      --occupied;
  }
  if (rank == occupied)
    store(self, 0x4061 + lane, Byte{0});

  if (rank == 0 || previous == -1 ||
      previous == load<Int>(selected_model(), 0x5b2)) {
    if (lane_can_release_004172e0(self, lane) &&
        static_cast<long double>(speed_scale) * 0.75L <
            load<float>(model_point(row), 0x44) &&
        !lane_pair_matches(row, selected_model(), 0.0f))
      store(self, 0x4061 + lane, Byte{0});
    return;
  }

  if (load<Int>(self, 0x3f54) >= 6 || peer == -1 ||
      !lane_can_release_004172e0(self, lane))
    return;
  const auto *const point = model_point(row);
  const auto *const preceding = model_point(model_row(previous));
  if (!point || !preceding ||
      !(static_cast<long double>(load<float>(preceding, 0x44)) * 0.75L <
        load<float>(point, 0x44)))
    return;
  auto *const alongside = model_row(peer);
  if (model_point(alongside) && lane_pair_matches(row, alongside, 0.0f) &&
      !lane_pair_matches(row, selected_model(), 0.0f))
    store(self, 0x4061 + lane, Byte{0});
}
} // namespace

// Server 00417940: race-mode lane reconciliation after rule dispatch.
void __thiscall finalize_track_rule_tick_00417940(StartupTrackRules *self) {
  if (race_mode_005094c0() != 7 || load<Int>(self, 0x3f54) == 7)
    return;

  for (auto *car = first_active_model(); car; car = next_active_model(car)) {
    const Int lane = load<Int>(car, 0x5b2);
    if (game_server_model_mode_00509670(-1) == 3 &&
        load<Byte>(self, 0x4301 + lane) && point_kind(lane) != 5 &&
        !ordinary_track_point(lane))
      store(self, 0x4301 + lane, Byte{0});
  }

  if (game_server_model_mode_00509670(-1) != 4) {
    if (game_server_model_mode_00509670(-1) != 3)
      return;
    const double start = load<double>(race_interface_005385f0(), 0xb5);
    if (!(static_cast<long double>(start) + 10.0L < race_clock_00509530()))
      return;
  }

  Byte seen[48]{};
  for (auto *car = first_active_model(); car; car = next_active_model(car)) {
    const Int lane = load<Int>(car, 0x5b2);
    seen[lane] = 1;
    if (lane ==
        load<Int>(static_cast<void *volatile &>(selected_model_0075fba8),
                  0x5b2)) {
      store(self, 0x4061 + lane, Byte{0});
      continue;
    }

    if (ordinary_track_point(lane) ||
        (load<Byte>(self, 0x3f20 + lane) && load<Byte>(self, 0x3ef0 + lane))) {
      if (load<Byte>(self, 0x3f20 + lane) && ordinary_track_point(lane))
        store(self, 0x3f20 + lane, Byte{0});
      if (!lane_has_rule_positions(lane) || !finalizer_allows_lane(self, lane))
        continue;
      update_timed_rule_lane_00420680(
          server_zero_state_00760000 + (0x86b908 - 0x760000), lane, 1);
      update_timed_rule_lane_00420a10(
          server_zero_state_00760000 + (0x86f900 - 0x760000), lane, 1);
      invoke<void>(get_track_model_rules_00413e20(), 0x10, lane);
      set_finalizer_lane(self, lane, 0);
      store(self, 0x42d1 + lane, Byte{0});
      continue;
    }

    if (point_kind(lane) != 5)
      store(self, 0x42d1 + lane, Byte{1});
    if (point_kind(lane) == 5 && load<Byte>(self, 0x42d1 + lane) &&
        lane_has_rule_positions(lane) && finalizer_allows_lane(self, lane))
      set_finalizer_lane(self, lane, 1);

    if (!load<Byte>(self, 0x4061 + lane)) {
      const Int phase = load<Int>(self, 0x3f54);
      if ((phase < 0 || phase > 1 || load<Byte>(self, 0xfb + lane)) &&
          !lane_has_rule_positions(lane))
        restore_track_rule_lane_00416f90(self, lane);
      if (lane_has_rule_positions(lane))
        advance_track_rule_lane_004173b0(self, lane);
    } else if (lane_has_rule_positions(lane) &&
               (point_kind(lane) != 5 || !load<Byte>(self, 0x42d1 + lane))) {
      reconcile_track_rule_lane_00417640(self, lane);
    }

    if (!load<Byte>(self, 0x4061 + lane)) {
      auto *const timer = finalizer_timer(self, lane);
      if (load<std::uint64_t>(timer, 4) != 0xbff0000000000000ULL) {
        const long double first_now = invoke<long double>(timer, 0);
        if (first_now > load<double>(timer, 4)) {
          set_finalizer_lane(self, lane, 1);
        } else {
          const long double second_now = invoke<long double>(timer, 0);
          if (static_cast<long double>(load<double>(timer, 4)) - second_now ==
              0.0L)
            set_finalizer_lane(self, lane, 1);
        }
      }
    }
  }
  for (Int lane = 0; lane < 48; ++lane) {
    if (!seen[lane] && lane_has_rule_positions(lane))
      store(self, 0x4061 + lane, Byte{1});
  }
}
} // namespace nr2003::server
