#include "../platform/msvc_alias.h"
#include "core/game_main.h"
#include "core/profile_series.h"
#include "pit_lane_query.h"
#include "track_model_resources.h"
#include "track_startup.h"

#include "core/game_background.h"
#include "core/series_flag.h"
#include "core/random.h"
#include "graphics/renderer_texture_callers.h"

#include <cstddef>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "graphics/server_startup_image.h"
#include "runtime/rts_startup.h"
#else
#include "core/car_resources.h"
#include "core/crt_formatted_output.h"
#include "core/embedded_car_interface.h"
#include "graphics/main_image.h"
#include "menus/session_profile.h"
#endif

// Call the named RTS thunks, not their IAT cells.
enum success : int;
extern "C" const char *__cdecl class_model_rts_file_get_home_dir();
extern "C" success __cdecl class_model_rts_file_change_dir(const char *);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_class_model_rts_file_get_home_dir=?fileGetHomeDir@@YAPBDXZ")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_class_model_rts_file_change_dir=?fileChDir@@YA?AW4success@@PBD@Z")

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const char *volatile track_model_group_names_0071e8d0[];
extern const char *volatile track_model_action_names_0074ab20[];
extern char track_model_directory_0074ab54[];
extern char track_model_time_key_0074ab5c[];
extern char track_model_paint_key_0074ab68[];
extern char track_model_time_key_0074ab74[];
extern char track_model_paint_key_0074ab80[];
std::uint32_t __cdecl mode_0056ddc0();
void __cdecl release_track_models_00525380();
std::uint32_t __cdecl initialize_track_model_group_005256e0(std::uint8_t *,
                                                            const char *);
std::uint32_t __cdecl car_context_004233a0();
bool __cdecl allows_class_0056bc60(std::int32_t, std::int32_t);
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
extern std::int32_t camera_class_slots_0072133c[5];
std::uint8_t __cdecl renderer_uses_pace_shadow_005d4d80();
void __cdecl set_renderer_pace_lights_005d4de0(std::uint32_t);
const char *__cdecl find_string_006c5420(const char *, const char *);
} // namespace nr2003::server
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
extern std::uint8_t foreground_class_slots_0072233c[];
std::uint8_t __cdecl renderer_uses_pace_shadow_005d5270();
void __cdecl set_renderer_pace_lights_005d52d0(std::uint32_t);
const char *__cdecl find_string_006c5910(const char *, const char *);
} // namespace nr2003::core
#endif

namespace {
using namespace nr::physics;

#if defined(NR2003_SERVER_FOREGROUND)
using namespace nr2003::server;
constexpr auto *pit_map =
    server_zero_state_00760000 + (0x00bdae08 - 0x00760000);
constexpr auto *model_groups = server_zero_state_00760000 + 0xf0;
void *volatile &shared_texture() {
  return *reinterpret_cast<void *volatile *>(server_zero_state_00760000 +
                                             (0x00bd68dc - 0x00760000));
}
constexpr auto *group_names = track_model_group_names_0071e8d0;
constexpr auto *action_names = track_model_action_names_0074ab20;
constexpr auto *model_directory = track_model_directory_0074ab54;
constexpr auto *first_time_key = track_model_time_key_0074ab5c;
constexpr auto *first_paint_key = track_model_paint_key_0074ab68;
constexpr auto *second_time_key = track_model_time_key_0074ab74;
constexpr auto *second_paint_key = track_model_paint_key_0074ab80;
constexpr auto initialize_group =
    nr2003::server::initialize_track_model_group_005256e0;
constexpr auto load_resource = load_track_model_resource_005d39c0;
constexpr auto release_models = release_track_models_00525380;
constexpr auto mode = mode_0056ddc0;
auto change_directory(const char *path) { return ::fileChDir(path); }
auto home_directory() { return ::fileGetHomeDir(); }
#else
constexpr auto *model_groups = track_model_groups_00761080;
void *volatile &shared_texture() { return track_model_shared_00bd786c; }
constexpr auto *group_names = track_model_group_names_0071f8d0;
constexpr auto *action_names = track_model_action_names_0074bab8;
constexpr auto *model_directory = track_model_directory_0074baec;
constexpr auto *first_time_key = track_model_time_key_0074baf4;
constexpr auto *first_paint_key = track_model_paint_key_0074bb00;
constexpr auto *second_time_key = track_model_time_key_0074bb0c;
constexpr auto *second_paint_key = track_model_paint_key_0074bb18;
constexpr auto initialize_group = initialize_track_model_group_00525bd0;
constexpr auto load_resource = load_track_model_resource_005d3eb0;
constexpr auto release_models = release_track_models_00525870;
constexpr auto mode = nr2003::core::mode_0056e2b0;
constexpr auto change_directory = nr2003::core::file_change_directory_005cfd14;
constexpr auto home_directory = nr2003::core::file_home_directory_005cfd1a;
#endif

#pragma pack(push, 1)
struct ReferenceSlot {
  void *volatile value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ReferenceSlot) == 4), "");

ReferenceSlot &slot(std::uint8_t *address) {
  return *reinterpret_cast<ReferenceSlot *>(address);
}

std::int32_t query(void *object, unsigned entry, const char *name,
                   ReferenceSlot &output) {
  using Query =
      std::int32_t(__thiscall *)(void *, const char *, void *volatile *);
  auto *table = *static_cast<void ***>(object);
  return reinterpret_cast<Query>(table[entry])(object, name, &output.value);
}

void assign(void *object, void *value) {
  using Assign = void(__thiscall *)(void *, void *);
  auto *table = *static_cast<void ***>(object);
  reinterpret_cast<Assign>(table[0])(object, value);
}

std::int32_t capture(void *object, void *volatile *output) {
  using Capture = std::int32_t(__thiscall *)(void *, void *volatile *);
  auto *table = *static_cast<void ***>(object);
  return reinterpret_cast<Capture>(table[1])(object, output);
}

void release(void *object) {
  using Release = void(__thiscall *)(void *);
  auto *table = *static_cast<void ***>(object);
  reinterpret_cast<Release>(table[1])(object);
}

void initialize_bank(std::uint8_t *group, unsigned root_offset,
                     unsigned value_offset, const char *time_key,
                     const char *paint_key, void *volatile &temporary) {
  auto &root = slot(group + root_offset);
  auto &time = slot(group + value_offset);
  if (query(root.value, 9, time_key, time) == 1)
    assign(time.value, nullptr);
  else
    time.value = nullptr;

  unsigned found = 0;
  for (unsigned candidate = 0; candidate < 3; ++candidate) {
    auto *object = root.value;
    const auto *name = action_names[candidate];
    auto &action = slot(group + value_offset + 8 + found * 4);
    if (query(object, 9, name, action) == 1) {
      assign(action.value, nullptr);
      *reinterpret_cast<volatile std::uint8_t *>(group + value_offset + 16 +
                                                 found) =
          static_cast<std::uint8_t>(candidate);
      if (++found == 2)
        break;
    }
  }
  while (found < 2) {
    slot(group + value_offset + 8 + found * 4).value = nullptr;
    *reinterpret_cast<volatile std::uint8_t *>(group + value_offset + 16 +
                                               found) = 0xFF;
    ++found;
  }

  auto &paint = slot(group + value_offset + 4);
  if (query(root.value, 10, paint_key, paint) != 1) {
    paint.value = nullptr;
    return;
  }
  auto *shared = shared_texture();
  auto *object = paint.value;
  if (shared == nullptr) {
    if (capture(object, &shared_texture()) != 1)
      shared_texture() = nullptr;
  } else {
    if (capture(object, &temporary) == 1) {
      release(temporary);
      auto *current = paint.value;
      auto *value = shared_texture();
      assign(current, value);
    }
  }
}

} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr2003::core {
#endif

namespace {
using nr2003::core::background_detail::background_field;
using nr2003::core::background_detail::foreground_method;

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto *session_model_cell(std::uint32_t address) {
  return server_zero_state_00760000 + (address - 0x00760000);
}

constexpr auto *class_views = session_model_cell(0x00871768);
constexpr auto *paint_textures = session_model_cell(0x00871730);
constexpr auto *crew_textures = session_model_cell(0x008716f8);
constexpr auto *race_windshield_value = session_model_cell(0x00875d68);
constexpr auto *resource_slots = session_model_cell(0x00875d7c);
constexpr auto *scene = session_model_cell(0x00c711d0);
constexpr auto class_allowed = allows_class_0056bc60;
auto total_physical() { return ::memTotalPhysical(); }
auto open_series_file(::PapyFile **file, const char *name) {
  return ::libfileOpenRead(file, name);
}
auto close_series_file(::PapyFile *file) { return ::fileClose(file); }
constexpr auto read_series_texture = load_texture_file_005d36c0;
constexpr auto load_photo = load_startup_image_path_005d3590;
using SeriesFile = ::PapyFile;
using TextureFile = ::PapyFile;
using ClassPhoto = StartupImage;

std::int32_t class_slot_count_00427a30(std::int32_t car_class) {
  return static_cast<const volatile std::int32_t *>(
      camera_class_slots_0072133c)[car_class];
}

constexpr auto series_root = series_root_0056bb30;
constexpr auto series_directory = series_directory_0056bbd0;
constexpr auto format_class_model = format_006c4a91;
#else
constexpr auto *session_model_cell(std::uint32_t address) {
  return main_zero_state_00761000 + (address - 0x00761000);
}

constexpr auto *class_views = session_model_cell(0x008726f8);
constexpr auto *paint_textures = session_model_cell(0x008726c0);
constexpr auto *crew_textures = session_model_cell(0x00872688);
constexpr auto *race_windshield_value = session_model_cell(0x00876cf8);
constexpr auto *resource_slots = session_model_cell(0x00876d0c);
constexpr auto *scene = session_model_cell(0x00c72160);
constexpr auto class_allowed = allows_class_0056c150;
constexpr auto total_physical = session_total_physical_005cfd6e;
constexpr auto open_series_file = file_open_read_005cfd0e;
constexpr auto close_series_file = file_close_005cfd08;
constexpr auto read_series_texture = menus::load_texture_file_005d3bb0;
constexpr auto load_photo = menus::load_named_stp_005d3a80;
using SeriesFile = PapyFile;
using TextureFile = menus::PapyFile;
using ClassPhoto = void;

std::int32_t class_slot_count_00427a30(std::int32_t car_class) {
  return reinterpret_cast<const volatile std::int32_t *>(
      foreground_class_slots_0072233c)[car_class];
}

constexpr auto series_root = series_root_0056c020;
constexpr auto series_directory = series_directory_0056c0c0;
constexpr auto format_class_model = format_006c4f81;
#endif

std::uint8_t *class_view(std::int32_t car_class, std::int32_t slot_index) {
  return class_views + (4 * car_class + slot_index) * 0x380;
}

std::uint32_t initialize_class_view_0042b030(std::int32_t car_class,
                                             std::int32_t slot_index) {
  auto *const view = class_view(car_class, slot_index);
  const auto context = car_context_004233a0();
  std::memset(view, 0, 0x380);
  ClassModelRequest request{context, slot_index, car_class};
  background_field<std::int32_t>(view, 0) = car_class;
  return car_class == 0 ? initialize_pace_car_model_00429370(view, &request)
                        : initialize_race_car_model_00429a80(view, &request);
}

void release_class_view_0042b0c0(std::int32_t car_class,
                                 std::int32_t slot_index) {
  nr2003::core::background_detail::release_class_view(
      class_view(car_class, slot_index), scene);
}

__forceinline bool enter_selected_series_directory() {
  return class_model_rts_file_change_dir(class_model_rts_file_get_home_dir()) !=
             0 &&
         class_model_rts_file_change_dir(series_root()) != 0 &&
         class_model_rts_file_change_dir(series_directory(-1)) != 0;
}

void *load_series_texture_00428590(const char *name) {
  if (!enter_selected_series_directory())
    return nullptr;
  void *texture = nullptr;
  auto *file = reinterpret_cast<SeriesFile *>(const_cast<char *>(name));
  auto &current_file = static_cast<SeriesFile *volatile &>(file);
  if (open_series_file(&file, name) != 1)
    return nullptr;
  const auto loaded = read_series_texture(
      reinterpret_cast<TextureFile *>(current_file), &texture, 1, 0, 1);
  close_series_file(current_file);
  return loaded ? texture : nullptr;
}

// Main 00722C38 / Server 00721C38.
const char *volatile paint_names[]{
    "paintjob01.mip", "paintjob02.mip", "paintjob03.mip", "paintjob04.mip",
    "paintjob05.mip", "paintjob06.mip", "paintjob07.mip", "paintjob08.mip",
};
// Main 00722CB8 / Server 00721CB8.
const char *volatile crew_names[]{
    "crew01.mip", "crew02.mip", "crew03.mip", "crew04.mip",
    "crew05.mip", "crew06.mip", "crew07.mip", "crew08.mip",
};
constexpr struct {
  unsigned offset;
  const char *name;
} damage_maps[]{
    {4, "num_roof.stp"},
    {12, "num_bumper.stp"},
    {8, "num_doors.stp"},
    {16, "num_bumper_rear.stp"},
};

using StemSlot = const char *volatile;

// Writable rows at Main 00722A24 / Server 00721A24.
struct ClassModelStems {
  char pace_name[8];
  StemSlot pace[1];
  char cup_names[4][8];
  StemSlot cup[4];
  char gns_names[4][12];
  StemSlot gns[4];
  char cts_names[4][12];
  StemSlot cts[4];
  char pta_names[4][12];
  StemSlot pta[4];
};
NR_ASSERT_LAYOUT_32((sizeof(ClassModelStems) == 0xfc), "");
ClassModelStems class_model_stems{
    "pacecar",
    {class_model_stems.pace_name},
    {"make_a", "make_a", "make_a", "make_a"},
    {class_model_stems.cup_names[0], class_model_stems.cup_names[1],
     class_model_stems.cup_names[2], class_model_stems.cup_names[3]},
    {"make_a_gns", "make_a_gns", "make_a_gns", "make_a_gns"},
    {class_model_stems.gns_names[0], class_model_stems.gns_names[1],
     class_model_stems.gns_names[2], class_model_stems.gns_names[3]},
    {"make_a_cts", "make_a_cts", "make_a_cts", "make_a_cts"},
    {class_model_stems.cts_names[0], class_model_stems.cts_names[1],
     class_model_stems.cts_names[2], class_model_stems.cts_names[3]},
    {"make_a_pta", "make_a_pta", "make_a_pta", "make_a_pta"},
    {class_model_stems.pta_names[0], class_model_stems.pta_names[1],
     class_model_stems.pta_names[2], class_model_stems.pta_names[3]},
};

struct RaceGaugeLightNames {
  char tach[16];
  char oil_water_fuel[3][24];
};

struct RaceDamageNames {
  char chassis_corners_grill[3][16];
  char hood_through_lr_removed[6][12];
  char grill_removed_through_rearend_broken[5][16];
  char damaged[8];
  char animate_driver[16];
};

struct RacePieceNames {
  char panels_or_fragments[20];
  char panel_selector[16];
  char fragment_selector[20];
  char car_make[12];
};

// The two models' queries have separate, writable name operands even where
// the text is identical.
struct RaceAlternateModelNames {
  char backfire[16];
  char day_night[12];
  char wheel_speeds[4][16];
  char mirror_frame[20];
  char windshield[20];
  char steering_wheel[20];
  char roof_flap_state[16];
  char roof_flaps[16];
  RaceDamageNames damage;
  char time[12];
  RacePieceNames pieces;
  char wheels[4][8];
  char head[8];
  char cockpit_view[12];
  char car_make[12];
};

struct RaceModelNames {
  char outside_mirror[24];
  char outside_gauges[16];
  char cockpit_gauges[6][12];
  char gauges_enable[16];
  char cockpit_mirror_frame[20];
  RaceGaugeLightNames cockpit_gauge_lights;
  char cockpit_rear_view[12];
  char backfire[16];
  char day_night[12];
  char wheel_speeds[4][16];
  char mirror_frame[20];
  RaceGaugeLightNames gauge_lights;
  char windshield[20];
  char steering_wheel[20];
  char roof_flap_state[16];
  char roof_flaps[16];
  RaceDamageNames damage;
  char time[12];
  RacePieceNames pieces;
  char wheels[4][8];
  char shifter[8];
  char paint[12];
  char pieces_paint[12];
  char rear_view[12];
  char arms[4][8];
  char gauges[5][8];
  char voltage[12];
  char steer[8];
  char head[8];
  char cockpit_view[12];
  char car_make[12];
  char light_cockpit_format[24];
  char pieces_format[16];
  RaceAlternateModelNames alternate;
};
NR_ASSERT_LAYOUT_32((offsetof(RaceModelNames, damage) == 0x208), "");
NR_ASSERT_LAYOUT_32((offsetof(RaceModelNames, light_cockpit_format) == 0x400), "");
NR_ASSERT_LAYOUT_32((offsetof(RaceModelNames, pieces_format) == 0x418), "");
NR_ASSERT_LAYOUT_32((offsetof(RaceModelNames, alternate) == 0x428), "");
NR_ASSERT_LAYOUT_32((sizeof(RaceModelNames) == 0x650), "");

// Row table and filename operands at Main 00722CD8 / Server 00721CD8.
struct ClassModelFilenameData {
  StemSlot *volatile rows[30];
  char suffix[8];
  char format[8];
  char ui_suffix[8];
  char ui_format[8];
  char caution_light[16];
  char pace_wheel_speeds[4][16];
  char pace_wheels[4][8];
  char pace_head[8];
  char random_paint[16];
  char shadow_format[16];
  char pace_stem[8];
  char fallback_shadow_format[16];
  char lights_format[16];
  char class_wheel_speeds[4][16];
  char class_wheels[4][8];
  char class_head[8];
  RaceModelNames race;
};
NR_ASSERT_LAYOUT_32((offsetof(ClassModelFilenameData, suffix) == 0x78), "");
NR_ASSERT_LAYOUT_32((offsetof(ClassModelFilenameData, format) == 0x80), "");
NR_ASSERT_LAYOUT_32((offsetof(ClassModelFilenameData, ui_suffix) == 0x88), "");
NR_ASSERT_LAYOUT_32((offsetof(ClassModelFilenameData, ui_format) == 0x90), "");
NR_ASSERT_LAYOUT_32((offsetof(ClassModelFilenameData, caution_light) == 0x98), "");
NR_ASSERT_LAYOUT_32((offsetof(ClassModelFilenameData, class_wheel_speeds) == 0x158), "");
NR_ASSERT_LAYOUT_32((offsetof(ClassModelFilenameData, race) == 0x1c0), "");
NR_ASSERT_LAYOUT_32((sizeof(ClassModelFilenameData) == 0x810), "");
ClassModelFilenameData class_model_filename_data{
    {
        class_model_stems.pace, class_model_stems.cup,  class_model_stems.gns,
        class_model_stems.cts,  class_model_stems.pta,  class_model_stems.pace,
        class_model_stems.cup,  class_model_stems.gns,  class_model_stems.cts,
        class_model_stems.pta,  class_model_stems.pace, class_model_stems.cup,
        class_model_stems.gns,  class_model_stems.cts,  class_model_stems.pta,
        class_model_stems.pace, class_model_stems.cup,  class_model_stems.gns,
        class_model_stems.cts,  class_model_stems.pta,  class_model_stems.pace,
        class_model_stems.cup,  class_model_stems.gns,  class_model_stems.cts,
        class_model_stems.pta,  class_model_stems.pace, class_model_stems.cup,
        class_model_stems.gns,  class_model_stems.cts,  class_model_stems.pta,
    },
    ".3do",
    "%s%s",
    "_ui.3do",
    "%s%s",
    "caution_light",
    {"wheel_speed_0", "wheel_speed_1", "wheel_speed_2", "wheel_speed_3"},
    {"lfwheel", "rfwheel", "lrwheel", "rrwheel"},
    "head",
    "RandomPaintjob",
    "%s_shadow.3do",
    "pacecar",
    "%s_shadow.3do",
    "%s_lights.3do",
    {"wheel_speed_0", "wheel_speed_1", "wheel_speed_2", "wheel_speed_3"},
    {"lfWheel", "rfWheel", "lrWheel", "rrWheel"},
    "head",
    {
        "outsideMirrorAssembly",
        "outsideGauges",
        {"lc_ptach", "lc_poilp", "lc_poilt", "lc_pfuel", "lc_pwater", "lc_pvoltage"},
        "gaugesEnable",
        "mirrorFrameEnable",
        {"tachLightEnable", {"oilPressureLightEnable", "waterTempLightEnable",
                             "fuelPressureLightEnable"}},
        "rearView",
        "backfireFrame",
        "day_night",
        {"wheel_speed_0", "wheel_speed_1", "wheel_speed_2", "wheel_speed_3"},
        "mirrorFrameEnable",
        {"tachLightEnable", {"oilPressureLightEnable", "waterTempLightEnable",
                             "fuelPressureLightEnable"}},
        "windshieldEnable",
        "steeringWheelEnable",
        "roof_flap_state",
        "roofFlapsEnable",
        {{"chassis_damage", "corners_damage", "grill_damage"},
         {"hood_damage", "rend_damage", "rf_removed", "lf_removed", "rr_removed",
          "lr_removed"},
         {"grill_removed", "hood_removed", "rend_removed", "frontend_broken",
          "rearend_broken"},
         "damaged",
         "animate_driver"},
        "timeValue",
        {"panels_or_fragments", "panel_selector", "fragment_selector", "carMakeIdx"},
        {"lfwheel", "rfwheel", "lrwheel", "rrwheel"},
        "shifter",
        "paintjob",
        "paintjob",
        "rearView",
        {"arml", "armr", "elbowl", "elbowr"},
        {"ptach", "poilp", "poilt", "pfuel", "pwater"},
        "pvoltage",
        "steer",
        "head",
        "cockpitView",
        "carMakeIdx",
        "%s_light_cockpit.3do",
        "%s_pieces.3do",
        {
            "backfireFrame",
            "day_night",
            {"wheel_speed_0", "wheel_speed_1", "wheel_speed_2", "wheel_speed_3"},
            "mirrorFrameEnable",
            "windshieldEnable",
            "steeringWheelEnable",
            "roof_flap_state",
            "roofFlapsEnable",
            {{"chassis_damage", "corners_damage", "grill_damage"},
             {"hood_damage", "rend_damage", "rf_removed", "lf_removed",
              "rr_removed", "lr_removed"},
             {"grill_removed", "hood_removed", "rend_removed",
              "frontend_broken", "rearend_broken"},
             "damaged",
             "animate_driver"},
            "timeValue",
            {"panels_or_fragments", "panel_selector", "fragment_selector",
             "carMakeIdx"},
            {"lfWheel", "rfWheel", "lrWheel", "rrWheel"},
            "head",
            "cockpitView",
            "carMakeIdx",
        },
    },
};

__forceinline std::uint32_t stem_length(const char *text) {
  const volatile char *cursor = text;
  while (*cursor != '\0')
    ++cursor;
  return static_cast<std::uint32_t>(cursor - text);
}

__forceinline std::uint32_t
build_class_model_filename(ClassModelRequest *request, char *output,
                           std::int32_t capacity, const char *suffix,
                           const char *format) {
  if (output == nullptr)
    return 0;
  const volatile auto &live = *request;
  const auto context = live.context;
  const auto car_class = static_cast<std::uint32_t>(live.car_class);
  const auto rows =
      reinterpret_cast<std::uintptr_t>(class_model_filename_data.rows);
  auto *const row = *reinterpret_cast<StemSlot *volatile *>(
      rows + 4u * (5u * context + car_class));
  if (row == nullptr)
    return 0;
  const auto slot_address = reinterpret_cast<std::uintptr_t>(row) +
                            4u * static_cast<std::uint32_t>(live.slot);
  const char *const stem = *reinterpret_cast<StemSlot *>(slot_address);
  if (stem == nullptr)
    return 0;
  const auto length = stem_length(stem);
  const auto suffix_length = stem_length(suffix);
  if (capacity < static_cast<std::int32_t>(length + suffix_length + 1u))
    return 0;
  format_class_model(output, format, stem, suffix);
  return 1;
}
} // namespace

// Both editions 00428680..00428701.
__declspec(noinline) std::uint32_t __cdecl
build_class_model_filename_00428680(ClassModelRequest *request, char *output,
                                    std::int32_t capacity) {
  return build_class_model_filename(request, output, capacity,
                                    class_model_filename_data.suffix,
                                    class_model_filename_data.format);
}

// Both editions 00428710..00428791.
__declspec(noinline) std::uint32_t __cdecl
build_class_model_ui_filename_00428710(ClassModelRequest *request, char *output,
                                       std::int32_t capacity) {
  return build_class_model_filename(request, output, capacity,
                                    class_model_filename_data.ui_suffix,
                                    class_model_filename_data.ui_format);
}

// Both editions 004287A0..004287FF.
__declspec(noinline) std::uint32_t __cdecl
load_selected_series_model_004287a0(void *volatile *output, const char *name) {
  if (!enter_selected_series_directory() || name == nullptr)
    return 0;
  return load_resource(name, output, 1, 0) != 0;
}

namespace {
using PaceQuery =
    std::int32_t(__thiscall *)(void *, const char *, void *volatile *);
using PaceGet = void *(__thiscall *)(void *);
using PaceLink = void(__thiscall *)(void *, void *);
using PaceVector = void(__thiscall *)(void *, void *);
using PaceComponents = void(__thiscall *)(void *, void *, void *, void *);

auto *pace_table(void *object) {
  return background_field<std::uint8_t *>(static_cast<std::uint8_t *>(object),
                                          0);
}

void *volatile &pace_slot(std::uint8_t *view, unsigned offset) {
  return background_field<void *>(view, offset);
}

void pace_query_or_clear(void *object, unsigned entry, const char *name,
                         void *volatile &output) {
  if (foreground_method<PaceQuery>(object, entry)(object, name, &output) != 1)
    output = nullptr;
}

void *pace_wheel_value(void *wheel) {
  return foreground_method<PaceGet>(wheel, 0x18)(wheel);
}

void pace_vector(void *wheel, std::uint8_t *output) {
  foreground_method<PaceVector>(wheel, 0x14)(wheel, output);
}

void pace_components(void *wheel, std::uint8_t *output) {
  foreground_method<PaceComponents>(wheel, 0x10)(wheel, output, output + 4,
                                                  output + 8);
}

enum : unsigned {
  pace_shadow_format_offset = offsetof(ClassModelFilenameData, shadow_format),
  pace_stem_offset = offsetof(ClassModelFilenameData, pace_stem),
  pace_fallback_format_offset =
      offsetof(ClassModelFilenameData, fallback_shadow_format),
  pace_lights_format_offset = offsetof(ClassModelFilenameData, lights_format),
  race_cockpit_format_offset =
      offsetof(ClassModelFilenameData, race) +
      offsetof(RaceModelNames, light_cockpit_format),
  race_pieces_format_offset = offsetof(ClassModelFilenameData, race) +
                              offsetof(RaceModelNames, pieces_format),
};
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
#define PACE_SERIES_ROOT series_root_0056bb30
#define PACE_SERIES_DIRECTORY series_directory_0056bbd0
#define PACE_FORMAT format_006c4a91
#define PACE_SHADOW_MODE renderer_uses_pace_shadow_005d4d80
#define PACE_FIND_STRING find_string_006c5420
#define PACE_CLASS_ALLOWED allows_class_0056bc60
#define PACE_LOAD_RESOURCE load_track_model_resource_005d39c0
#define PACE_SET_LIGHTS set_renderer_pace_lights_005d4de0
#else
#define PACE_SERIES_ROOT series_root_0056c020
#define PACE_SERIES_DIRECTORY series_directory_0056c0c0
#define PACE_FORMAT format_006c4f81
#define PACE_SHADOW_MODE renderer_uses_pace_shadow_005d5270
#define PACE_FIND_STRING find_string_006c5910
#define PACE_CLASS_ALLOWED allows_class_0056c150
#define PACE_LOAD_RESOURCE nr::physics::load_track_model_resource_005d3eb0
#define PACE_SET_LIGHTS set_renderer_pace_lights_005d52d0
#endif

namespace {
const char *lookup_class_model_stem(const ClassModelRequest *request,
                                    std::uint32_t *base_index_out = nullptr) {
  const auto base_index = 5u * request->context;
  if (base_index_out != nullptr)
    *base_index_out = base_index;
  const auto row_index =
      base_index + static_cast<std::uint32_t>(request->car_class);
  const auto rows =
      reinterpret_cast<std::uintptr_t>(class_model_filename_data.rows);
  auto *const row =
      *reinterpret_cast<StemSlot *const *>(rows + 4u * row_index);
  if (row == nullptr)
    return nullptr;
  const auto slot_address = reinterpret_cast<std::uintptr_t>(row) +
                            4u * static_cast<std::uint32_t>(request->slot);
  return *reinterpret_cast<const StemSlot *>(slot_address);
}
} // namespace

// Both editions 004296B0..004297F2.
__declspec(noinline) std::uint32_t __cdecl
load_pace_shadow_004296b0(std::uint8_t *view, ClassModelRequest *request) {
  if (!enter_selected_series_directory())
    return 0;
  std::uint32_t base_index = 0;
  const char *const stem = lookup_class_model_stem(request, &base_index);
  if (stem == nullptr)
    return 0;

  char filename[0x108];
  PACE_FORMAT(filename, class_model_filename_data.shadow_format, stem);
  if (PACE_SHADOW_MODE() != 0) {
    if (PACE_FIND_STRING(filename, class_model_filename_data.pace_stem) !=
        nullptr) {
      for (std::int32_t cls = 1; cls < 5; ++cls) {
        if (PACE_CLASS_ALLOWED(cls, -1) != 0) {
          const auto rows =
              reinterpret_cast<std::uintptr_t>(class_model_filename_data.rows);
          auto *const row = *reinterpret_cast<StemSlot *const *>(
              rows + 4u * (base_index + static_cast<std::uint32_t>(cls)));
          PACE_FORMAT(filename,
                      class_model_filename_data.fallback_shadow_format,
                      *row);
          break;
        }
      }
    }
  }
  return PACE_LOAD_RESOURCE(filename,
                            reinterpret_cast<void **>(view + 0x10), 0, 1) != 0
             ? 1u
             : 0u;
}

// Both editions 00429800..004298C1.
__declspec(noinline) std::uint32_t __cdecl
load_pace_lights_00429800(std::uint8_t *view, ClassModelRequest *request) {
  if (!enter_selected_series_directory())
    return 0;
  const char *const stem = lookup_class_model_stem(request);
  if (stem == nullptr)
    return 0;

  char filename[0x108];
  PACE_FORMAT(filename, class_model_filename_data.lights_format, stem);
  PACE_SET_LIGHTS(0);
  auto *const slot = reinterpret_cast<void **>(view + 0x14);
  if (PACE_LOAD_RESOURCE(filename, slot, 0, 0) != 0)
    return 1;
  *slot = nullptr;
  return 0;
}

namespace {
// Both editions: cockpit 0042A5A0..0042A654, pieces 0042A660..0042A714.
std::uint32_t load_race_model_part(std::uint8_t *view,
                                   ClassModelRequest *request,
                                   const char *format, unsigned view_offset) {
  if (!enter_selected_series_directory())
    return 0;
  const char *const stem = lookup_class_model_stem(request);
  if (stem == nullptr)
    return 0;
  char filename[0x108];
  PACE_FORMAT(filename, format, stem);
  PACE_SET_LIGHTS(0);
  return PACE_LOAD_RESOURCE(filename,
                            reinterpret_cast<void **>(view + view_offset), 0,
                            0) != 0
             ? 1u
             : 0u;
}

std::uint32_t __cdecl load_race_cockpit_0042a5a0(std::uint8_t *view,
                                                 ClassModelRequest *request) {
  return load_race_model_part(
      view, request, class_model_filename_data.race.light_cockpit_format, 0x68);
}

std::uint32_t __cdecl load_race_pieces_0042a660(std::uint8_t *view,
                                                ClassModelRequest *request) {
  return load_race_model_part(view, request,
                              class_model_filename_data.race.pieces_format, 8);
}
} // namespace

#undef PACE_ENTER_DIRECTORY
#undef PACE_SET_LIGHTS
#undef PACE_LOAD_RESOURCE
#undef PACE_CLASS_ALLOWED
#undef PACE_FIND_STRING
#undef PACE_SHADOW_MODE
#undef PACE_FORMAT
#undef PACE_SERIES_DIRECTORY
#undef PACE_SERIES_ROOT

// Both editions 004298D0..00429A7F. The model and its table are read at
// different points in the ordered clear, and +0x344 is not touched.
__declspec(noinline) std::uint32_t __cdecl
finish_pace_car_model_004298d0(std::uint8_t *view, ClassModelRequest *) {
  auto *const model = pace_slot(view, 4);
  for (unsigned offset = 0x308; offset != 0x314; offset += 4)
    background_field<std::uint32_t>(view, offset) = 0;
  auto *const table = pace_table(model);
  for (unsigned offset = 0x314; offset != 0x344; offset += 4)
    background_field<std::uint32_t>(view, offset) = 0;
  for (unsigned offset = 0x348; offset != 0x380; offset += 4)
    background_field<std::uint32_t>(view, offset) = 0;

  auto *const resource = background_field<PaceGet>(table, 0x14)(model);
  if (resource == nullptr)
    return 1;

  const auto &names = class_model_filename_data;
  constexpr unsigned speeds[]{0x2fc, 0x2f8, 0x304, 0x300};
  for (unsigned i = 0; i != 4; ++i)
    foreground_method<PaceQuery>(resource, 0x24)(
        resource, names.class_wheel_speeds[i], &pace_slot(view, speeds[i]));
  for (unsigned i = 0; i != 4; ++i)
    pace_query_or_clear(resource, 0x1c, names.class_wheels[i],
                        pace_slot(view, 0x2e4 + 4 * i));
  pace_query_or_clear(resource, 0x1c, names.class_head, pace_slot(view, 0x2f4));
  return 1;
}

// Both editions 00429370..004296AE.
__declspec(safebuffers) __declspec(noinline) std::uint32_t __cdecl
initialize_pace_car_model_00429370(std::uint8_t *view, ClassModelRequest *request) {
  if (load_pace_shadow_004296b0(view, request) == 0)
    return 0;
  char filename[0x108];
  if (build_class_model_filename_00428680(request, filename, 0x105) != 1)
    return 0;
  auto &model = pace_slot(view, 4);
  if (load_selected_series_model_004287a0(&model, filename) == 0)
    return 0;

  const auto &names = class_model_filename_data;
  void *light = nullptr;
  if (load_pace_lights_00429800(view, request) != 0) {
    auto *const light_model = pace_slot(view, 0x14);
    foreground_method<PaceQuery>(light_model, 0x24)(
        light_model, names.caution_light, &pace_slot(view, 0x5c));
    light = pace_slot(view, 0x14);
  } else {
    pace_slot(view, 0x5c) = nullptr;
  }
  auto *const initial_model = model;
  foreground_method<PaceLink>(initial_model, 0x18)(initial_model, light);
  auto *const shadow = pace_slot(view, 0x10);
  auto *const model_table = pace_table(initial_model);
  background_field<std::uint32_t>(view, 0x60) = 0;
  background_field<PaceLink>(model_table, 0x10)(initial_model, shadow);

  constexpr unsigned speeds[]{0x2bc, 0x2b8, 0x2c4, 0x2c0};
  foreground_method<PaceQuery>(initial_model, 0x24)(
      initial_model, names.pace_wheel_speeds[0], &pace_slot(view, speeds[0]));
  for (unsigned i = 1; i != 4; ++i) {
    auto *const current_model = model;
    foreground_method<PaceQuery>(current_model, 0x24)(
        current_model, names.pace_wheel_speeds[i], &pace_slot(view, speeds[i]));
  }
  for (unsigned i = 0; i != 4; ++i) {
    auto *const current_model = model;
    foreground_method<PaceQuery>(current_model, 0x1c)(
        current_model, names.pace_wheels[i], &pace_slot(view, 0xf0 + 8 * i));
  }

  // The next wheel slot is read before publishing the preceding return.
  // The second pass reuses the first, third and fourth objects, but not RF.
  auto *const lf = pace_slot(view, 0xf0);
  auto *value = pace_wheel_value(lf);
  auto *rf = pace_slot(view, 0xf8);
  pace_slot(view, 0x2a8) = value;
  value = pace_wheel_value(rf);
  auto *const lr = pace_slot(view, 0x100);
  pace_slot(view, 0x2ac) = value;
  value = pace_wheel_value(lr);
  auto *const rr = pace_slot(view, 0x108);
  pace_slot(view, 0x2b0) = value;
  pace_slot(view, 0x2b4) = pace_wheel_value(rr);

  value = pace_wheel_value(lf);
  rf = pace_slot(view, 0xf8);
  pace_slot(view, 0x2c8) = value;
  pace_slot(view, 0x2cc) = pace_wheel_value(rf);
  pace_slot(view, 0x2d0) = pace_wheel_value(lr);
  pace_slot(view, 0x2d4) = pace_wheel_value(rr);

  for (unsigned offset = 0xf4; offset != 0x114; offset += 8)
    background_field<std::uint32_t>(view, offset) = 0;
  pace_vector(lf, view + 0x22c);
  pace_vector(pace_slot(view, 0xf8), view + 0x238);
  pace_vector(pace_slot(view, 0x100), view + 0x244);
  pace_vector(pace_slot(view, 0x108), view + 0x250);
  pace_components(pace_slot(view, 0xf0), view + 0x25c);
  pace_components(pace_slot(view, 0xf8), view + 0x268);
  pace_components(pace_slot(view, 0x100), view + 0x274);
  pace_components(pace_slot(view, 0x108), view + 0x280);

  auto &head_slot = pace_slot(view, 0x140);
  pace_query_or_clear(model, 0x1c, names.pace_head, head_slot);
  if (auto *const head = head_slot)
    pace_vector(head, view + 0x1c0);

  auto &paint_slot = pace_slot(view, 0x64);
  pace_query_or_clear(model, 0x24, names.random_paint, paint_slot);
  if (auto *const paint = paint_slot) {
    using SetPaint = void(__thiscall *)(void *, float);
    using RandomUniform = double(__cdecl *)(int);
    auto *const table = pace_table(paint);
#if defined(NR2003_SERVER_FOREGROUND)
    const float value = static_cast<float>(
        reinterpret_cast<RandomUniform>(core::server_random_uniform_005f51c0)(
            0));
#else
    const float value = static_cast<float>(
        reinterpret_cast<RandomUniform>(random_uniform_005f56b0)(0));
#endif
    background_field<SetPaint>(table, 0)(paint, value);
    if (auto *const owner = background_field<void *>(scene, 0)) {
      auto *const current_model = model;
      foreground_method<PaceLink>(owner, 0x24)(owner, current_model);
    }
  }

  finish_pace_car_model_004298d0(view, request);
  return 1;
}

namespace {
using RaceScalar = void(__thiscall *)(void *, float);
using RaceMaterial = void(__thiscall *)(void *, void *, const void *,
                                        std::uint32_t);

void race_query(void *object, unsigned entry, const char *name,
                void *volatile &output) {
  foreground_method<PaceQuery>(object, entry)(object, name, &output);
}

template <class Query>
void race_gauge_lights(const RaceGaugeLightNames &names, unsigned first,
                       Query query) {
  query(names.tach, first);
  for (unsigned i = 0; i != 3; ++i)
    query(names.oil_water_fuel[i], first + 4 + 4 * i);
}

template <class Query>
void race_damage_queries(const RaceDamageNames &names,
                         const unsigned (&slots)[15], Query query) {
  for (unsigned i = 0; i != 3; ++i)
    query(names.chassis_corners_grill[i], slots[i]);
  for (unsigned i = 0; i != 6; ++i)
    query(names.hood_through_lr_removed[i], slots[3 + i]);
  for (unsigned i = 0; i != 5; ++i)
    query(names.grill_removed_through_rearend_broken[i], slots[9 + i]);
  query(names.damaged, slots[14]);
}

template <class Query>
void race_piece_queries(const RacePieceNames &names, unsigned first,
                        unsigned car_make, Query query) {
  query(names.panels_or_fragments, first);
  query(names.panel_selector, first + 4);
  query(names.fragment_selector, first + 8);
  query(names.car_make, car_make);
}

// Both editions 0042A720..0042AD12.
__declspec(noinline) std::uint32_t __cdecl
finish_race_car_model_0042a720(std::uint8_t *view, ClassModelRequest *) {
  auto *const model = pace_slot(view, 4);
  background_field<std::uint32_t>(view, 0x310) = 0;
  background_field<std::uint32_t>(view, 0x308) = 0;
  auto *const table = pace_table(model);
  background_field<std::uint32_t>(view, 0x30c) = 0;
  for (unsigned offset = 0x314; offset != 0x344; offset += 4)
    background_field<std::uint32_t>(view, offset) = 0;
  for (unsigned offset = 0x348; offset != 0x380; offset += 4)
    background_field<std::uint32_t>(view, offset) = 0;

  auto *const alternate = background_field<PaceGet>(table, 0x14)(model);
  if (!alternate)
    return 1;

  const auto &names = class_model_filename_data.race.alternate;
  const auto query = [&](const char *name, unsigned offset) {
    pace_query_or_clear(alternate, 0x24, name, pace_slot(view, offset));
  };
  query(names.backfire, 0x328);
  query(names.day_night, 0x32c);
  constexpr unsigned speeds[]{0x2fc, 0x2f8, 0x304, 0x300};
  for (unsigned i = 0; i != 4; ++i)
    query(names.wheel_speeds[i], speeds[i]);
  query(names.mirror_frame, 0x314);
  query(names.windshield, 0x31c);
  query(names.steering_wheel, 0x318);
  query(names.roof_flap_state, 0x324);
  query(names.roof_flaps, 0x320);
  constexpr unsigned damage[]{
      0x364, 0x358, 0x33c, 0x360, 0x344, 0x34c, 0x350, 0x354,
      0x338, 0x35c, 0x340, 0x36c, 0x370, 0x368, 0x330,
  };
  race_damage_queries(names.damage, damage, query);
  query(names.damage.animate_driver, 0x334);
  if (auto *const driver = pace_slot(view, 0x334))
    foreground_method<RaceScalar>(driver, 0)(driver, 1.0f);
  query(names.time, 0x334);

  // +0x0c holds the alternate pieces model, not the primary at +0x08.
  race_piece_queries(names.pieces, 0x374, 0x30c,
                     [&](const char *name, unsigned offset) {
                       auto &output = pace_slot(view, offset);
                       if (auto *const pieces = pace_slot(view, 0x0c))
                         pace_query_or_clear(pieces, 0x24, name, output);
                       else
                         output = nullptr;
                     });
  for (unsigned i = 0; i != 4; ++i)
    pace_query_or_clear(alternate, 0x1c, names.wheels[i],
                        pace_slot(view, 0x2e4 + 4 * i));
  pace_query_or_clear(alternate, 0x1c, names.head, pace_slot(view, 0x2f4));
  query(names.cockpit_view, 0x310);
  query(names.car_make, 0x308);
  return 1;
}
} // namespace

// Both editions 00429A80..0042A59C.
__declspec(safebuffers) __declspec(noinline) std::uint32_t __cdecl
initialize_race_car_model_00429a80(std::uint8_t *view, ClassModelRequest *request) {
  const auto &names = class_model_filename_data.race;
  auto &cockpit = pace_slot(view, 0x68);
  if (load_race_cockpit_0042a5a0(view, request) == 1) {
    race_query(cockpit, 0x1c, names.outside_mirror, pace_slot(view, 0x6c));
    race_query(cockpit, 0x1c, names.outside_gauges, pace_slot(view, 0x70));
    for (unsigned i = 0; i != 6; ++i)
      race_query(cockpit, 0x1c, names.cockpit_gauges[i],
                 pace_slot(view, 0x74 + 4 * i));
    race_query(cockpit, 0x24, names.gauges_enable, pace_slot(view, 0x8c));
    race_query(cockpit, 0x24, names.cockpit_mirror_frame, pace_slot(view, 0x90));
    race_gauge_lights(names.cockpit_gauge_lights, 0x44,
                      [&](const char *name, unsigned offset) {
                        race_query(cockpit, 0x24, name, pace_slot(view, offset));
                      });
    auto *const object = cockpit;
    auto *const table = pace_table(object);
    pace_slot(view, 0x5c) = nullptr;
    auto &rear_view = pace_slot(view, 0x94);
    if (background_field<PaceQuery>(table, 0x2c)(
            object, names.cockpit_rear_view, &rear_view) != 1)
      rear_view = nullptr;
  } else {
    cockpit = nullptr;
    pace_slot(view, 0x6c) = nullptr;
    pace_slot(view, 0x70) = nullptr;
  }

  if (load_pace_shadow_004296b0(view, request) == 0 ||
      load_race_pieces_0042a660(view, request) == 0)
    return 0;
  char filename[0x108];
  if (build_class_model_filename_00428680(request, filename, 0x105) != 1)
    return 0;
  auto &model = pace_slot(view, 4);
  if (load_selected_series_model_004287a0(&model, filename) != 1)
    return 0;

  auto *const initial_model = model;
  auto *const shadow = pace_slot(view, 0x10);
  foreground_method<PaceLink>(initial_model, 0x10)(initial_model, shadow);
  foreground_method<PaceLink>(initial_model, 0x18)(initial_model, nullptr);
  pace_query_or_clear(initial_model, 0x24, names.backfire, pace_slot(view, 0x60));

  const auto query = [&](const char *name, unsigned offset) {
    pace_query_or_clear(model, 0x24, name, pace_slot(view, offset));
  };
  query(names.day_night, 0x30);
  constexpr unsigned speeds[]{0x2bc, 0x2b8, 0x2c4, 0x2c0};
  for (unsigned i = 0; i != 4; ++i)
    race_query(model, 0x24, names.wheel_speeds[i], pace_slot(view, speeds[i]));
  race_query(model, 0x24, names.mirror_frame, pace_slot(view, 0x24));
  race_gauge_lights(names.gauge_lights, 0x34, query);

  auto *const windshield_model = model;
  pace_slot(view, 0x5c) = nullptr;
  pace_slot(view, 0x64) = nullptr;
  auto &windshield_slot = pace_slot(view, 0x2c);
  pace_query_or_clear(windshield_model, 0x24, names.windshield, windshield_slot);
  auto *const material_model = model;
  auto *const windshield = windshield_slot;
  auto *const material_table = pace_table(material_model);
  // CRT slot 334 initializes this canonical four-word value in each arena.
  background_field<const void *>(view, 0x1c) = race_windshield_value;
  background_field<RaceMaterial>(material_table, 0x34)(
      material_model, windshield, race_windshield_value, 1);
  pace_query_or_clear(material_model, 0x24, names.steering_wheel,
                      pace_slot(view, 0x28));
  query(names.roof_flap_state, 0x58);
  query(names.roof_flaps, 0x54);
  constexpr unsigned damage[]{
      0x98, 0x9c, 0xa0, 0xa4, 0xa8, 0xac, 0xb0, 0xb4,
      0xb8, 0xbc, 0xc0, 0xc4, 0xc8, 0xcc, 0xd0,
  };
  race_damage_queries(names.damage, damage, query);
  query(names.damage.animate_driver, 0xe0);
  if (auto *const driver = pace_slot(view, 0xe0))
    foreground_method<RaceScalar>(driver, 0)(driver, 1.0f);
  query(names.time, 0x2e0);
  race_piece_queries(names.pieces, 0xd4, 0x2dc,
                     [&](const char *name, unsigned offset) {
                       pace_query_or_clear(pace_slot(view, 8), 0x24, name,
                                           pace_slot(view, offset));
                     });

  for (unsigned i = 0; i != 4; ++i)
    race_query(model, 0x1c, names.wheels[i], pace_slot(view, 0xf0 + 8 * i));
  race_query(model, 0x1c, names.shifter, pace_slot(view, 0x110));

  // Capture the next receiver before publishing the preceding return. The
  // second pass uses all four captured objects (including the original RF).
  auto *const lf = pace_slot(view, 0xf0);
  auto *value = pace_wheel_value(lf);
  auto *const rf = pace_slot(view, 0xf8);
  pace_slot(view, 0x2a8) = value;
  value = pace_wheel_value(rf);
  auto *const lr = pace_slot(view, 0x100);
  pace_slot(view, 0x2ac) = value;
  value = pace_wheel_value(lr);
  auto *const rr = pace_slot(view, 0x108);
  pace_slot(view, 0x2b0) = value;
  pace_slot(view, 0x2b4) = pace_wheel_value(rr);

  value = pace_wheel_value(lf);
  const auto rf_get = foreground_method<PaceGet>(rf, 0x18);
  pace_slot(view, 0x2c8) = value;
  pace_slot(view, 0x2cc) = rf_get(rf);
  pace_slot(view, 0x2d0) = pace_wheel_value(lr);
  value = pace_wheel_value(rr);
  auto *const paint_model = model;
  pace_slot(view, 0x2d4) = value;
  for (unsigned offset = 0xf4; offset != 0x114; offset += 8)
    background_field<std::uint32_t>(view, offset) = 0;

  auto &paint = pace_slot(view, 0xe4);
  race_query(paint_model, 0x28, names.paint, paint);
  pace_query_or_clear(pace_slot(view, 8), 0x28, names.pieces_paint,
                      pace_slot(view, 0xe8));
  pace_query_or_clear(model, 0x2c, names.rear_view, pace_slot(view, 0xec));
  capture(paint, &pace_slot(view, 0x18));

  for (unsigned i = 0; i != 4; ++i)
    pace_vector(pace_slot(view, 0xf0 + 8 * i), view + 0x22c + 12 * i);
  for (unsigned i = 0; i != 4; ++i)
    pace_components(pace_slot(view, 0xf0 + 8 * i), view + 0x25c + 12 * i);
  pace_vector(pace_slot(view, 0x110), view + 0x1b0);

  auto *const arm_model = model;
  auto *const arm_table = pace_table(arm_model);
  background_field<std::uint32_t>(view, 0x1bc) = 0x3db851ec;
  auto &left_arm = pace_slot(view, 0x114);
  if (background_field<PaceQuery>(arm_table, 0x1c)(
          arm_model, names.arms[0], &left_arm) != 1)
    left_arm = nullptr;
  for (unsigned i = 1; i != 4; ++i)
    pace_query_or_clear(model, 0x1c, names.arms[i], pace_slot(view, 0x114 + 4 * i));
  if (auto *const arm = left_arm)
    pace_vector(arm, view + 0x18c);

  for (unsigned i = 0; i != 5; ++i)
    race_query(model, 0x1c, names.gauges[i], pace_slot(view, 0x124 + 4 * i));
  race_query(model, 0x1c, names.voltage, pace_slot(view, 0x138));
  auto &steer = pace_slot(view, 0x13c);
  race_query(model, 0x1c, names.steer, steer);
  for (unsigned i = 0; i != 6; ++i)
    pace_components(pace_slot(view, 0x124 + 4 * i), view + 0x144 + 12 * i);
  pace_vector(steer, view + 0x198);
  pace_components(steer, view + 0x1a4);

  auto &head = pace_slot(view, 0x140);
  race_query(model, 0x1c, names.head, head);
  pace_vector(head, view + 0x1c0);
  race_query(model, 0x24, names.cockpit_view, pace_slot(view, 0x20));

  float scratch;
  const auto axes = [](void *object, void *x, void *y, void *z) {
    foreground_method<PaceComponents>(object, 0x10)(object, x, y, z);
  };
  axes(steer, view + 0x28c, view + 0x290, &scratch);
  if (auto *const elbow = pace_slot(view, 0x11c))
    axes(elbow, view + 0x294, view + 0x298, &scratch);
  if (auto *const elbow = pace_slot(view, 0x120))
    axes(elbow, view + 0x29c, view + 0x2a0, &scratch);
  axes(pace_slot(view, 0x110), view + 0x2a4, &scratch, &scratch);
  query(names.car_make, 0x2d8);

  finish_race_car_model_0042a720(view, request);
  return 1;
}

// 0042AE00. Photo load results do not change the texture result.
__declspec(noinline) std::uint32_t __cdecl
initialize_class_resources_0042ae00() {
  const std::int32_t total = static_cast<std::uint8_t>(mode()) != 0
                                 ? 1
                                 : (total_physical() > 0x06000000u ? 8 : 4);
  auto &count = background_field<std::int32_t>(resource_slots, 0);
  count = total;
  const auto step = 8 / total;
  bool loaded = true;
  std::int32_t index = 0;
  do {
    const auto *const paint_name = paint_names[index];
    auto *const paint =
        paint_name ? load_series_texture_00428590(paint_name) : nullptr;
    background_field<void *>(paint_textures, index * 4u) = paint;
    if (!paint)
      loaded = false;
    const auto *const crew_name = crew_names[index];
    auto *const crew =
        crew_name ? load_series_texture_00428590(crew_name) : nullptr;
    background_field<void *>(crew_textures, index * 4u) = crew;
    if (!crew)
      loaded = false;
    index += step;
  } while (index < count);

  if (enter_selected_series_directory()) {
    for (const auto &map : damage_maps) {
      auto &slot = background_field<ClassPhoto *>(resource_slots, map.offset);
      load_photo(map.name, const_cast<ClassPhoto **>(&slot));
    }
    if (loaded)
      return 1;
  } else {
    for (const auto &map : damage_maps)
      background_field<ClassPhoto *>(resource_slots, map.offset) = nullptr;
  }
  nr2003::core::background_detail::release_class_resources(
      paint_textures, crew_textures, resource_slots);
  count = 0;
  return 0;
}

// 0042AD40. A failed class load takes the retry limit from the last prior
// allowed class.
void __cdecl initialize_session_track_models_0042ad40(void *result, void *) {
  auto &loaded = *static_cast<volatile std::uint32_t *>(result);
  for (std::int32_t car_class = 0; car_class != 5; ++car_class) {
    if (!class_allowed(car_class, -1))
      continue;
    (void)class_slot_count_00427a30(
        car_class); // Stock reads the count but starts with one slot.
    std::int32_t limit = 1;
    for (std::int32_t slot_index = 0; slot_index < limit; ++slot_index) {
      if (initialize_class_view_0042b030(car_class, slot_index) != 0)
        continue;
      for (auto prior_slot = slot_index; prior_slot > 0;)
        release_class_view_0042b0c0(car_class, --prior_slot);
      for (std::int32_t prior_class = 0; prior_class < car_class;
           ++prior_class) {
        if (!class_allowed(prior_class, -1))
          continue;
        limit = class_slot_count_00427a30(prior_class);
        for (std::int32_t prior_slot = 0; prior_slot < limit; ++prior_slot)
          release_class_view_0042b0c0(prior_class, prior_slot);
      }
      loaded = 0;
    }
  }
  loaded = initialize_class_resources_0042ae00() != 0;
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

// server.exe 00525020..00525376.
std::uint32_t __cdecl initialize_track_models_00525020() {
#else
namespace nr::physics {

// NR2003.exe 00536160..00536162.
std::int32_t __thiscall PitLaneMap::count_00536160() {
  return *reinterpret_cast<volatile std::int32_t *>(&value_00);
}

// NR2003.exe 00525510..00525866.
std::uint32_t __cdecl initialize_track_models_00525510() {
#endif
  bool first = false, second = false;
#if defined(NR2003_SERVER_FOREGROUND)
  const auto count = *reinterpret_cast<const volatile std::int32_t *>(pit_map);
#else
  const auto count = pit_lane_map_00bdbd98.count_00536160();
#endif
  auto index =
      static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1u);
  while (index >= 0) {
#if defined(NR2003_SERVER_FOREGROUND)
    const auto *segment = reinterpret_cast<PitLaneSegment *>(
        pit_map + offsetof(PitLaneMap, segments) +
        static_cast<std::uint32_t>(index) * sizeof(PitLaneSegment));
#else
    const auto *segment = pit_lane_map_00bdbd98.segment_00536260(index);
#endif
    if (*reinterpret_cast<const volatile std::uint8_t *>(segment->unknown_08) ==
        0)
      first = true;
    else
      second = true;
    index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) - 1u);
  }
  release_models();
  if (static_cast<std::uint8_t>(mode()) != 0)
    return 1;
  if (change_directory(home_directory()) == 0)
    return 1;
  if (change_directory(model_directory) == 0)
    return 1;

  auto *group = model_groups;
  for (index = 0; index < nr::physics::track_model_group_count_0040ecf0();
       ++index, group += 0x370) {
    const auto *name = group_names[index];
    initialize_group(group, name);
  }
  group = model_groups;
  // Each bank reuses its own capture slot across groups.
  void *volatile temporary[2];
  for (index = 0; index < nr::physics::track_model_group_count_0040ecf0();
       ++index, group += 0x370) {
    for (unsigned entry = 0; entry < 48; ++entry) {
      slot(group + 0x11A + entry * 4).value = nullptr;
      slot(group + 0x44 + entry * 4).value = nullptr;
    }
    if (first && *reinterpret_cast<volatile std::uint8_t *>(group) != 0 &&
        load_resource(reinterpret_cast<const char *>(group),
                      &slot(group + 0x40).value, 0, 0) == 1)
      initialize_bank(group, 0x40, 0x104, first_time_key, first_paint_key,
                      temporary[0]);
    if (second &&
        *reinterpret_cast<volatile std::uint8_t *>(group + 0x20) != 0 &&
        load_resource(reinterpret_cast<const char *>(group + 0x20),
                      &slot(group + 0x116).value, 0, 0) == 1)
      initialize_bank(group, 0x116, 0x1DA, second_time_key, second_paint_key,
                      temporary[1]);
  }
  return 1;
}
}
