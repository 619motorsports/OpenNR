#include "../graphics/startup_graphics_options.h"
#include "../physics/pit_lane_query.h"
#include "../physics/track_model_group_profile.h"
#include "../physics/track_model_name_profile.h"
#include "../physics/track_startup.h"
#include "crt_memory.h"
#include "profile_cstring_exports.h"

#include <cstring>

namespace {
constexpr const char *record_series[]{"saf", "cup", "gns", "cts", "pta"};
constexpr const char *record_keys[]{"record_lap_time", "record_holder"};

constexpr const char *weather_keys[]{
    "track_base_temp",  "track_temp_range",       "track_temp_swing",
    "track_wind_speed", "track_wind_speed_range", "track_wind_direction",
    "track_cloud_prob",
};
const char *const weather_descriptions[]{
    "track avg temperature on April 1 (F)",
    "track max daily temp variation (F)",
    "track avg temp change from January to April (F)",
    "track base wind speed (mph)",
    "track max wind speed variation (mph)",
    "track base wind direction (0 -> 360, 0 means from N)track cloud "
    "probability (0->1)",
    reinterpret_cast<const char *>(
        0x3f800000u), // Stock table word, not a string.
};
void reset_track_weather(float (&weather)[7]) {
  constexpr float defaults[]{28.0f, 4.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.4f};
  for (unsigned i = 0; i != 7; ++i)
    static_cast<volatile float &>(weather[i]) = defaults[i];
}

struct GridData;
struct GridMethods {
  using Slot = float (&)[3];
  Slot(__fastcall *slot)(GridData *, void *, std::int32_t);
  float(__fastcall *distance)(GridData *, void *, std::int32_t);
  void(__fastcall *publish)(GridData *);
  std::int32_t(__fastcall *capacity)(GridData *);
  void(__fastcall *reset)(GridData *);
};

struct GridData {
  const GridMethods *methods;
  std::int32_t count;
  float slots[64][3];
  float pace[3];
};
static_assert(offsetof(GridData, slots) == 8 &&
              offsetof(GridData, pace) == 0x308);

GridMethods::Slot __fastcall grid_slot(GridData *grid, void *, std::int32_t i) {
  return grid->slots[i];
}
float __fastcall grid_distance(GridData *, void *, std::int32_t) {
  return 10.0f;
}
void __fastcall grid_publish(GridData *) {
} // The native entry returns immediately.
std::int32_t __fastcall grid_capacity(GridData *) { return 64; }

// Main 00535C40 / Server 00535750 clear the first two coordinates, not the
// heading.
void __fastcall reset_starting_grid(GridData *grid) {
  grid->count = 0;
  for (std::int32_t i = 0; i < grid->methods->capacity(grid); ++i) {
    grid->methods->slot(grid, nullptr, i)[0] = -500.0f;
    grid->methods->slot(grid, nullptr, i)[1] = -500.0f;
  }
  grid->pace[0] = -500.0f;
  grid->pace[1] = -500.0f;
}

constexpr GridMethods grid_methods{
    grid_slot, grid_distance, grid_publish, grid_capacity, reset_starting_grid,
};

// Main 00535C80 / Server 00535790 stop on x <= -500 or an unordered comparison.
void count_grid_slots(GridData &grid) {
  grid.count = 0;
  for (auto i = grid.count; i < grid.methods->capacity(&grid); i = grid.count) {
    const auto *x = &grid.methods->slot(&grid, nullptr, i)[0];
    if (!nr::physics::detail::starting_grid_x_valid(*x))
      break;
    ++grid.count;
  }
  grid.methods->publish(&grid);
}

void build_default_grid(GridData &grid, const volatile float &length) {
  reset_starting_grid(&grid);
  for (std::int32_t i = 0; i != 48; ++i) {
    auto &slot = grid_slot(&grid, nullptr, i);
    nr::physics::detail::set_default_grid_x(slot[0], length, i / 2);
    slot[1] = i & 1 ? 1.5f : -1.5f;
    slot[2] = 0.0f;
  }
  grid.pace[0] = 5.0f;
  grid.pace[1] = 0.0f;
  grid.pace[2] = 0.0f;
  count_grid_slots(grid);
}

using nr::physics::PitLaneMap;
using nr::physics::PitLaneSegment;
using PitEntry = float *(__thiscall *)(PitLaneSegment *, std::int32_t);

constexpr const char *pit_keys[]{
    "lane_on_right",         "lane_has_wall",     "lane_approach_dlong",
    "lane_merge_dlong",      "pit_board",         "stall_pace",
    "stall_practice_exit",   "stall_qual_exit",   "stall_enter",
    "speed_limit_MPH",       "dual_switch_dlong", "dual_line0_ignorezone",
    "dual_line1_ignorezone",
};
constexpr unsigned pit_field_count = sizeof(pit_keys) / sizeof(pit_keys[0]);
constexpr std::int32_t pit_stall_count = 50;

#pragma pack(push, 1)
struct PitSettings {
  std::uint8_t right, wall, wraps;
  float lower, upper, approach, merge;
  float board[4], speed_mph;
  std::uint8_t dual;
  float dual_switch, ignore[2][2];
};
#pragma pack(pop)
static_assert(sizeof(PitSettings) == 0x3c);
static_assert(offsetof(PitSettings, board) == 0x13 &&
              offsetof(PitSettings, dual_switch) == 0x28);

auto &pit_settings(PitLaneSegment &segment) {
  return *reinterpret_cast<PitSettings *>(segment.unknown_08);
}

float *pit_point(PitLaneSegment &segment, unsigned index) {
  return reinterpret_cast<float *>(segment.unknown_08 + 0x35c + index * 12);
}

float *pit_entry(PitLaneSegment &segment, std::int32_t index) {
  return reinterpret_cast<PitEntry>(segment.table[0])(&segment, index);
}

// Main 00537730 / Server 00537240 set the thirteen profile defaults.
void reset_pit_settings(PitLaneSegment &segment, const volatile float &length) {
  auto &settings = pit_settings(segment);
  settings.right = 0;
  settings.wall = 0;
  settings.approach = -1.0f;
  settings.merge = -1.0f;
  settings.board[0] = -4.0f;
  settings.board[1] = 0.0f;
  nr::physics::detail::set_pit_board_bounds(settings.board + 2, length);
  for (unsigned i = 0; i != 4; ++i) {
    auto *const point = pit_point(segment, i);
    point[0] = i ? 6.0f : 0.0f;
    point[1] = 2.0f;
    point[2] = 0.0f;
  }
  settings.speed_mph = 10000.0f;
  settings.dual_switch = 0.0f;
  settings.dual = 0;
  for (auto &zone : settings.ignore)
    zone[0] = zone[1] = 0.0f;
}

template <class Scan>
void apply_pit_setting(PitLaneMap &map, std::int32_t lane, unsigned field,
                       const char *text) {
  if (!*text)
    return;
  auto &segment = map.segments[lane];
  auto &settings = pit_settings(segment);
  switch (field) {
  case 0:
  case 1: {
    auto value = static_cast<std::int32_t>(field);
    Scan::integer(text, value);
    (field == 0 ? settings.right : settings.wall) = value != 0;
    break;
  }
  case 2:
    Scan::real(text, settings.approach);
    break;
  case 3:
    Scan::real(text, settings.merge);
    break;
  case 4:
    Scan::values(text, settings.board, 4);
    break;
  case 5:
  case 6:
  case 7:
  case 8:
    Scan::values(text, pit_point(segment, field - 5), 3);
    if (field == 5)
      map.selected = lane;
    break;
  case 9:
    Scan::real(text, settings.speed_mph);
    break;
  case 10:
    if (Scan::real(text, settings.dual_switch) == 1)
      settings.dual = 1;
    break;
  case 11:
    Scan::values(text, settings.ignore[0], 2);
    [[fallthrough]];
  case 12:
    Scan::values(text, settings.ignore[1], 2);
    break;
  }
}

// Main 00537CF0 / Server 00537800 create 48 stalls, then reset the lane
// settings.
void build_default_pit_lane(PitLaneMap &map, const volatile float &length) {
  map.reset_005360c0();
  auto &segment = map.segments[0];
  for (std::int32_t i = 0; i != 48; ++i) {
    nr::physics::detail::set_default_pit_x(pit_entry(segment, i)[0], length,
                                           i + 1);
    pit_entry(segment, i)[1] = -5.0f;
    pit_entry(segment, i)[2] = 0.0f;
  }
  map.populate_00536100();
  reset_pit_settings(segment, length);
}

struct Checkpoint {
  float coordinates[4];
  std::int32_t flag;
};
static_assert(sizeof(Checkpoint) == 0x14 && offsetof(Checkpoint, flag) == 0x10);
constexpr std::int32_t checkpoint_count = 32;

void reset_checkpoints(Checkpoint (&entries)[checkpoint_count],
                       std::int32_t &count) {
  count = 0;
  for (auto &entry : entries)
    entry.flag = -1;
}

void count_checkpoints(const Checkpoint (&entries)[checkpoint_count],
                       std::int32_t &count) {
  if (auto i = count; i < checkpoint_count) {
    while (i < checkpoint_count && entries[i].flag > -1)
      ++i;
    count = i;
  }
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)

#include "../physics/track_initialization.h"
#include "../physics/track_material_profile.h"
#include "../runtime/rts.h"
#include "crt_startup.h"
#include "game_background.h"
#include "server_season_startup.h"
#include <intrin.h>

using ServerProfileBase = nr2003::core::SeriesProfileValue;
extern "C" {
void __fastcall server_season_initialize_005cf7d6(ServerProfileBase *, void *,
                                                  std::int32_t, const char *,
                                                  const char *, const char *,
                                                  std::int32_t, std::int32_t);
void __fastcall server_season_uninitialize_005cf7d0(ServerProfileBase *,
                                                    void *);
void __fastcall server_season_destroy_005cf7e2(ServerProfileBase *, void *);
void __fastcall server_construct_profile_005cf812(ServerProfileBase *, void *,
                                                  std::int32_t, const char *,
                                                  const char *, const char *,
                                                  std::int32_t, std::int32_t);
}
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_construct_profile_005cf812@32=??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z")

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
const void *startup_bool_methods();
const void *startup_integer_methods();
const void *startup_float_methods();
const std::uint8_t *__cdecl background_configuration_0055a190();
float __cdecl track_length_0051692a();
void __fastcall build_pit_rule_gate_0041de80(void *, void *, float *);
const void *track_ini_profile_methods_006eea4c();
void scan_track_profile_integer(const char *, std::int32_t &);
int scan_track_profile_float(const char *, float &);
int scan_track_profile_distance(const char *, float &, char &);
void scan_track_profile_float_pair(const char *, float &, float &);

namespace {

template <unsigned Address, class T> T &server_track_cell() {
  static_assert(Address >= 0x760000 && Address - 0x760000 + sizeof(T) <=
                                           sizeof(server_zero_state_00760000));
  return *reinterpret_cast<T *>(server_zero_state_00760000 +
                                (Address - 0x760000));
}

constexpr unsigned track_field_count = 25;
constexpr unsigned profile_count = 64;
using TrackProfile = SeasonStringProfile<64>;
static_assert(sizeof(TrackProfile) == 0xa6 &&
              offsetof(TrackProfile, default_value) == 0x26);

auto &track_profiles() {
  return server_track_cell<0xbdd320, TrackProfile[profile_count]>();
}
auto &track_profile_texts() {
  return server_track_cell<0xbdbd48, char[profile_count][64]>();
}

// 00536800 clears the text bank without changing registrations.
void clear_track_profile_texts() {
  auto &texts = track_profile_texts();
  __stosd(reinterpret_cast<unsigned long *>(texts), 0,
          sizeof(texts) / sizeof(unsigned long));
}

template <std::size_t Length>
void register_track_string(SeasonStringProfile<Length> &profile,
                           char (&text)[Length], const char *section,
                           const char *key, const char *description = nullptr) {
  server_season_initialize_005cf7d6(&profile.value, nullptr, 0x28, section, key,
                                    description, 2, 2);
  profile.destination = text;
  core::copy_n_006c4b00(profile.default_value, text, sizeof(text));
  core::copy_n_006c4b00(profile.current_value, profile.default_value,
                        sizeof(text));
}

bool load_track_strings(unsigned registered_count) {
  const bool loaded =
      static_cast<int>(::ProfileManager::Load(0x28, "track.ini")) != 0;
  auto &profiles = track_profiles();
  for (unsigned field = 0; field != registered_count; ++field)
    server_season_uninitialize_005cf7d0(&profiles[field].value, nullptr);
  return loaded;
}

// 0074B198, 005369FC and 00536E34: corresponding key, reset and parse slots.
constexpr const char *track_keys[track_field_count]{
    "track_name",          "track_name_short",
    "track_num_turns",     "track_length",
    "track_altitude",      "track_north_angle",
    "starter_decision",    "starting_grid_0",
    "starting_grid_1",     "road_caution_advance_dlong",
    "track_type",          "track_dir",
    "track_city",          "track_state",
    "track_length_n_type", "track_misc_info_1",
    "track_misc_info_2",   "track_misc_info_3",
    "track_misc_info_4",   "track_misc_info_5",
    "max_starters",        "default_event_laps",
    "default_qual_laps",   "track_base_month",
    "track_buildup_rate",
};
constexpr unsigned track_destinations[track_field_count]{
    0xbdcdb0, 0xbdaac8, 0xbdade0, 0xbdcf9c, 0xbdb540, 0xbdad68, 0xbdcf98,
    0xbdd2c8, 0xbdd2cc, 0xbdd2d0, 0xbdad70, 0xbdce50, 0xbdd2d8, 0xbdada0,
    0xbdaa88, 0xbdced8, 0xbdce98, 0xbdcf58, 0xbdcf18, 0xbdce58, 0xbdd2c4,
    0xbdad6c, 0xbdce00, 0xbdd31c, 0xbdad74,
};

constexpr bool track_field_is_text(unsigned field) {
  return field < 2 || (field >= 12 && field < 20);
}

char *track_field_destination(unsigned field) {
  return reinterpret_cast<char *>(server_zero_state_00760000 +
                                  (track_destinations[field] - 0x760000));
}

// 00536870: default strings only overwrite through their terminator.
void reset_track_fields() {
  constexpr const char *text_defaults[]{"Noname Speedway", "Noname", "Nocity",
                                        "Nostate", "Nolength Notype"};
  constexpr std::uint32_t number_defaults[track_field_count]{
      0, 0, 0, 0, 0, 0, 0x42c80000, 1, 1,   0x43fa0000, 5, 10000,      0,
      0, 0, 0, 0, 0, 0, 0,          0, 999, 2,          7, 0x3f800000,
  };
  unsigned text_index = 0;
  for (unsigned field = 0; field != track_field_count; ++field) {
    auto *const destination = track_field_destination(field);
    if (track_field_is_text(field)) {
      const char *text =
          text_index < 5
              ? text_defaults[text_index]
              : &server_track_cell<0xbdfd0c, char[5]>()[text_index - 5];
      char *output = destination;
      char byte;
      do {
        *output++ = byte = *text++;
      } while (byte);
      ++text_index;
    } else {
      *reinterpret_cast<std::uint32_t *>(destination) = number_defaults[field];
      if (field == 6)
        server_track_cell<0xbdcd48, float>() = 100.0f;
    }
  }
}

// 00536AB0: only a matching immediate suffix changes the unit.
void apply_track_distance(const char *text, float &value) {
  char unit;
  const int count = scan_track_profile_distance(text, value, unit);
  if (count == 0)
    value = 0.0f;
  if (count != 2)
    return;
  switch (unit) {
  case 'f':
    value *= 0x1.381998p-2f;
    break;
  case 'k':
    value *= 1000.0f;
    break;
  case 'm':
    value *= 0x1.925334p+10f;
    break;
  }
}

// 00536B20: an empty profile string leaves the reset value untouched.
void apply_track_field(unsigned field, const char *text) {
  if (!*text)
    return;
  auto *const destination = track_field_destination(field);
  if (track_field_is_text(field)) {
    const unsigned width = field == 1 ? 32 : 64;
    core::copy_n_006c4b00(destination, text, width);
    destination[width - 1] = '\0';
    return;
  }

  auto *const integer = reinterpret_cast<std::int32_t *>(destination);
  auto *const real = reinterpret_cast<float *>(destination);
  switch (field) {
  case 3:
  case 4:
    apply_track_distance(text, *real);
    break;
  case 5:
    scan_track_profile_float(text, *real);
    *real *= 0x1.1df472p-6f;
    break;
  case 6:
    scan_track_profile_float_pair(text, *real,
                                  server_track_cell<0xbdcd48, float>());
    break;
  case 9:
    scan_track_profile_float(text, *real);
    break;
  case 10: {
    std::int32_t type = static_cast<std::int32_t>(field);
    scan_track_profile_integer(text, type);
    *integer = type < 0 ? 0 : type > 5 ? 5 : type;
    break;
  }
  case 11:
    scan_track_profile_integer(text, *integer);
    if (*integer < -1)
      *integer = -1;
    else if (*integer > 1)
      *integer = 1;
    break;
  case 23:
    scan_track_profile_integer(text, *integer);
    if (*integer < 1)
      *integer = 1;
    else if (*integer > 12)
      *integer = 12;
    break;
  case 24:
    scan_track_profile_float(text, *real);
    if (*real < 0.7f)
      *real = 0.7f;
    else if (*real > 3.0f)
      *real = 3.0f;
    break;
  default:
    scan_track_profile_integer(text, *integer);
    break;
  }
}

// 005367E0: the startup bank owns all 64 records and unwinds in reverse.
void __cdecl destroy_track_profiles() {
  auto &profiles = track_profiles();
  for (unsigned index = profile_count; index != 0; --index)
    server_season_destroy_005cf7e2(&profiles[index - 1].value, nullptr);
}

} // namespace

// CRT initializer slot 2337 (0071C484), Server 00536790.
void __cdecl cpp_initializer_00536790() {
  const void *const table = track_ini_profile_methods_006eea4c();
  for (auto &profile : track_profiles()) {
    auto &fields =
        *reinterpret_cast<core::ProfileStartupWords *>(&profile.value);
    core::clear_profile_startup_fields(fields);
    fields.table = table;
  }
  register_exit_006c4a50(destroy_track_profiles);
}

// Server 00536EA0: the 25 registrations are removed before parsing, even on
// load failure.
std::int32_t __cdecl read_track_profile_00536ea0() {
  nr::physics::TrackFpuState fpu_state;
  nr::physics::save_track_fpu_0056772e(&fpu_state, 1, 3); // Server 0056723E
  core::game_control_word_005676f0();                     // Server 00567200
  reset_track_fields();

  clear_track_profile_texts();
  auto &texts = track_profile_texts();
  auto &profiles = track_profiles();
  const auto &descriptions =
      server_track_cell<0xbdfca8, const char *[track_field_count]>();
  for (unsigned field = 0; field != track_field_count; ++field)
    register_track_string(profiles[field], texts[field], "track",
                          track_keys[field], descriptions[field]);
  const bool loaded = load_track_strings(track_field_count);

  if (loaded) {
    for (unsigned field = 0; field != track_field_count; ++field)
      apply_track_field(field, texts[field]);

    auto &direction = server_track_cell<0xbdce50, volatile std::int32_t>();
    if (direction > 1) {
      const auto type = server_track_cell<0xbdad70, std::int32_t>();
      if (type >= 0)
        direction = 1;
      if (type < 0 || type > 4)
        direction = 0;
    }
  }
  nr::physics::restore_track_fpu_0056775d(&fpu_state); // Server 0056726D
  return loaded;
}

// Server 00537190 removes all seven registrations before applying weather.
std::uint32_t __cdecl load_track_weather_00537190() {
  auto &weather = server_track_cell<0xbdcd94, float[7]>();
  reset_track_weather(weather);
  clear_track_profile_texts();
  auto &profiles = track_profiles();
  auto &texts = track_profile_texts();
  for (unsigned i = 0; i != 7; ++i)
    register_track_string(profiles[i], texts[i], "weather", weather_keys[i],
                          weather_descriptions[i]);
  if (!load_track_strings(7))
    return 0;
  nr::physics::detail::apply_track_weather(weather, texts,
                                           background_configuration_0055a190(),
                                           scan_track_profile_float);
  return 1;
}

namespace {

auto &pit_map() { return server_track_cell<0xbdae08, PitLaneMap>(); }

float *__fastcall pit_slot_00535890(PitLaneSegment *segment, void *,
                                    std::int32_t index) {
  return segment->entry_00535d80(index);
}
float __fastcall pit_radius_005358b0(PitLaneSegment *segment, void *,
                                     std::int32_t index) {
  return segment->distance_00535da0(index);
}
std::int32_t __fastcall pit_capacity_00535810(PitLaneSegment *segment) {
  return segment->capacity_00535d00();
}
void __fastcall reset_pit_lane_00535820(PitLaneSegment *segment) {
  segment->reset_00535d10();
}

void *const pit_lane_methods_006f4388[]{
    reinterpret_cast<void *>(pit_slot_00535890),
    reinterpret_cast<void *>(pit_radius_005358b0),
    reinterpret_cast<void *>(refresh_pit_lane_segment_005358c0),
    reinterpret_cast<void *>(pit_capacity_00535810),
    reinterpret_cast<void *>(reset_pit_lane_00535820),
};

struct ServerPitScan {
  static constexpr auto integer = scan_track_profile_integer;
  static constexpr auto real = scan_track_profile_float;
  static constexpr auto values = scan_track_profile_values;
};

} // namespace

// CRT slot 2338: install the Server pit table in both live segments.
void __cdecl cpp_initializer_00536820() {
  for (auto &segment : pit_map().segments)
    static_cast<volatile PitLaneSegment &>(segment).table =
        const_cast<void **>(pit_lane_methods_006f4388);
}

// Server 005378A0: each lane loads its settings before its 50 stall positions.
std::uint32_t __cdecl load_pit_profiles_005378a0() {
  auto &map = pit_map();
  const auto &length = server_track_cell<0xbac988, const volatile float>();
  auto &sections = server_track_cell<0xbdcd50, char[2][32]>();
  auto &profiles = track_profiles();
  auto &texts = track_profile_texts();
  auto &stall_keys = server_track_cell<0xbdb548, char[pit_stall_count][32]>();
  map.reset_005360c0();
  for (std::int32_t lane = 0; lane != 2; ++lane) {
    auto &segment = map.segments[lane];
    auto &section = sections[lane];
    format_006c4a91(section, "pit_lane_%d", lane);
    reset_pit_settings(segment, length);
    clear_track_profile_texts();
    for (unsigned field = 0; field != pit_field_count; ++field)
      register_track_string(profiles[field], texts[field], section,
                            pit_keys[field]);
    if (!load_track_strings(pit_field_count))
      return 0;
    for (unsigned field = 0; field != pit_field_count; ++field)
      apply_pit_setting<ServerPitScan>(map, lane, field, texts[field]);

    clear_track_profile_texts();
    for (std::int32_t i = 0; i != pit_stall_count; ++i) {
      format_006c4a91(stall_keys[i], "stall_%d", i);
      register_track_string(profiles[i], texts[i], section, stall_keys[i]);
    }
    if (!load_track_strings(pit_stall_count))
      return 0;
    for (std::int32_t i = 0; i != pit_stall_count; ++i) {
      auto *const z = pit_entry(segment, i) + 2;
      auto *const y = pit_entry(segment, i) + 1;
      auto *const x = pit_entry(segment, i);
      scan_track_profile_pit_position(texts[i], x, y, z);
    }
  }
  map.populate_00536100();
  if (!map.value_04)
    build_default_pit_lane(map, length);
  return 1;
}

namespace {

auto &starting_grid() { return server_track_cell<0xbdcfb0, GridData>(); }

} // namespace

// CRT slot 2339 installs the grid's five entries before a track is loaded.
void __cdecl cpp_initializer_00536850() {
  starting_grid().methods = &grid_methods;
}

// Server 00537BD0. The pace and driver positions use separate profile loads.
std::uint32_t __cdecl load_starting_grid_00537bd0(std::uint32_t grid_index) {
  auto &grid = starting_grid();
  auto &section = server_track_cell<0xbdce04, char[0x28]>();
  format_006c4a91(section, "starting_grid_%d",
                  static_cast<std::int32_t>(grid_index));
  reset_starting_grid(&grid);
  clear_track_profile_texts();

  auto &profiles = track_profiles();
  auto &texts = track_profile_texts();
  register_track_string(profiles[0], texts[0], section, "stall_pace");
  if (!load_track_strings(1))
    return 0;
  scan_track_profile_position(texts[0], grid.pace);

  clear_track_profile_texts();
  auto &keys = server_track_cell<0xbdb548, char[profile_count][32]>();
  for (std::int32_t i = 0; i != static_cast<std::int32_t>(profile_count); ++i) {
    format_006c4a91(keys[i], "stall_%d", i);
    register_track_string(profiles[i], texts[i], section, keys[i]);
  }
  if (!load_track_strings(profile_count))
    return 0;
  for (std::int32_t i = 0; i != static_cast<std::int32_t>(profile_count); ++i)
    scan_track_profile_position(texts[i], grid_slot(&grid, nullptr, i));
  count_grid_slots(grid);
  if (!grid.count)
    build_default_grid(grid,
                       server_track_cell<0xbac988, const volatile float>());
  return 1;
}

// 00537DB0. The signed flag is last so incomplete rows keep their -1 marker.
std::uint32_t __cdecl
load_track_checkpoints_00537db0(std::uint32_t configuration) {
  constexpr auto count = checkpoint_count;
  auto &section = server_track_cell<0xbdad78, char[0x28]>();
  auto &entries = server_track_cell<0xbdaae8, Checkpoint[count]>();
  auto &entry_count = server_track_cell<0xbdd318, std::int32_t>();
  auto &qual_only = server_track_cell<0xbdfca4, std::uint8_t>();
  format_006c4a91(section, "configuration_%d",
                  static_cast<std::int32_t>(configuration));
  reset_checkpoints(entries, entry_count);
  qual_only = 0;
  clear_track_profile_texts();

  auto &profiles = track_profiles();
  auto &texts = track_profile_texts();
  auto &keys = server_track_cell<0xbdb548, char[count][32]>();
  for (std::int32_t i = 0; i != count; ++i) {
    format_006c4a91(keys[i], "checkpoint_%d", i);
    register_track_string(profiles[i], texts[i], section, keys[i]);
  }

  graphics::ProfileSingleValueBool qualification;
  server_construct_profile_005cf812(&qualification.value, nullptr, 0x28,
                                    "AppRuleCutCourse", "qual_only",
                                    &server_track_cell<0xbdfd11, char>(), 2, 2);
  qualification.destination = &qual_only;
  qualification.default_value = qualification.parsed_value = qual_only;
  reinterpret_cast<core::ProfileStartupWords &>(qualification.value).table =
      startup_bool_methods();

  const bool loaded = load_track_strings(count);
  if (loaded) {
    for (std::int32_t i = 0; i != count; ++i)
      scan_track_profile_checkpoint(texts[i], entries[i].coordinates,
                                    entries[i].flag);
    count_checkpoints(entries, entry_count);
  }
  server_season_destroy_005cf7e2(&qualification.value, nullptr);
  return loaded;
}

// 00537F50 reads the selected model's series and loads its lap record.
__declspec(noinline) std::uint32_t __cdecl load_track_record_00537f50() {
  const auto &selected_model =
      server_track_cell<0xc05996, volatile std::uint32_t>();
  if (selected_model == 0xffffffffu)
    return 0;
  const auto *model = server_zero_state_00760000 +
                      (0xc110a0 - 0x760000 + selected_model * 0x15b8u);
  std::uint32_t series;
  std::memcpy(&series, model + 0x596, sizeof(series));
  auto &section = server_track_cell<0xbdade4, char[0x20]>();
  auto &lap_time = server_track_cell<0xbdb53c, float>();
  auto &holder = server_track_cell<0xbdce2c, char[32]>();
  format_006c4a91(section, "%s", record_series[series]);
  lap_time = -1.0f;
  holder[0] = '\0';
  clear_track_profile_texts();

  auto &profiles = track_profiles();
  auto &texts = track_profile_texts();
  register_track_string(profiles[0], texts[0], section, record_keys[0]);
  register_track_string(profiles[1], texts[1], section, record_keys[1]);
  if (!load_track_strings(2))
    return 0;
  scan_track_profile_float(texts[0], lap_time);
  if (*texts[1]) {
    core::copy_n_006c4b00(holder, texts[1], sizeof(holder));
    holder[sizeof(holder) - 1] = '\0';
  }
  return 1;
}

namespace {

#pragma pack(push, 1)
template <class T> struct RuleProfile {
  ServerProfileBase value;
  T *destination;
  T default_value, parsed_value;
};
struct InnerLoopSettings {
  float areas[2][4];
  std::int32_t count;
};
struct PitGateSettings {
  float points[12];
  std::uint8_t enabled;
};
#pragma pack(pop)
static_assert(sizeof(RuleProfile<float>) == 0x2e &&
              sizeof(RuleProfile<std::uint8_t>) == 0x28);
static_assert(offsetof(InnerLoopSettings, count) == 0x20 &&
              sizeof(PitGateSettings) == 0x31);

template <class T>
void bind_rule_profile(RuleProfile<T> &profile, T &field, const void *methods,
                       const char *section, const char *key,
                       const char *description) {
  server_construct_profile_005cf812(&profile.value, nullptr, 0x28, section, key,
                                    description, 2, 2);
  profile.destination = &field;
  std::memcpy(&profile.default_value, &field, sizeof(T));
  std::memcpy(&profile.parsed_value, &profile.default_value, sizeof(T));
  reinterpret_cast<core::ProfileStartupWords &>(profile.value).table = methods;
}

void reload_track_rule_ini() { ::ProfileManager::Load(0x28, "track.ini"); }

// 004216B0 leaves the count registered across both reads and parses areas in
// reverse.
void __fastcall load_inner_loop_004216b0(std::uint8_t *rule) {
  start_inner_loop_track_profiles();
  auto &settings = *reinterpret_cast<InnerLoopSettings *>(rule + 0xf7);
  std::memset(&settings, 0, sizeof(settings));
  RuleProfile<std::int32_t> count_profile;
  constexpr char section[] = "AppRuleInnerLoop";
  bind_rule_profile(count_profile, settings.count, startup_integer_methods(),
                    section, "num_areas", &server_track_cell<0x870a99, char>());
  reload_track_rule_ini();
  if (settings.count > 2)
    settings.count = 2;
  const auto registered = settings.count;
  auto &profiles = server_track_cell<0x86e2b0, SeasonStringProfile<128>[2]>();
  auto &texts = server_track_cell<0x8707c8, char[2][128]>();
  auto &keys = server_track_cell<0x86e6b8, char[2][24]>();
  for (std::int32_t i = 0; i < registered; ++i) {
    std::memcpy(keys[i], "area_0", sizeof("area_0"));
    keys[i][5] = static_cast<char>('0' + i);
    register_track_string(profiles[i], texts[i], section, keys[i],
                          "dlongmin dlongmax dlatmin dlatmax");
  }
  reload_track_rule_ini();
  for (std::int32_t i = 0; i < registered; ++i)
    server_season_uninitialize_005cf7d0(&profiles[i].value, nullptr);
  for (auto i = registered; i > 0;) {
    --i;
    if (!scan_track_profile_values(texts[i], settings.areas[i], 4)) {
      settings.count = 0;
      break;
    }
  }
  server_season_destroy_005cf7e2(&count_profile.value, nullptr);
}

void __fastcall load_gilligan_00421d30(std::uint8_t *rule) {
  auto &lane = *reinterpret_cast<std::int32_t *>(rule + 0xf7);
  lane = -1;
  RuleProfile<std::int32_t> profile;
  bind_rule_profile(profile, lane, startup_integer_methods(), "AppRuleGilligan",
                    "LaneIndex", &server_track_cell<0x870a9a, char>());
  reload_track_rule_ini();
  server_season_destroy_005cf7e2(&profile.value, nullptr);
}

bool missing_pit_gate_coordinate(const float *value) {
  constexpr float cutoff = -10000.0f;
  std::uint16_t status;
  __asm {
        mov eax, value
        fld dword ptr [eax]
        fcomp dword ptr [cutoff]
        fnstsw ax
        mov status, ax
  }
  return (status & 0x0500) == 0x0100;
}

// 0041E070 loads both ends of each gate before deriving its circular bounds.
void __fastcall load_enter_pits_0041e070(std::uint8_t *rule) {
  auto &gates = *reinterpret_cast<PitGateSettings(*)[4]>(rule + 0x337);
  for (auto &gate : gates) {
    gate.enabled = 0;
    for (unsigned point = 0; point != 8; ++point)
      gate.points[point] = -10000.0f;
  }
  constexpr const char *point_keys[]{
      "pit0_access_point0_dlat",   "pit0_access_point0_dlong",
      "pit0_access_point1_dlat",   "pit0_access_point1_dlong",
      "pit0_entrance_point0_dlat", "pit0_entrance_point0_dlong",
      "pit0_entrance_point1_dlat", "pit0_entrance_point1_dlong",
      "pit1_access_point0_dlat",   "pit1_access_point0_dlong",
      "pit1_access_point1_dlat",   "pit1_access_point1_dlong",
      "pit1_entrance_point0_dlat", "pit1_entrance_point0_dlong",
      "pit1_entrance_point1_dlat", "pit1_entrance_point1_dlong",
  };
  constexpr unsigned order[]{0, 2, 1, 3};
  RuleProfile<float> profiles[16];
  auto &descriptions = server_track_cell<0x870a89, char[16]>();
  const auto *const methods = startup_float_methods();
  for (unsigned i = 0; i != 16; ++i)
    bind_rule_profile(profiles[i], gates[order[i / 4]].points[i % 4], methods,
                      "AppRuleEnterPits", point_keys[i], &descriptions[i]);
  reload_track_rule_ini();
  for (auto index : order) {
    auto &gate = gates[index];
    auto *const points = gate.points;
    gate.enabled = !missing_pit_gate_coordinate(points + 1) &&
                   !missing_pit_gate_coordinate(points) &&
                   !missing_pit_gate_coordinate(points + 3) &&
                   !missing_pit_gate_coordinate(points + 2);
    if (gate.enabled)
      build_pit_rule_gate_0041de80(rule, nullptr, points);
  }
  for (unsigned i = 16; i != 0; --i)
    server_season_destroy_005cf7e2(&profiles[i - 1].value, nullptr);
}

void __fastcall load_cut_course_0041c960(std::uint8_t *rule) {
  auto &qualify_only = rule[0x1e7];
  qualify_only = 0;
  RuleProfile<std::uint8_t> profile;
  bind_rule_profile(profile, qualify_only, startup_bool_methods(),
                    "AppRuleCutCourse", "qual_only",
                    &server_track_cell<0x870a88, char>());
  reload_track_rule_ini();
  server_season_destroy_005cf7e2(&profile.value, nullptr);
}

} // namespace

// Server 0041C120 uses five separate live rules.
void __cdecl load_track_rule_profiles_0041c120() {
  load_inner_loop_004216b0(&server_track_cell<0x86db38, std::uint8_t>());
  load_gilligan_00421d30(&server_track_cell<0x8708c8, std::uint8_t>());
  load_enter_pits_0041e070(&server_track_cell<0x86f170, std::uint8_t>());
  load_enter_pits_0041e070(&server_track_cell<0x86fc38, std::uint8_t>());
  load_cut_course_0041c960(&server_track_cell<0x86c1f8, std::uint8_t>());
}

// Server 00538070. Only the first five loaders can fail the transaction.
__declspec(noinline) std::uint32_t __cdecl
load_track_configuration_00538070(std::uint32_t, std::uint32_t) {
  nr::physics::TrackFpuState state;
  nr::physics::save_track_fpu_0056772e(&state, 1, 3); // Server 0056723E
  core::game_control_word_005676f0();                 // Server 00567200
  const auto *const args =
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1;
  const bool loaded =
      read_track_profile_00536ea0() && load_track_weather_00537190() &&
      load_pit_profiles_005378a0() && load_starting_grid_00537bd0(args[0]) &&
      load_track_checkpoints_00537db0(args[1]);
  if (loaded) {
    load_track_material_profile_0050f6e0("track.ini");
    load_track_record_00537f50();
    load_track_rule_profiles_0041c120();
    core::game_control_word_005676f0();
  }
  nr::physics::restore_track_fpu_0056775d(&state); // Server 0056726D
  return loaded;
}

// Server 00594DC0. The interrupt remains installed throughout enumeration.
void __cdecl prepare_game_foreground_00594dc0() {
  constexpr unsigned row_size = 0x120, capacity = 128;
  auto &rows = server_track_cell<0xd8b4c0, char[row_size * capacity]>();
  auto &count = server_track_cell<0xd944d0, volatile std::uint32_t>();
  __stosd(reinterpret_cast<unsigned long *>(rows), 0,
          sizeof(rows) / sizeof(unsigned long));
  count = 0;

  char name[0x404];
  if (::fileChDir(::fileGetHomeDir()) && ::fileChDir("tracks") &&
      ::fileFindFirstDir(name, "*")) {
    do {
      if (name[0] == '.' || !::fileChDir(::fileGetHomeDir()) ||
          !::fileChDir("tracks") || !::fileChDir(name) ||
          !::fileExists("track.ini") || !read_track_profile_00536ea0())
        continue;

      const auto row_at = [&] { return rows + row_size * count; };
      core::copy_n_006c4b00(row_at(), name, 31);
      core::copy_n_006c4b00(row_at() + 0x20,
                            server_track_cell<0xbdaac8, char[32]>(), 31);
      core::copy_n_006c4b00(row_at() + 0x40,
                            server_track_cell<0xbdcdb0, char[64]>(), 63);
      core::copy_n_006c4b00(row_at() + 0x80,
                            server_track_cell<0xbdd2d8, char[64]>(), 63);
      core::copy_n_006c4b00(row_at() + 0xc0,
                            server_track_cell<0xbdada0, char[64]>(), 63);

      const auto index = count;
      auto *const fields = reinterpret_cast<volatile std::uint32_t *>(
          rows + row_size * index + 0x100);
      fields[0] = server_track_cell<0xbdcf9c, std::uint32_t>();
      fields[1] = server_track_cell<0xbdad70, std::uint32_t>();
      fields[2] = server_track_cell<0xbdd2c4, std::uint32_t>();
      fields[3] = server_track_cell<0xbdad6c, std::uint32_t>();
      fields[4] = server_track_cell<0xbdce00, std::uint32_t>();
      fields[5] = server_track_cell<0xbdd31c, std::uint32_t>();
      fields[6] = server_track_cell<0xbdd2c8, std::uint32_t>();
      fields[7] = server_track_cell<0xbdd2cc, std::uint32_t>();
      count = index + 1;
      if (index + 1 == capacity)
        break;
    } while (::fileFindNextDir(name));
    ::fileFindDone();
  }
  server_track_cell<0xd944d4, volatile std::uint8_t>() = 1;
}

} // namespace nr2003::server

#else

#include "../network/discovery_target_profile.h"
#include "../network/packet_text.h"
#include "../physics/track_frame.h"
#include "../physics/coefficient_loader.h"
#include "crt_startup.h"
#include "game_background.h"
#include "game_server_session_transition.h"
#include "game_server_track_providers.h"
#include "physics/track_initialization.h"
#include "profile_series.h"
#include "series_profiles.h"
#include "task_thread.h"

#include <intrin.h>

namespace nr2003::core {

extern std::uint8_t track_profile_scan_data_00bdba58[];
extern std::uint8_t configuration_track_ready_00d95464[];
extern std::uint8_t main_zero_state_00761000[0x84f000];
void __fastcall build_pit_rule_gate_0041de80(void *, void *, float *);
SeriesProfileValue *__fastcall
construct_profile_005cfd02(SeriesProfileValue *, void *, std::int32_t,
                           const char *, const char *, const char *,
                           std::int32_t, std::int32_t);

namespace {

using nr::physics::TrackModelNameProfile;

constexpr unsigned first_profile = 0xbde2b0;
constexpr unsigned profile_count = 64;
constexpr unsigned track_field_count = 25;

template <class T = char> T *track_profile_address(unsigned address) {
  const auto base =
      reinterpret_cast<std::uintptr_t>(track_profile_scan_data_00bdba58);
  return reinterpret_cast<T *>(base + (address - 0xbdba58u));
}

auto &track_profiles() {
  return *track_profile_address<TrackModelNameProfile[profile_count]>(
      first_profile);
}

auto &track_profile_texts() {
  return *track_profile_address<char[profile_count][64]>(0xbdccd8);
}
auto &track_profile_keys() {
  return *track_profile_address<char[profile_count][32]>(0xbdc4d8);
}
auto &starting_grid() { return *track_profile_address<GridData>(0xbddf40); }

struct MainPitScan {
  static void integer(const char *text, std::int32_t &value) {
    scan_006c4ac9(text, "%d", &value);
  }
  static int real(const char *text, float &value) {
    return scan_006c4ac9(text, "%f", &value);
  }
  static void values(const char *text, float *value, unsigned count) {
    if (count == 2)
      scan_006c4ac9(text, "%f %f", value, value + 1);
    else if (count == 3)
      scan_006c4ac9(text, "%f %f %f", value, value + 1, value + 2);
    else
      scan_006c4ac9(text, "%f %f %f %f", value, value + 1, value + 2,
                    value + 3);
  }
};

void register_track_string(TrackModelNameProfile &profile, char (&text)[64],
                           const char *section, const char *key,
                           const char *description = nullptr) {
  profile.value.initialize_005cfcc6(0x28, section, key, description, 2, 2);
  profile.destination = text;
  copy_n_006c4b00(profile.default_value, text, sizeof text);
  copy_n_006c4b00(profile.current_value, profile.default_value, sizeof text);
}

bool load_track_strings(unsigned count) {
  const auto loaded = load_profile_005cfd26(0x28, "track.ini");
  auto &profiles = track_profiles();
  for (unsigned i = 0; i != count; ++i)
    profiles[i].value.uninitialize_005cfcc0();
  return loaded != 0;
}

// 0074C130. Registration and parsing use the same order.
constexpr const char *track_fields[track_field_count]{
    "track_name",          "track_name_short",
    "track_num_turns",     "track_length",
    "track_altitude",      "track_north_angle",
    "starter_decision",    "starting_grid_0",
    "starting_grid_1",     "road_caution_advance_dlong",
    "track_type",          "track_dir",
    "track_city",          "track_state",
    "track_length_n_type", "track_misc_info_1",
    "track_misc_info_2",   "track_misc_info_3",
    "track_misc_info_4",   "track_misc_info_5",
    "max_starters",        "default_event_laps",
    "default_qual_laps",   "track_base_month",
    "track_buildup_rate",
};

constexpr unsigned track_destinations[track_field_count]{
    0xbddd40, 0xbdba58, 0xbdbd70, 0xbddf2c, 0xbdc4d0, 0xbdbcf8, 0xbddf28,
    0xbde258, 0xbde25c, 0xbde260, 0xbdbd00, 0xbddde0, 0xbde268, 0xbdbd30,
    0xbdba18, 0xbdde68, 0xbdde28, 0xbddee8, 0xbddea8, 0xbddde8, 0xbde254,
    0xbdbcfc, 0xbddd90, 0xbde2ac, 0xbdbd04,
};

constexpr bool is_text_field(unsigned index) {
  return index < 2 || (index >= 12 && index < 20);
}

// 00536D60. Text defaults write through the null, not through the whole field.
void reset_track_fields() {
  static const char *const defaults[]{
      "Noname Speedway", "Noname", "Nocity", "Nostate", "Nolength Notype",
  };
  static constexpr std::uint32_t number_defaults[track_field_count]{
      0, 0, 0, 0, 0, 0, 0x42c80000, 1, 1,   0x43fa0000, 5, 10000,      0,
      0, 0, 0, 0, 0, 0, 0,          0, 999, 2,          7, 0x3f800000,
  };
  unsigned text_index = 0;
  for (unsigned i = 0; i != track_field_count; ++i) {
    const unsigned address = track_destinations[i];
    if (is_text_field(i)) {
      const char *text = text_index < 5
                             ? defaults[text_index]
                             : track_profile_address(0xbe0c9c + text_index - 5);
      std::strcpy(track_profile_address(address), text);
      ++text_index;
    } else {
      *track_profile_address<std::uint32_t>(address) = number_defaults[i];
      if (i == 6)
        *track_profile_address<float>(0xbddcd8) = 100.0f;
    }
  }
}

// 00536FA0. A missing unit leaves the numeric value unchanged.
void scan_track_distance(const char *text, float *value) {
  char unit;
  const auto count = scan_006c4ac9(text, "%f%c", value, &unit);
  if (count == 0) {
    *value = 0.0f;
  } else if (count == 2) {
    switch (unit) {
    case 'f':
      *value *= 0x1.381998p-2f;
      break;
    case 'k':
      *value *= 1000.0f;
      break;
    case 'm':
      *value *= 0x1.925334p+10f;
      break;
    }
  }
}

// 00537010. Empty strings leave the default intact.
void apply_track_field(unsigned index, const char *text) {
  if (!*text)
    return;
  const unsigned address = track_destinations[index];
  if (is_text_field(index)) {
    const unsigned bytes = index == 1 ? 32 : 64;
    auto *output = track_profile_address(address);
    copy_n_006c4b00(output, text, bytes);
    output[bytes - 1] = '\0';
    return;
  }

  auto *integer = track_profile_address<std::int32_t>(address);
  auto *real = track_profile_address<float>(address);
  switch (index) {
  case 3:
  case 4:
    scan_track_distance(text, real);
    break;
  case 5:
    scan_006c4ac9(text, "%f", real);
    *real *= 0x1.1df472p-6f;
    break;
  case 6:
    scan_006c4ac9(text, "%f %f", real, track_profile_address<float>(0xbddcd8));
    break;
  case 9:
    scan_006c4ac9(text, "%f", real);
    break;
  case 10: {
    // The native scan uses the field index as its initial value.
    std::int32_t type = static_cast<std::int32_t>(index);
    scan_006c4ac9(text, "%d", &type);
    *integer = type < 0 ? 0 : type > 5 ? 5 : type;
    break;
  }
  case 11:
    scan_006c4ac9(text, "%d", integer);
    if (*integer < -1)
      *integer = -1;
    else if (*integer > 1)
      *integer = 1;
    break;
  case 23:
    scan_006c4ac9(text, "%d", integer);
    if (*integer < 1)
      *integer = 1;
    else if (*integer > 12)
      *integer = 12;
    break;
  case 24:
    scan_006c4ac9(text, "%f", real);
    if (*real < 0.7f)
      *real = 0.7f;
    else if (*real > 3.0f)
      *real = 3.0f;
    break;
  default:
    scan_006c4ac9(text, "%d", integer);
    break;
  }
}

// 00536CD0. The table owns 64 profiles, not just the catalog's first 25.
void __cdecl destroy_track_profiles_00536cd0() {
  auto &profiles = track_profiles();
  for (unsigned i = profile_count; i != 0; --i) {
    profiles[i - 1].value.destroy_005cfcd2();
  }
}

} // namespace

// 00536C80, 00536C90, 00536CC0. Do not write the unused fields.
void __cdecl start_track_profiles_00536c80() {
  for (auto &profile : track_profiles()) {
    auto *bytes = reinterpret_cast<std::uint8_t *>(&profile.value);
    std::memset(bytes + 8, 0, 12);
    std::memset(bytes + 0x1c, 0, 6);
    const auto table =
        const_cast<void **>(nr::physics::track_model_profile_table_006efa4c);
    profile.value.table = table;
  }
  register_exit_006c4f40(destroy_track_profiles_00536cd0);
}

// Main CRT slot 2339 (00536D40) installs the table without resetting the grid.
void __cdecl cpp_initializer_00536d40() {
  starting_grid().methods = &grid_methods;
}

// 00537390. Unregister the strings even when the profile cannot be loaded.
std::int32_t __cdecl read_track_profile_00537390() {
  nr::physics::TrackFpuState state;
  nr::physics::save_track_fpu_0056772e(&state, 1, 3);
  game_control_word_005676f0();
  reset_track_fields();

  auto &texts = *track_profile_address<char[64][64]>(0xbdccd8);
  std::memset(texts, 0, sizeof(texts));
  auto &profiles = track_profiles();
  const auto *descriptions = track_profile_address<const char *>(0xbe0c38);
  for (unsigned i = 0; i != track_field_count; ++i) {
    MainCString<64>::initialize(reinterpret_cast<MainCString<64>::Profile*>(&profiles[i]), nullptr,
        0x28, "track", track_fields[i], descriptions[i], texts[i], 2, 2);
  }
  const auto loaded = load_profile_005cfd26(0x28, "track.ini");
  for (unsigned i = 0; i != track_field_count; ++i) {
    profiles[i].value.uninitialize_005cfcc0();
  }
  if (loaded) {
    for (unsigned i = 0; i != track_field_count; ++i) {
      apply_track_field(i, texts[i]);
    }
    auto &direction = *track_profile_address<std::int32_t>(0xbddde0);
    if (direction > 1) {
      const auto type = *track_profile_address<const std::int32_t>(0xbdbd00);
      direction = type >= 0 && type <= 4;
    }
  }
  nr::physics::restore_track_fpu_0056775d(&state);
  return loaded != 0;
}

// Main 00537680 loads all seven weather values before applying them.
std::uint32_t __cdecl load_track_weather_00537680() {
  auto &weather = *track_profile_address<float[7]>(0xbddd24);
  auto &texts = track_profile_texts();
  auto &profiles = track_profiles();
  reset_track_weather(weather);
  std::memset(texts, 0, sizeof texts);
  for (unsigned i = 0; i != 7; ++i)
    register_track_string(profiles[i], texts[i], "weather", weather_keys[i],
                          weather_descriptions[i]);
  if (!load_track_strings(7))
    return 0;
  const auto scan = [](const char *text, float &value) {
    return scan_006c4ac9(text, "%f", &value);
  };
  nr::physics::detail::apply_track_weather(
      weather, texts, background_configuration_0055a680(), scan);
  return 1;
}

// Main 00537D90 loads the settings and stalls for each pit lane in order.
std::uint32_t __cdecl load_pit_profiles_00537d90() {
  auto &map = nr::physics::pit_lane_map_00bdbd98;
  const auto &length = *track_profile_address<const volatile float>(0xbad918);
  auto &sections = *track_profile_address<char[2][32]>(0xbddce0);
  auto &profiles = track_profiles();
  auto &texts = track_profile_texts();
  auto &keys = track_profile_keys();
  map.reset_005360c0();
  for (std::int32_t lane = 0; lane != 2; ++lane) {
    auto &segment = map.segments[lane];
    auto &section = sections[lane];
    format_006c4f81(section, "pit_lane_%d", lane);
    reset_pit_settings(segment, length);
    std::memset(texts, 0, sizeof texts);
    for (unsigned field = 0; field != pit_field_count; ++field)
      register_track_string(profiles[field], texts[field], section,
                            pit_keys[field]);
    if (!load_track_strings(pit_field_count))
      return 0;
    for (unsigned field = 0; field != pit_field_count; ++field)
      apply_pit_setting<MainPitScan>(map, lane, field, texts[field]);

    std::memset(texts, 0, sizeof texts);
    for (std::int32_t i = 0; i != pit_stall_count; ++i) {
      format_006c4f81(keys[i], "stall_%d", i);
      register_track_string(profiles[i], texts[i], section, keys[i]);
    }
    if (!load_track_strings(pit_stall_count))
      return 0;
    for (std::int32_t i = 0; i != pit_stall_count; ++i) {
      auto *const z = pit_entry(segment, i) + 2;
      auto *const y = pit_entry(segment, i) + 1;
      auto *const x = pit_entry(segment, i);
      scan_006c4ac9(texts[i], "%f %f %f", x, y, z);
    }
  }
  map.populate_00536100();
  if (!map.value_04)
    build_default_pit_lane(map, length);
  return 1;
}

// Main 005380C0 loads the pace position before it registers the driver
// positions.
std::uint32_t __cdecl load_starting_grid_005380c0(std::uint32_t grid_index) {
  auto &grid = starting_grid();
  auto &section = *track_profile_address<char[0x28]>(0xbddd94);
  format_006c4f81(section, "starting_grid_%d",
                  static_cast<std::int32_t>(grid_index));
  reset_starting_grid(&grid);

  auto &profiles = track_profiles();
  auto &texts = track_profile_texts();
  std::memset(texts, 0, sizeof texts);
  register_track_string(profiles[0], texts[0], section, "stall_pace");
  if (!load_track_strings(1))
    return 0;
  scan_006c4ac9(texts[0], "%f %f %f", &grid.pace[0], &grid.pace[1],
                &grid.pace[2]);

  std::memset(texts, 0, sizeof texts);
  auto &keys = track_profile_keys();
  for (std::int32_t i = 0; i != static_cast<std::int32_t>(profile_count); ++i) {
    format_006c4f81(keys[i], "stall_%d", i);
    register_track_string(profiles[i], texts[i], section, keys[i]);
  }
  if (!load_track_strings(profile_count))
    return 0;
  for (std::int32_t i = 0; i != static_cast<std::int32_t>(profile_count); ++i) {
    auto &slot = grid_slot(&grid, nullptr, i);
    scan_006c4ac9(texts[i], "%f %f %f", &slot[0], &slot[1], &slot[2]);
  }
  count_grid_slots(grid);
  if (!grid.count)
    build_default_grid(grid,
                       *track_profile_address<const volatile float>(0xbad918));
  return 1;
}

// Main 005382A0 keeps the local Boolean registered through the shared string
// load.
std::uint32_t __cdecl
load_track_checkpoints_005382a0(std::uint32_t configuration) {
  auto &section = *track_profile_address<char[0x28]>(0xbdbd08);
  auto &entries =
      *track_profile_address<Checkpoint[checkpoint_count]>(0xbdba78);
  auto &entry_count = *track_profile_address<std::int32_t>(0xbde2a8);
  auto &qual_only = *track_profile_address<std::uint8_t>(0xbe0c34);
  format_006c4f81(section, "configuration_%d",
                  static_cast<std::int32_t>(configuration));
  reset_checkpoints(entries, entry_count);
  qual_only = 0;

  auto &profiles = track_profiles();
  auto &texts = track_profile_texts();
  auto &keys = track_profile_keys();
  std::memset(texts, 0, sizeof texts);
  for (std::int32_t i = 0; i != checkpoint_count; ++i) {
    format_006c4f81(keys[i], "checkpoint_%d", i);
    register_track_string(profiles[i], texts[i], section, keys[i]);
  }

  graphics::ProfileSingleValueBool qualification;
  construct_profile_005cfd02(&qualification.value, nullptr, 0x28,
                             "AppRuleCutCourse", "qual_only",
                             track_profile_address(0xbe0ca1), 2, 2);
  qualification.destination = &qual_only;
  qualification.default_value = qualification.parsed_value = qual_only;
  qualification.value.table = graphics::bool_profile_table_006ed680;

  const bool loaded = load_track_strings(checkpoint_count);
  if (loaded) {
    for (std::int32_t i = 0; i != checkpoint_count; ++i) {
      auto &entry = entries[i];
      auto &point = entry.coordinates;
      scan_006c4ac9(texts[i], "%f %f %f %f %d", &point[0], &point[1], &point[2],
                    &point[3], &entry.flag);
    }
    count_checkpoints(entries, entry_count);
  }
  qualification.value.destroy_005cfcd2();
  return loaded;
}

// Main 00538440 reads the selected model again before opening its series
// record.
std::uint32_t __cdecl load_track_record_00538440() {
  if (selected_server_model_0055ab00() == -1)
    return 0;
  const auto *model =
      server_model_interface_00562f70(selected_server_model_0055ab00());
  std::uint32_t series;
  std::memcpy(&series, model + 0x596, sizeof series);
  auto *const section = track_profile_address(0xbdbd74);
  auto &lap_time = *track_profile_address<float>(0xbdc4cc);
  auto &holder = *track_profile_address<char[32]>(0xbdddbc);
  format_006c4f81(section, "%s", record_series[series]);
  static_cast<volatile float &>(lap_time) = -1.0f;
  holder[0] = '\0';

  auto &texts = track_profile_texts();
  auto &profiles = track_profiles();
  std::memset(texts, 0, sizeof texts);
  for (unsigned i = 0; i != 2; ++i)
    register_track_string(profiles[i], texts[i], section, record_keys[i]);
  if (!load_track_strings(2))
    return 0;
  scan_006c4ac9(texts[0], "%f", &lap_time);
  if (texts[1][0]) {
    copy_n_006c4b00(holder, texts[1], sizeof holder);
    holder[sizeof holder - 1] = '\0';
  }
  return 1;
}

namespace {
constexpr std::int32_t rule_file_id = 0x28;
constexpr char inner_loop_section[] = "AppRuleInnerLoop";

template <class T, unsigned Address> T &main_rule_cell() {
  static_assert(Address >= 0x761000 &&
                Address - 0x761000 + sizeof(T) <=
                    sizeof(main_zero_state_00761000));
  return *reinterpret_cast<T *>(main_zero_state_00761000 + (Address - 0x761000));
}

#pragma pack(push, 1)
template <class T> struct MainRuleWord {
  volatile T value;
};

template <class T> struct alignas(4) MainRuleProfile {
  SeriesProfileValue value;
  void *volatile destination;
  volatile T default_value, current_value;

  void install_table(const void *table) {
    reinterpret_cast<ProfileStartupWords &>(value).table = table;
  }
};

struct MainPitRuleGate {
  MainRuleWord<std::uint32_t> points[12];
  volatile std::uint8_t enabled;
};
#pragma pack(pop)

static_assert(sizeof(MainRuleWord<std::uint32_t>) == 4 &&
              alignof(MainRuleWord<std::uint32_t>) == 1);

static_assert(sizeof(MainRuleProfile<std::uint8_t>) == 0x28);
static_assert(sizeof(MainRuleProfile<std::int32_t>) == 0x30);
static_assert(sizeof(MainRuleProfile<std::uint32_t>) == 0x30);
static_assert(offsetof(MainRuleProfile<std::uint32_t>, destination) == 0x22 &&
              offsetof(MainRuleProfile<std::uint32_t>, default_value) == 0x26 &&
              offsetof(MainRuleProfile<std::uint32_t>, current_value) == 0x2a);
static_assert(sizeof(MainPitRuleGate) == 0x31 &&
              offsetof(MainPitRuleGate, enabled) == 0x30);

auto &inner_loop_profiles() {
  using Profiles = BoundedStringProfile<128>[2];
  static_assert(sizeof(Profiles) == 2 * 0x126);
  return main_rule_cell<Profiles, 0x86f240>();
}

void __cdecl destroy_inner_loop_profiles_00421930() {
  auto &profiles = inner_loop_profiles();
  profiles[1].value.destroy_005cfcd2();
  profiles[0].value.destroy_005cfcd2();
}

// 004216B0 registers the count for both loads and the text for the second
// load only. Like the other three loaders, it has no exception unwind frame.
void __fastcall load_inner_loop_004216b0(std::uint8_t *rule) {
  auto &guard = main_rule_cell<volatile std::uint8_t, 0x86f680>();
  const auto flags = guard;
  auto &profiles = inner_loop_profiles();
  if (!(flags & 1)) {
    guard = flags | 1;
    for (auto &profile : profiles) {
      auto &fields = reinterpret_cast<ProfileStartupWords &>(profile.value);
      fields.table = network::discovery_target_profile_table_006ed758;
      clear_profile_startup_fields(fields);
    }
    register_exit_006c4f40(destroy_inner_loop_profiles_00421930);
  }

  __stosd(reinterpret_cast<unsigned long *>(rule + 0xf7), 0, 8);
  auto &count = *reinterpret_cast<MainRuleWord<std::int32_t> *>(rule + 0x117);
  count.value = 0;
  MainRuleProfile<std::int32_t> number;
  construct_profile_005cfd02(&number.value, nullptr, rule_file_id,
                            inner_loop_section, "num_areas",
                            &main_rule_cell<char, 0x871a29>(), 2, 2);
  const auto initial = count.value;
  number.destination = &count;
  number.default_value = initial;
  number.current_value = initial;
  number.install_table(integer_profile_table_006ec710);
  load_profile_005cfd26(rule_file_id, "track.ini");
  if (count.value > 2)
    count.value = 2;
  const auto registered = count.value;

  auto &keys = main_rule_cell<char[2][24], 0x86f648>();
  auto &texts = main_rule_cell<char[2][128], 0x871758>();
  for (std::int32_t i = 0; i < registered; ++i) {
    // 006D7EE7 converts the clamped loop index (0 or 1) in radix 10.
    std::memcpy(keys[i], "area_", sizeof("area_") - 1);
    keys[i][5] = static_cast<char>('0' + i);
    keys[i][6] = '\0';
    auto &profile = profiles[i];
    profile.value.initialize_005cfcc6(rule_file_id, inner_loop_section, keys[i],
                                     "dlongmin dlongmax dlatmin dlatmax", 2, 2);
    static_cast<volatile BoundedStringProfile<128> &>(profile).destination =
        texts[i];
    copy_n_006c4b00(profile.default_value, texts[i], sizeof texts[i]);
    copy_n_006c4b00(profile.current_value, profile.default_value,
                    sizeof texts[i]);
  }
  load_profile_005cfd26(rule_file_id, "track.ini");
  for (std::int32_t i = 0; i < registered; ++i)
    profiles[i].value.uninitialize_005cfcc0();

  // 004218AD decrements before the signed test. Keep the 32-bit offset
  // arithmetic, including the wrap if the loaded count was INT_MIN.
  for (auto i = static_cast<std::uint32_t>(registered) - 1u;
       (i & 0x80000000u) == 0; --i) {
    const auto *text = reinterpret_cast<const char *>(
        reinterpret_cast<std::uintptr_t>(texts) + i * 0x80u);
    auto *area = reinterpret_cast<std::uint8_t *>(
        reinterpret_cast<std::uintptr_t>(rule) + 0xf7u + i * 0x10u);
    if (scan_006c4ac9(text, "%f %f %f %f", area, area + 4, area + 8,
                      area + 12) != 4) {
      count.value = 0;
      break;
    }
  }
  number.value.destroy_005cfcd2();
}

void __fastcall load_gilligan_00421d30(std::uint8_t *rule) {
  auto &lane = *reinterpret_cast<MainRuleWord<std::int32_t> *>(rule + 0xf7);
  lane.value = -1;
  MainRuleProfile<std::int32_t> profile;
  construct_profile_005cfd02(&profile.value, nullptr, rule_file_id,
                            "AppRuleGilligan", "LaneIndex",
                            &main_rule_cell<char, 0x871a2a>(), 2, 2);
  profile.destination = &lane;
  const auto initial = lane.value;
  profile.default_value = initial;
  profile.current_value = initial;
  profile.install_table(integer_profile_table_006ec710);
  load_profile_005cfd26(rule_file_id, "track.ini");
  profile.value.destroy_005cfcd2();
}

enum class GateProfileWriteOrder : std::uint8_t { current, destination, saved };

struct GateProfileRow {
  std::uint16_t offset;
  std::uint8_t slot;
  GateProfileWriteOrder first;
  const char *key;
  char section[sizeof("AppRuleEnterPits")] = "AppRuleEnterPits";
};

bool missing_main_pit_gate_coordinate(
    const MainRuleWord<std::uint32_t> *coordinate) {
  constexpr float cutoff = -10000.0f; // Main 006ED6E4.
  std::uint16_t status;
  __asm {
    mov edx, coordinate
    fld dword ptr [edx]
    fcomp dword ptr [cutoff]
    fnstsw ax
    mov status, ax
  }
  // The native parity test rejects less-than, but not unordered.
  return (status & 0x0500) == 0x0100;
}

void __fastcall load_enter_pits_0041e070(std::uint8_t *rule) {
  auto &gates = *reinterpret_cast<MainPitRuleGate (*)[4]>(rule + 0x337);
  for (unsigned point = 0; point != 8; point += 2) {
    for (auto &gate : gates) {
      gate.enabled = 0;
      gate.points[point].value = 0xc61c4400u;
      gate.points[point + 1].value = 0xc61c4400u;
    }
  }

  // Construction order (0041E0CD..0041E529), with slots indexed from
  // ESP+0x10 after the saved registers. Descriptions occupy separate cells.
  using Order = GateProfileWriteOrder;
  constexpr static GateProfileRow rows[]{
      {0x337, 15, Order::current,     "pit0_access_point0_dlat"},
      {0x33b, 13, Order::destination, "pit0_access_point0_dlong"},
      {0x33f, 11, Order::saved,       "pit0_access_point1_dlat"},
      {0x343,  9, Order::current,     "pit0_access_point1_dlong"},
      {0x399,  7, Order::destination, "pit0_entrance_point0_dlat"},
      {0x39d,  5, Order::saved,       "pit0_entrance_point0_dlong"},
      {0x3a1,  3, Order::current,     "pit0_entrance_point1_dlat"},
      {0x3a5,  1, Order::destination, "pit0_entrance_point1_dlong"},
      {0x368,  0, Order::saved,       "pit1_access_point0_dlat"},
      {0x36c, 14, Order::current,     "pit1_access_point0_dlong"},
      {0x370,  6, Order::destination, "pit1_access_point1_dlat"},
      {0x374, 10, Order::saved,       "pit1_access_point1_dlong"},
      {0x3ca,  4, Order::current,     "pit1_entrance_point0_dlat"},
      {0x3ce, 12, Order::destination, "pit1_entrance_point0_dlong"},
      {0x3d2,  2, Order::saved,       "pit1_entrance_point1_dlat"},
      {0x3d6,  8, Order::destination, "pit1_entrance_point1_dlong"},
  };
  constexpr unsigned count = sizeof rows / sizeof *rows;
  MainRuleProfile<std::uint32_t> profiles[count];
  auto &descriptions = main_rule_cell<char[count], 0x871a19>();
  for (unsigned i = 0; i != count; ++i) {
    const auto &row = rows[i];
    auto &profile = profiles[row.slot];
    auto *destination =
        reinterpret_cast<MainRuleWord<std::uint32_t> *>(rule + row.offset);
    construct_profile_005cfd02(&profile.value, nullptr, rule_file_id, row.section,
                              row.key, &descriptions[i], 2, 2);
    const auto initial = destination->value; // DWORD, not an x87 load.
    if (row.first == Order::current)
      profile.current_value = initial;
    if (row.first == Order::saved)
      profile.default_value = initial;
    profile.destination = destination;
    if (row.first != Order::saved)
      profile.default_value = initial;
    if (row.first != Order::current)
      profile.current_value = initial;
    profile.install_table(nr::physics::float_profile_table_006ed6e8);
  }
  load_profile_005cfd26(rule_file_id, "track.ini");

  constexpr unsigned gate_order[]{0, 2, 1, 3};
  for (const auto index : gate_order) {
    auto &gate = gates[index];
    auto *points = gate.points;
    const auto enabled = !missing_main_pit_gate_coordinate(points + 1) &&
                         !missing_main_pit_gate_coordinate(points) &&
                         !missing_main_pit_gate_coordinate(points + 3) &&
                         !missing_main_pit_gate_coordinate(points + 2);
    gate.enabled = enabled;
    if (enabled)
      build_pit_rule_gate_0041de80(rule, nullptr,
                                  reinterpret_cast<float *>(points));
  }
  for (unsigned i = count; i != 0; --i)
    profiles[rows[i - 1].slot].value.destroy_005cfcd2();
}

void __fastcall load_cut_course_0041c960(std::uint8_t *rule) {
  auto &qualify_only = rule[0x1e7];
  auto &live_qualify = static_cast<volatile std::uint8_t &>(qualify_only);
  live_qualify = 0;
  MainRuleProfile<std::uint8_t> profile;
  construct_profile_005cfd02(&profile.value, nullptr, rule_file_id,
                            "AppRuleCutCourse", "qual_only",
                            &main_rule_cell<char, 0x871a18>(), 2, 2);
  const auto initial = live_qualify;
  profile.destination = &qualify_only;
  profile.default_value = initial;
  profile.current_value = initial;
  profile.install_table(graphics::bool_profile_table_006ed680);
  load_profile_005cfd26(rule_file_id, "track.ini");
  profile.value.destroy_005cfcd2();
}
} // namespace

// Main 0041C120 calls four loaders, then tail-dispatches Cut Course.
void __cdecl load_track_rule_profiles_0041c120() {
  load_inner_loop_004216b0(&main_rule_cell<std::uint8_t, 0x86eac8>());
  load_gilligan_00421d30(&main_rule_cell<std::uint8_t, 0x871858>());
  load_enter_pits_0041e070(&main_rule_cell<std::uint8_t, 0x870100>());
  load_enter_pits_0041e070(&main_rule_cell<std::uint8_t, 0x870bc8>());
  load_cut_course_0041c960(&main_rule_cell<std::uint8_t, 0x86d188>());
}

// 005952B0. Catalog rows are 0x120 bytes; stop after the 128th accepted
// directory.
void __cdecl prepare_game_foreground_005952b0() {
  static constexpr unsigned rowBytes = 0x120, capacity = 128;
  std::memset(configuration_track_rows_00d8c450, 0, rowBytes * capacity);
  auto &count = server_packet_field<volatile std::uint32_t>(
      configuration_track_count_00d95460, 0);
  count = 0;
  char name[1024];
  if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) &&
      file_change_directory_005cfd14("tracks") &&
      file_find_first_directory_005cfd3e(name, "*")) {
    do {
      if (name[0] == '.' ||
          !file_change_directory_005cfd14(file_home_directory_005cfd1a()) ||
          !file_change_directory_005cfd14("tracks") ||
          !file_change_directory_005cfd14(name) ||
          !file_exists_005cfd74("track.ini") || !read_track_profile_00537390())
        continue;

      const auto selectRow = [&count] {
        return configuration_track_rows_00d8c450 + rowBytes * count;
      };
      copy_n_006c4b00(reinterpret_cast<char *>(selectRow()), name, 31);
      constexpr unsigned textSource[]{0xbdba58, 0xbddd40, 0xbde268, 0xbdbd30};
      constexpr unsigned textDest[]{0x20, 0x40, 0x80, 0xc0};
      for (unsigned i = 0; i < 4; ++i)
        copy_n_006c4b00(
            reinterpret_cast<char *>(selectRow() + textDest[i]),
            reinterpret_cast<const char *>(track_profile_scan_data_00bdba58 +
                                           (textSource[i] - 0xbdba58)),
            i == 0 ? 31 : 63);
      constexpr unsigned fieldSource[]{
          0xbddf2c, 0xbdbd00, 0xbde254, 0xbdbcfc,
          0xbddd90, 0xbde2ac, 0xbde258, 0xbde25c,
      };
      const auto index = count;
      auto *const row = configuration_track_rows_00d8c450 + rowBytes * index;
      for (unsigned i = 0; i < 8; ++i)
        server_packet_field<std::uint32_t>(row, 0x100 + 4 * i) =
            server_packet_field<std::uint32_t>(track_profile_scan_data_00bdba58,
                                               fieldSource[i] - 0xbdba58);
      count = index + 1;
      if (index + 1 == capacity)
        break;
    } while (file_find_next_directory_005cfd38(name));
    file_find_done_005cfd32();
  }
  *configuration_track_ready_00d95464 = 1;
}

// NR2003.exe 0055A680, 6 bytes.
std::uint8_t *__cdecl background_configuration_0055a680() {
  return background_track_configuration_00c0692a;
}

// NR2003.exe 005954C0, 6 bytes.
std::int32_t __cdecl configuration_track_count_005954c0() {
  return server_packet_field<std::int32_t>(configuration_track_count_00d95460,
                                           0);
}

// NR2003.exe 005954D0, 68 bytes.
std::uint32_t __cdecl configuration_track_index_005954d0(void *name) {
  auto count =
      server_packet_field<std::int32_t>(configuration_track_count_00d95460, 0);
  if (count > 0) {
    std::uint32_t index = 0;
    auto *row = configuration_track_rows_00d8c450;
    do {
      if (network::compare_packet_text_006d8090(
              row, static_cast<const char *>(name), 0x20) == 0)
        return index;
      count = server_packet_field<std::int32_t>(
          configuration_track_count_00d95460, 0);
      ++index;
      row += 0x120;
    } while (static_cast<std::int32_t>(index) < count);
  }
  return 0xFFFFFFFFu;
}

// NR2003.exe 00595520, 34 bytes.
std::uint8_t *__cdecl configuration_track_name_00595520(std::int32_t index) {
  if (index >= 0 && index < server_packet_field<std::int32_t>(
                                configuration_track_count_00d95460, 0))
    return reinterpret_cast<std::uint8_t *>(
        reinterpret_cast<std::uintptr_t>(configuration_track_rows_00d8c450) +
        static_cast<std::uint32_t>(index) * 0x120u);
  return configuration_track_fallback_00d95465;
}

// NR2003.exe 00595830, 25 bytes.
std::int32_t __thiscall TrackTargetMap::find_00595830(std::uint32_t value) {
  auto *map = reinterpret_cast<std::uint8_t *>(this);
  for (std::int32_t index = 0; index < 0x80; ++index)
    if (server_packet_field<std::uint32_t>(
            map, static_cast<std::uint32_t>(index) * 4u) == value)
      return index;
  return -1;
}
} // namespace nr2003::core

#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::int32_t __cdecl compare_strings_006c6040(const char *, const char *);
int scan_named_track_section(const char *, void *, void *, char *);
} // namespace nr2003::server
#else
#include "series_selection.h"
#endif

namespace {
using namespace nr2003;
using nr::physics::TrackModelNameProfile;

constexpr std::int32_t track_file_id = 0x28;
constexpr std::int32_t profile_capacity = 64;
constexpr char spcc_section[] = "SPCC";
constexpr char track_ini_filename[] = "track.ini";

template <class T, unsigned MainAddress, unsigned ServerAddress>
T &named_section_state() {
#if defined(NR2003_SERVER_FOREGROUND)
  static_assert(ServerAddress >= 0x760000 &&
                ServerAddress - 0x760000 + sizeof(T) <=
                    sizeof(server::server_zero_state_00760000));
  return *reinterpret_cast<T *>(server::server_zero_state_00760000 +
                                (ServerAddress - 0x760000));
#else
  static_assert(MainAddress >= 0x761000 &&
                MainAddress - 0x761000 + sizeof(T) <=
                    sizeof(core::main_zero_state_00761000));
  return *reinterpret_cast<T *>(core::main_zero_state_00761000 +
                                (MainAddress - 0x761000));
#endif
}

std::int32_t select_checkpoint(const Checkpoint *entries, std::int32_t count,
                               std::int32_t lane) {
  if (count < 1)
    return -1;

  // Index the shared model records using the native 32-bit byte offset.
  const auto *const model =
      &named_section_state<std::uint8_t, 0xacca30, 0xacbaa0>();
  const auto record = reinterpret_cast<std::uintptr_t>(model) +
                      static_cast<std::uint32_t>(lane) * 0x2214u;
  std::uint32_t available;
  __asm {
        mov ecx, record
        mov eax, dword ptr [ecx + 4]
        mov available, eax
  }
  if (!available) return -1;

  const std::uint8_t *pose;
  __asm {
        mov ecx, record
        mov eax, dword ptr [ecx + 0x5ae]
        mov pose, eax
  }
  auto entry = reinterpret_cast<std::uintptr_t>(entries);
  for (std::int32_t index = 0; index < count;
       ++index, entry += sizeof(Checkpoint)) {
    unsigned short status;
    __asm {
            mov edx, entry
            mov ecx, pose
            fld dword ptr [edx]
            fcomp dword ptr [ecx + 0x3c]
            fnstsw ax
            mov status, ax
    }
    // C3 and C0 are both clear only when the checkpoint is strictly ahead.
    if ((status & 0x4100) == 0) return index;
  }
  return 0;
}

#pragma pack(push, 1)
struct NamedTrackSection {
  double start, end;
  std::int32_t name_id;
};
#pragma pack(pop)
static_assert(sizeof(NamedTrackSection) == 0x14 &&
              offsetof(NamedTrackSection, name_id) == 0x10);

auto &named_section_profiles() {
  return named_section_state<TrackModelNameProfile[profile_capacity], 0x898f80,
                             0x897ff0>();
}

void destroy_named_section_profile(core::SeriesProfileValue &value) {
#if defined(NR2003_SERVER_FOREGROUND)
  server_season_destroy_005cf7e2(&value, nullptr);
#else
  value.destroy_005cfcd2();
#endif
}

// 00450A90. The exit guard belongs to the image, not to the registration count.
void __cdecl destroy_named_section_profiles_00450a90() {
  auto &guard =
      named_section_state<volatile std::uint8_t, 0x898a04, 0x897a74>();
  const auto flags = guard;
  if (flags & 1)
    return;
  guard = flags | 1;
  auto &profiles = named_section_profiles();
  for (auto index = profile_capacity; index != 0;)
    destroy_named_section_profile(profiles[--index].value);
}

// 00450A40 -> 00450A50, 00450A80. Called from CRT initializer row 860.
void start_named_section_profiles() {
#if defined(NR2003_SERVER_FOREGROUND)
  const auto *table = server::track_ini_profile_methods_006eea4c();
#else
  const auto *table = nr::physics::track_model_profile_table_006efa4c;
#endif
  for (auto &profile : named_section_profiles()) {
    auto &fields = reinterpret_cast<core::ProfileStartupWords &>(profile.value);
    core::clear_profile_startup_fields(fields);
    fields.table = table;
  }
#if defined(NR2003_SERVER_FOREGROUND)
  server::register_exit_006c4a50(destroy_named_section_profiles_00450a90);
#else
  core::register_exit_006c4f40(destroy_named_section_profiles_00450a90);
#endif
}

// 00450AD0. The native token table assigns consecutive IDs from 284.
std::int32_t named_section_id_00450ad0(const char *name) {
  static constexpr const char *names[]{
      "ONTRACK",  "INPITS",  "FPITS",    "BPITS",    "MPITS",    "SPITS",
      "GILPITS",  "FSTR",    "FSTC",     "BSTR",     "BSTC",     "T1",
      "T2",       "T3",      "T4",       "T5",       "T6",       "T7",
      "T8",       "T9",      "T10",      "T11",      "T12",      "CHICANE",
      "CHUTEENT", "CHUTE",   "CHUTEEXT", "TRIENT",   "TRI",      "TRIEXIT",
      "MSTRT",    "NSTRT",   "LPOND",    "TTUNNEL",  "SHCH",     "NCHUTE",
      "SCHUTE",   "OLOOP",   "ILOOP",    "1A",       "2A",       "3A",
      "4A",       "6A",      "HAIRPIN",  "KINK",     "FINALSTR", "SHORTSTR",
      "LONGSTR",  "ESSESIN", "ESSES",    "ESSESOUT",
  };
  static_assert(sizeof names / sizeof *names == 52);
  std::int32_t id = 284;
  for (const auto *candidate : names) {
#if defined(NR2003_SERVER_FOREGROUND)
    if (!server::compare_strings_006c6040(candidate, name))
      return id;
#else
    if (!core::compare_strings_006c6530(candidate, name))
      return id;
#endif
    ++id;
  }
  return -2;
}

// 00450B30. Equal or unordered starts go after the midpoint.
void insert_named_section_00450b30(std::int32_t index, std::int32_t first,
                                   std::int32_t last) {
  auto &records = named_section_state<NamedTrackSection[profile_capacity],
                                      0x898a08, 0x897a78>();
  auto &sorted = named_section_state<NamedTrackSection *[profile_capacity],
                                     0x89e2c8, 0x89d338>();
  const auto *entry = &records[index];
  while (first <= last) {
    const auto middle = (first + last) / 2;
    const auto *other = sorted[middle];
    unsigned short status;
    __asm {
            mov ecx, entry
            mov edx, other
            fld qword ptr [ecx]
            fcomp qword ptr [edx]
            fnstsw ax
            mov status, ax
    }
    if ((status & 0x0500) == 0x0100) last = middle - 1;
    else first = middle + 1;
  }
  if (first < index)
    core::crt_move_006c5390(sorted + first + 1, sorted + first,
                            (index - first) * sizeof(*sorted));
  sorted[first] = &records[index];
}

void make_named_section_key(char (&key)[8], std::int32_t index) {
  std::memcpy(key, "name_", sizeof("name_"));
  auto *digits = key + 5;
  if (index >= 10)
    *digits++ = static_cast<char>('0' + index / 10);
  *digits++ = static_cast<char>('0' + index % 10);
  *digits = '\0';
}

void reload_named_section_ini() {
#if defined(NR2003_SERVER_FOREGROUND)
  ::ProfileManager::Load(track_file_id, track_ini_filename);
#else
  core::load_profile_005cfd26(track_file_id, track_ini_filename);
#endif
}

// 00450BB0. Keep the count profile registered across both reads.
void __cdecl load_named_track_sections_00450bb0() {
  auto &count = named_section_state<std::uint32_t, 0x89b970, 0x89a9e0>();
  auto &live_count = static_cast<volatile std::uint32_t &>(count);
  auto &descriptions = named_section_state<char[2], 0x89e3f8, 0x89d468>();
  core::SeriesIntegerProfile number;
#if defined(NR2003_SERVER_FOREGROUND)
  server_construct_profile_005cf812(&number.value, nullptr, track_file_id,
                                    spcc_section, "num_named_sections",
                                    descriptions, 2, 2);
  const auto *count_table = server::startup_integer_methods();
#else
  core::construct_profile_005cfd02(&number.value, nullptr, track_file_id,
                                   spcc_section, "num_named_sections",
                                   descriptions, 2, 2);
  const auto *count_table = core::integer_profile_table_006ec710;
#endif
  number.destination = &count;
  const auto initial_count = live_count;
  number.default_value = initial_count;
  number.current_value = initial_count;
  reinterpret_cast<core::ProfileStartupWords &>(number.value).table =
      count_table;

  reload_named_section_ini();
  auto rows = static_cast<std::int32_t>(live_count);
  if (rows < 0 || rows >= profile_capacity) {
    live_count = 0;
    destroy_named_section_profile(number.value);
    return;
  }

  auto &keys =
      named_section_state<char[profile_capacity][8], 0x89bac0, 0x89ab30>();
  auto &texts =
      named_section_state<char[profile_capacity][64], 0x89c068, 0x89b0d8>();
  auto &profiles = named_section_profiles();
  for (std::int32_t index = 0; index < rows; ++index) {
    auto &profile = profiles[index];
    make_named_section_key(keys[index], index);
#if defined(NR2003_SERVER_FOREGROUND)
    server_season_initialize_005cf7d6(&profile.value, nullptr, track_file_id,
                                      spcc_section, keys[index],
                                      descriptions + 1, 2, 2);
#else
    profile.value.initialize_005cfcc6(track_file_id, spcc_section, keys[index],
                                      descriptions + 1, 2, 2);
#endif
    profile.destination = texts[index];
    core::copy_n_006c4b00(profile.default_value, texts[index],
                          sizeof texts[index]);
    core::copy_n_006c4b00(profile.current_value, profile.default_value,
                          sizeof texts[index]);
    rows = static_cast<std::int32_t>(live_count);
  }

  reload_named_section_ini();
  rows = static_cast<std::int32_t>(live_count);
  for (std::int32_t index = 0; index < rows; ++index) {
#if defined(NR2003_SERVER_FOREGROUND)
    server_season_uninitialize_005cf7d0(&profiles[index].value, nullptr);
#else
    profiles[index].value.uninitialize_005cfcc0();
#endif
    rows = static_cast<std::int32_t>(live_count);
  }

  auto &records = named_section_state<NamedTrackSection[profile_capacity],
                                      0x898a08, 0x897a78>();
  for (std::int32_t index = 0; index < rows; ++index) {
    auto &record = records[index];
    // Use the full profile width for a malformed token longer than the stock
    // scratch slot.
    char name[sizeof texts[index]];
#if defined(NR2003_SERVER_FOREGROUND)
    const auto assigned = server::scan_named_track_section(
        texts[index], &record.start, &record.end, name);
#else
    const auto assigned = core::scan_006c4ac9(texts[index], "%lf %lf %s",
                                              &record.start, &record.end, name);
#endif
    if (assigned != 3 ||
        (record.name_id = named_section_id_00450ad0(name)) == -2) {
      live_count = 0;
      destroy_named_section_profile(number.value);
      return;
    }
    rows = static_cast<std::int32_t>(live_count);
  }
  for (std::int32_t index = 0; index < rows; ++index) {
    insert_named_section_00450b30(index, 0, index - 1);
    rows = static_cast<std::int32_t>(live_count);
  }
  destroy_named_section_profile(number.value);
}

void __cdecl load_track_view_00451540() {
  load_named_track_sections_00450bb0();
}

std::uint32_t __cdecl check_track_view_004531b0() { return 1; }

} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
void __cdecl cpp_initializer_00450a40() { start_named_section_profiles(); }

// 0041C9C0 ignores ECX and pops one lane argument.
std::int32_t __fastcall select_checkpoint_0041c9c0(void *, void *,
                                                   std::int32_t lane) {
  return select_checkpoint(
      server_track_cell<0xbdaae8, Checkpoint[checkpoint_count]>(),
      server_track_cell<0xbdd318, const volatile std::int32_t>(), lane);
}
#else
namespace nr2003::core {
void __cdecl cpp_initializer_00450a40() { start_named_section_profiles(); }

// 0041C9C0 ignores ECX and pops one lane argument.
std::int32_t __fastcall select_checkpoint_0041c9c0(void *, void *,
                                                   std::int32_t lane) {
  return select_checkpoint(
      track_profile_address<Checkpoint>(0xbdba78),
      *track_profile_address<const volatile std::int32_t>(0xbde2a8), lane);
}
} // namespace nr2003::core

namespace nr::physics {
#endif

// 00450DD0. Keep the query on the x87 stack until the search ends.
std::int32_t __cdecl find_named_track_section_00450dd0(double position,
                                                       std::int32_t first,
                                                       std::int32_t last) {
  if (first > last)
    return -1;
  const auto *sorted =
      named_section_state<NamedTrackSection *[profile_capacity], 0x89e2c8,
                          0x89d338>();
  std::int32_t result = -1;
  __asm { fld qword ptr [position] }
  while (first <= last) {
    const auto sum =
        static_cast<std::uint32_t>(first) + static_cast<std::uint32_t>(last);
    const auto middle = static_cast<std::int32_t>(sum) >> 1;
    const auto *record = sorted[middle];
    unsigned short intervalBits, startBits;
    __asm {
            mov edx, record
            fld qword ptr [edx]
            fcomp qword ptr [edx + 8]
            fnstsw ax
            mov intervalBits, ax
            fcom qword ptr [edx]
            fnstsw ax
            mov startBits, ax
    }
    constexpr unsigned less = 0x0100, unordered = 0x0400, equal = 0x4000;
    const bool wrapped =
        (intervalBits & unordered) || !(intervalBits & (less | equal));
    const bool atOrAfterStart = !(startBits & less);
    if (wrapped && atOrAfterStart) {
      result = middle;
      break;
    }
    if (wrapped || atOrAfterStart) {
      unsigned short endBits;
      __asm {
                mov edx, record
                fcom qword ptr [edx + 8]
                fnstsw ax
                mov endBits, ax
      }
      if (!(endBits & unordered) && (endBits & (less | equal))) {
        result = middle;
        break;
      }
    }
    // Stock repeats the start comparison when it picks the next half.
    __asm {
            mov edx, record
            fcom qword ptr [edx]
            fnstsw ax
            mov startBits, ax
    }
    if ((startBits & (less | unordered)) == less) last = middle - 1;
    else first = middle + 1;
  }
  __asm { fstp st(0) }
  return result;
}

// 00450E40. Clear only the first output, even on a miss. Copy raw words on a
// hit.
std::int32_t __cdecl
query_named_track_section_00450e40(double position, void *start, void *end) {
  const auto count = named_section_state<std::uint32_t, 0x89b970, 0x89a9e0>();
  const auto index = find_named_track_section_00450dd0(
      position, 0, static_cast<std::int32_t>(count - 1));
  const std::uint32_t zero = 0;
  auto *const start_bytes = static_cast<unsigned char *>(start);
  std::memcpy(start_bytes, &zero, sizeof zero);
  std::memcpy(start_bytes + 4, &zero, sizeof zero);
  if (index < 0)
    return -2;

  const auto &sorted =
      named_section_state<NamedTrackSection *[profile_capacity], 0x89e2c8,
                          0x89d338>();
  const auto *const record = sorted[index];
  const auto *const bytes = reinterpret_cast<const unsigned char *>(record);
  const auto copy_word = [](unsigned char *output, const unsigned char *input) {
    std::uint32_t word;
    std::memcpy(&word, input, sizeof word);
    std::memcpy(output, &word, sizeof word);
  };
  auto *const end_bytes = static_cast<unsigned char *>(end);
  copy_word(start_bytes, bytes);
  copy_word(start_bytes + 4, bytes + 4);
  copy_word(end_bytes, bytes + 8);
  const auto name_id = record->name_id;
  copy_word(end_bytes + 4, bytes + 12);
  return name_id;
}

std::uint32_t __cdecl initialize_track_view_0043e9b0() {
  if (!check_track_view_004531b0())
    return 0;
  load_track_view_00451540();
  return 1;
}
}
