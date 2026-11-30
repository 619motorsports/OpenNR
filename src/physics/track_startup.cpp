#include "track_startup.h"
#include "core/crt_formatted_output.h"
#include "core/crt_startup.h"
#include "core/game_background.h"
#include "core/series_flag.h"
#include "core/series_selection.h"
#include "core/task_scheduler.h"
#include "graphics/main_model_render_preparation.h"
#include "graphics/renderer_texture_callers.h"
#include "menus/bff_input.h"
#include "network/comm_frame.h"
#include "pit_lane_query.h"
#include "track_frame.h"
#include "track_model_resources.h"
#include "track_sections.h"

#include <cstring>
#include <intrin.h>

#if !defined(NR2003_SERVER_FOREGROUND)
#include "core/embedded_car_interface.h"
#include "core/game_server_session_step.h"
#include "core/game_server_track_initialize.h"
#include "core/model_row_condition.h"
#include "core/season_profile_fields.h"
#include "core/task_thread.h"
#include "graphics/main_renderer.h"
#include "network/recording_ambient.h"
#include "network/session_chat.h"
#include "network/session_transition.h"
#include "track_initialization.h"
#include "track_material_profile.h"
#include "track_model_group_profile.h"
#endif
#if defined(NR2003_SERVER_FOREGROUND)
#include "core/server_material_state.h"
#include "core/task_thread.h"
#include "physics/track_material_profile.h"
#include <cstdio>
#endif

__declspec(dllimport) success __cdecl
fileReadAtMost(PapyFile *, unsigned long *, void *, unsigned long);
__declspec(dllimport) void __cdecl fileFlushCaches();

// Keep both captures separate from the public argument homes.
#pragma runtime_checks("", off)
#pragma optimize("", off)

namespace {
void checksum_track_file(const char *name, std::uint8_t (&buffer)[0x200],
                         volatile std::uint16_t &checksum) {
  PapyFile *file;
  if (libfileOpenRead(&file, name) == 0)
    return;
  unsigned long bytes;
  // Server 005F7120 and Main 005F7610 use identical CRC tables.
  while (fileReadAtMost(file, &bytes, buffer, sizeof(buffer)) != 0 &&
         bytes != 0)
    checksum = nr2003::network::crc16_005f7610(buffer, bytes, checksum);
  fileClose(file);
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern void *renderer_00f5d8e4;
extern volatile float tire_sound_state_0074ba6c[33];
std::int32_t camera_class_slots_0072133c[5]{1, 4, 4, 4, 4};
volatile std::uint8_t scene_day_mode_0074e440 = 1;
volatile std::int32_t scene_view_cache_0074f200[4]{-1, -1, -1, -1};
volatile std::uint32_t scene_replay_render_mode_0074e3bc = 8;

#pragma optimize("", on)
// Server [00573830, 0057383E). Return a full word after one byte read.
std::uint32_t __cdecl track_scene_is_night_00573830() {
  return scene_day_mode_0074e440 == 0;
}
#pragma optimize("", off)

std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
void __cdecl initialize_track_materials_005797e0();
void __cdecl load_track_graphics_profile_00573600();
void __cdecl populate_track_surface_samples_005100d0(const void *);
std::uint32_t __cdecl change_track_directory_00572270(const char *);
std::uint32_t __cdecl initialize_track_sections_00598330(const void *);
std::int32_t __cdecl load_replay_ambient_00592c60();
std::uint32_t __cdecl initialize_track_models_00525020();
std::uint32_t __cdecl initialize_track_camera_00567820();
std::uint32_t __cdecl initialize_track_view_0043e9b0();
std::uint32_t __cdecl load_track_scene_00572bf0(const char *, const void *);
std::uint32_t __cdecl prepare_track_path_textures_005bbce0(const void *);
std::uint32_t __cdecl load_track_scene_rows_00573010(const void *);
void __cdecl register_track_scene_sounds_005adbb0(void *);
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
void __cdecl release_track_camera_00567910();
void __cdecl release_track_models_00525380();
void __cdecl release_track_sections_00598070(std::int32_t);
void __cdecl release_track_paths_0050cb60();

const std::uint8_t *__cdecl background_configuration_0055a190();
void __cdecl configure_renderer_ec_005d2fb0(std::uint32_t, std::uint32_t);
void __cdecl load_track_bump_map_index_00586630();
void __cdecl assign_track_bump_map_00586b20(void *);
std::uint32_t __cdecl allocate_track_0050f290(const void *);
void __cdecl release_track_0050f2d0();
std::uint32_t __cdecl load_track_configuration_00538070(std::uint32_t,
                                                        std::uint32_t);
void __cdecl build_track_settings_name_004243d0(char *);
void __cdecl build_default_track_settings_name_00424430(char *);
std::uint32_t __cdecl initialize_track_chassis_0054ffa0();
void __cdecl release_track_chassis_00550190();
void __cdecl cpp_initializer_00581f00();
void __cdecl finish_track_render_state_005b53e0();

std::int32_t __cdecl compare_strings_006c6040(const char *, const char *);
bool __cdecl in_background_005f8380();
std::uint32_t __cdecl calculate_track_coordinates_00514c0a(
    float *, float *, float *, float *, float *, float *, float *, float *,
    float *, float *, float *, std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void *,
                                                void *);
void __cdecl initialize_session_track_models_0042ad40(void *, void *);
void __cdecl publish_track_views_00411eb0();
std::uint32_t __cdecl car_context_004233a0();
void __cdecl release_track_foreground_005736d0(void *, void *);
std::uint32_t __cdecl start_track_environment_00578070();

struct TrackSettings {
  std::uint32_t __thiscall load_005585b0(const char *);
};

struct TrackStartupBackground {
  void __thiscall publish_track_0053f5b0(void *);
};

namespace {
template <typename T> T *track_startup_cell(std::uint32_t address) {
  return reinterpret_cast<T *>(server_zero_state_00760000 +
                               (address - 0x00760000));
}

using TrackBumpMapCallback = void(__cdecl *)(void *);

// 005D4B80 publishes the callback that scene readers copy into 00F6D450.
void __cdecl
set_track_bump_map_callback_005d4b80(TrackBumpMapCallback callback) {
  *track_startup_cell<TrackBumpMapCallback volatile>(0x00f6d4d4) = callback;
}

// 0056BB40/50/D0 and 0056BCA0: the count is sampled again between candidates.
bool find_series_track_0056bca0(const char *name, std::int32_t *index) {
  const auto &count =
      *track_startup_cell<const volatile std::int32_t>(0x00c5ba90);
  for (std::int32_t candidate = 0; candidate < count; ++candidate) {
    const auto *const entry = track_startup_cell<const char>(
        candidate >= count ? 0x00c5bb66u : 0x00c5b3f4u + 108u * candidate);
    if (compare_strings_006c6040(name, entry) == 0) {
      *index = candidate;
      return true;
    }
  }
  return false;
}

std::uint32_t initialize_track_models_on_foreground_0042ad20() {
  std::uint32_t result;
  request_foreground_action_005f74b0(initialize_session_track_models_0042ad40,
                                     &result, nullptr);
  return result;
}

// 005737B0 ignores the two dispatcher words and jumps to 00411EB0.
void __cdecl publish_track_foreground_005737b0(void *, void *) {
  publish_track_views_00411eb0();
}

// 00619150 adds a space only if the detail begins with a digit.
void report_track_load_error(int message, const char *detail) {
  const char *const empty = track_startup_cell<const char>(0x00f719ac);
  const char *const prefix = detail && *detail >= '0' && *detail <= '9'
                                 ? " "
                                 : track_startup_cell<const char>(0x00f719ad);
  char text[64];
#pragma warning(suppress : 4996)
  std::sprintf(text, "@#%d%s%s", message, prefix, detail ? detail : empty);
  track_startup_cell<messageQueue>(0x00c0585c)
      ->write(2, text); // 0055C310 / RTS 005CF9C8.
}

std::uint32_t track_settings_mode_0055a280() {
  const auto *const configuration = background_configuration_0055a190();
  return (*reinterpret_cast<const volatile std::uint32_t *>(configuration +
                                                            0x4c) >>
          25) &
         1u;
}

void append_settings_text(char *output, const char *text, unsigned count) {
  while (*output)
    ++output;
  while (count && *text) {
    *output++ = *text++;
    --count;
  }
  *output = '\0';
}

char *track_settings_suffix(char *output, std::int32_t index) {
  *output = '\0';
  append_settings_text(output, series_category_name_0056bc00(index), 24);
  append_settings_text(output, track_settings_mode_0055a280() ? ".acd" : ".sim",
                       24);
  return output;
}

void start_settings_name(char *output) {
  core::copy_n_006c4b00(
      output, track_settings_mode_0055a280() ? "arcade" : "fast", 256);
  append_settings_text(output, ".", 256);
}
} // namespace

// Server 00424290 reads the current series and uses the live mode for its
// suffix.
char *__cdecl current_track_settings_suffix_00424290() {
  return track_settings_suffix(track_startup_cell<char>(0x00870b28), -1);
}

// Server 00424350 finds the first base category, rechecking the live series
// count.
char *__cdecl default_track_settings_suffix_00424350() {
  const auto &count =
      *track_startup_cell<const volatile std::int32_t>(0x00c5ba90);
  std::int32_t index = 0;
  for (; index < count; ++index) {
    if (index >= count ||
        !*track_startup_cell<const volatile std::uint32_t>(
            0x00c5b434 + static_cast<std::uint32_t>(index) * 108u))
      break;
  }
  return track_settings_suffix(track_startup_cell<char>(0x00870aac), index);
}

void __cdecl build_track_settings_name_004243d0(char *output) {
  start_settings_name(output);
  append_settings_text(output, current_track_settings_suffix_00424290(), 256);
}

void __cdecl build_default_track_settings_name_00424430(char *output) {
  start_settings_name(output);
  append_settings_text(output, default_track_settings_suffix_00424350(), 256);
}

const char *volatile &track_load_name_00c71244() {
  return *reinterpret_cast<const char *volatile *>(server_zero_state_00760000 +
                                                   (0x00c71244 - 0x00760000));
}

// Server 00572AE0. Reload the saved name only if "shared" fails.
eFailedLoadReturnFlags __cdecl track_failed_load_00572ae0(int reason) {
  if (reason == 0) {
    if (change_track_directory_00572270("shared") != 0)
      return static_cast<eFailedLoadReturnFlags>(2);
    if (const char *const name = track_load_name_00c71244())
      change_track_directory_00572270(name);
  }
  return static_cast<eFailedLoadReturnFlags>(0);
}

} // namespace nr2003::server
#endif

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
#if !defined(NR2003_SERVER_FOREGROUND)
SeriesProfileValue *__fastcall
construct_profile_005cfd02(SeriesProfileValue *, void *, std::int32_t,
                           const char *, const char *, const char *,
                           std::int32_t, std::int32_t);
extern std::uint8_t foreground_class_slots_0072233c[];
std::uint8_t *__cdecl background_configuration_0055a680();
extern volatile float tire_sound_defaults_0074ca08[32];
void __cdecl initialize_session_track_models_0042ad40(void *, void *);
void __cdecl publish_track_views_00411eb0();
std::uint32_t __cdecl start_track_environment_00578560();
void __cdecl build_track_settings_name_004243d0(char *);
void __cdecl build_default_track_settings_name_00424430(char *);
std::uint32_t __fastcall load_track_setup_00558aa0(std::uint8_t *, void *,
                                                   const char *);
std::int32_t __cdecl read_track_profile_00537390();
std::uint32_t __cdecl load_track_weather_00537680();
std::uint32_t __cdecl load_pit_profiles_00537d90();
std::uint32_t __cdecl load_starting_grid_005380c0(std::uint32_t);
std::uint32_t __cdecl load_track_checkpoints_005382a0(std::uint32_t);
std::uint32_t __cdecl load_track_record_00538440();
void __cdecl load_track_rule_profiles_0041c120();
void __cdecl cpp_initializer_005823f0();
void __cdecl reset_track_scene_client_005b58d0();
void __cdecl stop_session_recording_tools_00550680();
#endif
} // namespace nr2003::core

#if !defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::network {
volatile std::uint32_t preparation_state_0074ca04 = 0x3f800000;
}

namespace {
constexpr std::int32_t ambient_capacity = 60;
constexpr std::int32_t ambient_file = 0x28;
constexpr std::int32_t ambient_save = 2;
constexpr char ambient_section[] = "CrowdSound";
constexpr char ambient_filename[] = "track.ini";
using AmbientProfile = nr2003::core::BoundedStringProfile<64>;
using AmbientKeys = char[ambient_capacity][24];
using AmbientTexts = char[ambient_capacity][64];
using AmbientProfiles = AmbientProfile[ambient_capacity];
static_assert(0x00d88588 + sizeof(AmbientProfiles) == 0x00d8ac70);

template <class T> T &ambient_cell(std::uint32_t address) {
  return *reinterpret_cast<T *>(nr2003::core::main_zero_state_00761000 +
                                (address - 0x00761000));
}

auto &ambient_profiles() { return ambient_cell<AmbientProfiles>(0x00d88588); }
auto &ambient_count() {
  return ambient_cell<volatile std::int32_t>(0x00d8c308);
}

auto *ambient_voice_row(std::int32_t index) {
  return nr2003::network::ambient_voice_slots_00d8ac78 + 0x60 * index;
}

auto **ambient_holder(std::int32_t index) {
  return reinterpret_cast<void **>(ambient_voice_row(index) + 0x5c);
}

// 00593130 releases the holders in reverse order.
void __cdecl release_ambient_holders_00593130() {
  for (auto i = ambient_capacity; i != 0;)
    nr2003::network::release_session_object_holder_004ed160(
        ambient_holder(--i));
}

// 00593450 destroys the position profiles, not the voice holders.
void __cdecl destroy_ambient_profiles_00593450() {
  auto &profiles = ambient_profiles();
  for (auto i = ambient_capacity; i != 0;)
    profiles[--i].value.destroy_005cfcd2();
}

void write_ambient_position_key(char *key, unsigned index) {
  std::memcpy(key, "pos_", 4);
  auto *digit = key + 4;
  if (index >= 10)
    *digit++ = static_cast<char>('0' + index / 10);
  *digit++ = static_cast<char>('0' + index % 10);
  *digit = '\0';
}

// 005933D0 reads the live count again after converting the position.
void add_ambient_position_005933d0(const float (&position)[3]) {
  const auto index = ambient_count();
  if (index >= ambient_capacity)
    return;
  auto *row = ambient_voice_row(index);
  *reinterpret_cast<volatile std::uint32_t *>(row) = 0;
  nr2003::core::write_track_position_005f58d0(row + 4, position);
  const auto next = ambient_count();
  row = ambient_voice_row(next);
  auto *fields = reinterpret_cast<volatile std::uint32_t *>(row);
  fields[6] = 0;
  fields[5] = 0;
  fields[4] = 0;
  ambient_count() = next + 1;
}

// 00593180 loads the count before registering any position keys.
void read_ambient_profile_00593180() {
  using namespace nr2003::core;
  auto &profiles = ambient_profiles();
  auto &guard = ambient_cell<volatile std::uint8_t>(0x00d8c2fc);
  const auto prior = guard;
  if (!(prior & 1)) {
    guard = prior | 1;
    for (auto &profile : profiles)
      initialize_profile_fields(
          profile.value,
          const_cast<void **>(nr::physics::track_model_profile_table_006efa4c));
    register_exit_006c4f40(destroy_ambient_profiles_00593450);
  }

  SeriesIntegerProfile number;
  std::uint32_t requested;
  construct_profile_005cfd02(
      &number.value, nullptr, ambient_file, ambient_section, "num_sources",
      &ambient_cell<const char>(0x00d8c326), ambient_save, ambient_save);
  number.destination = &requested;
  // The original copies the count home before the first profile load.
  std::memcpy(&number.default_value, &requested, sizeof requested);
  std::memcpy(&number.current_value, &number.default_value, sizeof requested);
  number.value.table = integer_profile_table_006ec710;

  const auto count = [&] {
    return static_cast<std::int32_t>(
        static_cast<const volatile std::uint32_t &>(requested));
  };
  load_profile_005cfd26(ambient_file, ambient_filename);
  ambient_count() = 0;
  if (static_cast<std::uint32_t>(count()) < ambient_capacity) {
    auto &keys = ambient_cell<AmbientKeys>(0x00d870c0);
    auto &texts = ambient_cell<AmbientTexts>(0x00d87660);
    for (std::int32_t i = 0; i < count(); ++i) {
      auto &profile = profiles[i];
      write_ambient_position_key(keys[i], i);
      profile.value.initialize_005cfcc6(ambient_file, ambient_section, keys[i],
                                        &ambient_cell<const char>(0x00d8c327),
                                        ambient_save, ambient_save);
      profile.destination = texts[i];
      copy_n_006c4b00(profile.default_value, texts[i], sizeof texts[i]);
      copy_n_006c4b00(profile.current_value, profile.default_value,
                      sizeof texts[i]);
    }
    load_profile_005cfd26(ambient_file, ambient_filename);
    for (std::int32_t i = 0; i < count(); ++i)
      profiles[i].value.uninitialize_005cfcc0();
    for (std::int32_t i = 0; i < count(); ++i) {
      float position[3];
      if (scan_006c4ac9(texts[i], "%f %f %f", &position[0], &position[1],
                        &position[2]) == 3)
        add_ambient_position_005933d0(position);
    }
  }
  number.value.destroy_005cfcd2();
}
} // namespace

namespace nr2003::core {
// 005930F0/00593100 clear all 60 holders before registering their exit
// function.
void __cdecl cpp_initializer_005930f0() {
  for (std::int32_t index = 0; index != ambient_capacity; ++index)
    network::clear_session_object_holder_004ed0c0(ambient_holder(index));
  register_exit_006c4f40(release_ambient_holders_00593130);
}
} // namespace nr2003::core

namespace nr::physics {
// 00593150 resets the ambient playback state after the profile load.
std::uint32_t __cdecl initialize_track_environment_00593150() {
  read_ambient_profile_00593180();
  nr2003::network::ambient_voice_fade_00750988 = 1.0f;
  ambient_cell<volatile std::uint32_t>(0x00d8c30c) = 0;
  ambient_cell<volatile std::uint32_t>(0x00d8c318) = 0;
  ambient_cell<volatile std::uint8_t>(0x00d8c304) = 0;
  ambient_cell<volatile std::uint8_t>(0x00d8c325) = 0;
  return 1;
}

std::uint32_t __cdecl prepare_track_path_textures_005bc1d0(const void *);
std::uint32_t __cdecl load_track_scene_rows_00573500(const void *);
void __cdecl register_track_scene_sounds_005ae0a0(void *);
volatile std::uint8_t scene_day_mode_0074f3d8 = 1;
volatile std::int32_t scene_view_cache_00750198[4]{-1, -1, -1, -1};
volatile std::uint32_t scene_replay_render_mode_0074f354 = 8;

#pragma optimize("", on)
// Main [00573D20, 00573D2E). Return a full word after one byte read.
std::uint32_t __cdecl track_scene_is_night_00573d20() {
  return scene_day_mode_0074f3d8 == 0;
}
#pragma optimize("", off)
} // namespace nr::physics
#endif

namespace {
using namespace nr::physics;

#if !defined(NR2003_SERVER_FOREGROUND)
struct MainTrackStartup {
  static constexpr auto load_paths = load_track_paths_0050c8d0;
  static constexpr auto initialize_materials =
      initialize_track_materials_00579cd0;
  static constexpr auto load_graphics = load_track_graphics_profile_00573af0;
  static constexpr auto populate_samples =
      populate_track_surface_samples_005105c0;
  static constexpr auto failed_load = track_failed_load_00572fd0;
  static constexpr auto set_callback =
      nr2003::core::set_failed_load_callback_005cff24;
  static constexpr auto change_directory = change_track_directory_00572760;
  static constexpr auto initialize_sections =
      initialize_track_sections_00598820;
  static constexpr auto initialize_environment =
      initialize_track_environment_00593150;
  static constexpr auto initialize_models = initialize_track_models_00525510;
  static constexpr auto initialize_camera = initialize_track_camera_00567d10;
  static constexpr auto initialize_view = initialize_track_view_0043e9b0;
  static constexpr auto load_scene = load_track_scene_005730e0;
  static constexpr auto release_camera = release_track_camera_00567e00;
  static constexpr auto release_models = release_track_models_00525870;
  static constexpr auto release_sections = release_track_sections_00598560;
  static constexpr auto release_paths = release_track_paths_0050d050;
  static const char *volatile &name_slot() { return track_load_name_00c721d4; }
};
#else
struct ServerTrackStartup {
  static constexpr auto load_paths = nr2003::server::load_track_paths_0050c3e0;
  static constexpr auto initialize_materials =
      nr2003::server::initialize_track_materials_005797e0;
  static constexpr auto load_graphics =
      nr2003::server::load_track_graphics_profile_00573600;
  static constexpr auto populate_samples =
      nr2003::server::populate_track_surface_samples_005100d0;
  static constexpr auto failed_load =
      nr2003::server::track_failed_load_00572ae0;
  static constexpr auto change_directory =
      nr2003::server::change_track_directory_00572270;
  static constexpr auto initialize_sections =
      nr2003::server::initialize_track_sections_00598330;
  static constexpr auto initialize_environment =
      nr2003::server::load_replay_ambient_00592c60;
  static constexpr auto initialize_models =
      nr2003::server::initialize_track_models_00525020;
  static constexpr auto initialize_camera =
      nr2003::server::initialize_track_camera_00567820;
  static constexpr auto initialize_view =
      nr2003::server::initialize_track_view_0043e9b0;
  static constexpr auto load_scene = nr2003::server::load_track_scene_00572bf0;
  static constexpr auto release_camera =
      nr2003::server::release_track_camera_00567910;
  static constexpr auto release_models =
      nr2003::server::release_track_models_00525380;
  static constexpr auto release_sections =
      nr2003::server::release_track_sections_00598070;
  static constexpr auto release_paths =
      nr2003::server::release_track_paths_0050cb60;
  static constexpr auto name_slot = nr2003::server::track_load_name_00c71244;

  // Server 005CFA34 jumps to this RTS import.
  static void set_callback(eFailedLoadReturnFlags(__cdecl *callback)(int)) {
    ::fileSetFailedLoadCallback(callback);
  }
};
#endif

// Both 199-byte entries use the same branches and capture the request late.
template <typename Image>
__forceinline std::uint32_t start_track(const volatile std::uint32_t *home) {
  const char *const name = reinterpret_cast<const char *>(home[0]);
  if (Image::load_paths(name) == 0)
    return 0;
  Image::initialize_materials();
  Image::load_graphics();
  const void *const request = reinterpret_cast<const void *>(home[1]);
  Image::populate_samples(request);
  Image::name_slot() = name;
  Image::set_callback(Image::failed_load);
  if (Image::change_directory(name) == 0)
    goto release_paths;
  if (Image::initialize_sections(request) == 0)
    goto release_paths;
  if (Image::initialize_environment() == 0)
    goto release_sections;
  Image::initialize_models();
  initialize_track_objects_00453080();
  if (Image::initialize_camera() == 0)
    goto release_models;
  if (Image::initialize_view() == 0)
    goto release_camera;
  if (Image::load_scene(name, request) == 0)
    goto release_view;
  Image::set_callback(nullptr);
  return 1;

release_view:
  release_track_view_0043e9d0();
release_camera:
  Image::release_camera();
release_models:
  Image::release_models();
release_sections:
  Image::release_sections(0);
release_paths:
  Image::set_callback(nullptr);
  Image::release_paths();
  return 0;
}

#pragma optimize("", on)

// Main camera zero-data operands are Server's addresses plus 0xF90.
template <typename T> T &camera_cell(std::uint32_t server_address) {
#if defined(NR2003_SERVER_FOREGROUND)
  return *reinterpret_cast<T *>(nr2003::server::server_zero_state_00760000 +
                                (server_address - 0x760000));
#else
  return *reinterpret_cast<T *>(nr2003::core::main_zero_state_00761000 +
                                (server_address + 0xf90 - 0x761000));
#endif
}

// Main 0053FAA0 and Server 0053F5B0 publish the track data and its checksums.
void publish_track_metadata(void *output) {
  using nr2003::core::background_detail::background_field;
  using nr2003::network::crc16_005f7610;
  using Word = std::uint32_t;
  using Half = std::uint16_t;
  using Byte = std::uint8_t;
  const auto source = [](Word address) { return &camera_cell<Byte>(address); };
  auto *const row = output ? static_cast<Byte *>(output) : source(0x00bdfd88);
  const auto word = [row](Word offset)->volatile Word & {
    return background_field<Word>(row, offset);
  };
  const auto half = [row](Word offset)->volatile Half & {
    return background_field<Half>(row, offset);
  };
  const auto load = [source](Word address) {
    return background_field<Word>(source(address), 0);
  };

  half(0xd6) = camera_cell<const volatile Half>(0x00c70fc4);
  half(0xd4) = camera_cell<const volatile Half>(0x00c7115c);
  word(0) = load(0x00bdad70);
  word(4) = load(0x00bdce50);
#if defined(NR2003_SERVER_FOREGROUND)
  using namespace nr2003::server;
  word(8) = car_context_004233a0();
  const auto *grips =
      reinterpret_cast<const volatile Word *>(track_material_grips_0074eb98);
  constexpr auto wear = track_tire_wear_value_0050fb90;
  constexpr auto heat = track_tire_heat_value_0050fba0;
  constexpr auto loss = track_tire_wear_loss_value_0050fbb0;
  constexpr auto exponent = track_tire_wear_exponent_value_0050fbc0;
#else
  word(8) = nr2003::core::car_context_004233a0();
  const auto *grips =
      static_cast<const volatile Word *>(track_material_grips_0074fb30);
  constexpr auto wear = track_tire_wear_value_00510080;
  constexpr auto heat = nr2003::core::model_row_heat_00510090;
  constexpr auto loss = get_tire_wear_loss;
  constexpr auto exponent = get_tire_wear_exp;
#endif
  word(0xc) = load(0x00bdb540);
  word(0x10) = load(0x00bdad68);
  word(0x14) = load(0x00bdad74);
  background_field<float>(row, 0x68) = static_cast<float>(wear());
  background_field<float>(row, 0x6c) = static_cast<float>(heat());
  background_field<float>(row, 0x70) = static_cast<float>(loss());
  background_field<float>(row, 0x74) = static_cast<float>(exponent());
  for (Word i = 0; i != 20; ++i)
    word(0x18 + 4 * i) = grips[i];
  for (Word i = 0; i != 7; ++i)
    word(0x78 + 4 * i) = load(0x00bdcd94 + 4 * i);

  auto &pits = camera_cell<PitLaneMap>(0x00bdae08);
  std::int32_t lane = 0;
  for (; lane < static_cast<const volatile std::int32_t &>(pits.value_00);
       ++lane) {
    auto *const entry = reinterpret_cast<Byte *>(pits.segment_00536260(lane));
    const auto base = 0x94 + 0x1c * lane;
    word(base) = background_field<Word>(entry, 0x2b);
    word(base + 4) = background_field<Byte>(entry, 8) != 0;
    word(base + 8) = background_field<Byte>(entry, 9) != 0;
    for (Word i = 0; i != 4; ++i)
      word(base + 0xc + 4 * i) = background_field<Word>(entry, 0xb + 4 * i);
  }
  for (; lane < 2; ++lane) {
    const auto base = 0x94 + 0x1c * lane;
    word(base) = 0xbf800000;
    word(base + 4) = 0;
    word(base + 8) = 0;
    for (Word i = 0; i != 4; ++i)
      word(base + 0xc + 4 * i) = 0xbf800000;
  }

  constexpr Half seed = 0xffff;
  half(0xcc) = seed;
  for (std::int32_t entry = 0; entry < pits.total_entries_00536170(); ++entry) {
    const auto previous = half(0xcc);
    const auto *const position =
        reinterpret_cast<const Byte *>(pits.entry_00536280(entry));
    half(0xcc) = crc16_005f7610(position, 12, previous);
  }
  const auto first = crc16_005f7610(source(0x00bdcf98), 4, seed);
  half(0xce) = first;
  half(0xce) = crc16_005f7610(source(0x00bdcd48), 4, first);
  half(0xd0) = seed;
  auto *const timing_rows = source(0x00bdcfb0) + 8;
  for (Word i = 0; i != 64; ++i)
    half(0xd0) = crc16_005f7610(timing_rows + 12 * i, 12, half(0xd0));
  half(0xd2) = crc16_005f7610(source(0x00bdaae8), 20 * load(0x00bdd318), seed);
  half(0xd8) = camera_cell<const volatile Byte>(0x00bdfca4);
}

// Main 00548DB0 and Server 005488C0 reset damage events without freeing the
// pool.
void reset_track_damage_events(std::uint8_t *slots, std::uint8_t *counters) {
  std::memset(slots, 0, 32 * sizeof(std::uint32_t));
  auto *const words = reinterpret_cast<volatile std::uint32_t *>(counters);
  words[0] = 0;
  words[1] = 0;
  words[2] = 0;
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::uint32_t __cdecl start_track_environment_00578070() {
  reset_track_damage_events(track_startup_cell<std::uint8_t>(0x00bef9b0),
                            track_startup_cell<std::uint8_t>(0x00bf2a58));
  return 1; // 005792E0 returns 1.
}

void __thiscall TrackStartupBackground::publish_track_0053f5b0(void *output) {
  publish_track_metadata(output);
}
} // namespace nr2003::server
#else
namespace nr2003::core {
std::uint32_t __cdecl start_track_environment_00578560() {
  reset_track_damage_events(
      main_zero_state_00761000 + (0x00bf0940 - 0x00761000),
      main_zero_state_00761000 + (0x00bf39e8 - 0x00761000));
  return 1; // 005797D0 returns 1.
}
} // namespace nr2003::core
#endif

namespace {

// 005730E0 / 00572BF0 use the same state layout and call order.
namespace track_scene {
using namespace nr2003::core::background_detail;
using Word = std::uint32_t;

#if defined(NR2003_SERVER_FOREGROUND)
using namespace nr2003::server;
constexpr auto prepare_textures = prepare_track_path_textures_005bbce0;
constexpr auto load_rows = load_track_scene_rows_00573010;
constexpr auto register_sounds = register_track_scene_sounds_005adbb0;
auto &renderer = renderer_00f5d8e4;
auto &day_scene = scene_day_mode_0074e440;
auto &cache = scene_view_cache_0074f200;
auto &replay_render_mode = scene_replay_render_mode_0074e3bc;

void attach_sections(void *scene) {
  nr::physics::detail::attach_track_section_rows(
      scene, track_startup_cell<std::uint8_t>(0x00d946f0),
      track_startup_cell<std::uint8_t>(0x00d94598),
      track_startup_cell<std::uint8_t>(0x00d94528));
}

std::uint32_t load_model(const char *name, void *volatile *output) {
  return load_track_model_resource_005d39c0(name, output, 0, 0);
}
#else
constexpr auto prepare_textures = prepare_track_path_textures_005bc1d0;
constexpr auto load_rows = load_track_scene_rows_00573500;
constexpr auto register_sounds = register_track_scene_sounds_005ae0a0;
constexpr auto attach_sections = attach_track_sections_00599100;
auto &renderer = nr2003::menus::renderer_00f5e874;
auto &day_scene = scene_day_mode_0074f3d8;
auto &cache = scene_view_cache_00750198;
auto &replay_render_mode = scene_replay_render_mode_0074f354;

std::uint32_t load_model(const char *name, void *volatile *output) {
  return load_track_model_resource_005d3eb0(name, output, 0, 0);
}
#endif

auto &slot(Word address) { return camera_cell<void *volatile>(address); }

constexpr Word scene_owner = 0x00c711d0;
constexpr Word sky_owner = 0x00c711cc;
constexpr Word horizon_owner = 0x00c711c8;

constexpr Word row_count_address = 0x00c7119c;
constexpr Word row_capacity_address = 0x00c711a0;
constexpr Word row_growth_address = 0x00c711a4;
constexpr Word row_table_address = 0x00c711a8;

void reset_scene_owner() {
  auto *const scene = slot(scene_owner);
  using Reset = void(__thiscall *)(void *);
  foreground_method<Reset>(scene, 0x64)(scene);
}

// 00573A60 / 00573570 keep the original end of the row list.
bool bind_rows(void *scene) {
  const Word size = camera_cell<const volatile Word>(row_count_address) * 4;
  auto *const table =
      camera_cell<std::uint8_t *const volatile>(row_table_address);
  using Bind = Word(__thiscall *)(void *, void *, void *);
  for (Word offset = 0; offset != size; offset += 4) {
    auto *const row = background_field<std::uint8_t *>(table, offset);
    if (foreground_method<Bind>(scene, 0x14)(scene, row, row + 0x18) != 1)
      return false;
  }
  return true;
}

// Main 00572A10/00572A80 and Server 00572520/00572590.
__forceinline void update_foreground(void *output, void *mode) {
#if defined(NR2003_SERVER_FOREGROUND)
  nr2003::server::change_track_directory_00572270(
      reinterpret_cast<const char *>(
          nr2003::server::background_configuration_0055a190()));
  auto &day_flag = nr2003::server::scene_day_mode_0074e440;
#else
  nr::physics::change_track_directory_00572760(reinterpret_cast<const char *>(
      nr2003::core::background_configuration_0055a680()));
  auto &day_flag = nr::physics::scene_day_mode_0074f3d8;
#endif
  if (slot(scene_owner) && day_flag) {
    const auto mode_word = reinterpret_cast<std::uintptr_t>(mode);
    const Word texture_offset = mode_word == 2 || mode_word == 3 ? 0x14 : 0x10;
    const Word count = camera_cell<const volatile Word>(row_count_address);
    auto cursor = reinterpret_cast<std::uintptr_t>(slot(row_table_address));
    const auto end = cursor + count * 4u;
    using SetTexture = void(__thiscall *)(void *, void *);
    while (cursor != end) {
      const auto cell = cursor;
      cursor += 4u;
      auto *const row = *reinterpret_cast<std::uint8_t *const volatile *>(cell);
      if (!row)
        continue;
      auto *const receiver = background_field<std::uint8_t *>(row, 0x18);
      if (!receiver)
        continue;
      auto *const vtable = background_field<std::uint8_t *>(receiver, 0);
      auto *const texture = background_field<void *>(row, texture_offset);
      background_field<SetTexture>(vtable, 0x10)(receiver, texture);
    }
  }
  *static_cast<volatile Word *>(output) = 1;
}

void release_rows() {
  release_scene_objects(&camera_cell<std::uint8_t>(row_count_address),
                        ::_memFree);
}

// Main 00571DC0 / Server 005718D0; the first row load frees this initial array.
void initialize_row_table() {
  camera_cell<volatile Word>(row_count_address) = 0;
  camera_cell<volatile Word>(row_capacity_address) = 0x100;
  camera_cell<volatile Word>(row_growth_address) = 0x100;
  if (::_memAlloc(&camera_cell<void *>(row_table_address), 0x400) == 0)
    slot(row_table_address) = nullptr;
}

// Main 00571E10 / Server 00571920 free only the array at process exit.
void __cdecl finish_row_table() {
  if (auto *const table = slot(row_table_address)) {
    ::_memFree(table);
    slot(row_table_address) = nullptr;
    camera_cell<volatile Word>(row_count_address) = 0;
    camera_cell<volatile Word>(row_capacity_address) = 0;
  }
}

std::uintptr_t row_slot_address(void *table, Word index) {
  return reinterpret_cast<std::uintptr_t>(table) + index * 4u;
}

bool append_row(void *row) {
  auto &capacity = camera_cell<volatile Word>(row_capacity_address);
  auto &count = camera_cell<volatile Word>(row_count_address);
  auto &growth = camera_cell<const volatile Word>(row_growth_address);
  auto &table = slot(row_table_address);
  const auto old_capacity = capacity;
  const auto old_count = count;
  if (static_cast<std::int32_t>(old_count) >=
      static_cast<std::int32_t>(old_capacity)) {
    void *replacement = nullptr;
    const auto allocated =
        ::_memAlloc(&replacement, (old_capacity + growth) * 4u);
    auto live_count = count;
    if (allocated == 0) {
      // The insertion returns the current end on failure, leaving the row
      // unowned.
      auto *const live_table = table;
      (void)live_table;
      return false;
    }
    const auto live_growth = growth;
    capacity = live_growth + capacity;
    for (Word index = 0; static_cast<std::int32_t>(index) <
                         static_cast<std::int32_t>(live_count);
         ++index) {
      if (const auto destination = row_slot_address(replacement, index)) {
        auto *const source =
            reinterpret_cast<void *volatile *>(row_slot_address(table, index));
        *reinterpret_cast<void **>(destination) = *source;
      }
      live_count = count;
    }
    if (auto *const previous = table)
      ::_memFree(previous);
    table = replacement;
  }
  auto *const insertion_table = table;
  if (const auto destination = row_slot_address(insertion_table, count))
    *reinterpret_cast<void **>(destination) = row;
  const auto previous_count = count;
  auto *const end_table = table;
  const auto next_count = previous_count + 1u;
  count = next_count;
  return row_slot_address(end_table, previous_count) !=
         row_slot_address(end_table, next_count);
}

// Main 00573A00 / Server 00573510: insert c_ after the last backslash or colon.
void prefix_row_path(char *path, const char *source) {
  auto index = std::strlen(source);
  path[index + 2] = '\0';
  while (index != 0) {
    --index;
    const char byte = source[index];
    if (byte == '\\' || byte == ':') {
      path[index] = byte;
      path[index + 1] = 'c';
      path[index + 2] = '_';
      for (std::size_t prefix = 0; prefix != index; ++prefix)
        path[prefix] = source[prefix];
      return;
    }
    path[index + 2] = byte;
  }
  path[0] = 'c';
  path[1] = '_';
}

void copy_row_name(char *output, const char *name) {
  while ((*output++ = *name++) != '\0') {
  }
}

// Main 005D8C50 / Server 005D8760 publish the replacement before copying it.
bool replace_row_image_name(std::uint8_t *image, const char *name) {
  auto &image_name = background_field<void *>(image, 8);
  if (auto *const old_name = image_name) {
    ::_memFree(old_name);
    image_name = nullptr;
  }
  void *replacement = const_cast<char *>(name);
  const auto allocated = ::_memAlloc(
      &replacement, static_cast<unsigned long>(std::strlen(name) + 1));
  void *const new_name = allocated != 0 ? replacement : nullptr;
  image_name = new_name;
  if (!new_name)
    return false;
  copy_row_name(static_cast<char *>(new_name), name);
  return true;
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto bind_row_path = bind_texture_path_005d3890;
constexpr auto bind_row_image = bind_texture_image_005d34e0;
constexpr auto format_row_name = nr2003::server::format_006c4a91;
volatile Word row_name_number_0074e444 = 1;
auto &row_name_number = row_name_number_0074e444;
#else
constexpr auto bind_row_path = nr2003::menus::bind_texture_path_005d3d80;
constexpr auto bind_row_image = nr2003::menus::bind_texture_image_005d39d0;
constexpr auto format_row_name = nr2003::core::format_006c4f81;
volatile Word row_name_number_0074f3dc = 1;
auto &row_name_number = row_name_number_0074f3dc;
#endif

void release_row_texture(void *texture) {
  foreground_method<void(__thiscall *)(void *)>(texture, 4)(texture);
}

void build_row(std::uint8_t *image, Word &result) {
  if (!image || background_field<void *>(image, 8))
    return;
  auto *const record = background_field<std::uint8_t *>(image, 0x14);
  if (!record)
    return;
  const auto *const source = background_field<const char *>(record, 0x10);
  if (!source)
    return;

  char path[0x408];
  prefix_row_path(path, source);
  void *path_texture = nullptr;
  if (bind_row_path(path, &path_texture) != 1)
    return;

  const auto number = row_name_number;
  row_name_number = number + 1u;
  char name[0x10];
  format_row_name(name, "*WEA%d", static_cast<std::int32_t>(number));
  if (!replace_row_image_name(image, name)) {
    result = 0;
    release_row_texture(path_texture);
    return;
  }

  auto *const live_record = background_field<std::uint8_t *>(image, 0x14);
  auto *const graphics_image =
      background_field<std::uint8_t *>(live_record, 0xc);
  void *image_texture = nullptr;
  // Main 005D3E50 / Server 005D3960 retain the input, not the bound texture.
  auto &references = background_field<Word>(graphics_image, 4);
  references = references + 1u;
  if (bind_row_image(graphics_image, &image_texture, 1) == 0) {
    result = 0;
    return;
  }

  void *allocation;
  if (::_memAlloc(&allocation, 0x1c) == 0 || !allocation) {
    release_row_texture(image_texture);
    result = 0;
    return;
  }
  auto *const row = static_cast<std::uint8_t *>(allocation);
  copy_row_name(reinterpret_cast<char *>(row), name);
  background_field<void *>(row, 0x14) = path_texture;
  background_field<void *>(row, 0x10) = image_texture;
  background_field<Word>(row, 0x18) = 0;
  if (!append_row(row))
    result = 0;
}

// Main 00573500 / Server 00573010 share both packed list walks.
Word build_rows(const void *request) {
  Word result = 1;
  release_rows();
  auto *const raw = static_cast<std::uint8_t *>(const_cast<void *>(request));
  const auto group_count = background_field<const std::int32_t>(raw, 0x10);
  for (std::int32_t i = 0; i < group_count; ++i) {
    auto *const groups = background_field<std::uint8_t *>(raw, 0xc);
    auto *const group =
        background_field<std::uint8_t *>(groups, static_cast<Word>(i) * 4u);
    const auto single_count = background_field<std::int32_t>(group, 0x46);
    for (std::int32_t j = 0; j < single_count; ++j) {
      auto *const singles = background_field<std::uint8_t *>(group, 0x52);
      auto *const entry =
          background_field<std::uint8_t *>(singles, static_cast<Word>(j) * 4u);
      build_row(background_field<std::uint8_t *>(entry, 0x1d), result);
    }
    const auto bank_count = background_field<std::int32_t>(group, 0x4a);
    for (std::int32_t j = 0; j < bank_count; ++j) {
      auto *const banks = background_field<std::uint8_t *>(group, 0x56);
      auto *const bank =
          background_field<std::uint8_t *>(banks, static_cast<Word>(j) * 4u);
      Word stride = 0;
      for (std::int32_t k = 0; k < background_field<std::int32_t>(bank, 0x59);
           ++k, stride += 0x53a) {
        for (Word offset = 0; offset != 0x14; offset += 4) {
          if (auto *const records =
                  background_field<std::uint8_t *>(bank, 0x5d))
            build_row(
                background_field<std::uint8_t *>(records, stride + offset),
                result);
        }
      }
    }
  }
  return result;
}

using Lookup = Word(__thiscall *)(void *, const char *, void *volatile *);
bool lookup(Word owner, unsigned method, const char *name, Word output) {
  auto *const object = slot(owner);
  auto &result = slot(output);
  if (foreground_method<Lookup>(object, method)(object, name, &result))
    return true;
  result = nullptr;
  return false;
}

using Attach = Word(__thiscall *)(void *, void *);
void attach(unsigned method, Word child) {
  auto *const object = slot(scene_owner);
  auto *const child_object = slot(child);
  foreground_method<Attach>(object, method)(object, child_object);
}

bool is_night(const void *request) {
  return static_cast<const volatile std::uint8_t *>(request)[0x30] != 0;
}

void set_day_night(Word output, const void *request) {
  const float weight = is_night(request) ? 1.0f : 0.0f;
  auto *const part = slot(output);
  foreground_method<void(__thiscall *)(void *, float)>(part, 0)(part, weight);
}

using GetPart = Word(__thiscall *)(void *, Word, void *volatile *);
using SetTriple = void(__thiscall *)(void *, Word, Word, Word);
void prepare_sky() {
  auto *const sky = slot(sky_owner);
  void *volatile part = nullptr;
  if (foreground_method<GetPart>(sky, 0x1c)(sky, 0, &part) != 1)
    return;
  auto *const initial = part;
  foreground_method<SetTriple>(initial, 0)(initial, 0, 0, 0);
  if (camera_cell<const volatile std::uint8_t>(0x00c71218))
    return;
  auto *const scene = slot(scene_owner);
  auto *const table =
      background_field<std::uint8_t *>(static_cast<std::uint8_t *>(part), 0);
  using SkyHeight = long double(__thiscall *)(void *, Word, Word);
  const float height = static_cast<float>(
      foreground_method<SkyHeight>(scene, 0xe0)(scene, 0, 0));
  using SetHeight = void(__thiscall *)(void *, float);
  auto *const object = part;
  background_field<SetHeight>(table, 8)(object, height);
}

void prepare_horizon() {
  auto *const horizon = slot(horizon_owner);
  void *volatile part = nullptr;
  if (foreground_method<GetPart>(horizon, 0x1c)(horizon, 0, &part) != 1)
    return;
  auto *object = part;
  foreground_method<SetTriple>(object, 0)(object, 0, 0, 0);
  object = part;
  foreground_method<SetTriple>(object, 8)(object, 0, 0, 0);
}

// 00573AB0 / 005735C0 require an extra renderer object for day scenes.
bool attach_day_scene() {
  if (!day_scene)
    return true;
  auto *const device = static_cast<void *volatile &>(renderer);
  using Create = Word(__thiscall *)(void *, void *volatile *);
  if (foreground_method<Create>(device, 0xa0)(device, &slot(0x00c711d4)) != 1)
    return false;
  attach(0x2c, 0x00c711d4);
  return true;
}

template <class Image>
std::uint32_t load(const char *name, const void *request) {
  day_scene = !is_night(request);
  if (Image::change_directory(name) && prepare_textures(request) &&
      load_rows(request)) {
    Word mode = 0;
    if (camera_cell<const volatile std::int32_t>(0x00c05840) == 1)
      mode = replay_render_mode;
    auto *device = static_cast<void *volatile &>(renderer);
    foreground_method<void(__thiscall *)(void *, Word)>(device, 0x1a8)(device,
                                                                       mode);
    device = static_cast<void *volatile &>(renderer);
    using Create = Word(__thiscall *)(void *, void *volatile *, const void *);
    if (device && foreground_method<Create>(device, 0x11c)(
                      device, &slot(scene_owner), request)) {
      register_sounds(slot(scene_owner));
      bind_rows(slot(scene_owner));
      attach_sections(slot(scene_owner));

      lookup(scene_owner, 0x10, "Weekend", 0x00c711dc);
      lookup(scene_owner, 0x10, "caution_light", 0x00c711e4);
      lookup(scene_owner, 0x10, "Weather", 0x00c711ec);
      lookup(scene_owner, 0x10, "Population", 0x00c711f0);
      lookup(scene_owner, 0x10, "AnimObjs", 0x00c711f4);
      if (lookup(scene_owner, 0x10, "Day_Night", 0x00c711f8))
        set_day_night(0x00c711f8, request);
      if (Image::change_directory(name)) {
        slot(sky_owner) = nullptr;
        load_model("sky.3do", &slot(sky_owner));
        if (slot(sky_owner)) {
          prepare_sky();
          lookup(sky_owner, 0x24, "SkyWeather", 0x00c71204);
          lookup(sky_owner, 0x24, "RandomSky", 0x00c71200);
          lookup(sky_owner, 0x24, "SkySession", 0x00c71210);
          if (lookup(sky_owner, 0x24, "Day_Night", 0x00c71208))
            set_day_night(0x00c71208, request);
          attach(0x20, sky_owner);
        }
        if (load_model("horiz.3do", &slot(horizon_owner))) {
          prepare_horizon();
          lookup(horizon_owner, 0x24, "SkyWeather", 0x00c71214);
          attach(0x1c, horizon_owner);
          if (attach_day_scene()) {
            slot(0x00c5b2f0) = slot(scene_owner); // 00567C60 / 00567770.
            for (auto &index : cache)
              index = -1;
            return 1;
          }
          auto *const object = slot(horizon_owner);
          foreground_method<void(__thiscall *)(void *)>(object, 4)(object);
          slot(horizon_owner) = nullptr;
        }
        release_foreground_slot(slot(sky_owner));
      }
      auto *const object = slot(scene_owner);
      foreground_method<void(__thiscall *)(void *)>(object, 4)(object);
      slot(scene_owner) = nullptr;
    }
  }
  release_rows();
  return 0;
}
} // namespace track_scene

using namespace nr::physics::track_camera;
struct CameraPreset {
  CameraTriple first, second;
  float height;
  CameraTriple lens;
};
struct CameraGridEntry {
  CameraTriple first, second, lens;
};
static_assert(sizeof(CameraPreset) == 0x28 && sizeof(CameraGridEntry) == 0x24);

constexpr std::uint32_t camera_grid_bytes = 120 * sizeof(CameraGridEntry);
constexpr std::uint32_t camera_bank_bytes = 3 * sizeof(CameraMarkerBank);

void clamp_cockpit_camera_angle() {
  clamp_cockpit_angle(camera_cell<volatile float>(0x893f58),
                      camera_cell<const volatile float>(0xc563dc),
                      camera_cell<const volatile float>(0xc5b2ec));
}

// CRT row 2628 writes the default three-word block before track startup.
void initialize_camera_lens_default() {
  initialize_lens(camera_cell<volatile CameraTriple>(0xc5b30c));
}

// 004117B0 checks all three guards on each lookup.
CameraTriple &initialize_preset_lens(unsigned index) {
  static constexpr std::uint32_t lens_cells[]{0x762770, 0x76278c, 0x7627a4};
  auto &guard = camera_cell<volatile std::uint8_t>(0x762768);
  auto flags = guard;
  for (unsigned i = 0; i != 3; ++i) {
    const unsigned bit = 1u << i;
    if (flags & bit)
      continue;
    auto &lens = camera_cell<volatile CameraTriple>(lens_cells[i]);
    flags = static_cast<std::uint8_t>(flags | bit);
    lens.x = default_camera_lens.x;
    guard = flags;
    lens.y = default_camera_lens.y;
    lens.z = default_camera_lens.z;
  }
  return camera_cell<CameraTriple>(lens_cells[index]);
}

// 004116F0/1730/1770 select these words for preset IDs 4, 5 and 8.
void initialize_camera_presets() {
  static constexpr CameraTriple first[]{
      {0xc0c00000, 0, 0}, {0xc1100000, 0, 0}, {0x40a00000, 0, 0}};
  static constexpr CameraTriple second[]{
      {0, 0x3e3851ec, 0}, {0, 0x3e4c49ba, 0}, {0xc0490fdb, 0x3e75c28f, 0}};
  static constexpr float heights[]{2.25f, 4.0f, 2.25f};
  static constexpr std::uint32_t outputs[]{0xc5b200, 0xc575dc, 0xc5b1d8};
  for (unsigned i = 0; i != 3; ++i) {
    auto &output = camera_cell<CameraPreset>(outputs[i]);
    output.first = first[i];
    output.second = second[i];
    output.height = heights[i];
    output.lens = initialize_preset_lens(i);
  }
}

void sample_camera_position(float *xyz, float distance, float offset) {
  float scratch;
#if defined(NR2003_SERVER_FOREGROUND)
  CameraWord distance_word, offset_word;
  std::memcpy(&distance_word, &distance, sizeof(distance_word));
  std::memcpy(&offset_word, &offset, sizeof(offset_word));
  nr2003::server::calculate_track_coordinates_00514c0a(
      xyz, xyz + 1, xyz + 2, &scratch, &scratch, &scratch, &scratch, &scratch,
      &scratch, &scratch, &scratch, distance_word, offset_word, 0);
#else
  calculate_track_coordinates_005150fa(
      xyz, xyz + 1, xyz + 2, &scratch, &scratch, &scratch, &scratch, &scratch,
      &scratch, &scratch, &scratch, distance, offset, 0);
#endif
}

// 00567920 / 00567E10. Build defaults before any camera files are read.
void initialize_track_camera_defaults() {
  initialize_camera_presets();
  auto &grid = camera_cell<CameraGridEntry[120]>(0xc564c0);
  const auto &base = camera_cell<const volatile CameraTriple>(0xc5b300);
  const auto base_x = base.x;
  const auto base_z = base.z;
  const CameraTriple base_position{base_x, base.y, base_z};
  for (auto &entry : grid) {
    entry.first = base_position;
    entry.second = base_position;
    entry.lens = default_camera_lens;
  }
  auto &live_scale = camera_cell<CameraWord>(0xc5b228);
  auto &saved_scale = camera_cell<CameraWord>(0xc564b0);
  const auto &lens = camera_cell<const volatile CameraTriple>(0xc5b30c);
  const auto lens_x = lens.x;
  const auto lens_z = lens.z;
  live_scale = 0x42c80000;
  std::memcpy(&camera_cell<CameraGridEntry>(0xc5a0e0), grid, camera_grid_bytes);
  const auto lens_y = lens.y;
  saved_scale = live_scale;
  camera_cell<CameraTriple>(0xc5b22c) = {lens_x, lens_y, lens_z};
  camera_cell<CameraTriple>(0xc564b4) = {lens_x, lens_y, lens_z};

  auto &poses = camera_cell<CameraPose[2]>(0xc563e8);
  for (unsigned i = 0; i != 2; ++i)
    set_sample_pose(poses[i], i == 0 ? 100.0f : 120.0f, sample_camera_position);

  const auto &length = camera_cell<const volatile float>(0xbac988);
  auto &banks = camera_cell<CameraMarkerBank[3]>(0xc57610);
  initialize_markers(banks, length, base);
  std::memcpy(&camera_cell<CameraMarkerBank>(0xc53910), banks,
              camera_bank_bytes);
}

void append_camera_extension(char *output, const char *name) {
  while ((*output++ = *name++) != '\0') {
  }
  std::memcpy(output - 1, ".cam", 5);
}

// 00568120 / 00568610. A file or close failure stops the remaining class loads.
bool read_car_cameras() {
  using namespace nr2003::core;
#if defined(NR2003_SERVER_FOREGROUND)
  const auto &series = camera_cell<const volatile SeriesState>(0xc5b350);
  const auto *const class_counts = static_cast<const volatile std::int32_t *>(
      nr2003::server::camera_class_slots_0072133c);
#else
  const auto &series = static_cast<const volatile SeriesState &>(series_state);
  const auto *const class_counts =
      reinterpret_cast<const volatile std::int32_t *>(
          foreground_class_slots_0072233c);
#endif
  if (!fileChDir(fileGetHomeDir()) || !fileChDir("series"))
    return false;
  const auto selected = series.selected;
  const auto series_address = reinterpret_cast<std::uintptr_t>(&series);
  const auto record = [series_address](std::int32_t index) {
    return reinterpret_cast<const volatile SeriesRecord *>(
        series_address + offsetof(SeriesState, records) +
        static_cast<std::uint32_t>(index) * sizeof(SeriesRecord));
  };
  if (!fileChDir(selected < series.count
                     ? const_cast<const char *>(record(selected)->directory)
                     : const_cast<const char *>(&series.missing_directory)))
    return false;

  static constexpr const char *class_names[]{
      "pacecar",    nullptr,      nullptr,      nullptr,      "make_a",
      "make_a",     "make_a",     "make_a",     "make_a_gns", "make_a_gns",
      "make_a_gns", "make_a_gns", "make_a_cts", "make_a_cts", "make_a_cts",
      "make_a_cts", "make_a_pta", "make_a_pta", "make_a_pta", "make_a_pta"};
  auto *const grid = camera_cell<CameraGridEntry[120]>(0xc5a0e0);
  for (unsigned category = 0; category != 5; ++category) {
    const auto index = series.selected;
    if (index >= series.count ||
        (record(index)->allowed_classes & (1u << category)) == 0)
      continue;
    const auto count = class_counts[category];
    for (int i = 0; i < count; ++i) {
      char filename[32];
      append_camera_extension(filename, class_names[category * 4 + i]);
      ::PapyFile *file;
      if (!libfileOpenRead(&file, filename))
        return false;
      const auto loaded = piffReadChunk(grid + (category * 4 + i) * 6,
                                        0x4343414d, 0, 0xd8, file);
      const auto closed = fileClose(file);
      if (!loaded || !closed)
        return false;
    }
  }
  return true;
}

// 00568280 / 00568770. Version 0 has two banks and one pose; version 1 has
// three banks and two poses.
bool read_track_cameras() {
  if (!fileChDir(fileGetHomeDir()) || !fileChDir("tracks"))
    return false;
#if defined(NR2003_SERVER_FOREGROUND)
  const auto *const track = reinterpret_cast<const char *>(
      nr2003::server::background_configuration_0055a190());
#else
  const auto *const track = reinterpret_cast<const char *>(
      nr2003::core::background_configuration_0055a680());
#endif
  if (!fileChDir(track))
    return false;
  char scratch[0x58];
  append_camera_extension(scratch, track);
  PapyFile *file;
  if (!libfileOpenRead(&file, scratch))
    return false;

  unsigned long tag, version;
  long size;
  if (piffReadChunkHeader(&tag, &version, &size, file) && tag == 0x5443414d) {
    bool loaded = true;
    auto &banks = camera_cell<CameraMarkerBank[3]>(0xc53910);
    const unsigned bank_count = version ? 3 : 2;
    for (unsigned i = 0; i != bank_count; ++i) {
      auto &bank = banks[i];
      if (!_fileReadExact(file, &bank.count, sizeof(bank.count)) ||
          bank.count >= 64) {
        loaded = false;
        break;
      }
      if (version < 2) {
        int entry = 0;
        auto *const marker = scratch + 0x20;
        for (; entry < static_cast<const volatile std::int32_t &>(bank.count);
             ++entry) {
          constexpr auto old_marker_bytes = offsetof(CameraMarker, terminator);
          if (!_fileReadExact(file, marker, old_marker_bytes))
            break;
          std::memcpy(&bank.markers[entry], marker, old_marker_bytes);
          bank.markers[entry].terminator = 0;
        }
        loaded =
            entry == static_cast<const volatile std::int32_t &>(bank.count);
      } else {
        loaded = _fileReadExact(file, bank.markers,
                                static_cast<CameraWord>(bank.count) *
                                    sizeof(CameraMarker)) != 0;
      }
      if (!loaded)
        break;
    }
    auto &poses = camera_cell<CameraPose[2]>(0xc56468);
    auto &scale = camera_cell<CameraWord[4]>(0xc564b0);
    if (loaded &&
        _fileReadExact(file, poses, sizeof(CameraPose) * (version ? 2 : 1)) &&
        _fileReadExact(file, scale, sizeof(scale))) {
      if (!version) {
        const auto &lens = camera_cell<const volatile CameraTriple>(0xc5b30c);
        const auto y = lens.y;
        const auto z = lens.z;
        scale[2] = y;
        poses[1] = poses[0];
        scale[3] = z;
        scale[1] = lens.x;
        scale[0] = 0x42c80000;
      }
      return fileClose(file) != 0;
    }
  }
  fileClose(file);
  return false;
}

// 00568090 / 00568580 publishes the track file only if both loads succeed.
void __cdecl load_camera_foreground(void *status, void *) {
  auto &result = *static_cast<volatile CameraWord *>(status);
  if (read_car_cameras()) {
    std::memcpy(&camera_cell<CameraGridEntry>(0xc564c0),
                &camera_cell<CameraGridEntry>(0xc5a0e0), camera_grid_bytes);
    if (read_track_cameras()) {
      const auto scale = camera_cell<CameraWord>(0xc564b0);
      std::memcpy(&camera_cell<CameraMarkerBank>(0xc57610),
                  &camera_cell<CameraMarkerBank>(0xc53910), camera_bank_bytes);
      const auto y = camera_cell<CameraWord>(0xc564b8);
      std::memcpy(&camera_cell<CameraPose>(0xc563e8),
                  &camera_cell<CameraPose>(0xc56468), 2 * sizeof(CameraPose));
      const auto x = camera_cell<CameraWord>(0xc564b4);
      camera_cell<CameraWord>(0xc5b228) = scale;
      const auto z = camera_cell<CameraWord>(0xc564bc);
      camera_cell<CameraTriple>(0xc5b22c) = {x, y, z};
      result = 1;
      return;
    }
  }
  result = 0;
}

// 005678D0 / 00567DC0 only dispatches from the background thread.
CameraWord load_camera_files() {
  CameraWord result;
#if defined(NR2003_SERVER_FOREGROUND)
  if (nr2003::server::in_background_005f8380())
    nr2003::server::request_foreground_action_005f74b0(load_camera_foreground,
                                                       &result, nullptr);
#else
  if (nr2003::core::in_background_005f8870())
    nr2003::core::request_foreground_action_005f79a0(load_camera_foreground,
                                                     &result, nullptr);
#endif
  else
    load_camera_foreground(&result, nullptr);
  return static_cast<const volatile CameraWord &>(result);
}

CameraWord initialize_track_camera() {
  clamp_cockpit_camera_angle();
  initialize_track_camera_defaults();
  load_camera_files();
  camera_cell<volatile std::uint8_t>(0xc5b2fd) = 1;
  return 1;
}

} // namespace

#if !defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::core {
void __cdecl cpp_initializer_00567cd0() { initialize_camera_lens_default(); }

void __cdecl cpp_initializer_00571db0() {
  track_scene::initialize_row_table();
  register_exit_006c4f40(track_scene::finish_row_table);
}

void __cdecl phase_four_provider_00572a10(void *output, void *mode) {
  track_scene::update_foreground(output, mode);
}

// 00583200 resets the scene, then performs the full 00582400 pool reset.
void __cdecl stage_provider_00583200() {
  track_scene::reset_scene_owner();
  cpp_initializer_005823f0();
}
} // namespace nr2003::core

namespace nr::physics {

void __cdecl load_track_bump_map_index_00586b20();
void __cdecl assign_track_bump_map_00587010(void *);
// 00538560 stops at the first failed loader and always restores the caller's
// x87 state.
__declspec(noinline) std::uint32_t __cdecl
load_track_configuration_00538560(std::uint32_t, std::uint32_t) {
  namespace core = nr2003::core;
  TrackFpuState state;
  save_track_fpu_0056772e(&state, 1, 3);
  core::game_control_word_005676f0();
  const auto *const args =
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1;
  const bool loaded = core::read_track_profile_00537390() &&
                      core::load_track_weather_00537680() &&
                      core::load_pit_profiles_00537d90() &&
                      core::load_starting_grid_005380c0(args[0]) &&
                      core::load_track_checkpoints_005382a0(args[1]);
  if (loaded) {
    load_track_material_profile_0050fbd0("track.ini");
    core::load_track_record_00538440();
    core::load_track_rule_profiles_0041c120();
    core::game_control_word_005676f0();
  }
  restore_track_fpu_0056775d(&state);
  return loaded;
}

std::uint32_t __cdecl initialize_track_chassis_00550490();

void __thiscall ForegroundTrackBackground::publish_track_0053faa0(
    void *output) {
  publish_track_metadata(output);
}

namespace {
template <class T> volatile T &foreground_track_cell(std::uint32_t address) {
  return nr2003::core::background_detail::background_field<T>(
      nr2003::core::main_zero_state_00761000, address - 0x00761000);
}

// 00556DA0 copies the binary32 word without loading it into x87.
void set_track_tire_sound_scale_00556da0(std::uint32_t category) {
  const auto *const scales = reinterpret_cast<const volatile std::uint32_t *>(
      nr2003::core::tire_sound_defaults_0074ca08);
  nr2003::network::preparation_state_0074ca04 =
      category < 6 ? scales[category] : 0x3f800000u;
}

void __cdecl publish_track_foreground_00573ca0(void *, void *) {
  nr2003::core::publish_track_views_00411eb0();
}

void report_track_load_error(int message, const char *detail) {
  char text[64];
  nr2003::network::format_network_message_00619640(text, sizeof text, message,
                                                   detail);
  nr2003::network::client_local_queue_0055c800()->write(2, text);
}
} // namespace

// 00572FD0 tries "shared" only for reason zero.
eFailedLoadReturnFlags __cdecl track_failed_load_00572fd0(int reason) {
  if (reason == 0) {
    if (change_track_directory_00572760("shared") != 0)
      return static_cast<eFailedLoadReturnFlags>(2);
    if (const char *const name = MainTrackStartup::name_slot())
      change_track_directory_00572760(name);
  }
  return static_cast<eFailedLoadReturnFlags>(0);
}

// 00572CB0 receives the result pointer in the first physical argument word.
#pragma optimize("", off)
__declspec(noinline) void __cdecl load_track_foreground_00572cb0(void *,
                                                                 void *) {
  namespace core = nr2003::core;
  const auto *const home =
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1;
  const auto *const configuration = core::background_configuration_0055a680();
  const auto configuration_mode =
      static_cast<const volatile std::uint8_t *>(configuration)[0x4f];
  const char *const name = reinterpret_cast<const char *>(home[1]);
  const std::uint32_t load_mode = (~configuration_mode) & 1u;

  char archive_name[0x20];
  char *end = archive_name;
  const char *source = name;
  while ((*end = *source++) != '\0')
    ++end;
  std::memcpy(end, ".ptf", sizeof ".ptf");

  std::uint8_t buffer[0x200];
  char *const settings_name = reinterpret_cast<char *>(buffer);
  PersistentObject *volatile request;

  nr2003::menus::configure_renderer_ec_005d34a0(0, 0);
  load_track_bump_map_index_00586b20();
  if (change_track_directory_00572760(name) == 0)
    goto restore_directory;

  request = nullptr;
  MainTrackStartup::name_slot() = name;
  core::set_failed_load_callback_005cff24(track_failed_load_00572fd0);
  // 005D5070 installs the callback copied by the scene readers.
  using BumpMapCallback = void(__cdecl *)(void *);
  foreground_track_cell<BumpMapCallback>(0x00f6e464) =
      assign_track_bump_map_00587010;
  // An archive status other than one skips both release and callback removal.
  if (load_model_persistent_005d36d0(archive_name, &request) != 1)
    goto restore_directory;

  foreground_track_cell<std::uint16_t>(0x00c720ec) = 0xffff;
  if (change_track_directory_00572760(name) != 0)
    checksum_track_file(archive_name, buffer,
                        foreground_track_cell<std::uint16_t>(0x00c720ec));
  foreground_track_cell<std::uint16_t>(0x00c71f54) = 0xffff;
  checksum_track_file("track.ini", buffer,
                      foreground_track_cell<std::uint16_t>(0x00c71f54));

  if (allocate_track_0050f780(request) == 0)
    goto release_request;
  if (change_track_directory_00572760(name) == 0)
    goto release_track;
  if (load_track_configuration_00538560(load_mode, 0) == 0)
    goto release_track;

  {
    auto *const settings =
        core::main_zero_state_00761000 + (0x00c03350 - 0x00761000);
    core::build_track_settings_name_004243d0(settings_name);
    if (core::load_track_setup_00558aa0(settings, nullptr, settings_name) ==
        0) {
      core::build_default_track_settings_name_00424430(settings_name);
      if (core::load_track_setup_00558aa0(settings, nullptr, settings_name) ==
          0)
        goto release_track;
    }
  }

  static_cast<ForegroundTrackBackground *>(
      core::server_background_interface_00538b20())
      ->publish_track_0053faa0(nullptr);
  if (initialize_track_chassis_00550490() == 0)
    goto release_track;
  if (start_track_00573010(name, request) == 0)
    goto release_chassis;

  fileFlushCaches();
  core::stage_provider_00583200();
  core::reset_track_scene_client_005b58d0();
  // 0057DD50 is a single RET. Capture request before publishing EAX.
  {
    const auto converted = truncate_track_load_scalar(
        foreground_track_cell<const float>(0x00b8fa5c));
    PersistentObject *const loaded = request;
    foreground_track_cell<std::uint32_t>(0x00bdb9dc) = converted;
    PersistentObject::release(loaded);
  }
  {
    auto *const result = reinterpret_cast<volatile std::uint32_t *>(home[0]);
    request = nullptr;
    *result = 1;
  }
  core::set_failed_load_callback_005cff24(nullptr);
  return;

release_chassis:
  core::stop_session_recording_tools_00550680();
release_track:
  release_track_0050f7c0();
release_request:
  core::set_failed_load_callback_005cff24(nullptr);
  PersistentObject::release(request);
restore_directory:
  fileChDir(fileGetHomeDir());
  *reinterpret_cast<volatile std::uint32_t *>(home[0]) = 0;
}
#pragma optimize("", on)

// 00572B90 uses the original configuration word as the foreground result slot.
__declspec(noinline) std::uint32_t __cdecl
load_current_track_00572b90(const std::uint8_t *configuration) {
  namespace core = nr2003::core;
  const auto *const series =
      reinterpret_cast<const char *>(configuration + 0x20);
  std::int32_t index = -1;
  if (!core::find_series_directory_0056c190(series, &index) ||
      core::selected_series_0056c040() != index) {
    report_track_load_error(0x836, series);
    return 0;
  }

  auto *const home =
      static_cast<volatile std::uint32_t *>(_AddressOfReturnAddress()) + 1;
  *home = 1;
  core::request_foreground_action_005f79a0(
      load_track_foreground_00572cb0, const_cast<std::uint32_t *>(home),
      const_cast<std::uint8_t *>(configuration));
  if (!*home) {
    report_track_load_error(0x7d5, nullptr);
    return 0;
  }
  std::uint32_t models_loaded;
  core::request_foreground_action_005f79a0(
      core::initialize_session_track_models_0042ad40, &models_loaded, nullptr);
  if (!models_loaded) {
    report_track_load_error(0x83a, nullptr);
    core::request_foreground_action_005f79a0(
        core::release_foreground_track_session_00573bc0, nullptr, nullptr);
    return 0;
  }
  core::request_foreground_action_005f79a0(publish_track_foreground_00573ca0,
                                           nullptr, nullptr);

  const auto category = *reinterpret_cast<const volatile std::uint32_t *>(
      core::main_zero_state_00761000 + (0x00bdbd00 - 0x00761000));
  set_track_tire_sound_scale_00556da0(category);
  core::start_track_environment_00578560();
  return 1;
}

// 0055A7B0 publishes the loaded flag only after the track call succeeds.
std::uint32_t __cdecl
load_session_track_0055a7b0(const std::uint8_t *configuration) {
  if (!load_current_track_00572b90(configuration))
    return 0;
  auto *const state = nr2003::core::main_zero_state_00761000;
  static_cast<volatile std::uint8_t &>(state[0x00c081a2 - 0x00761000]) = 1;
  return 1;
}

std::uint32_t __cdecl initialize_track_camera_00567d10() {
  return initialize_track_camera();
}

// Main 00525870 binds the two-bank groups at 00761080.
void __cdecl release_track_models_00525870() {
  auto *const state = nr2003::core::main_zero_state_00761000;
  nr2003::core::background_detail::release_track_model_banks(
      state + 0x80, state + (0x00bd786c - 0x00761000));
}

// 00567E00 clears the camera flag, not the camera data.
void __cdecl release_track_camera_00567e00() {
  auto *const state = nr2003::core::main_zero_state_00761000;
  state[0x00c5c28d - 0x00761000] = 0;
}

std::uint32_t __cdecl load_track_scene_005730e0(const char *name,
                                                const void *request) {
  return track_scene::load<MainTrackStartup>(name, request);
}

std::uint32_t __cdecl load_track_scene_rows_00573500(const void *request) {
  return track_scene::build_rows(request);
}

#pragma optimize("", off)
std::uint32_t __cdecl start_track_00573010(const char *, const void *) {
  return start_track<MainTrackStartup>(
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1);
}

} // namespace nr::physics
#else
namespace nr2003::server {

void __cdecl cpp_initializer_005677e0() { initialize_camera_lens_default(); }

void __cdecl cpp_initializer_005718c0() {
  track_scene::initialize_row_table();
  register_exit_006c4a50(track_scene::finish_row_table);
}

void __cdecl phase_four_provider_00572520(void *output, void *mode) {
  track_scene::update_foreground(output, mode);
}

// 00582D10 resets the scene, then performs the full 00581F10 pool reset.
void __cdecl reset_track_render_pool_00582d10() {
  track_scene::reset_scene_owner();
  cpp_initializer_00581f00();
}

std::uint32_t __cdecl initialize_track_camera_00567820() {
  return initialize_track_camera();
}

// Server 00525380 binds the two-bank groups at 007600F0.
void __cdecl release_track_models_00525380() {
  core::background_detail::release_track_model_banks(
      server_zero_state_00760000 + 0xf0,
      server_zero_state_00760000 + (0x00bd68dc - 0x00760000));
}

// 00567910 clears the same flag in Server.
void __cdecl release_track_camera_00567910() {
  *track_startup_cell<std::uint8_t>(0x00c5b2fd) = 0;
}

std::uint32_t __cdecl load_track_scene_00572bf0(const char *name,
                                                const void *request) {
  return track_scene::load<ServerTrackStartup>(name, request);
}

std::uint32_t __cdecl load_track_scene_rows_00573010(const void *request) {
  return track_scene::build_rows(request);
}

#pragma optimize("", off)
std::uint32_t __cdecl start_track_00572b20(const char *, const void *) {
  return start_track<ServerTrackStartup>(
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1);
}

// Server 005727C0. The foreground dispatcher supplies the result word and the
// track name.
__declspec(noinline) void __cdecl load_track_foreground_005727c0(void *,
                                                                 void *) {
  const auto *const home =
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1;
  const auto *const configuration = background_configuration_0055a190();
  const auto configuration_mode =
      static_cast<const volatile std::uint8_t *>(configuration)[0x4f];
  const char *const name = reinterpret_cast<const char *>(home[1]);
  const std::uint32_t load_mode = (~configuration_mode) & 1u;

  char archive_name[0x20];
  char *end = archive_name;
  const char *source = name;
  while ((*end = *source++) != '\0')
    ++end;
  end[0] = '.';
  end[1] = 'p';
  end[2] = 't';
  end[3] = 'f';
  end[4] = '\0';

  std::uint8_t buffer[0x200];
  char *const settings_name = reinterpret_cast<char *>(buffer);
  PersistentObject *request;
  auto &request_slot = static_cast<PersistentObject *volatile &>(request);

  configure_renderer_ec_005d2fb0(0, 0);
  load_track_bump_map_index_00586630();
  if (change_track_directory_00572270(name) == 0)
    goto restore_directory;

  request_slot = nullptr;
  track_load_name_00c71244() = name;
  fileSetFailedLoadCallback(track_failed_load_00572ae0);
  set_track_bump_map_callback_005d4b80(assign_track_bump_map_00586b20);
  // This early failure does not clear the callback or release the request.
  if (load_track_archive_005d31e0(archive_name, &request) != 1)
    goto restore_directory;

  *track_startup_cell<volatile std::uint16_t>(0x00c7115c) = 0xffff;
  if (change_track_directory_00572270(name) != 0)
    checksum_track_file(
        archive_name, buffer,
        *track_startup_cell<volatile std::uint16_t>(0x00c7115c));
  *track_startup_cell<volatile std::uint16_t>(0x00c70fc4) = 0xffff;
  checksum_track_file("track.ini", buffer,
                      *track_startup_cell<volatile std::uint16_t>(0x00c70fc4));

  if (allocate_track_0050f290(request_slot) == 0)
    goto release_request;
  if (change_track_directory_00572270(name) == 0)
    goto release_track;
  if (load_track_configuration_00538070(load_mode, 0) == 0)
    goto release_track;

  build_track_settings_name_004243d0(settings_name);
  if (track_startup_cell<TrackSettings>(0x00c023c0)
          ->load_005585b0(settings_name) == 0) {
    build_default_track_settings_name_00424430(settings_name);
    if (track_startup_cell<TrackSettings>(0x00c023c0)
            ->load_005585b0(settings_name) == 0)
      goto release_track;
  }

  // 00538630 reads the Server background interface before the thiscall.
  (*track_startup_cell<TrackStartupBackground *volatile>(0x00bdfeb0))
      ->publish_track_0053f5b0(nullptr);
  if (initialize_track_chassis_0054ffa0() == 0)
    goto release_track;
  if (start_track_00572b20(name, request_slot) == 0)
    goto release_chassis;

  fileFlushCaches();
  reset_track_render_pool_00582d10();
  finish_track_render_state_005b53e0();
  // 0057D860 is a single RET. Server 006C4B28 takes the float in ST0.
  {
    const auto converted = truncate_track_load_scalar(
        *track_startup_cell<const volatile float>(0x00b8eacc));
    // 00572A59 captures the release argument before 00572A5D stores the
    // converted word.
    PersistentObject *const loaded = request_slot;
    *track_startup_cell<volatile std::uint32_t>(0x00bdaa4c) = converted;
    PersistentObject::release(loaded);
  }
  {
    auto *const result = reinterpret_cast<volatile std::uint32_t *>(home[0]);
    request_slot = nullptr;
    *result = 1;
  }
  fileSetFailedLoadCallback(nullptr);
  return;

release_chassis:
  release_track_chassis_00550190();
release_track:
  release_track_0050f2d0();
release_request:
  fileSetFailedLoadCallback(nullptr);
  PersistentObject::release(request_slot);
restore_directory:
  fileChDir(fileGetHomeDir());
  *reinterpret_cast<volatile std::uint32_t *>(home[0]) = 0;
}

// 005568B0 copies the raw default word, without loading it into x87.
void __cdecl set_track_tire_sound_scale_005568b0(std::uint32_t category) {
  auto *const words =
      reinterpret_cast<volatile std::uint32_t *>(tire_sound_state_0074ba6c);
  words[0] = category < 6 ? words[category + 1] : 0x3f800000u;
}

// 005726A0 reuses its public argument word for the foreground result.
__declspec(noinline) std::uint32_t __cdecl
load_current_track_005726a0(const std::uint8_t *) {
  auto *const home =
      static_cast<volatile std::uint32_t *>(_AddressOfReturnAddress()) + 1;
  const auto *const configuration = reinterpret_cast<const char *>(home[0]);
  const char *const series = configuration + 0x20;
  std::int32_t index = -1;
  if (!find_series_track_0056bca0(series, &index) ||
      *track_startup_cell<const volatile std::int32_t>(0x00c5b350) != index) {
    report_track_load_error(0x836, series);
    return 0;
  }

  home[0] = 1;
  request_foreground_action_005f74b0(load_track_foreground_005727c0,
                                     const_cast<std::uint32_t *>(home),
                                     const_cast<char *>(configuration));
  if (!home[0]) {
    report_track_load_error(0x7d5, nullptr);
    return 0;
  }
  if (!initialize_track_models_on_foreground_0042ad20()) {
    report_track_load_error(0x83a, nullptr);
    request_foreground_action_005f74b0(release_track_foreground_005736d0,
                                       nullptr, nullptr);
    return 0;
  }
  request_foreground_action_005f74b0(publish_track_foreground_005737b0, nullptr,
                                     nullptr);
  set_track_tire_sound_scale_005568b0(
      *track_startup_cell<const volatile std::uint32_t>(0x00bdad70));
  start_track_environment_00578070();
  return 1;
}

// 0055A2C0 publishes the loaded flag only after the track call succeeds.
std::uint32_t __cdecl
load_session_track_0055a2c0(const std::uint8_t *configuration) {
  if (!load_current_track_005726a0(configuration))
    return 0;
  *track_startup_cell<volatile std::uint8_t>(0x00c07212) = 1;
  return 1;
}

} // namespace nr2003::server
#endif

#pragma optimize("", on)
#pragma runtime_checks("", restore)
