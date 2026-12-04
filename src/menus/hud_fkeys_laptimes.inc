// ============================================================================
// HUD Laptimes, Replay Standings ('S' Key), Relative Mode & F1-F10 Black Box
//
// Stock NR2003.exe addresses:
//   - Weekend Tab 1 Laps (tblLapTimes / btnMDSortByTime): 0048C850..0048CE80
//   - Weekend Tab 2 Standings (tblResults):               004E2B90 / 0048E190..0048E4E0
//   - Full Replay HUD bars (FocusCar*, ValueLastLap...):  00478800..00479610
//   - Full Replay Standings/FastestLap/LapInfo ('S' key): 004BF870 (008B99A0),
//       Standings  008D04A8 (vtable 006F1CC8, 004BDD00..004BE830)
//       FastestLap 008D05C8 (vtable 006F1CE8, 004BE840..004BF0C0)
//       LapInfo    008D0834 (vtable 006F1D08, 004BF0D0..004BF5F0)
//   - Black Box Manager (blackboxbot, F1..F10):           00462890..00462C00
//       F1  Race/Lap Info:            0045C2A0..0045D8DF
//       F2  Standings & Relative:     0045D8E0..0045F0D8 (color 0045EF10/0045F080)
//       F3  Fuel:                     0045F100..0045F9C0
//       F4  Tire Temperatures:        0045F9C0..0045FEF0
//       F5  Tire Pressures/Wear/Chg:  0045FEF0..00460B90
//       F6  Wedge / Cross Weight:     00460B90..00461040
//       F7  Track Bar:                00461040..004613A0
//       F8  Grille Tape:              004613A0..00461700
//       F9  Crew Chief / Arcade:      00461700..004621C0
//       F10 Pit Stop Summary:         004621D0..00462880
//   - Pit Stop Command Ring Submit:                       005711E0 (00C6F868/00C68038)
//   - SessionResults (007BF3F0) & RecordedGridView:       00539860 / 00543880 / 005443C0
//   - Replay Grid (00E56D28) & Replay Results (00E6F86C)
// ============================================================================

namespace hud_fkeys_detail {

// Helper to resolve static arena addresses consistently across low/high TUs.
inline std::uint8_t *hud_cell(std::uint32_t va) {
#if defined(NR2003_HUD_WEEKEND_PART)
  return static_cast<std::uint8_t *>(cell(va));
#else
  return arena_cell(va);
#endif
}

template <typename T>
inline T hud_read(const void *base, std::size_t offset) {
  T val{};
  std::memcpy(&val, static_cast<const std::uint8_t *>(base) + offset, sizeof(T));
  return val;
}

template <typename T>
inline void hud_write(void *base, std::size_t offset, T val) {
  std::memcpy(static_cast<std::uint8_t *>(base) + offset, &val, sizeof(T));
}

// Stock NR2003.exe 006ED098: RecordedGridView tick scale = 0.001 seconds/tick.
constexpr double kHudGridTickSec = 0.001;

// Stock NR2003.exe 00434CF0: format lap time as m:ss.ttt (>= 60s) or ss.ttt.
inline void hud_format_lap_time(char *out, std::size_t cap, double sec) {
  if (!out || cap == 0)
    return;
  if (!(sec > 0.001 && sec < 36000.0)) {
    std::snprintf(out, cap, "--.--");
    return;
  }
  if (sec >= 60.0) {
    const int mins = static_cast<int>(sec / 60.0);
    const double rem = sec - static_cast<double>(mins) * 60.0;
    std::snprintf(out, cap, "%d:%06.3f", mins, rem);
  } else {
    std::snprintf(out, cap, "%.3f", sec);
  }
}

// Stock NR2003.exe 00434CF0 / 00435150 / 00443140: format lap time or speed.
inline void hud_format_lap_or_speed(char *out, std::size_t cap, double sec,
                                    float track_len_m, bool show_speed,
                                    bool metric) {
  if (!out || cap == 0)
    return;
  if (!(sec > 0.001 && sec < 36000.0)) {
    std::snprintf(out, cap, "--.--");
    return;
  }
  if (show_speed && track_len_m > 10.0f) {
    const double spd = (static_cast<double>(track_len_m) / sec) *
                       (metric ? 3.6 : 2.2369362920544);
    std::snprintf(out, cap, "%.3f", spd);
  } else {
    hud_format_lap_time(out, cap, sec);
  }
}

// Stock NR2003.exe 00434B40: format session clock as h:mm:ss or mm:ss.
inline void hud_format_clock(char *out, std::size_t cap, double sec) {
  if (!out || cap == 0)
    return;
  if (sec < 0.0)
    sec = 0.0;
  const int total = static_cast<int>(sec);
  const int hrs = total / 3600;
  const int mins = (total % 3600) / 60;
  const int secs = total % 60;
  if (hrs > 0)
    std::snprintf(out, cap, "%d:%02d:%02d", hrs, mins, secs);
  else
    std::snprintf(out, cap, "%02d:%02d", mins, secs);
}

inline void hud_format_car_num(char *out, std::size_t cap,
                               std::uint32_t encoded_num,
                               std::int32_t fallback_slot) {
  if (encoded_num < 1000u)
    std::snprintf(out, cap, "%u", encoded_num);
  else if (encoded_num < 2000u)
    std::snprintf(out, cap, "%01u", encoded_num % 1000u);
  else if (encoded_num < 3000u)
    std::snprintf(out, cap, "%02u", encoded_num % 1000u);
  else if (encoded_num < 4000u)
    std::snprintf(out, cap, "%03u", encoded_num % 1000u);
  else
    std::snprintf(out, cap, "%d", fallback_slot + 1);
}

inline void hud_format_driver_info(std::int32_t slot, std::int32_t player_slot,
                                   char *num_out, std::size_t num_cap,
                                   char *name_out, std::size_t name_cap,
                                   bool short_name) {
  const auto *const records = hud_cell(0x00c72730u);
  const std::uint8_t *const rec =
      (slot >= 0 && slot < 48)
          ? (records + static_cast<std::size_t>(slot) * 0xceu)
          : nullptr;
  if (rec && rec[0x00] != 0u) {
    const auto encoded_num = hud_read<std::uint32_t>(rec, 0xa3u);
    hud_format_car_num(num_out, num_cap, encoded_num, slot);
    const char *const first = reinterpret_cast<const char *>(rec + 0x07);
    const char *const last = reinterpret_cast<const char *>(rec + 0x17);
    const char *const alt = reinterpret_cast<const char *>(rec + 0x2b);
    if (alt[0] != '\0') {
      std::snprintf(name_out, name_cap, "%.31s", alt);
    } else if (short_name && first[0] != '\0' && last[0] != '\0') {
      std::snprintf(name_out, name_cap, "%c %s", first[0], last);
    } else if (first[0] != '\0' && last[0] != '\0') {
      std::snprintf(name_out, name_cap, "%.15s %.19s", first, last);
    } else if (last[0] != '\0') {
      std::snprintf(name_out, name_cap, "%.19s", last);
    } else if (first[0] != '\0') {
      std::snprintf(name_out, name_cap, "%.15s", first);
    } else if (slot == player_slot) {
      std::snprintf(name_out, name_cap, "Player");
    } else {
      std::snprintf(name_out, name_cap, "Driver #%d", slot + 1);
    }
    // Stock NR2003.exe 0045E896..0045E91E: F2/short driver names cap at 19 chars (0x13).
    if (short_name && name_cap > 20u)
      name_out[19] = '\0';
  } else if (slot == player_slot) {
    std::snprintf(num_out, num_cap, "%d", slot + 1);
    const char *const first =
        reinterpret_cast<const char *>(hud_cell(0x00897f3cu));
    const char *const last =
        reinterpret_cast<const char *>(hud_cell(0x00897f4cu));
    if (short_name && first && first[0] != '\0' && last && last[0] != '\0') {
      std::snprintf(name_out, name_cap, "%c %s", first[0], last);
      if (name_cap > 20u)
        name_out[19] = '\0';
    } else if (first && first[0] != '\0' && last && last[0] != '\0') {
      std::snprintf(name_out, name_cap, "%.15s %.19s", first, last);
    } else if (last && last[0] != '\0') {
      std::snprintf(name_out, name_cap, "%.19s", last);
    } else if (first && first[0] != '\0') {
      std::snprintf(name_out, name_cap, "%.15s", first);
    } else {
      std::snprintf(name_out, name_cap, "Player");
    }
  } else {
    std::snprintf(num_out, num_cap, "%d", slot + 1);
    std::snprintf(name_out, name_cap, "Driver #%d", slot + 1);
  }
}

inline const char *hud_status_label(std::uint8_t state) {
  switch (state & 0x1fu) {
  case 0u: return "Running";
  case 1u: return "Accident";
  case 2u: return "Engine";
  case 3u: return "Gearbox";
  case 4u: return "Clutch";
  case 5u: return "Suspension";
  case 6u: return "Electrical";
  case 7u: return "Header";
  case 8u: return "Brakes";
  case 9u: return "Fuel";
  case 10u: return "Retired";
  case 11u: return "DQ";
  default: return "Running";
  }
}

// Safe direct reader for stock RecordedGridView layout (src/network/recording_grid_time.cpp).
//   +0x00: uint32_t row_capacity (48 or 1)
//   +0x04: uint32_t col_capacity (0x200)
//   +0x08: uint32_t col_shift    (9)
//   +0x0C: uint32_t* cells       (ticks & 0x0fffffff, * 0.001 = seconds)
inline bool hud_grid_valid(const std::uint8_t *grid) {
  if (!grid)
    return false;
  const auto row_cap = hud_read<std::uint32_t>(grid, 0x00u);
  const auto col_cap = hud_read<std::uint32_t>(grid, 0x04u);
  const auto cells_ptr = hud_read<std::uint32_t>(grid, 0x0cu);
  return row_cap > 0u && row_cap <= 48u && col_cap > 0u && col_cap <= 0x400u &&
         cells_ptr != 0u;
}

inline std::uint32_t hud_grid_raw_cell(const std::uint8_t *grid,
                                       std::uint32_t row, std::uint32_t col) {
  if (!hud_grid_valid(grid))
    return 0u;
  const auto row_cap = hud_read<std::uint32_t>(grid, 0x00u);
  const auto col_cap = hud_read<std::uint32_t>(grid, 0x04u);
  const auto shift = hud_read<std::uint32_t>(grid, 0x08u);
  const auto *const cells = reinterpret_cast<const std::uint32_t *>(
      static_cast<std::uintptr_t>(hud_read<std::uint32_t>(grid, 0x0cu)));
  if (!cells || row >= row_cap || col >= col_cap)
    return 0u;
  return cells[(row << (shift & 31u)) + col];
}

inline double hud_grid_cell_sec(const std::uint8_t *grid, std::uint32_t row,
                                std::uint32_t col) {
  const std::uint32_t raw = hud_grid_raw_cell(grid, row, col);
  const std::uint32_t ticks = raw & 0x0fffffffu;
  if (raw == 0u || ticks == 0x0fffffffu)
    return -1.0;
  if (col > 0u && ticks == 0u)
    return -1.0;
  return static_cast<double>(ticks) * kHudGridTickSec;
}

inline std::int32_t hud_grid_lap_count(const std::uint8_t *grid,
                                       std::uint32_t row) {
  if (!hud_grid_valid(grid))
    return 0;
  const auto row_cap = hud_read<std::uint32_t>(grid, 0x00u);
  const auto col_cap = hud_read<std::uint32_t>(grid, 0x04u);
  if (row >= row_cap)
    return 0;
  std::int32_t last = 0;
  for (std::uint32_t c = 1u; c < col_cap; ++c) {
    const std::uint32_t raw = hud_grid_raw_cell(grid, row, c);
    const std::uint32_t ticks = raw & 0x0fffffffu;
    if (raw == 0u || ticks == 0u || ticks == 0x0fffffffu)
      break;
    last = static_cast<std::int32_t>(c);
  }
  return last;
}

inline double hud_grid_lap_time(const std::uint8_t *grid, std::uint32_t row,
                                std::int32_t lap_num) {
  if (lap_num <= 0)
    return -1.0;
  const double t1 =
      hud_grid_cell_sec(grid, row, static_cast<std::uint32_t>(lap_num));
  const double t0 =
      hud_grid_cell_sec(grid, row, static_cast<std::uint32_t>(lap_num - 1));
  if (t1 <= 0.0 || t0 < 0.0 || t1 <= t0)
    return -1.0;
  return t1 - t0;
}

inline double hud_grid_best_lap(const std::uint8_t *grid, std::uint32_t row,
                                std::int32_t *out_lap) {
  const std::int32_t laps = hud_grid_lap_count(grid, row);
  double best = -1.0;
  std::int32_t best_lap = 0;
  for (std::int32_t l = 1; l <= laps; ++l) {
    const double lt = hud_grid_lap_time(grid, row, l);
    if (lt > 0.001 && (best < 0.0 || lt < best)) {
      best = lt;
      best_lap = l;
    }
  }
  if (out_lap)
    *out_lap = best_lap;
  return best;
}

inline double hud_grid_overall_best(const std::uint8_t *grid,
                                    std::int32_t *out_car,
                                    std::int32_t *out_lap) {
  double best = -1.0;
  std::int32_t best_car = -1;
  std::int32_t best_lap = 0;
  if (!hud_grid_valid(grid)) {
    if (out_car)
      *out_car = -1;
    if (out_lap)
      *out_lap = 0;
    return -1.0;
  }
  const auto row_cap = hud_read<std::uint32_t>(grid, 0x00u);
  for (std::uint32_t c = 0u; c < row_cap; ++c) {
    std::int32_t car_lap = 0;
    const double lt = hud_grid_best_lap(grid, c, &car_lap);
    if (lt > 0.001 && (best < 0.0 || lt < best)) {
      best = lt;
      best_car = static_cast<std::int32_t>(c);
      best_lap = car_lap;
    }
  }
  if (out_car)
    *out_car = best_car;
  if (out_lap)
    *out_lap = best_lap;
  return best;
}

// Stock SessionResults at 0x007BF3F0:
//   +0x2C    + session * 0x208   -> RecordedResultBlock (48 x 10-byte rows)
//   +0x10328 + session * 0x18B44 -> 48-car RecordedGridView
//   +0xA46C0 + session * 0x1054  -> 1-car finalized player RecordedGridView
inline const std::uint8_t *hud_session_results_block(std::int32_t session_idx,
                                                     bool prefer_replay) {
  if (prefer_replay) {
    const auto *const rpy_res = hud_cell(0x00e6f86cu);
    if (rpy_res && rpy_res[9] != 0xffu)
      return rpy_res;
  }
  if (session_idx < 0 || session_idx >= 6)
    session_idx = 0;
  return hud_cell(0x007bf3f0u) + 0x2cu +
         static_cast<std::size_t>(session_idx) * 0x208u;
}

inline const std::uint8_t *hud_session_grid_view(std::int32_t session_idx,
                                                 bool prefer_replay) {
  if (session_idx < 0 || session_idx >= 6)
    session_idx = 0;
  const auto *const live_grid =
      hud_cell(0x007bf3f0u) + 0x10328u +
      static_cast<std::size_t>(session_idx) * 0x18b44u;
  const bool live_ok = hud_grid_valid(live_grid);
  if (prefer_replay) {
    const auto *const rpy_grid = hud_cell(0x00e56d28u);
    if (hud_grid_valid(rpy_grid)) {
      // If replay grid has any recorded laps, prefer it; otherwise fall back to live grid
      // when live grid has laps (e.g. paused session before replay grid refresh).
      std::int32_t rpy_car = -1;
      if (hud_grid_overall_best(rpy_grid, &rpy_car, nullptr) > 0.001 || !live_ok)
        return rpy_grid;
      std::int32_t live_car = -1;
      if (hud_grid_overall_best(live_grid, &live_car, nullptr) > 0.001)
        return live_grid;
      return rpy_grid;
    }
  }
  return live_ok ? live_grid : nullptr;
}

inline const std::uint8_t *hud_session_grid_for_car(std::int32_t session_idx,
                                                    bool prefer_replay,
                                                    std::uint32_t car_slot) {
  if (session_idx < 0 || session_idx >= 6)
    session_idx = 0;
  const auto *const live_grid =
      hud_cell(0x007bf3f0u) + 0x10328u +
      static_cast<std::size_t>(session_idx) * 0x18b44u;
  const bool live_ok = hud_grid_valid(live_grid);
  if (prefer_replay) {
    const auto *const rpy_grid = hud_cell(0x00e56d28u);
    if (hud_grid_valid(rpy_grid)) {
      if (hud_grid_lap_count(rpy_grid, car_slot) > 0)
        return rpy_grid;
      if (live_ok && hud_grid_lap_count(live_grid, car_slot) > 0)
        return live_grid;
      return rpy_grid;
    }
  }
  return live_ok ? live_grid : nullptr;
}

inline const std::uint8_t *hud_player_finalized_grid(std::int32_t session_idx) {
  if (session_idx < 0 || session_idx >= 8)
    session_idx = 0;
  const auto *const grid =
      hud_cell(0x007bf3f0u) + 0xa46c0u +
      static_cast<std::size_t>(session_idx) * 0x1054u;
  return hud_grid_valid(grid) ? grid : nullptr;
}

// Helper: resize a column table cleanly to `target_rows` rows.
inline void hud_resize_table(void *tbl, std::int32_t target_rows) {
  if (!tbl)
    return;
  if (target_rows < 0)
    target_rows = 0;
  std::int32_t cur = menus::column_control_row_count_006090a0(tbl, nullptr);
  while (cur < target_rows) {
    menus::append_column_control_row_00608f60(tbl, nullptr);
    ++cur;
  }
  while (cur > target_rows) {
    menus::remove_column_control_row_00608f80(tbl, nullptr, cur - 1);
    --cur;
  }
}

inline void hud_set_cell(void *tbl, std::int32_t row, std::int32_t col,
                         const char *text, std::int32_t color_idx = 0) {
  if (!tbl || !text)
    return;
  if (color_idx == 0) {
    menus::set_column_byte_text_default_00608ea0(
        tbl, nullptr, row, col, reinterpret_cast<const std::uint8_t *>(text));
  } else {
    menus::set_column_byte_text_00608f00(
        tbl, nullptr, row, col, reinterpret_cast<const std::uint8_t *>(text),
        color_idx);
  }
}

struct HudResultEntry {
  std::int32_t car_slot;
  float time_val;
  std::int32_t laps_down;
  std::int32_t laps_led;
  std::int32_t laps_completed;
  double best_lap;
  double last_lap;
  std::uint8_t state;
  bool from_results_block;
};

// Stock NR2003.exe 00479643 / 00503990: read session kind (2=Testing,
// 4=Practice/Happy Hour, 5/6=Qualifying, 7=Race) from
// background_configuration_0055a680() (0x00C0692A) at +0x6B + session_idx * 8.
inline std::int32_t hud_session_kind_for_index(std::int32_t session_idx) {
  const auto *const cfg = hud_cell(0x00c0692au);
  if (!cfg || session_idx < 0)
    return 4;
  const auto count = hud_read<std::int32_t>(cfg, 0x67u);
  if (count <= 0 || count > 8 || session_idx >= count)
    return 4;
  const auto kind = hud_read<std::int16_t>(
      cfg, 0x6bu + static_cast<std::size_t>(session_idx) * 8u);
  return (kind >= 1 && kind <= 7) ? static_cast<std::int32_t>(kind) : 4;
}

// Gather ranked standings rows from SessionResults block + RecordedGridView.
inline std::int32_t hud_collect_standings(std::int32_t session_idx,
                                          bool prefer_replay,
                                          HudResultEntry *out_rows,
                                          std::int32_t max_rows,
                                          std::int32_t *out_session_kind) {
  if (!out_rows || max_rows <= 0)
    return 0;
  const auto *const block = hud_session_results_block(session_idx, prefer_replay);
  const auto *const grid = hud_session_grid_view(session_idx, prefer_replay);
  std::int32_t resolved_idx = session_idx;
  std::int32_t leader_laps = 0;
  if (block) {
    // Stock NR2003.exe 00503990 / 00594000: block+0x1EA stores the 0-based
    // session index (0..7, or 8/0xFFFFFFFF when unset), NOT the session kind.
    const auto blk_idx = hud_read<std::uint32_t>(block, 0x1eau);
    if (blk_idx < 8u)
      resolved_idx = static_cast<std::int32_t>(blk_idx);
    leader_laps = static_cast<std::int32_t>(hud_read<std::uint32_t>(block, 0x1f6u));
  }
  const std::int32_t sess_kind = hud_session_kind_for_index(resolved_idx);
  if (out_session_kind)
    *out_session_kind = sess_kind;

  std::int32_t count = 0;
  if (block) {
    for (std::int32_t r = 0; r < 48 && count < max_rows; ++r) {
      const auto *const row = block + static_cast<std::size_t>(r) * 10u;
      const std::uint8_t car = row[9];
      if (car == 0xffu || car >= 48u)
        continue;
      const auto packed = hud_read<std::uint32_t>(row, 4u);
      HudResultEntry e{};
      e.car_slot = static_cast<std::int32_t>(car);
      e.time_val = hud_read<float>(row, 0u);
      e.laps_down = static_cast<std::int32_t>(packed & 0x3ffu);
      e.laps_led = static_cast<std::int32_t>((packed >> 10u) & 0x3ffu);
      e.state = row[8];
      e.from_results_block = true;
      e.laps_completed = grid ? hud_grid_lap_count(grid, car) : 0;
      if (e.laps_completed == 0 && sess_kind == 7 && leader_laps > 0) {
        e.laps_completed = leader_laps - e.laps_down;
        if (e.laps_completed < 0)
          e.laps_completed = 0;
      }
      e.best_lap = grid ? hud_grid_best_lap(grid, car, nullptr) : -1.0;
      if (e.best_lap < 0.0 && sess_kind != 7 && e.time_val > 0.001f &&
          e.time_val < 100000.0f) {
        e.best_lap = static_cast<double>(e.time_val);
      }
      e.last_lap = (grid && e.laps_completed > 0)
                       ? hud_grid_lap_time(grid, car, e.laps_completed)
                       : -1.0;
      out_rows[count++] = e;
    }
  }

  // Fallback: if SessionResults block is empty, build ranked list from RecordedGridView
  // or active driver records at 0x00C72730.
  if (count == 0) {
    const auto *const records = hud_cell(0x00c72730u);
    for (std::int32_t i = 0; i < 48 && count < max_rows; ++i) {
      const auto *const rec = records + static_cast<std::size_t>(i) * 0xceu;
      if (rec[0x00] == 0u || rec[0xb4] == 0u)
        continue;
      HudResultEntry e{};
      e.car_slot = i;
      e.laps_completed = grid ? hud_grid_lap_count(grid, static_cast<std::uint32_t>(i)) : 0;
      e.best_lap = grid ? hud_grid_best_lap(grid, static_cast<std::uint32_t>(i), nullptr) : -1.0;
      e.last_lap = (grid && e.laps_completed > 0)
                       ? hud_grid_lap_time(grid, static_cast<std::uint32_t>(i), e.laps_completed)
                       : -1.0;
      e.time_val = (e.best_lap > 0.0) ? static_cast<float>(e.best_lap) : -1.0f;
      e.state = 0u;
      e.from_results_block = false;
      out_rows[count++] = e;
    }
    // Sort fallback entries by best lap (timed cars first), then laps completed.
    for (std::int32_t i = 0; i < count; ++i) {
      for (std::int32_t j = i + 1; j < count; ++j) {
        const bool a_has = out_rows[i].best_lap > 0.001;
        const bool b_has = out_rows[j].best_lap > 0.001;
        bool swap = false;
        if (b_has && !a_has)
          swap = true;
        else if (a_has && b_has && out_rows[j].best_lap < out_rows[i].best_lap)
          swap = true;
        else if (!a_has && !b_has &&
                 out_rows[j].laps_completed > out_rows[i].laps_completed)
          swap = true;
        if (swap) {
          HudResultEntry tmp = out_rows[i];
          out_rows[i] = out_rows[j];
          out_rows[j] = tmp;
        }
      }
    }
  }
  return count;
}

} // namespace hud_fkeys_detail

// ============================================================================
// PART 1: weekend.win (weekend.lyt) Live Laptimes & Standings
//   Included from src/core/cpp_initializers_high.cpp with NR2003_HUD_WEEKEND_PART
// ============================================================================
#if defined(NR2003_HUD_WEEKEND_PART)

static bool g_weekend_laps_sort_by_time = false; // Stock 0x008C5F30
static std::int32_t g_weekend_last_hud_refresh_tick = 0;

// Stock NR2003.exe 0048C850..0048CD30: populate Weekend Tab 1 (LAPS / tblLapTimes).
void weekend_populate_laptimes_0048c950(void *self, std::int32_t page,
                                        float trk_len_m) {
  auto &wst = g_weekend_state;
  if (!wst.tbl_lap_times)
    return;

  const bool metric = (field<Word>(cell(0x00895c74u), 0) != 0u);
  const bool show_speed = (field<Word>(cell(0x00895c84u), 0) != 0u);
  const float live_len = field<float>(cell(0x00bddf2cu), 0);
  const float len_m = (live_len > 10.0f) ? live_len : trk_len_m;

  std::int32_t player_slot = selected_server_model_0055ab00();
  if (player_slot < 0 || player_slot >= 48)
    player_slot = 0;

  // Prefer the live 48-car RecordedGridView for `page`, then fallback to finalized
  // player lap history (+0xA46C0 + page * 0x1054).
  const std::uint8_t *grid = hud_fkeys_detail::hud_session_grid_view(page, false);
  std::uint32_t row_idx = static_cast<std::uint32_t>(player_slot);
  std::int32_t lap_count = grid ? hud_fkeys_detail::hud_grid_lap_count(grid, row_idx) : 0;
  if (lap_count <= 0) {
    const std::uint8_t *fin = hud_fkeys_detail::hud_player_finalized_grid(page);
    if (fin) {
      const std::int32_t fin_laps = hud_fkeys_detail::hud_grid_lap_count(fin, 0u);
      if (fin_laps > 0) {
        grid = fin;
        row_idx = 0u;
        lap_count = fin_laps;
      }
    }
  }

  struct LapEntry {
    std::int32_t lap_num;
    double sec;
  };
  LapEntry entries[512];
  std::int32_t count = 0;
  double best_sec = -1.0;
  for (std::int32_t l = 1; l <= lap_count && count < 512; ++l) {
    const double lt = hud_fkeys_detail::hud_grid_lap_time(grid, row_idx, l);
    entries[count].lap_num = l;
    entries[count].sec = lt;
    if (lt > 0.001 && (best_sec < 0.0 || lt < best_sec))
      best_sec = lt;
    ++count;
  }

  // Stock 0x0048CA1A..0048CB0F: sort by fastest time when btnMDSortByTime toggled.
  if (g_weekend_laps_sort_by_time && count > 1) {
    for (std::int32_t i = 0; i < count; ++i) {
      for (std::int32_t j = i + 1; j < count; ++j) {
        const bool a_ok = entries[i].sec > 0.001;
        const bool b_ok = entries[j].sec > 0.001;
        if ((b_ok && !a_ok) || (a_ok && b_ok && entries[j].sec < entries[i].sec)) {
          LapEntry tmp = entries[i];
          entries[i] = entries[j];
          entries[j] = tmp;
        }
      }
    }
  }

  // Update sort button label (stock 0048C890 find_dialog_button_005fbdd0 +
  // 0048C8C1..0048C8D8 / 0060BFC0: kind-1 button stores text sprite at +0x1FA,
  // NOT kind-5 label holder at +0x1AE!).
  if (void *btn_sort = find_layout_control(self, "btnMDSortByTime")) {
    const char *const sort_lbl = show_speed ? "SPEED" : "TIME";
    const Word kind = menus::layout_control_kind_00609e80(btn_sort, nullptr);
    if (kind == 1u) {
      if (void *const text_sprite = field<void *>(btn_sort, 0x1fa)) {
        auto *const vtbl = field<void *const *>(text_sprite, 0);
        if (vtbl && vtbl[0x6c / 4]) {
          reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
              vtbl[0x6c / 4])(text_sprite, nullptr, sort_lbl);
        }
      }
    } else if (kind == 5u) {
      set_label_ascii(btn_sort, sort_lbl);
    }
  }

  hud_fkeys_detail::hud_resize_table(wst.tbl_lap_times, count);
  for (std::int32_t i = 0; i < count; ++i) {
    char c0[16] = {};
    char c1[32] = {};
    std::snprintf(c0, sizeof(c0), "%d", entries[i].lap_num);
    hud_fkeys_detail::hud_format_lap_or_speed(c1, sizeof(c1), entries[i].sec,
                                              len_m, show_speed, metric);
    const bool is_best =
        (best_sec > 0.001 && entries[i].sec > 0.001 &&
         std::fabs(entries[i].sec - best_sec) < 0.0005);
    const std::int32_t color = is_best ? 1 : 0;
    hud_fkeys_detail::hud_set_cell(wst.tbl_lap_times, i, 0, c0, color);
    hud_fkeys_detail::hud_set_cell(wst.tbl_lap_times, i, 1, c1, color);
  }
}

// Stock NR2003.exe 004E2B90 / 0048E1C0..0048E4E0: populate Weekend Tab 2 (STANDINGS / tblResults).
void weekend_populate_standings_004e2b90(void *, std::int32_t page,
                                         float trk_len_m) {
  auto &wst = g_weekend_state;
  if (!wst.tbl_results)
    return;

  const bool metric = (field<Word>(cell(0x00895c74u), 0) != 0u);
  const bool show_speed = (field<Word>(cell(0x00895c84u), 0) != 0u);
  const float live_len = field<float>(cell(0x00bddf2cu), 0);
  const float len_m = (live_len > 10.0f) ? live_len : trk_len_m;
  const std::int32_t player_slot = selected_server_model_0055ab00();

  hud_fkeys_detail::HudResultEntry rows[48];
  std::int32_t sess_kind = 6;
  const std::int32_t count = hud_fkeys_detail::hud_collect_standings(
      page, false, rows, 48, &sess_kind);

  hud_fkeys_detail::hud_resize_table(wst.tbl_results, count);
  for (std::int32_t i = 0; i < count; ++i) {
    const auto &e = rows[i];
    char c_pos[16] = {};
    char num_buf[16] = {};
    char c_num[20] = {};
    char c_drv[48] = {};
    char c_time[32] = {};
    char c_laps[16] = {};
    char c_stat[24] = {};

    std::snprintf(c_pos, sizeof(c_pos), "%d", i + 1);
    hud_fkeys_detail::hud_format_driver_info(e.car_slot, player_slot, num_buf,
                                             sizeof(num_buf), c_drv,
                                             sizeof(c_drv), false);
    std::snprintf(c_num, sizeof(c_num), "#%s", num_buf);

    if (sess_kind == 7 && e.from_results_block) {
      if (i == 0) {
        if (e.best_lap > 0.001)
          hud_fkeys_detail::hud_format_lap_or_speed(c_time, sizeof(c_time),
                                                    e.best_lap, len_m,
                                                    show_speed, metric);
        else
          std::snprintf(c_time, sizeof(c_time), "Leader");
      } else if (e.laps_down > 0) {
        std::snprintf(c_time, sizeof(c_time), "-%dL", e.laps_down);
      } else if (e.time_val > 0.001f && e.time_val < 100000.0f) {
        std::snprintf(c_time, sizeof(c_time), "-%.2f",
                      static_cast<double>(e.time_val));
      } else {
        std::snprintf(c_time, sizeof(c_time), "--.--");
      }
    } else {
      hud_fkeys_detail::hud_format_lap_or_speed(c_time, sizeof(c_time),
                                                e.best_lap, len_m, show_speed,
                                                metric);
    }

    std::snprintf(c_laps, sizeof(c_laps), "%d", e.laps_completed);
    std::snprintf(c_stat, sizeof(c_stat), "%s",
                  hud_fkeys_detail::hud_status_label(e.state));

    const std::int32_t color = (e.car_slot == player_slot) ? 1 : 0;
    hud_fkeys_detail::hud_set_cell(wst.tbl_results, i, 0, c_pos, color);
    hud_fkeys_detail::hud_set_cell(wst.tbl_results, i, 1, c_num, color);
    hud_fkeys_detail::hud_set_cell(wst.tbl_results, i, 2, c_drv, color);
    hud_fkeys_detail::hud_set_cell(wst.tbl_results, i, 3, c_time, color);
    // Optional extra columns if tblResults defines > 4 columns (safe no-op if out of bounds).
    hud_fkeys_detail::hud_set_cell(wst.tbl_results, i, 4, c_laps, color);
    hud_fkeys_detail::hud_set_cell(wst.tbl_results, i, 5, c_stat, color);
  }
}

void __fastcall weekend_btn_sort_by_time_0048c840(void *self, void *) {
  g_weekend_laps_sort_by_time = !g_weekend_laps_sort_by_time;
  if (self)
    weekend_populate_tab_content(self);
}

void weekend_tick_refresh_laptimes_and_standings(void *self) {
  auto &wst = g_weekend_state;
  if (wst.active_tab != 1 && wst.active_tab != 2)
    return;
  const std::int32_t now = network::interrupt_count_005f7cd0();
  if (now - g_weekend_last_hud_refresh_tick < 18) // ~0.5s at 36 Hz
    return;
  g_weekend_last_hud_refresh_tick = now;
  const std::int32_t page = wst.tab_page[wst.active_tab];
  float trk_len_m = 4023.36f;
  if (g_trksel_state.selected_idx >= 0 &&
      g_trksel_state.selected_idx < g_trksel_state.track_count) {
    const float l = g_trksel_state.tracks[g_trksel_state.selected_idx].length_meters;
    if (l > 10.0f)
      trk_len_m = l;
  }
  if (wst.active_tab == 1)
    weekend_populate_laptimes_0048c950(self, page, trk_len_m);
  else if (wst.active_tab == 2)
    weekend_populate_standings_004e2b90(self, page, trk_len_m);
}

#else
// ============================================================================
// PART 2: driving.win & fullrpy.win BlackBox (F1..F10 + Relative)
//         AND fullrpy.win Laptimes/Standings Overlay ('S' Key)
//   Included from src/core/cpp_initializers_low.cpp
// ============================================================================

// Stock NR2003.exe 005711E0: submit a 12-byte pit-stop adjustment command
// into the 16-slot ring at 0x00C6F868 (descriptors, stride 17) / 0x00C68038 (payloads, stride 12).
inline bool hud_submit_pit_cmd_005711e0(std::uint32_t cmd_type,
                                        std::uint32_t arg1,
                                        std::uint32_t arg2) {
  const std::uint32_t idx = field<std::uint32_t>(arena_cell(0x00c70dfcu), 0) & 0xfu;
  std::uint8_t *const desc = arena_cell(0x00c6f868u + idx * 17u);
  if (!task_update_available_005f8da0(desc))
    return false;
  std::uint8_t *const payload = arena_cell(0x00c68038u + idx * 12u);
  field<std::uint32_t>(payload, 0) = cmd_type;
  field<std::uint32_t>(payload, 4) = arg1;
  field<std::uint32_t>(payload, 8) = arg2;
  submit_task_update_005f8e20(desc);
  field<std::uint32_t>(arena_cell(0x00c70dfcu), 0) = (idx + 1u) & 0xfu;
  return true;
}

// Pit stop selections mirrored across F3 (Fuel), F5 (Tires), F6 (Wedge),
// F7 (Track Bar), F8 (Grille Tape), and F10 (Pit Summary).
// Stock NR2003.exe pit command ring (005711E0) command types:
//   0 = Tire change sides (arg1 = left_flag, arg2 = right_flag) [00460590]
//   1 = Add fuel cans (arg1 = 0..5: None/Splash/0.5/1/1.5/2)    [0045F283]
//   2 = Tire cold psi (arg1 = corner 0..3, arg2 = float bits)   [0045FE30]
//   3 = Wedge lbs (arg1 = target_lbs, arg2 = 0)                 [00460B60]
//   4 = Track bar in (arg1 = float bits, arg2 = 0)              [00461010]
//   5 = Grille tape % (arg1 = target_pct, arg2 = 0)             [00461370]
//   6 = Repair damage (arg1 = 0/1, arg2 = 0)                    [00462353]
struct HudPitSelections {
  std::int32_t add_fuel_cans;     // 0=None, 1=Splash, 2=1/2 Can, 3=1 Can, 4=1 1/2 Cans, 5=2 Cans
  std::int32_t tire_change_mode;  // 0=All, 1=Right Sides, 2=Left Sides, 3=None (stock 00460510)
  bool change_tire[4];            // LF, RF, LR, RR
  float psi_adjust[4];            // delta psi per corner
  std::int32_t wedge_delta_lbs;   // delta lbs (stock step [008B2180], fallback 6 lbs)
  float trackbar_delta_in;        // delta inches (stock step [008B3D98], fallback 0.25 in)
  std::int32_t tape_delta_pct;    // delta % (stock step [008B441C], fallback 5%)
  bool repair_damage;
  std::int32_t f5_cursor;         // 0=LF, 1=RF, 2=LR, 3=RR (stock default 1=RF, 0045FE6A)
};

static HudPitSelections g_hud_pit = {
    5, 0, {true, true, true, true}, {0.0f, 0.0f, 0.0f, 0.0f}, 0, 0.0f, 0, true, 1};

inline std::uint32_t hud_float_bits(float v) {
  std::uint32_t bits = 0u;
  std::memcpy(&bits, &v, sizeof(bits));
  return bits;
}

inline void hud_sync_tire_change_flags() {
  switch (g_hud_pit.tire_change_mode) {
  case 0: // All (stock 00460520)
    g_hud_pit.change_tire[0] = true;
    g_hud_pit.change_tire[1] = true;
    g_hud_pit.change_tire[2] = true;
    g_hud_pit.change_tire[3] = true;
    break;
  case 1: // Right Sides (stock 00460524)
    g_hud_pit.change_tire[0] = false;
    g_hud_pit.change_tire[1] = true;
    g_hud_pit.change_tire[2] = false;
    g_hud_pit.change_tire[3] = true;
    break;
  case 2: // Left Sides (stock 00460543)
    g_hud_pit.change_tire[0] = true;
    g_hud_pit.change_tire[1] = false;
    g_hud_pit.change_tire[2] = true;
    g_hud_pit.change_tire[3] = false;
    break;
  default: // None (stock 00460562)
    g_hud_pit.change_tire[0] = false;
    g_hud_pit.change_tire[1] = false;
    g_hud_pit.change_tire[2] = false;
    g_hud_pit.change_tire[3] = false;
    break;
  }
}

// Shared BlackBox HUD state (one instance for driving.win, one for fullrpy.win).
struct HudBlackBoxState {
  void *resource;
  void *fbox_groups[10]; // 0=f1 .. 8=f9, 9=f10
  void *blackbox_bot;
  void *race_info;
  void *tbl_f2;          // tblf2standings (kind 0x13)
  std::int32_t wearbar_w[4];
  std::int32_t wearbar_h[4];
  std::int32_t active_fbox;     // -1 = hidden, 0..9 = F1..F10
  std::int32_t f2_mode;         // 0 = Standings, 1 = Relative (stock 0x008B56F8)
  std::int32_t f2_standings_scroll;
  std::int32_t f2_relative_scroll;
  std::int32_t last_refresh_tick;
  bool has_any_fbox;
};

static HudBlackBoxState g_driving_fbox = {};
static HudBlackBoxState g_fullrpy_fbox = {};

inline void hud_set_lbl(void *resource, const char *name, const char *text) {
  if (!resource || !name || !text)
    return;
  if (void *w = find_named_widget_any_kind(resource, name)) {
    const Word kind = menus::layout_control_kind_00609e80(w, nullptr);
    if (kind == 5u)
      label_set_text(w, text);
    else if (kind == 1u)
      button_set_text_0060bfc0(w, text);
  }
}

// Stock NR2003.exe 0045CEB0 / 0045F6C9 / 00460E64: set UTF-16LE wide text via
// inner text sprite vtable[+0x68].
inline void hud_set_lbl_wide(void *resource, const char *name,
                             const std::uint16_t *wtext) {
  if (!resource || !name || !wtext)
    return;
  if (void *w = find_named_widget_any_kind(resource, name)) {
    if (menus::layout_control_kind_00609e80(w, nullptr) == 5u) {
      void **const holder = field<void **>(w, 0x1ae);
      if (holder && *holder) {
        void *const sprite = *holder;
        auto *const vtbl = field<void *const *>(sprite, 0);
        if (vtbl && vtbl[0x68 / 4]) {
          reinterpret_cast<void(__fastcall *)(void *, void *,
                                              const std::uint16_t *)>(
              vtbl[0x68 / 4])(sprite, nullptr, wtext);
        }
      }
    }
  }
}

// Stock NR2003.exe 0045FCF4 / 00613D00 / 00613D40 / 00613D80: set label text
// color via inner text sprite vtable[+0x78].
inline void hud_set_lbl_color(void *resource, const char *name,
                              std::uint32_t bgra) {
  if (!resource || !name)
    return;
  if (void *w = find_named_widget_any_kind(resource, name)) {
    if (menus::layout_control_kind_00609e80(w, nullptr) == 5u) {
      void **const holder = field<void **>(w, 0x1ae);
      if (holder && *holder) {
        void *const sprite = *holder;
        auto *const vtbl = field<void *const *>(sprite, 0);
        if (vtbl && vtbl[0x78 / 4]) {
          reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
              vtbl[0x78 / 4])(sprite, nullptr, bgra);
        }
      }
    }
  }
}

// Style matching driving.lyt +0x1CC (normal white), +0x1ED (editable gold),
// +0x22F (disabled grey).
inline void hud_set_lbl_style(void *resource, const char *name, int style) {
  const std::uint32_t color =
      (style == 1) ? 0xffefbd4au : (style == 2 ? 0xff969696u : 0xffffffffu);
  hud_set_lbl_color(resource, name, color);
}

inline void hud_set_widget_visible(void *resource, const char *name, bool vis) {
  if (!resource || !name)
    return;
  if (void *w = find_named_widget_any_kind(resource, name)) {
    if (vis)
      widget_show(w);
    else
      widget_hide(w);
  }
}

// Stock NR2003.exe 0046076A / 00460771 / 004608E2 / 004608E9: toggle kind-0
// multi-state sprite controls (LFbox..RRbox, LFchange..RRchange).
inline void hud_set_toggle_sprite(void *resource, const char *name,
                                  bool active) {
  if (!resource || !name)
    return;
  if (void *w = find_named_widget_any_kind(resource, name)) {
    if (active)
      menus::press_button_control_0060b360(w, nullptr);
    else
      menus::enable_dialog_action_0060b400(w, nullptr);
  }
}

// Format a PapyRes localized string into a label, falling back to ASCII if the
// catalog lookup fails.
inline void hud_set_loc_text(void *resource, const char *name,
                             std::uint32_t res_id, const char *fallback) {
  std::uint16_t wbuf[128] = {};
  if (menus::translate_layout_text_005f9730(
          menus::layout_text_catalog_00f72794, nullptr, res_id, wbuf, 128u) &&
      wbuf[0] != 0u) {
    hud_set_lbl_wide(resource, name, wbuf);
  } else if (fallback) {
    hud_set_lbl(resource, name, fallback);
  }
}

inline void hud_set_loc_fmt1(void *resource, const char *name,
                             std::uint32_t res_id, const char *arg1,
                             const char *fallback_fmt) {
  std::uint16_t wbuf[256] = {};
  if (menus::format_lap_localized_005f9900(
          menus::layout_text_catalog_00f72794, res_id, wbuf, 256u, arg1) &&
      wbuf[0] != 0u) {
    hud_set_lbl_wide(resource, name, wbuf);
  } else if (fallback_fmt) {
    char buf[128] = {};
    std::snprintf(buf, sizeof(buf), fallback_fmt, arg1 ? arg1 : "");
    hud_set_lbl(resource, name, buf);
  }
}

inline void hud_set_loc_fmt2(void *resource, const char *name,
                             std::uint32_t res_id, const char *arg1,
                             const char *arg2, const char *fallback_fmt) {
  std::uint16_t wbuf[256] = {};
  if (menus::format_lap_localized_005f9900(
          menus::layout_text_catalog_00f72794, res_id, wbuf, 256u, arg1, arg2) &&
      wbuf[0] != 0u) {
    hud_set_lbl_wide(resource, name, wbuf);
  } else if (fallback_fmt) {
    char buf[128] = {};
    std::snprintf(buf, sizeof(buf), fallback_fmt, arg1 ? arg1 : "",
                  arg2 ? arg2 : "");
    hud_set_lbl(resource, name, buf);
  }
}

// Stock NR2003.exe 0045F2B0: fuel-add selection (0..5) -> PapyRes ID + ASCII fallback.
inline std::uint32_t hud_fuel_res_id(std::int32_t sel, const char **out_ascii) {
  static const std::uint32_t kIds[6] = {0x2714u, 0x3cd1u, 0x3ccdu,
                                        0x3cceu, 0x3ccfu, 0x3cd0u};
  static const char *const kNames[6] = {"None",  "Splash",     "1/2 Can",
                                        "1 Can", "1 1/2 Cans", "2 Cans"};
  if (sel < 0 || sel > 5)
    sel = 0;
  if (out_ascii)
    *out_ascii = kNames[sel];
  return kIds[sel];
}

// Stock NR2003.exe 00460650: tire-change mode (0..3) -> PapyRes ID + ASCII fallback.
inline std::uint32_t hud_tires_res_id(std::int32_t mode,
                                      const char **out_ascii) {
  static const std::uint32_t kIds[4] = {0x3cd4u, 0x3cd6u, 0x3cd5u, 0x2714u};
  static const char *const kNames[4] = {"All", "Right Sides", "Left Sides",
                                        "None"};
  if (mode < 0 || mode > 3)
    mode = 3;
  if (out_ascii)
    *out_ascii = kNames[mode];
  return kIds[mode];
}

inline void hud_bind_blackbox(HudBlackBoxState &st, void *resource) {
  std::memset(&st, 0, sizeof(st));
  st.resource = resource;
  st.active_fbox = -1;
  st.f2_mode = 1; // Default F2 to Relative (toggles Standings <-> Relative)
  if (!resource)
    return;

  static const char *const kNames[10] = {
      "f1", "f2", "f3", "f4", "f5", "f6", "f7", "f8", "f9", "f10",
  };
  for (int i = 0; i < 10; ++i) {
    find_widget_by_kind(resource, &st.fbox_groups[i], kNames[i], 0x16u);
    if (!st.fbox_groups[i])
      st.fbox_groups[i] = find_named_widget_any_kind(resource, kNames[i]);
    if (st.fbox_groups[i]) {
      st.has_any_fbox = true;
      widget_hide(st.fbox_groups[i]);
    }
  }
  st.blackbox_bot = find_named_widget_any_kind(resource, "blackboxbot");
  if (st.blackbox_bot)
    widget_hide(st.blackbox_bot);
  st.race_info = find_named_widget_any_kind(resource, "raceInfo");
  find_widget_by_kind(resource, &st.tbl_f2, "tblf2standings", 0x13u);
  if (!st.tbl_f2)
    st.tbl_f2 = find_named_widget_any_kind(resource, "tblf2standings");

  // Stock 00460165..00460199: capture initial wearbar dimensions (97x5 in driving.lyt).
  static const char *const kWearBars[4] = {"LFwearbar", "RFwearbar",
                                           "LRwearbar", "RRwearbar"};
  for (int c = 0; c < 4; ++c) {
    st.wearbar_w[c] = 97;
    st.wearbar_h[c] = 5;
    if (void *wb = find_named_widget_any_kind(resource, kWearBars[c])) {
      auto *const vtbl = field<void *const *>(wb, 0);
      if (vtbl && vtbl[0x68 / 4]) {
        const std::int32_t *const rc =
            reinterpret_cast<const std::int32_t *(__fastcall *)(void *, void *)>(
                vtbl[0x68 / 4])(wb, nullptr);
        if (rc) {
          const std::int32_t w = rc[2] - rc[0] + 1;
          const std::int32_t h = rc[3] - rc[1] + 1;
          if (w > 4 && w < 400)
            st.wearbar_w[c] = w;
          if (h > 0 && h < 64)
            st.wearbar_h[c] = h;
        }
      }
    }
  }

  // Hide F6 duplicate percentage labels immediately (stock 00460E67/00460F13).
  hud_set_widget_visible(resource, "numPctCross", false);
  hud_set_widget_visible(resource, "numPctAdjust", false);
}

inline void hud_show_fbox(HudBlackBoxState &st, std::int32_t idx) {
  if (idx < -1 || idx >= 10)
    idx = -1;
  if (idx >= 0 && !st.fbox_groups[idx])
    return;
  st.active_fbox = idx;
  for (int i = 0; i < 10; ++i) {
    if (st.fbox_groups[i]) {
      if (i == idx)
        widget_show(st.fbox_groups[i]);
      else
        widget_hide(st.fbox_groups[i]);
    }
  }
  if (st.blackbox_bot) {
    if (idx >= 0)
      widget_show(st.blackbox_bot);
    else
      widget_hide(st.blackbox_bot);
  }
  st.last_refresh_tick = 0; // Force immediate refresh on next tick
}

// Resolve focused car slot and replay/live mode for either driving or fullrpy.
inline std::int32_t hud_resolve_focus_car(const DrivingViewport3D *vp) {
  std::int32_t sel = selected_server_model_0055ab00();
  if (sel < 0 || sel >= 48)
    sel = 0;
  if (vp && vp->focus_car_idx >= 0 && vp->focus_car_idx < 48)
    return vp->focus_car_idx;
  return sel;
}

inline bool hud_is_replay_active() {
  return (game_background_phase_0055a5a0() == 1) ||
         ((nr::physics::check_default_model_00502460() & 0xff) != 0);
}

inline std::int32_t hud_active_session_index() {
  std::int32_t idx =
      (game_background_phase_0055a5a0() == 1)
          ? network::recorded_session_index_005aa800()
          : static_cast<std::int32_t>(network::selected_recorded_session_00567260());
  if (idx < 0 || idx >= 6)
    idx = 0;
  return idx;
}

inline std::uint8_t *hud_get_car_model(std::int32_t slot, bool replay_active) {
  if (slot < 0 || slot >= 48)
    return nullptr;
  if (replay_active) {
    auto *const m = reinterpret_cast<std::uint8_t *>(
        network::recorded_model_at_005aa360(static_cast<std::uint32_t>(slot)));
    if (m && field<std::uint8_t>(m, 0x59a) != 0u &&
        field<std::uint8_t *>(m, 0x5ae) != nullptr)
      return m;
  }
  auto *const m = server_model_interface_00562f70(static_cast<std::uint32_t>(slot));
  if (m && field<std::uint8_t *>(m, 0x5ae) != nullptr)
    return m;
  return nullptr;
}

// Compute signed track distance from `ref_dlong` to `other_dlong` wrapped to
// [-track_len/2, +track_len/2]. Positive = `other` is ahead of `ref`.
inline float hud_signed_track_delta(float ref_dlong, float other_dlong,
                                    float track_len) {
  if (track_len <= 10.0f)
    track_len = 4023.36f;
  float delta = other_dlong - ref_dlong;
  const float half = track_len * 0.5f;
  while (delta > half)
    delta -= track_len;
  while (delta < -half)
    delta += track_len;
  return delta;
}

// Relative entry used by both F2 Relative and fullrpy Relative overlay.
struct HudRelativeEntry {
  std::int32_t car_slot;
  std::int32_t standings_pos;
  std::int32_t laps_completed;
  float signed_dist_m;
  float time_gap_sec;
  std::int32_t color_idx; // Stock 0045EF10/0045F080: 0=same-lap, 1=focus, 2=lap-ahead, 3=lap-down
};

// Build Relative list centered on `focus_car`:
// - All active cars on track sorted by signed track distance (descending: furthest ahead at top,
//   focused car in the middle, furthest behind at bottom).
// - Computes live time gap and stock lap-ahead / same-lap / lap-down color indices (0045EF10/0045F080).
inline std::int32_t hud_build_relative_list(std::int32_t focus_car,
                                            bool replay_active,
                                            std::int32_t session_idx,
                                            HudRelativeEntry *out_list,
                                            std::int32_t max_entries,
                                            std::int32_t *out_focus_index) {
  if (!out_list || max_entries <= 0)
    return 0;
  float track_len = field<float>(arena_cell(0x00bddf2cu), 0);
  if (track_len <= 10.0f)
    track_len = 4023.36f;

  // Gather standings positions & lap counts.
  hud_fkeys_detail::HudResultEntry st_rows[48];
  std::int32_t sess_kind = 6;
  const std::int32_t st_cnt = hud_fkeys_detail::hud_collect_standings(
      session_idx, replay_active, st_rows, 48, &sess_kind);
  std::int32_t pos_by_car[48];
  std::int32_t laps_by_car[48];
  for (int i = 0; i < 48; ++i) {
    pos_by_car[i] = -1;
    laps_by_car[i] = 0;
  }
  const auto *const grid =
      hud_fkeys_detail::hud_session_grid_view(session_idx, replay_active);
  for (std::int32_t i = 0; i < st_cnt; ++i) {
    const std::int32_t c = st_rows[i].car_slot;
    if (c >= 0 && c < 48) {
      pos_by_car[c] = i + 1;
      laps_by_car[c] = st_rows[i].laps_completed;
    }
  }
  if (grid) {
    for (int c = 0; c < 48; ++c) {
      const std::int32_t lc =
          hud_fkeys_detail::hud_grid_lap_count(grid, static_cast<std::uint32_t>(c));
      if (lc > laps_by_car[c])
        laps_by_car[c] = lc;
    }
  }

  // Reference dlong & speed for focused car.
  float ref_dlong = 0.0f;
  float ref_speed = 0.0f;
  if (auto *const fm = hud_get_car_model(focus_car, replay_active)) {
    if (auto *const ps = field<std::uint8_t *>(fm, 0x5ae)) {
      ref_dlong = field<float>(ps, 0x3c);
      ref_speed = std::fabs(field<float>(ps, 0x44));
    }
  }

  // Reference lap time / speed for stable time-gap conversion (stock 0045DD10 uses LP table).
  double best_overall =
      grid ? hud_fkeys_detail::hud_grid_overall_best(grid, nullptr, nullptr)
           : -1.0;
  float est_speed_mps = (best_overall > 1.0)
                            ? static_cast<float>(track_len / best_overall)
                            : (ref_speed > 15.0f ? ref_speed : 65.0f);
  if (est_speed_mps < 15.0f)
    est_speed_mps = 65.0f;

  const std::int32_t focus_laps =
      (focus_car >= 0 && focus_car < 48) ? laps_by_car[focus_car] : 0;
  const std::uint32_t blink_on =
      ((~static_cast<std::uint32_t>(network::interrupt_count_005f7cd0() >> 4)) &
       1u);

  std::int32_t count = 0;
  for (std::int32_t c = 0; c < 48 && count < max_entries; ++c) {
    auto *const m = hud_get_car_model(c, replay_active);
    if (!m && c != focus_car)
      continue;
    float dlong = ref_dlong;
    float spd = est_speed_mps;
    if (m) {
      if (auto *const ps = field<std::uint8_t *>(m, 0x5ae)) {
        dlong = field<float>(ps, 0x3c);
        const float s = std::fabs(field<float>(ps, 0x44));
        if (s > 10.0f)
          spd = s;
      }
    }
    const float delta_m =
        (c == focus_car) ? 0.0f : hud_signed_track_delta(ref_dlong, dlong, track_len);
    const float avg_spd = 0.5f * (est_speed_mps + spd);
    const float gap_s = (avg_spd > 5.0f) ? (delta_m / avg_spd) : 0.0f;

    // Stock NR2003.exe 0045EF10 + 0045F080 lap-relative color classification:
    //   1 = focused car (yellow)
    //   2 = lap ahead (red/orange; blinks with 0 if approaching from behind within 3.0s)
    //   0 = same lap (white)
    //   3 = lap down (blue/cyan; blinks with 0 if right ahead within 3.0s)
    std::int32_t color = 0;
    if (c == focus_car) {
      color = 1;
    } else if (sess_kind == 7) {
      const std::int32_t dlaps = laps_by_car[c] - focus_laps;
      // Account for S/F line wrap when comparing effective laps:
      std::int32_t eff_dlaps = dlaps;
      if (delta_m > 0.0f && dlong < ref_dlong)
        eff_dlaps -= 1; // other car just crossed S/F ahead of us
      else if (delta_m < 0.0f && dlong > ref_dlong)
        eff_dlaps += 1; // we just crossed S/F ahead of other car
      if (eff_dlaps > 0) {
        // Lap ahead
        if (gap_s < 0.0f && gap_s > -3.0f)
          color = blink_on ? 2 : 0; // State 3: closing from behind
        else
          color = 2; // State 2: solid lap ahead
      } else if (eff_dlaps < 0) {
        // Lap down
        if (gap_s > 0.0f && gap_s < 3.0f)
          color = blink_on ? 3 : 0; // State 5: right ahead
        else
          color = 3; // State 4: solid lap down
      } else {
        color = 0; // Same lap
      }
    }

    HudRelativeEntry e{};
    e.car_slot = c;
    e.standings_pos = (pos_by_car[c] > 0) ? pos_by_car[c] : (c + 1);
    e.laps_completed = laps_by_car[c];
    e.signed_dist_m = delta_m;
    e.time_gap_sec = gap_s;
    e.color_idx = color;
    out_list[count++] = e;
  }

  // Sort descending by signed_dist_m (furthest ahead at index 0, focused car in middle,
  // furthest behind at index count-1).
  for (std::int32_t i = 0; i < count; ++i) {
    for (std::int32_t j = i + 1; j < count; ++j) {
      if (out_list[j].signed_dist_m > out_list[i].signed_dist_m) {
        HudRelativeEntry tmp = out_list[i];
        out_list[i] = out_list[j];
        out_list[j] = tmp;
      }
    }
  }

  std::int32_t focus_idx = count / 2;
  for (std::int32_t i = 0; i < count; ++i) {
    if (out_list[i].car_slot == focus_car) {
      focus_idx = i;
      break;
    }
  }
  if (out_focus_index)
    *out_focus_index = focus_idx;
  return count;
}

// ----------------------------------------------------------------------------
// F1..F10 Black Box Populate Functions (stock 0045C2A0..00462880)
// ----------------------------------------------------------------------------

// F1 (0045C2A0..0045D8DF): Race/Lap/Session Timing, Weather & Ahead/Behind Info.
inline void hud_update_f1(HudBlackBoxState &st, std::int32_t focus_car,
                          bool replay_active, std::int32_t session_idx) {
  void *const res = st.resource;
  if (!res)
    return;
  const bool metric = (field<Word>(arena_cell(0x00895c74u), 0) != 0u);
  const bool show_speed = (field<Word>(arena_cell(0x00895c84u), 0) != 0u);
  const float track_len = field<float>(arena_cell(0x00bddf2cu), 0);

  hud_fkeys_detail::HudResultEntry rows[48];
  std::int32_t sess_kind = 6;
  const std::int32_t count = hud_fkeys_detail::hud_collect_standings(
      session_idx, replay_active, rows, 48, &sess_kind);

  std::int32_t my_rank = -1;
  bool is_dq = false;
  for (std::int32_t i = 0; i < count; ++i) {
    if (rows[i].car_slot == focus_car) {
      my_rank = i;
      is_dq = ((rows[i].state & 0x1fu) == 11u);
      break;
    }
  }

  // Stock 0045C2C5..0045C405: centerMsg is ONLY shown when DQ; normal driving
  // hides centerMsg and shows raceInfo so it never covers the timing lines!
  if (is_dq) {
    hud_set_loc_text(res, "centerMsg", 0x3cd2u, "DISQUALIFIED");
    hud_set_widget_visible(res, "centerMsg", true);
    if (st.race_info)
      widget_hide(st.race_info);
    return;
  }
  hud_set_widget_visible(res, "centerMsg", false);
  if (st.race_info)
    widget_show(st.race_info);

  // Stock 0045CEE0: position ("Position: %1", 0x3CBF)
  char val[64] = {};
  if (my_rank >= 0)
    std::snprintf(val, sizeof(val), "%d", my_rank + 1);
  else
    std::snprintf(val, sizeof(val), "--");
  hud_set_loc_fmt1(res, "position", 0x3cbfu, val, "Position: %s");

  const auto *const grid =
      hud_fkeys_detail::hud_session_grid_view(session_idx, replay_active);
  const std::int32_t my_laps =
      grid ? hud_fkeys_detail::hud_grid_lap_count(
                 grid, static_cast<std::uint32_t>(focus_car))
           : 0;

  // Read total race laps from session info struct [0x008B3396] + 0x20 if present.
  std::int32_t total_laps = 0;
  double elapsed_sec = 0.0;
  double remain_sec = -1.0;
  if (const auto *const sess_info =
          field<const std::uint8_t *>(arena_cell(0x008b3396u), 0)) {
    total_laps = hud_fkeys_detail::hud_read<std::int32_t>(sess_info, 0x20u);
    elapsed_sec = hud_fkeys_detail::hud_read<double>(sess_info, 0x10u);
    remain_sec = hud_fkeys_detail::hud_read<double>(sess_info, 0x18u);
  }

  // Stock 0045CF70 vs 0045D010: `lap` and `lap_of_total` occupy the EXACT same
  // (0,16) rect in driving.lyt! Show `lap_of_total` only when total_laps > 0,
  // otherwise show `lap` and hide `lap_of_total`.
  const std::int32_t cur_lap_disp = my_laps + 1;
  if (sess_kind == 7 && total_laps > 0) {
    const std::int32_t clamped_lap =
        (cur_lap_disp > total_laps) ? total_laps : cur_lap_disp;
    char l1[16] = {}, l2[16] = {};
    std::snprintf(l1, sizeof(l1), "%d", clamped_lap);
    std::snprintf(l2, sizeof(l2), "%d", total_laps);
    hud_set_widget_visible(res, "lap", false);
    hud_set_loc_fmt2(res, "lap_of_total", 0x3cc1u, l1, l2, "Lap: %s of %s");
    hud_set_widget_visible(res, "lap_of_total", true);
  } else {
    if (cur_lap_disp > 0)
      std::snprintf(val, sizeof(val), "%d", cur_lap_disp);
    else
      std::snprintf(val, sizeof(val), "-");
    hud_set_widget_visible(res, "lap_of_total", false);
    hud_set_loc_fmt1(res, "lap", 0x3cc0u, val, "Lap: %s");
    hud_set_widget_visible(res, "lap", true);
  }

  // Stock 0045D100 / 0045D1D0 / 0045D2A0: time_lap shows Laps To Go in Race,
  // Time Remaining in timed sessions, or Elapsed Time in open practice/testing.
  if (sess_kind == 7 && total_laps > 0) {
    std::int32_t to_go = total_laps - my_laps;
    if (to_go < 0)
      to_go = 0;
    std::snprintf(val, sizeof(val), "%d", to_go);
    hud_set_loc_fmt1(res, "time_lap", 0x3ccau, val, "Laps To Go: %s");
  } else if (remain_sec > 0.0 && remain_sec < 86400.0) {
    hud_fkeys_detail::hud_format_clock(val, sizeof(val), remain_sec);
    hud_set_loc_fmt1(res, "time_lap", 0x3cc5u, val, "Time Remaining: %s");
  } else {
    double clk = elapsed_sec;
    if (!(clk > 0.0 && clk < 86400.0)) {
      const std::int32_t rate = network::task_rate_005f7c50();
      if (rate > 0)
        clk = static_cast<double>(network::interrupt_count_005f7cd0()) /
              static_cast<double>(rate);
    }
    hud_fkeys_detail::hud_format_clock(val, sizeof(val), clk);
    hud_set_loc_fmt1(res, "time_lap", 0x3cc4u, val, "Elapsed Time: %s");
  }

  // Stock 0045D3C0 / 0045D4F0: Last Lap (0x3CC2) & Best Lap (0x3CC3)
  const double last_lt =
      (grid && my_laps > 0)
          ? hud_fkeys_detail::hud_grid_lap_time(
                grid, static_cast<std::uint32_t>(focus_car), my_laps)
          : -1.0;
  const double best_lt =
      grid ? hud_fkeys_detail::hud_grid_best_lap(
                 grid, static_cast<std::uint32_t>(focus_car), nullptr)
           : -1.0;

  if (last_lt > 0.05) {
    hud_fkeys_detail::hud_format_lap_or_speed(val, sizeof(val), last_lt,
                                              track_len, show_speed, metric);
  } else {
    std::snprintf(val, sizeof(val), " ---");
  }
  hud_set_loc_fmt1(res, "last", 0x3cc2u, val, "Last Lap: %s");

  if (best_lt > 0.05) {
    hud_fkeys_detail::hud_format_lap_or_speed(val, sizeof(val), best_lt,
                                              track_len, show_speed, metric);
  } else {
    std::snprintf(val, sizeof(val), " ---");
  }
  hud_set_loc_fmt1(res, "best", 0x3cc3u, val, "Best Lap: %s");

  // Stock 0045D620 / 0045D760: Ahead / Behind car ID & time gap from standings.
  if (my_rank > 0) {
    char num_b[16] = {}, drv_b[32] = {};
    hud_fkeys_detail::hud_format_driver_info(rows[my_rank - 1].car_slot,
                                             focus_car, num_b, sizeof(num_b),
                                             drv_b, sizeof(drv_b), true);
    std::snprintf(val, sizeof(val), "#%s", num_b);
    hud_set_lbl(res, "aheadID", val);
    const float diff = rows[my_rank].time_val - rows[my_rank - 1].time_val;
    if (rows[my_rank].laps_down > rows[my_rank - 1].laps_down)
      std::snprintf(val, sizeof(val), "+%dL",
                    rows[my_rank].laps_down - rows[my_rank - 1].laps_down);
    else if (diff > 0.001f && diff < 10000.0f)
      std::snprintf(val, sizeof(val), "+%.2f", static_cast<double>(diff));
    else
      std::snprintf(val, sizeof(val), "---");
    hud_set_lbl(res, "aheadTime", val);
  } else {
    hud_set_lbl(res, "aheadID", "--");
    hud_set_lbl(res, "aheadTime", "---");
  }

  if (my_rank >= 0 && my_rank + 1 < count) {
    char num_b[16] = {}, drv_b[32] = {};
    hud_fkeys_detail::hud_format_driver_info(rows[my_rank + 1].car_slot,
                                             focus_car, num_b, sizeof(num_b),
                                             drv_b, sizeof(drv_b), true);
    std::snprintf(val, sizeof(val), "#%s", num_b);
    hud_set_lbl(res, "behindID", val);
    const float diff = rows[my_rank + 1].time_val - rows[my_rank].time_val;
    if (rows[my_rank + 1].laps_down > rows[my_rank].laps_down)
      std::snprintf(val, sizeof(val), "-%dL",
                    rows[my_rank + 1].laps_down - rows[my_rank].laps_down);
    else if (diff > 0.001f && diff < 10000.0f)
      std::snprintf(val, sizeof(val), "-%.2f", static_cast<double>(diff));
    else
      std::snprintf(val, sizeof(val), "---");
    hud_set_lbl(res, "behindTime", val);
  } else {
    hud_set_lbl(res, "behindID", "--");
    hud_set_lbl(res, "behindTime", "---");
  }

  // Stock 0045CD78..0045CEBA: weather ("Weather: %1, %2, %3 %4", 0x3CC6).
  if (const auto *const wx =
          field<const std::uint8_t *>(arena_cell(0x008b33a2u), 0)) {
    const float temp_c = hud_fkeys_detail::hud_read<float>(wx, 0x00u);
    const float wind_dir = hud_fkeys_detail::hud_read<float>(wx, 0x08u);
    const float wind_mps = hud_fkeys_detail::hud_read<float>(wx, 0x0cu);
    const std::uint32_t sky = hud_fkeys_detail::hud_read<std::uint32_t>(wx, 0x1cu);
    static const char *const kSky[4] = {"Clear", "Partly Cloudy", "Overcast",
                                        "Clear"};
    static const char *const kDirs[8] = {"N", "NE", "E", "SE",
                                         "S", "SW", "W", "NW"};
    const char *const sky_s = kSky[sky & 3u];
    const int deg = static_cast<int>(wind_dir * 57.29578f + 22.5f) % 360;
    const char *const dir_s = kDirs[((deg + 360) % 360) / 45];
    char s_temp[24] = {}, s_spd[24] = {};
    if (metric) {
      std::snprintf(s_temp, sizeof(s_temp), "%dC",
                    static_cast<int>(temp_c + 0.5f));
      std::snprintf(s_spd, sizeof(s_spd), "%d kph",
                    static_cast<int>(wind_mps * 3.6f + 0.5f));
    } else {
      std::snprintf(s_temp, sizeof(s_temp), "%dF",
                    static_cast<int>(temp_c * 1.8f + 32.0f + 0.5f));
      std::snprintf(s_spd, sizeof(s_spd), "%d mph",
                    static_cast<int>(wind_mps * 2.236936f + 0.5f));
    }
    char wx_buf[96] = {};
    std::snprintf(wx_buf, sizeof(wx_buf), "Weather: %s, %s, %s %s", sky_s,
                  s_temp, dir_s, s_spd);
    hud_set_lbl(res, "weather", wx_buf);
  } else {
    hud_set_lbl(res, "weather", metric ? "Weather: Clear, 21C" : "Weather: Clear, 70F");
  }
}

// F2 (0045D8E0..0045F0D8): Standings (mode 0) & Relative (mode 1) into tblf2standings.
inline void hud_update_f2(HudBlackBoxState &st, std::int32_t focus_car,
                          bool replay_active, std::int32_t session_idx) {
  if (!st.tbl_f2)
    return;
  if (st.resource) {
    const char *const hdr = (st.f2_mode == 1) ? "RELATIVE" : "STANDINGS";
    hud_set_lbl(st.resource, "lblStandings", hdr);
    hud_set_lbl(st.resource, "shdStandings", hdr);
  }
  const bool metric = (field<Word>(arena_cell(0x00895c74u), 0) != 0u);
  const bool show_speed = (field<Word>(arena_cell(0x00895c84u), 0) != 0u);
  const float track_len = field<float>(arena_cell(0x00bddf2cu), 0);
  const std::int32_t player_slot = selected_server_model_0055ab00();
  constexpr std::int32_t kVisibleRows = 7;

  hud_fkeys_detail::hud_resize_table(st.tbl_f2, kVisibleRows);

  if (st.f2_mode == 1) {
    // RELATIVE MODE (stock 0045E4B0..0045F0D8)
    HudRelativeEntry rel[48];
    std::int32_t focus_idx = 0;
    const std::int32_t total = hud_build_relative_list(
        focus_car, replay_active, session_idx, rel, 48, &focus_idx);

    const std::int32_t center_row = kVisibleRows / 2;
    const std::int32_t start_idx =
        focus_idx - center_row + st.f2_relative_scroll;
    for (std::int32_t r = 0; r < kVisibleRows; ++r) {
      const std::int32_t idx = start_idx + r;
      if (idx < 0 || idx >= total) {
        for (int col = 0; col < 4; ++col)
          hud_fkeys_detail::hud_set_cell(st.tbl_f2, r, col, "", 0);
        continue;
      }
      const auto &e = rel[idx];
      char c_pos[16] = {}, num_b[16] = {}, c_num[20] = {}, c_drv[32] = {},
           c_gap[24] = {};
      std::snprintf(c_pos, sizeof(c_pos), "%d", e.standings_pos);
      hud_fkeys_detail::hud_format_driver_info(e.car_slot, player_slot, num_b,
                                               sizeof(num_b), c_drv,
                                               sizeof(c_drv), true);
      std::snprintf(c_num, sizeof(c_num), "#%s", num_b);
      if (e.car_slot == focus_car)
        std::snprintf(c_gap, sizeof(c_gap), "0.00");
      else if (e.time_gap_sec >= 0.0f)
        std::snprintf(c_gap, sizeof(c_gap), "+%.2f",
                      static_cast<double>(e.time_gap_sec));
      else
        std::snprintf(c_gap, sizeof(c_gap), "%.2f",
                      static_cast<double>(e.time_gap_sec));
      hud_fkeys_detail::hud_set_cell(st.tbl_f2, r, 0, c_pos, e.color_idx);
      hud_fkeys_detail::hud_set_cell(st.tbl_f2, r, 1, c_num, e.color_idx);
      hud_fkeys_detail::hud_set_cell(st.tbl_f2, r, 2, c_drv, e.color_idx);
      hud_fkeys_detail::hud_set_cell(st.tbl_f2, r, 3, c_gap, e.color_idx);
    }
  } else {
    // STANDINGS MODE (stock 0045E250..0045E4A4)
    hud_fkeys_detail::HudResultEntry rows[48];
    std::int32_t sess_kind = 6;
    const std::int32_t total = hud_fkeys_detail::hud_collect_standings(
        session_idx, replay_active, rows, 48, &sess_kind);
    if (st.f2_standings_scroll < 0)
      st.f2_standings_scroll = 0;
    if (st.f2_standings_scroll > total - kVisibleRows)
      st.f2_standings_scroll = (total > kVisibleRows) ? (total - kVisibleRows) : 0;

    for (std::int32_t r = 0; r < kVisibleRows; ++r) {
      const std::int32_t idx = st.f2_standings_scroll + r;
      if (idx < 0 || idx >= total) {
        for (int col = 0; col < 4; ++col)
          hud_fkeys_detail::hud_set_cell(st.tbl_f2, r, col, "", 0);
        continue;
      }
      const auto &e = rows[idx];
      char c_pos[16] = {}, num_b[16] = {}, c_num[20] = {}, c_drv[32] = {},
           c_int[24] = {};
      std::snprintf(c_pos, sizeof(c_pos), "%d", idx + 1);
      hud_fkeys_detail::hud_format_driver_info(e.car_slot, player_slot, num_b,
                                               sizeof(num_b), c_drv,
                                               sizeof(c_drv), true);
      std::snprintf(c_num, sizeof(c_num), "#%s", num_b);
      if (sess_kind == 7 && e.from_results_block) {
        if (idx == 0)
          std::snprintf(c_int, sizeof(c_int), "L%d", e.laps_completed);
        else if (e.laps_down > 0)
          std::snprintf(c_int, sizeof(c_int), "-%dL", e.laps_down);
        else if (e.time_val > 0.001f && e.time_val < 100000.0f)
          std::snprintf(c_int, sizeof(c_int), "-%.2f",
                        static_cast<double>(e.time_val));
        else
          std::snprintf(c_int, sizeof(c_int), "--");
      } else {
        hud_fkeys_detail::hud_format_lap_or_speed(
            c_int, sizeof(c_int), e.best_lap, track_len, show_speed, metric);
      }
      const std::int32_t color = (e.car_slot == focus_car) ? 1 : 0;
      hud_fkeys_detail::hud_set_cell(st.tbl_f2, r, 0, c_pos, color);
      hud_fkeys_detail::hud_set_cell(st.tbl_f2, r, 1, c_num, color);
      hud_fkeys_detail::hud_set_cell(st.tbl_f2, r, 2, c_drv, color);
      hud_fkeys_detail::hud_set_cell(st.tbl_f2, r, 3, c_int, color);
    }
  }
}

// F3 (0045F100..0045F9C0): Fuel Status & Pit Add-Fuel Selection.
inline void hud_update_f3(HudBlackBoxState &st, std::int32_t session_idx,
                          bool replay_active) {
  void *const res = st.resource;
  if (!res)
    return;
  const bool metric = (field<Word>(arena_cell(0x00895c74u), 0) != 0u);
  const auto *const setup = arena_cell(0x00c055c0u);
  // Stock 0045F3E2..0045F5A4: param 0x5C = fuel remaining (gallons),
  // param 0x5B = estimated MPG, track_len_miles = track_len_m * 0.0006214f.
  const float fuel_gal = carsetup_read_float(setup, 0x5cu);
  const float mpg = carsetup_read_float(setup, 0x5bu);
  float track_len_m = field<float>(arena_cell(0x00bddf2cu), 0);
  if (track_len_m < 10.0f)
    track_len_m = 4023.36f;
  float track_len_mi = track_len_m * 0.0006214f;
  if (track_len_mi < 0.001f)
    track_len_mi = 0.001f;
  const float laps_per_gal = (mpg > 0.01f) ? (mpg / track_len_mi) : 0.0f;
  std::int32_t proj_laps =
      (laps_per_gal > 0.0f)
          ? static_cast<std::int32_t>(fuel_gal * laps_per_gal + 0.1f)
          : 0;
  if (proj_laps < 0)
    proj_laps = 0;
  if (proj_laps > 999)
    proj_laps = 999;

  // Stock 0045F66A..0045F6CC: est_fuel ("Est. Fuel Remaining: %1", 0x3CC7)
  char val[64] = {};
  if (metric)
    std::snprintf(val, sizeof(val), "%d L",
                  static_cast<int>(fuel_gal * 3.78541f + 0.5f));
  else
    std::snprintf(val, sizeof(val), "%d", static_cast<int>(fuel_gal + 0.5f));
  hud_set_loc_fmt1(res, "est_fuel", 0x3cc7u, val, "Est. Fuel Remaining: %s");

  // Stock 0045F6CC..0045F723: proj_laps (PapyRes 0x3CC9 "Projected Laps:" + " %d")
  {
    std::uint16_t wlbl[128] = {};
    char buf[128] = {};
    if (menus::translate_layout_text_005f9730(
            menus::layout_text_catalog_00f72794, nullptr, 0x3cc9u, wlbl,
            128u) &&
        wlbl[0] != 0u) {
      char narrow[96] = {};
      std::size_t n = 0;
      while (n + 1 < sizeof(narrow) && wlbl[n] != 0u) {
        narrow[n] = (wlbl[n] < 128u) ? static_cast<char>(wlbl[n]) : '?';
        ++n;
      }
      narrow[n] = '\0';
      std::snprintf(buf, sizeof(buf), "%s %d", narrow, proj_laps);
    } else {
      std::snprintf(buf, sizeof(buf), "Projected Laps: %d", proj_laps);
    }
    hud_set_lbl(res, "proj_laps", buf);
  }

  // Stock 0045F723..0045F858: laps_to_go (0x3CCA) & fuel_recommended (0x3CCB)
  // are shown in Race sessions and hidden in Practice/Qualifying/Testing.
  std::int32_t sess_kind = 6;
  hud_fkeys_detail::HudResultEntry dummy[1];
  hud_fkeys_detail::hud_collect_standings(session_idx, replay_active, dummy, 1,
                                          &sess_kind);
  if (sess_kind == 7) {
    std::int32_t to_go = -1;
    if (const auto *const sess_info =
            field<const std::uint8_t *>(arena_cell(0x008b3396u), 0)) {
      const std::int32_t tot =
          hud_fkeys_detail::hud_read<std::int32_t>(sess_info, 0x20u);
      const std::int32_t cur =
          hud_fkeys_detail::hud_read<std::int32_t>(sess_info, 0x24u);
      if (tot > 0) {
        to_go = tot - cur;
        if (to_go < 0)
          to_go = 0;
      }
    }
    if (to_go >= 0)
      std::snprintf(val, sizeof(val), "%d", to_go);
    else
      std::snprintf(val, sizeof(val), "--");
    hud_set_loc_fmt1(res, "laps_to_go", 0x3ccau, val, "Laps To Go: %s");
    hud_set_widget_visible(res, "laps_to_go", true);

    std::int32_t rec_sel = 0;
    if (to_go >= 0 && laps_per_gal > 0.01f) {
      const float need_gal =
          static_cast<float>(to_go + 1) / laps_per_gal - fuel_gal;
      if (need_gal <= 0.0f)
        rec_sel = 0;
      else if (need_gal <= 2.75f)
        rec_sel = 1; // Splash
      else if (need_gal <= 5.5f)
        rec_sel = 2; // 1/2 Can
      else if (need_gal <= 11.0f)
        rec_sel = 3; // 1 Can
      else if (need_gal <= 16.5f)
        rec_sel = 4; // 1 1/2 Cans
      else
        rec_sel = 5; // 2 Cans
    }
    const char *rec_ascii = "None";
    hud_fuel_res_id(rec_sel, &rec_ascii);
    hud_set_loc_fmt1(res, "fuel_recommended", 0x3ccbu, rec_ascii,
                     "Recommend: %s");
    hud_set_widget_visible(res, "fuel_recommended", true);
  } else {
    hud_set_widget_visible(res, "laps_to_go", false);
    hud_set_widget_visible(res, "fuel_recommended", false);
  }

  // Stock 0045F858..0045F8CC: add_fuel selection (0..5) highlighted in gold.
  const char *add_ascii = "None";
  const std::uint32_t add_id = hud_fuel_res_id(g_hud_pit.add_fuel_cans, &add_ascii);
  hud_set_loc_text(res, "add_fuel", add_id, add_ascii);
  hud_set_lbl_style(res, "add_fuel", 1);
  hud_set_widget_visible(res, "add_fuel", true);
}

// F4 (0045F9C0..0045FEF0): Live 3-Zone Tire Temperatures (OUT/MID/IN for LF, RF, LR, RR).
inline void hud_update_f4(HudBlackBoxState &st) {
  void *const res = st.resource;
  if (!res)
    return;
  const bool metric = (field<Word>(arena_cell(0x00895c74u), 0) != 0u);
  const auto *const setup = arena_cell(0x00c055c0u);
  static const char *const kCorners[4] = {"LF", "RF", "LR", "RR"};
  // Stock 0045F9D8..0045FAF7: widget & telemetry zone order is OUT, MID, IN.
  static const char *const kSuffix[3] = {"OUT", "MID", "IN"};
  for (std::uint32_t c = 0; c < 4u; ++c) {
    // Stock 0045FC45..0045FD14: optimal tire carcass temp (Kelvin) at 00BF3A74 + c*0xA39.
    const float opt_k = field<float>(arena_cell(0x00bf3a74u + c * 0x0a39u), 0);
    const float opt_f =
        (opt_k > 200.0f && opt_k < 600.0f)
            ? ((opt_k - 273.14999f) * 1.8f + 32.0f)
            : 215.0f;
    for (std::uint32_t t = 0; t < 3u; ++t) {
      // Live 3-zone carcass temperature (Celsius) exported by export_vehicle_telemetry_00560300
      // to 0x00BF6482 + c*0x10 + t*4.
      float temp_c =
          field<float>(arena_cell(0x00bf6482u + c * 0x10u + t * 4u), 0);
      if (!(temp_c > 1.0f && temp_c < 400.0f)) {
        temp_c = carsetup_read_float(setup, 0x4bu + 3u * c + t);
      }
      char wname[24] = {}, buf[16] = {};
      std::snprintf(wname, sizeof(wname), "%s_%s", kCorners[c], kSuffix[t]);
      if (temp_c > 1.0f && temp_c < 400.0f) {
        const float temp_f = temp_c * 1.8f + 32.0f;
        const std::int32_t disp =
            metric ? static_cast<std::int32_t>(temp_c + 0.5f)
                   : static_cast<std::int32_t>(temp_f + 0.1f);
        std::snprintf(buf, sizeof(buf), "%3d", disp);
        hud_set_lbl(res, wname, buf);
        // Stock 0045FC5D..0045FCF4: > opt+30F = red, > opt+10F = yellow, else white.
        if (temp_f > opt_f + 30.0f)
          hud_set_lbl_color(res, wname, 0xffff4040u);
        else if (temp_f > opt_f + 10.0f)
          hud_set_lbl_color(res, wname, 0xfff9f400u);
        else
          hud_set_lbl_color(res, wname, 0xffffffffu);
      } else {
        hud_set_lbl(res, wname, "--");
        hud_set_lbl_color(res, wname, 0xffffffffu);
      }
    }
  }
}

// F5 (0045FEF0..00460B90): Tire Pressures (Cold/Live Hot), Wear Bars & Change Toggles.
inline void hud_update_f5(HudBlackBoxState &st) {
  void *const res = st.resource;
  if (!res)
    return;
  const bool metric = (field<Word>(arena_cell(0x00895c74u), 0) != 0u);
  const auto *const setup = arena_cell(0x00c055c0u);
  static const char *const kCorners[4] = {"LF", "RF", "LR", "RR"};
  constexpr float kPsiToKpa = 6.8947568f;

  // Lookup localized "C:" (0x4BD5) and "H:" (0x4BD6) prefixes (stock 004607AE/00460868).
  char cold_pfx[16] = "C:";
  char hot_pfx[16] = "H:";
  {
    std::uint16_t wtmp[16] = {};
    if (menus::translate_layout_text_005f9730(
            menus::layout_text_catalog_00f72794, nullptr, 0x4bd5u, wtmp, 16u) &&
        wtmp[0] != 0u) {
      std::size_t n = 0;
      while (n + 1 < sizeof(cold_pfx) && wtmp[n] != 0u) {
        cold_pfx[n] = (wtmp[n] < 128u) ? static_cast<char>(wtmp[n]) : '?';
        ++n;
      }
      cold_pfx[n] = '\0';
    }
    wtmp[0] = 0u;
    if (menus::translate_layout_text_005f9730(
            menus::layout_text_catalog_00f72794, nullptr, 0x4bd6u, wtmp, 16u) &&
        wtmp[0] != 0u) {
      std::size_t n = 0;
      while (n + 1 < sizeof(hot_pfx) && wtmp[n] != 0u) {
        hot_pfx[n] = (wtmp[n] < 128u) ? static_cast<char>(wtmp[n]) : '?';
        ++n;
      }
      hot_pfx[n] = '\0';
    }
  }

  hud_sync_tire_change_flags();

  for (std::uint32_t c = 0; c < 4u; ++c) {
    char wname[32] = {}, buf[32] = {};
    const bool selected = (static_cast<std::int32_t>(c) == (g_hud_pit.f5_cursor & 3));

    // Stock 0046074A..00460776: highlight selected corner box (kind 0x00).
    std::snprintf(wname, sizeof(wname), "%sbox", kCorners[c]);
    hud_set_toggle_sprite(res, wname, selected);

    // Stock 00460776..00460810: target pit cold pressure ("C:%.1f").
    const float cold_psi = carsetup_read_float(setup, c) + g_hud_pit.psi_adjust[c];
    std::snprintf(wname, sizeof(wname), "num%spsiCold", kCorners[c]);
    if (metric)
      std::snprintf(buf, sizeof(buf), "%s%.0f", cold_pfx,
                    static_cast<double>(cold_psi * kPsiToKpa));
    else
      std::snprintf(buf, sizeof(buf), "%s%.1f", cold_pfx,
                    static_cast<double>(cold_psi));
    hud_set_lbl(res, wname, buf);
    hud_set_lbl_style(res, wname, selected ? 1 : 0);

    // Stock 00460810..004608B7: actual live hot tire pressure from 0x00BF6482 + c*0x10 + 0x0C
    // (exported in kPa by export_vehicle_telemetry_00560300 -> divide by kPsiToKpa for psi).
    const float live_hot_kpa =
        field<float>(arena_cell(0x00bf6482u + c * 0x10u + 0x0cu), 0);
    float hot_psi = (live_hot_kpa > 1.0f && live_hot_kpa < 2000.0f)
                        ? (live_hot_kpa / kPsiToKpa)
                        : carsetup_read_float(setup, 0x47u + c);
    std::snprintf(wname, sizeof(wname), "num%spsiHot", kCorners[c]);
    if (hot_psi > 1.0f && hot_psi < 300.0f) {
      if (metric)
        std::snprintf(buf, sizeof(buf), "%s%.0f", hot_pfx,
                      static_cast<double>(hot_psi * kPsiToKpa));
      else
        std::snprintf(buf, sizeof(buf), "%s%.1f", hot_pfx,
                      static_cast<double>(hot_psi));
      hud_set_lbl(res, wname, buf);
    } else {
      hud_set_lbl(res, wname, "--");
    }

    // Stock 004608B7..004608EE: tire change checkbox sprite (kind 0x00).
    std::snprintf(wname, sizeof(wname), "%schange", kCorners[c]);
    hud_set_toggle_sprite(res, wname, g_hud_pit.change_tire[c]);

    // Stock 004608EE..00460A22: wearbar (kind 0x06) + dangerDot (kind 0x06).
    const float wear = carsetup_read_float(setup, 0x57u + c);
    char wb_name[24] = {}, dd_name[24] = {};
    std::snprintf(wb_name, sizeof(wb_name), "%swearbar", kCorners[c]);
    std::snprintf(dd_name, sizeof(dd_name), "%sdangerDot", kCorners[c]);
    void *const wb = find_named_widget_any_kind(res, wb_name);
    void *const dd = find_named_widget_any_kind(res, dd_name);
    if (wb) {
      float clamped_wear = wear;
      if (clamped_wear < 0.0f)
        clamped_wear = 0.0f;
      if (clamped_wear > 1.0f)
        clamped_wear = 1.0f;
      if (void *const rect_spr = field<void *>(wb, 0x12)) {
        auto *const svtbl = field<void *const *>(rect_spr, 0);
        const std::int32_t scaled_w =
            static_cast<std::int32_t>((1.0f - clamped_wear) *
                                      static_cast<float>(st.wearbar_w[c]));
        if (svtbl && svtbl[0x24 / 4]) {
          reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                              std::int32_t)>(svtbl[0x24 / 4])(
              rect_spr, nullptr, scaled_w > 0 ? scaled_w : 0, st.wearbar_h[c]);
        }
        // Stock 004609BA..00460A17: green (<0.33), yellow (0.33..0.66).
        if (svtbl && svtbl[0x68 / 4]) {
          const std::uint32_t col =
              (clamped_wear >= 0.33f) ? 0xfff9f400u : 0xff63e84fu;
          reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
              svtbl[0x68 / 4])(rect_spr, nullptr, col);
        }
      }
      if (clamped_wear > 0.66f) {
        widget_hide(wb);
        if (dd)
          widget_show(dd);
      } else {
        widget_show(wb);
        if (dd)
          widget_hide(dd);
      }
    }
  }
}

// F6 (00460B90..00461040): Wedge / Cross Weight.
inline void hud_update_f6(HudBlackBoxState &st) {
  void *const res = st.resource;
  if (!res)
    return;
  const bool metric = (field<Word>(arena_cell(0x00895c74u), 0) != 0u);
  const auto *const setup = arena_cell(0x00c055c0u);
  const std::int32_t cur_lbs =
      static_cast<std::int32_t>(static_cast<std::int16_t>(
          carsetup_read_word(setup, 0x40u)));
  // Stock 00460CD0: cross% = |(lbs + total_weight_lbs) / (2 * total_weight_lbs) * 100|
  // Cup car total weight = 3400 lbs (half = 1700 lbs).
  constexpr float kCarWeightLbs = 3400.0f;
  const float cur_pct =
      std::fabs((static_cast<float>(cur_lbs) + kCarWeightLbs) /
                (2.0f * kCarWeightLbs) * 100.0f);
  const std::int32_t adj_lbs = cur_lbs + g_hud_pit.wedge_delta_lbs;
  const float adj_pct =
      std::fabs((static_cast<float>(adj_lbs) + kCarWeightLbs) /
                (2.0f * kCarWeightLbs) * 100.0f);

  // Stock 00460DF5..00460F22: format BOTH weight and % into numLBS / numLBSAdjust
  // using PapyRes 0x291C ("%1 lbs. (%2%%)") and HIDE numPctCross & numPctAdjust
  // so wedge is never duplicated and always shows exact units!
  char s_wt[24] = {}, s_pct[24] = {}, buf[64] = {};
  if (metric) {
    const std::int32_t cur_kg =
        static_cast<std::int32_t>(static_cast<float>(cur_lbs) * 0.453592f);
    std::snprintf(buf, sizeof(buf), "%d kg (%2.1f%%)", cur_kg,
                  static_cast<double>(cur_pct));
    hud_set_lbl(res, "numLBS", buf);
    const std::int32_t adj_kg =
        static_cast<std::int32_t>(static_cast<float>(adj_lbs) * 0.453592f);
    std::snprintf(buf, sizeof(buf), "%d kg (%2.1f%%)", adj_kg,
                  static_cast<double>(adj_pct));
    hud_set_lbl(res, "numLBSAdjust", buf);
  } else {
    std::snprintf(s_wt, sizeof(s_wt), "%d", cur_lbs);
    std::snprintf(s_pct, sizeof(s_pct), "%2.1f", static_cast<double>(cur_pct));
    hud_set_loc_fmt2(res, "numLBS", 0x291cu, s_wt, s_pct, "%s lbs. (%s%%)");
    std::snprintf(s_wt, sizeof(s_wt), "%d", adj_lbs);
    std::snprintf(s_pct, sizeof(s_pct), "%2.1f", static_cast<double>(adj_pct));
    hud_set_loc_fmt2(res, "numLBSAdjust", 0x291cu, s_wt, s_pct,
                     "%s lbs. (%s%%)");
  }
  hud_set_lbl_style(res, "numLBSAdjust", 1);
  hud_set_widget_visible(res, "numPctCross", false);
  hud_set_widget_visible(res, "numPctAdjust", false);
}

// F7 (00461040..004613A0): Track Bar.
inline void hud_update_f7(HudBlackBoxState &st) {
  void *const res = st.resource;
  if (!res)
    return;
  const bool metric = (field<Word>(arena_cell(0x00895c74u), 0) != 0u);
  const auto *const setup = arena_cell(0x00c055c0u);
  // Stock 00461212: reads setup param 0x2E (Right Track Bar height in inches),
  // NOT 0x16! Fallback to 0x2D (Left Track Bar) if 0x2E is 0.
  float cur_in = carsetup_read_float(setup, 0x2eu);
  if (cur_in <= 0.001f)
    cur_in = carsetup_read_float(setup, 0x2du);
  const float adj_in = cur_in + g_hud_pit.trackbar_delta_in;
  char buf[32] = {};
  if (metric) {
    std::snprintf(buf, sizeof(buf), "%.1f cm",
                  static_cast<double>(cur_in * 2.54f));
    hud_set_lbl(res, "numTrkBarCrnt", buf);
    std::snprintf(buf, sizeof(buf), "%.1f cm",
                  static_cast<double>(adj_in * 2.54f));
    hud_set_lbl(res, "numTrkBarAdj", buf);
  } else {
    // Stock 00734C0C / 00734C18: L"%.2f\""
    std::snprintf(buf, sizeof(buf), "%.2f\"", static_cast<double>(cur_in));
    hud_set_lbl(res, "numTrkBarCrnt", buf);
    std::snprintf(buf, sizeof(buf), "%.2f\"", static_cast<double>(adj_in));
    hud_set_lbl(res, "numTrkBarAdj", buf);
  }
  hud_set_lbl_style(res, "numTrkBarAdj", 1);
}

// F8 (004613A0..00461700): Grille Tape.
inline void hud_update_f8(HudBlackBoxState &st) {
  void *const res = st.resource;
  if (!res)
    return;
  const auto *const setup = arena_cell(0x00c055c0u);
  const std::int32_t cur_pct =
      static_cast<std::int32_t>(carsetup_read_word(setup, 0x3bu));
  std::int32_t adj_pct = cur_pct + g_hud_pit.tape_delta_pct;
  if (adj_pct < 0)
    adj_pct = 0;
  if (adj_pct > 100)
    adj_pct = 100;
  char buf[24] = {};
  std::snprintf(buf, sizeof(buf), "%d%%", cur_pct);
  hud_set_lbl(res, "numGrilleTapeCrnt", buf);
  std::snprintf(buf, sizeof(buf), "%d%%", adj_pct);
  hud_set_lbl(res, "numGrilleTapeAdj", buf);
  hud_set_lbl_style(res, "numGrilleTapeAdj", 1);
}

// F10 (004621D0..00462880): Pit Stop Summary (opened by F9/F10).
inline void hud_update_f10(HudBlackBoxState &st) {
  void *const res = st.resource;
  if (!res)
    return;
  // Stock 004623E4..00462425: txtFuel
  const char *fuel_ascii = "None";
  const std::uint32_t fuel_id =
      hud_fuel_res_id(g_hud_pit.add_fuel_cans, &fuel_ascii);
  hud_set_loc_text(res, "txtFuel", fuel_id, fuel_ascii);

  // Stock 00462425..00462466: txtTires
  const char *tires_ascii = "None";
  const std::uint32_t tires_id =
      hud_tires_res_id(g_hud_pit.tire_change_mode, &tires_ascii);
  hud_set_loc_text(res, "txtTires", tires_id, tires_ascii);

  // Stock 00462466..00462637: txtAdjust1..txtAdjust4 pack ONLY modified items
  // in exact stock order: Tire Pressure (0x3CD7), Wedge (0x3CD8),
  // Track Bar (0x3CD9), Grille Tape (0x3CDA); otherwise "None" (0x2714) in #1.
  static const char *const kAdjNames[4] = {"txtAdjust1", "txtAdjust2",
                                           "txtAdjust3", "txtAdjust4"};
  hud_set_loc_text(res, kAdjNames[0], 0x2714u, "None");
  for (int i = 1; i < 4; ++i)
    hud_set_lbl(res, kAdjNames[i], "");

  int slot = 0;
  bool psi_changed = false;
  for (int c = 0; c < 4; ++c) {
    if (std::fabs(g_hud_pit.psi_adjust[c]) > 0.01f)
      psi_changed = true;
  }
  if (psi_changed && slot < 4)
    hud_set_loc_text(res, kAdjNames[slot++], 0x3cd7u, "Tire Pressure");
  if (g_hud_pit.wedge_delta_lbs != 0 && slot < 4)
    hud_set_loc_text(res, kAdjNames[slot++], 0x3cd8u, "Wedge");
  if (std::fabs(g_hud_pit.trackbar_delta_in) > 0.01f && slot < 4)
    hud_set_loc_text(res, kAdjNames[slot++], 0x3cd9u, "Track Bar");
  if (g_hud_pit.tape_delta_pct != 0 && slot < 4)
    hud_set_loc_text(res, kAdjNames[slot++], 0x3cdau, "Grille Tape");

  // Stock 00462637..0046269D: lblRepair + txtRepair ("YES" 0x3F1 / "NO" 0x3F2)
  hud_set_loc_text(res, "txtRepair", g_hud_pit.repair_damage ? 0x3f1u : 0x3f2u,
                   g_hud_pit.repair_damage ? "YES" : "NO");
  hud_set_lbl_style(res, "txtRepair", 1);
  hud_set_widget_visible(res, "lblRepair", true);
  hud_set_widget_visible(res, "txtRepair", true);
}

inline void hud_tick_blackbox(HudBlackBoxState &st, const DrivingViewport3D *vp) {
  if (!st.resource || st.active_fbox < 0 || !st.has_any_fbox)
    return;
  const std::int32_t now = network::interrupt_count_005f7cd0();
  if (st.last_refresh_tick != 0 && (now - st.last_refresh_tick) < 6) // ~6 Hz
    return;
  st.last_refresh_tick = now;

  const std::int32_t focus_car = hud_resolve_focus_car(vp);
  const bool replay_active = hud_is_replay_active();
  const std::int32_t session_idx = hud_active_session_index();

  switch (st.active_fbox) {
  case 0: hud_update_f1(st, focus_car, replay_active, session_idx); break;
  case 1: hud_update_f2(st, focus_car, replay_active, session_idx); break;
  case 2: hud_update_f3(st, session_idx, replay_active); break;
  case 3: hud_update_f4(st); break;
  case 4: hud_update_f5(st); break;
  case 5: hud_update_f6(st); break;
  case 6: hud_update_f7(st); break;
  case 7: hud_update_f8(st); break;
  case 9: hud_update_f10(st); break;
  default: break;
  }
}

// Dispatch a normalized BlackBox action code (0x31..0x3F):
//   0x31..0x38 = F1..F8 -> f1..f8 (indices 0..7)
//   0x39..0x3A = F9/F10 -> f10 (Pit Stop Summary, stock 0046286C/00462A2F; fallback f9)
//   0x3B = Right, 0x3C = Left, 0x3D = Down, 0x3E = Up, 0x3F = Space.
inline bool hud_dispatch_blackbox_action(HudBlackBoxState &st, Word code) {
  // Stock 004629C0: 0x31..0x3A = F1..F10.
  if (code >= 0x31u && code <= 0x3au) {
    std::int32_t idx = static_cast<std::int32_t>(code - 0x31u);
    if (code == 0x39u || code == 0x3au) {
      idx = st.fbox_groups[9] ? 9 : 8;
    }
    hud_show_fbox(st, (st.active_fbox == idx) ? -1 : idx);
    return true;
  }
  if (st.active_fbox < 0)
    return false;

  const auto *const setup = arena_cell(0x00c055c0u);

  // Space (0x3F):
  //   F2  (0045D94A): toggle Standings <-> Relative
  //   F5  (004602DF): cycle All -> None -> Left Sides -> Right Sides -> All (cmd 0)
  //   F10 (00462330): toggle Repair Damage YES/NO (cmd 6)
  if (code == 0x3fu) {
    if (st.active_fbox == 1) {
      st.f2_mode = (st.f2_mode == 0) ? 1 : 0;
      st.last_refresh_tick = 0;
      return true;
    }
    if (st.active_fbox == 4) {
      g_hud_pit.tire_change_mode =
          (g_hud_pit.tire_change_mode == 0) ? 3 : (g_hud_pit.tire_change_mode - 1);
      hud_sync_tire_change_flags();
      const std::uint32_t left_flag =
          (g_hud_pit.tire_change_mode == 0 || g_hud_pit.tire_change_mode == 2)
              ? 1u
              : 0u;
      const std::uint32_t right_flag =
          (g_hud_pit.tire_change_mode == 0 || g_hud_pit.tire_change_mode == 1)
              ? 1u
              : 0u;
      hud_submit_pit_cmd_005711e0(0u, left_flag, right_flag);
      st.last_refresh_tick = 0;
      return true;
    }
    if (st.active_fbox == 9) {
      g_hud_pit.repair_damage = !g_hud_pit.repair_damage;
      hud_submit_pit_cmd_005711e0(6u, g_hud_pit.repair_damage ? 1u : 0u, 0u);
      st.last_refresh_tick = 0;
      return true;
    }
    return false;
  }

  // Arrow action codes: 0x3B=Right, 0x3C=Left, 0x3D=Down, 0x3E=Up.
  if (code >= 0x3bu && code <= 0x3eu) {
    const bool is_right = (code == 0x3bu);
    const bool is_left = (code == 0x3cu);
    const bool is_down = (code == 0x3du);
    const bool is_up = (code == 0x3eu);

    if (st.active_fbox == 1) {
      if (is_up) {
        if (st.f2_mode == 0)
          st.f2_standings_scroll -= 1;
        else
          st.f2_relative_scroll -= 1;
      } else if (is_down) {
        if (st.f2_mode == 0)
          st.f2_standings_scroll += 1;
        else
          st.f2_relative_scroll += 1;
      } else {
        if (st.f2_mode == 1)
          st.f2_relative_scroll = 0;
        else
          st.f2_mode = 1;
      }
      st.last_refresh_tick = 0;
      return true;
    }
    if (st.active_fbox == 2 && (is_left || is_right)) {
      // Stock 0045F246..0045F290: 0..5 cans, cmd_type = 1.
      g_hud_pit.add_fuel_cans += is_right ? 1 : -1;
      if (g_hud_pit.add_fuel_cans < 0)
        g_hud_pit.add_fuel_cans = 0;
      if (g_hud_pit.add_fuel_cans > 5)
        g_hud_pit.add_fuel_cans = 5;
      hud_submit_pit_cmd_005711e0(
          1u, static_cast<std::uint32_t>(g_hud_pit.add_fuel_cans), 0u);
      st.last_refresh_tick = 0;
      return true;
    }
    if (st.active_fbox == 4) {
      // Stock 00460327..00460413: Up/Down moves corner cursor; Left/Right adjusts
      // selected corner cold pressure by [008B2140] (fallback 0.5 psi), cmd_type = 2.
      if (is_up) {
        g_hud_pit.f5_cursor = (g_hud_pit.f5_cursor + 3) & 3;
      } else if (is_down) {
        g_hud_pit.f5_cursor = (g_hud_pit.f5_cursor + 1) & 3;
      } else {
        const std::uint32_t c = static_cast<std::uint32_t>(g_hud_pit.f5_cursor & 3);
        float step = field<float>(arena_cell(0x008b2140u), 0);
        if (!(step > 0.01f && step < 10.0f))
          step = 0.5f;
        float min_psi = field<float>(arena_cell(0x008b33b4u), 0);
        float max_psi = field<float>(arena_cell(0x008b33d4u), 0);
        if (!(min_psi > 1.0f && max_psi > min_psi)) {
          min_psi = 15.0f;
          max_psi = 65.0f;
        }
        const float base_psi = carsetup_read_float(setup, c);
        float target = base_psi + g_hud_pit.psi_adjust[c] + (is_right ? step : -step);
        if (target < min_psi)
          target = min_psi;
        if (target > max_psi)
          target = max_psi;
        g_hud_pit.psi_adjust[c] = target - base_psi;
        hud_submit_pit_cmd_005711e0(2u, c, hud_float_bits(target));
      }
      st.last_refresh_tick = 0;
      return true;
    }
    if (st.active_fbox == 5 && (is_left || is_right)) {
      // Stock 00460C8F..00460CC3: adjust wedge by [008B2180] (fallback 6 lbs), cmd_type = 3.
      std::int32_t step = field<std::int32_t>(arena_cell(0x008b2180u), 0);
      if (step <= 0 || step > 50)
        step = 6;
      std::int32_t min_w = field<std::int32_t>(arena_cell(0x008b33b0u), 0);
      std::int32_t max_w = field<std::int32_t>(arena_cell(0x008b33d0u), 0);
      if (max_w <= min_w) {
        min_w = -100;
        max_w = 100;
      }
      const std::int32_t cur_lbs = static_cast<std::int32_t>(
          static_cast<std::int16_t>(carsetup_read_word(setup, 0x40u)));
      std::int32_t target =
          cur_lbs + g_hud_pit.wedge_delta_lbs + (is_right ? step : -step);
      if (target < min_w)
        target = min_w;
      if (target > max_w)
        target = max_w;
      g_hud_pit.wedge_delta_lbs = target - cur_lbs;
      hud_submit_pit_cmd_005711e0(3u, static_cast<std::uint32_t>(target), 0u);
      st.last_refresh_tick = 0;
      return true;
    }
    if (st.active_fbox == 6 && (is_left || is_right)) {
      // Stock 004610EF..00461124: adjust track bar by [008B3D98] (fallback 0.25 in), cmd_type = 4.
      float step = field<float>(arena_cell(0x008b3d98u), 0);
      if (!(step > 0.01f && step < 5.0f))
        step = 0.25f;
      float min_tb = field<float>(arena_cell(0x008b33b8u), 0);
      float max_tb = field<float>(arena_cell(0x008b33c4u), 0);
      if (!(max_tb > min_tb && max_tb < 30.0f)) {
        min_tb = 6.0f;
        max_tb = 12.0f;
      }
      float cur_in = carsetup_read_float(setup, 0x2eu);
      if (cur_in <= 0.001f)
        cur_in = carsetup_read_float(setup, 0x2du);
      float target = cur_in + g_hud_pit.trackbar_delta_in + (is_right ? step : -step);
      if (target < min_tb)
        target = min_tb;
      if (target > max_tb)
        target = max_tb;
      g_hud_pit.trackbar_delta_in = target - cur_in;
      hud_submit_pit_cmd_005711e0(4u, hud_float_bits(target), 0u);
      st.last_refresh_tick = 0;
      return true;
    }
    if (st.active_fbox == 7 && (is_left || is_right)) {
      // Stock 0046144F..00461483: adjust grille tape by [008B441C] (fallback 5%), cmd_type = 5.
      std::int32_t step = field<std::int32_t>(arena_cell(0x008b441cu), 0);
      if (step <= 0 || step > 50)
        step = 5;
      std::int32_t min_t = field<std::int32_t>(arena_cell(0x008b33dcu), 0);
      std::int32_t max_t = field<std::int32_t>(arena_cell(0x008b4b74u), 0);
      if (max_t <= min_t) {
        min_t = 0;
        max_t = 100;
      }
      const std::int32_t cur_pct =
          static_cast<std::int32_t>(carsetup_read_word(setup, 0x3bu));
      std::int32_t target =
          cur_pct + g_hud_pit.tape_delta_pct + (is_right ? step : -step);
      if (target < min_t)
        target = min_t;
      if (target > max_t)
        target = max_t;
      g_hud_pit.tape_delta_pct = target - cur_pct;
      hud_submit_pit_cmd_005711e0(5u, static_cast<std::uint32_t>(target), 0u);
      st.last_refresh_tick = 0;
      return true;
    }
  }
  return false;
}

// Handle F1..F10 keys, Relative toggle, and interactive BlackBox arrow/space keys.
// Stock NR2003.exe 004629A0 (BlackBoxManager::onEvent) & 0045D930 (F2::onAction).
inline bool hud_handle_blackbox_event(HudBlackBoxState &st, const Word *event) {
  if (!event || !st.has_any_fbox)
    return false;

  // InputProfile action events (0x0B0D)
  if (event[0] == 0x0b0du)
    return hud_dispatch_blackbox_action(st, event[1]);

  // Raw keyboard events (0x0B0B):
  // When InputProfile filter bit 1 (0x00D3B028 & 2, active while driving) is set,
  // sample_input_profiles() (0057ABC0) already translates F1..F10 (0xC5..0xCE),
  // Right/Left/Down/Up (0x27/0x25/0x28/0x26), and Space (0x20) into 0x0B0D
  // action events (0x31..0x3A, 0x3B..0x3F). Handling those same keys on 0x0B0B
  // as well caused a double-dispatch (0x0B0B opened the F-box, then 0x0B0D
  // toggled it right back off 1 frame later, and arrows/Space fired twice).
  // Only fall back to raw 0x0B0B for F1..F10 / arrows / Space when filter bit 1
  // is inactive (e.g. fullrpy.win with filter 4).
  if (event[0] == 0x0b0bu) {
    const Word raw = event[1];
    const bool input_profile_handles_fkeys =
        (field<std::uint32_t>(arena_cell(0x00d3b028u), 0) & 2u) != 0u;
    if (!input_profile_handles_fkeys) {
      if (raw >= 0xc500u && raw <= 0xce00u && (raw & 0xffu) == 0u) {
        const Word fcode = static_cast<Word>(0x31u + ((raw >> 8) - 0xc5u));
        return hud_dispatch_blackbox_action(st, fcode);
      }
      if (st.active_fbox >= 0) {
        if (raw == 0x2700u) return hud_dispatch_blackbox_action(st, 0x3bu); // Right
        if (raw == 0x2500u) return hud_dispatch_blackbox_action(st, 0x3cu); // Left
        if (raw == 0x2800u) return hud_dispatch_blackbox_action(st, 0x3du); // Down
        if (raw == 0x2600u) return hud_dispatch_blackbox_action(st, 0x3eu); // Up
        if (raw == 0x20u)   return hud_dispatch_blackbox_action(st, 0x3fu); // Space
      }
    }
    const unsigned char ch = static_cast<unsigned char>(raw & 0xffu);
    if (raw <= 0xffu && (ch == 'r' || ch == 'R')) {
      if (st.active_fbox == 1 && st.f2_mode == 1) {
        hud_show_fbox(st, -1);
      } else {
        st.f2_mode = 1;
        st.f2_relative_scroll = 0;
        hud_show_fbox(st, 1);
      }
      return true;
    }
  }
  return false;
}

// ============================================================================
// Full Replay (fullrpy.win / fullrpy.lyt) Laptimes, Standings & 'S' Key Overlay
//   Stock 004BF870 (008B99A0):
//     Back_Standings (007426FC)
//     Panel 0: Standings  (008D04A8) -> tblStandings,  lblStandingsTitle
//     Panel 1: FastestLap (008D05C8) -> tblFastestLap, lblFastestLapTitle
//     Panel 2: LapInfo    (008D0834) -> tblLapInfo,    lblLapInfoTitle
//     Panel 3: Relative   (rendered on tblStandings when fullrpy.lyt lacks f2)
// ============================================================================

struct FullRpyOverlayState {
  void *resource;
  void *back_standings;
  void *grp_standings;
  void *grp_fastest_lap;
  void *grp_lap_info;
  void *tbl_standings;
  void *tbl_fastest_lap;
  void *tbl_lap_info;
  void *inp_lap;
  bool visible;
  std::int32_t active_module; // 0=Standings, 1=FastestLap, 2=LapInfo, 3=Relative
  std::int32_t scroll_offset;
  std::int32_t last_refresh_tick;
  std::int32_t last_focus_car;
};

static FullRpyOverlayState g_fullrpy_overlay = {};

inline void fullrpy_overlay_sync_visibility() {
  auto &ov = g_fullrpy_overlay;
  const bool vis = ov.visible;
  if (ov.back_standings) {
    if (vis) widget_show(ov.back_standings);
    else widget_hide(ov.back_standings);
  }
  const bool show_standings = vis && (ov.active_module == 0 || ov.active_module == 3);
  const bool show_fastest = vis && (ov.active_module == 1);
  const bool show_lapinfo = vis && (ov.active_module == 2);

  if (ov.grp_standings) {
    if (show_standings) widget_show(ov.grp_standings);
    else widget_hide(ov.grp_standings);
  }
  if (ov.grp_fastest_lap) {
    if (show_fastest) widget_show(ov.grp_fastest_lap);
    else widget_hide(ov.grp_fastest_lap);
  }
  if (ov.grp_lap_info) {
    if (show_lapinfo) widget_show(ov.grp_lap_info);
    else widget_hide(ov.grp_lap_info);
  }
  ov.last_refresh_tick = 0;
}

// ============================================================================
// Stock FPS Counter ('F' key, 0x0B0D action 0x46) &
// Communication Meters ('Ctrl+C' / 'C', 0x0B0D action 0x45)
//
// Stock NR2003.exe addresses:
//   - showFrameRate  (player.ini): byte [0x00897F60] (00444750 / 00445740 / 00445750)
//   - showCommMeters (player.ini): byte [0x00897F61] (00444850 / 004457C0 / 004457D0)
//   - Smoothed FPS float:          float [0x00F72820] (advance_registry_timing_0060fcb0)
//   - FPS widgets (driving/fullrpy): frameRateGroup, txtFrameRate, shdFrameRate
//       (00473FAE..00473FF4, 0047520D..00475293, 004777D6..00477815, 00478D10..00478D94)
//       Format: "%2.2f %s" (00737270) with PapyRes 0x3AB2 suffix ("fps")
//   - Comm meters (driving.lyt):   grpLQS_Meters, Latency_BkgrndBar, Latency_Tab,
//       Quality_BkgrndBar, Quality_Tab, Skew_BkgrndBar, Skew_Tab
//       (00473B01..00473C13, 00474D0D..00474F64, bar helper 00475580..00475748)
//   - Live Comm stats provider:    read_audio_levels_0059f200 -> 0x00DACEF8
//       (+0x00 latency_s, +0x04 avg_latency_s, +0x08 quality_01, +0x10 skew_s)
// ============================================================================

} // namespace
void __cdecl read_audio_levels_0059f200(void **output, std::uint32_t);
namespace {

struct HudFpsCommState {
  void *resource;
  void *grp_fps;
  void *txt_fps;
  void *shd_fps;
  void *grp_comm;
  void *lat_bg;
  void *lat_tab;
  void *qual_bg;
  void *qual_tab;
  void *skew_bg;
  void *skew_tab;
  char fps_suffix[32];
  bool fps_visible;
  bool comm_visible;
};

static HudFpsCommState g_driving_fps_comm = {};
static HudFpsCommState g_fullrpy_fps_comm = {};

inline bool hud_get_show_fps_00445740() {
  return field<std::uint8_t>(arena_cell(0x00897f60u), 0) != 0u;
}

inline void hud_set_show_fps_00445750(bool on) {
  field<std::uint8_t>(arena_cell(0x00897f60u), 0) = on ? 1u : 0u;
}

inline bool hud_get_show_comm_004457c0() {
  return field<std::uint8_t>(arena_cell(0x00897f61u), 0) != 0u;
}

inline void hud_set_show_comm_004457d0(bool on) {
  field<std::uint8_t>(arena_cell(0x00897f61u), 0) = on ? 1u : 0u;
}

inline void hud_set_text_sprite_ascii(void *lbl, const char *text) {
  if (!lbl || !text)
    return;
  if (menus::layout_control_kind_00609e80(lbl, nullptr) != 5u)
    return;
  void **const holder = field<void **>(lbl, 0x1ae);
  if (!holder || !*holder)
    return;
  void *const sprite = *holder;
  auto *const vtbl = field<void *const *>(sprite, 0);
  if (vtbl && vtbl[0x6c / 4]) {
    reinterpret_cast<void(__fastcall *)(void *, void *, const char *)>(
        vtbl[0x6c / 4])(sprite, nullptr, text);
  }
}

// Stock NR2003.exe 00475580..00475748: position, size, and color a FilledRect
// meter tab inside its background bar.
//   centered == 0: grows upward from bottom (Latency, Quality)
//   centered == 1: grows up/down from vertical midpoint (Skew)
inline void hud_update_comm_meter_bar_00475580(bool centered, void *bkgrnd_bar,
                                               void *tab, float min_val,
                                               float max_val, float val,
                                               std::uint32_t bgra) {
  if (!bkgrnd_bar || !tab)
    return;
  if (val < min_val)
    val = min_val;
  if (val > max_val)
    val = max_val;

  std::int32_t rc[4] = {};
  auto *const bvtbl = field<void *const *>(bkgrnd_bar, 0);
  if (!bvtbl || !bvtbl[0x64 / 4])
    return;
  reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t *)>(
      bvtbl[0x64 / 4])(bkgrnd_bar, nullptr, rc);

  const std::int32_t w = rc[2] - rc[0] + 1;
  const std::int32_t h = rc[3] - rc[1] + 1;
  if (w <= 0 || h <= 0)
    return;
  const std::int32_t half_h = h >> 1;

  std::int32_t bar_h = 0;
  std::int32_t bar_y = rc[1];
  const float span = max_val - min_val;
  if (span > 1e-6f) {
    if (centered) {
      const float mid = (min_val + max_val) * 0.5f;
      if (val >= mid) {
        const float half_span = max_val - mid;
        bar_h = (half_span > 1e-6f)
                    ? static_cast<std::int32_t>(
                          ((val - mid) / half_span) * static_cast<float>(half_h) +
                          0.5f)
                    : 0;
        bar_y = (half_h - bar_h) + rc[1] + 1;
      } else {
        const float half_span = mid - min_val;
        bar_h = (half_span > 1e-6f)
                    ? static_cast<std::int32_t>(
                          ((mid - val) / half_span) * static_cast<float>(half_h) +
                          0.5f)
                    : 0;
        bar_y = half_h + rc[1];
      }
    } else {
      bar_h = static_cast<std::int32_t>(
          ((val - min_val) / span) * static_cast<float>(h) + 0.5f);
      bar_y = rc[3] - bar_h + 1;
    }
  }

  void *const inner = field<void *>(tab, 0x12);
  if (!inner)
    return;
  auto *const svtbl = field<void *const *>(inner, 0);
  if (!svtbl)
    return;
  if (bar_h > 0) {
    if (svtbl[0x1c / 4]) {
      reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                          std::int32_t)>(svtbl[0x1c / 4])(
          inner, nullptr, rc[0], bar_y);
    }
    if (svtbl[0x24 / 4]) {
      reinterpret_cast<void(__fastcall *)(void *, void *, std::int32_t,
                                          std::int32_t)>(svtbl[0x24 / 4])(
          inner, nullptr, w, bar_h);
    }
    if (svtbl[0x68 / 4]) {
      reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
          svtbl[0x68 / 4])(inner, nullptr, bgra);
    }
  } else if (svtbl[0x68 / 4]) {
    // Stock 004756FB..0047573E: clear color to transparent when bar height <= 0.
    reinterpret_cast<void(__fastcall *)(void *, void *, std::uint32_t)>(
        svtbl[0x68 / 4])(inner, nullptr, 0x00000000u);
  }
}

inline void hud_bind_fps_comm(HudFpsCommState &st, void *resource,
                              bool with_comm) {
  std::memset(&st, 0, sizeof(st));
  st.resource = resource;
  std::snprintf(st.fps_suffix, sizeof(st.fps_suffix), "fps");
  if (!resource)
    return;

  // Load localized "fps" suffix (stock 004738CE: PapyRes 0x3AB2).
  std::uint16_t wbuf[32] = {};
  if (menus::translate_layout_text_005f9730(
          menus::layout_text_catalog_00f72794, nullptr, 0x3ab2u, wbuf, 32u) &&
      wbuf[0] != 0u) {
    std::size_t n = 0;
    while (n < sizeof(st.fps_suffix) - 1 && wbuf[n] != 0u) {
      st.fps_suffix[n] = (wbuf[n] < 0x80u) ? static_cast<char>(wbuf[n]) : '?';
      ++n;
    }
    st.fps_suffix[n] = '\0';
  }

  st.grp_fps = find_named_widget_any_kind(resource, "frameRateGroup");
  st.txt_fps = find_named_widget_any_kind(resource, "txtFrameRate");
  st.shd_fps = find_named_widget_any_kind(resource, "shdFrameRate");
  if (st.grp_fps) {
    widget_hide(st.grp_fps);
    st.fps_visible = false;
  }

  if (with_comm) {
    st.grp_comm = find_named_widget_any_kind(resource, "grpLQS_Meters");
    st.lat_bg = find_named_widget_any_kind(resource, "Latency_BkgrndBar");
    st.lat_tab = find_named_widget_any_kind(resource, "Latency_Tab");
    st.qual_bg = find_named_widget_any_kind(resource, "Quality_BkgrndBar");
    st.qual_tab = find_named_widget_any_kind(resource, "Quality_Tab");
    st.skew_bg = find_named_widget_any_kind(resource, "Skew_BkgrndBar");
    st.skew_tab = find_named_widget_any_kind(resource, "Skew_Tab");
    if (st.grp_comm) {
      widget_hide(st.grp_comm);
      st.comm_visible = false;
    }
  }
}

inline void hud_tick_fps_comm(HudFpsCommState &st) {
  if (!st.resource)
    return;

  // 1. FPS Counter (stock 0047520D..00475293 & 00478D10..00478D94).
  if (st.grp_fps) {
    if (hud_get_show_fps_00445740()) {
      const float fps = field<float>(arena_cell(0x00f72820u), 0);
      char buf[64] = {};
      std::snprintf(buf, sizeof(buf), "%2.2f %s", static_cast<double>(fps),
                    st.fps_suffix);
      hud_set_text_sprite_ascii(st.txt_fps, buf);
      hud_set_text_sprite_ascii(st.shd_fps, buf);
      if (!st.fps_visible) {
        widget_show(st.grp_fps);
        st.fps_visible = true;
      }
    } else if (st.fps_visible) {
      widget_hide(st.grp_fps);
      st.fps_visible = false;
    }
  }

  // 2. Communication Meters L/Q/S (stock 00474D0D..00474F64).
  if (st.grp_comm) {
    if (hud_get_show_comm_004457c0()) {
      if (!st.comm_visible) {
        widget_show(st.grp_comm);
        st.comm_visible = true;
      }
      void *comm_raw = nullptr;
      ::nr2003::core::read_audio_levels_0059f200(&comm_raw, 0u);
      const auto *const comm = static_cast<const std::uint8_t *>(comm_raw);
      const float latency =
          comm ? hud_fkeys_detail::hud_read<float>(comm, 0x00u) : 0.0f;
      const float quality =
          comm ? hud_fkeys_detail::hud_read<float>(comm, 0x08u) : 1.0f;
      const float skew =
          comm ? hud_fkeys_detail::hud_read<float>(comm, 0x10u) : 0.0f;

      // Exact stock BGRA colors (00474D5B..00474D95):
      constexpr std::uint32_t kGreen = 0xff63e84fu;
      constexpr std::uint32_t kYellow = 0xfffaaa02u;
      constexpr std::uint32_t kRed = 0xfff90825u;

      // Latency (L): [0.0..1.0s], <=0.15 green, <=0.35 yellow, >0.35 red.
      const std::uint32_t lat_col =
          (latency <= 0.15f) ? kGreen : ((latency <= 0.35f) ? kYellow : kRed);
      hud_update_comm_meter_bar_00475580(false, st.lat_bg, st.lat_tab, 0.0f,
                                         1.0f, latency, lat_col);

      // Quality (Q): plots (1.0 - quality) in [0.0..0.5], >=0.95 green, >=0.75 yellow, <0.75 red.
      const std::uint32_t qual_col =
          (quality >= 0.95f) ? kGreen : ((quality >= 0.75f) ? kYellow : kRed);
      hud_update_comm_meter_bar_00475580(false, st.qual_bg, st.qual_tab, 0.0f,
                                         0.5f, 1.0f - quality, qual_col);

      // Skew (S): centered in [-1.0..+1.0s], |s|<0.20 green, |s|<=0.40 yellow, >0.40 red.
      const float abs_skew = std::fabs(skew);
      const std::uint32_t skew_col =
          (abs_skew < 0.20f) ? kGreen : ((abs_skew <= 0.40f) ? kYellow : kRed);
      hud_update_comm_meter_bar_00475580(true, st.skew_bg, st.skew_tab, -1.0f,
                                         1.0f, skew, skew_col);
    } else if (st.comm_visible) {
      widget_hide(st.grp_comm);
      st.comm_visible = false;
    }
  }
}

// Handle stock FPS ('F' -> 0x0B0D 0x46) and Comm Meters ('Ctrl+C' -> 0x0B0D 0x45)
// toggle keys without double-toggling against InputProfile filters.
inline bool hud_handle_fps_comm_event(HudFpsCommState &st, const Word *event,
                                      bool allow_comm) {
  if (!event || !st.resource)
    return false;

  if (event[0] == 0x0b0du) {
    if (event[1] == 0x46u && st.grp_fps) {
      hud_set_show_fps_00445750(!hud_get_show_fps_00445740());
      hud_tick_fps_comm(st);
      return true;
    }
    if (event[1] == 0x45u && allow_comm && st.grp_comm) {
      hud_set_show_comm_004457d0(!hud_get_show_comm_004457c0());
      hud_tick_fps_comm(st);
      return true;
    }
    return false;
  }

  if (event[0] == 0x0b0bu && event[1] <= 0xffu) {
    const unsigned char ch = static_cast<unsigned char>(event[1]);
    const std::uint32_t filter_mask =
        field<std::uint32_t>(arena_cell(0x00d3b028u), 0);
    // InputProfile filter bits 1 (driving=2) and 2 (fullrpy=4) bind 'F' -> 0x46
    // and 'Ctrl+C' -> 0x45. Only fall back on raw 0x0B0B when those are inactive.
    if ((ch == 'f' || ch == 'F') && st.grp_fps && (filter_mask & 6u) == 0u) {
      hud_set_show_fps_00445750(!hud_get_show_fps_00445740());
      hud_tick_fps_comm(st);
      return true;
    }
    if (allow_comm && st.grp_comm) {
      // In driving.win, plain 'C'/'c' is unbound in InputProfile (only Ctrl+C -> 0x45),
      // so allow plain 'C' or fallback Ctrl+C (0x03) when filter bit 1 is off.
      if (ch == 'c' || ch == 'C' || (ch == 0x03u && (filter_mask & 2u) == 0u)) {
        hud_set_show_comm_004457d0(!hud_get_show_comm_004457c0());
        hud_tick_fps_comm(st);
        return true;
      }
    }
  }
  return false;
}

void driving_hud_on_open(void *resource) {
  hud_bind_blackbox(g_driving_fbox, resource);
  hud_bind_fps_comm(g_driving_fps_comm, resource, true);
}

void driving_hud_on_close() {
  std::memset(&g_driving_fbox, 0, sizeof(g_driving_fbox));
  std::memset(&g_driving_fps_comm, 0, sizeof(g_driving_fps_comm));
}

void driving_hud_on_tick(const DrivingViewport3D *vp) {
  hud_tick_blackbox(g_driving_fbox, vp);
  hud_tick_fps_comm(g_driving_fps_comm);
}

bool driving_hud_on_event(const Word *event) {
  if (hud_handle_fps_comm_event(g_driving_fps_comm, event, true))
    return true;
  return hud_handle_blackbox_event(g_driving_fbox, event);
}

void fullrpy_hud_on_open(void *resource) {
  hud_bind_blackbox(g_fullrpy_fbox, resource);
  hud_bind_fps_comm(g_fullrpy_fps_comm, resource, false);
  std::memset(&g_fullrpy_overlay, 0, sizeof(g_fullrpy_overlay));
  g_fullrpy_overlay.resource = resource;
  g_fullrpy_overlay.visible = false;
  g_fullrpy_overlay.active_module = 0;
  g_fullrpy_overlay.last_focus_car = -1;
  if (!resource)
    return;

  auto &ov = g_fullrpy_overlay;
  menus::find_dialog_input_005fbf30(resource, nullptr, &ov.inp_lap, "inpLap");
  if (!ov.inp_lap)
    ov.inp_lap = find_named_widget_any_kind(resource, "inpLap");
  ov.back_standings = find_named_widget_any_kind(resource, "Back_Standings");
  find_widget_by_kind(resource, &ov.grp_standings, "Standings", 0x16u);
  if (!ov.grp_standings)
    ov.grp_standings = find_named_widget_any_kind(resource, "Standings");
  find_widget_by_kind(resource, &ov.grp_fastest_lap, "FastestLap", 0x16u);
  if (!ov.grp_fastest_lap)
    ov.grp_fastest_lap = find_named_widget_any_kind(resource, "FastestLap");
  find_widget_by_kind(resource, &ov.grp_lap_info, "LapInfo", 0x16u);
  if (!ov.grp_lap_info)
    ov.grp_lap_info = find_named_widget_any_kind(resource, "LapInfo");

  find_widget_by_kind(resource, &ov.tbl_standings, "tblStandings", 0x13u);
  if (!ov.tbl_standings)
    ov.tbl_standings = find_named_widget_any_kind(resource, "tblStandings");
  find_widget_by_kind(resource, &ov.tbl_fastest_lap, "tblFastestLap", 0x13u);
  if (!ov.tbl_fastest_lap)
    ov.tbl_fastest_lap = find_named_widget_any_kind(resource, "tblFastestLap");
  find_widget_by_kind(resource, &ov.tbl_lap_info, "tblLapInfo", 0x13u);
  if (!ov.tbl_lap_info)
    ov.tbl_lap_info = find_named_widget_any_kind(resource, "tblLapInfo");

  fullrpy_overlay_sync_visibility();
}

void fullrpy_hud_on_close() {
  std::memset(&g_fullrpy_fbox, 0, sizeof(g_fullrpy_fbox));
  std::memset(&g_fullrpy_fps_comm, 0, sizeof(g_fullrpy_fps_comm));
  std::memset(&g_fullrpy_overlay, 0, sizeof(g_fullrpy_overlay));
}

// Update fullrpy.lyt top/bottom bar laptimes & focus car labels (stock 00478EA0..0047960E).
inline void fullrpy_update_bar_laptimes(void *resource,
                                        const DrivingViewport3D *vp) {
  if (!resource)
    return;
  const std::int32_t focus_car = hud_resolve_focus_car(vp);
  const std::int32_t player_slot = selected_server_model_0055ab00();
  const bool replay_active = hud_is_replay_active();
  const std::int32_t session_idx = hud_active_session_index();
  const bool metric = (field<Word>(arena_cell(0x00895c74u), 0) != 0u);
  const bool show_speed = (field<Word>(arena_cell(0x00895c84u), 0) != 0u);
  const float track_len = field<float>(arena_cell(0x00bddf2cu), 0);

  char num_b[16] = {}, drv_b[48] = {}, buf[64] = {};
  hud_fkeys_detail::hud_format_driver_info(focus_car, player_slot, num_b,
                                           sizeof(num_b), drv_b, sizeof(drv_b),
                                           false);
  hud_set_lbl(resource, "FocusCarDriver", drv_b);
  std::snprintf(buf, sizeof(buf), "#%s", num_b);
  hud_set_lbl(resource, "FocusCarNumber", buf);

  // Collect standings for the active session so Position, Best Lap, and Last Lap
  // work cleanly for every focused car across both replay and live results.
  hud_fkeys_detail::HudResultEntry st_rows[48];
  std::int32_t sess_kind = 6;
  const std::int32_t st_cnt = hud_fkeys_detail::hud_collect_standings(
      session_idx, replay_active, st_rows, 48, &sess_kind);
  std::int32_t pos = -1;
  const hud_fkeys_detail::HudResultEntry *focus_entry = nullptr;
  for (std::int32_t i = 0; i < st_cnt; ++i) {
    if (st_rows[i].car_slot == focus_car) {
      pos = i + 1;
      focus_entry = &st_rows[i];
      break;
    }
  }
  if (pos > 0)
    std::snprintf(buf, sizeof(buf), "%d", pos);
  else
    std::snprintf(buf, sizeof(buf), "--");
  hud_set_lbl(resource, "FocusCarPosition", buf);

  const auto *const car_grid = hud_fkeys_detail::hud_session_grid_for_car(
      session_idx, replay_active, static_cast<std::uint32_t>(focus_car));
  std::int32_t laps =
      car_grid ? hud_fkeys_detail::hud_grid_lap_count(
                     car_grid, static_cast<std::uint32_t>(focus_car))
               : 0;
  double last_lt =
      (car_grid && laps > 0)
          ? hud_fkeys_detail::hud_grid_lap_time(
                car_grid, static_cast<std::uint32_t>(focus_car), laps)
          : -1.0;
  double best_lt =
      car_grid ? hud_fkeys_detail::hud_grid_best_lap(
                     car_grid, static_cast<std::uint32_t>(focus_car), nullptr)
               : -1.0;

  if (focus_entry) {
    if (laps <= 0 && focus_entry->laps_completed > 0)
      laps = focus_entry->laps_completed;
    if (!(best_lt > 0.001) && focus_entry->best_lap > 0.001)
      best_lt = focus_entry->best_lap;
    if (!(last_lt > 0.001) && focus_entry->last_lap > 0.001)
      last_lt = focus_entry->last_lap;
  }

  hud_fkeys_detail::hud_format_lap_or_speed(buf, sizeof(buf), last_lt,
                                            track_len, show_speed, metric);
  hud_set_lbl(resource, "ValueLastLap", buf);
  hud_fkeys_detail::hud_format_lap_or_speed(buf, sizeof(buf), best_lt,
                                            track_len, show_speed, metric);
  hud_set_lbl(resource, "ValueBestLap", buf);

  const auto *const grid =
      hud_fkeys_detail::hud_session_grid_view(session_idx, replay_active);
  std::int32_t fast_car = -1, fast_lap = 0;
  double overall_best =
      grid ? hud_fkeys_detail::hud_grid_overall_best(grid, &fast_car, &fast_lap)
           : -1.0;
  if (!(overall_best > 0.001) && st_cnt > 0) {
    for (std::int32_t i = 0; i < st_cnt; ++i) {
      if (st_rows[i].best_lap > 0.001 &&
          (!(overall_best > 0.001) || st_rows[i].best_lap < overall_best)) {
        overall_best = st_rows[i].best_lap;
        fast_car = st_rows[i].car_slot;
      }
    }
  }
  if (fast_car >= 0 && overall_best > 0.001) {
    char fnum[16] = {}, fdrv[48] = {};
    hud_fkeys_detail::hud_format_driver_info(fast_car, player_slot, fnum,
                                             sizeof(fnum), fdrv, sizeof(fdrv),
                                             true);
    hud_set_lbl(resource, "DriverFastestLap", fdrv);
    hud_fkeys_detail::hud_format_lap_or_speed(buf, sizeof(buf), overall_best,
                                              track_len, show_speed, metric);
    hud_set_lbl(resource, "TimeFastestLap", buf);
  } else {
    hud_set_lbl(resource, "DriverFastestLap", "--");
    hud_set_lbl(resource, "TimeFastestLap", "--.--");
  }

  // Stock NR2003.exe 00478F96..00478FD0: inpLap is an InputControl (005FBF30),
  // so update it via edit_set_text only when not actively focused for typing (+0x09).
  if (void *const inp = g_fullrpy_overlay.inp_lap) {
    if (field<std::uint8_t>(inp, 9) == 0u) {
      if (laps >= 0)
        std::snprintf(buf, sizeof(buf), "%d", laps);
      else
        std::snprintf(buf, sizeof(buf), "--");
      edit_set_text(inp, buf);
    }
  }

  // Stock NR2003.exe 00479620..00479788 (jump table 0047978C):
  //   kind 2 -> Testing, kind 4 -> Practice (idx 0) / Happy Hour (idx 2),
  //   kind 5/6 -> Qualifying, kind 7 -> Race.
  const char *sname = "Practice";
  if (sess_kind == 2) sname = "Testing";
  else if (sess_kind == 4) sname = (session_idx == 2) ? "Happy Hour" : "Practice";
  else if (sess_kind == 5 || sess_kind == 6) sname = "Qualifying";
  else if (sess_kind == 7) sname = "Race";
  hud_set_lbl(resource, "SessionName", sname);
}

// Populate the active fullrpy overlay panel (Standings, FastestLap, LapInfo, or Relative).
void fullrpy_hud_on_tick(void *resource, const DrivingViewport3D *vp) {
  hud_tick_blackbox(g_fullrpy_fbox, vp);
  hud_tick_fps_comm(g_fullrpy_fps_comm);
  auto &ov = g_fullrpy_overlay;
  const std::int32_t focus_car = hud_resolve_focus_car(vp);
  const std::int32_t now = network::interrupt_count_005f7cd0();
  if (focus_car == ov.last_focus_car && ov.last_refresh_tick != 0 &&
      (now - ov.last_refresh_tick) < 10)
    return;
  ov.last_focus_car = focus_car;
  ov.last_refresh_tick = now;

  fullrpy_update_bar_laptimes(resource, vp);
  if (!ov.visible || !resource)
    return;

  const std::int32_t player_slot = selected_server_model_0055ab00();
  const bool replay_active = hud_is_replay_active();
  const std::int32_t session_idx = hud_active_session_index();
  const bool metric = (field<Word>(arena_cell(0x00895c74u), 0) != 0u);
  const bool show_speed = (field<Word>(arena_cell(0x00895c84u), 0) != 0u);
  const float track_len = field<float>(arena_cell(0x00bddf2cu), 0);
  constexpr std::int32_t kRows = 12;

  if (ov.active_module == 0 && ov.tbl_standings) {
    // Stock Standings (004BE2B0..004BE4E0)
    hud_set_lbl(resource, "lblStandingsTitle", "STANDINGS");
    hud_set_lbl(resource, "shdStandingsTitle", "STANDINGS");
    hud_fkeys_detail::HudResultEntry rows[48];
    std::int32_t sess_kind = 6;
    const std::int32_t total = hud_fkeys_detail::hud_collect_standings(
        session_idx, replay_active, rows, 48, &sess_kind);
    if (ov.scroll_offset < 0) ov.scroll_offset = 0;
    if (ov.scroll_offset > total - kRows)
      ov.scroll_offset = (total > kRows) ? (total - kRows) : 0;

    hud_fkeys_detail::hud_resize_table(ov.tbl_standings, kRows);
    for (std::int32_t r = 0; r < kRows; ++r) {
      const std::int32_t idx = ov.scroll_offset + r;
      if (idx < 0 || idx >= total) {
        for (int c = 0; c < 3; ++c)
          hud_fkeys_detail::hud_set_cell(ov.tbl_standings, r, c, "", 0);
        continue;
      }
      const auto &e = rows[idx];
      char c0[16] = {}, num_b[16] = {}, drv_b[32] = {}, c1[48] = {}, c2[24] = {};
      std::snprintf(c0, sizeof(c0), "%d", idx + 1);
      hud_fkeys_detail::hud_format_driver_info(e.car_slot, player_slot, num_b,
                                               sizeof(num_b), drv_b,
                                               sizeof(drv_b), true);
      // Stock NR2003.exe 004BE55E..004BE5C7: tblStandings Col 1 is "#<car_num>" only.
      std::snprintf(c1, sizeof(c1), "#%s", num_b);
      if (sess_kind == 7 && e.from_results_block) {
        if (idx == 0)
          std::snprintf(c2, sizeof(c2), "L%d", e.laps_completed);
        else if (e.laps_down > 0)
          std::snprintf(c2, sizeof(c2), "-%dL", e.laps_down);
        else if (e.time_val > 0.001f && e.time_val < 100000.0f)
          std::snprintf(c2, sizeof(c2), "-%.2f", static_cast<double>(e.time_val));
        else
          std::snprintf(c2, sizeof(c2), "--");
      } else {
        hud_fkeys_detail::hud_format_lap_or_speed(c2, sizeof(c2), e.best_lap,
                                                  track_len, show_speed, metric);
      }
      const std::int32_t color = (e.car_slot == focus_car) ? 1 : 0;
      hud_fkeys_detail::hud_set_cell(ov.tbl_standings, r, 0, c0, color);
      hud_fkeys_detail::hud_set_cell(ov.tbl_standings, r, 1, c1, color);
      hud_fkeys_detail::hud_set_cell(ov.tbl_standings, r, 2, c2, color);
    }
  } else if (ov.active_module == 3 && ov.tbl_standings) {
    // Relative mode on fullrpy tblStandings
    hud_set_lbl(resource, "lblStandingsTitle", "RELATIVE");
    hud_set_lbl(resource, "shdStandingsTitle", "RELATIVE");
    HudRelativeEntry rel[48];
    std::int32_t focus_idx = 0;
    const std::int32_t total = hud_build_relative_list(
        focus_car, replay_active, session_idx, rel, 48, &focus_idx);
    const std::int32_t center_row = kRows / 2;
    const std::int32_t start_idx = focus_idx - center_row + ov.scroll_offset;

    hud_fkeys_detail::hud_resize_table(ov.tbl_standings, kRows);
    for (std::int32_t r = 0; r < kRows; ++r) {
      const std::int32_t idx = start_idx + r;
      if (idx < 0 || idx >= total) {
        for (int c = 0; c < 3; ++c)
          hud_fkeys_detail::hud_set_cell(ov.tbl_standings, r, c, "", 0);
        continue;
      }
      const auto &e = rel[idx];
      char c0[16] = {}, num_b[16] = {}, drv_b[32] = {}, c1[48] = {}, c2[24] = {};
      std::snprintf(c0, sizeof(c0), "%d", e.standings_pos);
      hud_fkeys_detail::hud_format_driver_info(e.car_slot, player_slot, num_b,
                                               sizeof(num_b), drv_b,
                                               sizeof(drv_b), true);
      // Stock NR2003.exe 004BE55E..004BE5C7: tblStandings Col 1 is "#<car_num>" only.
      std::snprintf(c1, sizeof(c1), "#%s", num_b);
      if (e.car_slot == focus_car)
        std::snprintf(c2, sizeof(c2), "0.00");
      else if (e.time_gap_sec >= 0.0f)
        std::snprintf(c2, sizeof(c2), "+%.2f", static_cast<double>(e.time_gap_sec));
      else
        std::snprintf(c2, sizeof(c2), "%.2f", static_cast<double>(e.time_gap_sec));
      hud_fkeys_detail::hud_set_cell(ov.tbl_standings, r, 0, c0, e.color_idx);
      hud_fkeys_detail::hud_set_cell(ov.tbl_standings, r, 1, c1, e.color_idx);
      hud_fkeys_detail::hud_set_cell(ov.tbl_standings, r, 2, c2, e.color_idx);
    }
  } else if (ov.active_module == 1 && ov.tbl_fastest_lap) {
    // Stock FastestLap (004BEC60): all cars sorted by best lap
    hud_set_lbl(resource, "lblFastestLapTitle", "FASTEST LAPS");
    hud_set_lbl(resource, "shdFastestLapTitle", "FASTEST LAPS");
    const auto *const grid =
        hud_fkeys_detail::hud_session_grid_view(session_idx, replay_active);
    struct FastEntry {
      std::int32_t car;
      std::int32_t lap;
      double best;
    };
    FastEntry list[48];
    std::int32_t total = 0;
    const auto *const records = arena_cell(0x00c72730u);
    for (std::int32_t c = 0; c < 48; ++c) {
      const auto *const rec = records + static_cast<std::size_t>(c) * 0xceu;
      if (rec[0x00] == 0u || rec[0xb4] == 0u)
        continue;
      std::int32_t bl = 0;
      const double bt =
          grid ? hud_fkeys_detail::hud_grid_best_lap(
                     grid, static_cast<std::uint32_t>(c), &bl)
               : -1.0;
      list[total++] = {c, bl, bt};
    }
    for (std::int32_t i = 0; i < total; ++i) {
      for (std::int32_t j = i + 1; j < total; ++j) {
        const bool a_ok = list[i].best > 0.001;
        const bool b_ok = list[j].best > 0.001;
        if ((b_ok && !a_ok) || (a_ok && b_ok && list[j].best < list[i].best)) {
          FastEntry tmp = list[i];
          list[i] = list[j];
          list[j] = tmp;
        }
      }
    }
    if (ov.scroll_offset < 0) ov.scroll_offset = 0;
    if (ov.scroll_offset > total - kRows)
      ov.scroll_offset = (total > kRows) ? (total - kRows) : 0;

    hud_fkeys_detail::hud_resize_table(ov.tbl_fastest_lap, kRows);
    for (std::int32_t r = 0; r < kRows; ++r) {
      const std::int32_t idx = ov.scroll_offset + r;
      if (idx < 0 || idx >= total) {
        for (int c = 0; c < 3; ++c)
          hud_fkeys_detail::hud_set_cell(ov.tbl_fastest_lap, r, c, "", 0);
        continue;
      }
      char c0[16] = {}, num_b[16] = {}, drv_b[32] = {}, c1[48] = {}, c2[24] = {};
      std::snprintf(c0, sizeof(c0), "%d", idx + 1);
      hud_fkeys_detail::hud_format_driver_info(list[idx].car, player_slot, num_b,
                                               sizeof(num_b), drv_b,
                                               sizeof(drv_b), true);
      // Stock NR2003.exe 004BE55E..004BE5C7: tblStandings Col 1 is "#<car_num>" only.
      std::snprintf(c1, sizeof(c1), "#%s", num_b);
      hud_fkeys_detail::hud_format_lap_or_speed(c2, sizeof(c2), list[idx].best,
                                                track_len, show_speed, metric);
      const std::int32_t color = (list[idx].car == focus_car) ? 1 : 0;
      hud_fkeys_detail::hud_set_cell(ov.tbl_fastest_lap, r, 0, c0, color);
      hud_fkeys_detail::hud_set_cell(ov.tbl_fastest_lap, r, 1, c1, color);
      hud_fkeys_detail::hud_set_cell(ov.tbl_fastest_lap, r, 2, c2, color);
    }
  } else if (ov.active_module == 2 && ov.tbl_lap_info) {
    // Stock LapInfo (004BF2E0..004BF4F0): focused car's per-lap times
    hud_set_lbl(resource, "lblLapInfoTitle", "LAP TIMES");
    hud_set_lbl(resource, "shdLapInfoTitle", "LAP TIMES");
    const auto *const grid = hud_fkeys_detail::hud_session_grid_for_car(
        session_idx, replay_active, static_cast<std::uint32_t>(focus_car));
    const std::int32_t laps =
        grid ? hud_fkeys_detail::hud_grid_lap_count(
                   grid, static_cast<std::uint32_t>(focus_car))
             : 0;
    const double best_lt =
        grid ? hud_fkeys_detail::hud_grid_best_lap(
                   grid, static_cast<std::uint32_t>(focus_car), nullptr)
             : -1.0;

    if (ov.scroll_offset < 0) ov.scroll_offset = 0;
    if (ov.scroll_offset > laps - kRows)
      ov.scroll_offset = (laps > kRows) ? (laps - kRows) : 0;

    hud_fkeys_detail::hud_resize_table(ov.tbl_lap_info, kRows);
    for (std::int32_t r = 0; r < kRows; ++r) {
      const std::int32_t lap_num = ov.scroll_offset + r + 1;
      if (lap_num < 1 || lap_num > laps) {
        hud_fkeys_detail::hud_set_cell(ov.tbl_lap_info, r, 0, "", 0);
        hud_fkeys_detail::hud_set_cell(ov.tbl_lap_info, r, 1, "", 0);
        continue;
      }
      const double lt = hud_fkeys_detail::hud_grid_lap_time(
          grid, static_cast<std::uint32_t>(focus_car), lap_num);
      char c0[16] = {}, c1[24] = {};
      std::snprintf(c0, sizeof(c0), "%d", lap_num);
      hud_fkeys_detail::hud_format_lap_or_speed(c1, sizeof(c1), lt, track_len,
                                                show_speed, metric);
      const bool is_best =
          (best_lt > 0.001 && lt > 0.001 && std::fabs(lt - best_lt) < 0.0005);
      hud_fkeys_detail::hud_set_cell(ov.tbl_lap_info, r, 0, c0, is_best ? 1 : 0);
      hud_fkeys_detail::hud_set_cell(ov.tbl_lap_info, r, 1, c1, is_best ? 1 : 0);
    }
  }
}

// Handle 'S' key toggle/dismiss, module cycling, scrolling, and F-keys in fullrpy.win.
// Stock 0047983B -> 004BF870 (0x67 = S toggle, 0x68/0x69 = prev/next panel).
bool fullrpy_hud_on_event(const Word *event) {
  if (!event)
    return false;

  if (hud_handle_fps_comm_event(g_fullrpy_fps_comm, event, false))
    return true;

  // If fullrpy.lyt has BlackBox F1..F10 widgets, let BlackBox handle F-keys first.
  if (g_fullrpy_fbox.has_any_fbox && hud_handle_blackbox_event(g_fullrpy_fbox, event))
    return true;

  auto &ov = g_fullrpy_overlay;
  // Raw keyboard events (0x0B0B):
  //   ASCII 's'/'S', 'r'/'R', ','/'.'
  //   Function keys in fullrpy (filter 4 does not bind F1..F10 to 0x0B0D):
  //     F1 = 0xC500, F2 = 0xC600, F3 = 0xC700 (keyboard_input_messages.h:75-80).
  if (event[0] == 0x0b0bu) {
    const Word raw = event[1];
    if (!g_fullrpy_fbox.has_any_fbox && raw >= 0xc500u && raw <= 0xc700u &&
        (raw & 0xffu) == 0u) {
      const std::int32_t fidx = static_cast<std::int32_t>((raw >> 8) - 0xc5u);
      if (fidx == 0) { // F1 -> Lap Times (LapInfo)
        if (ov.visible && ov.active_module == 2) ov.visible = false;
        else { ov.active_module = 2; ov.visible = true; ov.scroll_offset = 0; }
        fullrpy_overlay_sync_visibility();
        return true;
      }
      if (fidx == 1) { // F2 -> Standings <-> Relative
        if (!ov.visible) { ov.active_module = 3; ov.visible = true; ov.scroll_offset = 0; }
        else if (ov.active_module == 3) { ov.active_module = 0; ov.scroll_offset = 0; }
        else if (ov.active_module == 0) { ov.visible = false; }
        else { ov.active_module = 3; ov.scroll_offset = 0; }
        fullrpy_overlay_sync_visibility();
        return true;
      }
      if (fidx == 2) { // F3 -> Fastest Laps
        if (ov.visible && ov.active_module == 1) ov.visible = false;
        else { ov.active_module = 1; ov.visible = true; ov.scroll_offset = 0; }
        fullrpy_overlay_sync_visibility();
        return true;
      }
    }
    if (raw <= 0xffu) {
      const unsigned char ch = static_cast<unsigned char>(raw);
      // When InputProfile filter bit 2 (0x00D3B028 & 4, active in fullrpy.win) is set,
      // 'S' is already translated to 0x0B0D action 0x67; avoid double-toggling on 0x0B0B.
      if ((ch == 's' || ch == 'S') &&
          (field<std::uint32_t>(arena_cell(0x00d3b028u), 0) & 4u) == 0u) {
        ov.visible = !ov.visible;
        ov.scroll_offset = 0;
        fullrpy_overlay_sync_visibility();
        return true;
      }
      if (ch == 'r' || ch == 'R') {
        if (ov.visible && ov.active_module == 3) {
          ov.visible = false;
        } else {
          ov.active_module = 3; // Relative
          ov.visible = true;
          ov.scroll_offset = 0;
        }
        fullrpy_overlay_sync_visibility();
        return true;
      }
      if (ov.visible && (ch == ',' || ch == '<')) {
        ov.active_module = (ov.active_module + 3) % 4;
        ov.scroll_offset = 0;
        fullrpy_overlay_sync_visibility();
        return true;
      }
      if (ov.visible && (ch == '.' || ch == '>')) {
        ov.active_module = (ov.active_module + 1) % 4;
        ov.scroll_offset = 0;
        fullrpy_overlay_sync_visibility();
        return true;
      }
    }
  }

  // InputProfile action events (0x0B0D) in fullrpy (filter 4):
  //   0x67: 'S' toggle/dismiss overlay (stock 004BF88B)
  //   0x68 / 0x69: Left / Right cycle Standings -> FastestLap -> LapInfo -> Relative
  //   0x6A / 0x6B: Up / Down scroll overlay table
  if (event[0] == 0x0b0du) {
    const Word code = event[1];
    if (code == 0x67u) {
      ov.visible = !ov.visible;
      ov.scroll_offset = 0;
      fullrpy_overlay_sync_visibility();
      return true;
    }
    if (code == 0x68u) {
      ov.active_module = (ov.active_module + 3) % 4;
      ov.scroll_offset = 0;
      fullrpy_overlay_sync_visibility();
      return true;
    }
    if (code == 0x69u) {
      ov.active_module = (ov.active_module + 1) % 4;
      ov.scroll_offset = 0;
      fullrpy_overlay_sync_visibility();
      return true;
    }
    if (ov.visible && code == 0x6au) {
      ov.scroll_offset -= 1;
      ov.last_refresh_tick = 0;
      return true;
    }
    if (ov.visible && code == 0x6bu) {
      ov.scroll_offset += 1;
      ov.last_refresh_tick = 0;
      return true;
    }
  }
  return false;
}

#endif // NR2003_HUD_WEEKEND_PART
