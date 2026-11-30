#include <cstdint>
#include <cstring>

#include "network/recording_playback_reset.h"

namespace nr2003::core {
double __cdecl server_random_uniform_005f51c0(unsigned);
}

namespace nr2003::server {
struct StartupModel;
struct StartupTrackRules;
struct StartupSession;
struct StartupFlagFields;

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t rule_model_records_00acbaa0[];
extern void *active_model_head_00acba94;
extern StartupFlagFields *volatile model_reset_interface_00bdaa48;
StartupModel *__cdecl model_interface_005385c0();
StartupSession *__cdecl server_session_interface_005385d0();
std::int32_t __cdecl race_mode_005094c0();
float __cdecl session_seconds_005094f0();
std::int32_t __cdecl server_session_laps_00509510();
float __cdecl track_length_0051692a();
long double __cdecl race_clock_00509530();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
void __cdecl reset_race_session_clock_005096e0(std::uint32_t);
bool __cdecl next_enabled_model_004f5a80(void **);
std::uint32_t __cdecl mode_0056ddc0();
std::uint8_t *__cdecl get_track_model_rules_00413e20();

void __thiscall refresh_track_rule_models_0053d120(StartupTrackRules *);
void __thiscall finalize_track_rule_tick_00417940(StartupTrackRules *);
// Remaining race-phase providers take the same live track-rule receiver.
void __thiscall update_track_rule_field_004191c0(StartupTrackRules *);
void __thiscall publish_track_rule_mode_00417fd0(StartupTrackRules *,
                                                 std::uint32_t, std::uint8_t);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

template <class T> T read(const void *base, Word offset) {
  T value;
  std::memcpy(&value, static_cast<const Byte *>(base) + offset, sizeof value);
  return value;
}

template <class T> void put(void *base, Word offset, T value) {
  std::memcpy(static_cast<Byte *>(base) + offset, &value, sizeof value);
}

template <class R, class... Args>
R invoke(void *receiver, Word slot, Args... args) {
  using Method = R(__thiscall *)(void *, Args...);
  return read<Method>(read<void *>(receiver, 0), slot)(receiver, args...);
}

Byte *timer(StartupTrackRules *self, Word offset) {
  return reinterpret_cast<Byte *>(self) + offset;
}

bool timer_unset(const Byte *clock) {
  return read<std::uint64_t>(clock, 4) == 0xbff0000000000000ULL;
}

// Timer slot zero returns its clock reading in ST0. Several checks sample it
// twice.
long double timer_now(Byte *clock) { return invoke<long double>(clock, 0); }

void start_timer(Byte *clock, double interval) {
  put(clock, 4, static_cast<double>(timer_now(clock) + interval));
}

bool timer_expired(Byte *clock) {
  if (timer_unset(clock))
    return false;
  const long double first = timer_now(clock);
  if (first > read<double>(clock, 4))
    return true;
  const long double second = timer_now(clock);
  return read<double>(clock, 4) - second == 0.0;
}

// +30h takes no stack arguments. The scratch outputs belong to the
// following grid getters (00543EF0 / 00543F20), not this virtual call.
void *lap_records() { return invoke<void *>(model_interface_005385c0(), 0x30); }

void *model_row(Word lane) {
  return rule_model_records_00acbaa0 + 0x2214u * lane;
}

bool dedicated() { return static_cast<Byte>(mode_0056ddc0()) != 0; }

// Server 0053A0A0 searches the live ten-byte model slot rows.
Int find_model_slot(Word lane) {
  const auto *model = model_interface_005385c0();
  if (!read<Byte>(model, 0x127c))
    return -1;
  for (Int slot = 0; slot < 48; ++slot) {
    const Word row = 0x1074 + 10u * slot;
    if (read<Byte>(model, row + 1) == lane &&
        read<Byte>(model, row) == read<Byte>(model_row(lane), 0x122a))
      return slot;
  }
  return -1;
}
bool session_lane(Word lane) {
  return read<Byte>(server_session_interface_005385d0(), 0x308 + lane) != 0;
}

void set_session_lane(Word lane, bool active) {
  put(server_session_interface_005385d0(), 0x308 + lane,
      static_cast<Byte>(active));
}

bool any_session_lane() {
  auto *const session = server_session_interface_005385d0();
  for (Word lane = 0; lane < 48; ++lane)
    if (read<Byte>(session, 0x308 + lane))
      return true;
  return false;
}

// 0041A760: poll active but disconnected lanes at two-second intervals.
bool retire_session_lanes(StartupTrackRules *self, Byte require_seen,
                          double seconds) {
  auto *const clock = timer(self, 0x4055);
  if (!timer_unset(clock)) {
    const long double first = timer_now(clock);
    if (!(first > read<double>(clock, 4))) {
      const long double second = timer_now(clock);
      if (read<double>(clock, 4) - second > 0.0)
        return false;
    }
  }
  start_timer(clock, 2.0);
  if (!(race_mode_005094c0() == 6 &&
        game_server_model_mode_00509670(-1) == 5) &&
      !(race_mode_005094c0() == 7 && game_server_model_mode_00509670(-1) == 4))
    return false;

  Int remaining = 0;
  for (Word lane = 0; lane < 48; ++lane)
    remaining += session_lane(lane);
  for (Word lane = 0; lane < 48; ++lane) {
    if (!session_lane(lane) || read<Word>(model_row(lane), 4))
      continue;
    const double seen = read<double>(self, 0x15c + 8 * lane);
    const double marked = read<double>(self, 0x75c + 8 * lane);
    const double last = seen > marked ? seen : marked;
    if ((!require_seen || read<Byte>(self, 0x12c + lane)) &&
        race_clock_00509530() - last > seconds)
      --remaining;
  }
  if (remaining <= 0)
    for (Word lane = 0; lane < 48; ++lane)
      set_session_lane(lane, false);
  if (dedicated())
    set_session_lane(read<Word>(self, 0x43db), false);
  return true;
}

void set_initial_rule_bits(StartupTrackRules *self) {
  put(self, 0xc9,
      static_cast<std::uint16_t>((read<std::uint16_t>(self, 0xc9) & 0xfef3) |
                                 0x200));
}

// 00419A80; also the phase transition at the end of 00419710.
void initialize_phase_clock(StartupTrackRules *self) {
  if (!timer_unset(timer(self, 0x25)))
    return;
  put(self, 0x29, 0.0);
  reset_race_session_clock_005096e0(4);
}

// 00419760.
void phase_00419760(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x55);
  if (timer_unset(clock)) {
    const double interval = session_seconds_005094f0();
    start_timer(clock, interval);
    void *model = nullptr;
    while (next_enabled_model_004f5a80(&model))
      if (read<Byte>(model, 0x1233) &&
          (!dedicated() ||
           read<Word>(model, 0x122e) != read<Word>(self, 0x43db)))
        set_session_lane(read<Word>(model, 0x122e), true);
  }
  if (timer_expired(clock)) {
    put(server_session_interface_005385d0(), 0x34, Word{2}); // 0053B130.
    reset_race_session_clock_005096e0(5);
  }
}

// 00543F20 returns the +30h duration; its two output words are unused here.
void phase_00419860(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x61);
  if (timer_unset(clock)) {
    const double duration = read<double>(lap_records(), 0x30);
    start_timer(clock, duration < 20.0    ? 20.0
                       : duration > 480.0 ? 480.0
                                          : duration);
    put(self, 0xc9, static_cast<Byte>(read<Byte>(self, 0xc9) | 0x10));
  }
  retire_session_lanes(self, 0, 10.0);
  if (timer_expired(clock) || !any_session_lane())
    reset_race_session_clock_005096e0(6);
}

void phase_00419960(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x6d);
  if (timer_unset(clock)) {
    const long double scaled =
        static_cast<long double>(read<double>(lap_records(), 0x30)) * 1.25;
    start_timer(clock, scaled < 10.0   ? 10.0
                       : scaled > 30.0 ? 30.0
                                       : static_cast<double>(scaled));
    void *model = nullptr;
    while (next_enabled_model_004f5a80(&model))
      set_session_lane(read<Word>(model, 0x122e), false);
  }
  if (timer_expired(clock))
    put(self, 0x24, Byte{1});
}

bool qualifies_at_line(void *model, long double within) {
  const float distance = read<float>(read<void *>(model, 0x5ae), 0x3c);
  return static_cast<long double>(track_length_0051692a()) - within < distance;
}

// 00419AB0.
void phase_00419ab0(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x55);
  if (timer_unset(clock)) {
    const double interval = session_seconds_005094f0();
    start_timer(clock, interval);
    void *model = nullptr;
    while (next_enabled_model_004f5a80(&model)) {
      if (!read<Byte>(model, 0x1233))
        continue;
      const Word lane = read<Word>(model, 0x122e);
      if (!dedicated() || lane != read<Word>(self, 0x43db))
        set_session_lane(lane, true);
      put(self, 0x436f + 2 * lane, std::uint16_t{0x200});
    }
  }
  for (auto *model = static_cast<void *volatile &>(active_model_head_00acba94);
       model;) {
    const Int lane = read<Int>(model, 0x5b2);
    const void *const laps = lap_records();
    const Int lap =
        lane < 0 ? -1 : read<Int>(read<void *>(laps, 0x10), 16u * lane);
    const Word offset = 0x436f + 2u * lane;
    if (session_lane(lane) &&
        !read<Byte>(server_session_interface_005385d0(), 0x398 + lane) &&
        qualifies_at_line(model, 200.0L)) {
      if (lap == -1)
        put(self, offset, std::uint16_t{4});
      else if (lap ==
               static_cast<Int>(
                   static_cast<Word>(server_session_laps_00509510()) - 2u))
        put(self, offset, std::uint16_t{2});
      else if (lap ==
               static_cast<Int>(
                   static_cast<Word>(server_session_laps_00509510()) - 1u))
        put(self, offset, std::uint16_t{0x201});
    } else {
      put(self, offset, static_cast<Byte>(read<Byte>(self, offset) & 0xf9));
    }
    if (session_lane(lane) && lap >= server_session_laps_00509510())
      set_session_lane(lane, false);
    const auto link = read<std::uintptr_t>(model, 4);
    model = link ? reinterpret_cast<void *>(link - 4u) : nullptr;
    if (model == static_cast<void *volatile &>(active_model_head_00acba94))
      break;
  }
  if (timer_expired(clock) || !any_session_lane()) {
    for (Word lane = 0; lane < 48; ++lane)
      set_session_lane(lane, false);
    reset_race_session_clock_005096e0(6);
  }
}

void phase_0041a460(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x61);
  if (timer_unset(clock)) {
    const long double scaled =
        static_cast<long double>(read<double>(lap_records(), 0x30)) * 1.5;
    const double duration = static_cast<double>(scaled);
    start_timer(clock, scaled < 20.0      ? 20.0
                       : duration > 480.0 ? 480.0
                                          : duration);
    put(self, 0xc9,
        static_cast<std::uint16_t>((read<std::uint16_t>(self, 0xc9) & 0xfffd) |
                                   1));
  }
  update_track_rule_field_004191c0(self);
  bool done = true;
  for (Word lane = 0; lane < 48 && done; ++lane)
    if (read<Byte>(model_row(lane), 0x59a) && session_lane(lane) &&
        race_clock_00509530() - read<double>(self, 0x2dc + 8 * lane) < 30.0)
      done = false;
  if (done || timer_expired(clock)) {
    put(self, 0xc9, static_cast<Byte>(read<Byte>(self, 0xc9) & 0xfe));
    reset_race_session_clock_005096e0(6);
  }
}

// 0053B1D0 tail-calls 00543450 on the session's penalty grid.
void clear_penalized_laps(Word lane, Int count) {
  auto *const grid = read<network::RecordedGridView *>(
      server_session_interface_005385d0(), 0x24);
  constexpr double cutoff = __builtin_bit_cast(double, 0x4110624dd1eb851fULL);
  Int column = grid->last_column_before_00543f10(cutoff, lane);
  for (Int cleared = 0; column >= 0 && cleared < count; ++cleared, --column) {
    const Word index =
        (lane << (read<Word>(grid, 8) & 31)) + static_cast<Word>(column);
    put(read<void *>(grid, 0xc), index * 4u, Word{0x80000000});
    grid->reset_column_00544220(column);
  }
  grid->recompute_005442c0();
}

void phase_0041a5d0(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x6d);
  if (timer_unset(clock)) {
    set_initial_rule_bits(self);
    start_timer(clock, 604800.0);
    for (Word lane = 0; lane < 48; ++lane) {
      set_session_lane(lane, false);
      for (Int row = 0; row < read<Int>(model_reset_interface_00bdaa48, 8);
           ++row) {
        const auto *rule =
            read<void **>(model_reset_interface_00bdaa48, 4)[row];
        if (!read<Byte>(rule, 0xc4))
          continue;
        const Word penalty = read<Word>(rule, 4 + lane * 4);
        const Word amount = (penalty >> 4) & 0xfff;
        switch (penalty & 0xf) {
        case 3:
        case 7:
          clear_penalized_laps(lane, 1);
          break;
        case 4: {
          const auto divisor = *reinterpret_cast<const volatile float *>(
              server_zero_state_00760000 + (0x00b8eacc - 0x00760000));
          const double ratio =
              static_cast<double>(static_cast<long double>(amount) / divisor);
          // 006C4C1E rounds upward; 006C4B28 then truncates to the integer
          // count.
          std::uint16_t control, upward;
          std::int64_t rounded;
          __asm {
                        fnstcw word ptr [control]
                        mov ax, word ptr [control]
                        and ax, 0xf3ff
                        or ax, 0x0800
                        mov word ptr [upward], ax
                        fldcw word ptr [upward]
                        fld qword ptr [ratio]
                        fistp qword ptr [rounded]
                        fldcw word ptr [control]
          }
          clear_penalized_laps(lane, static_cast<Int>(rounded));
          break;
        }
        case 5:
          clear_penalized_laps(lane, amount);
          break;
        }
      }
    }
  }
  update_track_rule_field_004191c0(self);
  if (timer_expired(clock))
    put(self, 0x24, Byte{1});
}

void phase_00419d00(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x6d);
  if (timer_unset(clock))
    start_timer(clock, 5.0);
  if (timer_expired(clock))
    put(self, 0x24, Byte{1});
}

void phase_00419d70(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x25);
  if (timer_unset(clock)) {
    set_initial_rule_bits(self);
    start_timer(clock,
                read<Byte>(model_interface_005385c0(), 0x10327) ? 60.0 : 300.0);
  }
  bool all_ready = true;
  for (Word lane = 0; lane < 48; ++lane) {
    if (!read<Byte>(model_row(lane), 0x59a) || read<Byte>(self, 0x12c + lane))
      continue;
    if (find_model_slot(lane) > -1 &&
        (!dedicated() || lane != read<Word>(self, 0x43db)))
      all_ready = false;
  }
  if (all_ready && !timer_unset(clock)) {
    const long double first = timer_now(clock);
    if (!(first > read<double>(clock, 4))) {
      const long double second = timer_now(clock);
      if (read<double>(clock, 4) - second > 2.0)
        start_timer(clock, 2.0);
    }
  }
  if (timer_expired(clock))
    reset_race_session_clock_005096e0(2);
}

// 0041A070: race timer, armed flag window, and lap-triggered transitions.
void phase_0041a070(StartupTrackRules *self) {
  auto *const race = timer(self, 0x55);
  const auto reference = [] {
    return read<float>(server_zero_state_00760000, 0x00b8eacc - 0x00760000);
  };
  if (timer_unset(race)) {
    start_timer(race, session_seconds_005094f0());
    start_timer(timer(self, 0xbd), static_cast<double>(reference() * 1.25L));
    void *model = nullptr;
    while (next_enabled_model_004f5a80(&model)) {
      if (read<Byte>(model, 0x1233) &&
          (!dedicated() ||
           read<Word>(model, 0x122e) != read<Word>(self, 0x43db)))
        set_session_lane(read<Word>(model, 0x122e), true);
    }
  }
  if (timer_expired(timer(self, 0x49))) {
    put(self, 0xc9,
        static_cast<std::uint16_t>((read<std::uint16_t>(self, 0xc9) & 0xfcf7) |
                                   4));
    start_timer(timer(self, 0x79), static_cast<double>(reference() * 0.5L));
    put(self, 0x4d, -1.0);
    publish_track_rule_mode_00417fd0(self, 7, 0);
    put(self, 0x43df, static_cast<double>(race_clock_00509530()));
    invoke<void>(self, 0x24);
  }
  if (timer_expired(timer(self, 0x79))) {
    put(self, 0xc9, static_cast<Byte>(read<Byte>(self, 0xc9) & 0xfb));
    put(self, 0x7d, -1.0);
  }
  update_track_rule_field_004191c0(self);
  const Int lap = read<Int>(lap_records(), 0x20);
  const auto found_at_line = [lap] {
    for (auto *model =
             static_cast<void *volatile &>(active_model_head_00acba94);
         model;) {
      const Int lane = read<Int>(model, 0x122e);
      const void *const laps = lap_records();
      const Int model_lap =
          lane < 0 ? -1 : read<Int>(read<void *>(laps, 0x10), 16u * lane);
      if (lap == model_lap && qualifies_at_line(model, 400.0L))
        return true;
      const auto link = read<std::uintptr_t>(model, 4);
      model = link ? reinterpret_cast<void *>(link - 4u) : nullptr;
      if (model == static_cast<void *volatile &>(active_model_head_00acba94))
        break;
    }
    return false;
  };
  if (static_cast<Int>(static_cast<Word>(lap) + 2u) ==
          server_session_laps_00509510() &&
      !(read<Byte>(self, 0xc9) & 2) && found_at_line())
    put(self, 0xc9,
        static_cast<std::uint16_t>(read<std::uint16_t>(self, 0xc9) | 2));
  if (timer_expired(race)) {
    put(server_session_interface_005385d0(), 0x34, Word{2});
    reset_race_session_clock_005096e0(5);
  }
  if (static_cast<Int>(static_cast<Word>(lap) + 1u) ==
          server_session_laps_00509510() &&
      found_at_line()) {
    put(server_session_interface_005385d0(), 0x34, Word{1});
    reset_race_session_clock_005096e0(5);
  }
  constexpr Word poll_toggle = 0x0086b00c - 0x00760000;
  const Word toggle = read<Word>(server_zero_state_00760000, poll_toggle);
  if (retire_session_lanes(self, toggle ? 1 : 0, toggle ? 60.0 : 180.0))
    put(server_zero_state_00760000, poll_toggle,
        read<Word>(server_zero_state_00760000, poll_toggle) ^ 1u);
  if (!any_session_lane()) {
    put(server_session_interface_005385d0(), 0x34, Word{2});
    reset_race_session_clock_005096e0(5);
  }
}

void phase_00419eb0(StartupTrackRules *self) {
  const bool alternate =
      (read<Word>(server_zero_state_00760000, 0x00beadf4 - 0x00760000) &
       0x180) != 0;
  auto *const clock = timer(self, alternate ? 0x31 : 0x49);
  if (timer_unset(clock))
    start_timer(clock,
                static_cast<double>(
                    core::server_random_uniform_005f51c0(0) * 3.0L + 8.5));
  if (!timer_expired(clock))
    return;
  invoke<void>(get_track_model_rules_00413e20(), 0xc);
  reset_race_session_clock_005096e0(alternate ? 3 : 4);
  if (!alternate)
    phase_0041a070(self);
}

void phase_0041a000(StartupTrackRules *self) {
  if (timer_expired(timer(self, 0x49))) {
    reset_race_session_clock_005096e0(4);
    phase_0041a070(self);
  } else {
    update_track_rule_field_004191c0(self);
  }
}

Int next_word(Int value) {
  return static_cast<Int>(static_cast<Word>(value) + 1u);
}
} // namespace

// Server 004157A0, track-rule table 006EBCF8 +20h. The secondary phases are
// selected only for the seven modes listed in the stock jump table at 004158FC.
void __thiscall update_track_rules_004157a0(StartupTrackRules *self) {
  const long double elapsed = race_clock_00509530();
  put(self, 0x0c, static_cast<double>(elapsed + read<double>(self, 4)));
  refresh_track_rule_models_0053d120(self);
  switch (race_mode_005094c0()) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 6:
    switch (game_server_model_mode_00509670(-1)) {
    case 1:
      if (race_mode_005094c0() == 2)
        set_initial_rule_bits(self);
      initialize_phase_clock(self);
      break;
    case 4:
      phase_00419760(self);
      break;
    case 5:
      phase_00419860(self);
      break;
    case 6:
      phase_00419960(self);
      break;
    }
    break;
  case 5:
    switch (game_server_model_mode_00509670(-1)) {
    case 1:
      initialize_phase_clock(self);
      break;
    case 4:
      phase_00419ab0(self);
      break;
    case 6:
      phase_00419d00(self);
      break;
    }
    break;
  case 7:
    switch (game_server_model_mode_00509670(-1)) {
    case 1:
      phase_00419d70(self);
      break;
    case 2:
      phase_00419eb0(self);
      break;
    case 3:
      phase_0041a000(self);
      break;
    case 4:
      phase_0041a070(self);
      break;
    case 5:
      phase_0041a460(self);
      break;
    case 6:
      phase_0041a5d0(self);
      break;
    }
    break;
  }

  // 00543EF0 copies the +24h word to a scratch output and returns +20h.
  const Int lap = read<Int>(lap_records(), 0x20);
  if (lap > read<Int>(self, 0x3f50)) {
    const Int mode = read<Int>(self, 0x3f54);
    if (mode == 6 || mode == 7) {
      if (lap == next_word(read<Int>(self, 0x9d4)))
        put(self, 0x9d0, read<Word>(self, 0x9d0) + 1u);
    } else if (lap > next_word(read<Int>(self, 0x3f58))) {
      put(self, 0x9d4, lap);
      put(self, 0x9d0, read<Word>(self, 0x9d0) + 1u);
    }
  }
  finalize_track_rule_tick_00417940(self);
  put(self, 0x3f50, lap);
}
} // namespace nr2003::server
