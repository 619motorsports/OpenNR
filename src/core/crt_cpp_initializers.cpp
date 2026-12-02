#include "../graphics/startup_graphics_options.h"
#include "../menus/audio_backend_two.h"
#include "../menus/audio_buffer_layout.h"
#include "../menus/audio_channel_reconcile.h"
#include "../menus/audio_object_allocate.h"
#include "../menus/audio_root.h"
#include "../menus/audio_startup.h"
#include "../menus/lap_time_class_crt.h"
#include "../menus/sound_resource_startup.h"
#include "../network/adapter_ipv4.h"
#include "../network/discovery_target_profile.h"
#include "../network/driving_view_configuration.h"
#include "../network/loopback.h"
#include "../network/recording_playback_reset.h"
#include "../network/rts_ring.h"
#include "../network/session_result_native_construction.h"
#include "../network/socket_packets.h"
#include "../network/socket_startup.h"
#include "../physics/coefficient_loader.h"
#include "../physics/model_damage_input.h"
#include "../physics/model_wear.h"
#include "../physics/pit_lane_query.h"
#include "../physics/rts_profile_default_set.h"
#include "../physics/track_model_group_profile.h"
#include "../runtime/rts.h"
#include "../runtime/rts_startup.h"
#include "core/profile_cstring_exports.h"
#include "crt_startup.h"
#include "crt_strings.h"
#include "game_main.h"
#include "game_main_values.h"
#include "game_server_configuration.h"
#include "game_server_lobby.h"
#include "game_server_phase_service.h"
#include "game_server_session_control.h"
#include "game_server_status_packets.h"
#include "game_server_track_geometry.h"
#include "game_server_track_initialize.h"
#include "game_server_view_selection.h"
#include "game_session_lifecycle.h"
#include "interface_startup.h"
#include "main_player_control_flags.h"
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
#include "../physics/track_initialization.h"
#include "native_protocol_strings.h"
#include "network/worker_packet_protocol_dependencies.h"
#else
#include "session_model_geometry.h"
#endif
#include "player_directory.h"
#include "profile_series.h"
#include "season_profile_fields.h"
#include "server_native_view_strings.h"
#include "server_startup_data.h"
#include "task_clock.h"
#include "task_scheduler.h"
#include "vehicle_state_startup.h"
#include "x87_integer.h"

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <windows.h>

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
namespace nr2003::server {
void __cdecl delete_no_track_object_00401cf0(void *);
extern core::TaskScheduler task_scheduler_00f711c4;
extern std::int32_t active_value_00b8e1d4;
extern const double game_expiration_threshold_006e94b0;
extern volatile std::int32_t race_service_percent_00750b2c;
extern volatile std::uint32_t scene_replay_render_mode_0074e3bc;
extern volatile std::uint8_t client_driver_notices_enabled_0075132a;
extern volatile std::uint8_t sound_dispatch_enabled_00731a3a;
extern float startup_scalar_0074b754, startup_scalar_0074b758;
volatile std::uint8_t &__cdecl watchdog_profile_value_00754a88();
volatile std::uint8_t &__cdecl foreground_priority_profile_value_00754a89();
std::uint32_t __fastcall translate_layout_text_005f9240(void *, void *,
                                                        std::uint32_t,
                                                        std::uint16_t *,
                                                        std::uint32_t);
struct StartupModel;
struct StartupLapRecords;
StartupModel *__cdecl model_interface_005385c0();
std::int32_t __thiscall lap_count_00543ed0(const StartupLapRecords *,
                                           std::int32_t);
std::uint8_t *__cdecl snapshot_model_damage_00567140(std::int32_t);
struct StartupSession;
StartupSession *__cdecl server_session_interface_005385d0();
std::uint32_t __fastcall query_session_lane_0053b1b0(StartupSession *, void *,
                                                     std::uint32_t);
std::uint32_t __fastcall mark_session_lane_0053b060(StartupSession *, void *,
                                                    std::uint32_t);
std::int32_t __cdecl race_mode_005094c0();
long double __cdecl race_clock_00509530();
bool __cdecl next_enabled_model_004f5a80(void **);
long double __cdecl penalty_track_length_st0() __asm__(
    "?track_length_0051692a@server@nr2003@@YAMXZ");
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
std::int32_t __cdecl server_session_laps_00509510();
struct StartupTrackRules;
struct TrackRuleMethods;
extern const TrackRuleMethods track_rule_methods_006ebcf8;
struct StartupFlagTimer;
using TrackRuleClock = long double(__thiscall *)(StartupFlagTimer *);
extern TrackRuleClock const startup_flag_timer_methods_006ebcf0[1];
StartupTrackRules *__cdecl track_session_rules_00415210();
long double __cdecl track_pair_forward_wrap_005168ba(std::uint32_t,
                                                     std::uint32_t);
} // namespace nr2003::server
#else
namespace nr2003::menus {
std::uint32_t __fastcall translate_layout_text_005f9730(void *, void *,
                                                        std::uint32_t,
                                                        std::uint16_t *,
                                                        std::uint32_t);
}
namespace nr2003::core {
long double __cdecl
penalty_race_clock_st0() __asm__("?model_time_00509a20@physics@nr@@YAXXZ");
long double __cdecl
penalty_track_length_st0() __asm__("?track_length_00516e1a@physics@nr@@YAMXZ");
long double __cdecl
track_pair_forward_wrap_x87(std::uint32_t, std::uint32_t) __asm__(
    "?track_pair_forward_wrap_00516daa@core@nr2003@@YAXII@Z");
std::int32_t __thiscall read_cut_course_lap_count(
    const nr::physics::ModelLapRecords *,
    std::int32_t) __asm__("?lap_count_005443c0@ModelLapRecords@physics@nr@@"
                          "QAEHH@Z");
} // namespace nr2003::core
#endif

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64);

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#define CRT_IMAGE(main, server) server
#else
#define CRT_IMAGE(main, server) main
#endif

#define CRT_NAMESPACE CRT_IMAGE(nr2003::core, nr2003::server)

namespace nr2003::menus {
void __cdecl pure_call_006c4ac0();
}
namespace nr2003::server {
void __cdecl pure_call_006c45d0();
}
namespace nr2003::session_stage {
struct StageMethods;
}
namespace CRT_NAMESPACE {
const void *CRT_IMAGE(player_last_name_methods_006ef568,
                      player_last_name_methods_006ee568)();
const void *CRT_IMAGE(network_string_methods_006f69d8,
                      network_string_methods_006f59d8)();
const void *CRT_IMAGE(network_string_methods_006f036c,
                      network_string_methods_006ef36c)();
const void *CRT_IMAGE(network_string_methods_006f0d3c,
                      network_string_methods_006efd3c)();
std::uint8_t *__cdecl get_track_model_rules_00413e20();
void __thiscall apply_timed_rule_amount_004205d0(unsigned char *, std::uint32_t,
                                                 float);
void __thiscall apply_timed_rule_amount_00420960(unsigned char *, std::uint32_t,
                                                 float);
void __thiscall update_timed_rule_lane_00420680(unsigned char *, std::int32_t,
                                                std::uint32_t);
void __thiscall update_timed_rule_lane_00420a10(unsigned char *, std::int32_t,
                                                std::uint32_t);
void *__fastcall CRT_IMAGE(construct_vehicle_setup_00557cb0,
                           construct_vehicle_setup_005577c0)(void *);
std::int32_t __fastcall select_checkpoint_0041c9c0(void *, void *,
                                                   std::int32_t);
} // namespace CRT_NAMESPACE

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
extern "C" void __fastcall
server_season_destroy_005cf7e2(nr2003::core::SeriesProfileValue *, void *);
extern "C" void __fastcall
server_season_initialize_005cf7d6(nr2003::core::SeriesProfileValue *, void *,
                                  std::int32_t, const char *, const char *,
                                  const char *, std::int32_t, std::int32_t);
extern "C" void __fastcall
server_season_uninitialize_005cf7d0(nr2003::core::SeriesProfileValue *, void *);
extern "C" void __fastcall
server_construct_profile_005cf812(nr2003::core::SeriesProfileValue *, void *,
                                  std::int32_t, const char *, const char *,
                                  const char *, std::int32_t, std::int32_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_construct_profile_005cf812@32=??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z")
namespace nr2003::server {
struct StartupInterface86ae78;
extern StartupInterface86ae78 *volatile startup_slot_00bdfebc;
extern void *selected_model_0075fba8;
extern std::uint8_t audio_spatial_selection_00747491[1];
extern std::uint8_t audio_spatial_fade_00747490;
extern float audio_forced_read_ahead_007474a0;
extern nr2003::menus::ModelSoundSettings model_sound_settings_0074d974;
volatile std::uint32_t last_race_type_0073aab8 = 6;
volatile std::uint8_t replay_editor_show_std_strings_007400a5 = 1;
volatile std::uint8_t replay_editor_show_std_stamps_007400a6 = 1;
const void *startup_integer_methods();
const void *startup_bool_methods();
const void *startup_float_methods();
const void *startup_name_methods();
const void *startup_long_name_methods();
const void *startup_race_name_methods_006f1418();
const void *track_ini_profile_methods_006eea4c();
const void *startup_inner_loop_methods_006ec758();
extern volatile std::uint32_t session_window_mode_0072b328;
extern const std::uint16_t *volatile crt_ctype_0075c2c0;
extern volatile std::int32_t crt_character_width_0075c4cc;
int __cdecl crt_classify_006cb68b(int, int);

// Server 00401670 tail-jumps to 00401680.
void __cdecl start_selected_model_00401670() {
  selected_model_0075fba8 = nullptr;
}
} // namespace nr2003::server
#else
namespace nr2003::menus {
extern std::uint8_t audio_spatial_selection_00748429[1];
extern std::uint8_t replace_missing_bitmaps_00f72934;
} // namespace nr2003::menus
namespace nr::physics {
extern volatile std::uint32_t scene_replay_render_mode_0074f354;
}
namespace nr2003::core {
extern void *season_name_profile_table_006ec8a4[13];
extern std::uint8_t server_boss_commands_disabled_0074eea1;
extern volatile std::uint8_t client_driver_notices_enabled_007522c2;
extern volatile std::uint8_t task_adjust_foreground_priority_00755a21;
volatile std::uint32_t last_race_type_0073bab8 = 6;
volatile std::uint8_t replay_editor_show_std_strings_0074103d = 1;
volatile std::uint8_t replay_editor_show_std_stamps_0074103e = 1;
const void *startup_race_name_methods_006f2418();
SeriesProfileValue *__fastcall
construct_profile_005cfd02(SeriesProfileValue *, void *, std::int32_t,
                           const char *, const char *, const char *,
                           std::int32_t, std::int32_t);
} // namespace nr2003::core
#endif

using nr::physics::RtsProfileDefaultSet;
extern "C" RtsProfileDefaultSet *__fastcall
construct_player_defaults(RtsProfileDefaultSet *, void *);
extern "C" void __fastcall destroy_player_defaults(RtsProfileDefaultSet *,
                                                   void *);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@construct_player_defaults@8=??0cProfileDefaultSet@@QAE@XZ")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@destroy_player_defaults@8=??1cProfileDefaultSet@@UAE@XZ")

namespace CRT_NAMESPACE {
namespace {
struct PlayerOptionRow {
  nr2003::core::StartupProfile kind;
  std::uint32_t record, destination, seed;
};

template <unsigned Slot> constexpr PlayerOptionRow player_option_row{};
} // namespace
} // namespace CRT_NAMESPACE

#define CRT_DECLARE(scope, name, result)                                       \
  namespace scope {                                                            \
  result __cdecl name();                                                       \
  }

#define CRT_NULL(slot)
#define CRT_NATIVE(slot, main, main_result, server, server_result)             \
  CRT_DECLARE(CRT_NAMESPACE, CRT_IMAGE(main, server),                          \
              CRT_IMAGE(main_result, server_result))
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#define CRT_SERVER_VEHICLE_STATE(slot, entry, data, name, methods, text)       \
  namespace nr2003::server {                                                   \
  extern const std::uint32_t vehicle_state_methods_##methods[18];              \
  char vehicle_state_name_##name[] = text;                                     \
  }
#else
#define CRT_SERVER_VEHICLE_STATE(slot, entry, data, name, methods, text)
#endif
// The Main and Server entries can live in different source namespaces.
#define CRT_BOUND(slot, main_scope, main, main_result, server_scope, server,   \
                  server_result)                                               \
  CRT_DECLARE(CRT_IMAGE(main_scope, server_scope), CRT_IMAGE(main, server),    \
              CRT_IMAGE(main_result, server_result))
#define CRT_DIVIDE(slot, destination, numerator, denominator)
#define CRT_MULTIPLY(slot, destination, left, right)
#define CRT_STORES(slot, main, server, type, a, b, c, d)
#define CRT_STORES_ORDERED(slot, main, server, type, order, a, b, c, d)
#define CRT_FIXED_POOL(slot, main, server, main_data, server_data, bytes,      \
                       stride, layout)
#define CRT_PUBLISH_FIXED_POOL(slot, main, server, main_owner, server_owner)
#define CRT_ATOMIC_REFERENCE(slot, main, server)
#define CRT_SETUP_RECORD(slot, main, server, main_record, server_record, kind)
#define CRT_PROFILE(slot, main, server, kind, main_data, server_data, count,   \
                    main_guard, server_guard, bit)
#define CRT_PLAYER_OPTION(slot, main, server, kind, main_record,               \
                          server_record, main_value, server_value, initial,    \
                          section, key, description, ...)                      \
  namespace CRT_NAMESPACE {                                                    \
  namespace {                                                                  \
  template <>                                                                  \
  constexpr PlayerOptionRow player_option_row<slot>{                           \
      nr2003::core::StartupProfile::kind,                                      \
      CRT_IMAGE(main_record, server_record),                                   \
      CRT_IMAGE(main_value, server_value), initial};                           \
  }                                                                            \
  }
#define CRT_PROFILE_OPTION(slot, main, server, kind, main_record,              \
                           server_record, main_value, server_value, initial,   \
                           file, section, key, description, ...)
#define CRT_NETWORK_STRING(slot, main, server, width, main_record,             \
                           server_record, main_value, server_value, file,      \
                           save, section, key, description, ...)
#define CRT_CAPACITY_DEFAULT(slot, main, server, main_set, server_set,         \
                             main_value, server_value, main_profile,           \
                             server_profile)
#define CRT_SERVER_FLOAT(slot, main_scope, main, result, server, server_data,  \
                         count)                                                \
  CRT_IMAGE(CRT_DECLARE(main_scope, main, result), )
#define CRT_SHARED_SCOPES(slot, ...)
#define CRT_ROOT_SCALES(slot, input, root, first, second, radicand, midpoint,  \
                        multiplier, numerator, factor, scale)
#define CRT_TRACK_BANK(slot, main, server, outer, inner, span, depth, front,   \
                       rear, ...)
#include "crt_initializer_rows.inc"
#undef CRT_NULL
#undef CRT_NATIVE
#undef CRT_SERVER_VEHICLE_STATE
#undef CRT_BOUND
#undef CRT_DIVIDE
#undef CRT_MULTIPLY
#undef CRT_STORES
#undef CRT_STORES_ORDERED
#undef CRT_FIXED_POOL
#undef CRT_PUBLISH_FIXED_POOL
#undef CRT_ATOMIC_REFERENCE
#undef CRT_SETUP_RECORD
#undef CRT_PROFILE
#undef CRT_PLAYER_OPTION
#undef CRT_PROFILE_OPTION
#undef CRT_NETWORK_STRING
#undef CRT_CAPACITY_DEFAULT
#undef CRT_SERVER_FLOAT
#undef CRT_SHARED_SCOPES
#undef CRT_ROOT_SCALES
#undef CRT_TRACK_BANK
#undef CRT_DECLARE

namespace CRT_NAMESPACE {
using Initializer = void(__cdecl *)();
std::int32_t __cdecl CRT_IMAGE(register_exit_006c4f40,
                               register_exit_006c4a50)(Initializer);

extern unsigned char CRT_IMAGE(main_zero_state_00761000,
                               server_zero_state_00760000)[0x84f000];

// These first scalar cells are file-backed zeroes before the loader-zero tail.
constexpr auto early_address = CRT_IMAGE(0x00760b30u, 0x0075fba0u);
constexpr auto zero_address = CRT_IMAGE(0x00761000u, 0x00760000u);

std::uint32_t CRT_IMAGE(player_records_sim_mode_00734450,
                        player_records_sim_mode_00733450) = 1;
std::uint32_t CRT_IMAGE(last_black_box_0073474c,
                        last_black_box_0073374c) = 0xffffffffu;
volatile std::uint8_t CRT_IMAGE(autohelp_enabled_0073b458,
                                autohelp_enabled_0073a458) = 1;
char CRT_IMAGE(selected_player_profile_0073b6b0,
               selected_player_profile_0073a6b0)[0x405] = "The__Player";
char CRT_IMAGE(replay_editor_bitmap_extension_00740ff8,
               replay_editor_bitmap_extension_00740060)[16] = "bmp";
char CRT_IMAGE(replay_editor_sound_extension_00741008,
               replay_editor_sound_extension_00740070)[16] = "wav";
volatile std::uint8_t CRT_IMAGE(import_textures_with_compression_0073da2a,
                                import_textures_with_compression_0073ca92) = 1;
volatile float CRT_IMAGE(opponent_manager_offset_x_0073da30,
                         opponent_manager_offset_x_0073ca98) =
    __builtin_bit_cast(float, 0xbf333333u);
volatile float CRT_IMAGE(opponent_manager_offset_y_0073da34,
                         opponent_manager_offset_y_0073ca9c) =
    __builtin_bit_cast(float, 0x4059999au);
volatile std::uint32_t CRT_IMAGE(options_menu_last_option_0073e358,
                                 options_menu_last_option_0073d3c0) = 2;
volatile std::uint8_t CRT_IMAGE(save_textures_with_compression_0074078e,
                                save_textures_with_compression_0073f7f6) = 1;
volatile std::uint32_t CRT_IMAGE(replay_standings_module_0074253c,
                                 replay_standings_module_007415a4) = 7;
volatile std::uint32_t
    CRT_IMAGE(max_grabs_per_update_w_track_view_00742868,
              max_grabs_per_update_w_track_view_007418d0) = 4;
volatile std::uint32_t CRT_IMAGE(auto_leave_timeout_00746b1c,
                                 auto_leave_timeout_00745b84) = 180;
volatile std::uint8_t CRT_IMAGE(combine_dirty_regions_0075651c,
                                combine_dirty_regions_00755584) = 1;

// The Sierra rating limits share one writable, file-backed DWORD bank.
constexpr auto rating_limits_address = CRT_IMAGE(0x007358b8u, 0x007348b8u);
std::uint32_t CRT_IMAGE(rating_limits_007358b8, rating_limits_007348b8)[9]{
    0, 10, 0, 10, 0, 10, 0, 10, 1};
constexpr auto connection_defaults_address =
    CRT_IMAGE(0x0074daeau, 0x0074cb52u);
std::uint8_t CRT_IMAGE(connection_defaults_0074daea,
                       connection_defaults_0074cb52)[2]{1, 1};
constexpr auto telemetry_masks_address = CRT_IMAGE(0x0074daecu, 0x0074cb54u);
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
std::uint32_t telemetry_masks_0074daec[3]{1, 8, 0};
#endif
extern volatile std::uint32_t CRT_IMAGE(renderer_gamma_0072c860,
                                        renderer_gamma_0072b860);
extern volatile std::uint8_t CRT_IMAGE(renderer_gamma_enabled_0072c864,
                                       renderer_gamma_enabled_0072b864);
extern volatile float CRT_IMAGE(cockpit_look_smoothing_0074eb94,
                                cockpit_look_smoothing_0074dbfc);
extern volatile float CRT_IMAGE(cockpit_look_dead_zone_0074eb98,
                                cockpit_look_dead_zone_0074dc00);
constexpr auto sound_options_address = CRT_IMAGE(0x0072d82cu, 0x0072c82cu);
constexpr auto relative_volumes_address = CRT_IMAGE(0x0072d88cu, 0x0072c88cu);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
extern volatile std::uint8_t input_automatic_shift_0072b5e8;
extern volatile std::uint8_t low_speed_steering_ratio_enabled_0074ba08;
extern volatile std::uint8_t braking_help_0072c58e, traction_help_0072c58f;
extern volatile std::uint8_t racing_line_0072c593, stability_control_0072c594;
extern std::uint8_t sequences_enabled_0072c590,
    menu_animations_enabled_0072c591;
extern volatile std::uint8_t graphics_effects_0072b7f8[5],
    graphics_particles_0072b808[6];
extern volatile std::uint8_t graphics_lighting_0072b85c[2],
    graphics_shadow_cockpit_0072b865;
extern std::uint8_t auxiliary_first_flags_0072b818[4];
extern volatile std::uint32_t graphics_detail_0072b820[7],
    graphics_opponent_counts_0072b854[2];
extern volatile std::uint32_t graphics_shadow_options_0072b868[5];
extern volatile float graphics_track_specular_0072b87c[3];
const void *__cdecl read_graphics_session_004552c0();

static_assert(offsetof(SoundOptions, in_car_chat) == 0x5c);
SoundOptions sound_options_0072c82c{{3,  1,  100, 100, 75, 75, 75, 75,
                                     75, 75, 75,  75,  75, 75, 75, 75,
                                     75, 75, 75,  75,  8,  2,  2},
                                    1};
#endif
constexpr auto tire_sound_defaults_address =
    CRT_IMAGE(0x0074ca08u, 0x0074ba70u);
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
volatile float tire_sound_defaults_0074ca08[32]{
    1.2f,  1.0f,  1.0f,     1.2f,      1.3f,      1.66f,    50000.0f, 3.0f,
    3.0f,  3.0f,  20000.0f, 500000.0f, 500000.0f, 20000.0f, 0.7f,     0.7f,
    0.7f,  0.0f,  4.0f,     2.0f,      2.0f,      1.0f,     1.0f,     22.0f,
    22.0f, 22.0f, 1.0f,     0.1f,      0.1f,      0.5f,     6000.0f,  30000.0f};
#endif
extern unsigned char
    CRT_IMAGE(main_zero_prefix_00760b30,
              server_zero_prefix_0075fba0)[zero_address - early_address];

#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
// Main 00734368 selects from the 26 pointers at 00734300.
using TrackBankOrder =
    track_initial_detail::TrackBankOrder<main_zero_state_00761000,
                                         0x008b0c40 - 0x00761000>;
TrackInitialBankDirectory track_initial_banks_00734368{
    TrackBankOrder::records, TrackBankOrder::count, 0xffff};
#endif

namespace {

template <std::uint32_t Address> struct ScalarHome {
  static_assert(Address % sizeof(float) == 0 && Address >= early_address);

  static volatile float &value() {
    if constexpr (Address < zero_address)
      return *reinterpret_cast<volatile float *>(
          CRT_IMAGE(main_zero_prefix_00760b30, server_zero_prefix_0075fba0) +
          (Address - early_address));
    else {
      auto *owner =
          CRT_IMAGE(main_zero_state_00761000, server_zero_state_00760000);
      return *reinterpret_cast<volatile float *>(owner +
                                                 (Address - zero_address));
    }
  }
};

template <std::uint32_t Address, class Word, Word A, Word B, Word C, Word D,
          unsigned Order = 0x3210>
void __cdecl initialize_four_cells() {
  static_assert(Address >= zero_address && Address % alignof(Word) == 0);
  auto *const owner =
      CRT_IMAGE(main_zero_state_00761000, server_zero_state_00760000);
  auto *const cells =
      reinterpret_cast<volatile Word *>(owner + (Address - zero_address));
  cells[(Order >> 0) & 0xf] = A;
  cells[(Order >> 4) & 0xf] = B;
  cells[(Order >> 8) & 0xf] = C;
  cells[(Order >> 12) & 0xf] = D;
}

enum class PoolLayout { Head, HeadAndTail };
struct PoolMetadata {
  unsigned char *begin;
  std::uint32_t size;
  std::uint32_t stride;
};
struct [[gnu::packed, gnu::may_alias]] FreeLink {
  unsigned char *next;
};
static_assert(sizeof(PoolMetadata) == 12 && sizeof(FreeLink) == 4);

template <std::uint32_t Address, std::uint32_t Alignment = 4>
unsigned char *startup_zero_storage() {
  static_assert(Address % Alignment == 0 && Address >= zero_address &&
                Address < zero_address + 0x84f000);
  return CRT_IMAGE(main_zero_state_00761000, server_zero_state_00760000) +
         (Address - zero_address);
}

// Main 006ECE48/006ECE80; Server 006EBE48/006EBE80.
template <class T> struct [[gnu::packed, gnu::may_alias]] StartupRecordField {
  T value;
};

template <class T>
volatile StartupRecordField<T> &startup_record_field(unsigned char *receiver,
                                                     std::uint32_t offset = 0) {
  return *reinterpret_cast<volatile StartupRecordField<T> *>(receiver + offset);
}

template <class T>
void store_startup_record(unsigned char *receiver, std::uint32_t offset,
                          T value) {
  startup_record_field<T>(receiver, offset).value = value;
}

enum class SetupRecordKind { Vehicle, PackedSlots };
template <std::uint32_t Address, SetupRecordKind Kind>
void __cdecl initialize_setup_record() {
  constexpr unsigned size = Kind == SetupRecordKind::Vehicle ? 0xefdu : 0x3f0u;
  static_assert(Address + size <= zero_address + 0x84f000);
  auto *const record = startup_zero_storage<Address, 1>();
  if constexpr (Kind == SetupRecordKind::Vehicle) {
    CRT_IMAGE(construct_vehicle_setup_00557cb0,
              construct_vehicle_setup_005577c0)(record);
  } else {
    // Main 00535910 / Server 00535420 leave the top 14 flags in each slot.
    store_startup_record(record, 0x3e8, 0u);
    store_startup_record(record, 0x3ec, 0u);
    for (unsigned offset = 0; offset != 0x3e8; offset += 8) {
      const auto flags =
          startup_record_field<std::uint32_t>(record, offset).value;
      store_startup_record<std::uint8_t>(record, offset + 4, 0x1f);
      store_startup_record<std::uint8_t>(record, offset + 5, 0xff);
      store_startup_record(record, offset, flags & 0xfffc0000u);
      store_startup_record<std::uint16_t>(record, offset + 6, 0);
    }
  }
}

template <class T>
T load_startup_record(const unsigned char *receiver, std::uint32_t offset = 0) {
  const auto address = reinterpret_cast<std::uintptr_t>(receiver) + offset;
  return reinterpret_cast<const volatile StartupRecordField<T> *>(address)
      ->value;
}

using EnvironmentAction = void(__thiscall *)(unsigned char *);
using EnvironmentIndexAction = void(__thiscall *)(unsigned char *,
                                                  std::uint32_t);
using EnvironmentTime = long double(__thiscall *)(unsigned char *);
using EnvironmentStatus = std::int32_t(__thiscall *)(unsigned char *);

template <std::uint32_t Identity>
void __thiscall environment_empty_action(unsigned char *) {}

template <std::uint32_t Identity>
void __thiscall environment_empty_index_action(unsigned char *, std::uint32_t) {
}

constexpr auto background_config_address = CRT_IMAGE(0x00c0692au, 0x00c0599au);

std::uint32_t background_session_index() {
  return load_startup_record<std::uint32_t>(
      startup_zero_storage<CRT_IMAGE(0x00c067d8, 0x00c05848)>());
}

const unsigned char *background_session_row() {
  if (background_session_index() == 0xffffffffu)
    return nullptr;
  const auto base = reinterpret_cast<std::uintptr_t>(
      startup_zero_storage<background_config_address, 1>());
  return reinterpret_cast<const unsigned char *>(
      base + 0x6b + 8 * background_session_index());
}

std::int32_t background_session_stage() {
  return load_startup_record<std::int32_t>(
      startup_zero_storage<CRT_IMAGE(0x00c067e0, 0x00c05850)>());
}

std::int32_t background_session_kind() {
  // The native getter reads the signed word through null for index -1.
  return load_startup_record<std::int16_t>(background_session_row());
}

// 0041B420 -> 005672D0/00566DE0 -> 0055A760/0055A270.
long double __thiscall environment_clock_0041b420(unsigned char *) {
  return load_startup_record<double>(
      startup_zero_storage<CRT_IMAGE(0x00c067e4, 0x00c05854)>());
}

constexpr EnvironmentTime environment_timer_methods[]{
    environment_clock_0041b420};

bool timer_not_set(const unsigned char *timer) {
  return load_startup_record<std::uint32_t>(timer, 4) == 0 &&
         load_startup_record<std::uint32_t>(timer, 8) == 0xbff00000;
}

void reset_environment_timer(unsigned char *timer) {
  store_startup_record<std::uint32_t>(timer, 4, 0);
  store_startup_record<std::uint32_t>(timer, 8, 0xbff00000);
}

long double read_environment_timer(unsigned char *timer) {
  return load_startup_record<const EnvironmentTime *>(timer)[0](timer);
}

// Keep the ordered x87 comparison and the second live clock read.
unsigned short
compare_environment_time(long double now,
                         const volatile StartupRecordField<double> &deadline) {
  unsigned short status;
  __asm__ volatile("fcompl %2; fnstsw %%ax"
                   : "=a"(status)
                   : "t"(now), "m"(deadline)
                   : "st");
  return status;
}

long double remaining_environment_time(unsigned char *timer) {
  const auto now = read_environment_timer(timer);
  return load_startup_record<double>(timer, 4) - now;
}

constexpr StartupRecordField<double> environment_zero{0.0};

bool environment_timer_expired(unsigned char *timer) {
  if (timer_not_set(timer))
    return false;
  if ((compare_environment_time(read_environment_timer(timer),
                                startup_record_field<double>(timer, 4)) &
       0x4100) == 0)
    return true;
  return (compare_environment_time(remaining_environment_time(timer),
                                   environment_zero) &
          0x4400) == 0x4000;
}

// 0041AC70 copies the six flagger-action cells through the 00412C60 provider.
void __thiscall environment_bind_actions_0041ac70(unsigned char *receiver) {
  const auto *const source =
      startup_zero_storage<CRT_IMAGE(0x00769668, 0x007686d8)>();
  for (unsigned i = 0; i != 6; ++i)
    store_startup_record(receiver, 0x3b + 4 * i,
                         load_startup_record<std::uint32_t>(source, 4 * i));
}

// 0053DA60/0053D570, including the operations of their two base initializers.
void __thiscall environment_begin(unsigned char *receiver) {
  constexpr unsigned base_words[]{0x14, 0x18, 0x1c, 0x20, 4, 8, 0xc, 0x10};
  for (auto offset : base_words)
    store_startup_record<std::uint32_t>(receiver, offset, 0);
  store_startup_record<std::uint16_t>(receiver, 0x2c, 0);
  const auto first_action = load_startup_record<std::int32_t>(receiver, 0x3b);
  store_startup_record<std::uint32_t>(receiver, 8, 0x3fe00000);
  store_startup_record<std::uint16_t>(receiver, 0x36, 0);
  store_startup_record<std::uint16_t>(receiver, 0x38, 0);
  store_startup_record(receiver, 0x97, static_cast<float>(first_action));
  store_startup_record<std::uint8_t>(receiver, 0x3a, 0);
  store_startup_record<std::uint32_t>(receiver, 4, 0);
  reset_environment_timer(receiver + 0x8b);
  store_startup_record<std::uint32_t>(receiver, 4, 0x9999999a);
  store_startup_record<std::uint32_t>(receiver, 8, 0x3fb99999);
  for (unsigned i = 0; i != 12; ++i)
    reset_environment_timer(receiver + 0x9b + 0xc * i);
  reset_environment_timer(receiver + 0x12b);
  for (unsigned i = 0; i != 12; ++i)
    store_startup_record<std::uint32_t>(receiver, 0x137 + 4 * i, 0);
}

void __thiscall environment_update_0041ac90(unsigned char *receiver) {
  const auto now = environment_clock_0041b420(nullptr);
  const auto next = now + load_startup_record<double>(receiver, 4);
  store_startup_record(receiver, 0xc, static_cast<double>(next));
  auto *const timer = receiver + 0xbf;
  if (environment_timer_expired(timer)) {
    const auto flags = load_startup_record<std::uint16_t>(receiver, 0x36);
    reset_environment_timer(timer);
    store_startup_record<std::uint16_t>(receiver, 0x36, (flags & ~8u) | 4u);
  }

  const auto previous = load_startup_record<std::uint16_t>(receiver, 0x2c);
  if (previous != load_startup_record<std::uint16_t>(receiver, 0x36)) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    auto *const peer = reinterpret_cast<unsigned char *>(startup_slot_00bdfebc);
#else
    auto *const peer =
        load_startup_record<unsigned char *>(startup_interface_slot_00be0e4c);
#endif
    using Notify =
        void(__thiscall *)(unsigned char *, unsigned char *, unsigned char *);
    const auto *methods = load_startup_record<const unsigned char *>(peer);
    load_startup_record<Notify>(methods, 0x2c)(peer, receiver + 0x2c,
                                               receiver + 0x36);
  }
  store_startup_record(receiver, 0x2c,
                       load_startup_record<std::uint16_t>(receiver, 0x36));
}

// 0053CF70/0053CA80. Their post-timer candidate provider (0053C610/0053C120)
// returns -1 unconditionally, so the indexed receiver branch is unreachable.
void __thiscall environment_check(unsigned char *receiver) {
  if (background_session_stage() >= 4 && background_session_kind() == 7)
    (void)compare_environment_time(environment_timer_expired(receiver + 0x8b),
                                   environment_zero);
}

long double read_environment_countdown(unsigned char *timer) {
  if (timer_not_set(timer))
    return -1.0L;
  if ((compare_environment_time(read_environment_timer(timer),
                                startup_record_field<double>(timer, 4)) &
       0x4100) == 0)
    return 0.0L;
  return remaining_environment_time(timer);
}

// 0041AD30 with its stage-selected fallback at 0053DD60/0053D870.
long double __thiscall environment_countdown_0041ad30(unsigned char *receiver) {
  if (background_session_kind() == 5 && background_session_stage() == 5 &&
      timer_not_set(receiver + 0xd7))
    return read_environment_countdown(receiver + 0xcb);
  switch (background_session_stage()) {
  case 1:
    return read_environment_countdown(receiver + 0x9b);
  case 2:
    return read_environment_countdown(receiver + 0xb3);
  case 4:
    return read_environment_countdown(receiver + 0xcb);
  case 5:
    return read_environment_countdown(receiver + 0xd7);
  case 6:
    return read_environment_countdown(receiver + 0xe3);
  default:
    return -1.0L;
  }
}

std::int32_t __thiscall environment_status_0041adb0(unsigned char *receiver) {
  const auto flags = load_startup_record<std::uint16_t>(receiver, 0x36);
  if (flags & 0x10)
    return 2;
  return (flags & 8) != 0 ||
         (load_startup_record<std::uint8_t>(receiver, 0x37) & 1) != 0;
}

struct EnvironmentMethods {
  EnvironmentAction bind, idle, begin, end;
  EnvironmentIndexAction index[4];
  EnvironmentAction update, idle_update;
  EnvironmentIndexAction idle_index;
  EnvironmentAction check;
  EnvironmentTime countdown;
  EnvironmentStatus status;
};
static_assert(offsetof(EnvironmentMethods, countdown) == 0x30 &&
              offsetof(EnvironmentMethods, status) == 0x34 &&
              sizeof(EnvironmentMethods) == 0x38);

constexpr EnvironmentMethods environment_methods{
    environment_bind_actions_0041ac70,
    environment_empty_action<0x0041b3f0>,
    environment_begin,
    environment_empty_action<CRT_IMAGE(0x0053cea0, 0x0053c9b0)>,
    {environment_empty_index_action<0x0041b370>,
     environment_empty_index_action<0x0041b380>,
     environment_empty_index_action<0x0041b390>,
     environment_empty_index_action<0x0041b3a0>},
    environment_update_0041ac90,
    environment_empty_action<0x0041b3c0>,
    environment_empty_index_action<0x0041b3d0>,
    environment_check,
    environment_countdown_0041ad30,
    environment_status_0041adb0,
};

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
template <unsigned Slot, std::uint32_t Address, auto &Name, auto &Methods>
void __cdecl initialize_server_vehicle_state() {
  using State = nr2003::core::VehicleStateStartupWords;
  static_assert(Slot >= 30 && Slot <= 71);
  static_assert(Address >= early_address && Address % alignof(State) == 0);
  unsigned char *storage;
  if constexpr (Address < zero_address) {
    static_assert(Address + sizeof(State) <= zero_address);
    storage = server_zero_prefix_0075fba0 + (Address - early_address);
  } else {
    static_assert(Address + sizeof(State) <=
                  zero_address + sizeof(server_zero_state_00760000));
    storage = startup_zero_storage<Address>();
  }
  auto &state = *reinterpret_cast<State *>(storage);
  state.name = Name;
  state.identifier = Slot - 26;
  state.methods = Methods;
}
#endif

// Each native empty scope has its own callback address.
template <std::uint32_t Identity> void __cdecl finish_empty_scope() {}

template <std::uint32_t Address, std::uint32_t Callback> struct SharedScope {
  static void start() {
    auto &guard = *static_cast<volatile unsigned char *>(
        startup_zero_storage<Address, 1>());
    const auto prior = guard;
    if (!(prior & 1))
      guard = prior | 1;
    CRT_IMAGE(register_exit_006c4f40,
              register_exit_006c4a50)(finish_empty_scope<Callback>);
  }
};

using Scope_00f9f5a5 = SharedScope<CRT_IMAGE(0x00f9f5a5, 0x00f9e615),
                                   CRT_IMAGE(0x004d8010, 0x004d7e30)>;
using Scope_00f9f8d8 = SharedScope<CRT_IMAGE(0x00f9f8d8, 0x00f9e938),
                                   CRT_IMAGE(0x004d76e0, 0x004d7500)>;
using Scope_00f9f8d9 = SharedScope<CRT_IMAGE(0x00f9f8d9, 0x00f9e939),
                                   CRT_IMAGE(0x004d76d0, 0x004d74f0)>;
using Scope_00fa0959 = SharedScope<CRT_IMAGE(0x00fa0959, 0x00f9f9b9),
                                   CRT_IMAGE(0x004caaf0, 0x004ca910)>;
using Scope_00fa095a = SharedScope<CRT_IMAGE(0x00fa095a, 0x00f9f9ba),
                                   CRT_IMAGE(0x004caae0, 0x004ca900)>;
using Scope_00fa095b = SharedScope<CRT_IMAGE(0x00fa095b, 0x00f9f9bb),
                                   CRT_IMAGE(0x004caad0, 0x004ca8f0)>;
using Scope_00fa0982 = SharedScope<CRT_IMAGE(0x00fa0982, 0x00f9f9e2),
                                   CRT_IMAGE(0x004bce60, 0x004bcdc0)>;
using Scope_00fa0983 = SharedScope<CRT_IMAGE(0x00fa0983, 0x00f9f9e3),
                                   CRT_IMAGE(0x004bce50, 0x004bcdb0)>;
using Scope_00fa0f36 = SharedScope<CRT_IMAGE(0x00fa0f36, 0x00f9ff96),
                                   CRT_IMAGE(0x004b3e00, 0x004b3d60)>;
using Scope_00fa0f37 = SharedScope<CRT_IMAGE(0x00fa0f37, 0x00f9ff97),
                                   CRT_IMAGE(0x004b3df0, 0x004b3d50)>;
using Scope_00fa16c9 = SharedScope<CRT_IMAGE(0x00fa16c9, 0x00fa0729),
                                   CRT_IMAGE(0x004a77c0, 0x004a7720)>;
using Scope_00fa16ca = SharedScope<CRT_IMAGE(0x00fa16ca, 0x00fa072a),
                                   CRT_IMAGE(0x004a77b0, 0x004a7710)>;
using Scope_00fa16cb = SharedScope<CRT_IMAGE(0x00fa16cb, 0x00fa072b),
                                   CRT_IMAGE(0x004a77a0, 0x004a7700)>;
using Scope_00fa16cc = SharedScope<CRT_IMAGE(0x00fa16cc, 0x00fa072c),
                                   CRT_IMAGE(0x004a7790, 0x004a76f0)>;
using Scope_00fa16cd = SharedScope<CRT_IMAGE(0x00fa16cd, 0x00fa072d),
                                   CRT_IMAGE(0x004a7780, 0x004a76e0)>;
using Scope_00fa16ce = SharedScope<CRT_IMAGE(0x00fa16ce, 0x00fa072e),
                                   CRT_IMAGE(0x004a7770, 0x004a76d0)>;
using Scope_00fa16cf = SharedScope<CRT_IMAGE(0x00fa16cf, 0x00fa072f),
                                   CRT_IMAGE(0x004a7760, 0x004a76c0)>;
using Scope_00fa16d0 = SharedScope<CRT_IMAGE(0x00fa16d0, 0x00fa0730),
                                   CRT_IMAGE(0x004a7750, 0x004a76b0)>;
using Scope_00fa16d1 = SharedScope<CRT_IMAGE(0x00fa16d1, 0x00fa0731),
                                   CRT_IMAGE(0x004a7740, 0x004a76a0)>;
using Scope_00fa16d2 = SharedScope<CRT_IMAGE(0x00fa16d2, 0x00fa0732),
                                   CRT_IMAGE(0x004a7730, 0x004a7690)>;
using Scope_00fa1d75 = SharedScope<CRT_IMAGE(0x00fa1d75, 0x00fa0dd5),
                                   CRT_IMAGE(0x0049cd90, 0x0049ccf0)>;
using Scope_00fa1d76 = SharedScope<CRT_IMAGE(0x00fa1d76, 0x00fa0dd6),
                                   CRT_IMAGE(0x0049cd80, 0x0049cce0)>;
using Scope_00fa1dde = SharedScope<CRT_IMAGE(0x00fa1dde, 0x00fa0e3e),
                                   CRT_IMAGE(0x004837b0, 0x00483780)>;
using Scope_00fa246e = SharedScope<CRT_IMAGE(0x00fa246e, 0x00fa14ce),
                                   CRT_IMAGE(0x00472d00, 0x00472cd0)>;
using Scope_00fa2856 = SharedScope<CRT_IMAGE(0x00fa2856, 0x00fa18b6),
                                   CRT_IMAGE(0x0045b8d0, 0x0045b8d0)>;
using Scope_00fa2857 = SharedScope<CRT_IMAGE(0x00fa2857, 0x00fa18b7),
                                   CRT_IMAGE(0x0045b8c0, 0x0045b8c0)>;
using Scope_00fa2858 = SharedScope<CRT_IMAGE(0x00fa2858, 0x00fa18b8),
                                   CRT_IMAGE(0x0045b8b0, 0x0045b8b0)>;
using Scope_00fa28c0 = SharedScope<CRT_IMAGE(0x00fa28c0, 0x00fa1920),
                                   CRT_IMAGE(0x00439c30, 0x00439c30)>;
using Scope_00fa9c39 = SharedScope<CRT_IMAGE(0x00fa9c39, 0x00fa8c99),
                                   CRT_IMAGE(0x00592650, 0x00592160)>;
using Scope_00fa9c3a = SharedScope<CRT_IMAGE(0x00fa9c3a, 0x00fa8c9a),
                                   CRT_IMAGE(0x00592640, 0x00592150)>;
using Scope_00fa9c3b = SharedScope<CRT_IMAGE(0x00fa9c3b, 0x00fa8c9b),
                                   CRT_IMAGE(0x00592630, 0x00592140)>;
using Scope_00fa9d4f = SharedScope<CRT_IMAGE(0x00fa9d4f, 0x00fa8daf),
                                   CRT_IMAGE(0x00519d20, 0x00519830)>;
using Scope_00fae5d8 = SharedScope<CRT_IMAGE(0x00fae5d8, 0x00fad638),
                                   CRT_IMAGE(0x005ee020, 0x005edb30)>;
using Scope_00fae604 = SharedScope<CRT_IMAGE(0x00fae604, 0x00fad664),
                                   CRT_IMAGE(0x005e49d0, 0x005e44e0)>;
using Scope_00fae79e = SharedScope<CRT_IMAGE(0x00fae79e, 0x00fad7fe),
                                   CRT_IMAGE(0x00609870, 0x00609380)>;
using Scope_00fae8d7 = SharedScope<CRT_IMAGE(0x00fae8d7, 0x00fad937),
                                   CRT_IMAGE(0x005facf0, 0x005fa800)>;
using Scope_00fae90f = SharedScope<CRT_IMAGE(0x00fae90f, 0x00fad96f),
                                   CRT_IMAGE(0x00635380, 0x00634e90)>;
using Scope_00fafcb8 = SharedScope<CRT_IMAGE(0x00fafcb8, 0x00faed18),
                                   CRT_IMAGE(0x006da096, 0x006d9ba6)>;

template <unsigned Slot, class... Scopes>
void __cdecl initialize_shared_scopes() {
  (Scopes::start(), ...);
}

template <std::uint32_t Pool, std::uint32_t Data, std::uint32_t Size,
          std::uint32_t Stride, PoolLayout Layout>
void __cdecl initialize_fixed_pool() {
  static_assert(Stride >= sizeof(FreeLink) && Size != 0 && Size % Stride == 0);
  constexpr auto pointer_count = Layout == PoolLayout::Head ? 1u : 2u;
  auto *const descriptor = startup_zero_storage<Pool>();
  auto *const first_and_last =
      reinterpret_cast<unsigned char *volatile *>(descriptor);
  auto &pool = *reinterpret_cast<volatile PoolMetadata *>(descriptor +
                                                          4 * pointer_count);
  auto *const begin = startup_zero_storage<Data>();
  auto *const end = begin + Size;
  pool.begin = begin;
  pool.size = Size;
  pool.stride = Stride;

  auto *cursor = begin;
  auto stride = Stride;
  do {
    reinterpret_cast<volatile FreeLink *>(cursor)->next = cursor + stride;
    stride = pool.stride;
    cursor += stride;
  } while (cursor < end);
  auto *const last = cursor - stride;
  reinterpret_cast<volatile FreeLink *>(last)->next = nullptr;
  first_and_last[0] = pool.begin;
  if constexpr (Layout == PoolLayout::HeadAndTail)
    first_and_last[1] = last;
  CRT_IMAGE(register_exit_006c4f40,
            register_exit_006c4a50)(finish_empty_scope<Pool>);
}

template <std::uint32_t Destination, std::uint32_t Pool>
void __cdecl publish_fixed_pool() {
  *reinterpret_cast<unsigned char *volatile *>(
      startup_zero_storage<Destination>()) = startup_zero_storage<Pool>();
}

struct AtomicReference {
  using Delete = void *(__thiscall *)(AtomicReference *, unsigned);
  const Delete *methods;
  volatile LONG count;
};
static_assert(sizeof(AtomicReference) == 8);

template <std::uint32_t Address> void __cdecl finish_atomic_reference() {
  AtomicReference *reference;
  if constexpr (Address % alignof(AtomicReference *) == 0) {
    reference = *reinterpret_cast<AtomicReference *volatile *>(
        startup_zero_storage<Address>());
  } else {
    reference = startup_record_field<AtomicReference *>(
                    startup_zero_storage<Address, 1>())
                    .value;
  }
  if (reference && InterlockedDecrement(&reference->count) <= 0)
    reference->methods[0](reference, 1);
}

template <std::uint32_t Address> void __cdecl initialize_atomic_reference() {
  if constexpr (Address % alignof(AtomicReference *) == 0) {
    *reinterpret_cast<AtomicReference *volatile *>(
        startup_zero_storage<Address>()) = nullptr;
  } else {
    store_startup_record<AtomicReference *>(startup_zero_storage<Address, 1>(),
                                            0, nullptr);
  }
  CRT_IMAGE(register_exit_006c4f40,
            register_exit_006c4a50)(finish_atomic_reference<Address>);
}

using nr2003::core::ProfileStartupWords;
using nr2003::core::SeriesProfileValue;
using nr2003::core::StartupProfile;

template <StartupProfile Kind> const void *profile_methods() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  if constexpr (Kind == StartupProfile::Integer)
    return startup_integer_methods();
  if constexpr (Kind == StartupProfile::Boolean)
    return startup_bool_methods();
  if constexpr (Kind == StartupProfile::Float)
    return startup_float_methods();
  if constexpr (Kind == StartupProfile::Name)
    return startup_name_methods();
  if constexpr (Kind == StartupProfile::LongName)
    return startup_long_name_methods();
  if constexpr (Kind == StartupProfile::RaceName)
    return startup_race_name_methods_006f1418();
#else
  if constexpr (Kind == StartupProfile::Integer)
    return integer_profile_table_006ec710;
  if constexpr (Kind == StartupProfile::Boolean)
    return nr2003::graphics::bool_profile_table_006ed680;
  if constexpr (Kind == StartupProfile::Float)
    return nr::physics::float_profile_table_006ed6e8;
  if constexpr (Kind == StartupProfile::Name)
    return name_profile_table_006ef59c;
  if constexpr (Kind == StartupProfile::LongName)
    return season_name_profile_table_006ec8a4;
  if constexpr (Kind == StartupProfile::RaceName)
    return startup_race_name_methods_006f2418();
#endif
}

template <StartupProfile Kind, std::uint32_t Records, std::size_t Count,
          std::uint32_t Guard = 0, std::uint8_t Bit = 0>
struct StaticProfileBank {
  static constexpr auto stride = Kind == StartupProfile::LongName ? 0x226u
                                 : Kind == StartupProfile::Name
                                     ? sizeof(nr2003::core::SeriesNameProfile)
                                     : 0x2eu;

  static unsigned char *records() {
    static_assert(Records + Count * stride <= zero_address + 0x84f000);
    return startup_zero_storage<Records, 1>();
  }

  static void __cdecl start() {
    const auto *const table = profile_methods<Kind>();
    auto *const slots = records();
    for (std::size_t i = 0; i < Count; ++i) {
      auto &fields =
          *reinterpret_cast<ProfileStartupWords *>(slots + i * stride);
      if constexpr (Count == 1)
        fields.table = table;
      nr2003::core::clear_profile_startup_fields(fields);
      if constexpr (Count != 1)
        fields.table = table;
    }
    CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(finish);
  }

  static void __cdecl finish() {
    if constexpr (Guard != 0) {
      auto &guard = *static_cast<volatile unsigned char *>(
          startup_zero_storage<Guard, 1>());
      const auto prior = guard;
      if (prior & Bit)
        return;
      guard = prior | Bit;
    }
    auto *const slots = records();
    for (std::size_t i = Count; i != 0; --i) {
      auto *const profile =
          reinterpret_cast<SeriesProfileValue *>(slots + (i - 1) * stride);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
      ::server_season_destroy_005cf7e2(profile, nullptr);
#else
      profile->destroy_005cfcd2();
#endif
    }
  }
};

using nr2003::core::SeriesIntegerProfile;
using nr2003::graphics::ProfileSingleValueBool;

enum class ProfileLoad { Value, FeatureWord, DestinationHighByte };

template <std::uint32_t Address, std::uint32_t Guard = 0, std::uint8_t Mask = 0>
void __cdecl finish_configured_profile() {
  static_assert((Guard == 0) == (Mask == 0));
  if constexpr (Guard != 0) {
    auto &guard =
        *static_cast<volatile std::uint8_t *>(startup_zero_storage<Guard, 1>());
    const auto prior = guard;
    if (prior & Mask)
      return;
    guard = prior | Mask;
  }
  auto &value = *reinterpret_cast<SeriesProfileValue *>(
      startup_zero_storage<Address, 1>());
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  ::server_season_destroy_005cf7e2(&value, nullptr);
#else
  value.destroy_005cfcd2();
#endif
}

template <std::uint32_t Address, ProfileLoad Load = ProfileLoad::Value,
          int ValueOption = 2, int DefaultOption = ValueOption,
          std::uint32_t Guard = 0, std::uint8_t Mask = 0, class Integer>
std::int32_t start_configured_profile(volatile Integer &destination, int file,
                                      const char *section, const char *key,
                                      const char *description) {
  constexpr bool boolean = std::is_same_v<Integer, std::uint8_t>;
  using Profile =
      std::conditional_t<boolean, ProfileSingleValueBool, SeriesIntegerProfile>;
  using Value = std::conditional_t<boolean, std::uint8_t, std::uint32_t>;
  auto *const profile =
      reinterpret_cast<volatile Profile *>(startup_zero_storage<Address, 1>());
  CRT_IMAGE(construct_profile_005cfd02, ::server_construct_profile_005cf812)(
      const_cast<SeriesProfileValue *>(&profile->value), nullptr, file, section,
      key, description, ValueOption, DefaultOption);
  auto *const live =
      reinterpret_cast<Value *>(const_cast<Integer *>(&destination));
  if constexpr (Load != ProfileLoad::Value) {
    static_assert(boolean);
    const auto *const flags =
        Load == ProfileLoad::FeatureWord
            ? CRT_IMAGE(auxiliary_first_flags_0072c818,
                        auxiliary_first_flags_0072b818)
            : live - 1; // rtg_ST_on binds AH of the shared rating flag DWORD.
    const auto word =
        reinterpret_cast<const volatile StartupRecordField<std::uint32_t> *>(
            flags)
            ->value;
    profile->destination = live;
    const auto high_byte = static_cast<Value>((word >> 8) & 0xffu);
    profile->default_value = high_byte;
    profile->parsed_value = high_byte;
  } else {
    const Value value = destination;
    profile->destination = live;
    profile->default_value = value;
    if constexpr (boolean)
      profile->parsed_value = value;
    else
      profile->current_value = value;
  }
  const auto *methods = profile_methods<boolean ? StartupProfile::Boolean
                                                : StartupProfile::Integer>();
  profile->value.table = static_cast<void **>(const_cast<void *>(methods));
  return CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      finish_configured_profile<Address, Guard, Mask>);
}

template <std::uint32_t Destination, class Value>
volatile Value &socket_profile_default() {
  constexpr auto offset = Destination - CRT_IMAGE(0x0075316cu, 0x007521d4u);
  if constexpr (offset < 0x20) {
    static_assert(std::is_same_v<Value, std::uint32_t> && offset % 4 == 0);
    auto &packet = CRT_IMAGE(nr2003::network::packet_config_0075316c,
                             socket_defaults_007521d4.packets)[offset / 8];
    if constexpr (offset % 8 == 0)
      return reinterpret_cast<volatile Value &>(packet.count);
    else
      return packet.bytes;
  } else if constexpr (offset == 0x24) {
    static_assert(std::is_same_v<Value, std::uint32_t>);
    return reinterpret_cast<volatile Value &>(
        CRT_IMAGE(nr2003::network::hostname_timeout_00753190,
                  socket_defaults_007521d4.hostname_timeout));
  } else {
    static_assert(std::is_same_v<Value, std::uint8_t>);
    if constexpr (offset == 0x20)
      return CRT_IMAGE(nr2003::network::force_modem_0075318c,
                       socket_defaults_007521d4.force_modem);
    else if constexpr (offset == 0x28)
      return CRT_IMAGE(nr2003::network::receive_error_flag_00753194,
                       socket_defaults_007521d4.ignore_receive);
    else if constexpr (offset == 0x29)
      return CRT_IMAGE(nr2003::network::send_error_flag_00753195,
                       socket_defaults_007521d4.ignore_send);
    else {
      static_assert(offset == 0x2a);
      return CRT_IMAGE(nr2003::network::disable_winsock2_00753196,
                       socket_defaults_007521d4.disable_icmp);
    }
  }
}

template <std::uint32_t Destination, class Value, std::uint32_t Initial>
volatile Value &profile_option_value() {
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
  if constexpr (Destination == 0x0074ee88u)
    return *reinterpret_cast<volatile Value *>(
        server_session_switch_limit_0074ee88);
  else if constexpr (Destination == 0x0074ee8cu)
    return *reinterpret_cast<volatile Value *>(server_selection_wait_0074ee8c);
  else if constexpr (Destination == 0x0074ee90u)
    return *reinterpret_cast<volatile Value *>(server_duration_limit_0074ee90);
  else if constexpr (Destination == 0x0074ee94u)
    return *reinterpret_cast<volatile Value *>(server_slot_limit_0074ee94);
  else if constexpr (Destination == 0x0074ee98u)
    return *reinterpret_cast<volatile Value *>(server_selection_upper_0074ee98);
  else if constexpr (Destination == 0x0074ee9cu)
    return *reinterpret_cast<volatile Value *>(
        server_selection_threshold_0074ee9c);
  else if constexpr (Destination == 0x0074eea0u)
    return server_ready_blocked_0074eea0[0];
  else if constexpr (Destination == 0x0074eea1u)
    return server_boss_commands_disabled_0074eea1;
  else if constexpr (Destination == 0x00753e8cu)
    return reinterpret_cast<volatile Value &>(
        nr2003::network::loopback_server_frequency_00753e8c);
  else if constexpr (Destination == 0x00753e90u)
    return nr2003::network::loopback_server_packet_size_00753e90;
  else if constexpr (Destination == 0x00753e94u)
    return reinterpret_cast<volatile Value &>(
        nr2003::network::loopback_client_frequency_00753e94);
  else if constexpr (Destination == 0x00753e98u)
    return nr2003::network::loopback_client_packet_size_00753e98;
  else
#else
  if constexpr (Destination >= 0x0074def0u && Destination < 0x0074df0cu) {
    constexpr auto offset = Destination - 0x0074def0u;
    if constexpr (offset < 24) {
      static_assert(std::is_same_v<Value, std::uint32_t> && offset % 4 == 0);
      return server_launch_defaults_0074def0.limits[offset / 4];
    } else {
      static_assert(std::is_same_v<Value, std::uint8_t>);
      return server_launch_defaults_0074def0.flags[offset - 24];
    }
  } else if constexpr (Destination >= 0x00752ef4u &&
                       Destination < 0x00752f04u) {
    static_assert(std::is_same_v<Value, std::uint32_t> &&
                  Destination % sizeof(Value) == 0);
    return loopback_defaults_00752ef4[(Destination - 0x00752ef4u) /
                                      sizeof(Value)];
  } else if constexpr (Destination == 0x00752bc4u) {
    static_assert(std::is_same_v<Value, float> && Initial == 0x40800000u);
    return discovery_send_frequency_00752bc4;
  } else
#endif
      if constexpr (Destination == CRT_IMAGE(0x0072de1cu, 0x0072ce1cu)) {
    static_assert(std::is_same_v<Value, std::uint32_t> && Initial == 1);
    return CRT_IMAGE(nr2003::network::replay_driving_view_0072de1c,
                     replay_driving_view_0072ce1c);
  } else if constexpr (Destination == CRT_IMAGE(0x0072de20u, 0x0072ce20u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(nr2003::network::show_gear_and_speed_0072de20,
                     show_gear_and_speed_0072ce20);
  } else if constexpr (Destination == CRT_IMAGE(0x0072de21u, 0x0072ce21u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(nr2003::network::show_external_gauges_0072de21,
                     show_external_gauges_0072ce21);
  } else if constexpr (Destination == CRT_IMAGE(0x0072de22u, 0x0072ce22u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(nr2003::network::show_cockpit_in_mirror_0072de22,
                     show_cockpit_in_mirror_0072ce22);
  } else if constexpr (Destination == CRT_IMAGE(0x0072c5e8u, 0x0072b5e8u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(input_automatic_shift_0072c5e8,
                     input_automatic_shift_0072b5e8);
  } else if constexpr (Destination == CRT_IMAGE(0x0074c9a0u, 0x0074ba08u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(low_speed_steering_ratio_enabled_0074c9a0,
                     low_speed_steering_ratio_enabled_0074ba08);
  } else if constexpr (Destination == CRT_IMAGE(0x0072c860u, 0x0072b860u)) {
    static_assert(std::is_same_v<Value, std::uint32_t> && Initial == 100);
    return CRT_IMAGE(renderer_gamma_0072c860, renderer_gamma_0072b860);
  } else if constexpr (Destination == CRT_IMAGE(0x0072c864u, 0x0072b864u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(renderer_gamma_enabled_0072c864,
                     renderer_gamma_enabled_0072b864);
  } else if constexpr (Destination == CRT_IMAGE(0x0074eb94u, 0x0074dbfcu)) {
    static_assert(std::is_same_v<Value, float> && Initial == 0x3d638e39);
    return CRT_IMAGE(cockpit_look_smoothing_0074eb94,
                     cockpit_look_smoothing_0074dbfc);
  } else if constexpr (Destination == CRT_IMAGE(0x0074eb98u, 0x0074dc00u)) {
    static_assert(std::is_same_v<Value, float> && Initial == 0x3d4ccccd);
    return CRT_IMAGE(cockpit_look_dead_zone_0074eb98,
                     cockpit_look_dead_zone_0074dc00);
  } else if constexpr (Destination >= CRT_IMAGE(0x0075316cu, 0x007521d4u) &&
                       Destination <= CRT_IMAGE(0x00753196u, 0x007521feu)) {
    return socket_profile_default<Destination, Value>();
  } else if constexpr (Destination == CRT_IMAGE(0x00734450u, 0x00733450u)) {
    static_assert(std::is_same_v<Value, std::uint32_t> && Initial == 1);
    return CRT_IMAGE(player_records_sim_mode_00734450,
                     player_records_sim_mode_00733450);
  } else if constexpr (Destination == CRT_IMAGE(0x0073474cu, 0x0073374cu)) {
    static_assert(std::is_same_v<Value, std::uint32_t> &&
                  Initial == 0xffffffffu);
    return CRT_IMAGE(last_black_box_0073474c, last_black_box_0073374c);
  } else if constexpr (Destination == CRT_IMAGE(0x0073b458u, 0x0073a458u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(autohelp_enabled_0073b458, autohelp_enabled_0073a458);
  } else if constexpr (Destination == CRT_IMAGE(0x0073bab8u, 0x0073aab8u)) {
    static_assert(std::is_same_v<Value, std::uint32_t> && Initial == 6);
    return CRT_IMAGE(last_race_type_0073bab8, last_race_type_0073aab8);
  } else if constexpr (Destination == CRT_IMAGE(0x0073da2au, 0x0073ca92u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(import_textures_with_compression_0073da2a,
                     import_textures_with_compression_0073ca92);
  } else if constexpr (Destination == CRT_IMAGE(0x0073da30u, 0x0073ca98u)) {
    static_assert(std::is_same_v<Value, float> && Initial == 0xbf333333u);
    return CRT_IMAGE(opponent_manager_offset_x_0073da30,
                     opponent_manager_offset_x_0073ca98);
  } else if constexpr (Destination == CRT_IMAGE(0x0073da34u, 0x0073ca9cu)) {
    static_assert(std::is_same_v<Value, float> && Initial == 0x4059999au);
    return CRT_IMAGE(opponent_manager_offset_y_0073da34,
                     opponent_manager_offset_y_0073ca9c);
  } else if constexpr (Destination == CRT_IMAGE(0x0073e358u, 0x0073d3c0u)) {
    static_assert(std::is_same_v<Value, std::uint32_t> && Initial == 2);
    return CRT_IMAGE(options_menu_last_option_0073e358,
                     options_menu_last_option_0073d3c0);
  } else if constexpr (Destination == CRT_IMAGE(0x0074078eu, 0x0073f7f6u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(save_textures_with_compression_0074078e,
                     save_textures_with_compression_0073f7f6);
  } else if constexpr (Destination == CRT_IMAGE(0x0074103du, 0x007400a5u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(replay_editor_show_std_strings_0074103d,
                     replay_editor_show_std_strings_007400a5);
  } else if constexpr (Destination == CRT_IMAGE(0x0074103eu, 0x007400a6u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(replay_editor_show_std_stamps_0074103e,
                     replay_editor_show_std_stamps_007400a6);
  } else if constexpr (Destination == CRT_IMAGE(0x0074253cu, 0x007415a4u)) {
    static_assert(std::is_same_v<Value, std::uint32_t> && Initial == 7);
    return CRT_IMAGE(replay_standings_module_0074253c,
                     replay_standings_module_007415a4);
  } else if constexpr (Destination == CRT_IMAGE(0x00742868u, 0x007418d0u)) {
    static_assert(std::is_same_v<Value, std::uint32_t> && Initial == 4);
    return CRT_IMAGE(max_grabs_per_update_w_track_view_00742868,
                     max_grabs_per_update_w_track_view_007418d0);
  } else if constexpr (Destination == CRT_IMAGE(0x00746b1cu, 0x00745b84u)) {
    static_assert(std::is_same_v<Value, std::uint32_t> && Initial == 180);
    return CRT_IMAGE(auto_leave_timeout_00746b1c, auto_leave_timeout_00745b84);
  } else if constexpr (Destination == CRT_IMAGE(0x00b8f164u, 0x00b8e1d4u)) {
    static_assert(std::is_same_v<Value, std::uint32_t> && Initial == 0);
    return reinterpret_cast<volatile Value &>(
        CRT_IMAGE(game_main_value_00b8f164[0], active_value_00b8e1d4));
  } else if constexpr (Destination == CRT_IMAGE(0x0074c6ecu, 0x0074b754u)) {
    static_assert(std::is_same_v<Value, float> && Initial == 0x41200000u);
    return CRT_IMAGE(startup_scalar_0074c6ec, startup_scalar_0074b754);
  } else if constexpr (Destination == CRT_IMAGE(0x0074c6f0u, 0x0074b758u)) {
    static_assert(std::is_same_v<Value, float> && Initial == 0x41200000u);
    return CRT_IMAGE(startup_scalar_0074c6f0, startup_scalar_0074b758);
  } else if constexpr (Destination == CRT_IMAGE(0x0074f354u, 0x0074e3bcu)) {
    static_assert(std::is_same_v<Value, std::uint32_t> && Initial == 8);
    return CRT_IMAGE(nr::physics::scene_replay_render_mode_0074f354,
                     scene_replay_render_mode_0074e3bc);
  } else if constexpr (Destination == CRT_IMAGE(0x007522c2u, 0x0075132au)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(client_driver_notices_enabled_007522c2,
                     client_driver_notices_enabled_0075132a);
  } else if constexpr (Destination == CRT_IMAGE(0x00755a20u, 0x00754a88u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(task_watchdog_00755a20, watchdog_profile_value_00754a88());
  } else if constexpr (Destination == CRT_IMAGE(0x00755a21u, 0x00754a89u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(task_adjust_foreground_priority_00755a21,
                     foreground_priority_profile_value_00754a89());
  } else if constexpr (Destination == CRT_IMAGE(0x0075651cu, 0x00755584u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(combine_dirty_regions_0075651c,
                     combine_dirty_regions_00755584);
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
  } else if constexpr (Destination == 0x00f72934u) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 0);
    return nr2003::menus::replace_missing_bitmaps_00f72934;
#endif
  } else if constexpr (Destination >= rating_limits_address &&
                       Destination <
                           rating_limits_address +
                               sizeof(CRT_IMAGE(rating_limits_007358b8,
                                                rating_limits_007348b8))) {
    constexpr auto offset = Destination - rating_limits_address;
    static_assert(std::is_same_v<Value, std::uint32_t> &&
                  offset % sizeof(Value) == 0);
    return CRT_IMAGE(rating_limits_007358b8,
                     rating_limits_007348b8)[offset / sizeof(Value)];
  } else if constexpr (Destination >= zero_address) {
    static_assert(Initial == 0);
    return *reinterpret_cast<volatile Value *>(
        startup_zero_storage<Destination, alignof(Value)>());
  } else if constexpr (Destination >= connection_defaults_address &&
                       Destination < connection_defaults_address + 2) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(connection_defaults_0074daea,
                     connection_defaults_0074cb52)[Destination -
                                                   connection_defaults_address];
  } else if constexpr (Destination >= telemetry_masks_address &&
                       Destination < telemetry_masks_address + 12) {
    static_assert(std::is_same_v<Value, std::uint32_t> &&
                  (Destination - telemetry_masks_address) % 4 == 0);
    return CRT_IMAGE(
        telemetry_masks_0074daec,
        telemetry_masks_0074cb54)[(Destination - telemetry_masks_address) / 4];
  } else if constexpr (Destination >= relative_volumes_address &&
                       Destination <
                           relative_volumes_address + 7 * sizeof(float)) {
    constexpr auto offset = Destination - relative_volumes_address;
    static_assert(std::is_same_v<Value, float> && offset % sizeof(float) == 0);
    return CRT_IMAGE(nr2003::menus::audio_relative_volumes_0072d88c,
                     relative_volumes_0072c88c)[offset / sizeof(float)];
  } else if constexpr (Destination >= sound_options_address &&
                       Destination <= sound_options_address + 0x5c) {
    constexpr auto offset = Destination - sound_options_address;
    if constexpr (offset == 0x5c) {
      static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
      return CRT_IMAGE(nr2003::menus::radio_in_car_chat_0072d888,
                       sound_options_0072c82c.in_car_chat);
    } else {
      static_assert(std::is_same_v<Value, std::uint32_t> &&
                    offset % sizeof(Value) == 0);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
      return sound_options_0072c82c.values[offset / sizeof(Value)];
#else
      using namespace nr2003::menus;
      constexpr std::int32_t *values[]{
          &audio_option_device_0072d82c,
          &audio_option_mode_0072d830,
          &audio_option_volume_0072d834,
          nullptr,
          &audio_option_channel_volume_0072d83c,
          &audio_option_channel_volume_0072d840,
          &audio_option_channel_volume_0072d844,
          &audio_option_channel_volume_0072d848,
          &audio_option_channel_volume_0072d84c,
          &audio_option_channel_volume_0072d850,
          &audio_option_channel_volume_0072d854,
          &audio_option_channel_volume_0072d858,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          &audio_option_voices_0072d87c,
          &audio_option_selection_0072d880,
          &audio_option_flags_0072d884,
      };
      constexpr auto cell = values[offset / sizeof(Value)];
      static_assert(cell);
      return reinterpret_cast<volatile Value &>(*cell);
#endif
    }
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  } else if constexpr (Destination >= 0x0072b7f8u &&
                       Destination < 0x0072b7fdu) {
    return graphics_effects_0072b7f8[Destination - 0x0072b7f8u];
  } else if constexpr (Destination >= 0x0072b808u &&
                       Destination < 0x0072b80eu) {
    return graphics_particles_0072b808[Destination - 0x0072b808u];
  } else if constexpr (Destination >= 0x0072b818u &&
                       Destination < 0x0072b81cu) {
    return auxiliary_first_flags_0072b818[Destination - 0x0072b818u];
  } else if constexpr (Destination >= 0x0072b820u &&
                       Destination < 0x0072b83cu) {
    return graphics_detail_0072b820[(Destination - 0x0072b820u) / 4u];
  } else if constexpr (Destination >= 0x0072b854u &&
                       Destination < 0x0072b85cu) {
    return graphics_opponent_counts_0072b854[(Destination - 0x0072b854u) / 4u];
  } else if constexpr (Destination >= 0x0072b85cu &&
                       Destination < 0x0072b85eu) {
    return graphics_lighting_0072b85c[Destination - 0x0072b85cu];
  } else if constexpr (Destination == 0x0072b865u) {
    return graphics_shadow_cockpit_0072b865;
  } else if constexpr (Destination >= 0x0072b868u &&
                       Destination < 0x0072b87cu) {
    return graphics_shadow_options_0072b868[(Destination - 0x0072b868u) / 4u];
  } else if constexpr (Destination >= 0x0072b87cu &&
                       Destination < 0x0072b888u) {
    return graphics_track_specular_0072b87c[(Destination - 0x0072b87cu) / 4u];
  } else if constexpr (Destination == 0x0072c58eu) {
    return braking_help_0072c58e;
  } else if constexpr (Destination == 0x0072c58fu) {
    return traction_help_0072c58f;
  } else if constexpr (Destination == 0x0072c590u) {
    return sequences_enabled_0072c590;
  } else if constexpr (Destination == 0x0072c591u) {
    return menu_animations_enabled_0072c591;
  } else if constexpr (Destination == 0x0072c593u) {
    return racing_line_0072c593;
  } else if constexpr (Destination == 0x0072c594u) {
    return stability_control_0072c594;
#else
  } else if constexpr (Destination == 0x0072d58eu) {
    return braking_help_0072d58e;
  } else if constexpr (Destination == 0x0072d58fu) {
    return traction_help_0072d58f;
  } else if constexpr (Destination == 0x0072d593u) {
    return racing_line_0072d593;
  } else if constexpr (Destination == 0x0072d594u) {
    return stability_control_0072d594;
  } else if constexpr (Destination >= 0x0072c818u &&
                       Destination < 0x0072c81cu) {
    static_assert(std::is_same_v<Value, std::uint8_t>);
    return auxiliary_first_flags_0072c818[Destination - 0x0072c818u];
#endif
  } else if constexpr (Destination >= tire_sound_defaults_address &&
                       Destination <
                           tire_sound_defaults_address + 32 * sizeof(float)) {
    static_assert(std::is_same_v<Value, float> && Initial == 0 &&
                  Destination % sizeof(float) == 0);
    return CRT_IMAGE(
        tire_sound_defaults_0074ca08,
        tire_sound_state_0074ba6c)[(Destination - tire_sound_defaults_address) /
                                       sizeof(float) +
                                   CRT_IMAGE(0u, 1u)];
  } else if constexpr (Destination == CRT_IMAGE(0x00748428u, 0x00747490u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(nr2003::menus::audio_spatial_fade_00748428,
                     audio_spatial_fade_00747490);
  } else if constexpr (Destination == CRT_IMAGE(0x00748429u, 0x00747491u)) {
    static_assert(std::is_same_v<Value, std::uint8_t> && Initial == 1);
    return CRT_IMAGE(nr2003::menus::audio_spatial_selection_00748429,
                     audio_spatial_selection_00747491)[0];
  } else if constexpr (Destination == CRT_IMAGE(0x00748438u, 0x007474a0u)) {
    static_assert(std::is_same_v<Value, float> && Initial == 0x40400000u);
    return CRT_IMAGE(nr2003::menus::audio_forced_read_ahead_00748438,
                     audio_forced_read_ahead_007474a0);
  } else if constexpr (Destination >= CRT_IMAGE(0x0074e90cu, 0x0074d974u) &&
                       Destination < CRT_IMAGE(0x0074e928u, 0x0074d990u)) {
    constexpr auto offset = Destination - CRT_IMAGE(0x0074e90cu, 0x0074d974u);
    auto &settings = CRT_IMAGE(nr2003::menus::model_sound_settings_0074e90c,
                               model_sound_settings_0074d974);
    if constexpr (offset == 0x00)
      return settings.focus_priority;
    else if constexpr (offset == 0x04)
      return settings.backfire_min_power;
    else if constexpr (offset == 0x08)
      return settings.backfire_preempt_ratio;
    else if constexpr (offset == 0x0c)
      return settings.backfire_focus_only;
    else if constexpr (offset == 0x10)
      return settings.backfire_min_volume;
    else if constexpr (offset == 0x14)
      return settings.backfire_max_volume;
    else {
      static_assert(offset == 0x18);
      return settings.reverb_enabled;
    }
  } else {
    static Value value = [] {
      if constexpr (std::is_same_v<Value, float>)
        return __builtin_bit_cast(float, Initial);
      else
        return static_cast<Value>(Initial);
    }();
    return value;
  }
}

struct [[gnu::packed, gnu::may_alias]] ProfileWord {
  std::uint32_t raw;
};

template <StartupProfile Kind, std::uint32_t Record, std::uint32_t Destination,
          std::uint32_t Initial, ProfileLoad Load = ProfileLoad::Value,
          int ValueOption = 2, int DefaultOption = ValueOption,
          std::uint32_t Guard = 0, std::uint8_t Mask = 0>
int start_profile_option(int file, const char *section, const char *key,
                         const char *description) {
  static_assert((Guard == 0 && Mask == 0) || Kind == StartupProfile::Boolean ||
                Kind == StartupProfile::Integer);
  using Value = std::conditional_t<Kind == StartupProfile::Boolean,
                                   std::uint8_t, std::uint32_t>;
  if constexpr (Kind == StartupProfile::RaceName) {
    constexpr auto size = nr2003::core::race_profile_string_size;
    static_assert(Initial == 0 && Destination >= zero_address);
    using Profile = nr2003::core::BoundedStringProfile<size>;
    auto *const profile =
        reinterpret_cast<Profile *>(startup_zero_storage<Record, 1>());
    CRT_IMAGE(construct_profile_005cfd02, ::server_construct_profile_005cf812)(
        &profile->value, nullptr, file, section, key, description, ValueOption,
        DefaultOption);
    auto *const destination =
        reinterpret_cast<char *>(startup_zero_storage<Destination, 1>());
    profile->destination = destination;
    profile->value.table =
        static_cast<void **>(const_cast<void *>(profile_methods<Kind>()));
    nr2003::core::copy_n_006c4b00(profile->default_value, destination, size);
    nr2003::core::copy_n_006c4b00(profile->current_value,
                                  profile->default_value, size);
    return CRT_IMAGE(register_exit_006c4f40,
                     register_exit_006c4a50)(finish_configured_profile<Record>);
  } else if constexpr (Kind == StartupProfile::Float) {
    auto *const profile =
        reinterpret_cast<volatile nr::physics::PhysicsFloatProfile *>(
            startup_zero_storage<Record, 1>());
    CRT_IMAGE(construct_profile_005cfd02, ::server_construct_profile_005cf812)(
        const_cast<SeriesProfileValue *>(&profile->base), nullptr, file,
        section, key, description, ValueOption, DefaultOption);
    auto &destination = profile_option_value<Destination, float, Initial>();
    const auto value =
        reinterpret_cast<const volatile ProfileWord *>(&destination)->raw;
    profile->destination = const_cast<float *>(&destination);
    reinterpret_cast<volatile ProfileWord *>(&profile->default_value)->raw =
        value;
    reinterpret_cast<volatile ProfileWord *>(&profile->current_value)->raw =
        value;
    profile->base.table =
        static_cast<void **>(const_cast<void *>(profile_methods<Kind>()));
    return CRT_IMAGE(register_exit_006c4f40,
                     register_exit_006c4a50)(finish_configured_profile<Record>);
  } else {
    return start_configured_profile<Record, Load, ValueOption, DefaultOption,
                                    Guard, Mask>(
        profile_option_value<Destination, Value, Initial>(), file, section, key,
        description);
  }
}

// The capacities identify distinct stock tables, not merely copy limits.
template <std::size_t Width> struct NetworkStringMethods {
  using Profile = nr2003::core::BoundedStringProfile<Width>;
  using Methods = CRT_IMAGE(nr2003::core::MainCString<Width>,
                            nr2003::core::ServerCString<Width>);

  static Profile *__fastcall remove(Profile *profile, void *,
                                    std::uint8_t flags) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    ::server_season_destroy_005cf7e2(&profile->value, nullptr);
#else
    profile->value.destroy_005cfcd2();
#endif
    if ((*static_cast<const volatile std::uint8_t *>(&flags) & 1) && profile)
      ::_memFree(profile);
    return profile;
  }

  static void __fastcall initialize_base(SeriesProfileValue *value, void *,
                                         int file, const char *section,
                                         const char *key,
                                         const char *description, int save,
                                         int save_default) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    ::server_season_initialize_005cf7d6(value, nullptr, file, section, key,
                                        description, save, save_default);
#else
    value->initialize_005cfcc6(file, section, key, description, save,
                               save_default);
#endif
  }

  static void __fastcall uninitialize(SeriesProfileValue *value, void *) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    ::server_season_uninitialize_005cf7d0(value, nullptr);
#else
    value->uninitialize_005cfcc0();
#endif
  }

  static void __fastcall found_file(SeriesProfileValue *value, void *,
                                    std::uint8_t flag) {
    value->unknown_04[0x18] = flag;
  }
  static void __fastcall found_command(SeriesProfileValue *value, void *,
                                       std::uint8_t flag) {
    value->unknown_04[0x19] = flag;
  }

  static inline void *const table[13] = {
      reinterpret_cast<void *>(remove),
      reinterpret_cast<void *>(initialize_base),
      reinterpret_cast<void *>(uninitialize),
      reinterpret_cast<void *>(Methods::set),
      reinterpret_cast<void *>(Methods::restore),
      reinterpret_cast<void *>(Methods::equals),
      reinterpret_cast<void *>(Methods::live),
      reinterpret_cast<void *>(Methods::saved),
      reinterpret_cast<void *>(Methods::parsed),
      reinterpret_cast<void *>(found_file),
      reinterpret_cast<void *>(found_command),
      reinterpret_cast<void *>(Methods::initialize),
      reinterpret_cast<void *>(Methods::reset),
  };
};

template <std::size_t Width> const void *network_string_methods() {
  if constexpr (Width == 20)
    return CRT_IMAGE(player_last_name_methods_006ef568,
                     player_last_name_methods_006ee568)();
  else if constexpr (Width == 32)
    return profile_methods<StartupProfile::Name>();
  else if constexpr (Width == 81)
    return CRT_IMAGE(network_string_methods_006f69d8,
                     network_string_methods_006f59d8)();
  else if constexpr (Width == 96)
    return CRT_IMAGE(network_string_methods_006f036c,
                     network_string_methods_006ef36c)();
  else if constexpr (Width == 256)
    return profile_methods<StartupProfile::LongName>();
  else if constexpr (Width == 0x405)
    return CRT_IMAGE(network_string_methods_006f0d3c,
                     network_string_methods_006efd3c)();
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  else if constexpr (Width == 64)
    return track_ini_profile_methods_006eea4c();
  else if constexpr (Width == 128)
    return startup_inner_loop_methods_006ec758();
#else
  else if constexpr (Width == 64)
    return nr::physics::track_model_profile_table_006efa4c;
  else if constexpr (Width == 128)
    return nr2003::network::discovery_target_profile_table_006ed758;
#endif
  else {
    static_assert(Width == 16 || Width == 52 || Width == 68);
    return NetworkStringMethods<Width>::table;
  }
}

constexpr auto auto_update_address = CRT_IMAGE(0x0073c2c0u, 0x0073b328u);
constexpr auto directory_address = auto_update_address + 256;
struct NetworkSeeds {
  char program[256];
  char directory[16][128];
};
static_assert(offsetof(NetworkSeeds, directory) == 256 &&
              sizeof(NetworkSeeds) == 0x900);
NetworkSeeds network_seeds{"SierraUp.exe",
                           {"nr2003.m1.sierra.com:15101",
                            "nr2003.m2.sierra.com:15101",
                            "nr2003.m3.sierra.com:15101"}};

template <std::size_t Width, std::uint32_t Address>
char *network_string_destination() {
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
  if constexpr (Address == 0x00897f3cu) {
    static_assert(Width == 16);
    return player_first_name_00897f3c;
  } else if constexpr (Address == 0x00897f4cu) {
    static_assert(Width == 20);
    return player_last_name_00897f4c;
  } else if constexpr (Address == 0x00897230u) {
    static_assert(Width == 32);
    return profile_series_directory_00897230;
  } else
#endif
      if constexpr (Address >= zero_address) {
    static_assert(Address + Width <= zero_address + 0x84f000);
    return reinterpret_cast<char *>(startup_zero_storage<Address, 1>());
  } else if constexpr (Address == CRT_IMAGE(0x00740ff8u, 0x00740060u)) {
    static_assert(Width == 16);
    return CRT_IMAGE(replay_editor_bitmap_extension_00740ff8,
                     replay_editor_bitmap_extension_00740060);
  } else if constexpr (Address == CRT_IMAGE(0x00741008u, 0x00740070u)) {
    static_assert(Width == 16);
    return CRT_IMAGE(replay_editor_sound_extension_00741008,
                     replay_editor_sound_extension_00740070);
  } else if constexpr (Address == CRT_IMAGE(0x0073b6b0u, 0x0073a6b0u)) {
    auto &destination = CRT_IMAGE(selected_player_profile_0073b6b0,
                                  selected_player_profile_0073a6b0);
    static_assert(Width == sizeof destination);
    return destination;
  } else if constexpr (Address == auto_update_address) {
    static_assert(Width == sizeof network_seeds.program);
    return network_seeds.program;
  } else {
    static_assert(Width == sizeof network_seeds.directory[0] &&
                  Address >= directory_address &&
                  Address <
                      directory_address + sizeof network_seeds.directory &&
                  (Address - directory_address) % Width == 0);
    return network_seeds.directory[(Address - directory_address) / Width];
  }
}

template <std::size_t Width, std::uint32_t Record, std::uint32_t Destination,
          std::uint32_t Guard = 0, std::uint8_t Mask = 0>
int start_network_string(int file, int save, const char *section,
                         const char *key, const char *description) {
  using Profile = nr2003::core::BoundedStringProfile<Width>;
  static_assert(Record + sizeof(Profile) <= zero_address + 0x84f000);
  auto *const profile =
      reinterpret_cast<Profile *>(startup_zero_storage<Record, 1>());
  CRT_IMAGE(construct_profile_005cfd02, ::server_construct_profile_005cf812)(
      &profile->value, nullptr, file, section, key, description, save, save);
  auto *const destination = network_string_destination<Width, Destination>();
  static_cast<volatile Profile *>(profile)->destination = destination;
  static_cast<volatile SeriesProfileValue &>(profile->value).table =
      static_cast<void **>(const_cast<void *>(network_string_methods<Width>()));
  nr2003::core::copy_n_006c4b00(profile->default_value, destination, Width);
  nr2003::core::copy_n_006c4b00(profile->current_value, profile->default_value,
                                Width);
  return CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      finish_configured_profile<Record, Guard, Mask>);
}

template <unsigned Slot> struct GraphicsDefault {
  static constexpr auto row = player_option_row<Slot>;
  static_assert(row.record && (row.kind == StartupProfile::Boolean ||
                               row.kind == StartupProfile::Integer));
  using Record =
      std::conditional_t<row.kind == StartupProfile::Boolean,
                         ProfileSingleValueBool, SeriesIntegerProfile>;
  using Value = decltype(Record::default_value);

  [[gnu::always_inline]] static volatile Value &live() {
    return profile_option_value<row.destination, Value, row.seed>();
  }
  [[gnu::always_inline]] static volatile Record &profile() {
    return *reinterpret_cast<volatile Record *>(
        startup_zero_storage<row.record, 1>());
  }
  [[gnu::always_inline]] static const volatile Value *destination() {
    return profile().destination;
  }
  [[gnu::always_inline]] static Value capture() { return *destination(); }
  [[gnu::always_inline]] static void store(Value value) {
    profile().default_value = value;
  }
  [[gnu::always_inline]] static void snapshot() { store(capture()); }
};

constexpr auto graphics_default_set = CRT_IMAGE(0x00894e30u, 0x00893ea0u);

[[gnu::always_inline]] inline std::int32_t
clamp_graphics(std::int32_t value, std::int32_t low, std::int32_t high) {
  return value < low ? low : value > high ? high : value;
}

constexpr auto account_mode = CRT_IMAGE(0x008cd920u, 0x008cc990u);
constexpr auto account_mode_record = CRT_IMAGE(0x008cd64cu, 0x008cc6b4u);
constexpr auto account_default_set = CRT_IMAGE(0x008cdf40u, 0x008ccfb0u);

void __fastcall reset_account_mode(RtsProfileDefaultSet *, void *) {
  auto *const profile = reinterpret_cast<volatile SeriesIntegerProfile *>(
      startup_zero_storage<account_mode_record, 1>());
  const volatile std::uint32_t *const destination = profile->destination;
  profile_option_value<account_mode, std::uint32_t, 0>() = 0;
  profile->default_value = *destination;
}

void __cdecl finish_account_default_set() {
  ::destroy_player_defaults(reinterpret_cast<RtsProfileDefaultSet *>(
                                startup_zero_storage<account_default_set>()),
                            nullptr);
}

RtsProfileDefaultSet *__fastcall
delete_player_default_set(RtsProfileDefaultSet *set, void *,
                          std::uint8_t flags) {
  ::destroy_player_defaults(set, nullptr);
  if ((*static_cast<const volatile std::uint8_t *>(&flags) & 1) && set)
    ::_memFree(set);
  return set;
}

void *const account_default_methods[]{
    reinterpret_cast<void *>(delete_player_default_set),
    reinterpret_cast<void *>(reset_account_mode)};

void __cdecl start_account_default_set() {
  auto *const set = reinterpret_cast<RtsProfileDefaultSet *>(
      startup_zero_storage<account_default_set>());
  ::construct_player_defaults(set, nullptr);
  static_cast<volatile RtsProfileDefaultSet *>(set)->table =
      account_default_methods;
  CRT_IMAGE(register_exit_006c4f40,
            register_exit_006c4a50)(finish_account_default_set);
}

constexpr auto sound_voice_set = CRT_IMAGE(0x00896070u, 0x008950e0u);
constexpr auto max_voices_record = CRT_IMAGE(0x00896010u, 0x00895080u);

// 004440D0 updates the default from the selected system profile.
void __fastcall reset_sound_voice_default_004440d0(RtsProfileDefaultSet *,
                                                   void *) {
  auto *const profile = reinterpret_cast<volatile SeriesIntegerProfile *>(
      startup_zero_storage<max_voices_record, 1>());
  const volatile std::uint32_t *const destination = profile->destination;
  const auto *const selected_voices =
      reinterpret_cast<volatile std::uint32_t *>(
          startup_zero_storage<CRT_IMAGE(0x008b0b78u, 0x008afbe8u) + 0x98>());
  profile_option_value<sound_options_address + 0x50, std::uint32_t, 8>() =
      *selected_voices;
  profile->default_value = *destination;
}

void __cdecl finish_sound_voice_default_set_00443cf0() {
  ::destroy_player_defaults(reinterpret_cast<RtsProfileDefaultSet *>(
                                startup_zero_storage<sound_voice_set>()),
                            nullptr);
}

void *const sound_voice_default_methods[]{
    reinterpret_cast<void *>(delete_player_default_set),
    reinterpret_cast<void *>(reset_sound_voice_default_004440d0)};

void __cdecl start_account_state() {
  profile_option_value<account_mode, std::uint32_t, 0>() = 1;
  std::memset(startup_zero_storage<account_mode + 4, 1>(), 0, 0x105);
  *static_cast<volatile unsigned char *>(
      startup_zero_storage<account_mode + 0x109, 1>()) = 0;
  std::memset(startup_zero_storage<account_mode + 0x10a, 1>(), 0, 0x134);
  reinterpret_cast<volatile ProfileWord *>(
      startup_zero_storage<account_mode + 0x2b6, 1>())
      ->raw = 0xffffffff;
  *static_cast<volatile unsigned char *>(
      startup_zero_storage<account_mode + 0x23e, 1>()) = 0;
  *static_cast<volatile unsigned char *>(
      startup_zero_storage<account_mode + 0x282, 1>()) = 0;
  *static_cast<volatile unsigned char *>(
      startup_zero_storage<account_mode + 0x2ba, 1>()) = 0;
}

template <std::uint32_t Address, std::uint32_t Destination,
          std::uint32_t Profile>
struct PlayerCapacityDefault {
  static RtsProfileDefaultSet *record() {
    return reinterpret_cast<RtsProfileDefaultSet *>(
        startup_zero_storage<Address>());
  }

  static void __cdecl start() {
    auto *const value = record();
    ::construct_player_defaults(value, nullptr);
    static void *const methods[]{reinterpret_cast<void *>(remove),
                                 reinterpret_cast<void *>(reset)};
    static_cast<volatile RtsProfileDefaultSet *>(value)->table = methods;
    CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(finish);
  }

  static void __cdecl finish() { ::destroy_player_defaults(record(), nullptr); }

  static RtsProfileDefaultSet *__fastcall
  remove(RtsProfileDefaultSet *set, void *, volatile std::uint8_t flags) {
    ::destroy_player_defaults(set, nullptr);
    if ((flags & 1) && set)
      ::_memFree(set);
    return set;
  }

  static void __fastcall reset(RtsProfileDefaultSet *, void *) {
    auto *const score = reinterpret_cast<volatile std::int32_t *>(
        startup_zero_storage<CRT_IMAGE(0x008b0b90, 0x008afc00)>());
    const auto count = *score / 100 + 4;
    auto &limit = profile_option_value<Destination, std::uint32_t, 20>();
    if constexpr (Profile == 0) {
      limit = static_cast<std::uint32_t>(count > 42 ? 42 : count);
    } else {
      auto *const profile = reinterpret_cast<volatile SeriesIntegerProfile *>(
          startup_zero_storage<Profile, 1>());
      const volatile std::uint32_t *live;
      if (count > 42) {
        live = profile->destination;
        limit = 42;
      } else {
        limit = static_cast<std::uint32_t>(count);
        live = profile->destination;
      }
      profile->default_value = *live;
    }
  }
};

template <class Destination, class Numerator, class Denominator>
void __cdecl initialize_scalar_quotient() {
  const long double numerator = Numerator::load();
  const long double denominator = Denominator::load();
  Destination::value() = static_cast<float>(numerator / denominator);
}

template <class Destination, class Left, class Right>
void __cdecl initialize_scalar_product() {
  const long double left = Left::load();
  const long double right = Right::load();
  Destination::value() = static_cast<float>(left * right);
}

template <class Input, class Root, class First, class Second, class Radicand,
          class Midpoint, class Multiplier, class Numerator, class Factor,
          class Scale>
void __cdecl initialize_scalar_root_scales() {
  const long double input = Input::value();
  Root::value() = static_cast<float>(__builtin_sqrtl(Radicand::load() - input));

  const long double midpoint = Midpoint::load();
  const long double distance = midpoint - Input::value();
  const long double denominator = distance * Multiplier::load();
  First::value() = static_cast<float>(Numerator::load() / denominator);

  const long double factor = Factor::load();
  const long double coefficient = factor * Scale::load();
  Second::value() = static_cast<float>(coefficient / Root::value());
}

template <std::uint32_t Address> struct ScalarRead {
  static inline float load() { return ScalarHome<Address>::value(); }
};

template <class Float, auto Bits> struct LiteralRead {
  static constexpr Float value = __builtin_bit_cast(Float, Bits);
  static inline Float load() {
    return *static_cast<const volatile Float *>(&value);
  }
};

struct TrackBankSeed {
  double outer_radius;
  float inner_radius, span, depth, front_load, rear_load;
  std::uint32_t words[28];
};

// 004554C0 and the next 25 records. Keep the radii extended between stores.
void initialize_track_bank(unsigned char *storage, const TrackBankSeed &seed) {
  auto *const derived = reinterpret_cast<volatile float *>(storage);
  auto *const fixed =
      reinterpret_cast<volatile std::uint32_t *>(storage + 0x20);
  const volatile TrackBankSeed &numeric = seed;
  const auto copy_words = [&](unsigned first, unsigned end) {
    for (; first != end; ++first)
      fixed[first] = seed.words[first];
  };
  using Inches = LiteralRead<float, 0x3cd013a9u>;
  using Half = LiteralRead<float, 0x3f000000u>;
  using Pounds = LiteralRead<float, 0x3ee83e42u>;
  using Pi = LiteralRead<double, 0x400921fb54441c5full>;
  using Turn = LiteralRead<double, 0x401921fb54441c5full>;

  const auto outer =
      static_cast<long double>(Inches::load()) * numeric.outer_radius;
  derived[0] = static_cast<float>(outer);
  const auto inner =
      static_cast<long double>(Inches::load()) * numeric.inner_radius;
  copy_words(0, 4);
  derived[1] = static_cast<float>(inner);
  const auto span = static_cast<long double>(Inches::load()) * numeric.span;
  copy_words(4, 8);
  const auto half_span = span * Half::load();
  copy_words(8, 12);
  derived[2] = static_cast<float>(half_span);
  const auto depth = static_cast<long double>(Inches::load()) * numeric.depth;
  const auto half = static_cast<long double>(Half::load());
  copy_words(12, 14);
  const auto half_depth = half * depth;
  copy_words(14, 20);
  derived[3] = static_cast<float>(half_depth);
  const auto front =
      static_cast<long double>(Pounds::load()) * numeric.front_load;
  const auto rear =
      static_cast<long double>(Pounds::load()) * numeric.rear_load;
  copy_words(20, 22);
  const auto load_sum = front + rear;
  copy_words(22, 26);
  derived[4] = static_cast<float>(load_sum);
  const auto cylinder = depth * outer;
  copy_words(26, 28);
  derived[5] = static_cast<float>(cylinder * Turn::load());
  const auto outer_area = (outer * outer) * Pi::load();
  const auto inner_area = (inner * inner) * Pi::load();
  derived[6] = static_cast<float>(outer_area - inner_area);
  derived[7] = static_cast<float>(outer - inner);
}

template <class First, class Second> struct ProductRead {
  static inline long double load() {
    const long double first = First::load();
    return first * Second::load();
  }
};

template <auto Start> void __cdecl call_initializer() { Start(); }

template <auto Start> constexpr Initializer bind_initializer() {
  if constexpr (std::is_same_v<decltype(Start), Initializer>)
    return Start;
  else
    return &call_initializer<Start>;
}

} // namespace

const void *CRT_IMAGE(network_string_methods_006ef534,
                      network_string_methods_006ee534)() {
  return network_string_methods<16>();
}
const void *CRT_IMAGE(network_string_methods_006f0f88,
                      network_string_methods_006eff88)() {
  return network_string_methods<52>();
}
const void *CRT_IMAGE(network_string_methods_006f0f54,
                      network_string_methods_006eff54)() {
  return network_string_methods<68>();
}

namespace {

using RuleReceiver259 = unsigned char;
using RuleLaneMethod259 = void(__thiscall *)(RuleReceiver259 *, std::uint32_t);
using RuleLaneTest259 = std::uint8_t(__thiscall *)(RuleReceiver259 *,
                                                   std::uint32_t);
using RuleMethod259 = void(__thiscall *)(RuleReceiver259 *);

struct RuleMethods259 {
  RuleLaneTest259 lane_filter;
  RuleLaneMethod259 lane_notification;
  unsigned char *(__thiscall *label)(RuleReceiver259 *);
  std::uint32_t(__thiscall *label_id)(RuleReceiver259 *);
  RuleLaneMethod259 initialize_lane;
  RuleLaneMethod259 finish_lane;
  RuleMethod259 reset;
  RuleMethod259 disable;
  RuleMethod259 update;
  RuleLaneMethod259 lane_update;
  RuleLaneTest259 lane_kind_eight_or_nine;
  RuleLaneTest259 lane_kind_nine;
  std::uint32_t(__thiscall *lane_has_kind)(RuleReceiver259 *, std::uint32_t);
  void(__thiscall *configure)(RuleReceiver259 *, std::int32_t, std::uint32_t);
  RuleLaneMethod259 clear_lane;
  RuleLaneTest259 lane_supported;
};
static_assert(sizeof(RuleMethods259) == 16 * sizeof(std::uint32_t));
static_assert(offsetof(RuleMethods259, initialize_lane) == 0x10);
static_assert(offsetof(RuleMethods259, clear_lane) == 0x38);

constexpr std::uint32_t rule259_lane_count = 48;
constexpr std::uint32_t rule259_enable_offset = 4 + 4 * rule259_lane_count;
constexpr std::uint32_t rule259_label_offset = rule259_enable_offset + 1;
constexpr std::uint32_t rule259_label_words = 24;

volatile StartupRecordField<std::uint32_t> &
rule259_lane_word(RuleReceiver259 *self, std::uint32_t lane) {
  return startup_record_field<std::uint32_t>(self, 4 + 4 * lane);
}

const RuleMethods259 *rule259_methods(RuleReceiver259 *self) {
  return startup_record_field<const RuleMethods259 *>(self).value;
}

// 00422840, 00422850, 00422870, 00422D20 (both images).
std::uint8_t __thiscall rule259_filter(RuleReceiver259 *, std::uint32_t) {
  return 0;
}
void __thiscall rule259_notify_lane(RuleReceiver259 *, std::uint32_t) {}
unsigned char *__thiscall rule259_label(RuleReceiver259 *self) {
  return self + rule259_label_offset;
}
std::uint32_t __thiscall rule259_label_id(RuleReceiver259 *) { return 0x52b9; }

// 00422440 -> Main 00535360 / Server 00534E70.
void __thiscall rule259_initialize_lane(RuleReceiver259 *self,
                                        std::uint32_t lane) {
  [[clang::musttail]] return rule259_methods(self)->clear_lane(self, lane);
}

// 00422450 -> Main 00535370 / Server 00534E80.
void __thiscall rule259_finish_lane(RuleReceiver259 *, std::uint32_t) {}

// 00422460 / 0041CEB0 -> Main 005352D0 / Server 00534DE0, then virtual +0x10.
void __thiscall rule259_reset(RuleReceiver259 *self) {
  for (std::uint32_t lane = 0; lane != rule259_lane_count; ++lane) {
    auto &word = rule259_lane_word(self, lane);
    word.value = word.value & ~0xfu;
  }
  if (startup_record_field<std::uint8_t>(self, rule259_enable_offset).value)
    for (std::uint32_t lane = 0; lane != rule259_lane_count; ++lane)
      rule259_methods(self)->initialize_lane(self, lane);
}

// Main 00535380 / Server 00534E90, 00422490, Main 00535390 / Server 00534EA0.
void __thiscall rule259_disable(RuleReceiver259 *self) {
  store_startup_record(self, rule259_enable_offset, std::uint8_t{0});
}
void __thiscall rule259_update(RuleReceiver259 *) {}
void __thiscall rule259_update_lane(RuleReceiver259 *, std::uint32_t) {}

// 0041C920, 0041C940, 00422D30 and 00422D50 (both images).
std::uint8_t __thiscall rule259_kind_eight_or_nine(RuleReceiver259 *self,
                                                   std::uint32_t lane) {
  const auto kind = rule259_lane_word(self, lane).value & 0xfu;
  return kind == 8 || kind == 9;
}
std::uint8_t __thiscall rule259_kind_nine(RuleReceiver259 *self,
                                          std::uint32_t lane) {
  return (startup_record_field<std::uint8_t>(self, 4 + 4 * lane).value &
          0xfu) == 9;
}
std::uint32_t __thiscall rule259_has_kind(RuleReceiver259 *self,
                                          std::uint32_t lane) {
  return (rule259_lane_word(self, lane).value & 0xfu) != 0;
}
void __thiscall rule259_configure(RuleReceiver259 *self, std::int32_t mode,
                                  std::uint32_t) {
  store_startup_record(self, rule259_enable_offset, std::uint8_t{0});
  if (mode == 6 || mode == 7)
    store_startup_record(self, rule259_enable_offset, std::uint8_t{1});
}

// Main 005351E0 / Server 00534CF0 for callers that pass zero as the amount.
void set_rule_kind_without_amount(
    volatile StartupRecordField<std::uint32_t> &word, std::uint32_t kind) {
  const auto initial = word.value;
  word.value = (initial & ~0xfu) | kind;
  word.value = (initial & 0xffff0000u) | kind;
}

// Main 00535310 / Server 00534E20, and 00422860 (both images).
void __thiscall rule259_clear_lane(RuleReceiver259 *self, std::uint32_t lane) {
  auto &word = rule259_lane_word(self, lane);
  set_rule_kind_without_amount(word, 0);
  word.value = word.value & 0xfffeffffu;
}
std::uint8_t __thiscall rule259_supports_lane(RuleReceiver259 *,
                                              std::uint32_t) {
  return 1;
}

// Main 00535350 / Server 00534E60 returns zero, not the initializer's label ID.
std::uint32_t __thiscall rule_label_id_zero(RuleReceiver259 *) { return 0; }

volatile StartupRecordField<std::int32_t> &
rule240_lane_cache(RuleReceiver259 *self, std::uint32_t lane) {
  return startup_record_field<std::int32_t>(self, 0xf7 + 4 * lane);
}

// 0041CE70 and 0041CE90.
void __thiscall rule240_initialize_lane(RuleReceiver259 *self,
                                        std::uint32_t lane) {
  rule259_methods(self)->clear_lane(self, lane);
  rule240_lane_cache(self, lane).value = -1;
}

void __thiscall rule240_finish_lane(RuleReceiver259 *self, std::uint32_t lane) {
  rule240_lane_cache(self, lane).value = -1;
}

// 0041CAD0 and 0041CEE0: links point at the next model's link field.
void update_active_rule_models(RuleReceiver259 *self) {
  auto &head_cell = startup_record_field<unsigned char *>(
      startup_zero_storage<CRT_IMAGE(0x00acca24u, 0x00acba94u)>());
  auto *head = head_cell.value;
  auto *model = head;
  while (model) {
    if (startup_record_field<std::uint8_t>(model, 0x1233).value) {
      const auto lane =
          startup_record_field<std::uint32_t>(model, 0x122e).value;
      rule259_methods(self)->lane_update(self, lane);
      head = head_cell.value;
    }
    auto *const link = startup_record_field<unsigned char *>(model, 4).value;
    model = link ? link - 4 : nullptr;
    if (model == head)
      break;
  }
}

// 0041CEE0.
void __thiscall rule240_update(RuleReceiver259 *self) {
  if (startup_record_field<std::uint8_t>(self, rule259_enable_offset).value)
    update_active_rule_models(self);
}

// The virtual getter returns without consuming the lane that the reader pops.
std::int32_t rule_lap_count(std::int32_t lane) {
  auto *const model = CRT_IMAGE(nr::physics::model_interface_00538ab0,
                                nr2003::server::model_interface_005385c0)();
  std::int32_t count;
  __asm {
    mov ecx, model
    mov edx, dword ptr [ecx]
    push lane
    call dword ptr [edx + 030h]
    mov ecx, eax
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    call lap_count_00543ed0
#else
    call read_cut_course_lap_count
#endif
    mov count, eax
  }
  return count;
}

auto &cut_course_checkpoint_count() {
  return startup_record_field<std::int32_t>(
      startup_zero_storage<CRT_IMAGE(0x00bde2a8u, 0x00bdd318u)>());
}

auto &cut_course_qualify_only(RuleReceiver259 *self) {
  return startup_record_field<std::uint8_t>(self, 0x1e7);
}

auto &cut_course_pending(RuleReceiver259 *self, std::uint32_t lane) {
  return startup_record_field<std::uint8_t>(self, 0x1b7 + lane);
}

// 0041CA40 and 0041CA70 add two stores to the base lane callbacks.
void __thiscall initialize_cut_course_lane(RuleReceiver259 *self,
                                           std::uint32_t lane) {
  rule259_initialize_lane(self, lane);
  rule240_lane_cache(self, lane).value = -1;
  cut_course_pending(self, lane).value = 0;
}

void __thiscall finish_cut_course_lane(RuleReceiver259 *self,
                                       std::uint32_t lane) {
  rule240_lane_cache(self, lane).value = -1;
  cut_course_pending(self, lane).value = 0;
}

constexpr auto cut_course_race_mode = CRT_IMAGE(
    nr::physics::race_mode_005099b0, nr2003::server::race_mode_005094c0);

// 0041CAD0 runs only enabled rules with checkpoints. Qual-only skips mode 7.
void __thiscall update_cut_course(RuleReceiver259 *self) {
  if (!startup_record_field<std::uint8_t>(self, rule259_enable_offset).value ||
      (cut_course_qualify_only(self).value && cut_course_race_mode() == 7) ||
      cut_course_checkpoint_count().value < 1)
    return;
  update_active_rule_models(self);
}

unsigned char *cut_course_checkpoint(std::int32_t index) {
  return startup_zero_storage<CRT_IMAGE(0x00bdba78u, 0x00bdaae8u)>() +
         static_cast<std::uint32_t>(index) * 0x14u;
}

unsigned char *cut_course_model_pose(std::uint32_t lane) {
  auto *const models =
      startup_zero_storage<CRT_IMAGE(0x00acca30u, 0x00acbaa0u)>();
  return startup_record_field<unsigned char *>(models, lane * 0x2214u + 0x5aeu)
      .value;
}

// Main 006ED6B8 / Server 006EC6B8. The forward distance must be ordered and
// < 12.
bool cut_course_near_gate(std::uint32_t first, std::uint32_t second) {
  const auto distance =
      CRT_IMAGE(track_pair_forward_wrap_x87,
                track_pair_forward_wrap_005168ba)(first, second);
  static const double limit = 12.0;
  std::uint16_t status;
  __asm__ volatile("fcompl %2; fnstsw %%ax"
                   : "=a"(status)
                   : "t"(distance), "m"(limit)
                   : "st");
  return (status & 0x0500u) == 0x0100u;
}

bool cut_course_within_gate(RuleReceiver259 *self, std::uint32_t lane,
                            unsigned char *checkpoint) {
  const auto longitude = startup_record_field<std::uint32_t>(checkpoint).value;
  const auto position =
      startup_record_field<std::uint32_t>(cut_course_model_pose(lane), 0x3c)
          .value;
  if (!cut_course_near_gate(longitude, position))
    return false;

  auto *const pose = cut_course_model_pose(lane);
  std::uint16_t status;
  __asm__ volatile("flds 0x40(%1); fcomps 4(%2); fnstsw %%ax"
                   : "=a"(status)
                   : "r"(pose), "r"(checkpoint)
                   : "st", "memory");
  if ((status & 0x4100u) == 0) {
    __asm__ volatile("flds 0x40(%1); fcomps 8(%2); fnstsw %%ax"
                     : "=a"(status)
                     : "r"(pose), "r"(checkpoint)
                     : "st", "memory");
    if ((status & 0x0500u) == 0x0100u)
      return true;
  }

  if (!cut_course_qualify_only(self).value &&
      startup_record_field<std::uint32_t>(pose, 0x50).value == 5)
    return true;
  const auto surface = startup_record_field<std::uint32_t>(pose, 0x50).value;
  return surface == 2 || surface == 4;
}

bool cut_course_lane_active(std::uint32_t lane) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return static_cast<std::uint8_t>(query_session_lane_0053b1b0(
      server_session_interface_005385d0(), nullptr, lane));
#else
  auto *const session =
      static_cast<SessionResetAccess *>(server_session_interface_00538ac0());
  return static_cast<std::uint8_t>(session->query_0053b6a0(lane));
#endif
}

void mark_cut_course_lane(std::uint32_t lane) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  mark_session_lane_0053b060(server_session_interface_005385d0(), nullptr,
                             lane);
#else
  auto *const session =
      static_cast<ServerStepInterface *>(server_session_interface_00538ac0());
  session->mark_model_0053b550(lane);
#endif
}

void record_cut_course_violation(RuleReceiver259 *self, std::uint32_t lane,
                                 unsigned char *checkpoint) {
  if (cut_course_race_mode() == 4) {
    mark_cut_course_lane(lane);
    return;
  }
  if (cut_course_race_mode() != 7) {
    set_rule_kind_without_amount(rule259_lane_word(self, lane), 9);
    return;
  }

  mark_cut_course_lane(lane);
  auto &flags = startup_record_field<unsigned char *>(
      startup_zero_storage<CRT_IMAGE(0x00bdb9d8u, 0x00bdaa48u)>());
  auto *const methods =
      startup_record_field<unsigned char *>(flags.value).value;
  using UpdateWord =
      void(__thiscall *)(void *, std::uint32_t *, std::uint32_t, std::uint32_t);
  auto *const word = &rule259_lane_word(self, lane);
  const auto amount =
      static_cast<std::uint32_t>(nr2003::core::binding_truncate_integer(
          startup_record_field<float>(checkpoint, 0xc).value));
  auto *const receiver = flags.value;
  const auto update_word = startup_record_field<UpdateWord>(methods, 0xc).value;
  update_word(receiver, reinterpret_cast<std::uint32_t *>(self + 4 + 4 * lane),
              4, amount);
  const auto has_kind = rule259_methods(self)->lane_has_kind(self, lane);
  word->value = (word->value & ~0x20000u) | ((has_kind & 1u) << 17);
}

// 0041CB40. Check the previous gate again before reporting a pending cut.
void __thiscall update_cut_course_lane(RuleReceiver259 *self,
                                       std::uint32_t lane) {
  if (CRT_IMAGE(game_server_model_mode_00509b60,
                game_server_model_mode_00509670)(-1) >= 5 ||
      !cut_course_lane_active(lane))
    return;
  const auto lane_index = __builtin_bit_cast(std::int32_t, lane);
  const auto laps = rule_lap_count(lane_index);
  if (laps >=
      CRT_IMAGE(server_session_laps_00509a00, server_session_laps_00509510)())
    return;

  auto &cache = rule240_lane_cache(self, lane);
  auto previous = cache.value;
  const auto current = select_checkpoint_0041c9c0(self, nullptr, lane_index);
  if (previous == -1) {
    cache.value = current;
    return;
  }

  auto &pending = cut_course_pending(self, lane);
  if (pending.value) {
    const auto last = __builtin_bit_cast(
        std::int32_t,
        static_cast<std::uint32_t>(cut_course_checkpoint_count().value) - 1u);
    const auto next = previous < last ? previous + 1 : 0;
    auto *const checkpoint = cut_course_checkpoint(previous);
    if (cut_course_within_gate(self, lane, checkpoint)) {
      cache.value = current;
      pending.value = 0;
      return;
    }
    const auto position =
        startup_record_field<std::uint32_t>(cut_course_model_pose(lane), 0x3c)
            .value;
    const auto longitude =
        startup_record_field<std::uint32_t>(cut_course_checkpoint(next)).value;
    if (!cut_course_near_gate(longitude, position))
      return;
    record_cut_course_violation(self, lane, checkpoint);
    cache.value = previous = next;
    pending.value = 0;
  }

  if (previous == current)
    return;
  const auto sequential =
      static_cast<std::uint32_t>(current) ==
          static_cast<std::uint32_t>(previous) + 1u ||
      (current == 0 &&
       static_cast<std::uint32_t>(previous) ==
           static_cast<std::uint32_t>(cut_course_checkpoint_count().value) -
               1u);
  if (!sequential ||
      cut_course_within_gate(self, lane, cut_course_checkpoint(previous))) {
    cache.value = current;
    return;
  }
  auto *const rules =
      reinterpret_cast<unsigned char *>(track_session_rules_00415210());
  if (startup_record_field<std::uint8_t>(rules, 0x3ef0u + lane).value) {
    cache.value = current;
  } else {
    pending.value = 1;
  }
}

// 004228A0: the two middle race modes also enable the qual-only rule.
void __thiscall configure_cut_course(RuleReceiver259 *self, std::int32_t mode,
                                     std::uint32_t option) {
  rule259_disable(self);
  if (!static_cast<std::uint8_t>(option) && mode >= 4 && mode <= 7 &&
      (!cut_course_qualify_only(self).value || mode == 5 || mode == 6))
    store_startup_record(self, rule259_enable_offset, std::uint8_t{1});
}

// Main 006ED0D0 / Server 006EC0D0. 0041CAA0 shares the base reset sequence.
constexpr RuleMethods259 CRT_IMAGE(rule_methods_006ed0d0,
                                   rule_methods_006ec0d0){
    rule259_filter,
    rule259_notify_lane,
    rule259_label,
    rule_label_id_zero,
    initialize_cut_course_lane,
    finish_cut_course_lane,
    rule259_reset,
    rule259_disable,
    update_cut_course,
    update_cut_course_lane,
    rule259_kind_eight_or_nine,
    rule259_kind_nine,
    rule259_has_kind,
    configure_cut_course,
    rule259_clear_lane,
    rule259_supports_lane};

// Main 006ED6C0 / Server 006EC6C0. Rejects unordered values (NaN -> false).
bool rule241_damage_exceeds_threshold(const unsigned char *field) {
  const float value =
      reinterpret_cast<const volatile StartupRecordField<float> *>(field)
          ->value;
  return static_cast<double>(value) > 0.15;
}

// 0041CF30 and 0041D0F0 differ only in their damage-snapshot gate.
template <bool CompareDamageAmounts>
void __thiscall update_damage_rule_lane(RuleReceiver259 *self,
                                        std::uint32_t lane) {
  auto *const model =
      startup_zero_storage<CRT_IMAGE(0x00acca30u, 0x00acbaa0u)>() +
      0x2214u * lane;
  auto &cache = rule240_lane_cache(self, lane);
  const auto slot = startup_record_field<std::int32_t>(model, 0x5b2).value;
  auto *const snapshot =
      CRT_IMAGE(nr::physics::snapshot_model_damage_00567630,
                nr2003::server::snapshot_model_damage_00567140)(slot);
  bool damage_active;
  if constexpr (CompareDamageAmounts) {
    damage_active = rule241_damage_exceeds_threshold(snapshot + 0x4c) ||
                    rule241_damage_exceeds_threshold(snapshot + 0x54) ||
                    rule241_damage_exceeds_threshold(snapshot + 0x50);
  } else {
    damage_active =
        (startup_record_field<std::uint16_t>(snapshot, 2).value & 0xaau) != 0;
  }
  if (!damage_active) {
    rule259_methods(self)->clear_lane(self, lane);
    cache.value = -1;
    return;
  }

  const auto lane_index = __builtin_bit_cast(std::int32_t, lane);
  if (cache.value == -1)
    cache.value = rule_lap_count(lane_index);
  const auto current = rule_lap_count(lane_index);
  const auto next = __builtin_bit_cast(
      std::int32_t, static_cast<std::uint32_t>(cache.value) + 1u);
  if (next >= current)
    return;

  const auto *const state =
      startup_record_field<unsigned char *>(model, 0x5ae).value;
  // Main 006ED00C / Server 006EC00C. Rejects <= 100.0f and unordered (NaN).
  if (!(reinterpret_cast<const volatile StartupRecordField<float> *>(state +
                                                                     0x3c)
            ->value > 100.0f))
    return;

  auto &word = rule259_lane_word(self, lane);
  const auto initial = word.value;
  word.value = (initial & ~0xfu) | 1u;
  word.value = (initial & 0xffff0000u) | 1u;
  const auto has_kind = rule259_methods(self)->lane_has_kind(self, lane);
  word.value = (word.value & ~0x20000u) | ((has_kind & 1u) << 17);
}

// 00422900.
void __thiscall rule240_configure(RuleReceiver259 *self, std::int32_t mode,
                                  std::uint32_t option) {
  store_startup_record(self, rule259_enable_offset, std::uint8_t{0});
  if (static_cast<std::uint8_t>(option) == 0 && (mode == 6 || mode == 7))
    store_startup_record(self, rule259_enable_offset, std::uint8_t{1});
}

// Main 006ED110 / Server 006EC110.
constexpr RuleMethods259 CRT_IMAGE(rule_methods_006ed110,
                                   rule_methods_006ec110){
    rule259_filter,
    rule259_notify_lane,
    rule259_label,
    rule_label_id_zero,
    rule240_initialize_lane,
    rule240_finish_lane,
    rule259_reset,
    rule259_disable,
    rule240_update,
    update_damage_rule_lane<false>,
    rule259_kind_eight_or_nine,
    rule259_kind_nine,
    rule259_has_kind,
    rule240_configure,
    rule259_clear_lane,
    rule259_supports_lane};

// Main 006ED150 / Server 006EC150.
constexpr RuleMethods259 CRT_IMAGE(rule_methods_006ed150,
                                   rule_methods_006ec150){
    rule259_filter,
    rule259_notify_lane,
    rule259_label,
    rule_label_id_zero,
    rule240_initialize_lane,
    rule240_finish_lane,
    rule259_reset,
    rule259_disable,
    rule240_update,
    update_damage_rule_lane<true>,
    rule259_kind_eight_or_nine,
    rule259_kind_nine,
    rule259_has_kind,
    rule240_configure,
    rule259_clear_lane,
    rule259_supports_lane};

// Main 006ED600 / Server 006EC600 ends at +0x3f.
constexpr RuleMethods259 CRT_IMAGE(rule_methods_006ed600,
                                   rule_methods_006ec600){
    rule259_filter,
    rule259_notify_lane,
    rule259_label,
    rule259_label_id,
    rule259_initialize_lane,
    rule259_finish_lane,
    rule259_reset,
    rule259_disable,
    rule259_update,
    rule259_update_lane,
    rule259_kind_eight_or_nine,
    rule259_kind_nine,
    rule259_has_kind,
    rule259_configure,
    rule259_clear_lane,
    rule259_supports_lane};

void initialize_rule_label(RuleReceiver259 *self, std::uint32_t label_id) {
  std::uint16_t text[0x100];
  CRT_IMAGE(nr2003::menus::translate_layout_text_005f9730,
            nr2003::server::translate_layout_text_005f9240)(
      startup_zero_storage<CRT_IMAGE(0x00f72794u, 0x00f71804u)>(), nullptr,
      label_id, text, 0x100);

  // Main 006C51DD / Server 006C4CED pads after the first zero within the
  // 24-word copy; both callers terminate the unaligned label at +0xf5.
  std::uint32_t index = 0;
  for (; index != rule259_label_words; ++index) {
    const auto word = text[index];
    store_startup_record(self, rule259_label_offset + 2 * index, word);
    if (!word) {
      ++index;
      break;
    }
  }
  for (; index + 1 < rule259_label_words; index += 2)
    store_startup_record(self, rule259_label_offset + 2 * index,
                         std::uint32_t{0});
  if (index < rule259_label_words)
    store_startup_record(self, rule259_label_offset + 2 * index,
                         std::uint16_t{0});
  store_startup_record(self, rule259_label_offset + 2 * rule259_label_words,
                       std::uint16_t{0});
}

// 0041BD90 and 0041BE00 share the packed layout but use distinct receivers.
template <bool Paired> RuleReceiver259 *timed_rule_receiver() {
  if constexpr (Paired)
    return startup_zero_storage<CRT_IMAGE(0x00870890u, 0x0086f900u)>();
  return startup_zero_storage<CRT_IMAGE(0x0086c898u, 0x0086b908u)>();
}

unsigned char *timed_rule_clock(RuleReceiver259 *self, std::uint32_t lane) {
  return self + 0xf7 + 12 * lane;
}

long double timed_rule_race_clock() {
  return CRT_IMAGE(penalty_race_clock_st0, race_clock_00509530)();
}

// 00420550/004208E0 and 00420580/00420910.
void __thiscall timed_rule_initialize_lane(RuleReceiver259 *self,
                                           std::uint32_t lane) {
  rule259_methods(self)->clear_lane(self, lane);
  reset_environment_timer(timed_rule_clock(self, lane));
}

void __thiscall timed_rule_finish_lane(RuleReceiver259 *self,
                                       std::uint32_t lane) {
  reset_environment_timer(timed_rule_clock(self, lane));
}

// 004205B0/00420940 initialize all lanes even while the rule is disabled.
void __thiscall timed_rule_reset(RuleReceiver259 *self) {
  for (std::uint32_t lane = 0; lane != rule259_lane_count; ++lane) {
    auto &word = rule259_lane_word(self, lane);
    word.value = word.value & ~0xfu;
  }
  for (std::uint32_t lane = 0; lane != rule259_lane_count; ++lane)
    rule259_methods(self)->initialize_lane(self, lane);
}

// 00422BA0/00422BE0 ignore the second argument.
void __thiscall timed_rule_configure(RuleReceiver259 *self, std::int32_t mode,
                                     std::uint32_t) {
  rule259_disable(self);
  if (mode == 7)
    store_startup_record(self, rule259_enable_offset, std::uint8_t{1});
}

// Main 00535220 / Server 00534D30 compare the wrapped candidate first.
// Only the subsequent store saturates a signed amount above 4095.
void record_timed_rule_amount(volatile StartupRecordField<std::uint32_t> &word,
                              float value) {
  const auto amount = static_cast<std::uint32_t>(
      nr2003::core::binding_truncate_integer(static_cast<long double>(value)));
  const auto previous = word.value;
  const auto kind = previous & 0xfu;
  if (kind > 4u ||
      (kind == 4u && ((amount << 4) & 0xfff0u) <= (previous & 0xfff0u)))
    return;
  const auto with_kind = (word.value & ~0xfu) | 4u;
  word.value = with_kind;
  word.value = __builtin_bit_cast(std::int32_t, amount) > 0xfff
                   ? with_kind | 0xfff0u
                   : (with_kind & ~0xfff0u) | ((amount << 4) & 0xfff0u);
}

// 004205D0/00420960 apply the amount only after the receiving sibling's
// virtual predicate succeeds. Unlike the local path, they do not update bit 17.
void __thiscall timed_rule_receive_amount(RuleReceiver259 *self,
                                          std::uint32_t lane, float amount) {
  if (static_cast<std::uint8_t>(
          rule259_methods(self)->lane_has_kind(self, lane)))
    record_timed_rule_amount(rule259_lane_word(self, lane), amount);
}

unsigned char *timed_rule_session() {
  return reinterpret_cast<unsigned char *>(track_session_rules_00415210());
}

unsigned char *timed_rule_model(std::int32_t lane) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  // 004F5480 is a signed-index multiply/add with no bounds or null handling.
  return startup_zero_storage<0x00acbaa0u>() +
         static_cast<std::uint32_t>(lane) * 0x2214u;
#else
  return nr::physics::get_model_record_004f5970(lane);
#endif
}

unsigned char *timed_rule_selected_model() {
  return static_cast<unsigned char *>(static_cast<void *volatile &>(CRT_IMAGE(
      nr::physics::selected_model_00760b38, selected_model_0075fba8)));
}

unsigned char *timed_rule_pose(unsigned char *model) {
  return load_startup_record<unsigned char *>(model, 0x5ae);
}

// Both bodies stage a float distance but test its still-extended value.
bool timed_rule_positive_distance(long double distance, volatile float &saved) {
  static constexpr float zero = 0.0f;
  std::uint16_t status;
  __asm__ volatile("fsts %1; fcomps %3; fnstsw %%ax"
                   : "=a"(status), "=m"(saved)
                   : "t"(distance), "m"(zero)
                   : "st");
  return (status & 0x4100u) == 0;
}

template <bool Paired>
void __thiscall update_timed_rule_lane(RuleReceiver259 *self,
                                       std::int32_t index,
                                       std::uint32_t option) {
  if (!load_startup_record<std::uint8_t>(self, rule259_enable_offset))
    return;
  const auto lane = static_cast<std::uint32_t>(index);
  std::int32_t paired_index = -1;
  if constexpr (Paired) {
    if (cut_course_race_mode() != 7)
      return;
    auto *rules = get_track_model_rules_00413e20();
    if (lane >= rule259_lane_count ||
        load_startup_record<std::int32_t>(rules, 0x18c + 13 * lane) <= 0)
      return;
    rules = get_track_model_rules_00413e20();
    using GetPair = std::int32_t(__thiscall *)(unsigned char *, std::int32_t);
    paired_index = load_startup_record<const GetPair *>(rules)[8](rules, index);
  } else if (load_startup_record<std::uint8_t>(timed_rule_session(),
                                               0x3ef0 + lane)) {
    return;
  }

  const volatile double start =
      load_startup_record<double>(timed_rule_session(), 0x45c + 8 * lane);
  static constexpr double grace = 1.0;
  std::uint16_t status;
  __asm__ volatile("fldl %2; faddl %3; fcompp; fnstsw %%ax"
                   : "=a"(status)
                   : "t"(timed_rule_race_clock()), "m"(start), "m"(grace)
                   : "st");
  if (status & 0x4100u)
    return;
  if constexpr (Paired)
    if (paired_index == -1)
      return;

  if (!timed_rule_model(index) || !timed_rule_pose(timed_rule_model(index)))
    return;
  unsigned char *other;
  if constexpr (Paired) {
    if (!timed_rule_model(paired_index) ||
        !timed_rule_pose(timed_rule_model(paired_index)))
      return;
  } else {
    other = timed_rule_selected_model();
    if (!other || !timed_rule_pose(other))
      return;
  }

  auto *const pose = timed_rule_pose(timed_rule_model(index));
  if constexpr (Paired)
    other = timed_rule_model(paired_index);
  else
    other = timed_rule_selected_model();
  auto *const other_pose = timed_rule_pose(other);
  std::uint32_t other_laps = 0;
  if constexpr (Paired)
    other_laps = load_startup_record<std::uint32_t>(
        timed_rule_model(paired_index), 0x1a8a);
  const volatile float position_difference = static_cast<float>(
      static_cast<long double>(load_startup_record<float>(pose, 0x3c)) -
      load_startup_record<float>(other_pose, 0x3c));
  const volatile float fraction = static_cast<float>(
      position_difference /
      CRT_IMAGE(penalty_track_length_st0, penalty_track_length_st0)());
  const auto laps =
      load_startup_record<std::uint32_t>(timed_rule_model(index), 0x1a8a);
  if constexpr (!Paired)
    other_laps = load_startup_record<std::uint32_t>(other, 0x1a8a);
  const auto lap_difference =
      __builtin_bit_cast(std::int32_t, laps - other_laps);
  auto *const clock = timed_rule_clock(self, lane);
  volatile float distance;
  if (!timed_rule_positive_distance(
          static_cast<long double>(lap_difference) + fraction, distance)) {
    reset_environment_timer(clock);
    return;
  }

  bool expired = false;
  if (!timer_not_set(clock)) {
    expired =
        (compare_environment_time(read_environment_timer(clock),
                                  startup_record_field<double>(clock, 4)) &
         0x4100u) == 0;
    if (!expired) {
      const auto remaining = remaining_environment_time(clock);
      const auto flags = compare_environment_time(remaining, environment_zero);
      expired = ((flags & 0x4000u) != 0) != ((flags & 0x0400u) != 0);
    }
  }

  if (expired && static_cast<std::uint8_t>(option)) {
    auto &word = rule259_lane_word(self, lane);
    if ((word.value & 0xfff0u) == 0) {
      auto *const sibling = timed_rule_receiver<!Paired>();
      const auto scaled =
          static_cast<long double>(load_startup_record<float>(
              startup_zero_storage<CRT_IMAGE(0x00b8fa5cu, 0x00b8eaccu)>())) *
          distance;
      const bool sibling_has_kind =
          (load_startup_record<std::uint8_t>(sibling, 4 + 4 * lane) & 0xfu) !=
          0;
      const volatile float amount = static_cast<float>(scaled * 1.25L + 1.0L);
      if (sibling_has_kind) {
        if constexpr (Paired)
          apply_timed_rule_amount_004205d0(sibling, lane, amount);
        else
          apply_timed_rule_amount_00420960(sibling, lane, amount);
      } else {
        record_timed_rule_amount(word, amount);
        const auto kind = rule259_methods(self)->lane_has_kind(self, lane);
        word.value = (word.value & ~0x20000u) | ((kind & 1u) << 17);
      }
      reset_environment_timer(clock);
      return;
    }
  }
  if (timer_not_set(clock))
    store_startup_record(
        clock, 4, static_cast<double>(read_environment_timer(clock) + 1.0L));
}

// 00420600/00420990 dispatch the mode-zero lane entry for each eligible model.
template <bool Paired>
void __thiscall update_timed_rule(RuleReceiver259 *self) {
  if (!load_startup_record<std::uint8_t>(self, rule259_enable_offset) ||
      cut_course_race_mode() != 7 ||
      load_startup_record<std::int32_t>(timed_rule_session(), 0x3f54) == 7)
    return;
  void *cursor = nullptr;
  while (CRT_IMAGE(nr::physics::next_enabled_model_004f5f70,
                   next_enabled_model_004f5a80)(&cursor)) {
    auto *const model = static_cast<unsigned char *>(cursor);
    if (!load_startup_record<std::uint8_t>(model, 0x1233))
      continue;
    const auto lane = load_startup_record<std::int32_t>(model, 0x122e);
    if constexpr (Paired)
      update_timed_rule_lane_00420a10(self, lane, 0);
    else
      update_timed_rule_lane_00420680(self, lane, 0);
  }
}

template <bool Paired>
constexpr RuleMethods259 timed_rule_methods{rule259_filter,
                                            rule259_notify_lane,
                                            rule259_label,
                                            rule_label_id_zero,
                                            timed_rule_initialize_lane,
                                            timed_rule_finish_lane,
                                            timed_rule_reset,
                                            rule259_disable,
                                            update_timed_rule<Paired>,
                                            rule259_update_lane,
                                            rule259_kind_eight_or_nine,
                                            rule259_kind_nine,
                                            rule259_has_kind,
                                            timed_rule_configure,
                                            rule259_clear_lane,
                                            rule259_supports_lane};

template <bool Paired> void initialize_timed_rule(std::uint32_t label) {
  auto *const self = timed_rule_receiver<Paired>();
  for (std::uint32_t lane = 0; lane != rule259_lane_count; ++lane)
    store_startup_record(timed_rule_clock(self, lane), 0,
                         CRT_IMAGE(network::value_table_006eccf0,
                                   startup_flag_timer_methods_006ebcf0));
  store_startup_record(self, 0, &timed_rule_methods<Paired>);
  initialize_rule_label(self, label);
}

} // namespace

// The native mode-one callers are separate from CRT table dispatch. Keep these
// entries independently callable; the tick entries above pass mode zero.
__declspec(noinline) void __thiscall
apply_timed_rule_amount_004205d0(unsigned char *self, std::uint32_t lane,
                                 float amount) {
  timed_rule_receive_amount(self, lane, amount);
}

__declspec(noinline) void __thiscall
apply_timed_rule_amount_00420960(unsigned char *self, std::uint32_t lane,
                                 float amount) {
  timed_rule_receive_amount(self, lane, amount);
}

__declspec(noinline) void __thiscall
update_timed_rule_lane_00420680(unsigned char *self, std::int32_t lane,
                                std::uint32_t option) {
  update_timed_rule_lane<false>(self, lane, option);
}

__declspec(noinline) void __thiscall
update_timed_rule_lane_00420a10(unsigned char *self, std::int32_t lane,
                                std::uint32_t option) {
  update_timed_rule_lane<true>(self, lane, option);
}

// 0041B740 tail-jumps to 0041B750 in both images.
void __cdecl cpp_initializer_0041b740() {
  auto *const self =
      startup_zero_storage<CRT_IMAGE(0x0086d188u, 0x0086c1f8u)>();
  store_startup_record(
      self, 0u, &CRT_IMAGE(rule_methods_006ed0d0, rule_methods_006ec0d0));
  initialize_rule_label(self, 0x52a8);
  cut_course_qualify_only(self).value = 0;
}

// 0041B7A0 tail-jumps to 0041B7B0 in both images.
void __cdecl cpp_initializer_0041b7a0() {
  auto *const self =
      startup_zero_storage<CRT_IMAGE(0x0086cfc8u, 0x0086c038u)>();
  store_startup_record(
      self, 0u, &CRT_IMAGE(rule_methods_006ed110, rule_methods_006ec110));
  initialize_rule_label(self, 0x52a9);
}

// 0041B800 tail-jumps to 0041B810 in both images.
void __cdecl cpp_initializer_0041b800() {
  auto *const self =
      startup_zero_storage<CRT_IMAGE(0x0086bfa8u, 0x0086b018u)>();
  store_startup_record(
      self, 0u, &CRT_IMAGE(rule_methods_006ed150, rule_methods_006ec150));
  initialize_rule_label(self, 0x52aa);
}

// Main 006ED440 / Server 006EC440.
void __cdecl cpp_initializer_0041bd90() {
  initialize_timed_rule<false>(0x52b3);
}

// Main 006ED480 / Server 006EC480.
void __cdecl cpp_initializer_0041be00() { initialize_timed_rule<true>(0x52b4); }

// 0041C030 tail-jumps to 0041C040 in both images.
void __cdecl cpp_initializer_0041c030() {
  auto *const self =
      startup_zero_storage<CRT_IMAGE(0x0086e298u, 0x0086d308u)>();
  store_startup_record(
      self, 0u, &CRT_IMAGE(rule_methods_006ed600, rule_methods_006ec600));
  initialize_rule_label(self, rule259_label_id(self));
}

// 00440A30 copies the raw field-of-view default before its option is
// registered.
void __cdecl initialize_graphics_field_of_view_00440a20() {
  static const std::uint32_t initial = 0x42820000u;
  reinterpret_cast<volatile ProfileWord *>(
      startup_zero_storage<CRT_IMAGE(0x00894ee8, 0x00893f58)>())
      ->raw = static_cast<const volatile std::uint32_t &>(initial);
}

// The other side negates the stored X but the still-extended Y.
void __cdecl CRT_IMAGE(initialize_wheel_points_005629c0,
                       initialize_wheel_points_005624d0)() {
  auto *points = reinterpret_cast<volatile float *>(
      startup_zero_storage<CRT_IMAGE(0x00c533c8u, 0x00c52438u)>());
  using Inches = LiteralRead<float, 0x3cd013a9u>;
  const auto x = static_cast<long double>(Inches::load()) *
                 LiteralRead<float, 0x425c0000u>::load();
  volatile float rounded_x = static_cast<float>(x);
  points[0] = static_cast<float>(x);
  const auto y = static_cast<long double>(Inches::load()) *
                 LiteralRead<float, 0x41ec0000u>::load();
  points[3] = rounded_x;
  points[1] = static_cast<float>(y);
  const auto z = -(static_cast<long double>(Inches::load()) *
                   LiteralRead<float, 0x41580000u>::load());
  points[2] = static_cast<float>(z);
  points[4] = static_cast<float>(-y);
  points[5] = static_cast<float>(z);
  const auto other_x = -rounded_x;
  points[6] = other_x;
  points[7] = static_cast<float>(y);
  points[8] = static_cast<float>(z);
  points[9] = other_x;
  points[10] = static_cast<float>(-y);
  points[11] = static_cast<float>(z);
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
void __cdecl start_sound_bank_pool_004ea280() {
  initialize_fixed_pool<0x009ae380, 0x009ae394, 0x9c488, 0x7c4,
                        PoolLayout::HeadAndTail>();
}
void __cdecl publish_sound_bank_pool_004ea300() {
  publish_fixed_pool<0x00a4a81c, 0x009ae380>();
}
void __cdecl start_model_bank_parent_pool_004efc40() {
  initialize_fixed_pool<0x00a6b2d8, 0x00a6b2ec, 0x3c60, 0x30,
                        PoolLayout::HeadAndTail>();
}
void __cdecl publish_model_bank_parent_pool_004efcc0() {
  publish_fixed_pool<0x00a6b2d0, 0x00a6b2d8>();
}
void __cdecl start_menu_voice_pool_004f0060() {
  initialize_fixed_pool<0x00a6ef50, 0x00a6ef64, 0x56c00, 0x15b,
                        PoolLayout::HeadAndTail>();
}
void __cdecl publish_menu_voice_pool_004f00e0() {
  publish_fixed_pool<0x00ac5b64, 0x00a6ef50>();
}
void __cdecl start_backend_two_pool_004f3730() {
  initialize_fixed_pool<0x00acb9fc, 0x00acba10, 8, 4,
                        PoolLayout::HeadAndTail>();
}
void __cdecl start_backend_three_pool_004f3e90() {
  initialize_fixed_pool<0x00acba2c, 0x00acba40, 8, 4,
                        PoolLayout::HeadAndTail>();
}
void __cdecl start_backend_one_pool_004f4710() {
  initialize_fixed_pool<0x00acba5c, 0x00acba70, 8, 4,
                        PoolLayout::HeadAndTail>();
}
void __cdecl start_collision_link_pool_005775f0() {
  initialize_fixed_pool<0x00d26b80, 0x00d26b90, 0xddd0, 0x5b,
                        PoolLayout::Head>();
}
void __cdecl publish_collision_link_pool_00577670() {
  publish_fixed_pool<0x00c7d7f8, 0x00d26b80>();
}
#endif

#define GRAPHICS_PROFILE(name, main_address, server_address, main_value,       \
                         server_value, key_text, description_text)             \
  std::int32_t __cdecl name() {                                                \
    static char section[] = "Graphics";                                        \
    static char key[] = key_text;                                              \
    static char description[] = description_text;                              \
    return start_configured_profile<CRT_IMAGE(main_address, server_address)>(  \
        CRT_IMAGE(main_value, server_value), 10, section, key, description);   \
  }

GRAPHICS_PROFILE(start_board_index_0043e0a0, 0x00894b00, 0x00893b70,
                 game_configuration_0072c310.value_0072c310,
                 game_configuration_0072b310.adapter, "boardIndex",
                 "Which Display Adapter?")
GRAPHICS_PROFILE(start_desktop_depth_0043e120, 0x00894cec, 0x00893d5c,
                 game_configuration_0072c310.desktop_depth_0072c314,
                 game_configuration_0072b310.desktop_depth, "lastDesktopBPP",
                 "Reruns config if doesn't match.")
GRAPHICS_PROFILE(start_full_screen_0043e1a0, 0x00894b68, 0x00893bd8,
                 game_configuration_0072c310.option_0072c318,
                 game_configuration_0072b310.window_option, "fullScreen",
                 "fullscreen?")
GRAPHICS_PROFILE(start_scale_ui_0043e220, 0x00894c40, 0x00893cb0,
                 session_window_mode_0072c328, session_window_mode_0072b328,
                 "scaleUI", "scale UI to driving mode?")
GRAPHICS_PROFILE(start_software_cursor_0043e2a0, 0x00894c78, 0x00893ce8,
                 game_main_state_00894ce4.value_00894d20,
                 window_input_option_00893d90, "softwareCursor",
                 "use software cursor?")
GRAPHICS_PROFILE(start_window_x_0043e320, 0x00894b98, 0x00893c08,
                 game_main_state_00894ce4.value_00894d24, window_x_00893d94,
                 "windowTopLeftX", "Window's top left x")
GRAPHICS_PROFILE(start_window_y_0043e3a0, 0x00894bdc, 0x00893c4c,
                 game_main_state_00894ce4.value_00894d28, window_y_00893d98,
                 "windowTopLeftY", "Window's top left y")
GRAPHICS_PROFILE(start_window_width_0043e420, 0x00894ca8, 0x00893d18,
                 game_configuration_0072c310.width_0072c31c,
                 game_configuration_0072b310.width, "windowWidth",
                 "Window's width")
GRAPHICS_PROFILE(start_window_height_0043e4a0, 0x00894b38, 0x00893ba8,
                 game_configuration_0072c310.height_0072c320,
                 game_configuration_0072b310.height, "windowHeight",
                 "Window's height")
GRAPHICS_PROFILE(start_window_depth_0043e520, 0x00894c0c, 0x00893c7c,
                 game_configuration_0072c310.value_0072c324,
                 game_configuration_0072b310.depth, "windowDepth",
                 "Color depth")

#undef GRAPHICS_PROFILE

#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
__declspec(noinline) const void *__cdecl read_graphics_session_004552c0() {
  return startup_zero_storage<0x008b0b78u>();
}
#endif

extern const std::int32_t CRT_IMAGE(graphics_world_weights_006ef4ac,
                                    graphics_world_weights_006ee4ac)[3]{100, 50,
                                                                        0};
extern const double CRT_IMAGE(graphics_draw_behind_scale_006ef4c0,
                              graphics_draw_behind_scale_006ee4c0) = 0.7;

__declspec(noinline) std::int32_t __cdecl
set_graphics_render_weight_004417e0(std::int32_t value) {
  value = clamp_graphics(value, 0, 100);
  GraphicsDefault<617>::live() = value;
  return value;
}

__declspec(noinline) std::int32_t __cdecl
set_graphics_draw_behind_00441980(std::int32_t value) {
  value = clamp_graphics(value, 0, 100);
  GraphicsDefault<621>::live() = value;
  return value;
}

__declspec(noinline) std::int32_t __cdecl
derive_graphics_draw_behind_004414e0() {
  long double scaled;
  __asm__ volatile("fildl %1; fmull %2"
                   : "=t"(scaled)
                   : "m"(GraphicsDefault<620>::live()),
                     "m"(CRT_IMAGE(graphics_draw_behind_scale_006ef4c0,
                                   graphics_draw_behind_scale_006ee4c0)));
  return set_graphics_draw_behind_00441980(static_cast<std::int32_t>(
      nr2003::core::binding_truncate_integer(scaled)));
}

__declspec(noinline) std::int32_t __cdecl
set_graphics_shadow_method_00441d10(std::int32_t value) {
  GraphicsDefault<636>::live() = value;
  return value;
}

__declspec(noinline) std::int32_t __cdecl
set_graphics_shadow_options_00441d20(std::int32_t value) {
  value = clamp_graphics(value, 0, 7);
  GraphicsDefault<637>::live() = value;
  return value;
}

__declspec(noinline) void __fastcall
reset_graphics_default_set_00442290(RtsProfileDefaultSet *, void *) {
  using Car = GraphicsDefault<615>;
  using Mirror = GraphicsDefault<613>;
  using World = GraphicsDefault<618>;
  using RenderWeight = GraphicsDefault<617>;
  using TrackObjects = GraphicsDefault<614>;
  using OpponentCrew = GraphicsDefault<616>;
  using Filtering = GraphicsDefault<598>;
  using OpponentsAhead = GraphicsDefault<622>;
  using OpponentsBehind = GraphicsDefault<623>;
  using DrawAhead = GraphicsDefault<620>;
  using DrawBehind = GraphicsDefault<621>;
  using Steering = GraphicsDefault<610>;
  using AnimatedObjects = GraphicsDefault<611>;
  using PitCrew = GraphicsDefault<609>;
  using Debris = GraphicsDefault<608>;
  using Dust = GraphicsDefault<605>;
  using Dirt = GraphicsDefault<604>;
  using Sparks = GraphicsDefault<606>;
  using SkidMarks = GraphicsDefault<607>;
  using Smoke = GraphicsDefault<603>;
  using Windshield = GraphicsDefault<612>;
  using TrackLighting = GraphicsDefault<625>;
  using TrackSpecular = GraphicsDefault<626>;
  using LensFx = GraphicsDefault<624>;
  using CarReflections = GraphicsDefault<599>;
  using StructureReflections = GraphicsDefault<600>;
  using Shadows = GraphicsDefault<597>;
  using Lightmaps = GraphicsDefault<601>;
  using ShadowMethod = GraphicsDefault<636>;
  using ShadowOptions = GraphicsDefault<637>;
  using CockpitShadow = GraphicsDefault<638>;
  using MaxShadowLod = GraphicsDefault<640>;
  using ShadowTexture = GraphicsDefault<643>;

  const auto *const system = static_cast<const volatile std::int32_t *>(
      read_graphics_session_004552c0());
  Car::live() = clamp_graphics(system[0x28 / 4], 0, 2);
  const auto car_default = Car::capture();
  const auto mirror = system[0x2c / 4];
  Car::store(car_default);
  const auto mirror_level = clamp_graphics(mirror, 0, 2);
  const auto *const mirror_live = Mirror::destination();
  Mirror::live() = mirror_level;
  Mirror::store(*mirror_live);

  const auto world = clamp_graphics(system[0x30 / 4], 0, 2);
  const auto *const world_live = World::destination();
  World::live() = world;
  const volatile auto *const weights = CRT_IMAGE(
      graphics_world_weights_006ef4ac, graphics_world_weights_006ee4ac);
  const auto weight = weights[world];
  World::store(*world_live);
  set_graphics_render_weight_004417e0(weight);
  const auto *const weight_live = RenderWeight::destination();
  const auto objects = system[0x34 / 4];
  RenderWeight::store(*weight_live);
  TrackObjects::live() = clamp_graphics(objects, 0, 2);
  const auto objects_default = TrackObjects::capture();
  const auto crew = system[0x38 / 4];
  TrackObjects::store(objects_default);
  const auto crew_level = clamp_graphics(crew, 0, 2);
  const auto *const crew_live = OpponentCrew::destination();
  OpponentCrew::live() = crew_level;
  OpponentCrew::store(*crew_live);

  const auto filtering = system[0x3c / 4];
  Filtering::live() = filtering == 0 ? 0 : filtering == 2 ? 2 : 1;
  Filtering::snapshot();
  const auto ahead = clamp_graphics(system[0x40 / 4], 5, 42);
  const auto *const ahead_live = OpponentsAhead::destination();
  OpponentsAhead::live() = ahead;
  const auto behind = system[0x44 / 4];
  OpponentsAhead::store(*ahead_live);
  OpponentsBehind::live() = clamp_graphics(behind, 2, 42);
  const auto behind_default = OpponentsBehind::capture();
  const auto draw_ahead = system[0x48 / 4];
  OpponentsBehind::store(behind_default);
  const auto distance = clamp_graphics(draw_ahead, 0, 100);
  const auto *const draw_live = DrawAhead::destination();
  DrawAhead::live() = distance;
  DrawAhead::store(*draw_live);
  derive_graphics_draw_behind_004414e0();

  // These defaults mix old and new samples, including delayed old stores.
  const auto *const draw_behind_live = DrawBehind::destination();
  const auto steering = system[0x4c / 4];
  const auto draw_behind_default = *draw_behind_live;
  const auto *const steering_live = Steering::destination();
  DrawBehind::store(draw_behind_default);
  TrackSpecular::live() = 0;
  const auto steering_default = *steering_live;
  const auto *const animated_live = AnimatedObjects::destination();
  Steering::store(steering_default);
  const auto animated = system[0x50 / 4];
  const auto animated_default = *animated_live;
  const auto pit_crew = system[0x54 / 4];
  Steering::live() = steering != 0;
  AnimatedObjects::store(animated_default);
  const auto *const pit_live = PitCrew::destination();
  AnimatedObjects::live() = animated != 0;
  const auto pit_default = *pit_live;
  const auto *const debris_live = Debris::destination();
  PitCrew::live() = pit_crew != 0;
  const auto particles = system[0x58 / 4] != 0;
  PitCrew::store(pit_default);
  const auto debris_default = *debris_live;
  const auto *const dust_live = Dust::destination();
  Debris::store(debris_default);
  const auto dust_default = *dust_live;
  const auto *const dirt_live = Dirt::destination();
  Debris::live() = particles;
  Dust::live() = particles;
  Dirt::live() = particles;
  Sparks::live() = particles;
  const auto *const sparks_live = Sparks::destination();
  Dust::store(dust_default);
  const auto dirt_default = *dirt_live;
  const auto sparks_default = *sparks_live;
  const auto *const skid_live = SkidMarks::destination();
  Dirt::store(dirt_default);
  const auto skid = system[0x5c / 4];
  Sparks::store(sparks_default);
  const auto skid_default = *skid_live;
  const auto *const smoke_live = Smoke::destination();
  SkidMarks::store(skid_default);
  const auto smoke = system[0x60 / 4];
  const auto smoke_default = *smoke_live;
  const auto windshield = system[0x64 / 4];
  SkidMarks::live() = skid != 0;
  Smoke::store(smoke_default);
  Smoke::live() = smoke != 0;
  const auto *const windshield_live = Windshield::destination();
  const auto windshield_default = *windshield_live;
  const auto *const lighting_live = TrackLighting::destination();
  Windshield::live() = windshield != 0;
  TrackLighting::live() = system[0x68 / 4] != 0;
  const auto *const specular_live = TrackSpecular::destination();
  Windshield::store(windshield_default);
  const auto lighting_default = *lighting_live;
  const auto specular_default = *specular_live;
  TrackLighting::store(lighting_default);
  const auto lens = system[0x70 / 4];
  TrackSpecular::store(specular_default);
  const auto lens_default = LensFx::capture();
  const auto *const car_reflect_live = CarReflections::destination();
  LensFx::store(lens_default);
  const auto car_reflections = system[0x74 / 4];
  const auto car_reflect_default = *car_reflect_live;
  const auto structure_reflections = system[0x78 / 4];
  LensFx::live() = lens != 0;
  CarReflections::store(car_reflect_default);
  CarReflections::live() = car_reflections != 0;
  const auto *const structure_reflect_live =
      StructureReflections::destination();
  const auto structure_reflect_default = *structure_reflect_live;
  const auto *const shadows_live = Shadows::destination();
  StructureReflections::live() = structure_reflections != 0;
  const auto shadows = system[0x7c / 4];
  StructureReflections::store(structure_reflect_default);
  Shadows::store(*shadows_live);
  const auto lightmaps = system[0x80 / 4];
  Shadows::live() = shadows != 0;
  const auto *const lightmaps_live = Lightmaps::destination();
  Lightmaps::live() = lightmaps != 0;
  const auto method = system[0x84 / 4];
  Lightmaps::store(*lightmaps_live);

  set_graphics_shadow_method_00441d10(method != 0 ? 2 : 0);
  ShadowMethod::snapshot();
  set_graphics_shadow_options_00441d20(system[0x88 / 4] != 0 ? 7 : 5);
  const auto options_default = ShadowOptions::capture();
  const auto cockpit = system[0x8c / 4];
  const auto *const cockpit_live = CockpitShadow::destination();
  ShadowOptions::store(options_default);
  const auto cockpit_default = *cockpit_live;
  CockpitShadow::live() = cockpit != 0;
  CockpitShadow::store(cockpit_default);
  const auto lod = clamp_graphics(system[0x90 / 4], 5, 20);
  const auto *const lod_live = MaxShadowLod::destination();
  const auto texture = system[0x94 / 4];
  MaxShadowLod::live() = lod;
  MaxShadowLod::store(*lod_live);
  if (texture < 50) {
    ShadowTexture::live() = 32;
    ShadowTexture::snapshot();
  } else {
    const auto *const texture_live = ShadowTexture::destination();
    ShadowTexture::live() = texture < 100 ? 64 : 128;
    ShadowTexture::store(*texture_live);
  }
}

RtsProfileDefaultSet *__fastcall
delete_graphics_default_set_004426c0(RtsProfileDefaultSet *set, void *,
                                     std::uint8_t flags) {
  ::destroy_player_defaults(set, nullptr);
  if ((*static_cast<const volatile std::uint8_t *>(&flags) & 1) && set)
    ::_memFree(set);
  return set;
}

extern void *const CRT_IMAGE(graphics_default_methods_006ef4b8,
                             graphics_default_methods_006ee4b8)[2]{
    reinterpret_cast<void *>(delete_graphics_default_set_004426c0),
    reinterpret_cast<void *>(reset_graphics_default_set_00442290)};

__declspec(noinline) void __cdecl construct_graphics_default_set_00441450() {
  auto *const set = reinterpret_cast<RtsProfileDefaultSet *>(
      startup_zero_storage<graphics_default_set>());
  ::construct_player_defaults(set, nullptr);
  static_cast<volatile RtsProfileDefaultSet *>(set)->table = CRT_IMAGE(
      graphics_default_methods_006ef4b8, graphics_default_methods_006ee4b8);
}

void __cdecl finish_graphics_default_set_00441480() {
  ::destroy_player_defaults(reinterpret_cast<RtsProfileDefaultSet *>(
                                startup_zero_storage<graphics_default_set>()),
                            nullptr);
}

__declspec(noinline) void __cdecl register_graphics_default_set_00441470() {
  CRT_IMAGE(register_exit_006c4f40,
            register_exit_006c4a50)(finish_graphics_default_set_00441480);
}

void __cdecl cpp_initializer_00441440() {
  construct_graphics_default_set_00441450();
  [[clang::musttail]] return register_graphics_default_set_00441470();
}

void __cdecl reset_graphics_defaults_00441490() {
  auto *const set = reinterpret_cast<RtsProfileDefaultSet *>(
      startup_zero_storage<graphics_default_set>());
  reset_graphics_default_set_00442290(set, nullptr);
}

void __cdecl CRT_IMAGE(initialize_account_state_004910c0,
                       initialize_account_state_00491050)() {
  start_account_state();
}

void __cdecl CRT_IMAGE(initialize_account_default_set_004911a0,
                       initialize_account_default_set_00491130)() {
  start_account_default_set();
}

void __cdecl initialize_sound_voice_defaults_00443cb0() {
  auto *const set = reinterpret_cast<RtsProfileDefaultSet *>(
      startup_zero_storage<sound_voice_set>());
  ::construct_player_defaults(set, nullptr);
  static_cast<volatile RtsProfileDefaultSet *>(set)->table =
      sound_voice_default_methods;
  CRT_IMAGE(register_exit_006c4f40,
            register_exit_006c4a50)(finish_sound_voice_default_set_00443cf0);
}

// Main and Server 00454D70 clear seven words in the session profile.
void __cdecl reset_session_profile_00454d70() {
  auto *const profile = reinterpret_cast<volatile std::uint32_t *>(
      startup_zero_storage<CRT_IMAGE(0x008b0b78u, 0x008afbe8u)>());
  profile[0] = 0;
  profile[2] = 0;
  profile[4] = 0;
  profile[6] = 0;
  profile[7] = 0;
  profile[8] = 0;
  profile[9] = 0;
}

// Main and Server 004638D0 jump to 004638E0–0046392B.
void __cdecl initialize_chat_pad_layouts_004638d0() {
  auto *const layouts =
      startup_zero_storage<CRT_IMAGE(0x008b5840u, 0x008b48b0u)>();
  for (unsigned offset = 0; offset != 0xc0; offset += 0x60) {
    auto *const row =
        reinterpret_cast<volatile std::uint32_t *>(layouts + offset);
    row[0] = 0;
    row[1] = 0;
    row[2] = 0;
    row[3] = 0;
    row[4] = 0;
    row[5] = 0;
    row[6] = 0;
    row[7] = 0;
    row[9] = 0;
    row[10] = 0;
    row[12] = 0;
    row[13] = 0;
    row[14] = 0;
    row[15] = 0;
  }
}

namespace {
void __cdecl CRT_IMAGE(finish_replay_standings_004772c0,
                       finish_replay_standings_00477290)() {
  // Row 1142 shares this guard byte.
  constexpr auto guard_address = CRT_IMAGE(0x008b96a1u, 0x008b8711u);
  auto &guard = startup_record_field<std::uint8_t>(
      startup_zero_storage<guard_address, 1>());
  const auto prior = guard.value;
  if ((prior & 0x02u) == 0)
    guard.value = static_cast<std::uint8_t>(prior | 0x02u);
}
} // namespace

void __cdecl CRT_IMAGE(initialize_replay_standings_00477290,
                       initialize_replay_standings_00477260)() {
  // Main 004BF730 / Server 004BF690.
  CRT_IMAGE(replay_standings_module_0074253c,
            replay_standings_module_007415a4) = 7;
  auto *const home =
      startup_zero_storage<CRT_IMAGE(0x008b99a0u, 0x008b8a10u)>();
  store_startup_record<std::uint32_t>(home, 0, 0);
  store_startup_record<std::uint32_t>(home, 4, 0);
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(CRT_IMAGE(
      finish_replay_standings_004772c0, finish_replay_standings_00477290));
}

struct BufferedAudioStream;

// Main 005CFE16/005CFE1C and Server 005CF926/005CF92C jump directly to these
// imports.
extern "C" BufferedAudioStream *(__thiscall *buffered_audio_stream_construct)(
    BufferedAudioStream *, std::uint32_t, bool, bool);
extern "C" void(__thiscall *buffered_audio_stream_destroy)(
    BufferedAudioStream *);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_buffered_audio_stream_construct=__imp_??0cBufferedStreamingReadFromFile@@QAE@I_N0@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_buffered_audio_stream_destroy=__imp_??1cBufferedStreamingReadFromFile@@UAE@XZ")

namespace {
constexpr auto credits_stream = CRT_IMAGE(0x008b5a34u, 0x008b4aa4u);
constexpr auto end_event_stream = CRT_IMAGE(0x008b8110u, 0x008b7180u);
constexpr auto garage_stream = CRT_IMAGE(0x008b9a3cu, 0x008b8aacu);
constexpr auto main_menu_stream = CRT_IMAGE(0x008c5b3cu, 0x008c4bacu);

template <std::uint32_t Address> BufferedAudioStream *buffered_audio_stream() {
  static_assert(Address + 0x33u <= zero_address + 0x84f000);
  return reinterpret_cast<BufferedAudioStream *>(
      startup_zero_storage<Address>());
}

void __cdecl finish_credits_stream_00465eb0() {
  buffered_audio_stream_destroy(buffered_audio_stream<credits_stream>());
}

void __cdecl finish_end_event_stream_00466740() {
  buffered_audio_stream_destroy(buffered_audio_stream<end_event_stream>());
}

void __cdecl CRT_IMAGE(finish_garage_stream_0047cb20,
                       finish_garage_stream_0047caf0)() {
  buffered_audio_stream_destroy(buffered_audio_stream<garage_stream>());
}

void __cdecl CRT_IMAGE(finish_main_menu_stream_004888e0,
                       finish_main_menu_stream_004888b0)() {
  buffered_audio_stream_destroy(buffered_audio_stream<main_menu_stream>());
}
} // namespace

void __cdecl initialize_credits_stream_00465e70() {
  buffered_audio_stream_construct(buffered_audio_stream<credits_stream>(),
                                  0xe5b0u, false, true);
  CRT_IMAGE(register_exit_006c4f40,
            register_exit_006c4a50)(finish_credits_stream_00465eb0);
}

void __cdecl initialize_end_event_stream_00466700() {
  buffered_audio_stream_construct(buffered_audio_stream<end_event_stream>(),
                                  0xac44u, false, true);
  CRT_IMAGE(register_exit_006c4f40,
            register_exit_006c4a50)(finish_end_event_stream_00466740);
}

// uigarage.pmf uses the same RTS stream type as credits and end-event audio.
void __cdecl CRT_IMAGE(initialize_garage_stream_0047cae0,
                       initialize_garage_stream_0047cab0)() {
  buffered_audio_stream_construct(buffered_audio_stream<garage_stream>(),
                                  0xe5b0u, true, true);
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      CRT_IMAGE(finish_garage_stream_0047cb20, finish_garage_stream_0047caf0));
}

// Startup row 1268 constructs the buffered stream for uimain.pmf.
void __cdecl CRT_IMAGE(cpp_initializer_004888a0, cpp_initializer_00488870)() {
  buffered_audio_stream_construct(buffered_audio_stream<main_menu_stream>(),
                                  0xac44u, false, true);
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(CRT_IMAGE(
      finish_main_menu_stream_004888e0, finish_main_menu_stream_004888b0));
}

// Main 00572350 / Server 00571E60 clear only the scene pointer in each row.
void __cdecl CRT_IMAGE(clear_track_scene_slots_00572350,
                       clear_track_scene_slots_00571e60)() {
  auto *const rows =
      startup_zero_storage<CRT_IMAGE(0x00c71010u, 0x00c70080u)>();
  for (unsigned offset = 0; offset != 16 * 0x104; offset += 0x104) {
    *reinterpret_cast<void *volatile *>(rows + offset) = nullptr;
  }
}

// Main 00547DE0 / Server 005478F0 set damage scale to one.
void __cdecl CRT_IMAGE(initialize_damage_scale_00547de0,
                       initialize_damage_scale_005478f0)() {
  auto *const scale = reinterpret_cast<volatile float *>(
      startup_zero_storage<CRT_IMAGE(0x00bef700u, 0x00bee770u)>());
  *scale = 1.0f;
}

// Main 005F6A50 / Server 005F6560 copy the live word, not its initial value.
void __cdecl CRT_IMAGE(copy_startup_word_005f6a50,
                       copy_startup_word_005f6560)() {
  auto *const state = reinterpret_cast<volatile std::uint32_t *>(
      startup_zero_storage<CRT_IMAGE(0x00f72130u, 0x00f711a0u)>());
  state[0] = state[1];
}

using TrackTimerCallback = void(__cdecl *)(void *);
struct TrackStartupTimer {
  std::uint32_t period;
  TrackTimerCallback callback;
  TrackStartupTimer *first;
  TrackStartupTimer *next;
  const char *name;
};
static_assert(sizeof(TrackStartupTimer) == 0x14 &&
              offsetof(TrackStartupTimer, name) == 0x10);

template <std::uint32_t Address>
void initialize_track_timer(const char *name, std::uint32_t period,
                            TrackTimerCallback callback) {
  auto &timer = *reinterpret_cast<volatile TrackStartupTimer *>(
      startup_zero_storage<Address>());
  timer.name = name;
  timer.period = period;
  timer.callback = callback;
  timer.next = nullptr;
  timer.first = nullptr;
}

// 004F7A50 / 004F7560 and 004F7A60 / 004F7570 each contain one RET.
void __cdecl CRT_IMAGE(driver_mistake_tick_004f7a50,
                       driver_mistake_tick_004f7560)(void *) {}
void __cdecl CRT_IMAGE(driver_modifiers_tick_004f7a60,
                       driver_modifiers_tick_004f7570)(void *) {}

// 0050ED30 / 0050E840.
void __cdecl CRT_IMAGE(initialize_master_track_timer_0050ed30,
                       initialize_master_track_timer_0050e840)() {
  initialize_track_timer<CRT_IMAGE(0x00b9300cu, 0x00b9207cu)>("master", 1,
                                                              nullptr);
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
void __cdecl choose_mechanical_problem_0052ee40(void *);
void __cdecl update_mechanical_problems_0052ef40(void *);
#else
void __cdecl choose_mechanical_problem_0052f330(void *);
#endif

void __cdecl CRT_IMAGE(initialize_mechanical_problem_timer_0050ed70,
                       initialize_mechanical_problem_timer_0050e880)() {
  initialize_track_timer<CRT_IMAGE(0x00b93038u, 0x00b920a8u)>(
      "mechanical problems", 0x870,
      CRT_IMAGE(choose_mechanical_problem_0052f330,
                choose_mechanical_problem_0052ee40));
}

void __cdecl CRT_IMAGE(initialize_mechanical_update_timer_0050edb0,
                       initialize_mechanical_update_timer_0050e8c0)() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const auto callback = update_mechanical_problems_0052ef40;
#else
  // The Main callback ignores the timer's cdecl argument.
  const auto callback = reinterpret_cast<TrackTimerCallback>(
      nr::physics::update_model_wear_0052f430);
#endif
  initialize_track_timer<CRT_IMAGE(0x00b8fbe0u, 0x00b8ec50u)>(
      "update_mechanical_problems", 0x24, callback);
}

// 0050EDF0 / 0050E900.
void __cdecl CRT_IMAGE(initialize_driver_mistake_timer_0050edf0,
                       initialize_driver_mistake_timer_0050e900)() {
  initialize_track_timer<CRT_IMAGE(0x00b92ff8u, 0x00b92068u)>(
      "driver mistake", 0x12,
      CRT_IMAGE(driver_mistake_tick_004f7a50, driver_mistake_tick_004f7560));
}

// 0050EE30 / 0050E940.
void __cdecl CRT_IMAGE(initialize_driver_modifiers_timer_0050ee30,
                       initialize_driver_modifiers_timer_0050e940)() {
  initialize_track_timer<CRT_IMAGE(0x00b8fbbcu, 0x00b8ec2cu)>(
      "driver modifiers", 0x870,
      CRT_IMAGE(driver_modifiers_tick_004f7a60,
                driver_modifiers_tick_004f7570));
}

// 0056BD40 / 0056B850 give the series list its own live count.
void __cdecl CRT_IMAGE(publish_series_count_0056bd40,
                       publish_series_count_0056b850)() {
  auto *const state =
      startup_zero_storage<CRT_IMAGE(0x00c5ca24u, 0x00c5ba94u)>();
  *reinterpret_cast<unsigned char *volatile *>(state) = state + 0x10;
}

template <std::uint32_t Address> void clear_session_model_pool() {
  volatile auto *const used = startup_zero_storage<Address>();
  auto *const marks = used + 32;
  for (unsigned i = 0; i != 32; ++i) {
    marks[i] = 0;
    used[i] = 0;
  }
  *reinterpret_cast<volatile std::uint32_t *>(marks + 32) = 0;
}

// 00584D80 / 00584890 reset the secondary pool.
void __cdecl CRT_IMAGE(reset_secondary_model_pool_00584d80,
                       reset_secondary_model_pool_00584890)() {
  clear_session_model_pool<CRT_IMAGE(0x00d7cae0u, 0x00d7bb50u)>();
}

// 00584DB0 / 005848C0 reset the primary pool.
void __cdecl CRT_IMAGE(reset_primary_model_pool_00584db0,
                       reset_primary_model_pool_005848c0)() {
  clear_session_model_pool<CRT_IMAGE(0x00d77588u, 0x00d765f8u)>();
}

void __cdecl CRT_IMAGE(start_poll_pass_percent_005a8120,
                       start_poll_pass_percent_005a7c30)() {
  auto &percentage = CRT_IMAGE(nr2003::core::server_phase_percentage_00751ac4,
                               nr2003::server::race_service_percent_00750b2c);
  const auto &scale = CRT_IMAGE(nr2003::menus::audio_percent_scale_006ea4a4,
                                nr2003::server::session_percent_006e94a4);
  auto &fraction = *reinterpret_cast<volatile float *>(
      startup_zero_storage<CRT_IMAGE(0x00e0c1d8u, 0x00e0b248u)>());
  fraction = static_cast<float>(percentage) * scale;

  static char section[] = "SERVER";
  static char key[] = "poll_pass_percent";
  static char description[] = "50 to 99 - must be higher than this to pass";
  start_configured_profile<CRT_IMAGE(0x00e0c14cu, 0x00e0b1bcu)>(
      percentage, 0, section, key, description);
}

// 005CC2E0 / 005CBDF0. Clear the ten-byte IPX address without writing past it.
void __cdecl CRT_IMAGE(reset_discovery_ipx_005cc2e0,
                       reset_discovery_ipx_005cbdf0)() {
  constexpr auto address = CRT_IMAGE(0x00f5a714u, 0x00f59784u);
  constexpr std::uint8_t empty[10]{};
  __builtin_memcpy(startup_zero_storage<address>(), empty, sizeof empty);
}

namespace {
template <std::uint32_t Address, class T = std::uint8_t>
volatile T &session_voice_cell() {
  return *reinterpret_cast<volatile T *>(
      startup_zero_storage<Address, alignof(T)>());
}

struct SessionVoiceReference {
  using Delete = void *(__thiscall *)(SessionVoiceReference *, std::uint32_t);
  const volatile Delete *volatile methods;
  volatile std::uint32_t count;
};
static_assert(sizeof(SessionVoiceReference) == 8);

constexpr auto session_voice_holder = CRT_IMAGE(0x0089e478u, 0x0089d4e8u);
constexpr auto session_voice_state_flag = CRT_IMAGE(0x0089e46cu, 0x0089d4dcu);

// 00452FF0 releases through Main 004ED160 / Server 004ECC70.
void __cdecl finish_session_voice_holder_00452ff0() {
  auto &guard = session_voice_cell<CRT_IMAGE(0x0089e459u, 0x0089d4c9u)>();
  const auto prior = guard;
  if (prior & 1u)
    return;
  guard = static_cast<std::uint8_t>(prior | 1u);

  auto *const voice =
      session_voice_cell<session_voice_holder, SessionVoiceReference *>();
  if (!voice)
    return;
  const auto remaining = voice->count - 1u;
  voice->count = remaining;
  if (!remaining)
    voice->methods[0](voice, 1u);
}

// 00453060 -> 00453870.
void __cdecl finish_session_voice_state_00453060() {
  session_voice_cell<session_voice_state_flag>() = 0;
}
} // namespace

std::int32_t __cdecl start_session_voice_holder_00452fc0() {
  // 00452FD0 clears the holder via Main 004ED0C0 / Server 004ECBD0.
  session_voice_cell<session_voice_holder, SessionVoiceReference *>() = nullptr;
  return CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      finish_session_voice_holder_00452ff0);
}

std::int32_t __cdecl start_session_voice_state_00453030() {
  // 00453040 -> 00453820, beginning with setters 004548D0 and 004548E0.
  session_voice_cell<CRT_IMAGE(0x0089e458u, 0x0089d4c8u)>() = 1;
  session_voice_cell<CRT_IMAGE(0x008a1a44u, 0x008a0ab4u)>() = 1;
  session_voice_cell<session_voice_state_flag>() = 0;
  session_voice_cell<CRT_IMAGE(0x0089e465u, 0x0089d4d5u)>() = 0;
  session_voice_cell<CRT_IMAGE(0x008a393cu, 0x008a29acu)>() = 0;
  session_voice_cell<CRT_IMAGE(0x0089e45cu, 0x0089d4ccu), std::int32_t>() = -1;
  session_voice_cell<CRT_IMAGE(0x008a19c0u, 0x008a0a30u), std::uint32_t>() = 0;
  session_voice_cell<CRT_IMAGE(0x008a19bdu, 0x008a0a2du)>() = 1;
  session_voice_cell<CRT_IMAGE(0x008a1a48u, 0x008a0ab8u), std::uint16_t>() = 0;
  session_voice_cell<CRT_IMAGE(0x0089e460u, 0x0089d4d0u), std::uint32_t>() = 0;
  return CRT_IMAGE(register_exit_006c4f40,
                   register_exit_006c4a50)(finish_session_voice_state_00453060);
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
int __cdecl start_streaming_profile_00452ef0() {
  static char section[] = "SPCC";
  static char key[] = "EnableStreaming";
  static char description[] =
      "set to 1 to enable SPCC streaming (reduces memory footprint)";
  return start_configured_profile<0x008a29b0u>(sound_dispatch_enabled_00731a3a,
                                               10, section, key, description);
}

int __cdecl start_tapi_rate_profile_005c81c0() {
  static char section[] = "Communications";
  static char key[] = "assumedModemConnectSpeed";
  static char description[] = "Assume modems connect at this bps";
  return start_profile_option<StartupProfile::Integer, 0x00f565a8u, 0x00f56618u,
                              0, ProfileLoad::Value, 2, 0>(0, section, key,
                                                           description);
}

int __cdecl start_discovery_target_profile_005cbf30() {
  static char section[] = "Communications";
  static char key[] = "bcast_listserv";
  static char description[] = "IP address of race list server";
  return start_network_string<128, 0x00f59658u, 0x00f5abc8u>(0, 2, section, key,
                                                             description);
}

int __cdecl start_discovery_port_profile_005cbfc0() {
  static char section[] = "Communications";
  static char key[] = "bcast_listserv_port";
  static char description[] = "list server port (0 = default)";
  return start_profile_option<StartupProfile::Integer, 0x00f593f4u, 0x00f5ac48u,
                              0>(0, section, key, description);
}

int __cdecl start_discovery_send_profile_005cc040() {
  static char section[] = "Communications";
  static char key[] = "bcast_send_freq";
  static char description[] = "Broadcast frequency (seconds)";
  return start_profile_option<StartupProfile::Float, 0x00f5929cu, 0x00752bc4u,
                              0x40800000u>(0, section, key, description);
}

int __cdecl start_discovery_request_profile_005cc0c0() {
  static char section[] = "Communications";
  static char key[] = "bcast_listserv_req_freq";
  static char description[] = "Request race list frequency";
  return start_profile_option<StartupProfile::Float, 0x00f59424u, 0x00f5abc0u,
                              0>(0, section, key, description);
}

namespace {
struct StaticQueueRecord {
  using Destroy = void *(__thiscall *)(StaticQueueRecord *, unsigned);
  const Destroy *methods;
  volatile std::uint32_t references;
};
struct [[gnu::packed, gnu::may_alias]] StaticQueueHolder {
  StaticQueueRecord *volatile value;
};

template <std::uint32_t address> StaticQueueHolder &static_queue_holder() {
  return *reinterpret_cast<StaticQueueHolder *>(
      startup_zero_storage<address, 1>());
}

template <std::uint32_t address> void release_static_queue_holder() {
  if (auto *const record = static_queue_holder<address>().value) {
    const auto remaining = record->references - 1u;
    record->references = remaining;
    if (remaining == 0)
      record->methods[0](record, 1);
  }
}
} // namespace

// Server 005598C0..00559958. Clear the queue links and release the four holders
// in reverse.
std::int32_t __cdecl initialize_static_queue_lifetime_005598c0() {
  auto *const queues = reinterpret_cast<volatile std::uint32_t *>(
      startup_zero_storage<0x00c0585cu>());
  for (unsigned i = 0; i < 3; ++i) {
    queues[7 * i] = 0;
    queues[7 * i + 1] = 0;
  }
  static_queue_holder<0x00c05a4fu>().value = nullptr;
  static_queue_holder<0x00c05bd9u>().value = nullptr;
  static_queue_holder<0x00c05be1u>().value = nullptr;
  static_queue_holder<0x00c05d6bu>().value = nullptr;
  return register_exit_006c4a50([] {
    release_static_queue_holder<0x00c05d6bu>();
    release_static_queue_holder<0x00c05be1u>();
    release_static_queue_holder<0x00c05bd9u>();
    release_static_queue_holder<0x00c05a4fu>();
  });
}
#endif

namespace {
template <std::uint8_t Mask> void set_startup_exit_guard_bit() {
  constexpr auto address = CRT_IMAGE(0x00f72128u, 0x00f71198u);
  auto &guard =
      *static_cast<volatile std::uint8_t *>(startup_zero_storage<address, 1>());
  const auto prior = guard;
  if ((prior & Mask) == 0)
    guard = prior | Mask;
}

void __cdecl CRT_IMAGE(finish_guard_bit_005f5790, finish_guard_bit_005f52a0)() {
  set_startup_exit_guard_bit<1>();
}

void __cdecl CRT_IMAGE(finish_guard_bit_005f57e0, finish_guard_bit_005f52f0)() {
  set_startup_exit_guard_bit<2>();
}

void __cdecl CRT_IMAGE(finish_guard_bit_005f5830, finish_guard_bit_005f5340)() {
  set_startup_exit_guard_bit<4>();
}
} // namespace

// The constructor leaves for these three slots return without side effects.
// Main 005F5760 -> exit 005F5790; Server 005F5270 -> exit 005F52A0.
void __cdecl CRT_IMAGE(cpp_initializer_005f5760, cpp_initializer_005f5270)() {
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      CRT_IMAGE(finish_guard_bit_005f5790, finish_guard_bit_005f52a0));
}

// Main 005F57B0 -> exit 005F57E0; Server 005F52C0 -> exit 005F52F0.
void __cdecl CRT_IMAGE(cpp_initializer_005f57b0, cpp_initializer_005f52c0)() {
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      CRT_IMAGE(finish_guard_bit_005f57e0, finish_guard_bit_005f52f0));
}

// Main 005F5800 -> exit 005F5830; Server 005F5310 -> exit 005F5340.
void __cdecl CRT_IMAGE(cpp_initializer_005f5800, cpp_initializer_005f5310)() {
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      CRT_IMAGE(finish_guard_bit_005f5830, finish_guard_bit_005f5340));
}

// Main 0061BCE0 / Server 0061B7F0. Initialize the existing result queue.
void __cdecl CRT_IMAGE(initialize_race_result_queue_0061bce0,
                       initialize_race_result_queue_0061b7f0)() {
  constexpr auto queue = CRT_IMAGE(0x00f78594u, 0x00f77604u);
  constexpr auto buffer = CRT_IMAGE(0x00f85208u, 0x00f84278u);
  constexpr auto capacity = 0x10000;
  static_assert(buffer + capacity <= zero_address + 0x84f000);
  reinterpret_cast<messageQueue *>(startup_zero_storage<queue>())
      ->init(capacity, startup_zero_storage<buffer>());
}

namespace {

void copy_service_path(unsigned char *destination,
                       const volatile char16_t *source,
                       std::uint32_t code_units) {
  std::memcpy(destination, const_cast<const char16_t *>(source),
              static_cast<std::size_t>(code_units) * sizeof(char16_t));
}

template <std::uint32_t Address, auto &Seed>
void start_service_path(std::uint32_t entry_ecx, Initializer finish) {
  static_assert(Address + 0x10u <= zero_address + 0x84f000);
  static_assert(sizeof(Seed[0]) == 2);
  constexpr std::uint32_t length = sizeof(Seed) / sizeof(Seed[0]) - 1;
  static_assert(length != 0 && length <= 0x1fu);
  auto *const home = startup_zero_storage<Address>();
  store_startup_record(home, 0, static_cast<std::uint8_t>(entry_ecx >> 24));
  store_startup_record(home, 4, 0u);
  store_startup_record(home, 8, 0u);
  store_startup_record(home, 0xc, 0u);

  // The seed address is private and has no observed writers, so its length
  // is fixed and nonzero. A freshly cleared receiver always resets and grows.
  store_startup_record(home, 8, 0u);
  CRT_IMAGE(network::lower_protocol_0062e820,
            view_text::reset_wide_0062e330)(home, nullptr, 1);
  CRT_IMAGE(grow_native_wide_string_00633f90,
            view_text::grow_wide_00633aa0)(home, nullptr, length);

  auto *const data = reinterpret_cast<unsigned char *>(
      startup_record_field<std::uint32_t>(home, 4).value);
  copy_service_path(data, Seed, length);
  store_startup_record(home, 8, length);
  store_startup_record<std::uint16_t>(data, 2 * length, 0);
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(finish);
}

} // namespace

// These cdecl entries must hand incoming ECX[31:24] to the constructor.
#define SERVICE_PATH_STARTUP(name, main, server, main_exit, server_exit,       \
                             main_home, server_home, text)                     \
  namespace {                                                                  \
  alignas(std::uint32_t) volatile char16_t name##_seed[] = text;               \
  void __cdecl CRT_IMAGE(main_exit, server_exit)() {                           \
    auto *const home =                                                         \
        startup_zero_storage<CRT_IMAGE(main_home, server_home)>();             \
    CRT_IMAGE(network::lower_protocol_0062e820,                                \
              view_text::reset_wide_0062e330)(home, nullptr, 1);               \
  }                                                                            \
  [[gnu::used]] __declspec(noinline) void __fastcall name##_from_ecx(          \
      std::uint32_t entry_ecx) {                                               \
    start_service_path<CRT_IMAGE(main_home, server_home), name##_seed>(        \
        entry_ecx, CRT_IMAGE(main_exit, server_exit));                         \
  }                                                                            \
  }                                                                            \
  __declspec(naked) void __cdecl CRT_IMAGE(main, server)() {                   \
    __asm { jmp name##_from_ecx }                                                \
  }

// Paired UTF-16 seeds at 00756758/007557C0, 00756780/007557E8,
// 007567AC/00755814.
SERVICE_PATH_STARTUP(auth_service_path, initialize_auth_service_path_0061bd10,
                     initialize_auth_service_path_0061b820,
                     finish_auth_service_path_0061be00,
                     finish_auth_service_path_0061b910, 0x00f997b8u,
                     0x00f98828u, u"/TitanServers/Auth")
SERVICE_PATH_STARTUP(db_proxy_service_path,
                     initialize_db_proxy_service_path_0061be50,
                     initialize_db_proxy_service_path_0061b960,
                     finish_db_proxy_service_path_0061bf40,
                     finish_db_proxy_service_path_0061ba50, 0x00f95208u,
                     0x00f94278u, u"/TitanServers/DBProxy")
SERVICE_PATH_STARTUP(patch_service_path, initialize_patch_service_path_0061bf90,
                     initialize_patch_service_path_0061baa0,
                     finish_patch_service_path_0061c080,
                     finish_patch_service_path_0061bb90, 0x00f85178u,
                     0x00f841e8u, u"/NR2003/Patch")
#undef SERVICE_PATH_STARTUP

// Main 0061C0D0 / Server 0061BBE0. Count UTF-16 words before the null.
void __cdecl CRT_IMAGE(initialize_game_view_chat_prefix_length_0061c0d0,
                       initialize_game_view_chat_prefix_length_0061bbe0)() {
  constexpr auto cached_length = CRT_IMAGE(0x00f78528u, 0x00f77598u);
  const auto *const prefix =
      CRT_IMAGE(game_view_chat_prefix_007566e8, game_view_chat_prefix_00755750);
  const auto length = menus::lap_crt_wide_length_006c5c1a(
      reinterpret_cast<std::uintptr_t>(prefix));
  *reinterpret_cast<volatile std::uint32_t *>(
      startup_zero_storage<cached_length>()) = length;
}

namespace {
// Main 00638770/0062B4C0 and Server 00638280/0062AFD0 share these bodies.
template <std::uint32_t Address> struct ViewAddressLifetime {
  static_assert(Address + 0x25u <= zero_address + 0x84f000);

  static void start(Initializer finish) {
    nr2003::core::construct_game_view_address_00638770(
        startup_zero_storage<Address>(), nullptr);
    CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(finish);
  }

  static void finish() {
    nr2003::core::clear_game_view_record_text_0062b4c0(
        startup_zero_storage<Address>(), nullptr);
  }
};

using ViewAddress3508 =
    ViewAddressLifetime<CRT_IMAGE(0x00f78544u, 0x00f775b4u)>;
using ViewAddress3509 =
    ViewAddressLifetime<CRT_IMAGE(0x00f7856cu, 0x00f775dcu)>;
constexpr auto remote_view_address = CRT_IMAGE(0x00f78970u, 0x00f779e0u);
static_assert(remote_view_address + 0xedu <= zero_address + 0x84f000);
using ViewAddress3531 =
    ViewAddressLifetime<CRT_IMAGE(0x00f99a34u, 0x00f98aa4u)>;

void __cdecl CRT_IMAGE(finish_view_address_0061c630,
                       finish_view_address_0061c140)() {
  ViewAddress3508::finish();
}

void __cdecl CRT_IMAGE(finish_view_address_0061c670,
                       finish_view_address_0061c180)() {
  ViewAddress3509::finish();
}

void __cdecl CRT_IMAGE(finish_remote_view_address_0061cbb0,
                       finish_remote_view_address_0061c6c0)() {
  nr2003::core::destroy_game_view_remote_address_0062b780(
      startup_zero_storage<remote_view_address>(), nullptr);
}

void __cdecl CRT_IMAGE(finish_view_address_0061cbf0,
                       finish_view_address_0061c700)() {
  ViewAddress3531::finish();
}
} // namespace

void __cdecl CRT_IMAGE(initialize_view_address_0061c600,
                       initialize_view_address_0061c110)() {
  ViewAddress3508::start(
      CRT_IMAGE(finish_view_address_0061c630, finish_view_address_0061c140));
}

void __cdecl CRT_IMAGE(initialize_view_address_0061c640,
                       initialize_view_address_0061c150)() {
  ViewAddress3509::start(
      CRT_IMAGE(finish_view_address_0061c670, finish_view_address_0061c180));
}

void __cdecl CRT_IMAGE(initialize_remote_view_address_0061cb80,
                       initialize_remote_view_address_0061c690)() {
  nr2003::core::construct_game_view_remote_address_0062b810(
      startup_zero_storage<remote_view_address>(), nullptr);
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      CRT_IMAGE(finish_remote_view_address_0061cbb0,
                finish_remote_view_address_0061c6c0));
}

void __cdecl CRT_IMAGE(initialize_view_address_0061cbc0,
                       initialize_view_address_0061c6d0)() {
  ViewAddress3531::start(
      CRT_IMAGE(finish_view_address_0061cbf0, finish_view_address_0061c700));
}

void __cdecl CRT_IMAGE(start_socket_statistics_lock_00639e50,
                       start_socket_statistics_lock_00639960)() {
  constexpr auto lock = CRT_IMAGE(0x00f9cdf4, 0x00f9be64);
  constexpr auto guard = CRT_IMAGE(0x00f9ce14, 0x00f9be84);
  static_assert(sizeof(CRITICAL_SECTION) == 0x18);
  InitializeCriticalSection(
      reinterpret_cast<CRITICAL_SECTION *>(startup_zero_storage<lock>()));
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)([] {
    auto &flags = *static_cast<volatile unsigned char *>(
        startup_zero_storage<guard, 1>());
    const auto prior = flags;
    if (prior & 1)
      return;
    flags = prior | 1;
    DeleteCriticalSection(
        reinterpret_cast<CRITICAL_SECTION *>(startup_zero_storage<lock>()));
  });
}

#include "crt_startup_tree.inc"

namespace {
constexpr auto startup_lock_3542 = CRT_IMAGE(0x00f9ce8cu, 0x00f9befcu);
constexpr auto startup_lock_3549 = CRT_IMAGE(0x00f9d12cu, 0x00f9c19cu);

template <std::uint32_t Address> CRITICAL_SECTION *startup_critical_section() {
  static_assert(sizeof(CRITICAL_SECTION) == 0x18);
  static_assert(Address + sizeof(CRITICAL_SECTION) <= zero_address + 0x84f000);
  return reinterpret_cast<CRITICAL_SECTION *>(
      startup_zero_storage<Address, alignof(CRITICAL_SECTION)>());
}

void __cdecl CRT_IMAGE(delete_startup_lock_0064e1d0,
                       delete_startup_lock_0064dce0)() {
  DeleteCriticalSection(startup_critical_section<startup_lock_3542>());
}

void __cdecl CRT_IMAGE(delete_startup_lock_0066d480,
                       delete_startup_lock_0066cf90)() {
  DeleteCriticalSection(startup_critical_section<startup_lock_3549>());
}

constexpr auto startup_byte_string_home = CRT_IMAGE(0x00f9d17cu, 0x00f9c1ecu);

void clear_startup_byte_string_words(unsigned char *home) {
  store_startup_record<std::uint32_t>(home, 4, 0);
  store_startup_record<std::uint32_t>(home, 8, 0);
  store_startup_record<std::uint32_t>(home, 0xc, 0);
}

void __cdecl CRT_IMAGE(finish_startup_byte_string_006894b0,
                       finish_startup_byte_string_00688fc0)() {
  constexpr auto guard_address = CRT_IMAGE(0x00f9d194u, 0x00f9c204u);
  auto &guard = startup_record_field<std::uint8_t>(
      startup_zero_storage<guard_address, 1>());
  const auto prior = guard.value;
  if (prior & 1u)
    return;

  auto *const home = startup_zero_storage<startup_byte_string_home>();
  auto *const data = startup_record_field<unsigned char *>(home, 4).value;
  guard.value = static_cast<std::uint8_t>(prior | 1u);
  if (data) {
    auto *const prefix = data - 1;
    auto &count = startup_record_field<std::uint8_t>(prefix);
    const auto saved_count = count.value;
    if (saved_count != 0)
      count.value = static_cast<std::uint8_t>(saved_count - 1);
    else
      menus::delete_no_track_object_00401cf0(prefix);
  }
  clear_startup_byte_string_words(home);
}
} // namespace

// Main 0064E1A0 -> exit 0064E1D0; Server 0064DCB0 -> exit 0064DCE0.
namespace {
[[gnu::used]] __declspec(noinline) void __cdecl initialize_startup_lock_3542() {
  InitializeCriticalSection(startup_critical_section<startup_lock_3542>());
}
} // namespace

void __cdecl CRT_IMAGE(cpp_initializer_0064e1a0, cpp_initializer_0064dcb0)() {
  initialize_startup_lock_3542();
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      &CRT_IMAGE(delete_startup_lock_0064e1d0, delete_startup_lock_0064dce0));
}

static constexpr char
    CRT_IMAGE(layout_pattern_seed_0075821c,
              layout_pattern_seed_00757284)[] = "CVCNCVCNCVCNCVCNNNNN";
const char *volatile CRT_IMAGE(layout_pattern_007581e8,
                               layout_pattern_00757250) =
    CRT_IMAGE(layout_pattern_seed_0075821c, layout_pattern_seed_00757284);

// Main 006664E0 -> 006664F0; Server 00665FF0 -> 00666000.
void __cdecl CRT_IMAGE(cpp_initializer_006664e0, cpp_initializer_00665ff0)() {
  constexpr auto cached_length = CRT_IMAGE(0x00f9cf5cu, 0x00f9bfccu);
  const volatile char *const pattern =
      CRT_IMAGE(layout_pattern_007581e8, layout_pattern_00757250);
  std::uint32_t length = 0;
  while (pattern[length] != '\0')
    ++length;
  *reinterpret_cast<volatile std::uint32_t *>(
      startup_zero_storage<cached_length>()) = length;
}

// Main 0066D450 -> exit 0066D480; Server 0066CF60 -> exit 0066CF90.
void __cdecl CRT_IMAGE(cpp_initializer_0066d450, cpp_initializer_0066cf60)() {
  InitializeCriticalSection(startup_critical_section<startup_lock_3549>());
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      CRT_IMAGE(delete_startup_lock_0066d480, delete_startup_lock_0066cf90));
}

// Slot 3553: Main 00689470 -> exit 006894B0; Server 00688F80 -> exit 00688FC0.
// Slot 3552's POP ECX takes the pushed exit address (00687100/00686C10).
// Both native images are fixed at 00400000 without relocations, and the CRT
// walker leaves ECX unchanged between calls. Slot 3553 reads [esp+3] after
// pushing ECX, so its high byte is zero on this CRT path. This does not
// establish the byte value for calls outside that path.
void __cdecl CRT_IMAGE(cpp_initializer_00689470, cpp_initializer_00688f80)() {
  auto *const home = startup_zero_storage<startup_byte_string_home>();
  store_startup_record<std::uint8_t>(home, 0, 0);
  clear_startup_byte_string_words(home);
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      CRT_IMAGE(finish_startup_byte_string_006894b0,
                finish_startup_byte_string_00688fc0));
}

namespace {
using SetupTable = const void *const[2];
extern SetupTable setup_record_methods[4];

template <std::uint32_t Address> const void *const *volatile &setup_record() {
  return *reinterpret_cast<const void *const *volatile *>(
      startup_zero_storage<Address>());
}

void *release_setup_record(void *record, unsigned flags) {
  *reinterpret_cast<const void *const *volatile *>(record) =
      setup_record_methods[1];
  if (flags & 1u)
    ::_memFree(record);
  return record;
}

void *__thiscall delete_setup_base_00413e50(void *record, unsigned flags) {
  return release_setup_record(record, flags);
}
void *__thiscall delete_setup_record_00413e70(void *record, unsigned flags) {
  return release_setup_record(record, flags);
}
void *__thiscall delete_setup_record_00413ea0(void *record, unsigned flags) {
  return release_setup_record(record, flags);
}
void *__thiscall delete_setup_record_00413ed0(void *record, unsigned flags) {
  return release_setup_record(record, flags);
}

unsigned __thiscall setup_kind_00413e40(void *) { return 2; }
unsigned __thiscall setup_kind_00413e90(void *) { return 2; }
unsigned __thiscall setup_kind_00413ec0(void *) { return 1; }

// Main 006ECAFC..006ECB1B; Server 006EBAFC..006EBB1B.
SetupTable setup_record_methods[4]{
    {reinterpret_cast<const void *>(delete_setup_record_00413e70),
     reinterpret_cast<const void *>(setup_kind_00413e40)},
    {reinterpret_cast<const void *>(delete_setup_base_00413e50),
     reinterpret_cast<const void *>(
         CRT_IMAGE(nr2003::menus::pure_call_006c4ac0, pure_call_006c45d0))},
    {reinterpret_cast<const void *>(delete_setup_record_00413ea0),
     reinterpret_cast<const void *>(setup_kind_00413e90)},
    {reinterpret_cast<const void *>(delete_setup_record_00413ed0),
     reinterpret_cast<const void *>(setup_kind_00413ec0)},
};

template <std::uint32_t Address, unsigned Row> void initialize_setup_record() {
  setup_record<Address>() = setup_record_methods[Row];
  CRT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
      [] { setup_record<Address>() = setup_record_methods[1]; });
}
} // namespace

namespace {
using SharedRing = network::SharedRingDescriptor;
SharedRing *__thiscall delete_shared_ring(SharedRing *ring, unsigned flags);
constexpr SharedRing::Delete shared_ring_methods[]{delete_shared_ring};

void clear_shared_ring(volatile SharedRing &ring) {
  ring.capacity = 0;
  ring.item_size = 0;
  ring.head = nullptr;
  ring.tail = nullptr;
  ring.storage = nullptr;
  ring.data_event = nullptr;
  ring.overflow_event = nullptr;
}

// Main 005B0A10 / Server 005B0520. The overflow pointer is not reset.
SharedRing *__thiscall delete_shared_ring(SharedRing *ring, unsigned flags) {
  clear_shared_ring(*ring);
  static_cast<volatile SharedRing *>(ring)->methods = shared_ring_methods;
  if (flags & 1u)
    ::_memFree(ring);
  return ring;
}

template <std::uint32_t Address> void reset_shared_ring() {
  auto &ring =
      *reinterpret_cast<volatile SharedRing *>(startup_zero_storage<Address>());
  ring.methods = shared_ring_methods;
  clear_shared_ring(ring);
}

constexpr std::uint32_t incoming_ring = CRT_IMAGE(0x00e7d61cu, 0x00e7c68cu);
constexpr std::uint32_t outgoing_ring = CRT_IMAGE(0x00e7d640u, 0x00e7c6b0u);
constexpr std::uint32_t session_ring_first =
    CRT_IMAGE(0x00eab5dcu, 0x00eaa64cu);
constexpr std::uint32_t session_ring_second =
    CRT_IMAGE(0x00eab600u, 0x00eaa670u);

void __cdecl finish_shared_rings() {
  reset_shared_ring<outgoing_ring>();
  reset_shared_ring<incoming_ring>();
}

// Main 005B6C80 / Server 005B6790. Leave the overflow pointer in each ring.
void __cdecl finish_session_shared_rings() {
  reset_shared_ring<session_ring_second>();
  reset_shared_ring<session_ring_first>();
}
} // namespace

namespace {
constexpr auto &progress_zero =
    CRT_IMAGE(nr::physics::track_zero_006ea454, session_zero_006e9454);
constexpr auto &progress_one =
    CRT_IMAGE(nr::physics::track_one_006e97d8, session_one_006e87d8);
constexpr auto &progress_denominator_zero = CRT_IMAGE(
    nr::physics::track_constant_006ea4b0, game_expiration_threshold_006e94b0);

[[gnu::always_inline]] inline long double load_progress_zero() {
  long double result;
  __asm__ volatile("flds %1" : "=t"(result) : "m"(progress_zero));
  return result;
}

// Leave an in-range or unordered result in ST0 without rounding it.
#define CRT_CLAMP_PROGRESS                                                     \
  "fcoms %[zero]\n\t"                                                          \
  "fnstsw %%ax\n\t"                                                            \
  "testb $5, %%ah\n\t"                                                         \
  "jp 1f\n\t"                                                                  \
  "fstp %%st(0)\n\t"                                                           \
  "flds %[zero]\n\t"                                                           \
  "jmp 2f\n"                                                                   \
  "1:\n\t"                                                                     \
  "fcoms %[one]\n\t"                                                           \
  "fnstsw %%ax\n\t"                                                            \
  "testw $0x4100, %%ax\n\t"                                                    \
  "jnz 2f\n\t"                                                                 \
  "fstp %%st(0)\n\t"                                                           \
  "flds %[one]\n"                                                              \
  "2:"

long double __thiscall
CRT_IMAGE(progress_time_004e2230,
          progress_time_004e1d40)(unsigned char *receiver) {
  auto *const peer = load_startup_record<unsigned char *>(receiver, 4);
  if (!peer)
    return load_progress_zero();

  // Round the sum to binary64; compare it while the fallback zero is live.
  // The division uses a fresh read of the second peer field.
  double sum;
  long double result;
  __asm__ volatile("fldl %[first]\n\t"
                   "faddl %[second]\n\t"
                   "fstpl %[sum]\n\t"
                   "flds %[zero]\n\t"
                   "fldl %[sum]\n\t"
                   "fcompl %[denominator_zero]\n\t"
                   "fnstsw %%ax\n\t"
                   "testw $0x4100, %%ax\n\t"
                   "jnz 2f\n\t"
                   "fstp %%st(0)\n\t"
                   "fldl %[second]\n\t"
                   "fdivl %[sum]\n\t"
                   "fsubrs %[one]\n\t" CRT_CLAMP_PROGRESS
                   : "=t"(result), [sum] "=m"(sum)
                   : [first] "m"(startup_record_field<double>(peer, 0x10)),
                     [second] "m"(startup_record_field<double>(peer, 0x18)),
                     [denominator_zero] "m"(progress_denominator_zero),
                     [zero] "m"(progress_zero), [one] "m"(progress_one)
                   : "eax", "cc", "st(1)");
  return result;
}

long double __thiscall
CRT_IMAGE(progress_count_004e22b0,
          progress_count_004e1dc0)(unsigned char *receiver) {
  auto *const peer = load_startup_record<unsigned char *>(receiver, 4);
  if (!peer)
    return load_progress_zero();
  const auto divisor = load_startup_record<std::int32_t>(peer, 0x20);
  if (divisor <= 0)
    return load_progress_zero();

  long double result;
  __asm__ volatile(
      "fildl %[numerator]\n\t"
      "fidivl %[divisor]\n\t" CRT_CLAMP_PROGRESS
      : "=t"(result)
      : [numerator] "m"(startup_record_field<std::int32_t>(peer, 0x24)),
        [divisor] "m"(divisor), [zero] "m"(progress_zero),
        [one] "m"(progress_one)
      : "eax", "cc");
  return result;
}
#undef CRT_CLAMP_PROGRESS

using ProgressMethod = long double(__thiscall *)(unsigned char *);
constexpr ProgressMethod CRT_IMAGE(progress_time_methods_006f32f0,
                                   progress_time_methods_006f22f0)[1]{
    CRT_IMAGE(progress_time_004e2230, progress_time_004e1d40)};
constexpr ProgressMethod CRT_IMAGE(progress_count_methods_006f32f4,
                                   progress_count_methods_006f22f4)[1]{
    CRT_IMAGE(progress_count_004e22b0, progress_count_004e1dc0)};
} // namespace

// Main 004DDC80 -> 004DDC90; Server 004DDAA0 -> 004DDAB0.
void *__cdecl CRT_IMAGE(cpp_initializer_004ddc80, cpp_initializer_004ddaa0)() {
  auto *const receiver =
      startup_zero_storage<CRT_IMAGE(0x00977a28u, 0x00976a98u)>();
  return reinterpret_cast<network::RecordedGridView *>(receiver)
      ->initialize_005433c0(receiver + 0x44, receiver + 0x844, receiver + 0x854,
                            1, 0x200);
}

// Main 0059C130 -> 0059C140; Server 0059BC40 -> 0059BC50.
void __cdecl CRT_IMAGE(initialize_recorded_grid_bank_0059c130,
                       initialize_recorded_grid_bank_0059bc40)() {
  constexpr auto address = CRT_IMAGE(0x00da38acu, 0x00da291cu);
  constexpr unsigned count = 6;
  constexpr unsigned stride = 0x1054;
  static_assert(address + count * stride <= zero_address + 0x84f000);
  auto *const bank = startup_zero_storage<address>();
  for (unsigned i = 0; i != count; ++i) {
    auto *const row = bank + i * stride;
    reinterpret_cast<network::RecordedGridView *>(row)->initialize_005433c0(
        row + 0x44, row + 0x844, row + 0x854, 1, 0x200);
  }
}

void __cdecl CRT_IMAGE(cpp_initializer_004ddce0, cpp_initializer_004ddb00)() {
  auto *const receiver =
      startup_zero_storage<CRT_IMAGE(0x00978f4cu, 0x00977fbcu)>();
  store_startup_record<unsigned char *>(receiver, 4, nullptr);
  store_startup_record(receiver, 0,
                       CRT_IMAGE(progress_time_methods_006f32f0,
                                 progress_time_methods_006f22f0));
}

void __cdecl CRT_IMAGE(cpp_initializer_004ddd10, cpp_initializer_004ddb30)() {
  auto *const receiver =
      startup_zero_storage<CRT_IMAGE(0x009779e8u, 0x00976a58u)>();
  store_startup_record<unsigned char *>(receiver, 4, nullptr);
  store_startup_record(receiver, 0,
                       CRT_IMAGE(progress_count_methods_006f32f4,
                                 progress_count_methods_006f22f4));
}

// Main 005B0290 / Server 005AFDA0.
void __cdecl CRT_IMAGE(cpp_initializer_005b0290, cpp_initializer_005afda0)() {
  reset_shared_ring<incoming_ring>();
  reset_shared_ring<outgoing_ring>();
  CRT_IMAGE(register_exit_006c4f40,
            register_exit_006c4a50)(finish_shared_rings);
}

// CRT 3293. Main 005B6C00 / Server 005B6710.
void __cdecl CRT_IMAGE(cpp_initializer_005b6c00, cpp_initializer_005b6710)() {
  reset_shared_ring<session_ring_first>();
  reset_shared_ring<session_ring_second>();
  CRT_IMAGE(register_exit_006c4f40,
            register_exit_006c4a50)(finish_session_shared_rings);
}

// Forward declarations for SessionResults virtual getters defined below (00415310..00539720).
unsigned char *__thiscall record_grid_for_session_00415310(unsigned char *, std::int32_t);
unsigned char *__thiscall record_current_grid_00415350(unsigned char *);
std::int32_t __thiscall CRT_IMAGE(record_session_index_005396a0, record_session_index_005391b0)(unsigned char *);
std::int32_t __thiscall CRT_IMAGE(record_session_position_005396b0, record_session_position_005391c0)(unsigned char *);
std::int32_t __thiscall CRT_IMAGE(record_session_kind_005396c0, record_session_kind_005391d0)(unsigned char *);
std::int32_t __thiscall CRT_IMAGE(record_session_stage_005396d0, record_session_stage_005391e0)(unsigned char *);
std::int32_t __thiscall CRT_IMAGE(record_session_limit_005396e0, record_session_limit_005391f0)(unsigned char *);
long double __thiscall CRT_IMAGE(record_session_duration_005396f0, record_session_duration_00539200)(unsigned char *);
long double __thiscall CRT_IMAGE(record_session_clock_00539700, record_session_clock_00539210)(unsigned char *);
std::int32_t __thiscall CRT_IMAGE(record_session_count_00539710, record_session_count_00539220)(unsigned char *);
unsigned char *__thiscall CRT_IMAGE(record_configuration_00539720, record_configuration_00539230)(unsigned char *);

#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
struct MainSessionResultsBridge {
  void __thiscall reset_results_00539730() __asm__("?reset_results_00539730@SessionResults@network@nr2003@@QAEXXZ");
  void __thiscall reset_clocks_005397e0() __asm__("?reset_clocks_005397e0@SessionResults@network@nr2003@@QAEXXZ");
  void __thiscall refresh_005398f0() __asm__("?refresh_005398f0@SessionResults@network@nr2003@@QAEXXZ");
  void __thiscall clear_mode_flags_005397d0() __asm__("?clear_mode_flags_005397d0@SessionResultTransport@network@nr2003@@QAEXXZ");
};
std::int32_t __cdecl main_selected_model_0055ab00() __asm__("?selected_server_model_0055ab00@core@nr2003@@YAHXZ");
#endif

namespace {
// Exact x86 __fastcall (= __thiscall) stack-cleanup helpers for gameplay/session vtables
// (Main 006ECC20..006ECF98 / Server 006EBC20..006EBF98).
std::uint32_t __fastcall gameplay_vtbl_ret0(void *, void *) { return 0; }
std::uint32_t __fastcall gameplay_vtbl_ret4(void *, void *, std::uint32_t) { return 0; }
std::uint32_t __fastcall gameplay_vtbl_ret8(void *, void *, std::uint32_t, std::uint32_t) { return 0; }
std::uint8_t __fastcall gameplay_vtbl_flag_2c0(void *self, void *) {
  return *reinterpret_cast<const std::uint8_t *>(static_cast<const std::uint8_t *>(self) + 0x2c0);
}

// Generic phase-4 tick helper: advances the scheduled due time (+0x0C) by the
// period (+0x04) using the background session clock (0041B420), preventing
// infinite zero-delay re-entry every tick.
void __fastcall gameplay_phase4_tick_due(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  const double period = load_startup_record<double>(base, 0x04);
  const double step = (period > 0.0) ? period : 0.25;
  const double now = static_cast<double>(environment_clock_0041b420(base));
  store_startup_record<double>(base, 0x0c, now + step);
}

#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
// Main-only SessionResults / StartupSession / StartupTransferSimulation /
// StartupTrackRules vtable implementations (006ECC20..006ECD68).

// Main 004152F0 -> 0053A760: SessionResults full reset (vtable 006ECD68[0]).
void __fastcall main_session_results_reset_all_0053a760(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  reinterpret_cast<MainSessionResultsBridge *>(base)->reset_results_00539730();
  for (unsigned i = 0; i != 6; ++i)
    reinterpret_cast<network::RecordedGridView *>(base + 0x10328 + i * 0x18b44)->clear_00543410();
  for (unsigned i = 0; i != 8; ++i)
    reinterpret_cast<network::RecordedGridView *>(base + 0xa46c0 + i * 0x1054)->clear_00543410();
  store_startup_record<double>(base, 0xac960, -1.0);
  store_startup_record<std::uint8_t>(base, 0xac968, 0);
}

// Main 0053A860 -> 005397D0: SessionResults clear mode flags (vtable 006ECD68[1]).
void __fastcall main_session_results_clear_flags_0053a860(void *self, void *) {
  reinterpret_cast<MainSessionResultsBridge *>(self)->clear_mode_flags_005397d0();
}

// Main 00415300 -> 0053A870: SessionResults session-level reset (vtable 006ECD68[2]).
void __fastcall main_session_results_reset_session_0053a870(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  reinterpret_cast<MainSessionResultsBridge *>(base)->reset_clocks_005397e0();
  const auto idx = static_cast<std::uint32_t>(background_session_index());
  if (idx < 6u) {
    store_startup_record<std::uint8_t>(base, 0x1274 + idx, 0);
    reinterpret_cast<network::RecordedGridView *>(base + 0x10328 + idx * 0x18b44)->clear_00543410();
  }
  if (idx < 8u) {
    reinterpret_cast<network::RecordedGridView *>(base + 0xa46c0 + idx * 0x1054)->clear_00543410();
  }
  store_startup_record<std::uint8_t>(base, 0x127d, 0);
  store_startup_record<double>(base, 0x24, 0.0);
}

// Main 0053A990: SessionResults finalize current session snapshot (vtable 006ECD68[3]).
void __fastcall main_session_results_finalize_0053a990(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  if (load_startup_record<std::uint8_t>(base, 0x127d) != 0)
    return;
  const auto idx = static_cast<std::uint32_t>(background_session_index());
  if (idx < 6u) {
    auto *const cur = reinterpret_cast<network::RecordedGridView *>(record_current_grid_00415350(base));
    if (cur != nullptr) {
      const auto sel = static_cast<std::uint32_t>(main_selected_model_0055ab00());
      reinterpret_cast<network::RecordedGridView *>(base + 0xa46c0 + idx * 0x1054)->copy_rows_00543470(cur, sel);
    }
  }
  store_startup_record<std::uint8_t>(base, 0x127d, 1);
}

// Main 0053AA40: SessionResults periodic tick (vtable 006ECD68[8]).
void __fastcall main_session_results_tick_0053aa40(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  const double now = static_cast<double>(environment_clock_0041b420(base));
  const double period = load_startup_record<double>(base, 0x04);
  store_startup_record<double>(base, 0x0c, now + ((period > 0.0) ? period : 0.25));
  if (background_session_stage() == 6 && load_startup_record<std::uint8_t>(base, 0x127d) == 0)
    main_session_results_finalize_0053a990(self, nullptr);
  const double next_refresh = load_startup_record<double>(base, 0x24);
  if (now >= next_refresh) {
    store_startup_record<double>(base, 0x24, now + 0.5);
    reinterpret_cast<MainSessionResultsBridge *>(base)->refresh_005398f0();
  }
}

// Main 0053B400: StartupSession reset single car slot (vtable 006ECC78[4]).
void __fastcall main_startup_session_reset_car_0053b400(void *self, void *, std::uint32_t lane) {
  if (lane >= 48u)
    return;
  auto *const base = static_cast<unsigned char *>(self);
  store_startup_record<double>(base, 0x38 + lane * 8u, 0.0);
  store_startup_record<std::uint32_t>(base, 0x1b8 + lane * 4u, 0xca989680u); // -5000000.0f
  store_startup_record<std::uint8_t>(base, 0x278 + lane, 0);
  store_startup_record<std::uint8_t>(base, 0x2a8 + lane, 0);
  store_startup_record<std::uint8_t>(base, 0x2d8 + lane, 0);
  store_startup_record<std::uint8_t>(base, 0x308 + lane, 0);
  store_startup_record<std::uint8_t>(base, 0x338 + lane, 0);
  store_startup_record<std::uint8_t>(base, 0x368 + lane, 0);
  store_startup_record<std::uint8_t>(base, 0x398 + lane, 0);
  store_startup_record<std::uint32_t>(base, 0x3c8 + lane * 4u, 0);
}

// Main 0053B470: StartupSession forward slot 5 -> slot 4 (vtable 006ECC78[5]).
void __fastcall main_startup_session_forward_car_0053b470(void *self, void *, std::uint32_t lane) {
  auto *const vtbl = load_startup_record<void *const *>(static_cast<unsigned char *>(self), 0);
  using ResetCarFn = void(__thiscall *)(void *, std::uint32_t);
  reinterpret_cast<ResetCarFn>(vtbl[4])(self, lane);
}

// Main 0053B370: StartupSession reset (vtable 006ECC78[2]).
void __fastcall main_startup_session_reset_0053b370(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  store_startup_record<double>(base, 0x04, 0.1);
  store_startup_record<double>(base, 0x0c, 0.0);
  store_startup_record<double>(base, 0x14, 1.0);
  store_startup_record<double>(base, 0x1c, 0.0);
  auto *const results = static_cast<unsigned char *>(nr::physics::model_interface_00538ab0());
  auto *const grid = results ? record_current_grid_00415350(results) : nullptr;
  store_startup_record<unsigned char *>(base, 0x24, grid);
  if (grid != nullptr)
    reinterpret_cast<network::RecordedGridView *>(grid)->clear_00543410();
  store_startup_record<std::int32_t>(base, 0x28, -1);
  store_startup_record<std::int32_t>(base, 0x2c, -1);
  store_startup_record<std::int32_t>(base, 0x30, -1);
  store_startup_record<std::uint32_t>(base, 0x34, 0);
  for (std::uint32_t lane = 0; lane != 48u; ++lane)
    main_startup_session_reset_car_0053b400(self, nullptr, lane);
}

// Main 0053BC70: StartupSession periodic tick (vtable 006ECC78[8]).
// Advances next-due clock, detects lap crossings, and updates leader indices (+0x28/+0x2C/+0x30).
void __fastcall main_startup_session_tick_0053bc70(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  const double now = static_cast<double>(penalty_race_clock_st0());
  const double period = load_startup_record<double>(base, 0x04);
  store_startup_record<double>(base, 0x0c, now + ((period > 0.0) ? period : 0.1));

  const float track_len = static_cast<float>(penalty_track_length_st0());
  auto *const results = static_cast<unsigned char *>(nr::physics::model_interface_00538ab0());
  auto *const grid = results ? record_current_grid_00415350(results) : nullptr;

  float best_race = -1.0f;
  float best_all = -1.0f;
  float best_ai = -1.0f;
  std::int32_t race_leader = -1;
  std::int32_t all_leader = -1;
  std::int32_t ai_leader = -1;

  for (std::uint32_t lane = 0; lane != 48u; ++lane) {
    auto *const model = nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(lane));
    if (model == nullptr || load_startup_record<std::uint32_t>(model, 4) == 0)
      continue;
    auto *const phys = load_startup_record<const unsigned char *>(model, 0x5ae);
    if (phys == nullptr)
      continue;
    const float cur_s = load_startup_record<float>(phys, 0x3c);
    const float prev_s = load_startup_record<float>(base, 0x1b8 + lane * 4u);
    if (track_len > 1.0f && prev_s >= 0.0f &&
        prev_s > track_len * 0.75f && cur_s < track_len * 0.25f) {
      // Car crossed the start/finish line forward.
      const auto prev_laps = load_startup_record<std::uint32_t>(base, 0x3c8 + lane * 4u);
      store_startup_record<std::uint32_t>(base, 0x3c8 + lane * 4u, prev_laps + 1u);
      store_startup_record<double>(base, 0x38 + lane * 8u, now);
    }
    store_startup_record<float>(base, 0x1b8 + lane * 4u, cur_s);

    if (nr::physics::race_mode_005099b0() == 7 && track_len > 1.0f) {
      std::int32_t laps = static_cast<std::int32_t>(load_startup_record<std::uint32_t>(base, 0x3c8 + lane * 4u));
      if (grid != nullptr) {
        const auto grid_laps = read_cut_course_lap_count(
            reinterpret_cast<const nr::physics::ModelLapRecords *>(grid),
            static_cast<std::int32_t>(lane));
        if (grid_laps > laps)
          laps = grid_laps;
      }
      const float progress = static_cast<float>(laps) + (cur_s / track_len);
      if (progress > best_race) {
        best_race = progress;
        race_leader = static_cast<std::int32_t>(lane);
      }
      if (progress > best_all) {
        best_all = progress;
        all_leader = static_cast<std::int32_t>(lane);
      }
      if (load_startup_record<std::uint8_t>(model, 0x59b) != 0 && progress > best_ai) {
        best_ai = progress;
        ai_leader = static_cast<std::int32_t>(lane);
      }
    }
  }
  if (nr::physics::race_mode_005099b0() == 7) {
    store_startup_record<std::int32_t>(base, 0x28, race_leader);
    store_startup_record<std::int32_t>(base, 0x2c, all_leader);
    store_startup_record<std::int32_t>(base, 0x30, ai_leader);
  }
}

// Main 0053BDD0: StartupSession secondary tick (vtable 006ECC78[9]).
void __fastcall main_startup_session_tick2_0053bdd0(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  const double now = static_cast<double>(penalty_race_clock_st0());
  const double period = load_startup_record<double>(base, 0x14);
  store_startup_record<double>(base, 0x1c, now + ((period > 0.0) ? period : 1.0));
}

// Main 0053EC80: StartupTransferSimulation reset (vtable 006ECCB0[2]).
void __fastcall main_transfer_sim_reset_0053ec80(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  store_startup_record<double>(base, 0x04, 0.15);
  store_startup_record<double>(base, 0x0c, 0.0);
  store_startup_record<double>(base, 0x14, 0.15);
  store_startup_record<double>(base, 0x1c, 0.0);
  store_startup_record<std::uint32_t>(base, 0x42c, 0x429fd8e2u);
}

// Main 0053F8E0: StartupTransferSimulation tick (vtable 006ECCB0[8]).
void __fastcall main_transfer_sim_tick_0053f8e0(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  const double now = static_cast<double>(penalty_race_clock_st0());
  const double period = load_startup_record<double>(base, 0x04);
  store_startup_record<double>(base, 0x0c, now + ((period > 0.0) ? period : 0.15));
}

// Main 0053F020: StartupTransferSimulation tick2 (vtable 006ECCB0[9]).
void __fastcall main_transfer_sim_tick2_0053f020(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  const double now = static_cast<double>(penalty_race_clock_st0());
  const double period = load_startup_record<double>(base, 0x14);
  store_startup_record<double>(base, 0x1c, now + ((period > 0.0) ? period : 0.15));
}

// Main 00415480: StartupTrackRules select local context lane (vtable 006ECCF8[0]).
void __fastcall main_track_rules_select_lane_00415480(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  store_startup_record<std::int32_t>(base, 0x43db, main_selected_model_0055ab00());
}

// Main 00415500: StartupTrackRules reset (vtable 006ECCF8[2]).
void __fastcall main_track_rules_reset_00415500(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  store_startup_record<double>(base, 0x04, 0.25);
  store_startup_record<double>(base, 0x0c, 0.0);
  store_startup_record<double>(base, 0x14, 0.25);
  store_startup_record<double>(base, 0x1c, 0.0);
  store_startup_record<std::uint8_t>(base, 0x24, 0); // session_complete = false
  const auto mode = nr::physics::race_mode_005099b0();
  store_startup_record<std::uint32_t>(base, 0x4333, (mode == 7) ? 0u : 2u);
  store_startup_record<std::uint32_t>(base, 0x4337, (mode == 7) ? 0u : 2u);
  store_startup_record<std::uint32_t>(base, 0x436b, 0x201u);
  for (std::uint32_t lane = 0; lane != 48u; ++lane) {
    store_startup_record<std::uint16_t>(base, 0x436f + lane * 2u, 0);
    store_startup_record<std::uint8_t>(base, 0x4061 + lane, 0);
    store_startup_record<double>(base, 0x4095 + lane * 12u, -1.0);
    store_startup_record<std::uint8_t>(base, 0x42d1 + lane, 0);
    store_startup_record<std::uint8_t>(base, 0x4301 + lane, 1);
    store_startup_record<std::uint8_t>(base, 0x4025 + lane, 0);
  }
  store_startup_record<std::int32_t>(base, 0x3f50, -1);
  store_startup_record<std::int32_t>(base, 0x3f58, -1);
  store_startup_record<std::int32_t>(base, 0x3f60, -1);
  store_startup_record<std::int32_t>(base, 0x43d3, -1);
  store_startup_record<std::int32_t>(base, 0x43d7, -1);
  store_startup_record<std::int32_t>(base, 0x9d4, -10);
  store_startup_record<std::int32_t>(base, 0x3f54, 5);
  store_startup_record<float>(base, 0x3f5c, -1.0f);
  store_startup_record<std::uint32_t>(base, 0x43df, 0);
  store_startup_record<std::uint32_t>(base, 0x43e3, 0);
}

// Main 004157A0: StartupTrackRules periodic tick (vtable 006ECCF8[8]).
// Drives green/white/checkered flags and session completion (+0x24) for offline Main sessions.
void __fastcall main_track_rules_tick_004157a0(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  const double now = static_cast<double>(penalty_race_clock_st0());
  const double period = load_startup_record<double>(base, 0x04);
  store_startup_record<double>(base, 0x0c, now + ((period > 0.0) ? period : 0.25));

  const auto mode = nr::physics::race_mode_005099b0();
  if (mode == 7) {
    // Race mode: transition pre-start/pace (0) -> green flag (2) once clock starts.
    if (load_startup_record<std::uint32_t>(base, 0x4333) == 0u && now >= 1.0) {
      store_startup_record<std::uint32_t>(base, 0x4333, 2u);
      store_startup_record<std::uint32_t>(base, 0x4337, 2u);
    }
    // Check leader laps against session lap limit.
    auto *const sess = startup_zero_storage<0x007a7ef0u, 1>();
    const auto leader = load_startup_record<std::int32_t>(sess, 0x28);
    if (leader >= 0 && leader < 48) {
      const auto laps = static_cast<std::int32_t>(
          load_startup_record<std::uint32_t>(sess, 0x3c8 + static_cast<std::uint32_t>(leader) * 4u));
      const auto limit = record_session_limit_005396e0(nullptr);
      if (limit > 0) {
        if (laps >= limit) {
          store_startup_record<std::uint32_t>(base, 0x4333, 5u); // checkered
          store_startup_record<std::uint8_t>(base, 0x24, 1);     // session complete
        } else if (laps == limit - 1) {
          store_startup_record<std::uint32_t>(base, 0x4333, 4u); // white flag
        }
      }
    }
  } else {
    // Practice / Qualifying / Happy Hour: keep green flag active until duration elapses.
    if (load_startup_record<std::uint32_t>(base, 0x4333) == 0u) {
      store_startup_record<std::uint32_t>(base, 0x4333, 2u);
      store_startup_record<std::uint32_t>(base, 0x4337, 2u);
    }
    const double duration = static_cast<double>(record_session_duration_005396f0(nullptr));
    if (duration > 0.0 && now >= duration) {
      store_startup_record<std::uint32_t>(base, 0x4333, 5u);
      store_startup_record<std::uint8_t>(base, 0x24, 1);
    }
  }
}

// Main 004167B0: StartupTrackRules per-lane tick (vtable 006ECCF8[9]).
void __fastcall main_track_rules_lane_tick_004167b0(void *self, void *) {
  auto *const base = static_cast<unsigned char *>(self);
  const double now = static_cast<double>(penalty_race_clock_st0());
  const double period = load_startup_record<double>(base, 0x14);
  store_startup_record<double>(base, 0x1c, now + ((period > 0.0) ? period : 0.25));
}

// Main 00417E10: StartupTrackRules select lane (vtable 006ECCF8[13]).
std::int32_t __fastcall main_track_rules_select_00417e10(void *self, void *) {
  return load_startup_record<std::int32_t>(static_cast<unsigned char *>(self), 0x43db);
}

// Main 00417F00: StartupTrackRules flag class getter (vtable 006ECCF8[14]).
std::uint32_t __fastcall main_track_rules_flag_class_00417f00(void *self, void *) {
  return load_startup_record<std::uint32_t>(static_cast<unsigned char *>(self), 0x4333);
}

// Main 00417900: StartupTrackRules clear lane (vtable 006ECCF8[15]).
void __fastcall main_track_rules_clear_lane_00417900(void *self, void *, std::uint32_t lane) {
  if (lane >= 48u)
    return;
  auto *const base = static_cast<unsigned char *>(self);
  store_startup_record<std::uint16_t>(base, 0x436f + lane * 2u, 0);
  store_startup_record<std::uint8_t>(base, 0x4061 + lane, 0);
  store_startup_record<std::uint8_t>(base, 0x42d1 + lane, 0);
  store_startup_record<std::uint8_t>(base, 0x4025 + lane, 0);
}
#endif

// Main 006ECC20 / Server 006EBC20: base SessionResults vtable (22 slots).
void *const gameplay_vtable_006ecc20[22] = {
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
    reinterpret_cast<void *>(&main_session_results_reset_all_0053a760),   // [ 0] +0x00 (00539730)
    reinterpret_cast<void *>(&main_session_results_clear_flags_0053a860), // [ 1] +0x04 (005397D0)
    reinterpret_cast<void *>(&main_session_results_reset_session_0053a870), // [ 2] +0x08 (005397E0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),                        // [ 3] +0x0C (00539830)
#else
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 0] +0x00
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 1] +0x04
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 2] +0x08
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 3] +0x0C
#endif
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 4] +0x10
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 5] +0x14
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 6] +0x18
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 7] +0x1C
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 8] +0x20
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 9] +0x24
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [10] +0x28
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [11] +0x2C
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [12] +0x30
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [13] +0x34
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [14] +0x38
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [15] +0x3C
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [16] +0x40
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [17] +0x44
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [18] +0x48
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [19] +0x4C
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [20] +0x50
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [21] +0x54
};

// Main 006ECC78 / Server 006EBC78: StartupSession vtable (13 slots).
void *const gameplay_vtable_006ecc78[13] = {
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 0] +0x00 (0041B3E0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 1] +0x04 (0041B3F0)
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
    reinterpret_cast<void *>(&main_startup_session_reset_0053b370),       // [ 2] +0x08 (0053B370)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),                        // [ 3] +0x0C (0053B360)
    reinterpret_cast<void *>(&main_startup_session_reset_car_0053b400),   // [ 4] +0x10 (0053B400)
    reinterpret_cast<void *>(&main_startup_session_forward_car_0053b470), // [ 5] +0x14 (0053B470)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),                        // [ 6] +0x18 (0053B510)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),                        // [ 7] +0x1C (0053B480)
    reinterpret_cast<void *>(&main_startup_session_tick_0053bc70),        // [ 8] +0x20 (0053BC70)
    reinterpret_cast<void *>(&main_startup_session_tick2_0053bdd0),       // [ 9] +0x24 (0053BDD0)
#else
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 2] +0x08 (0053B370)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 3] +0x0C (0053B360)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 4] +0x10 (0053B400)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 5] +0x14 (0053B470)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 6] +0x18 (0053B510)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 7] +0x1C (0053B480)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 8] +0x20 (0053BC70)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 9] +0x24 (0053BDD0)
#endif
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [10] +0x28 (0041B3D0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [11] +0x2C (0053B640)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [12] +0x30 (0041ADE0)
};

// Main 006ECCB0 / Server 006EBCB0: StartupTransferSimulation vtable (16 slots).
void *const gameplay_vtable_006eccb0[16] = {
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 0] +0x00 (0053E970)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 1] +0x04 (0053E9E0)
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
    reinterpret_cast<void *>(&main_transfer_sim_reset_0053ec80), // [ 2] +0x08 (0053EC80)
#else
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 2] +0x08 (0053EC80)
#endif
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 3] +0x0C (0041B400)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 4] +0x10 (0053ECD0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 5] +0x14 (0053EDF0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 6] +0x18 (0053EE60)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 7] +0x1C (0041B3A0)
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
    reinterpret_cast<void *>(&main_transfer_sim_tick_0053f8e0),  // [ 8] +0x20 (0053F8E0)
    reinterpret_cast<void *>(&main_transfer_sim_tick2_0053f020), // [ 9] +0x24 (0053F020)
#else
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 8] +0x20 (0053F8E0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 9] +0x24 (0053F020)
#endif
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [10] +0x28 (0041B3D0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [11] +0x2C (0053E9F0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [12] +0x30 (0041AE00)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [13] +0x34 (0041AE20)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [14] +0x38 (0041AE40)
    reinterpret_cast<void *>(&gameplay_vtbl_ret8), // [15] +0x3C (0041AE60)
};

#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
// Main 006ECCF8: StartupTrackRules vtable (16 slots; Server uses track_rule_methods_006ebcf8).
void *const gameplay_vtable_006eccf8[16] = {
    reinterpret_cast<void *>(&main_track_rules_select_lane_00415480), // [ 0] +0x00 (00415480)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),                    // [ 1] +0x04 (0041B3F0)
    reinterpret_cast<void *>(&main_track_rules_reset_00415500),       // [ 2] +0x08 (00415500)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),                    // [ 3] +0x0C (0053D110)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),                    // [ 4] +0x10 (0053D120)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),                    // [ 5] +0x14 (0053D2D0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),                    // [ 6] +0x18 (0053D360)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),                    // [ 7] +0x1C (004178C0)
    reinterpret_cast<void *>(&main_track_rules_tick_004157a0),        // [ 8] +0x20 (004157A0)
    reinterpret_cast<void *>(&main_track_rules_lane_tick_004167b0),   // [ 9] +0x24 (004167B0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),                    // [10] +0x28 (0053D4D0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),                    // [11] +0x2C (00419660)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),                    // [12] +0x30 (004196F0)
    reinterpret_cast<void *>(&main_track_rules_select_00417e10),      // [13] +0x34 (00417E10)
    reinterpret_cast<void *>(&main_track_rules_flag_class_00417f00),  // [14] +0x38 (00417F00)
    reinterpret_cast<void *>(&main_track_rules_clear_lane_00417900),  // [15] +0x3C (00417900)
};
#endif

// Main 006ECD68 / Server 006EBD68: SessionResults primary vtable (25 slots),
// wired to the real recovered reset/tick/grid/session/clock/config methods.
void *const gameplay_vtable_006ecd68[25] = {
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
    reinterpret_cast<void *>(&main_session_results_reset_all_0053a760),     // [ 0] +0x00 (004152F0 -> 0053A760)
    reinterpret_cast<void *>(&main_session_results_clear_flags_0053a860),   // [ 1] +0x04 (0053A860 -> 005397D0)
    reinterpret_cast<void *>(&main_session_results_reset_session_0053a870), // [ 2] +0x08 (00415300 -> 0053A870)
    reinterpret_cast<void *>(&main_session_results_finalize_0053a990),      // [ 3] +0x0C (0053A990)
#else
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 0] +0x00
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 1] +0x04
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 2] +0x08
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 3] +0x0C
#endif
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 4] +0x10 (0041B370)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 5] +0x14 (0041B380)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 6] +0x18 (0041B390)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 7] +0x1C (0041B3A0)
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
    reinterpret_cast<void *>(&main_session_results_tick_0053aa40), // [ 8] +0x20 (0053AA40)
#else
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 8] +0x20 (0053AA40)
#endif
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),                                         // [ 9] +0x24 (0041B3C0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),                                         // [10] +0x28 (0041B3D0)
    reinterpret_cast<void *>(&record_grid_for_session_00415310),                           // [11] +0x2C (00415310)
    reinterpret_cast<void *>(&record_current_grid_00415350),                               // [12] +0x30 (00415350)
    reinterpret_cast<void *>(&CRT_IMAGE(record_session_index_005396a0, record_session_index_005391b0)),       // [13] +0x34
    reinterpret_cast<void *>(&CRT_IMAGE(record_session_position_005396b0, record_session_position_005391c0)), // [14] +0x38
    reinterpret_cast<void *>(&CRT_IMAGE(record_session_kind_005396c0, record_session_kind_005391d0)),         // [15] +0x3C
    reinterpret_cast<void *>(&CRT_IMAGE(record_session_stage_005396d0, record_session_stage_005391e0)),       // [16] +0x40
    reinterpret_cast<void *>(&CRT_IMAGE(record_session_limit_005396e0, record_session_limit_005391f0)),       // [17] +0x44
    reinterpret_cast<void *>(&CRT_IMAGE(record_session_duration_005396f0, record_session_duration_00539200)), // [18] +0x48
    reinterpret_cast<void *>(&CRT_IMAGE(record_session_clock_00539700, record_session_clock_00539210)),       // [19] +0x4C
    reinterpret_cast<void *>(&CRT_IMAGE(record_session_count_00539710, record_session_count_00539220)),       // [20] +0x50
    reinterpret_cast<void *>(&CRT_IMAGE(record_configuration_00539720, record_configuration_00539230)),       // [21] +0x54
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),                                         // [22] +0x58 (00415450)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),                                         // [23] +0x5C (00415370)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),                                         // [24] +0x60 (004153F0)
};

// Main 006ECDCC / Server 006EBDCC: vtable (12 slots).
void *const gameplay_vtable_006ecdcc[12] = {
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 0] +0x00 (0041B3E0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 1] +0x04 (0041B3F0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 2] +0x08 (0053C200)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 3] +0x0C (0053B360)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 4] +0x10 (0053C250)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 5] +0x14 (0053C260)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 6] +0x18 (0041B390)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 7] +0x1C (0041B3A0)
    reinterpret_cast<void *>(&gameplay_phase4_tick_due), // [ 8] +0x20 (0041B3B0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 9] +0x24 (0041B3C0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [10] +0x28 (0041B3D0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [11] +0x2C (0053C400)
};

// Main 006ECE88 / Server 006EBE88: spotter/radio phase interface (16 slots).
void *const gameplay_vtable_006ece88[16] = {
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),     // [ 0] +0x00 (0041B3E0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),     // [ 1] +0x04 (0041B3F0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),     // [ 2] +0x08 (0041AF10)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),     // [ 3] +0x0C (0041B400)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),     // [ 4] +0x10 (0041B370)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),     // [ 5] +0x14 (0041B380)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),     // [ 6] +0x18 (0041B390)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),     // [ 7] +0x1C (0041B3A0)
    reinterpret_cast<void *>(&gameplay_phase4_tick_due), // [ 8] +0x20 (0041AFA0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),     // [ 9] +0x24 (0041B3C0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),     // [10] +0x28 (0041B3D0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret8),     // [11] +0x2C (0041B340)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),     // [12] +0x30 (0041B330 -> 0044D1F0, ret 0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0),     // [13] +0x34 (0053E4A0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4),     // [14] +0x38 (0041AF50)
    reinterpret_cast<void *>(&gameplay_vtbl_flag_2c0), // [15] +0x3C (0041B430)
};

// Main 006ECEC8 / Server 006EBEC8: vtable (16 slots).
void *const gameplay_vtable_006ecec8[16] = {
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 0] +0x00 (0041B3E0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 1] +0x04 (0041B3F0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 2] +0x08 (0041AE70)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 3] +0x0C (0041AEA0 -> 00450330, ret 0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 4] +0x10 (0041B370)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 5] +0x14 (0041B380)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 6] +0x18 (0041B390)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 7] +0x1C (0041B3A0)
    reinterpret_cast<void *>(&gameplay_phase4_tick_due), // [ 8] +0x20 (0041AEB0 -> 0044C6C0, ret 0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 9] +0x24 (0041B3C0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [10] +0x28 (0041B3D0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret8), // [11] +0x2C (0041AEE0 -> 0044E6E0, ret 8)
    reinterpret_cast<void *>(&gameplay_vtbl_ret8), // [12] +0x30 (0041B440)
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [13] +0x34 (0041AEF0)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [14] +0x38 (0041B450)
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [15] +0x3C (0041AF00)
};

// Main 006ECF08 / 006ECF38 / 006ECF68 / 006ECF98 (Server 006EBF08..006EBF98):
// 12-slot phase-four record interface vtable (exact ret N per slot).
void *const gameplay_vtable_phase4_12[12] = {
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 0] +0x00
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 1] +0x04
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 2] +0x08
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 3] +0x0C
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 4] +0x10
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 5] +0x14
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 6] +0x18
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [ 7] +0x1C
    reinterpret_cast<void *>(&gameplay_phase4_tick_due), // [ 8] +0x20
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [ 9] +0x24
    reinterpret_cast<void *>(&gameplay_vtbl_ret4), // [10] +0x28
    reinterpret_cast<void *>(&gameplay_vtbl_ret0), // [11] +0x2C
};
} // namespace

// Main/Server 00414E80. The binary writes one pointer word.
void __cdecl cpp_initializer_00414e80() {
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x007a7ef0u, 0x007a6f60u), 1>(), 0,
      &gameplay_vtable_006ecc78[0]);
}
// Main/Server 00414F80 initializes six 48x512 grids and eight 1x512 grids.
void __cdecl cpp_initializer_00414f80() {
  store_startup_record<std::uint8_t>(
      startup_zero_storage<CRT_IMAGE(0x007c0676u, 0x007bf6e6u), 1>(), 0, 0);
  auto *const primary =
      startup_zero_storage<CRT_IMAGE(0x007e775cu, 0x007e67ccu), 1>();
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x007bf3f0u, 0x007be460u), 1>(), 0,
      &gameplay_vtable_006ecc20[0]);
  for (unsigned i = 0; i != 6; ++i) {
    auto *const row = primary + i * 0x18b44;
    reinterpret_cast<network::RecordedGridView *>(row - 0x18044)
        ->initialize_005433c0(row - 0x18000, row, row + 0x300, 48, 0x200);
  }

  auto *const secondary =
      startup_zero_storage<CRT_IMAGE(0x008642f4u, 0x00863364u), 1>();
  for (unsigned i = 0; i != 8; ++i) {
    auto *const row = secondary + i * 0x1054;
    reinterpret_cast<network::RecordedGridView *>(row - 0x844)
        ->initialize_005433c0(row - 0x800, row, row + 0x10, 1, 0x200);
  }
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x007bf3f0u, 0x007be460u), 1>(), 0,
      &gameplay_vtable_006ecd68[0]);
}

// Main/Server 00414EA0. The binary writes the value-table pointer into two
// 48-entry clock arrays, then writes one more pointer word.
void __cdecl cpp_initializer_00414ea0() {
  const auto *const value_table = CRT_IMAGE(
      network::value_table_006eccf0, startup_flag_timer_methods_006ebcf0);
  auto *const first =
      startup_zero_storage<CRT_IMAGE(0x007a7258u, 0x007a62c8u), 1>();
  auto *const second =
      startup_zero_storage<CRT_IMAGE(0x007a7498u, 0x007a6508u), 1>();
  for (std::uint32_t i = 0; i != 48; ++i)
    store_startup_record(first, i * 12, value_table);
  for (std::uint32_t i = 0; i != 48; ++i)
    store_startup_record(second, i * 12, value_table);
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x007a6e28u, 0x007a5e98u), 1>(), 0,
      &gameplay_vtable_006eccb0[0]);
}

// Main/Server 00414EF0. The binary fills 12- and 48-entry clock arrays and
// writes the observed pointer words in between and after them.
void __cdecl cpp_initializer_00414ef0() {
  const auto *const value_table = CRT_IMAGE(
      network::value_table_006eccf0, startup_flag_timer_methods_006ebcf0);
  auto *const first =
      startup_zero_storage<CRT_IMAGE(0x0076b255u, 0x0076a2c5u), 1>();
  for (std::uint32_t i = 0; i != 12; ++i)
    store_startup_record(first, i * 12, value_table);
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x0076b2edu, 0x0076a35du), 1>(), 0,
      value_table);
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x0076f285u, 0x0076e2f5u), 1>(), 0,
      value_table);
  auto *const second =
      startup_zero_storage<CRT_IMAGE(0x0076f2c1u, 0x0076e331u), 1>();
  for (std::uint32_t i = 0; i != 48; ++i)
    store_startup_record(second, i * 12, value_table);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  store_startup_record(startup_zero_storage<0x0076a2a0u, 1>(), 0,
                       &track_rule_methods_006ebcf8);
#else
  store_startup_record(startup_zero_storage<0x0076b230u, 1>(), 0,
                       &gameplay_vtable_006eccf8[0]);
#endif
}

// Main/Server 00415020. The binary writes one pointer word.
void __cdecl cpp_initializer_00415020() {
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x0076b140u, 0x0076a1b0u), 1>(), 0,
      &gameplay_vtable_006ecdcc[0]);
}

// CRT row 218 in both images; 004150A0 tail-enters 004150B0.
void __cdecl cpp_initializer_004150a0() {
  auto *const receiver =
      startup_zero_storage<CRT_IMAGE(0x0086be30, 0x0086aea0)>();
  store_startup_record(receiver, 0x8b, &environment_timer_methods[0]);
  for (unsigned i = 0; i != 12; ++i)
    store_startup_record(receiver, 0x9b + i * 0xc,
                         &environment_timer_methods[0]);
  store_startup_record(receiver, 0x12b, &environment_timer_methods[0]);
  store_startup_record(receiver, 0, &environment_methods);
}
// Main/Server 004150E0 writes one method-table pointer.
void __cdecl cpp_initializer_004150e0() {
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x007a6998u, 0x007a5a08u), 1>(), 0,
      &gameplay_vtable_006ece88[0]);
}

// Main/Server 00415100 writes one method-table pointer.
void __cdecl cpp_initializer_00415100() {
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x0086be08u, 0x0086ae78u), 1>(), 0,
      &gameplay_vtable_006ecec8[0]);
}

// Main/Server 00415120 writes two table pointers in each of two records.
void __cdecl cpp_initializer_00415120() {
  auto *const records =
      startup_zero_storage<CRT_IMAGE(0x007a67c0u, 0x007a5830u), 1>();
  for (unsigned i = 0; i != 2; ++i) {
    auto *const record = records + i * 0x9b;
    store_startup_record(record, 0, &gameplay_vtable_phase4_12[0]);
    store_startup_record(record, 0x8b, &environment_timer_methods[0]);
  }
}

// Main/Server 00415160 fills two record tables with the observed method
// pointers.
void __cdecl cpp_initializer_00415160() {
  auto *const records =
      startup_zero_storage<CRT_IMAGE(0x007a6c60u, 0x007a5cd0u), 1>();
  for (unsigned i = 0; i != 2; ++i) {
    auto *const record = records + i * 0x9b;
    store_startup_record(record, 0x8b, &environment_timer_methods[0]);
    store_startup_record(record, 0, &gameplay_vtable_phase4_12[0]);
  }
}

// Main/Server 004151A0 fills 26 records with the observed method pointers.
void __cdecl cpp_initializer_004151a0() {
  auto *const records =
      startup_zero_storage<CRT_IMAGE(0x007be430u, 0x007bd4a0u), 1>();
  for (unsigned i = 0; i != 26; ++i) {
    auto *const record = records + i * 0x9b;
    store_startup_record(record, 0x8b, &environment_timer_methods[0]);
    store_startup_record(record, 0, &gameplay_vtable_phase4_12[0]);
  }
}

// Main/Server 004151E0 writes two method-table pointers.
void __cdecl cpp_initializer_004151e0() {
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x007a6983u, 0x007a59f3u), 1>(), 0,
      &environment_timer_methods[0]);
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x007a68f8u, 0x007a5968u), 1>(), 0,
      &gameplay_vtable_phase4_12[0]);
}

// CRT row 844, 0044FD60 -> 0044FD70: publish only the spotter clock table.
void __cdecl cpp_initializer_0044fd60() {
  store_startup_record(
      startup_zero_storage<CRT_IMAGE(0x0089b900u, 0x0089a970u)>(), 0,
      &environment_timer_methods[0]);
}

// CRT row 861, 004510A0 -> 004510B0 in both images. Both clock slots use
// Main 006ECE80 / Server 006EBE80, whose first entry is 0041B420 (row 844).
void __cdecl cpp_initializer_004510a0() {
  auto *const records =
      startup_zero_storage<CRT_IMAGE(0x0089b978u, 0x0089a9e8u)>();
  for (unsigned i = 0; i != 5; ++i) {
    auto *const record = records + i * 0x3e;
    store_startup_record(record, 0x1a, &environment_timer_methods[0]);
    store_startup_record(record, 0x26, &environment_timer_methods[0]);
    store_startup_record(record, 0x00, 0u);
    store_startup_record(record, 0x06, 0xffffffffu);
    store_startup_record(record, 0x0a, 0xffffffffu);
    store_startup_record<std::uint16_t>(record, 0x04, 0);
    store_startup_record(record, 0x0e, 0xffffffffu);
    store_startup_record(record, 0x12, 0u);
    store_startup_record(record, 0x16, 0xbff00000u);
    store_startup_record(record, 0x32, 0xffffu);
    store_startup_record(record, 0x1e, 0u);
    store_startup_record(record, 0x22, 0xbff00000u);
    store_startup_record(record, 0x2a, 0u);
    store_startup_record(record, 0x2e, 0xbff00000u);
    store_startup_record(record, 0x3a, 0u);
    store_startup_record(record, 0x36, 0u);
  }
}

// Record table +2c/+30 in both images. The current-grid entry takes no
// stack arguments; the caller may already have the next call's argument there.
unsigned char *__thiscall
record_grid_for_session_00415310(unsigned char *receiver, std::int32_t index) {
  if (static_cast<std::uint32_t>(index) >= 6)
    return nullptr;
  return receiver + 0x10328 + 0x18b44 * index;
}

unsigned char *__thiscall
record_current_grid_00415350(unsigned char *receiver) {
  using ReadIndex = std::int32_t(__thiscall *)(unsigned char *);
  using ReadGrid = unsigned char *(__thiscall *)(unsigned char *, std::int32_t);
  const auto *const methods =
      load_startup_record<const unsigned char *>(receiver);
  const auto index = load_startup_record<ReadIndex>(methods, 0x34)(receiver);
  return load_startup_record<ReadGrid>(methods, 0x2c)(receiver, index);
}

// Record table +34..+54; the thunks read the live background cells, not the
// replay selector. Keep the integer and x87 return paths separately typed.
std::int32_t __thiscall
CRT_IMAGE(record_session_index_005396a0,
          record_session_index_005391b0)(unsigned char *) {
  return static_cast<std::int32_t>(background_session_index());
}

std::int32_t __thiscall
CRT_IMAGE(record_session_position_005396b0,
          record_session_position_005391c0)(unsigned char *) {
  return load_startup_record<std::int32_t>(
      startup_zero_storage<CRT_IMAGE(0x00c067dc, 0x00c0584c)>());
}

std::int32_t __thiscall
CRT_IMAGE(record_session_kind_005396c0,
          record_session_kind_005391d0)(unsigned char *) {
  return background_session_kind();
}

std::int32_t __thiscall
CRT_IMAGE(record_session_stage_005396d0,
          record_session_stage_005391e0)(unsigned char *) {
  return background_session_stage();
}

std::int32_t __thiscall
CRT_IMAGE(record_session_limit_005396e0,
          record_session_limit_005391f0)(unsigned char *) {
  const auto index = background_session_index();
  const auto base = reinterpret_cast<std::uintptr_t>(
      startup_zero_storage<background_config_address, 1>());
  return load_startup_record<std::int16_t>(
      reinterpret_cast<const unsigned char *>(base + 0x6d + index * 8));
}

long double __thiscall
CRT_IMAGE(record_session_duration_005396f0,
          record_session_duration_00539200)(unsigned char *) {
  return load_startup_record<float>(background_session_row(), 4);
}

long double __thiscall
CRT_IMAGE(record_session_clock_00539700,
          record_session_clock_00539210)(unsigned char *receiver) {
  return environment_clock_0041b420(receiver);
}

std::int32_t __thiscall
CRT_IMAGE(record_session_count_00539710,
          record_session_count_00539220)(unsigned char *) {
  return load_startup_record<std::int32_t>(
      startup_zero_storage<background_config_address, 1>(), 0x67);
}

unsigned char *__thiscall
CRT_IMAGE(record_configuration_00539720,
          record_configuration_00539230)(unsigned char *) {
  return startup_zero_storage<background_config_address, 1>();
}

// 00413CD0 / 00413D10 / 00413D50 set a distinct table and register their own
// exit callback.
void __cdecl cpp_initializer_00413cd0() {
  initialize_setup_record<CRT_IMAGE(0x0076b100, 0x0076a170), 0>();
}
void __cdecl cpp_initializer_00413d10() {
  initialize_setup_record<CRT_IMAGE(0x0076b10c, 0x0076a17c), 2>();
}
void __cdecl cpp_initializer_00413d50() {
  initialize_setup_record<CRT_IMAGE(0x0076b104, 0x0076a174), 3>();
}

namespace {
struct SessionStageHeader {
  const session_stage::StageMethods *methods;
  char *name;
};
static_assert(sizeof(SessionStageHeader) == 8);

template <std::uint32_t Address>
void initialize_session_stage(const session_stage::StageMethods *methods,
                              char *name) {
  static_assert(Address % alignof(SessionStageHeader) == 0 &&
                Address >= early_address);
  unsigned char *storage;
  if constexpr (Address < zero_address) {
    static_assert(Address + sizeof(SessionStageHeader) <= zero_address);
    storage =
        CRT_IMAGE(main_zero_prefix_00760b30, server_zero_prefix_0075fba0) +
        (Address - early_address);
  } else {
    storage = startup_zero_storage<Address>();
  }
  auto &stage = *reinterpret_cast<volatile SessionStageHeader *>(storage);
  stage.name = name;
  stage.methods = methods;
}
} // namespace

#define SESSION_STAGE(name, entry, main_home, server_home, main_methods,       \
                      server_methods, text)                                    \
  extern const session_stage::StageMethods CRT_IMAGE(main_methods,             \
                                                     server_methods);          \
  static char name##_stage_name[] = text;                                      \
  void __cdecl initialize_##name##_stage_##entry() {                           \
    initialize_session_stage<CRT_IMAGE(main_home, server_home)>(               \
        &CRT_IMAGE(main_methods, server_methods), name##_stage_name);          \
  }
SESSION_STAGE(practice, 004095b0, 0x00760ff4u, 0x00760064u,
              stage_methods_006ea554, stage_methods_006e9554, "Practice")
SESSION_STAGE(lone_qualify, 004095e0, 0x00760fecu, 0x0076005cu,
              stage_methods_006ea57c, stage_methods_006e957c, "LoneQualify")
SESSION_STAGE(warmup, 00409610, 0x00761000u, 0x00760070u,
              stage_methods_006ea5a4, stage_methods_006e95a4, "Warmup")
SESSION_STAGE(race, 00409640, 0x00761010u, 0x00760080u, stage_methods_006ea5cc,
              stage_methods_006e95cc, "Race")
SESSION_STAGE(pace_car, 00409670, 0x00760fc0u, 0x00760030u,
              stage_methods_006ea5f4, stage_methods_006e95f4, "PaceCar")
#undef SESSION_STAGE

namespace {

// Main 005F8FB0 / Server 005F8AC0: only the CRT-time thread fields.
void *initialize_startup_task_thread(core::TaskThread &thread) {
  static_assert(offsetof(core::TaskThread, value_5c) == 0x5c);
  static_assert(offsetof(core::TaskThread, value_78) == 0x78);
  static_assert(offsetof(core::TaskThread, running) == 0x81);
  static_assert(offsetof(core::TaskThread, closed) == 0x82);
  volatile auto &state = thread;
  state.value_5c = -1;
  state.value_78 = 0;
  state.initialized = 0;
  state.running = 0;
  state.closed = 0;
  return &thread;
}

} // namespace

// Main 005F7DB0 / Server 005F78C0: background thread at scheduler +0x11c.
void *__cdecl CRT_IMAGE(cpp_initializer_005f7db0, cpp_initializer_005f78c0)() {
  return initialize_startup_task_thread(
      CRT_IMAGE(task_scheduler_00f72154, task_scheduler_00f711c4).background);
}

// Main 005F7DD0 / Server 005F78E0: server thread at scheduler +0x44.
void *__cdecl CRT_IMAGE(cpp_initializer_005f7dd0, cpp_initializer_005f78e0)() {
  return initialize_startup_task_thread(
      CRT_IMAGE(task_scheduler_00f72154, task_scheduler_00f711c4).server);
}

// The catalog constructor returns its receiver without writing to it.
void *__cdecl CRT_IMAGE(initialize_layout_catalog_005f9700,
                        initialize_layout_catalog_005f9210)() {
  return startup_zero_storage<CRT_IMAGE(0x00f72794u, 0x00f71804u), 1>();
}

// Main 0060E280 -> 0060FC80 / Server 0060DD90 -> 0060F790.
void *__cdecl CRT_IMAGE(cpp_initializer_0060e280, cpp_initializer_0060dd90)() {
  // Main's registry_timing_state_00f72820 aliases this arena.
  auto *const state =
      startup_zero_storage<CRT_IMAGE(0x00f72820u, 0x00f71890u)>();
  store_startup_record<std::uint32_t>(state, 0x00, 0);
  store_startup_record<std::uint32_t>(state, 0x38, 0);
  store_startup_record<std::uint32_t>(state, 0x3c, 0xffffffffu);
  store_startup_record<std::uint32_t>(state, 0x40, 0);
  store_startup_record<std::uint32_t>(state, 0x44, 0);
  store_startup_record<std::uint8_t>(state, 0x48, 0);
  for (std::uint32_t offset = 0x08; offset < 0x38; offset += 4)
    store_startup_record<std::uint32_t>(state, offset, 0);
  return state;
}

namespace {

using ViewKey = nr2003::server::view_text::Text;

template <std::uint32_t Home> ViewKey &view_key() {
  return *reinterpret_cast<ViewKey *>(startup_zero_storage<Home>());
}

void reset_view_key(ViewKey &key) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  view_text::destroy(key);
#else
  reset_native_string_0062e250(&key, nullptr, 1);
#endif
}

template <std::uint32_t Home> void __cdecl finish_view_key() {
  reset_view_key(view_key<Home>());
}

template <std::uint32_t Home, auto &Seed>
void construct_view_key(std::uint32_t entry_ecx) {
  // Each private seed has a fixed nonempty length; the native overlength
  // branch cannot be reached.
  constexpr auto length = sizeof(Seed) - 1;
  static_assert(length != 0 && length <= 0xfffffffdu);
  constexpr auto word_bytes = sizeof(std::uint32_t);
  constexpr auto whole_bytes = length - length % word_bytes;
  using Word = StartupRecordField<std::uint32_t>;

  auto &key = view_key<Home>();
  key.tag = static_cast<std::uint8_t>(entry_ecx >> 24);
  key.data = nullptr;
  key.length = 0;
  key.capacity = 0;
  key.length = 0;
  reset_view_key(key);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  view_text::grow(key, length);
#else
  grow_native_string_006335d0(&key, nullptr, length);
#endif
  auto *const data = reinterpret_cast<volatile unsigned char *>(key.data);
  for (std::uint32_t offset = 0; offset < whole_bytes; offset += word_bytes)
    reinterpret_cast<volatile Word *>(data + offset)->value =
        reinterpret_cast<const volatile Word *>(Seed + offset)->value;
  key.length = length;
  for (std::uint32_t offset = whole_bytes; offset < length; ++offset)
    data[offset] = Seed[offset];
  data[length] = '\0';
  CRT_IMAGE(register_exit_006c4f40,
            register_exit_006c4a50)(finish_view_key<Home>);
}

} // namespace

// The CRT table calls a cdecl entry, but the native constructor reads
// ECX[31:24].
#define VIEW_KEY_STARTUP(name, main, server, main_home, server_home, text)     \
  namespace {                                                                  \
  alignas(std::uint32_t) volatile unsigned char name##_seed[] = text;          \
  [[gnu::used]] __declspec(noinline) void __fastcall name##_from_ecx(          \
      std::uint32_t entry_ecx) {                                               \
    construct_view_key<CRT_IMAGE(main_home, server_home), name##_seed>(        \
        entry_ecx);                                                            \
  }                                                                            \
  }                                                                            \
  __declspec(naked) void __cdecl CRT_IMAGE(main, server)() {                   \
    __asm { jmp name##_from_ecx }                                                \
  }

// Writable seed homes in Main / Server: 007567C8 / 00755830.
VIEW_KEY_STARTUP(status_key, initialize_server_status_key_0061c100,
                 initialize_server_status_key_0061bc10, 0x00f78534, 0x00f775a4,
                 "sv_status")
// 007567D4 / 0075583C.
VIEW_KEY_STARTUP(host_key, initialize_server_host_key_0061c240,
                 initialize_server_host_key_0061bd50, 0x00f78158, 0x00f771c8,
                 "host")
// 007567DC / 00755844.
VIEW_KEY_STARTUP(chat_room_key, initialize_server_chat_room_key_0061c380,
                 initialize_server_chat_room_key_0061be90, 0x00f99a5c,
                 0x00f98acc, "chat_room")
// 007567E8 / 00755850.
VIEW_KEY_STARTUP(key_id, initialize_server_key_id_0061c4c0,
                 initialize_server_key_id_0061bfd0, 0x00f78518, 0x00f77588,
                 "_KeyId")
#undef VIEW_KEY_STARTUP

Initializer CRT_IMAGE(crt_cpp_initializers_0071b000,
                      crt_cpp_initializers_0071a000)[] = {
#define HOME(main, server) ScalarHome<CRT_IMAGE(main, server)>
#define CELL(main, server) ScalarRead<CRT_IMAGE(main, server)>
#define LIT32(bits) LiteralRead<float, std::uint32_t{bits}>
#define LIT64(bits) LiteralRead<double, std::uint64_t{bits}>
#define PRODUCT(first, second) ProductRead<first, second>
#define CRT_NULL(slot) nullptr,
#define CRT_NATIVE(slot, main, main_result, server, server_result)             \
  bind_initializer<&CRT_IMAGE(main, server)>(),
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#define CRT_SERVER_VEHICLE_STATE(slot, entry, data, name, methods, text)       \
  &initialize_server_vehicle_state<slot, data, vehicle_state_name_##name,      \
                                   vehicle_state_methods_##methods>,
#else
#define CRT_SERVER_VEHICLE_STATE(slot, entry, data, name, methods, text)       \
  &start_vehicle_state_##entry,
#endif
#define CRT_BOUND(slot, main_scope, main, main_result, server_scope, server,   \
                  server_result)                                               \
  bind_initializer<&CRT_IMAGE(main_scope::main, server_scope::server)>(),
#define CRT_DIVIDE(slot, destination, numerator, denominator)                  \
  &initialize_scalar_quotient<destination, numerator, denominator>,
#define CRT_MULTIPLY(slot, destination, left, right)                           \
  &initialize_scalar_product<destination, left, right>,
#define CRT_STORES(slot, main, server, type, a, b, c, d)                       \
  &initialize_four_cells<CRT_IMAGE(main, server), type, a, b, c, d>,
#define CRT_STORES_ORDERED(slot, main, server, type, order, a, b, c, d)        \
  &initialize_four_cells<CRT_IMAGE(main, server), type, a, b, c, d, order>,
#define CRT_FIXED_POOL(slot, main, server, main_data, server_data, bytes,      \
                       stride, layout)                                         \
  &initialize_fixed_pool<CRT_IMAGE(main, server),                              \
                         CRT_IMAGE(main_data, server_data), bytes, stride,     \
                         PoolLayout::layout>,
#define CRT_PUBLISH_FIXED_POOL(slot, main, server, main_owner, server_owner)   \
  &publish_fixed_pool<CRT_IMAGE(main, server),                                 \
                      CRT_IMAGE(main_owner, server_owner)>,
#define CRT_ATOMIC_REFERENCE(slot, main, server)                               \
  &initialize_atomic_reference<CRT_IMAGE(main, server)>,
#define CRT_SETUP_RECORD(slot, main, server, main_record, server_record, kind) \
  &initialize_setup_record<CRT_IMAGE(main_record, server_record),              \
                           SetupRecordKind::kind>,
#define CRT_PROFILE(slot, main, server, kind, main_data, server_data, count,   \
                    main_guard, server_guard, bit)                             \
  &StaticProfileBank<StartupProfile::kind, CRT_IMAGE(main_data, server_data),  \
                     count, CRT_IMAGE(main_guard, server_guard), bit>::start,
#define CRT_PLAYER_OPTION(slot, main, server, kind, main_record,               \
                          server_record, main_value, server_value, initial,    \
                          section_text, key_text, description_text, ...)       \
  CRT_PROFILE_OPTION(slot, main, server, kind, main_record, server_record,     \
                     main_value, server_value, initial, 20, section_text,      \
                     key_text, description_text __VA_OPT__(, __VA_ARGS__))
#define CRT_PROFILE_OPTION(slot, main, server, kind, main_record,              \
                           server_record, main_value, server_value, initial,   \
                           file, section_text, key_text, description_text,     \
                           ...)                                                \
  [] {                                                                         \
    static char section[] = section_text;                                      \
    static char key[] = key_text;                                              \
    static char description[] = description_text;                              \
    start_profile_option<StartupProfile::kind,                                 \
                         CRT_IMAGE(main_record, server_record),                \
                         CRT_IMAGE(main_value, server_value),                  \
                         initial __VA_OPT__(, __VA_ARGS__)>(file, section,     \
                                                            key, description); \
  },
#define CRT_NETWORK_STRING(                                                    \
    slot, main, server, width, main_record, server_record, main_value,         \
    server_value, file, save, section_text, key_text, description_text, ...)   \
  [] {                                                                         \
    static char section[] = section_text;                                      \
    static char key[] = key_text;                                              \
    static char description[] = description_text;                              \
    start_network_string<width, CRT_IMAGE(main_record, server_record),         \
                         CRT_IMAGE(main_value, server_value)                   \
                             __VA_OPT__(, __VA_ARGS__)>(file, save, section,   \
                                                        key, description);     \
  },
#define CRT_CAPACITY_DEFAULT(slot, main, server, main_set, server_set,         \
                             main_value, server_value, main_profile,           \
                             server_profile)                                   \
  &PlayerCapacityDefault<CRT_IMAGE(main_set, server_set),                      \
                         CRT_IMAGE(main_value, server_value),                  \
                         CRT_IMAGE(main_profile, server_profile)>::start,
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#define CRT_SERVER_FLOAT(slot, main_scope, main, result, server, server_data,  \
                         count)                                                \
  &StaticProfileBank<StartupProfile::Float, server_data, count>::start,
#else
#define CRT_SERVER_FLOAT(slot, main_scope, main, result, server, server_data,  \
                         count)                                                \
  bind_initializer<&main_scope::main>(),
#endif
#define CRT_SHARED_SCOPES(slot, ...)                                           \
  &initialize_shared_scopes<slot, __VA_ARGS__>,
#define CRT_ROOT_SCALES(slot, input, root, first, second, radicand, midpoint,  \
                        multiplier, numerator, factor, scale)                  \
  &initialize_scalar_root_scales<input, root, first, second, radicand,         \
                                 midpoint, multiplier, numerator, factor,      \
                                 scale>,
#define CRT_TRACK_BANK(slot, main, server, outer, inner, span, depth, front,   \
                       rear, ...)                                              \
  [] {                                                                         \
    static constexpr TrackBankSeed seed{                                       \
        outer::value, inner::value, span::value,  depth::value,                \
        front::value, rear::value,  {__VA_ARGS__}};                            \
    initialize_track_bank(startup_zero_storage<CRT_IMAGE(main, server)>(),     \
                          seed);                                               \
  },
#include "crt_initializer_rows.inc"
#undef CRT_NULL
#undef CRT_NATIVE
#undef CRT_SERVER_VEHICLE_STATE
#undef CRT_BOUND
#undef CRT_DIVIDE
#undef CRT_MULTIPLY
#undef CRT_STORES
#undef CRT_STORES_ORDERED
#undef CRT_FIXED_POOL
#undef CRT_PUBLISH_FIXED_POOL
#undef CRT_ATOMIC_REFERENCE
#undef CRT_SETUP_RECORD
#undef CRT_PROFILE
#undef CRT_PLAYER_OPTION
#undef CRT_PROFILE_OPTION
#undef CRT_NETWORK_STRING
#undef CRT_CAPACITY_DEFAULT
#undef CRT_SERVER_FLOAT
#undef CRT_SHARED_SCOPES
#undef CRT_ROOT_SCALES
#undef CRT_TRACK_BANK
#undef HOME
#undef CELL
#undef LIT32
#undef LIT64
#undef PRODUCT
};

static_assert(sizeof CRT_IMAGE(crt_cpp_initializers_0071b000,
                               crt_cpp_initializers_0071a000) /
                  sizeof(Initializer) ==
              3564);

} // namespace CRT_NAMESPACE

#undef CRT_NAMESPACE
#undef CRT_IMAGE
