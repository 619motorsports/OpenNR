// Recovered Main (NR2003.exe) gameplay/rules vtables:
//   - 006ECC78 StartupSession (0x007A7EF0): lap crossing interpolation (0053B700),
//     lap recording into RecordedGridView (0053BA20), off-track/pit-visit flags
//     (0053BBB0/0053BC00), race leader scan, qual skip-first (0053B640),
//     track-rules crossing hook (0041ADE0 -> 00416940), pit/tow lane reset (0053B490).
//   - 006ECCB0 StartupTransferSimulation (0x007A6E28): 0053E970, 0053E9E0, 0053EC80,
//     0053ECD0, 0053EDF0, 0053EE60, 0053F8E0, 0053F020, 0053E9F0, 0041AE00 (0xCC),
//     0041AE20 (0xCD Return to Pit), 0041AE40 (0xCE Call Tow Truck), 0041AE60 (0xCF).
//   - 006ECDCC Client Lap Receiver (0x0076B140): 0053C200, 0053B360, 0053C250,
//     0053C260, 0053C400.
//   - 006ECD68 SessionResults (0x007BF3F0): complete [2] 00415300 (0053A870 + 005355D0).
//   - 006ECE88 Player Damage & Pit-Repair Monitor (0x007A6998): 0041AF10, 0041AFA0,
//     0041B340, 0041B330, 0053E4A0, 0041AF50, 0041B430.
//   - 006ECF08 / 006ECF38 / 006ECF68 / 006ECF98 Trackside Flaggers: 0053CE60,
//     0053DE30, 0053DE50, 0053DFF0, 0053E010, 0053CEE0, 0053E190.
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
} // namespace nr2003::core

namespace main_game_rules_ext {
struct ModelPrepareAccess {
  std::int32_t __thiscall rank_0053a580(std::uint32_t) NR_MSVC_ALIAS(
      "?rank_0053a580@ModelPrepareInterface@core@nr2003@@QAEHI@Z");
  std::int32_t __thiscall find_row_0053a590(std::uint32_t) NR_MSVC_ALIAS(
      "?find_row_0053a590@ModelPrepareInterface@core@nr2003@@QAEHI@Z");
};
struct SessionResetTimerRow {
  void __thiscall reset_timing_0053c5c0() NR_MSVC_ALIAS(
      "?reset_timing_0053c5c0@MainNamedResultRow@network@nr2003@@QAEXXZ");
};
} // namespace main_game_rules_ext

namespace nr2003::network {
struct ClientRaceFlags;
void __fastcall trim_outer_record_bank_00540bc0(std::uint8_t *, void *,
                                                std::int32_t);
std::uint32_t __cdecl submit_context_transfer_005c38b0(std::uint8_t *, std::uint8_t,
                                                       std::uint32_t,
                                                       const void *);
std::uint32_t __cdecl submit_external_transfer_005c3760(std::uint8_t *, std::uint32_t,
                                                        std::uint32_t, const void *,
                                                        std::uint32_t);
std::int32_t __cdecl context_state_005c2d40(const std::uint8_t *);
ClientRaceFlags *__cdecl client_race_interface_00538b30();
} // namespace nr2003::network

namespace nr::physics {
std::uint32_t __cdecl stop_go_flagger_action_00412c80(std::int32_t);
std::uint32_t __cdecl pit_flagger_action_00412ca0(std::int32_t);
} // namespace nr::physics

namespace nr2003::core {
void *__cdecl server_background_interface_00538b20();
std::uint32_t __cdecl damage_packet_state_00547f90(const void *);
std::int32_t __cdecl game_server_phase_count_00544e90();
std::int32_t __cdecl game_server_record_state_00544d20(std::uint8_t *);
std::uint32_t __cdecl game_server_session_index_00509990();
std::uint32_t __cdecl game_server_session_mode_005099a0();

namespace main_game_rules {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Index = std::int32_t;

template <class T> inline T rd(const void *base, std::size_t off) {
  T v{};
  std::memcpy(&v, static_cast<const Byte *>(base) + off, sizeof(T));
  return v;
}
template <class T> inline void wr(void *base, std::size_t off, T v) {
  std::memcpy(static_cast<Byte *>(base) + off, &v, sizeof(T));
}

inline Byte *main_zero(Word va) {
  return nr2003::core::main_zero_state_00761000 + (va - 0x00761000u);
}

// Stock NR2003.exe 00543440: RecordedGridView::clear_row(lane).
inline void grid_clear_row_00543440(network::RecordedGridView *view,
                                    std::uint32_t lane) {
  if (!view)
    return;
  auto *const grid = reinterpret_cast<Byte *>(view);
  const auto cols = rd<Word>(grid, 4u);
  auto *const cells = rd<Word *>(grid, 0x0cu);
  if (cells != nullptr && cols != 0u && lane < rd<Word>(grid, 0u)) {
    std::memset(cells + lane * cols, 0, cols * sizeof(Word));
  }
  view->reset_00544240();
  view->recompute_005442c0();
}

// Stock NR2003.exe 00543730: RecordedGridView::insert_lap(lane, lap, seconds, flags).
inline void grid_insert_lap_00543730(network::RecordedGridView *view,
                                     Index lane, Index lap, double seconds,
                                     Word first, Word second, Word third,
                                     Word fourth) {
  if (!view || seconds >= 268435.455)
    return;
  auto *const grid = reinterpret_cast<Byte *>(view);
  const auto rows = rd<Index>(grid, 0u);
  const auto cols = rd<Index>(grid, 4u);
  if (lane < 0 || lane >= rows || lap < 0 || lap >= cols)
    return;
  auto *const cells = rd<Word *>(grid, 0x0cu);
  const auto shift = rd<Word>(grid, 8u);
  if (!cells)
    return;

  const auto ticks = static_cast<Word>(seconds * 1000.0 + 0.5);
  constexpr Word tick_mask = 0x0fffffffu;
  constexpr Word present_mask = 0x1fffffffu;
  cells[(static_cast<Word>(lane) << shift) + static_cast<Word>(lap)] =
      (ticks & tick_mask) | ((first & 1u) << 28) | ((second & 1u) << 29) |
      ((third & 1u) << 30) | ((fourth & 1u) << 31);

  Index prev = lap;
  while (prev != 0) {
    --prev;
    auto &cell = cells[(static_cast<Word>(lane) << shift) + static_cast<Word>(prev)];
    if (cell & present_mask)
      break;
    cell = (first & 0x80000000u) | 0x10000000u;
  }
  view->reset_00544240();
  view->recompute_005442c0();
}

// ============================================================================
// 1. StartupSession (Main 006ECC78, object 0x007A7EF0)
// ============================================================================

// Stock NR2003.exe 0053B360: clear grid pointer (+0x24 = 0).
void __fastcall session_clear_grid_0053b360(void *self, void *) {
  wr<Word>(self, 0x24u, 0u);
}

// Stock NR2003.exe 0053B640: qual skip-first-crossing predicate.
std::uint32_t __fastcall session_qual_skip_first_0053b640(void *, void *) {
  if (nr::physics::race_mode_005099b0() != 5)
    return 0u;
  const float track_len = nr::physics::track_length_00516e1a();
  const float *const pit0 = nr::physics::pit_lane_map_00bdbd98.entry_00536280(0);
  if (!pit0)
    return 0u;
  return (track_len * 0.75f >= *pit0) ? 1u : 0u;
}

// Stock NR2003.exe 0053B400: reset single car slot (vtable[4]).
void __fastcall session_reset_car_0053b400(void *self, void *, Word lane) {
  if (lane >= 48u)
    return;
  auto *const grid = rd<network::RecordedGridView *>(self, 0x24u);
  if (grid != nullptr)
    grid_clear_row_00543440(grid, lane);
  wr<double>(self, 0x38u + lane * 8u, 0.0);
  wr<Word>(self, 0x1b8u + lane * 4u, 0xca989680u); // -5000000.0f
  wr<Byte>(self, 0x278u + lane, 0u);
  wr<Byte>(self, 0x2a8u + lane, 0u);
  wr<Byte>(self, 0x2d8u + lane, 0u);
  wr<Byte>(self, 0x308u + lane, 0u);
  wr<Byte>(self, 0x338u + lane, 0u);
  wr<Byte>(self, 0x368u + lane, 0u);
  auto *const vtbl = rd<void *const *>(self, 0u);
  using PredFn = std::uint32_t(__thiscall *)(void *);
  const auto skip = reinterpret_cast<PredFn>(vtbl[11])(self);
  wr<Byte>(self, 0x398u + lane, static_cast<Byte>(skip));
  wr<Index>(self, 0x3c8u + lane * 4u, 0);
}

// Stock NR2003.exe 0053B470: forward slot 5 -> slot 4.
void __fastcall session_forward_car_0053b470(void *self, void *, Word lane) {
  auto *const vtbl = rd<void *const *>(self, 0u);
  using ResetCarFn = void(__thiscall *)(void *, Word);
  reinterpret_cast<ResetCarFn>(vtbl[4])(self, lane);
}

// Stock NR2003.exe 0053B510 -> 0053B490: reset car on pit/tow transfer (vtable[6]).
void __fastcall session_reset_lane_0053b490(void *self, void *, Word lane) {
  if (lane >= 48u)
    return;
  wr<Word>(self, 0x1b8u + lane * 4u, 0xca989680u); // -5000000.0f
  wr<Byte>(self, 0x368u + lane, 0u);
  const auto *const grid = rd<const nr::physics::ModelLapRecords *>(self, 0x24u);
  const Index laps = grid ? read_cut_course_lap_count(grid, static_cast<Index>(lane)) : -1;
  if (laps <= -1) {
    auto *const vtbl = rd<void *const *>(self, 0u);
    using PredFn = std::uint32_t(__thiscall *)(void *);
    wr<Byte>(self, 0x398u + lane, static_cast<Byte>(reinterpret_cast<PredFn>(vtbl[11])(self)));
  } else {
    wr<Byte>(self, 0x398u + lane, 0u);
    wr<Byte>(self, 0x278u + lane, 1u); // mark_session_lane 0053B550
    if (nr::physics::race_mode_005099b0() == 7)
      wr<Byte>(self, 0x398u + lane, 1u);
  }
  wr<Index>(self, 0x3c8u + lane * 4u, 0);
}

// Stock NR2003.exe 0053B480 -> 0053B530: disable lap recording for lane (vtable[7]).
void __fastcall session_disable_lane_0053b530(void *self, void *, Word lane) {
  if (lane < 48u)
    wr<Byte>(self, 0x308u + lane, 0u);
}

// Stock NR2003.exe 0x0074C6FC: crossing window min(track_len * 0.25f, 223.52f).
inline float g_crossing_window_0074c6fc = 223.51998901367188f;

// Stock NR2003.exe 0053B370: StartupSession reset (vtable[2]).
void __fastcall session_reset_0053b370(void *self, void *) {
  wr<double>(self, 0x04u, 0.0);
  wr<double>(self, 0x0cu, 0.0);
  wr<double>(self, 0x14u, 1.0);
  wr<double>(self, 0x1cu, 0.0);
  auto *const results = static_cast<unsigned char *>(nr::physics::model_interface_00538ab0());
  unsigned char *grid = nullptr;
  if (results != nullptr) {
    auto *const rvt = rd<void *const *>(results, 0u);
    using GetGridFn = unsigned char *(__thiscall *)(void *);
    grid = reinterpret_cast<GetGridFn>(rvt[12])(results);
  }
  wr<unsigned char *>(self, 0x24u, grid);
  if (grid != nullptr)
    reinterpret_cast<network::RecordedGridView *>(grid)->clear_00543410();
  wr<Index>(self, 0x28u, -1);
  wr<Index>(self, 0x2cu, -1);
  wr<Index>(self, 0x30u, -1);
  wr<Index>(self, 0x34u, 0);
  auto *const vtbl = rd<void *const *>(self, 0u);
  using ResetCarFn = void(__thiscall *)(void *, Word);
  for (Word lane = 0; lane != 48u; ++lane)
    reinterpret_cast<ResetCarFn>(vtbl[4])(self, lane);
  const float track_len = nr::physics::track_length_00516e1a();
  float window = track_len * 0.25f;
  if (window > 223.51998901367188f || window <= 0.0f)
    window = 223.51998901367188f;
  g_crossing_window_0074c6fc = window;
}

// Stock NR2003.exe 0053BA20: record completed lap into RecordedGridView & update leaders.
inline void session_record_lane_lap_0053ba20(void *self, Index lane, double timestamp) {
  if (lane < 0 || lane >= 48)
    return;
  const auto idx = static_cast<Word>(lane);
  if (rd<Byte>(self, 0x308u + idx) == 0u)
    return;
  auto *const grid = rd<network::RecordedGridView *>(self, 0x24u);
  if (!grid)
    return;

  const auto *const recs = reinterpret_cast<const nr::physics::ModelLapRecords *>(grid);
  const Index initial = rd<Index>(grid, 0x20u);
  Index first_min = initial;
  Index second_min = initial;
  Index third_min = -1;
  auto read_leader_laps = [&](Index l) -> Index {
    return read_cut_course_lap_count(recs, l);
  };
  if (const auto s = rd<Index>(self, 0x28u); s >= 0)
    first_min = read_leader_laps(s);
  if (const auto s = rd<Index>(self, 0x2cu); s >= 0)
    second_min = read_leader_laps(s);
  if (const auto s = rd<Index>(self, 0x30u); s >= 0)
    third_min = read_leader_laps(s);

  const Index lap = read_cut_course_lap_count(recs, lane) + 1;

  // Read lane race flags (0053D5F0: rules+0x436f[lane] bitmask).
  const auto *const rules = main_zero(0x0076b230u);
  const auto rule_word = rd<std::uint16_t>(rules, 0x436fu + idx * 2u);
  const Word fourth = ((rule_word & 3u) != 0u) ? 1u : 0u;
  const Word third = rd<Byte>(self, 0x2d8u + idx);
  const Word second = rd<Byte>(self, 0x2a8u + idx);
  const Word first = rd<Byte>(self, 0x278u + idx);

  grid_insert_lap_00543730(grid, lane, lap, timestamp, first, second, third, fourth);

  const auto *const model = nr::physics::get_model_record_004f5970(lane);
  if (model != nullptr) {
    const auto *const phys = rd<const void *>(model, 0x5aeu);
    if (lap > first_min && !main_track_rules::excludes_pit_pose_00535000(phys))
      wr<Index>(self, 0x28u, lane);
    if (lap > second_min)
      wr<Index>(self, 0x2cu, lane);
    if (rd<Byte>(model, 0x59bu) != 0u && lap > third_min)
      wr<Index>(self, 0x30u, lane);
  }

  wr<Byte>(self, 0x278u + idx, 0u);
  wr<Byte>(self, 0x2a8u + idx, 0u);
  wr<Byte>(self, 0x2d8u + idx, 0u);
  if (rd<Index>(self, 0x34u) == 1 && lap > initial)
    wr<Index>(self, 0x34u, 2);
  if (rd<Index>(self, 0x34u) == 2) {
    wr<Byte>(self, 0x308u + idx, 0u);
    wr<Byte>(self, 0x338u + idx, 1u);
  }
}

// Stock NR2003.exe 0053B700: start/finish line crossing detector + sub-tick interpolator + sort.
inline void session_detect_crossings_0053b700(void *self) {
  const double now = static_cast<double>(main_track_rules::race_clock_00509530());
  const float track_len = nr::physics::track_length_00516e1a();
  const float crossing_window = g_crossing_window_0074c6fc; // 0x0074C6FC
  constexpr float sentinel_s = -5000000.0f;                  // 0x006F5418

  Index cross_lane[48]{};
  Byte cross_forced[48]{};
  double cross_time[48]{};
  Index cross_count = 0;

  // Walk active on-track circular list at [0x00ACCA24] (stock 0053B723..0053B749).
  auto *const head = rd<Byte *>(main_zero(0x00acca24u), 0u);
  for (Byte *model = head; model != nullptr;) {
    const auto *const phys = rd<const Byte *>(model, 0x5aeu);
    if (phys != nullptr) {
      const Index lane = rd<Index>(model, 0x122eu);
      if (lane >= 0 && lane < 48) {
        const auto idx = static_cast<Word>(lane);
        float s = rd<float>(phys, 0x3cu);
        if (track_len > 0.0f && s > track_len * 0.5f)
          s -= track_len;

        const float prev_s = rd<float>(self, 0x1b8u + idx * 4u);
        const double prev_t = rd<double>(self, 0x38u + idx * 8u);

        if (s >= -crossing_window && s <= crossing_window && prev_s != sentinel_s) {
          if (s < 0.0f && prev_s >= 0.0f) {
            // Crossed start/finish line backward.
            wr<Byte>(self, 0x368u + idx, 1u);
          } else if (prev_s < 0.0f && s >= 0.0f) {
            // Crossed start/finish line forward.
            if (rd<Byte>(self, 0x368u + idx) != 0u) {
              wr<Byte>(self, 0x368u + idx, 0u);
            } else if (rd<Byte>(self, 0x398u + idx) != 0u) {
              wr<Byte>(self, 0x398u + idx, 0u);
            } else if (cross_count < 48) {
              const double denom = static_cast<double>(s - prev_s);
              const double interp =
                  (denom != 0.0) ? (now - (now - prev_t) * static_cast<double>(s) / denom) : now;
              cross_lane[cross_count] = lane;
              cross_forced[cross_count] = 0u;
              cross_time[cross_count] = interp;
              ++cross_count;
            }
          }
        } else {
          const Index delta = rd<Index>(self, 0x3c8u + idx * 4u);
          if (delta < 0 && rd<Byte>(self, 0x398u + idx) == 0u) {
            wr<Byte>(self, 0x398u + idx, 1u);
            wr<Byte>(self, 0x278u + idx, 1u);
            wr<Index>(self, 0x3c8u + idx * 4u, delta + 1);
          } else if (delta > 0 && cross_count < 48) {
            cross_lane[cross_count] = lane;
            cross_forced[cross_count] = 1u;
            cross_time[cross_count] = now;
            ++cross_count;
            wr<Byte>(self, 0x278u + idx, 1u);
            wr<Index>(self, 0x3c8u + idx * 4u, delta - 1);
          }
        }
        wr<float>(self, 0x1b8u + idx * 4u, s);
        wr<double>(self, 0x38u + idx * 8u, now);
      }
    }
    Byte *const next_link = rd<Byte *>(model, 4u);
    Byte *const next_model = next_link ? (next_link - 4u) : nullptr;
    if (next_model == head)
      break;
    model = next_model;
  }

  // Chronological selection sort (stock 0053B938..0053B98C).
  Index order[48]{};
  bool used[48]{};
  for (Index i = 0; i < cross_count; ++i) {
    double best_t = 1e20;
    Index best_j = -1;
    for (Index j = 0; j < cross_count; ++j) {
      if (!used[j] && cross_time[j] < best_t) {
        best_t = cross_time[j];
        best_j = j;
      }
    }
    if (best_j < 0)
      break;
    used[best_j] = true;
    order[i] = best_j;
  }

  // Record laps into RecordedGridView (skipping pace car [0x760B38]).
  for (Index i = 0; i < cross_count; ++i) {
    const Index j = order[i];
    const Index lane = cross_lane[j];
    auto *const model = nr::physics::get_model_record_004f5970(lane);
    if (model != nr::physics::selected_model_00760b38)
      session_record_lane_lap_0053ba20(self, lane, cross_time[j]);
    if (cross_forced[j] != 0u)
      wr<Byte>(self, 0x278u + static_cast<Word>(lane), 1u);
  }

  // Notify StartupTrackRules via vtable[12] (0041ADE0 -> 00416940) for every crossing.
  auto *const vtbl = rd<void *const *>(self, 0u);
  using CrossedFn = void(__thiscall *)(void *, Index);
  auto *const on_crossed = reinterpret_cast<CrossedFn>(vtbl[12]);
  for (Index i = 0; i < cross_count; ++i) {
    on_crossed(self, cross_lane[order[i]]);
  }
}

// Stock NR2003.exe 0053BC70: StartupSession periodic tick (vtable[8]).
void __fastcall session_tick_0053bc70(void *self, void *) {
  const double now = static_cast<double>(main_track_rules::race_clock_00509530());
  const double period = rd<double>(self, 0x04u);
  wr<double>(self, 0x0cu, now + period);

  session_detect_crossings_0053b700(self);

  // Stock 0053BBB0: mark off-track flag (+0x2d8[lane] = 1) when surface kind <= 0 or > 3.
  // Stock 0053BC00: mark pit-visit flag (+0x2a8[lane] = 1) when model_interface->0053A660(lane).
  auto *const gate = reinterpret_cast<main_track_rules_external::TrackRuleSessionGate *>(
      nr::physics::model_interface_00538ab0());
  auto *const head = rd<Byte *>(main_zero(0x00acca24u), 0u);
  for (Byte *model = head; model != nullptr;) {
    const Index lane = rd<Index>(model, 0x122eu);
    if (lane >= 0 && lane < 48) {
      const auto idx = static_cast<Word>(lane);
      if (const auto *const phys = rd<const Byte *>(model, 0x5aeu)) {
        const Index surface = rd<Index>(phys, 0x4cu);
        if (surface <= 0 || surface > 3)
          wr<Byte>(self, 0x2d8u + idx, 1u);
      }
      if (rd<Byte>(self, 0x2a8u + idx) == 0u && gate != nullptr &&
          gate->pit_ready_0053a660(lane) != 0u) {
        wr<Byte>(self, 0x2a8u + idx, 1u);
      }
    }
    Byte *const next_link = rd<Byte *>(model, 4u);
    Byte *const next_model = next_link ? (next_link - 4u) : nullptr;
    if (next_model == head)
      break;
    model = next_model;
  }

  // Race-mode leader scan (stock 0053BCC0..0053BDC0).
  if (nr::physics::race_mode_005099b0() == 7) {
    const float track_len = nr::physics::track_length_00516e1a();
    const auto *const grid = rd<const nr::physics::ModelLapRecords *>(self, 0x24u);
    Index race_leader = -1, all_leader = -1, ai_leader = -1;
    double best_race = -1e20, best_all = -1e20, best_ai = -1e20;
    for (Word lane = 0; lane != 48u; ++lane) {
      auto *const model = nr::physics::get_model_record_004f5970(static_cast<Index>(lane));
      if (!model || model == nr::physics::selected_model_00760b38 ||
          rd<Word>(model, 4u) == 0u)
        continue;
      const auto *const phys = rd<const Byte *>(model, 0x5aeu);
      if (!phys || track_len <= 0.0f)
        continue;
      const Index laps = grid ? read_cut_course_lap_count(grid, static_cast<Index>(lane)) : 0;
      const double progress = static_cast<double>(laps) +
                              static_cast<double>(rd<float>(phys, 0x3cu)) / static_cast<double>(track_len);
      if (!main_track_rules::excludes_pit_pose_00535000(phys) && progress > best_race) {
        best_race = progress;
        race_leader = static_cast<Index>(lane);
      }
      if (progress > best_all) {
        best_all = progress;
        all_leader = static_cast<Index>(lane);
      }
      if (rd<Byte>(model, 0x59bu) != 0u && progress > best_ai) {
        best_ai = progress;
        ai_leader = static_cast<Index>(lane);
      }
    }
    wr<Index>(self, 0x28u, race_leader);
    wr<Index>(self, 0x2cu, all_leader);
    wr<Index>(self, 0x30u, ai_leader);
  }
}

// Stock NR2003.exe 0053BDD0: StartupSession secondary tick (vtable[9]) —
// streams incremental lap summary packets (0x83, up to 12 laps/tick) and
// bulk lap history backfill packets (0x86) to every connected client.
void __fastcall session_tick2_0053bdd0(void *self, void *) {
  const double now = static_cast<double>(main_track_rules::race_clock_00509530());
  const double period = rd<double>(self, 0x14u);
  wr<double>(self, 0x1cu, now + ((period > 0.0) ? period : 1.0));

  auto *const grid = rd<network::RecordedGridView *>(self, 0x24u);
  if (!grid)
    return;
  const auto *const recs = reinterpret_cast<const nr::physics::ModelLapRecords *>(grid);
  const auto *const cells = rd<const Word *>(grid, 0x0cu);
  const Word shift = rd<Word>(grid, 8u);
  const Index cols = rd<Index>(grid, 4u);
  if (!cells || cols <= 0)
    return;

  std::uint8_t *ctx = nullptr;
  while (nr2003::network::next_state_context_005c2db0(&ctx)) {
    const Index client_idx = nr2003::network::context_index_005c2e10(ctx);
    if (client_idx < 0 || client_idx >= 48)
      continue;
    if (nr2003::network::context_state_005c2d40(ctx) != 2)
      continue;
    if (nr2003::core::game_server_record_state_00544d20(ctx) != 3)
      continue;
    if (static_cast<Byte>(nr2003::network::matching_context_transfer_005c37f0(ctx, 0x83u, nullptr)) != 0u)
      continue;
    if (static_cast<Byte>(nr2003::network::matching_context_transfer_005c37f0(ctx, 0x86u, nullptr)) != 0u)
      continue;

    Byte *const client_row = main_zero(0x00be1018u) + static_cast<Word>(client_idx) * 0x3ecu;
    Byte pkt[2u + 12u * 8u]{};
    Index count = 0;
    Index backfill_lane = -1;

    for (Word lane = 0; lane != 48u && count < 12; ++lane) {
      const Word bit = 1u << (lane & 31u);
      if ((rd<Word>(client_row, 0x19bu + (lane >> 5) * 4u) & bit) == 0u)
        continue;

      const auto *const model = static_cast<const Byte *>(
          nr::physics::get_model_record_004f5970(static_cast<Index>(lane)));
      if (!model)
        continue;
      if (rd<Byte>(model, 0x59bu) == 0u) {
        const auto *const mctx = rd<const std::uint8_t *>(model, 0x138fu);
        if (!nr2003::network::valid_context_005c2cf0(mctx) ||
            nr2003::network::context_state_005c2d40(mctx) != 2)
          continue;
      }

      const Index server_laps = read_cut_course_lap_count(recs, static_cast<Index>(lane));
      Index sent = rd<Index>(client_row, 0x09u + lane * 4u);
      if (sent == -1 && server_laps > 4) {
        sent = server_laps - 4;
        wr<Index>(client_row, 0x09u + lane * 4u, sent);
        wr<Index>(client_row, 0xc9u + lane * 4u, sent);
      }
      if (backfill_lane == -1 && rd<Index>(client_row, 0xc9u + lane * 4u) != -1)
        backfill_lane = static_cast<Index>(lane);

      for (Index cur = sent; cur < server_laps && count < 12; ++cur) {
        const Index lap = cur + 1;
        if (lap < 0 || lap >= cols)
          continue;
        const Word cell = cells[(lane << shift) + static_cast<Word>(lap)];
        const Word ticks = cell & 0x0fffffffu;
        const std::uint16_t meta = static_cast<std::uint16_t>(
            (lane & 0x7fu) |
            (((cell >> 28) & 1u) << 7) |
            (((cell >> 29) & 1u) << 8) |
            (((cell >> 30) & 1u) << 9) |
            (((cell >> 31) & 1u) << 10));
        Byte *const entry = pkt + 2u + static_cast<Word>(count) * 8u;
        wr<Word>(entry, 0u, ticks);
        wr<std::uint16_t>(entry, 4u, static_cast<std::uint16_t>(lap));
        wr<std::uint16_t>(entry, 6u, meta);
        ++count;
      }
    }

    if (count > 0) {
      const Byte sess_idx = static_cast<Byte>(nr2003::core::game_server_session_index_00509990() & 0x0fu);
      const Byte sess_mode = static_cast<Byte>(nr2003::core::game_server_session_mode_005099a0() & 0x0fu);
      pkt[0] = static_cast<Byte>(sess_idx | (sess_mode << 4));
      pkt[1] = static_cast<Byte>(count);
      if (nr2003::network::submit_context_transfer_005c38b0(
              ctx, 0x83u, 2u + static_cast<Word>(count) * 8u, pkt) != 0u) {
        for (Index i = 0; i < count; ++i) {
          const Byte *const entry = pkt + 2u + static_cast<Word>(i) * 8u;
          const Word entry_lane = static_cast<Word>(entry[6] & 0x7fu);
          const Word entry_lap = rd<std::uint16_t>(entry, 4u);
          if (entry_lane < 48u)
            wr<Index>(client_row, 0x09u + entry_lane * 4u, static_cast<Index>(entry_lap));
        }
      }
    } else if (backfill_lane != -1) {
      const Index count_words =
          rd<Index>(client_row, 0xc9u + static_cast<Word>(backfill_lane) * 4u) + 1;
      const Index avail = read_cut_course_lap_count(recs, backfill_lane) + 1;
      if (count_words > 0 && count_words <= avail && count_words <= cols && count_words <= 512) {
        Byte *const buf =
            static_cast<Byte *>(self) + 0x488u + static_cast<Word>(client_idx) * 0x804u;
        std::memcpy(buf + 4u,
                    cells + (static_cast<Word>(backfill_lane) << shift),
                    static_cast<std::size_t>(count_words) * 4u);
        const Byte sess_idx = static_cast<Byte>(nr2003::core::game_server_session_index_00509990() & 0x0fu);
        const Byte sess_mode = static_cast<Byte>(nr2003::core::game_server_session_mode_005099a0() & 0x0fu);
        buf[0] = static_cast<Byte>(backfill_lane);
        buf[1] = static_cast<Byte>(sess_idx | (sess_mode << 4));
        wr<std::uint16_t>(buf, 2u, static_cast<std::uint16_t>(count_words));
        if (nr2003::network::submit_external_transfer_005c3760(
                ctx, 0x86u, 4u + static_cast<Word>(count_words) * 4u, buf, 0u) != 0u) {
          wr<Index>(client_row, 0xc9u + static_cast<Word>(backfill_lane) * 4u, -1);
        }
      }
    }
  }
}

// Stock NR2003.exe 0041ADE0: StartupSession lap-crossing hook -> StartupTrackRules::00416940.
void __fastcall session_on_lane_crossed_0041ade0(void *, void *, Index lane) {
  main_track_rules::complete_track_rule_lane_00416940(
      main_track_rules::track_session_rules_00415210(), lane);
}

// ============================================================================
// 2. StartupTransferSimulation (Main 006ECCB0, object 0x007A6E28)
// ============================================================================

inline bool transfer_phase_active() {
  const Index ph = nr2003::core::game_server_phase_00544e60();
  if (ph < 2 || ph > 3)
    return false;
  if (ph == 2 && nr2003::core::game_server_phase_count_00544e90() < 1)
    return false;
  return true;
}

inline void clear_transfer_timer1(void *self, Word lane) {
  wr<double>(self, 0x434u + lane * 12u, -1.0);
  wr<Byte>(self, 0x8e0u + lane, 0u);
}

// Stock NR2003.exe 0053E970: init 48 lanes (vtable[0]).
void __fastcall transfer_init_0053e970(void *self, void *) {
  std::memset(static_cast<Byte *>(self) + 0x9d0u, 0, 48u);
  std::memset(static_cast<Byte *>(self) + 0xa00u, 0, 48u);
  std::memset(static_cast<Byte *>(self) + 0xa30u, 0, 48u);
  std::memset(static_cast<Byte *>(self) + 0xac0u, 0, 48u);
  for (Word i = 0; i != 48u; ++i) {
    auto *const model = nr::physics::get_model_record_004f5970(static_cast<Index>(i));
    auto *const ctx = model ? rd<std::uint8_t *>(model, 0x138fu) : nullptr;
    wr<Byte>(self, 0xa60u + i,
             (ctx != nullptr && nr2003::network::context_mode_005c2d20(ctx) == 1) ? 1u : 0u);
  }
  std::memset(static_cast<Byte *>(self) + 0xaf0u, 0xff, 48u * 6u);
}

// Stock NR2003.exe 0053E9E0: trim outer record bank (vtable[1]).
void __fastcall transfer_shutdown_0053e9e0(void *, void *) {
  auto *const bg = static_cast<std::uint8_t *>(nr2003::core::server_background_interface_00538b20());
  if (bg != nullptr)
    nr2003::network::trim_outer_record_bank_00540bc0(bg, nullptr, 1);
}

// Stock NR2003.exe 0053ECD0: reset single lane (vtable[4]).
void __fastcall transfer_reset_lane_0053ecd0(void *self, void *, Word lane) {
  if (lane >= 48u)
    return;
  wr<double>(self, 0x434u + lane * 12u, -1.0);
  wr<double>(self, 0x674u + lane * 12u, -1.0);
  wr<Byte>(self, 0x8e0u + lane, 0u);
  wr<Word>(self, 0x910u + lane * 4u, 0u);
  wr<Byte>(self, 0xa30u + lane, 0u);
  wr<Byte>(self, 0xac0u + lane, 0u);

  auto *const model = nr::physics::get_model_record_004f5970(static_cast<Index>(lane));
  wr<Byte>(self, 0xa90u + lane, model ? rd<Byte>(model, 0x1232u) : 0u);

  auto *const prep = reinterpret_cast<main_game_rules_ext::ModelPrepareAccess *>(
      nr::physics::model_interface_00538ab0());
  const Index rank = prep ? prep->rank_0053a580(lane) : 0x7fffffff;
  const bool valid_pit = (rank != 0x7ffffffe && rank != 0x7fffffff);
  const Word byte_off = lane >> 3;
  const Byte bit = static_cast<Byte>(1u << (lane & 7u));
  for (Word c = 0; c != 48u; ++c) {
    auto &mask = static_cast<Byte *>(self)[0xaf0u + c * 6u + byte_off];
    if (valid_pit)
      mask &= static_cast<Byte>(~bit);
    else
      mask |= bit;
  }

  Byte has_spawn = 1u;
  if (nr::physics::race_mode_005099b0() == 7) {
    const Index grid_slot = prep ? prep->find_row_0053a590(lane) : -1;
    const bool damaged =
        model && nr2003::core::damage_packet_state_00547f90(model + 0x1327u) != 0u;
    if (grid_slot == -1 || damaged)
      has_spawn = 0u;
  }
  wr<Byte>(self, 0x8b0u + lane, has_spawn);
}

// Stock NR2003.exe 0053EDF0 / 0053EE60: reset sync + lane (vtable[5] & [6]).
void __fastcall transfer_reset_client_0053edf0(void *self, void *, Word lane) {
  if (lane >= 48u)
    return;
  wr<Byte>(self, 0x9d0u + lane, 0u);
  wr<Byte>(self, 0xa00u + lane, 0u);
  auto *const model = nr::physics::get_model_record_004f5970(static_cast<Index>(lane));
  auto *const ctx = model ? rd<std::uint8_t *>(model, 0x138fu) : nullptr;
  wr<Byte>(self, 0xa60u + lane,
           (ctx != nullptr && nr2003::network::context_mode_005c2d20(ctx) == 1) ? 1u : 0u);
  auto *const vtbl = rd<void *const *>(self, 0u);
  using ResetLaneFn = void(__thiscall *)(void *, Word);
  reinterpret_cast<ResetLaneFn>(vtbl[4])(self, lane);
}

// Stock NR2003.exe 0053EC80: StartupTransferSimulation reset (vtable[2]).
void __fastcall transfer_reset_0053ec80(void *self, void *) {
  wr<double>(self, 0x04u, 0.15);
  wr<double>(self, 0x0cu, 0.0);
  wr<double>(self, 0x14u, 0.15);
  wr<double>(self, 0x1cu, 0.0);
  wr<Word>(self, 0x42cu, 0x429fd8e2u);
  auto *const vtbl = rd<void *const *>(self, 0u);
  using ResetLaneFn = void(__thiscall *)(void *, Word);
  for (Word i = 0; i != 48u; ++i)
    reinterpret_cast<ResetLaneFn>(vtbl[4])(self, i);
}

// Stock NR2003.exe 0053F8E0: tick1 idle/rule eject timers (vtable[8]).
void __fastcall transfer_tick1_0053f8e0(void *self, void *) {
  const double now = static_cast<double>(main_track_rules::race_clock_00509530());
  const double period = rd<double>(self, 0x04u);
  wr<double>(self, 0x0cu, now + ((period > 0.0) ? period : 0.15));

  for (Word i = 0; i != 48u; ++i) {
    auto *const model = nr::physics::get_model_record_004f5970(static_cast<Index>(i));
    if (!model || rd<Word>(model, 4u) == 0u || model == nr::physics::selected_model_00760b38)
      continue;
    const double t1 = rd<double>(self, 0x434u + i * 12u);
    const double t2 = rd<double>(self, 0x674u + i * 12u);
    if ((t1 >= 0.0 && now >= t1) || (t2 >= 0.0 && now >= t2)) {
      wr<Byte>(self, 0x8e0u + i, 1u);
      wr<Word>(self, 0x910u + i * 4u, 0u);
      wr<double>(self, 0x434u + i * 12u, -1.0);
      wr<double>(self, 0x674u + i * 12u, -1.0);
    }
  }
}

// Stock NR2003.exe 0053F020: tick2 eject (0xC8) & spawn/pit/tow pose (0xC9) delivery (vtable[9]).
void __fastcall transfer_tick2_0053f020(void *self, void *) {
  const double now = static_cast<double>(main_track_rules::race_clock_00509530());
  const double period = rd<double>(self, 0x14u);
  wr<double>(self, 0x1cu, now + ((period > 0.0) ? period : 0.15));

  auto *const prep = reinterpret_cast<main_game_rules_ext::ModelPrepareAccess *>(
      nr::physics::model_interface_00538ab0());
  auto send_model_pkt = [](const Byte *model, std::uint8_t type, Word size, const void *pkt) {
    auto *const ctx = model ? rd<std::uint8_t *>(model, 0x138fu) : nullptr;
    if (!ctx)
      return;
    if (static_cast<Byte>(nr2003::network::matching_context_transfer_005c37f0(ctx, type, nullptr)) != 0u)
      return;
    nr2003::network::submit_context_transfer_005c38b0(ctx, type, size, pkt);
  };
  for (Word i = 0; i != 48u; ++i) {
    auto *const model = nr::physics::get_model_record_004f5970(static_cast<Index>(i));
    if (!model)
      continue;
    if (rd<Byte>(model, 0x59au) != 0u && rd<Byte>(self, 0x8e0u + i) != 0u) {
      send_model_pkt(model, 0xc8u, 0u, nullptr);
      wr<Byte>(self, 0x8e0u + i, 0u);
    }
    const Word state = rd<Word>(self, 0x910u + i * 4u);
    if (state == 2u || state == 3u) {
      float pose[3] = {-500.0f, -500.0f, -500.0f};
      const Index pit_idx = prep ? prep->rank_0053a580(i) : -1;
      if (pit_idx >= 0) {
        if (const float *const p = nr::physics::pit_lane_map_00bdbd98.entry_00536280(pit_idx)) {
          pose[0] = p[0];
          pose[1] = p[1];
          pose[2] = p[2];
        }
      }
      send_model_pkt(model, 0xc9u, sizeof(pose), pose);
      if (state == 3u)
        wr<Byte>(self, 0xac0u + i, 1u);
      wr<Word>(self, 0x910u + i * 4u, 0u);
    }
  }
}

// Stock NR2003.exe 0053E9F0: set 0x44 payload length & mark all 48 lanes dirty (vtable[11]).
void __fastcall transfer_set_payload_len_0053e9f0(void *self, void *, Word len) {
  wr<Word>(self, 0x224u, len);
  std::memset(static_cast<Byte *>(self) + 0xa00u, 0, 48u);
}

// Stock NR2003.exe 0041AE00 -> 0053EA10: 0xCC join/aux reset (vtable[12]).
void __fastcall transfer_cmd_cc_0041ae00(void *self, void *, Index lane) {
  if (lane < 0 || lane >= 48)
    return;
  if (transfer_phase_active()) {
    const auto idx = static_cast<Word>(lane);
    auto *const aux = main_zero(0x00b32e20u) + idx * 0x32cu;
    nr::physics::initialize_model_aux_0059fa90(aux);
    wr<Word>(aux, 0x270u, idx);
    clear_transfer_timer1(self, idx);
    auto *const rules = nr::physics::race_interface_00538ae0();
    if (rules != nullptr) {
      auto *const rvt = rd<void *const *>(rules, 0u);
      using LaneFn = void(__thiscall *)(void *, Word);
      reinterpret_cast<LaneFn>(rvt[6])(rules, idx);
    }
    session_reset_lane_0053b490(nr2003::core::server_session_interface_00538ac0(), nullptr, idx);
  }
  wr<Word>(self, 0x910u + static_cast<Word>(lane) * 4u, 1u);
}

// Stock NR2003.exe 0041AE20 -> 0053EAA0: 0xCD Return to Pit (vtable[13]).
void __fastcall transfer_cmd_cd_0041ae20(void *self, void *, Index lane) {
  if (lane < 0 || lane >= 48)
    return;
  const auto idx = static_cast<Word>(lane);
  if (transfer_phase_active()) {
    clear_transfer_timer1(self, idx);
    wr<Word>(self, 0x910u + idx * 4u, 2u);
    auto *const rules = nr::physics::race_interface_00538ae0();
    if (rules != nullptr) {
      auto *const rvt = rd<void *const *>(rules, 0u);
      using LaneFn = void(__thiscall *)(void *, Word);
      reinterpret_cast<LaneFn>(rvt[6])(rules, idx);
    }
    session_reset_lane_0053b490(nr2003::core::server_session_interface_00538ac0(), nullptr, idx);
  }
  wr<Word>(self, 0x910u + idx * 4u, 2u);
}

// Stock NR2003.exe 0041AE40 -> 0053EB20: 0xCE Call Tow Truck (vtable[14]).
void __fastcall transfer_cmd_ce_0041ae40(void *self, void *, Index lane) {
  if (lane < 0 || lane >= 48)
    return;
  const auto idx = static_cast<Word>(lane);
  if (transfer_phase_active()) {
    clear_transfer_timer1(self, idx);
    wr<Word>(self, 0x910u + idx * 4u, 3u);
    auto *const rules = nr::physics::race_interface_00538ae0();
    if (rules != nullptr) {
      auto *const rvt = rd<void *const *>(rules, 0u);
      using LaneFn = void(__thiscall *)(void *, Word);
      reinterpret_cast<LaneFn>(rvt[6])(rules, idx);
      reinterpret_cast<LaneFn>(rvt[15])(rules, idx);
    }
    session_reset_lane_0053b490(nr2003::core::server_session_interface_00538ac0(), nullptr, idx);
    if (rules != nullptr) {
      wr<Byte>(rules, 0x3ef0u + idx, 1u);
      wr<Byte>(rules, 0x3f20u + idx, 1u);
    }
  }
  wr<Word>(self, 0x910u + idx * 4u, 3u);
}

// Stock NR2003.exe 0041AE60 -> 0053EBC0: 0xCF transfer complete (vtable[15]).
void __fastcall transfer_cmd_cf_0041ae60(void *self, void *, Index lane,
                                         const Byte *payload) {
  if (lane < 0 || lane >= 48 || !transfer_phase_active())
    return;
  const auto idx = static_cast<Word>(lane);
  if (rd<Byte>(self, 0xac0u + idx) == 0u)
    return;
  wr<Byte>(self, 0xac0u + idx, 0u);
  auto *const sess = nr2003::core::server_session_interface_00538ac0();
  if (sess != nullptr)
    wr<Byte>(sess, 0x398u + idx, 0u);
  auto *const rules = nr::physics::race_interface_00538ae0();
  if (rules != nullptr) {
    auto *const rvt = rd<void *const *>(rules, 0u);
    using LaneFn = void(__thiscall *)(void *, Word);
    reinterpret_cast<LaneFn>(rvt[15])(rules, idx);
    wr<Byte>(rules, 0x3ef0u + idx, 1u);
    wr<Byte>(rules, 0x3f20u + idx, 1u);
  }
  if (!payload || *payload == 0u)
    return;
  if (sess != nullptr) {
    const double now = static_cast<double>(main_track_rules::race_clock_00509530());
    session_record_lane_lap_0053ba20(sess, lane, now);
    auto *const svt = rd<void *const *>(sess, 0u);
    using CrossedFn = void(__thiscall *)(void *, Index);
    reinterpret_cast<CrossedFn>(svt[12])(sess, lane);
    wr<Byte>(sess, 0x278u + idx, 1u);
  }
}

// ============================================================================
// 3. Client Lap Receiver (Main 006ECDCC, object 0x0076B140)
// ============================================================================

// Stock NR2003.exe 0053C200: reset client lap receiver (vtable[2]).
void __fastcall client_lap_reset_0053c200(void *self, void *) {
  std::memset(static_cast<Byte *>(self) + 0x04u, 0, 0x20u);
  auto *const bg_first = nr2003::core::background_first_object_00538b00();
  network::RecordedGridView *grid = nullptr;
  if (bg_first != nullptr) {
    auto *const vt = rd<void *const *>(bg_first, 0u);
    using GetGridFn = network::RecordedGridView *(__thiscall *)(void *);
    grid = reinterpret_cast<GetGridFn>(vt[12])(bg_first);
  }
  wr<network::RecordedGridView *>(self, 0x24u, grid);
  if (grid != nullptr)
    grid->clear_00543410();
  for (Word i = 0; i != 48u; ++i)
    wr<Index>(self, 0x28u + i * 4u, -1);
}

// Stock NR2003.exe 0053C250: clear row on client lap receiver (vtable[4]).
void __fastcall client_lap_clear_row_0053c250(void *self, void *, Word lane) {
  auto *const grid = rd<network::RecordedGridView *>(self, 0x24u);
  if (grid != nullptr)
    grid_clear_row_00543440(grid, lane);
}

// Stock NR2003.exe 0053C260: forward slot 5 -> slot 4.
void __fastcall client_lap_forward_0053c260(void *self, void *, Word lane) {
  auto *const vt = rd<void *const *>(self, 0u);
  using ClearFn = void(__thiscall *)(void *, Word);
  reinterpret_cast<ClearFn>(vt[4])(self, lane);
}

// Stock NR2003.exe 0053C400: client qual skip-first predicate (vtable[11]).
std::uint32_t __fastcall client_lap_qual_skip_0053c400(void *, void *) {
  if (background_session_kind() != 5)
    return 0u;
  const float track_len = nr::physics::track_length_00516e1a();
  const float *const pit0 = nr::physics::pit_lane_map_00bdbd98.entry_00536280(0);
  if (!pit0)
    return 0u;
  return (track_len * 0.75f >= *pit0) ? 1u : 0u;
}

// ============================================================================
// 4. Player Damage & Pit-Repair Monitor (Main 006ECE88, object 0x007A6998)
// ============================================================================

// Stock NR2003.exe 005351A0: compare two packed damage/rule slot words (kind in low nibble, amount in bits 4..15).
inline bool damage_slot_greater_005351a0(Word lhs, Word rhs) {
  const Word lk = lhs & 0x0fu;
  const Word rk = rhs & 0x0fu;
  if (lk > rk)
    return true;
  if (lk < rk)
    return false;
  return (lhs & 0xfff0u) > (rhs & 0xfff0u);
}

// Stock NR2003.exe 0053E310: scan the 32 slots (+0x20..+0xa0) for the highest-priority active entry.
inline Index damage_monitor_select_slot_0053e310(const void *self) {
  Word best_val = 0u;
  Index best_idx = -1;
  for (Index i = -1; i < 32; ++i) {
    const Word off = 0x24u + static_cast<Word>(i) * 4u;
    const Word v = rd<Word>(self, off);
    if ((rd<Byte>(self, off + 2u) & 1u) == 0u && damage_slot_greater_005351a0(v, best_val)) {
      best_val = v;
      best_idx = i;
    }
  }
  return best_idx;
}

// Stock NR2003.exe 0041AF10 + 0053E250: reset damage/pit-repair monitor (vtable[2]).
void __fastcall damage_monitor_reset_0041af10(void *self, void *) {
  wr<double>(self, 0x04u, 0.5);
  wr<double>(self, 0x0cu, 0.0);
  wr<double>(self, 0x14u, 0.0);
  wr<double>(self, 0x1cu, 0.0);
  wr<Word>(self, 0x1a4u, 0u);
  wr<Word>(self, 0x2a8u, 0u);
  for (Word i = 0; i < 32u; ++i)
    wr<Word>(self, 0x24u + i * 4u, 0u);
  wr<Byte>(self, 0x2acu, 0u);
  wr<Byte>(self, 0x2adu, 0u);
  wr<Byte>(self, 0x2aeu, 0u);
  wr<double>(self, 0x2afu, 0.0);
  wr<double>(self, 0x2b7u, 0.0);
  wr<Byte>(self, 0x2bfu, 1u);
  wr<Byte>(self, 0x2c0u, 0u);
}

// Stock NR2003.exe 0041AFA0 + 0053E2B0: periodic damage & pit-repair time tick (vtable[8]).
void __fastcall damage_monitor_tick_0041afa0(void *self, void *) {
  // Base 0053E2B0: advance timer (+0x0c) and update in_pit flag (+0x2ad).
  const double now = static_cast<double>(environment_clock_0041b420(nullptr));
  const double period = rd<double>(self, 0x04u);
  wr<double>(self, 0x0cu, now + ((period > 0.0) ? period : 0.5));

  Byte in_pit = 0u;
  const Index sel = main_selected_model_0055ab00();
  if (sel >= 0 && sel < 48) {
    if (const auto *const model = nr2003::core::server_model_interface_00562f70(static_cast<Word>(sel))) {
      if (rd<Word>(model, 4u) != 0u) {
        if (const auto *const phys = rd<const void *>(model, 0x5aeu)) {
          in_pit = nr::physics::pit_lane_map_00bdbd98.find_directional_segment_005365c0(phys, nullptr);
        }
      }
    }
  }
  wr<Byte>(self, 0x2adu, in_pit);

  // Query [0xBDB9D8] vtable[+0x10] (optional repair time + can_fix) and vtable[+0x14] (required repair time).
  auto query_repair_times = [&]() {
    auto *const mgr = rd<void *>(main_zero(0x00bdb9d8u), 0u);
    if (!mgr)
      return;
    auto *const mvt = rd<void *const *>(mgr, 0u);
    if (!mvt)
      return;
    auto *const slots = static_cast<Byte *>(self) + 0x24u;
    if (mvt[4]) {
      using OptTimeFn = long double(__thiscall *)(void *, void *, Word, Byte *);
      const double opt_t = static_cast<double>(
          reinterpret_cast<OptTimeFn>(mvt[4])(mgr, slots, 0x20u, static_cast<Byte *>(self) + 0x2bfu));
      wr<double>(self, 0x2afu, opt_t);
    }
    if (mvt[5]) {
      using ReqTimeFn = long double(__thiscall *)(void *, void *, Word);
      const double req_t = static_cast<double>(
          reinterpret_cast<ReqTimeFn>(mvt[5])(mgr, slots, 0x20u));
      wr<double>(self, 0x2b7u, req_t);
    }
  };

  // Stock 0041AFAA..0041B00D: drain cleared-slot queue (+0x2a8 / +0x1a8).
  Index cleared_cnt = rd<Index>(self, 0x2a8u);
  if (cleared_cnt > 0) {
    --cleared_cnt;
    wr<Index>(self, 0x2a8u, cleared_cnt);
    const Word slot_idx = rd<Word>(self, 0x1a8u + static_cast<Word>(cleared_cnt) * 4u);
    if (slot_idx < 32u && (rd<Byte>(self, 0x26u + slot_idx * 4u) & 1u) != 0u) {
      query_repair_times();
    }
  }

  // Stock 0041B043..0041B28C: process active-slot queue (+0x1a4 / +0xa4) or fall back to 0053E310.
  Index active_cnt = rd<Index>(self, 0x1a4u);
  if (active_cnt > 0) {
    --active_cnt;
    wr<Index>(self, 0x1a4u, active_cnt);
    const Index slot_idx = rd<Index>(self, 0xa4u + static_cast<Word>(active_cnt) * 4u);
    if (slot_idx >= 0 && slot_idx < 32) {
      const Word kind = rd<Word>(self, 0x24u + static_cast<Word>(slot_idx) * 4u) & 0x0fu;
      bool unfixable = false;
      if (kind == 3u || kind == 4u || kind == 5u) {
        query_repair_times();
      } else if (kind == 6u) {
        if ((rd<Byte>(self, 0x26u + static_cast<Word>(slot_idx) * 4u) & 1u) == 0u)
          query_repair_times();
      } else if (kind == 7u) {
        query_repair_times();
        const double opt_t = rd<double>(self, 0x2afu);
        const double req_t = rd<double>(self, 0x2b7u);
        if (opt_t <= 0.001 && req_t <= 0.001)
          unfixable = true;
      }
      wr<Byte>(self, 0x2c0u, unfixable ? 1u : 0u);
      return;
    }
  }

  if (damage_monitor_select_slot_0053e310(self) == -1) {
    wr<Byte>(self, 0x2bfu, 1u);
    wr<double>(self, 0x2afu, 0.0);
    wr<double>(self, 0x2b7u, 0.0);
    wr<Byte>(self, 0x2c0u, 0u);
  } else {
    query_repair_times();
  }
}

// Stock NR2003.exe 0041B340 + 0053E460: finish/cancel pit repair (vtable[11]).
void __fastcall damage_monitor_end_repair_0041b340(void *self, void *, Word, Word is_starting) {
  if (!is_starting) {
    wr<Byte>(self, 0x2aeu, 0u);
    // Stock 0053E460: send 0xD0 pit-repair-complete transfer packet (8-byte timestamp + 2-byte car index).
    auto *const ctx = rd<Byte *>(main_zero(0x00c08194u), 0u);
    if (ctx != nullptr) {
      Byte payload[10]{};
      const double now = static_cast<double>(environment_clock_0041b420(nullptr));
      const auto sel = static_cast<std::uint16_t>(main_selected_model_0055ab00());
      std::memcpy(payload, &now, 8u);
      std::memcpy(payload + 8u, &sel, 2u);
      nr2003::network::submit_context_transfer_005c38b0(ctx, 0xd0u, 10u, payload);
    }
  }
}

// Stock NR2003.exe 0041B330: begin pit repair (vtable[12]).
void __fastcall damage_monitor_begin_repair_0041b330(void *self, void *) {
  wr<Byte>(self, 0x2aeu, 1u);
}

// Stock NR2003.exe 0053E4A0: query is_repairing (vtable[13]).
std::uint8_t __fastcall damage_monitor_is_repairing_0053e4a0(void *self, void *) {
  return rd<Byte>(self, 0x2aeu);
}

// Stock NR2003.exe 0041AF50: query pit repair duration & can_fix flag (vtable[14]).
long double __fastcall damage_monitor_repair_time_0041af50(void *self, void *, Byte *out_flag) {
  const Index sel = main_selected_model_0055ab00();
  const auto *const cli_race = reinterpret_cast<const Byte *>(nr2003::network::client_race_interface_00538b30());
  const bool want_optional =
      (cli_race != nullptr && sel >= 0 && sel < 48 && (rd<Byte>(cli_race, 0x137u + static_cast<Word>(sel)) & 4u) != 0u);
  if (want_optional) {
    if (out_flag)
      *out_flag = rd<Byte>(self, 0x2bfu);
    return static_cast<long double>(rd<double>(self, 0x2afu));
  }
  if (out_flag)
    *out_flag = 1u;
  return static_cast<long double>(rd<double>(self, 0x2b7u));
}

// ============================================================================
// 5. Trackside Flaggers (Main 006ECF08 / 006ECF38 / 006ECF68 / 006ECF98)
// ============================================================================

// Stock NR2003.exe 0053CE60: shared flagger reset (vtable[2]).
void __fastcall flagger_reset_0053ce60(void *self, void *) {
  reinterpret_cast<main_game_rules_ext::SessionResetTimerRow *>(self)->reset_timing_0053c5c0();
  wr<double>(self, 0x04u, 0.5);
  wr<double>(self, 0x0cu, 0.0);
  wr<float>(self, 0x97u, static_cast<float>(rd<Index>(self, 0x3bu)));
  wr<double>(self, 0x8fu, -1.0);
}

// Stock NR2003.exe 0053DE30: Stop/Go Man init (006ECF08[0]).
void __fastcall stop_go_flagger_init_0053de30(void *self, void *) {
  for (Index i = 0; i != 8; ++i)
    wr<Word>(self, 0x3bu + static_cast<Word>(i) * 4u,
             nr::physics::stop_go_flagger_action_00412c80(i));
}

// Stock NR2003.exe 0053DE50: Stop/Go Man tick (006ECF08[8]).
void __fastcall stop_go_flagger_tick_0053de50(void *self, void *) {
  const double now = static_cast<double>(environment_clock_0041b420(nullptr));
  const double period = rd<double>(self, 0x04u);
  wr<double>(self, 0x0cu, now + ((period > 0.0) ? period : 0.5));
  const auto *const cli_race = reinterpret_cast<const Byte *>(nr2003::network::client_race_interface_00538b30());
  if (!cli_race)
    return;
  const Word idx = rd<Word>(self, 0x24u);
  const double deadline = rd<double>(cli_race, 0xffu + idx * 12u);
  auto mask = rd<Word>(self, 0x2cu);
  if (deadline < 0.0 || (deadline - now) <= -1.0) {
    mask = (mask | 0x10u) & ~0x04u;
  } else if ((deadline - now) >= 1.0) {
    mask = (mask | 0x04u) & ~0x10u;
  } else {
    mask &= ~(0x04u | 0x10u);
    wr<float>(self, 0x97u, static_cast<float>(rd<Index>(self, 0x4bu)));
  }
  wr<Word>(self, 0x2cu, mask);
}

// Stock NR2003.exe 0053DFF0: Pit Flagger init (006ECF38[0]).
void __fastcall pit_flagger_init_0053dff0(void *self, void *) {
  for (Index i = 0; i != 6; ++i)
    wr<Word>(self, 0x3bu + static_cast<Word>(i) * 4u,
             nr::physics::pit_flagger_action_00412ca0(i));
}

// Stock NR2003.exe 0053E010: Pit Flagger tick (006ECF38[8]).
void __fastcall pit_flagger_tick_0053e010(void *self, void *) {
  const double now = static_cast<double>(environment_clock_0041b420(nullptr));
  const double period = rd<double>(self, 0x04u);
  wr<double>(self, 0x0cu, now + ((period > 0.0) ? period : 0.5));
  const auto *const cli_race = reinterpret_cast<const Byte *>(nr2003::network::client_race_interface_00538b30());
  if (!cli_race)
    return;
  const Word idx = rd<Word>(self, 0x24u);
  const double deadline = rd<double>(cli_race, 0x117u + idx * 12u);
  auto mask = rd<Word>(self, 0x2cu);
  if (deadline < 0.0 || (deadline - now) <= -1.0) {
    mask = (mask | 0x04u) & ~0x10u;
  } else if ((deadline - now) >= 1.0) {
    mask = (mask | 0x10u) & ~0x04u;
  } else {
    mask &= ~(0x04u | 0x10u);
  }
  wr<Word>(self, 0x2cu, mask);
}

// Stock NR2003.exe 0053CEE0: Corner Flagger tick (006ECF68[8]).
void __fastcall corner_flagger_tick_0053cee0(void *self, void *) {
  const double now = static_cast<double>(environment_clock_0041b420(nullptr));
  const double period = rd<double>(self, 0x04u);
  wr<double>(self, 0x0cu, now + ((period > 0.0) ? period : 0.5));
  Word mask = rd<Word>(self, 0x36u);
  if (rd<Word>(self, 0x28u) == 2u) {
    auto *const cli_race = nr2003::network::client_race_interface_00538b30();
    if (cli_race != nullptr) {
      auto *const rvt = rd<void *const *>(cli_race, 0u);
      using QueryFn = std::uint32_t(__thiscall *)(void *);
      if (reinterpret_cast<QueryFn>(rvt[13])(cli_race) == 1u)
        mask |= 0x08u;
    }
  }
  wr<Word>(self, 0x2cu, mask);
}

// Stock NR2003.exe 0053E190: Master/Pit-Status Flagger tick (006ECF98[8]).
void __fastcall master_flagger_tick_0053e190(void *self, void *) {
  const double now = static_cast<double>(environment_clock_0041b420(nullptr));
  const double period = rd<double>(self, 0x04u);
  wr<double>(self, 0x0cu, now + ((period > 0.0) ? period : 0.5));
  const auto *const cli_race = reinterpret_cast<const Byte *>(nr2003::network::client_race_interface_00538b30());
  if (!cli_race)
    return;
  const Word src = rd<Word>(cli_race, 0x2cu);
  Word dst = 0x04u;
  if ((src & 0x200u) != 0u)
    dst = 0x200u;
  else if ((src & (0x08u | 0x100u)) != 0u)
    dst = 0x08u;
  wr<Word>(self, 0x2cu, dst);
}

// Stock NR2003.exe 005355D0: SessionResults reset tail (clear 0xBDB9D0 + reset 0xBDB5E0).
inline void session_results_reset_tail_005355d0() {
  *main_zero(0x00bdb9d0u) = 0u;
  auto *const buf = main_zero(0x00bdb5e0u);
  for (Word i = 0; i != 125u; ++i) {
    const Word off = i * 8u;
    wr<Word>(buf, off, rd<Word>(buf, off) & 0xfffc0000u);
    wr<std::uint16_t>(buf, off + 4u, static_cast<std::uint16_t>((rd<std::uint16_t>(buf, off + 4u) & 0xc01fu) | 0x1fu));
    wr<Byte>(buf, off + 6u, 0xffu);
  }
  wr<Word>(buf, 0x3e8u, 0u);
  wr<Word>(buf, 0x3ecu, 0u);
}

} // namespace main_game_rules
#endif // !defined(NR2003_BUILD_SERVER_INITIALIZERS)
