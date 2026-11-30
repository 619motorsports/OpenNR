#ifndef NR2003_EXTENDED_X87
#error This unit requires the extended x87 compiler rule.
#endif

#include "core/crt_strings.h"
#include "core/game_server_frame_decode.h"
#include "core/game_server_track_initialize.h"
#include "core/game_server_track_reset_startup.h"
#include "core/profile_series.h"
#include "core/season_profile_fields.h"
#include "core/server_race_restore_providers.h"
#include "core/server_season_startup.h"
#include "core/session_model_geometry.h"
#include "core/x87_integer.h"
#include "core/x87_trig.h"
#include "driving_view_configuration.h"
#include "graphics/main_model_render_selection.h"
#include "physics/coefficient_table.h"
#include "physics/damage_condition_input.h"
#include "physics/track_model_resources.h"
#include "record_controller.h"
#include "record_controller_phase.h"
#include "recording_effect_queue.h"
#include "recording_metadata.h"
#include "recording_playback.h"
#include "recording_playback_results.h"
#include "recording_results.h"
#include "replay_observer_shared.h"
#include "runtime/rts.h"
#include "session_transition.h"
#include <cstring>
#include <intrin.h>
#include <type_traits>

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

extern "C" {
void __fastcall
server_construct_profile_005cf812(nr2003::core::SeriesProfileValue *, void *,
                                  std::int32_t, const char *, const char *,
                                  const char *, std::int32_t, std::int32_t);
void __fastcall
server_season_initialize_005cf7d6(nr2003::core::SeriesProfileValue *, void *,
                                  std::int32_t, const char *, const char *,
                                  const char *, std::int32_t, std::int32_t);
void __fastcall
server_season_uninitialize_005cf7d0(nr2003::core::SeriesProfileValue *, void *);
void __fastcall
server_season_destroy_005cf7e2(nr2003::core::SeriesProfileValue *, void *);
}
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_construct_profile_005cf812@32=??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z")

namespace nr2003::core {
long double __cdecl server_random_normal_005f51f0(std::uint32_t);
}

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const double game_expiration_threshold_006e94b0;
const std::uint8_t *__cdecl background_configuration_0055a190();
extern std::uint8_t rule_model_records_00acbaa0[];
extern std::uint8_t track_range_directory_00bdae08[];
void __cdecl notify_render_damage_005928d0(void *, std::uint32_t);
struct StartupRecords;
extern StartupRecords *volatile records_interface_00bdfea8;
struct StartupInterface86aea0;
extern StartupInterface86aea0 *volatile startup_slot_00bdfeb4;
extern void *sound_resources_00d8b3c8[41];
struct StartupInterface7a5a08;
extern StartupInterface7a5a08 *volatile startup_slot_00bdfeb8;
struct StartupModel;
StartupModel *__cdecl model_interface_005385c0();
extern void *selected_model_0075fba8;
long double __cdecl race_clock_00509530();
float __fastcall sample_switch_00520420(const void *, void *, std::uint32_t,
                                        const void *);
void *__cdecl set_model_aux_value_005f5a90(std::uint8_t *);
bool __cdecl in_server_005f83a0();
std::int32_t __cdecl game_background_phase_0055a0b0();
bool __cdecl in_background_005f8380();
void __cdecl background_sleep_005f7aa0();
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void *,
                                                void *);
std::uint8_t __cdecl recording_active_00500f90();
void __cdecl suspend_recording_force_feedback_0054fb80(std::uint8_t);
std::uint8_t *__cdecl background_recorder_00538630();
std::int32_t __cdecl context_mode_005c2830(void *);
void __fastcall reset_stage_auxiliary_mode_00521af0(void *);
bool __fastcall auxiliary_switches_active_00520a50(void *);

void __cdecl reset_recorded_state_00501bf0(std::int32_t);
void __cdecl update_recorded_models_00503210(std::int32_t);
std::int64_t __cdecl task_interval_005f76e0();
std::int32_t __cdecl background_count_005f77c0();
std::uint32_t __fastcall set_recording_transition_00568820(void *, void *,
                                                           std::uint32_t,
                                                           std::uint32_t,
                                                           float);

void __fastcall advance_replay_auxiliary_005a0670(void *, void *, std::uint32_t,
                                                  std::uint32_t);
void __cdecl update_replay_ambient_00593020(std::int32_t);
void __cdecl render_replay_model_005632f0(void *, std::int32_t);
void __cdecl update_replay_results_005034a0();
void **__fastcall construct_replay_voice_004ecbe0(void **, void *,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t);
void __fastcall retain_audio_voice_reference_00483bb0(void **);
void **__fastcall clear_replay_voice_holder_004ecbd0(void **);
void __fastcall release_replay_voice_holder_004ecc70(void **);
void __fastcall release_audio_reference_004c0d90(void *);
void __fastcall set_replay_voice_holder_gain_004ecca0(void **, void *,
                                                      std::uint32_t);
void __cdecl write_track_position_005f53e0(void *, const void *);
std::uint32_t __cdecl write_track_angles_005f55a0(void *, std::uint32_t,
                                                  std::uint32_t, std::uint32_t);
std::uint32_t __cdecl set_track_velocity_005f55d0(std::uint32_t, const void *,
                                                  const void *);
std::uint32_t __cdecl extract_track_frame_angles_005f6fd0(void *, void *,
                                                          void *, const void *);
void __cdecl normalize_track_vector_005f6580(float *);
std::uint32_t __cdecl count10_005ce6c0(std::uint32_t);
std::int32_t __cdecl difference10_005ce6a0(std::uint32_t, std::uint32_t);
std::uint32_t __fastcall receive_track_reset_short_005a1320(void *, void *,
                                                            std::uint8_t *);
std::uint32_t __fastcall receive_embedded_car_packet_005a1250(void *, void *,
                                                              std::uint8_t *);
void __cdecl receive_grouped_model_packet_005b0970(std::uint8_t *,
                                                   std::uint8_t *);
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
const void *startup_integer_methods();
const void *track_ini_profile_methods_006eea4c();
struct TrackRangeFrame;
void __cdecl calculate_track_range_frame_005f5470(TrackRangeFrame *,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t);
extern std::uint32_t auxiliary_group_selectors_0074aac0[2];

bool __cdecl advance_controller_playback_00502f90(std::int32_t);
std::int32_t __cdecl task_get_rate_005f7760();
void __cdecl stage_provider_00562b90(void *, std::uint32_t);
void __cdecl reset_background_model_interfaces_00538dd0(std::uint32_t);
void __cdecl change_recording_playback_00501fb0(float, std::int32_t,
                                                std::int32_t);
void *__fastcall reset_model_aux_0059f5a0(void *);

void *__cdecl allocate_controller_event_00501690(std::int32_t size);
void __cdecl begin_recorded_records_005aaed0();
void __cdecl end_recorded_records_005aaf00();

bool __cdecl recording_ready_00500310();
bool __cdecl recording_playing_00501f70();
void *__cdecl replay_model_transition_00502f80();
std::uint8_t __cdecl compare_damage_packets_0054ad90(const void *,
                                                     const void *);
std::uint32_t __cdecl calculate_track_coordinates_00514c0a(
    float *, float *, float *, float *, float *, float *, float *, float *,
    float *, float *, float *, std::uint32_t, std::uint32_t, std::uint32_t);
long double __cdecl track_pair_wrap_0051684a(std::uint32_t, std::uint32_t);

// External view provider.
void __fastcall update_replay_view_005692f0(void *);

std::uintptr_t __cdecl recording_model_at_005a9e70(std::uint32_t);
extern "C" {
__declspec(dllimport) extern void(__cdecl *volatile clrDebugWin)();
__declspec(dllimport) extern void(__cdecl *volatile XYdprintf)(std::uint32_t,
                                                               std::uint32_t,
                                                               const char *,
                                                               ...);
}
void __cdecl apply_replay_ambient_event_00592fe0(std::uint32_t, std::uint32_t,
                                                 const std::int8_t *);

namespace {
constexpr auto *cell(std::uint32_t address) {
  return server_zero_state_00760000 + (address - 0x00760000);
}

volatile std::uint8_t &recording_flag(std::uint32_t address) {
  return *static_cast<volatile std::uint8_t *>(cell(address));
}

constexpr auto *recording_allocation_00b6fe18 = cell(0x00b6fe18);
constexpr auto *recording_allocated_size_00b6fe1c = cell(0x00b6fe1c);
constexpr auto *recording_begin_00b6fe20 = cell(0x00b6fe20);
constexpr auto *recording_capacity_00b6fe24 = cell(0x00b6fe24);
constexpr auto *recording_end_00b6fe28 = cell(0x00b6fe28);
constexpr auto *recording_oldest_00b6fe2c = cell(0x00b6fe2c);
constexpr auto *recording_interval_00b70630 = cell(0x00b70630);

constexpr auto *recording_mode_00b70634 = cell(0x00b70634);
constexpr auto *recording_saved_header_00b70638 = cell(0x00b70638);
constexpr auto *recording_saved_cursor_00b7063c = cell(0x00b7063c);
constexpr auto *recording_scratch_done_00b70e40 = cell(0x00b70e40);
constexpr auto *recording_record_count_00b8d5f6 = cell(0x00b8d5f6);
constexpr auto *recording_stage_00b8d5fa = cell(0x00b8d5fa);
constexpr auto *recording_header_00b8d5fe = cell(0x00b8d5fe);
constexpr auto *recording_event_header_00b8d602 = cell(0x00b8d602);
constexpr auto *recording_cursor_00b8d606 = cell(0x00b8d606);
constexpr auto *recording_playback_active_00b8d60a = cell(0x00b8d60a);
constexpr auto *recording_playback_cursor_00b8d60e = cell(0x00b8d60e);
constexpr auto *recording_playback_remaining_00b8d612 = cell(0x00b8d612);
constexpr auto *recording_countdown_00b8d616 = cell(0x00b8d616);
constexpr auto *recording_speed_00b8d61a = cell(0x00b8d61a);
constexpr auto *recording_reciprocal_00b8d61e = cell(0x00b8d61e);
constexpr auto *recording_reciprocal_countdown_00b8d61f = cell(0x00b8d61f);
constexpr auto *recording_marker_skipped_00b8d624 = cell(0x00b8d624);
constexpr auto *recording_marker_cursor_00b8d625 = cell(0x00b8d625);
constexpr auto *recording_wrapped_00b8d629 = cell(0x00b8d629);
constexpr auto *recording_transition_00b8d62d = cell(0x00b8d62d);
constexpr float recording_zero_006e9454 = 0.0f;

__forceinline core::X87Order compare_recording_step(std::uint32_t bits) {
  const auto step = __builtin_bit_cast(float, bits);
  return core::binding_compare_float(core::binding_load_float(step),
                                     recording_zero_006e9454);
}
constexpr auto *recording_observer_00b8d98d = cell(0x00b8d98d);
constexpr auto *default_model_ready_00b8e1cc = cell(0x00b8e1cc);
constexpr auto *record_controller_stage_cell_00c05850 = cell(0x00c05850);
constexpr auto *task_playback_clock_00c05da2 = cell(0x00c05da2);
constexpr auto *recording_session_00c711d0 = cell(0x00c711d0);
constexpr auto *recording_models_00e0b2a8 = cell(0x00e0b2a8);
constexpr auto *recording_model_head_00e4c528 = cell(0x00e4c528);
constexpr auto *recording_model_count_00e4c52c = cell(0x00e4c52c);
constexpr auto *recording_model_step_00e4c530 = cell(0x00e4c530);
constexpr auto *recording_model_rate_00e4c534 = cell(0x00e4c534);
constexpr auto *recording_auxiliary_00e4c538 = cell(0x00e4c538);
enum : std::uint32_t {
  recording_elapsed_offset = 0x00e55d78 - 0x00760000,
  recording_session_index_offset = 0x00e55d80 - 0x00760000,
};
constexpr auto *recording_elapsed_00e55d78 =
    server_zero_state_00760000 + recording_elapsed_offset;
constexpr auto *recording_tick_00e55d90 = cell(0x00e55d90);
constexpr auto *recording_result_countdown_00e55d94 = cell(0x00e55d94);
constexpr auto *recording_deadline_00e6eae4 = cell(0x00e6eae4);
constexpr auto *recording_handler_table_00e6eb28 = cell(0x00e6eb28);
constexpr auto *recording_handlers_00e6eb30 =
    recording_handler_table_00e6eb28 + 8;
constexpr auto *recording_configuration_00b8d991 = cell(0x00b8d991);
constexpr auto *recording_grid_00e55d98 = cell(0x00e55d98);
constexpr auto *recording_results_00e6e8dc = cell(0x00e6e8dc);
constexpr auto *effect_queue_00e7a558 = cell(0x00e7a558);
constexpr auto *effect_free_head_00e7a6f8 = cell(0x00e7a6f8);
constexpr auto *effect_free_cell_00e7c120 = cell(0x00e7c120);
constexpr auto *effect_active_00e7c12c = cell(0x00e7c12c);
constexpr auto *effect_write_00e7c130 = cell(0x00e7c130);
constexpr auto *effect_read_00e7c134 = cell(0x00e7c134);

using network::recording_byte;
using network::recording_half;
using network::recording_word;
} // namespace

// Server 005AA410: 005031B0 publishes low at 00E6EAE4 and high at 00E6EAE8.
std::uint64_t __cdecl recorded_deadline_005aa410() {
  const auto low = recording_word(recording_deadline_00e6eae4);
  const auto high = recording_word(recording_deadline_00e6eae4 + 4);
  return (static_cast<std::uint64_t>(high) << 32) | low;
}

// Server 005AA1B0: the producer 005AA190 masks before storing the dword.
std::uint32_t __cdecl recorded_tick_005aa1b0() {
  return recording_word(recording_tick_00e55d90);
}

// Server 005AA310: 005AA1C0 resets this dword, and 005AA200 sets it.
std::int32_t __cdecl recorded_session_index_005aa310() {
  return static_cast<std::int32_t>(recording_word(
      server_zero_state_00760000 + recording_session_index_offset));
}

// Server 005AA330: use the configuration returned by 0055A190, and keep
// the m32real/m64real load distinction on the two return paths.
__declspec(naked) double __cdecl recorded_session_duration_005aa330() {
  __asm {
        call background_configuration_0055a190
        mov ecx, dword ptr [server_zero_state_00760000 + recording_session_index_offset]
        test ecx, ecx
        jl no_duration
        cmp ecx, dword ptr [eax + 67h]
        jge no_duration
        fld dword ptr [eax + 8*ecx + 6fh]
        ret
    no_duration:
        fld qword ptr [game_expiration_threshold_006e94b0]
        ret
  }
}

// Server 005AA350: 005AA260 sets the qword; 005AA2A0 advances it.
__declspec(naked) double __cdecl recorded_result_cutoff_005aa350() {
  __asm {
        fld qword ptr [server_zero_state_00760000 + recording_elapsed_offset]
        ret
  }
}

// Server 005AA370: this dword is written by 005AA290, not by the row setter.
std::int32_t __cdecl recorded_lap_key_005aa370() {
  return static_cast<std::int32_t>(recording_word(cell(0x00e55d8c)));
}

namespace {

// Raw IEEE-754 words from Server's initialized data.
volatile std::uint32_t session_model_minimum_0074b9d4 = 0xbf800000u;
volatile std::uint32_t session_model_maximum_0074b9d8 = 0x3f800000u;
volatile std::uint32_t session_model_scale_0074b9f4 = 0x3f800000u;

// Server 00550150.
__declspec(noinline) void __cdecl reset_session_model_limits() {
  session_model_minimum_0074b9d4 = 0xbf800000u;
  session_model_maximum_0074b9d8 = 0x3f800000u;
  recording_word(cell(0x00bf543c)) = 0;
  recording_word(cell(0x00bf5f10)) = 0;
  recording_word(cell(0x00bf5f08)) = 0;
  recording_word(cell(0x00bf5e64)) = 0;
  model_frame_styles_0074b9e0[0] = 4;
  model_frame_styles_0074b9e0[1] = 1;
}

} // namespace

// Server 00550040. Preserve both copies and the intervening global writes.
__declspec(noinline) void __cdecl reset_session_model_state_00550040() {
  constexpr std::uint32_t defaults = 0x00bf53d0;
  for (unsigned index = 0; index != 9; ++index)
    recording_word(cell(defaults + 4 * index)) = index == 5 ? 0x3f800000u : 0u;
  reset_session_model_limits();
  for (unsigned index = 0; index != 9; ++index)
    recording_word(cell(0x00bf5e98 + 4 * index)) =
        recording_word(cell(defaults + 4 * index));
  constexpr std::uint32_t first_clears[]{
      0x00bf5f10, 0x00bf5e80, 0x00bf5e7c, 0x00bf5f30, 0x00bf5f3c,
      0x00bf5f98, 0x00bf5f9c, 0x00bf5438, 0x00bf5f84,
  };
  for (auto address : first_clears)
    recording_word(cell(address)) = 0;
  session_model_scale_0074b9f4 = 0;
  constexpr std::uint32_t second_clears[]{
      0x00bf53f8, 0x00bf5ef4, 0x00bf542c, 0x00bf53fc, 0x00bf5400,
      0x00bf5f20, 0x00bf540c, 0x00bf5410, 0x00bf5f68,
  };
  for (auto address : second_clears)
    recording_word(cell(address)) = 0;
  for (unsigned index = 0; index != 9; ++index)
    recording_word(cell(0x00bf5ec8 + 4 * index)) =
        recording_word(cell(defaults + 4 * index));
  recording_word(cell(0x00bf5414)) = 0;
  recording_word(cell(0x00bf5f6c)) = 0;
  recording_word(cell(0x00bf5f1c)) = 0x3f800000u;
  recording_word(cell(0x00bf5418)) = 0;
}

volatile float auxiliary_preparation_second_00747584 = 1.0f;
volatile float auxiliary_preparation_first_00747588 = 1.0f;

namespace {

#pragma pack(push, 1)
template <class T> struct AuxiliaryField {
  T value;
};
#pragma pack(pop)

template <class T>
volatile T &auxiliary_field(std::uint8_t *object, unsigned offset) {
  return reinterpret_cast<volatile AuxiliaryField<T> *>(object + offset)->value;
}

template <class Function>
Function auxiliary_slot(std::uint8_t *receiver, unsigned offset) {
  auto *table = auxiliary_field<void **>(receiver, 0);
  return reinterpret_cast<Function>(
      reinterpret_cast<void *volatile *>(table)[offset / 4]);
}

using Byte = std::uint8_t;
using Word = std::uint32_t;
using DamageQuery = Byte *(__thiscall *)(Byte *);
using DamagePublished = void(__thiscall *)(Byte *);

// Server 005219F0 with enable=1. The first mark precedes the second live
// lookup.
void *reenable_auxiliary_model(Byte *control) {
  auto *model = auxiliary_field<Byte *>(control, 0x89);
  if (!model)
    return nullptr;
  auto index = auxiliary_field<Word>(model, 0x5b2);
  set_model_aux_value_005f5a90(cell(0x00c078e4) + index * 812u);
  model = auxiliary_field<Byte *>(control, 0x89);
  index = auxiliary_field<Word>(model, 0x5b2);
  return set_model_aux_value_005f5a90(cell(0x00b31f5c) + index * 812u);
}

// Server 00520600. Sample the old value before updating the packed record.
void publish_auxiliary_damage_slot(Byte *switches, unsigned index, float value,
                                   Byte *damage) {
  if (value < 0.0f)
    value = 0.0f;
  else if (value > 2.0f)
    value = 2.0f;
  auto *owner = auxiliary_field<Byte *>(switches, 0);
  if (!auxiliary_field<Byte>(owner, 0x59b))
    damage = auxiliary_slot<DamageQuery>(owner, 8)(owner);
  if (!damage)
    return;
  owner = auxiliary_field<Byte *>(switches, 0);
  const float previous =
      auxiliary_field<Byte>(owner, 0x59b)
          ? 0.0f
          : sample_switch_00520420(switches, nullptr, index, nullptr);

  store_auxiliary_damage_channel(damage, index, value);
  owner = auxiliary_field<Byte *>(switches, 0);
  if (!auxiliary_field<Byte>(owner, 0x59b) &&
      sample_switch_00520420(switches, nullptr, index, damage) != previous) {
    owner = auxiliary_field<Byte *>(switches, 0);
    auxiliary_slot<DamagePublished>(owner, 0xc)(owner);
  }
}

// Server 0051FE00, including 00520C00 and the inactive damage reset 0054AFD0.
void stop_auxiliary_switches(Byte *switches) {
  auto *owner = auxiliary_field<Byte *>(switches, 0);
  auxiliary_field<Byte>(switches, 9) = 0;
  if (auxiliary_field<Byte>(owner, 0x59b)) {
    owner = auxiliary_field<Byte *>(switches, 0);
    if (auxiliary_field<Byte>(owner, 0x59b)) {
      auto *const damage = auxiliary_slot<DamageQuery>(owner, 8)(owner);
      for (unsigned i = 0; i != 27; ++i)
        publish_auxiliary_damage_slot(
            switches, i, auxiliary_field<float>(switches, 0xf + 4 * i), damage);
      owner = auxiliary_field<Byte *>(switches, 0);
      const auto live = auxiliary_slot<DamageQuery>(owner, 4)(owner);
      apply_damage_conditions_0052dd80(
          auxiliary_field<Byte *>(switches, 0), nullptr,
          reinterpret_cast<std::uintptr_t>(live), damage);
      owner = auxiliary_field<Byte *>(switches, 0);
      auxiliary_slot<DamagePublished>(owner, 0xc)(owner);
    }
  }
  if (!auxiliary_switches_active_00520a50(switches)) {
    owner = auxiliary_field<Byte *>(switches, 0);
    auto *const damage = auxiliary_slot<DamageQuery>(owner, 8)(owner);
    const auto flags = auxiliary_field<Word>(damage, 0xc);
    auxiliary_field<Word>(damage, 0x64) = 0;
    auxiliary_field<Word>(damage, 0xc) = flags & ~0x02000000u;
    owner = auxiliary_field<Byte *>(switches, 0);
    auxiliary_slot<DamagePublished>(owner, 0xc)(owner);
  }
}

volatile Word auxiliary_preparation_samples_007475b0[]{8, 9, 10};

float auxiliary_coefficient(Word address) {
  return static_cast<volatile nr::physics::CoefficientRecord &>(
             coefficient_records_00749ad8[(address - 0x00749ae8u) /
                                          sizeof(
                                              nr::physics::CoefficientRecord)])
      .value;
}

} // namespace
// Server .data words shared by 004F71C0 and 004F6FC0.
volatile Word auxiliary_setup_defaults_007475bc[]{
    0x3e800000u, 0x3e800000u, 0x3e800000u, 0x3e800000u, 0x3e800000u,
    0x3e800000u, 0x3e800000u, 0x3e800000u, 0x3e800000u, 0x3e800000u,
    0x3e800000u, 0x3e800000u, 0x3e800000u,
};

// Server 004F69A0. Keep the live x87 values separate from rounded FLOAT stores.
void __fastcall finalize_auxiliary_preparation_004f69a0(std::uint8_t *weights) {
  const auto field = [&](unsigned offset)->volatile float & {
    return auxiliary_field<float>(weights, offset);
  };
  auto first = auxiliary_preparation_first_00747588;
  long double second = auxiliary_preparation_second_00747584;
  if (auxiliary_field<void *>(weights, 0) ==
      static_cast<void *volatile &>(selected_model_0075fba8)) {
    first = 1.0f;
    second = 1.0L;
  }
  auto weighted = static_cast<long double>(field(0x50));
  weighted *= field(0x198);
  const long double blend = weighted + (1.0L - field(0x198)) * 1.5L;
  field(0x118) = static_cast<float>(blend);
  auto adjusted = second;
  if (first < second) {
    field(0x19c) = static_cast<float>(first / second);
  } else {
    field(0x19c) = 1.0f;
    const auto difference = first - second;
    adjusted = (difference + difference) + second;
  }
  const auto soften = [&](Word base, Word slope, long double value) {
    const long double scale = auxiliary_coefficient(base);
    return value < 1.0L
               ? scale * (1.0L - (value - 1.0L) * auxiliary_coefficient(slope))
               : scale;
  };
  const auto surface_scale = [&](long double value) {
    value = (1.0L + value) * field(0x128);
    return value * field(0x124);
  };
  const auto first_scale = soften(0x74a508, 0x74a3e8, second);
  const long double delta = static_cast<long double>(field(0xb0)) - 1.0L - 0.5L;
  const volatile float rounded_delta = static_cast<float>(delta);
  field(0x138) = static_cast<float>(surface_scale(delta * first_scale));
  const auto second_scale = soften(0x74a508, 0x74a3e8, adjusted);
  const auto mode = recording_word(cell(0x00bdad70));
  const auto scaled_surface = surface_scale(second_scale * rounded_delta);
  const auto adjusted_delta = adjusted - 1.0L;
  field(0x134) = static_cast<float>(
      (1.0L +
       adjusted_delta * (mode == 4 ? 0.25f : auxiliary_coefficient(0x74a3a0))) *
      scaled_surface);

  const auto spring_scale = soften(0x74a4d8, 0x74a418, first);
  const volatile float first_delta =
      static_cast<float>(static_cast<long double>(first) - 1.0L);
  const auto spring =
      1.0L -
      (static_cast<long double>(field(0x98)) - 1.0L - 0.5L) * spring_scale;
  field(0x12c) =
      static_cast<float>((1.0L - static_cast<long double>(first_delta) *
                                     auxiliary_coefficient(0x74a3b8)) *
                         spring);
  long double damper_scale = auxiliary_coefficient(0x74a4f0);
  if (first < 1.0f)
    damper_scale *= 1.0L - static_cast<long double>(first_delta) *
                               auxiliary_coefficient(0x74a400);
  const auto damper_response =
      1.0L +
      (static_cast<long double>(field(0xa4)) - 1.0L - 0.5L) * damper_scale;
  const auto damper =
      damper_response * (1.0L + static_cast<long double>(first_delta) *
                                    auxiliary_coefficient(0x74a3d0));
  field(0x130) = static_cast<float>(damper);
  if (recording_word(cell(0x00bdad70)) == 4)
    field(0x130) = static_cast<float>(
        (1.0L + static_cast<long double>(first_delta) * 0.2f) * damper);

  const auto front = 1.0L - (static_cast<long double>(field(0x44)) - 1.0L) *
                                auxiliary_coefficient(0x74a538);
  const auto mix =
      1.0L - (blend - 1.0L - 0.5L) * auxiliary_coefficient(0x74a5e0);
  const auto rear = 1.0L - (second - 1.0L) * auxiliary_coefficient(0x74a520);
  const auto product = (mix * front) * rear;
  const auto scale = product < 0.0L ? 0.0L : product;
  field(0x148) = static_cast<float>(auxiliary_coefficient(0x74a550) * scale);
  field(0x16c) = static_cast<float>(auxiliary_coefficient(0x74a568) * scale);
  field(0x170) = static_cast<float>(auxiliary_coefficient(0x74a580) * scale);
  field(0x174) = static_cast<float>(auxiliary_coefficient(0x74a598) * scale);
  field(0x140) = static_cast<float>(
      1.0L - (static_cast<long double>(field(0xd4)) - 1.0L - 0.7f) *
                 auxiliary_coefficient(0x74a5b0));
  field(0x144) =
      static_cast<float>(1.0L - (static_cast<long double>(field(0xc8)) - 1.0L) *
                                    auxiliary_coefficient(0x74a5c8));
}

// Server 004F71C0. Server's 006C4610 is byte-identical to core's copy.
__declspec(noinline) void __thiscall AuxiliarySetupWeights::initialize_004f71c0(
    void *, Word, const char *, const char *) {
  auto *const weights = reinterpret_cast<Byte *>(this);
  // The copies can change later inputs in the original argument homes.
  const auto *const incoming = reinterpret_cast<const volatile Word *>(
      static_cast<const Byte *>(__builtin_frame_address(0)) + 8);
  const auto field = [&](unsigned offset)->volatile Word & {
    return auxiliary_field<Word>(weights, offset);
  };
  constexpr Word one = 0x3f800000u;
  constexpr Word one_and_half = 0x3fc00000u;

  const auto model = incoming[0];
  const auto *const source_18 = reinterpret_cast<const char *>(incoming[3]);
  auxiliary_field<Word>(weights, 0) = model;
  auto *const text = reinterpret_cast<char *>(weights);
  core::copy_n_006c4b00(text + 0x18, source_18, 0x10);
  const auto *const source_04 = reinterpret_cast<const char *>(incoming[2]);
  core::copy_n_006c4b00(text + 0x04, source_04, 0x14);
  const auto value = incoming[1];
  field(0x28) = value;
  field(0x2c) = value;

  for (unsigned i = 0; i != 15; ++i) {
    const auto offset = 0x30 + 12 * i;
    field(offset) = one;
    field(offset + 4) = 0;
    field(offset + 8) = one;
  }
  field(0x48) = one_and_half;
  field(0x90) = one_and_half;
  field(0x9c) = one_and_half;

  for (unsigned i = 0;
       i != sizeof(auxiliary_setup_defaults_007475bc) / sizeof(Word); ++i)
    field(0xe4 + 4 * i) = auxiliary_setup_defaults_007475bc[i];
  auxiliary_preparation_second_00747584 = 1.0f;

  field(0x118) = one_and_half;
  field(0x124) = one;
  field(0x11c) = one;
  field(0x120) = one;
  for (unsigned offset = 0x128; offset != 0x148; offset += 4)
    field(offset) = one;
  field(0x148) = 0;
  field(0x14c) = one;
  field(0x150) = one;
  field(0x154) = one;
  for (unsigned offset = 0x158; offset != 0x19c; offset += 4)
    field(offset) = 0;
  field(0x19c) = one;
}

void __thiscall AuxiliarySetupWeights::apply_profile_004f7330(
    const core::ProfileCar *profile) {
  auto *const weights = reinterpret_cast<Byte *>(this);
  for (std::int32_t index = 0; index != 15; ++index) {
    auto *const entry = weights + 0x30 + 12 * index;
    const auto mean = profile->profile_car_ai_mean_004fe6f0(index);
    core::binding_copy_float(entry, mean);
    core::binding_store_float(entry + 8, mean);
    core::binding_store_float(
        entry + 4, profile->profile_car_ai_deviation_004fe740(index));
  }
  [[clang::noinline]] finalize_auxiliary_preparation_004f69a0(weights);
}

// Bind the naked Clang body directly to the Win32 member's __thiscall symbol.
void __thiscall set_weight_body_004f7530(
    AuxiliarySetupWeights *, std::uint32_t, std::uint32_t,
    std::uint32_t) __asm__("?set_weight_004f7530@AuxiliarySetupWeights@server@"
                           "nr2003@@QAEXIII@Z");

// The unchecked destination can alias the incoming stack words. Keep the
// physical reads in order: x87 base, raw base again, then raw alternate.
__declspec(naked) void __thiscall
set_weight_body_004f7530(AuxiliarySetupWeights *, std::uint32_t, std::uint32_t,
                         std::uint32_t) {
  __asm {
        mov eax, dword ptr [esp + 4]
        fld dword ptr [esp + 8]
        lea edx, [eax + 2 * eax + 0ch]
        lea eax, [eax + 2 * eax]
        fstp dword ptr [ecx + 4 * edx]
        mov edx, dword ptr [esp + 8]
        lea eax, [ecx + 4 * eax]
        mov dword ptr [eax + 38h], edx
        mov edx, dword ptr [esp + 0ch]
        mov dword ptr [eax + 34h], edx
        call finalize_auxiliary_preparation_004f69a0
        ret 0ch
  }
}

namespace {

// Server 004F7160 / 004F6920. The initial draw is consumed even if overridden.
void sample_auxiliary_preparation(Byte *weights) {
  for (unsigned sample = 3; sample != 0; --sample) {
    auto *entry = weights + 0x30 +
                  12 * auxiliary_preparation_samples_007475b0[sample - 1];
    const auto initial = core::server_random_normal_005f51f0(0);
    long double value = auxiliary_coefficient(0x74a820) > 0.0f ? 0.0L : initial;
    while (value < -4.0L || value > 4.0L)
      value = core::server_random_normal_005f51f0(0);
    value *= auxiliary_field<float>(entry, 4);
    value += auxiliary_field<float>(entry, 0);
    auxiliary_field<float>(entry, 8) = static_cast<float>(value);
  }
  finalize_auxiliary_preparation_004f69a0(weights);
}

void publish_auxiliary_finish(Byte *control, Byte phase) {
  auto *const receiver =
      reinterpret_cast<Byte *>(startup_slot_00bdfeb8); // 00538650.
  const auto ready = auxiliary_field<Byte>(control, 0xc9);
  auxiliary_slot<void(__thiscall *)(Byte *, Byte, Byte)>(receiver, 0x2c)(
      receiver, ready, phase);
  // 00540390 immediately returns; 00538630 still reads the published pointer.
  background_recorder_00538630();
}

// Server 00521E30, including the in-car 0053AD80 time mark.
void finish_auxiliary_mode(Byte *control) {
  const auto blocked = auxiliary_field<Byte>(control, 0x87);
  auxiliary_field<Word>(control, 0x93) = 2;
  auxiliary_field<Byte>(control, 0x86) = 1;
  auxiliary_field<Byte>(control, 0xc9) =
      !blocked && auxiliary_field<float>(control, 0xa7) < 15.0f &&
      auxiliary_field<Byte>(control, 0xd2) &&
      auxiliary_field<Byte>(control, 0xd3);
  const auto enabled = auxiliary_field<Byte>(control, 0x10d);
  auxiliary_field<Byte>(control, 0xfc) = 1;
  auxiliary_field<Byte>(control, 0xfd) = 1;
  if (enabled && auxiliary_field<Byte>(control, 0x111)) {
    const auto first_alternate = auxiliary_field<Byte>(control, 0xfe);
    auxiliary_field<Byte>(control, 0xd2) = 1; // 00522FC0(value=1, force=1).
    auxiliary_field<Byte>(control, first_alternate ? 0xd4 : 0xd5) = 1;
    const auto second_alternate = auxiliary_field<Byte>(control, 0xfe);
    auxiliary_field<Byte>(control, 0xd3) = 1; // 00523030(value=1, force=1).
    auxiliary_field<Byte>(control, second_alternate ? 0xd5 : 0xd4) = 1;
  }
  auto *const switches = control + 0x114;
  stop_auxiliary_switches(switches);
  if (auxiliary_field<float>(control, 0x109) >= 0.1f)
    auxiliary_field<Byte>(control, 0xc9) = 0;
  if (auxiliary_field<Byte>(control, 0x8d)) {
    publish_auxiliary_finish(control, 0);
  } else {
    auto *const model = auxiliary_field<Byte *>(control, 0x89);
    const auto index = auxiliary_field<Word>(model, 0x5b2);
    // Server 00521F0C..00521F31 rounds the clock before fetching the receiver.
    std::uint64_t time_bits;
    core::binding_store_double(&time_bits, race_clock_00509530());
    auto *const target =
        reinterpret_cast<ServerResults *>(model_interface_005385c0());
    target->receive_time_0053ad80(index, time_bits);
    if (auxiliary_field<Byte>(control, 0x10d) &&
        auxiliary_field<Byte>(control, 0x111))
      sample_auxiliary_preparation(auxiliary_field<Byte *>(control, 0x89) +
                                   0x16be);
  }
  if (!(auxiliary_field<float>(control, 0x109) < 0.1f)) {
    const auto bits = auxiliary_field<Word>(control, 0x109);
    auxiliary_field<Byte>(control, 0x10e) = 1;
    auxiliary_field<Word>(control, 0xb9) = bits;
  } else {
    auxiliary_field<Byte>(control, 0x10e) = 0;
    if (!auxiliary_switches_active_00520a50(switches)) {
      auxiliary_field<Byte>(control, 0x8e) = 0;
      reenable_auxiliary_model(control);
      if (auxiliary_field<Byte>(control, 0x8d))
        publish_auxiliary_finish(control, 1);
    }
  }
  auto *model = auxiliary_field<Byte *>(control, 0x89);
  for (unsigned offset = 0x100; offset != 0x104; ++offset)
    auxiliary_field<Byte>(control, offset) = 0;
  auxiliary_field<Word>(model, 0x554) =
      auxiliary_field<Word>(model, 0x554) | 2u; // 0051A2E0.
  model = auxiliary_field<Byte *>(control, 0x89);
  auxiliary_field<Word>(model, 0x554) =
      auxiliary_field<Word>(model, 0x554) | 0x20u; // 0051A310.
  auxiliary_field<Word>(model, 0x55c) = 0x3e800000u;
}

} // namespace

// Server 005219B0. Wrapper 00524450 calls this operation on 00BD01A0.
void *__thiscall stop_garage_auxiliary_005219b0(std::uint8_t *control) {
  if (auxiliary_field<Word>(control, 0x93) == 1)
    finish_auxiliary_mode(control);
  if (auxiliary_field<Word>(control, 0x8f) != 0)
    reset_stage_auxiliary_mode_00521af0(control);
  auxiliary_field<Byte>(control, 0x8e) = 0;
  return reenable_auxiliary_model(control);
}

// Server 0053FE30..0053FE69.
void __fastcall reset_record_controller_input_0053fe30(std::uint8_t *outer,
                                                       void *) {
  auxiliary_field<Byte>(outer, 0x451) = 0;
  auxiliary_field<Byte>(outer, 0x452) = 0;
  auxiliary_field<Byte>(outer, 0x454) = 0xff;
  recording_word(outer + 0x461) = 0xc3fa0000u;
  recording_word(outer + 0x465) = 0xc3fa0000u;
  auxiliary_field<Byte>(outer, 0x453) = 0xff;
  recording_word(outer + 0x455) = 0xc3fa0000u;
  recording_word(outer + 0x459) = 0xc3fa0000u;
}

// Server 0053FFC0..00540000. Read the live context again after the first store.
void __fastcall reset_record_controller_modes_0053ffc0(std::uint8_t *outer,
                                                       void *) {
  auto *const context_slot = cell(0x00c07204);
  auto *context = auxiliary_field<void *>(context_slot, 0);
  auxiliary_field<Byte>(outer, 0x48b) = context_mode_005c2830(context) == 1;
  context = auxiliary_field<void *>(context_slot, 0);
  auxiliary_field<Byte>(outer, 0x48c) = context_mode_005c2830(context) == 1;
  recording_word(outer + 0x487) = 0;
}

// Server 005400E0. The signed lane count is the DWORD at +4 (00535C80).
__declspec(noinline) void __fastcall
receive_record_controller_slots_005400e0(std::uint8_t *outer, void *,
                                         std::uint32_t count, const void *) {
  auto remaining = static_cast<std::int32_t>(count);
  if (remaining <= 0)
    return;
  auto *entry = static_cast<const volatile std::uint8_t *const volatile *>(
      _AddressOfReturnAddress())[2];
  auto *const slots = static_cast<volatile std::uint8_t *>(outer) + 0x93d;
  for (; remaining != 0; --remaining, entry += 2) {
    if (entry[0] >= 0x30)
      continue;
    const auto lane = entry[1];
    const auto limit = static_cast<std::int32_t>(
        recording_word(track_range_directory_00bdae08 + 4));
    slots[entry[0]] = lane < limit ? lane : 0xff;
  }
}

__declspec(noinline) std::uint32_t __fastcall
record_controller_phase_00540b50(std::uint8_t *recorder) {
  return recording_word(recorder + 0x438);
}

__declspec(noinline) std::uint32_t __fastcall
record_controller_has_position_00540b70(std::uint8_t *recorder) {
  return recording_word(recorder + 0x42c) != 0xc3fa0000u;
}

// Server 00540B90: write the sentinels before loading the virtual target.
void __fastcall phase_four_provider_00540b90(void *recorder) {
  auto *const bytes = static_cast<std::uint8_t *>(recorder);
  recording_word(bytes + 0x42c) = 0xc3fa0000u;
  recording_word(bytes + 0x430) = 0xc3fa0000u;
  auto *const table = *reinterpret_cast<void **volatile *>(recorder);
  const auto target = reinterpret_cast<void *volatile *>(table)[0x44 / 4];
  reinterpret_cast<void(__thiscall *)(void *)>(target)(recorder);
}

__declspec(noinline) std::uint8_t *__fastcall
record_controller_position_00540c00(std::uint8_t *recorder) {
  return recorder + 0x42c;
}

__declspec(noinline) void __fastcall
record_controller_mark_setup_refresh_00540c20(std::uint8_t *recorder) {
  recording_byte(reinterpret_cast<std::uintptr_t>(recorder) + 0x43e) = 1;
}

// Server 0055A240: return the live controller stage.
__declspec(noinline) std::int32_t __cdecl record_controller_stage_0055a240() {
  return *reinterpret_cast<const volatile std::int32_t *>(
      record_controller_stage_cell_00c05850);
}

// Server 00550520..00550550.
__declspec(noinline) void __cdecl stop_recording_session_models_00550520() {
  suspend_recording_force_feedback_0054fb80(1);
  reset_session_model_state_00550040();
  stop_garage_auxiliary_005219b0(cell(0x00bd01a0));
  if (in_background_005f8380())
    phase_four_provider_00540b90(background_recorder_00538630());
  recording_flag(0x00bf5fa4) = 0;
}

__declspec(noinline) bool __cdecl controller_event_playback_005051b0() {
  return recording_word(recording_mode_00b70634) == 2;
}

__declspec(noinline) std::int32_t __cdecl
controller_event_alignment_005ad140(std::uint32_t address) {
  return static_cast<std::int32_t>((0u - address) & 3u);
}

// Server 00501800..0050182D.
__declspec(noinline) std::int32_t __cdecl controller_event_space_00501800() {
  const auto cursor = recording_word(recording_cursor_00b8d606);
  const auto scratch = reinterpret_cast<std::uintptr_t>(cell(0x00b70640));
  const auto limit =
      reinterpret_cast<std::uintptr_t>(recording_scratch_done_00b70e40);
  if (cursor >= scratch && cursor < limit)
    return static_cast<std::int32_t>(limit - cursor);
  const auto capacity = recording_word(recording_capacity_00b6fe24);
  return static_cast<std::int32_t>(capacity - cursor +
                                   recording_word(recording_begin_00b6fe20));
}

// Server 005019F0..00501A21.
__declspec(noinline) std::uint32_t __cdecl
previous_controller_record_005019f0(std::uint32_t current) {
  if (current == 0)
    return 0;
  const auto length = recording_half(current + 2u);
  if (length == 0)
    return 0;
  const auto previous = current - length;
  const auto begin = recording_word(recording_begin_00b6fe20);
  if (previous >= begin)
    return previous;
  return previous + (recording_word(recording_end_00b6fe28) - begin);
}

// Server 00501A30..00501A6D.
__declspec(noinline) std::uint32_t __cdecl last_controller_record_00501a30() {
  if (recording_word(recording_mode_00b70634) != 0)
    return recording_word(recording_header_00b8d5fe);
  const auto cursor = recording_word(recording_cursor_00b8d606);
  if (cursor == recording_word(recording_begin_00b6fe20))
    return 0;
  const auto header = recording_word(recording_header_00b8d5fe);
  if (header != 0 &&
      static_cast<std::int32_t>(recording_word(recording_stage_00b8d5fa)) >= 2)
    return previous_controller_record_005019f0(header);
  return header;
}

// Server 005019B0..005019E8.
__declspec(noinline) std::uint32_t __cdecl
next_controller_record_005019b0(std::uint32_t current) {
  if (current == 0 || current == last_controller_record_00501a30())
    return 0;
  const auto end = recording_word(recording_end_00b6fe28);
  auto next = current + recording_half(current);
  if (next >= end)
    next += recording_word(recording_begin_00b6fe20) - end;
  return next == recording_word(recording_cursor_00b8d606) ? 0 : next;
}

// Server 00501830..005018DA. Re-read the length after allocation can notify
// observers.
__declspec(noinline) void __cdecl wrap_controller_events_00501830() {
  const auto stage = recording_word(recording_stage_00b8d5fa);
  if (stage == 0)
    return;
  const auto previous_cursor = recording_word(recording_cursor_00b8d606);
  recording_word(recording_stage_00b8d5fa) = 4;
  allocate_controller_event_00501690(controller_event_space_00501800());
  recording_word(recording_cursor_00b8d606) =
      recording_word(recording_begin_00b6fe20);
  if (stage == 1 || stage == 2) {
    recording_word(recording_end_00b6fe28) = previous_cursor;
  } else if (stage == 3) {
    auto source = recording_word(recording_event_header_00b8d602);
    recording_word(recording_end_00b6fe28) = source;
    const auto length_address = source + 2u;
    const auto destination = reinterpret_cast<std::uintptr_t>(
        allocate_controller_event_00501690(recording_half(length_address)));
    const auto length = recording_half(length_address);
    auto output = destination;
    for (auto words = length >> 2; words != 0; --words) {
      recording_word(reinterpret_cast<void *>(output)) =
          recording_word(reinterpret_cast<void *>(source));
      output += 4u;
      source += 4u;
    }
    for (auto bytes = length & 3u; bytes != 0; --bytes)
      recording_byte(output++) = recording_byte(source++);
    recording_word(recording_stage_00b8d5fa) = stage;
    recording_word(recording_event_header_00b8d602) = destination;
    recording_word(recording_wrapped_00b8d629) = 1;
    return;
  }
  recording_word(recording_stage_00b8d5fa) = stage;
  recording_word(recording_wrapped_00b8d629) = 1;
}

// Server 00501690..005017F1.
__declspec(noinline) void *__cdecl
allocate_controller_event_00501690(std::int32_t size) {
  if (recording_word(recording_stage_00b8d5fa) == 0 || size <= 0)
    return nullptr;
  if (controller_event_space_00501800() < size) {
    if (controller_event_playback_005051b0())
      return nullptr;
    wrap_controller_events_00501830();
  }
  const auto start = recording_word(recording_cursor_00b8d606);
  const auto increment = static_cast<std::uint16_t>(size);
  const auto end = start + increment;
  const auto stage = recording_word(recording_stage_00b8d5fa);
  if (stage == 3)
    recording_half(recording_word(recording_event_header_00b8d602) + 2u) +=
        increment;
  if (stage == 2 || stage == 3)
    recording_half(recording_word(recording_header_00b8d5fe)) += increment;

  auto oldest = recording_word(recording_oldest_00b6fe2c);
  while (start <= oldest && oldest < end) {
    if (static_cast<std::int32_t>(
            recording_word(recording_playback_active_00b8d60a)) > 0 &&
        recording_word(recording_playback_cursor_00b8d60e) == oldest) {
      advance_controller_playback_00502f90(1);
      const auto rate = static_cast<std::uint32_t>(task_get_rate_005f7760());
      recording_word(recording_countdown_00b8d616) = rate * 2u;
      oldest = recording_word(recording_oldest_00b6fe2c);
    }
    const auto marker = recording_word(recording_marker_cursor_00b8d625);
    if (marker == oldest) {
      recording_byte(reinterpret_cast<std::uintptr_t>(
          recording_marker_skipped_00b8d624)) = 1;
      recording_word(recording_marker_cursor_00b8d625) =
          next_controller_record_005019b0(marker);
      oldest = recording_word(recording_oldest_00b6fe2c);
    }
    const auto observer = recording_word(recording_observer_00b8d98d);
    if (observer != 0 &&
        recording_word(reinterpret_cast<void *>(observer + 8u)) == oldest) {
      const auto table = recording_word(reinterpret_cast<void *>(observer));
      const auto target = recording_word(reinterpret_cast<void *>(table + 8u));
      reinterpret_cast<void(__thiscall *)(void *)>(target)(
          reinterpret_cast<void *>(observer));
      oldest = recording_word(recording_oldest_00b6fe2c);
    }
    const auto next = next_controller_record_005019b0(oldest);
    const auto count = recording_word(recording_record_count_00b8d5f6);
    recording_word(recording_oldest_00b6fe2c) = next;
    const auto remaining =
        recording_word(recording_playback_remaining_00b8d612);
    recording_word(recording_record_count_00b8d5f6) = count - 1u;
    if (static_cast<std::int32_t>(remaining) > 0)
      recording_word(recording_playback_remaining_00b8d612) = remaining - 1u;
    const auto current_observer = recording_word(recording_observer_00b8d98d);
    if (current_observer != 0)
      --recording_word(reinterpret_cast<void *>(current_observer + 0xcu));
    recording_half(recording_word(recording_oldest_00b6fe2c) + 2u) = 0;
    oldest = recording_word(recording_oldest_00b6fe2c);
  }
  const auto previous_end = recording_word(recording_end_00b6fe28);
  recording_word(recording_cursor_00b8d606) = end;
  if (end > previous_end && !controller_event_playback_005051b0())
    recording_word(recording_end_00b6fe28) =
        recording_word(recording_cursor_00b8d606);
  return reinterpret_cast<void *>(start);
}

// 00501380 can open an event in the live buffer or the playback scratch area.
void __cdecl begin_controller_event_00501380(std::uint16_t type) {
  if (recording_word(recording_stage_00b8d5fa) != 0 &&
      !controller_event_playback_005051b0()) {
    const auto header =
        reinterpret_cast<std::uintptr_t>(allocate_controller_event_00501690(4));
    recording_word(recording_event_header_00b8d602) = header;
    if (header) {
      recording_half(header) = type;
      recording_half(recording_word(recording_event_header_00b8d602) + 2) = 4;
      recording_word(recording_stage_00b8d5fa) = 3;
    }
    return;
  }
  if (!controller_event_playback_005051b0())
    return;

  recording_word(recording_saved_header_00b70638) =
      recording_word(recording_header_00b8d5fe);
  recording_word(recording_saved_cursor_00b7063c) =
      recording_word(recording_cursor_00b8d606);
  *static_cast<volatile std::uint8_t *>(recording_scratch_done_00b70e40) = 0;
  const auto scratch = reinterpret_cast<std::uintptr_t>(cell(0x00b70640));
  const auto header = scratch + controller_event_alignment_005ad140(scratch);
  recording_word(recording_header_00b8d5fe) = header;
  const auto playback = recording_word(recording_playback_cursor_00b8d60e);
  const auto old_flags = recording_half(header + 4);
  recording_half(header + 4) =
      (old_flags & 0xfc00u) | (recording_half(playback + 4) & 0x03ffu);
  recording_half(header + 6) = 0x0c;
  recording_byte(header + 5) &= 3;
  recording_half(header) = 8;
  recording_half(header + 2) = 0;
  recording_word(recording_stage_00b8d5fa) = 2;
  recording_word(recording_cursor_00b8d606) = header + 8;

  const auto event =
      reinterpret_cast<std::uintptr_t>(allocate_controller_event_00501690(4));
  recording_word(recording_event_header_00b8d602) = event;
  if (event) {
    recording_half(event) = type;
    recording_half(recording_word(recording_event_header_00b8d602) + 2) = 4;
    recording_word(recording_stage_00b8d5fa) = 3;
    return;
  }
  recording_word(recording_header_00b8d5fe) =
      recording_word(recording_saved_header_00b70638);
  recording_word(recording_cursor_00b8d606) =
      recording_word(recording_saved_cursor_00b7063c);
  recording_word(recording_saved_header_00b70638) = 0;
  recording_word(recording_saved_cursor_00b7063c) = 0;
  recording_word(recording_stage_00b8d5fa) = 0;
}

// 00501530 does not reserve storage while the writer is stopped.
void *__cdecl reserve_controller_event_00501530(std::int32_t size) {
  if (!recording_word(recording_stage_00b8d5fa))
    return nullptr;
  return allocate_controller_event_00501690(size);
}

// Server 005014F0..00501528.
void __cdecl append_controller_event_005014f0(std::int32_t size,
                                              const void *data) {
  if (!recording_word(recording_stage_00b8d5fa) || size <= 0)
    return;
  if (auto *destination = allocate_controller_event_00501690(size))
    network::copy_recording_bytes(destination, data,
                                  static_cast<std::uint32_t>(size));
}

// Server 00501550..005015E2.
__declspec(noinline) void __cdecl commit_controller_event_00501550() {
  if (recording_word(recording_stage_00b8d5fa) == 0)
    return;
  const auto padding = controller_event_alignment_005ad140(
      recording_word(recording_cursor_00b8d606));
  recording_word(recording_stage_00b8d5fa) = 2;
  // Reserving padding can call an observer before the playback mode check.
  if (padding > 0) {
    const auto address = reinterpret_cast<std::uintptr_t>(
        allocate_controller_event_00501690(padding));
    if (address != 0) {
      for (std::int32_t i = 0; i < padding; ++i)
        recording_byte(address + i) = 0;
    }
  }
  recording_word(recording_event_header_00b8d602) = 0;
  if (!controller_event_playback_005051b0())
    return;
  const auto header = recording_word(recording_saved_header_00b70638);
  const auto cursor = recording_word(recording_saved_cursor_00b7063c);
  *static_cast<volatile std::uint8_t *>(recording_scratch_done_00b70e40) = 1;
  recording_word(recording_header_00b8d5fe) = header;
  recording_word(recording_cursor_00b8d606) = cursor;
  recording_word(recording_saved_header_00b70638) = 0;
  recording_word(recording_saved_cursor_00b7063c) = 0;
  recording_word(recording_stage_00b8d5fa) = 0;
}

// Server 00501610..0050163D.
__declspec(noinline) void __cdecl finish_controller_record_00501610() {
  const auto stage = recording_word(recording_stage_00b8d5fa);
  if (stage == 0)
    return;
  if (stage == 3)
    commit_controller_event_00501550();
  // Read the count after the allocator has had a chance to evict records.
  const auto count = recording_word(recording_record_count_00b8d5f6);
  recording_word(recording_stage_00b8d5fa) = 1;
  recording_word(recording_record_count_00b8d5f6) = count + 1u;
  [[clang::musttail]] return begin_recorded_records_005aaed0();
}

// Server 005015F0..00501607.
__declspec(noinline) void __cdecl finish_transition_record_005015f0() {
  if (recording_word(recording_stage_00b8d5fa) == 0)
    return;
  const auto header = recording_word(recording_header_00b8d5fe);
  recording_byte(header + 6u) |= 0x02;
  [[clang::musttail]] return finish_controller_record_00501610();
}

// Server 00501640..00501687. Active stages use the existing writer and queue.
__declspec(noinline) void __cdecl stop_recording_00501640() {
  if (*static_cast<volatile std::uint8_t *>(default_model_ready_00b8e1cc) == 0)
    return;
  auto stage = recording_word(recording_stage_00b8d5fa);
  if (stage == 0)
    return;
  if (stage == 3) {
    commit_controller_event_00501550();
    // Commit can restore playback state or leave a stage set by an observer.
    stage = recording_word(recording_stage_00b8d5fa);
  }
  if (stage == 2)
    finish_controller_record_00501610();
  // Begin callbacks can replace the header before shutdown marks it.
  const auto header = recording_word(recording_header_00b8d5fe);
  if (header != 0)
    recording_byte(header + 6u) |= 1;
  recording_word(recording_stage_00b8d5fa) = 0;
  [[clang::musttail]] return end_recorded_records_005aaf00();
}

namespace {
template <class... Args>
using RecordingCallback = void(__cdecl *)(std::uint32_t, Args...);

template <class... Args>
RecordingCallback<Args...> recorded_callback(std::uint32_t index,
                                             unsigned column) {
  const auto address =
      recording_word(recording_handlers_00e6eb30 + index * 36u + column);
  return reinterpret_cast<RecordingCallback<Args...>>(address);
}

template <unsigned Column, class... Args>
void dispatch_recorded_callbacks(Args... args) {
  for (std::uint32_t index = 0; index != 256; ++index) {
    if (auto *const callback = recorded_callback<Args...>(index, Column))
      callback(index, args...);
  }
}

template <unsigned Offset> void dispatch_recording_start() {
  for (std::uint32_t kind = 0; kind != 256; ++kind) {
    const auto target =
        recording_word(recording_handler_table_00e6eb28 + kind * 36u + Offset);
    if (target)
      reinterpret_cast<RecordingCallback<>>(target)(kind);
  }
}

void update_recording_transition(std::uint32_t record) {
  const bool linked = (recording_byte(record + 6u) & 4u) == 0;
  const auto state = recording_word(recording_transition_00b8d62d + 4);
  set_recording_transition_00568820(recording_transition_00b8d62d, nullptr,
                                    state, linked, 0.1f);
}

// 005031B0 updates the split 64-bit clock before applying the interval.
void update_recording_deadline_005031b0() {
  const auto low_clock = recording_word(task_playback_clock_00c05da2);
  const auto high_clock = recording_word(task_playback_clock_00c05da2 + 4);
  recording_word(recording_deadline_00e6eae4) = low_clock;
  const auto reciprocal = recording_flag(0x00b8d61e);
  recording_word(recording_deadline_00e6eae4 + 4) = high_clock;
  if (!reciprocal)
    return;
  const auto interval = static_cast<std::uint64_t>(task_interval_005f76e0());
  const auto speed = recording_word(recording_speed_00b8d61a);
  const auto magnitude =
      static_cast<std::int32_t>(speed) < 0 ? 0u - speed : speed;
  const auto factor = static_cast<std::int32_t>(magnitude - 1u);
  const auto step = interval * static_cast<std::uint64_t>(factor);
  const auto low =
      static_cast<std::uint64_t>(recording_word(recording_deadline_00e6eae4)) +
      static_cast<std::uint32_t>(step);
  const auto high = recording_word(recording_deadline_00e6eae4 + 4) +
                    static_cast<std::uint32_t>(step >> 32);
  recording_word(recording_deadline_00e6eae4) = static_cast<std::uint32_t>(low);
  recording_word(recording_deadline_00e6eae4 + 4) =
      high + static_cast<std::uint32_t>(low >> 32);
}
} // namespace

// Server 00501280..00501298 calls the first callback column at 005AAE70.
void __cdecl enable_recording_00501280() {
  if (!recording_word(recording_cursor_00b8d606))
    return;
  recording_word(recording_stage_00b8d5fa) = 1;
  dispatch_recording_start<0>();
}

// Server 005012A0..00501356 calls the second callback column at 005AAEA0.
void __cdecl begin_controller_record_005012a0() {
  if (!recording_word(recording_stage_00b8d5fa))
    return;
  auto &header = recording_word(recording_header_00b8d5fe);
  const auto previous = header;
  header =
      reinterpret_cast<std::uintptr_t>(allocate_controller_event_00501690(8));
  const auto stamp =
      static_cast<std::uint32_t>(background_count_005f77c0()) & 0x3ffu;
  auto &packed_stamp = recording_half(header + 4);
  packed_stamp = static_cast<std::uint16_t>((packed_stamp & 0xfc00u) | stamp);
  recording_half(header + 6) = 0;
  recording_byte(header + 5) &= 3;
  recording_half(header) = 8;
  auto &previous_size = recording_half(header + 2);
  previous_size = previous ? recording_half(previous) : 0;
  auto &oldest = recording_word(recording_oldest_00b6fe2c);
  const auto had_oldest = oldest;
  recording_word(recording_event_header_00b8d602) = 0;
  recording_word(recording_stage_00b8d5fa) = 2;
  if (!had_oldest)
    oldest = header;
  dispatch_recording_start<4>();
}

// Server 005AAED0..005AAEF3.
__declspec(noinline) void __cdecl begin_recorded_records_005aaed0() {
  dispatch_recorded_callbacks<0>();
}

// Server 005AAF00..005AAF23. End callbacks occupy the second word of each slot.
__declspec(noinline) void __cdecl end_recorded_records_005aaf00() {
  dispatch_recorded_callbacks<4>();
}

// 00502F90..005031A4. Read the original argument slot after callbacks.
__declspec(noinline) bool __cdecl
advance_controller_playback_00502f90(std::int32_t initial_direction) {
  auto *const direction = reinterpret_cast<const volatile std::int32_t *>(
      static_cast<const std::uint8_t *>(__builtin_frame_address(0)) + 8);
  auto current = recording_word(recording_playback_cursor_00b8d60e);
  auto selected = initial_direction;
  for (;;) {
    if (selected > 0) {
      const auto next = next_controller_record_005019b0(current);
      if (!next)
        return false;
      const auto old = recording_word(recording_playback_cursor_00b8d60e);
      if (recording_byte(old + 6u) & 1u) {
        reset_recorded_state_00501bf0(1);
        update_recording_transition(
            recording_word(recording_playback_cursor_00b8d60e));
      }
      ++recording_word(recording_playback_remaining_00b8d612);
      current = next;
    } else if (selected < 0) {
      const auto previous = previous_controller_record_005019f0(current);
      if (!previous)
        return false;
      if (recording_byte(previous + 6u) & 1u) {
        reset_recorded_state_00501bf0(1);
        update_recording_transition(previous);
      }
      --recording_word(recording_playback_remaining_00b8d612);
      current = previous;
    } else {
      break;
    }
    recording_word(recording_playback_cursor_00b8d60e) = current;
    if (!(recording_byte(current + 6u) & 2u))
      break;
    selected = *direction;
  }
  if (!current)
    return false;

  float time;
  if (!recording_word(recording_speed_00b8d61a)) {
    const auto rounded =
        static_cast<float>(static_cast<long double>(*direction));
    const auto rate = static_cast<long double>(task_get_rate_005f7760());
    time = static_cast<float>(static_cast<long double>(rounded) / rate);
  } else {
    const auto reciprocal =
        *static_cast<volatile std::uint8_t *>(recording_reciprocal_00b8d61e);
    const auto speed = static_cast<long double>(
        static_cast<std::int32_t>(recording_word(recording_speed_00b8d61a)));
    time = static_cast<float>(reciprocal ? 1.0L / speed : speed);
  }
  const auto time_bits = __builtin_bit_cast(std::uint32_t, time);
  dispatch_recorded_callbacks<12>(time_bits); // 005AAF60.
  current = recording_word(recording_playback_cursor_00b8d60e);
  const auto tick = recording_half(current + 4u) & 0x3ffu;
  auto remaining = static_cast<std::uint32_t>(recording_half(current)) - 8u;
  auto event = current + 8u;
  recording_word(recording_tick_00e55d90) = tick; // 005AA190 and 005CE6C0.
  const bool had_events = static_cast<std::int32_t>(remaining) > 0;
  while (static_cast<std::int32_t>(remaining) > 0) {
    if (event == recording_word(recording_end_00b6fe28))
      event = recording_word(recording_begin_00b6fe20);
    const auto kind = recording_half(event);
    if (recorded_callback<std::uint32_t, void *, std::uint32_t>(kind, 16)) {
      const auto length =
          static_cast<std::uint32_t>(recording_half(event + 2u)) - 4u;
      const auto live_kind = recording_half(event);
      const auto handler =
          recorded_callback<std::uint32_t, void *, std::uint32_t>(live_kind,
                                                                  16);
      handler(live_kind, length, reinterpret_cast<void *>(event + 4u),
              time_bits);
    }
    const auto padding =
        controller_event_alignment_005ad140(event + recording_half(event + 2u));
    const auto consumed =
        static_cast<std::uint32_t>(recording_half(event + 2u)) + padding;
    const auto advanced =
        static_cast<std::uint32_t>(recording_half(event + 2u)) + padding;
    remaining -= consumed;
    event += advanced;
  }
  if (had_events)
    selected = *direction;
  dispatch_recorded_callbacks<20>(time_bits); // 005AAF90.
  update_recorded_models_00503210(selected);
  update_recording_deadline_005031b0();
  return true;
}

namespace {
constexpr std::uint32_t model_stride = 0x15b8;
constexpr std::uint32_t auxiliary_stride = 0x32c;
constexpr unsigned model_slots = 48;

volatile std::uint32_t &model_word(std::uint32_t address,
                                   std::uint32_t offset) {
  return recording_word(reinterpret_cast<void *>(address + offset));
}

// 005AA130/005AA160: enumerate the fixed table, skipping inactive models.
bool next_active_replay_model_005aa160(void *cursor) {
  auto &slot = recording_word(cursor);
  const auto begin =
      reinterpret_cast<std::uintptr_t>(recording_models_00e0b2a8);
  const auto end = begin + model_stride * model_slots;
  auto model = slot;
  do {
    model = model ? model + model_stride : begin;
    slot = model;
    if (model >= end) {
      slot = 0;
      return false;
    }
  } while (!recording_byte(model + 0x59a));
  return true;
}

// 005AA2A0 keeps the extended subtraction live for the zero clamp.
void adjust_replay_time_005aa2a0(std::int32_t direction) {
  if (!direction)
    return;
  const auto rate = static_cast<long double>(task_get_rate_005f7760());
  const auto step = 1.0L / rate;
  auto &elapsed =
      *reinterpret_cast<volatile double *>(recording_elapsed_00e55d78);
  const auto time = static_cast<long double>(elapsed);
  const auto next = direction < 0 ? time - step : time + step;
  elapsed = static_cast<double>(next);
  if (direction < 0 && next < 0.0L)
    elapsed = 0.0;
}

// 00503260/0050327F capture the table before the recorded time.
void publish_replay_time(std::uint32_t offset) {
  const auto initial = recording_word(recording_session_00c711d0);
  const auto table = model_word(initial, 0);
  const auto time =
      *reinterpret_cast<const volatile double *>(recording_elapsed_00e55d78);
  const auto receiver = recording_word(recording_session_00c711d0);
  using Publish = void(__thiscall *)(void *, double);
  reinterpret_cast<Publish>(model_word(table, offset))(
      reinterpret_cast<void *>(receiver), time);
}

std::uint32_t replay_model_link(std::uint32_t link) {
  return link ? link - 4u : 0;
}

float replay_model_distance(std::uint32_t model) {
  const auto state = model_word(model, 0x5ae);
  return *reinterpret_cast<const volatile float *>(state + 0x3c);
}

// The inline release paths dispatch through virtual slot zero on count zero.
__forceinline void release_replay_ref(std::uint32_t object) {
  if (!object)
    return;
  if (--model_word(object, 4) == 0) {
    const auto table = model_word(object, 0);
    using Delete = void(__thiscall *)(void *, std::uint32_t);
    reinterpret_cast<Delete>(model_word(table, 0))(
        reinterpret_cast<void *>(object), 1);
  }
}

// 005ADEB0 is the native empty exit callback for static pool storage.
void __cdecl finish_server_effect_pool_005adeb0() {}

// 005AE1E0 does not consume a queued entry if the pool is exhausted.
void spawn_replay_effect_005ae1e0() {
  const auto tail = recording_word(effect_write_00e7c130);
  if (tail == recording_word(effect_read_00e7c134))
    return;
  auto &pool = model_word(recording_word(effect_free_cell_00e7c120), 0);
  const auto entry = pool;
  if (!entry)
    return;
  pool = model_word(entry, 0);
  model_word(entry, 0) = 0;
  auto &read = recording_word(effect_read_00e7c134);
  model_word(entry, 0x5c) = recording_word(effect_queue_00e7a558 + 12u * read);
  model_word(entry, 0x60) =
      recording_word(effect_queue_00e7a558 + 12u * read + 4);
  const bool replay =
      *static_cast<volatile std::uint8_t *>(default_model_ready_00b8e1cc) &&
      recording_word(recording_begin_00b6fe20) &&
      recording_word(recording_playback_active_00b8d60a);
  const auto source = recording_word(effect_queue_00e7a558 + 12u * read + 8);
  void *owner;
  const auto *const returned =
      construct_replay_voice_004ecbe0(&owner, nullptr, source, entry + 4,
                                      !replay, 0, 0x3f800000, 6, 1, 0, 0, 1);
  auto &target = model_word(entry, 0);
  const auto old = target;
  if (old != recording_word(returned)) {
    release_replay_ref(old);
    const auto current = recording_word(returned);
    target = current;
    if (current)
      ++model_word(current, 4);
  }
  release_replay_ref(recording_word(&owner));
  auto &active = recording_word(effect_active_00e7c12c);
  model_word(entry, 0x64) = active;
  const auto index = read;
  active = entry;
  if (index == 31)
    read = 0;
  else
    ++read;
}

// 0050335A..0050346A: publish the minimum, then move nodes left in the ring.
void order_replay_models() {
  auto &head = recording_word(recording_model_head_00e4c528);
  const auto first = head;
  auto minimum = first;
  auto least = static_cast<long double>(replay_model_distance(first));
  auto current = replay_model_link(model_word(first, 4));
  do {
    const auto distance =
        static_cast<long double>(replay_model_distance(current));
    if (least > distance) {
      least = distance;
      minimum = current;
    }
    current = replay_model_link(model_word(current, 4));
  } while (current != first);
  head = minimum;

  current = replay_model_link(
      model_word(replay_model_link(model_word(minimum, 4)), 4));
  while (current != head) {
    const auto model = current;
    const auto following = replay_model_link(model_word(model, 4));
    for (;;) {
      const auto previous = replay_model_link(model_word(model, 8));
      const auto prior_distance =
          static_cast<long double>(replay_model_distance(previous));
      if (!(prior_distance > replay_model_distance(model)))
        break;
      const auto next = replay_model_link(model_word(model, 4));
      const auto before = replay_model_link(model_word(previous, 8));
      model_word(next, 8) = previous + 4u;
      model_word(model, 4) = previous + 4u;
      model_word(model, 8) = before ? before + 4u : 0;
      model_word(previous, 4) = next + 4u;
      model_word(previous, 8) = model + 4u;
      model_word(before, 4) = model + 4u;
    }
    current = following;
  }
}

// 005AAF30 and 005AAFC0 walk the live 36-byte records in index order.
void run_replay_reset_callbacks(unsigned column) {
  using Callback = void(__cdecl *)(std::uint32_t);
  for (unsigned index = 0; index != 256; ++index) {
    const auto target =
        recording_word(recording_handlers_00e6eb30 + 36u * index + column);
    if (target)
      reinterpret_cast<Callback>(target)(index);
  }
}

// 005AA1C0 calls the same grid and result routines as Main with Server storage.
void reset_server_replay_lists_005aa1c0() {
  recording_word(cell(0x00e55d80)) = 0xffffffffu;
  recording_word(recording_result_countdown_00e55d94) = 0xffffffffu;
  recording_word(cell(0x00e55d84)) = 0;
  recording_word(cell(0x00e55d88)) = 0;
  recording_word(cell(0x00e55d8c)) = 0;
  recording_word(recording_elapsed_00e55d78) = 0;
  recording_word(recording_elapsed_00e55d78 + 4) = 0;
  reinterpret_cast<network::RecordedGridView *>(recording_grid_00e55d98)
      ->clear_00543410();
  network::reset_recorded_results_00593fc0(recording_results_00e6e8dc);
}

// The release thunks keep the incoming EAX value when the temporary is null.
std::uint32_t drop_transition_temporary(const void *temporary,
                                        std::uint32_t raw) {
  const auto object = recording_word(temporary);
  if (!object)
    return raw;
  const auto count = --model_word(object, 4);
  if (count)
    return count;
  using Delete = std::uint32_t(__thiscall *)(void *, std::uint32_t);
  const auto method = model_word(model_word(object, 0), 0);
  return reinterpret_cast<Delete>(method)(reinterpret_cast<void *>(object), 1);
}

std::uint32_t copy_transition_reference(volatile std::uint32_t &slot,
                                        const void *source, std::uint32_t raw) {
  const auto old = slot;
  if (old == recording_word(source))
    return raw;
  release_replay_ref(old);
  const auto next = recording_word(source);
  slot = next;
  if (next)
    ++model_word(next, 4);
  return next;
}

void clear_transition_reference(volatile std::uint32_t &slot, void *temporary) {
  recording_word(temporary) = 0;
  const auto raw = copy_transition_reference(
      slot, temporary, reinterpret_cast<std::uintptr_t>(temporary));
  drop_transition_temporary(temporary, raw);
}

} // namespace

// 00568770 reuses its incoming stack slot as the temporary owner.
__declspec(noinline) std::uint32_t __stdcall
reset_replay_snapshot_00568770(std::uintptr_t address) {
  auto *const temporary = &address;
  auto *const snapshot = reinterpret_cast<std::uint8_t *>(address);
  if (recording_word(snapshot + 4))
    clear_transition_reference(recording_word(snapshot + 4), temporary);
  recording_word(snapshot) = 0;
  recording_word(snapshot + 8) = 0;
  recording_byte(reinterpret_cast<std::uintptr_t>(snapshot + 0x15e)) = 0;
  recording_word(temporary) = 0;
  const auto raw =
      copy_transition_reference(recording_word(snapshot + 0x18e), temporary,
                                reinterpret_cast<std::uintptr_t>(temporary));
  const auto result = drop_transition_temporary(temporary, raw);
  recording_word(snapshot + 0x186) = 0;
  recording_word(snapshot + 0x18a) = 0;
  return result;
}

namespace {

void copy_transition_words(std::uint8_t *destination,
                           const std::uint8_t *source, unsigned words) {
  for (unsigned i = 0; i != words; ++i)
    recording_word(destination + 4 * i) = recording_word(source + 4 * i);
}

float transition_float(std::uint32_t bits) {
  float value;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

void store_transition_float(void *storage, float value) {
  std::uint32_t bits;
  std::memcpy(&bits, &value, sizeof(bits));
  recording_word(storage) = bits;
}

} // namespace

// Server 00568740 clears the flag before disposing both snapshots.
void __fastcall release_session_transition_00568740(void *object) {
  *static_cast<volatile std::uint8_t *>(cell(0x00c5b2e9)) = 0;
  const auto address = reinterpret_cast<std::uintptr_t>(object);
  reset_replay_snapshot_00568770(address + 4);
  reset_replay_snapshot_00568770(address + 0x196);
}

// 00568930 keeps its argument slots live across releases and rate callbacks.
__declspec(noinline) std::uint32_t __thiscall RecordingTransition::set_00568930(
    std::uint32_t state_arg, std::uint32_t kind_arg, float duration_arg,
    std::uint32_t link_arg) {
  auto *const record = reinterpret_cast<std::uint8_t *>(this);
  const volatile float &duration = duration_arg;
  auto &kind_slot = recording_word(&kind_arg);
  constexpr auto one = 0x3f800000u;
  auto *const snapshot = record + 0x196;
  const auto snapshot_address = reinterpret_cast<std::uintptr_t>(snapshot);
  reset_replay_snapshot_00568770(snapshot_address);
  recording_word(snapshot) = recording_word(record + 4);
  copy_transition_reference(recording_word(snapshot + 4), record + 8, 0);
  recording_word(snapshot + 8) = recording_word(record + 0xc);
  copy_transition_words(snapshot + 0xc, record + 0x10, 42);
  recording_byte(reinterpret_cast<std::uintptr_t>(record + 0x24a)) =
      recording_byte(reinterpret_cast<std::uintptr_t>(record + 0xb8));
  copy_transition_words(record + 0x24b, record + 0xb9, 42);
  for (unsigned i = 0; i != 4; ++i) {
    recording_byte(reinterpret_cast<std::uintptr_t>(record + 0x2f3 + i)) =
        recording_byte(reinterpret_cast<std::uintptr_t>(record + 0x161 + i));
  }
  copy_transition_words(record + 0x2f7, record + 0x165, 9);
  recording_byte(reinterpret_cast<std::uintptr_t>(record + 0x31b)) =
      recording_byte(reinterpret_cast<std::uintptr_t>(record + 0x189));
  copy_transition_words(record + 0x31c, record + 0x18a, 2);
  copy_transition_reference(recording_word(record + 0x324), record + 0x192, 0);

  const auto state = recording_word(&state_arg);
  recording_word(record + 4) = state;
  clear_transition_reference(recording_word(record + 8), &state_arg);
  recording_word(record + 0xc) = recording_word(&link_arg);
  if (kind_slot == 1 ||
      recording_word(snapshot) != recording_word(record + 4)) {
    recording_byte(reinterpret_cast<std::uintptr_t>(record + 0x162)) = 0;
    clear_transition_reference(recording_word(record + 0x192), &state_arg);
  }

  switch (state) {
  case 1: {
    const auto previous = recording_word(snapshot);
    if (previous == 2 || previous == 3) {
      const auto bits = recording_word(record + 0x344);
      recording_word(record + 0x348) = 0;
      const auto scalar = static_cast<long double>(transition_float(bits));
      const auto complement = 1.0L - scalar;
      const volatile float squared =
          static_cast<float>(1.0L - complement * complement);
      store_transition_float(record + 0x344,
                             static_cast<float>(__builtin_sqrtl(squared)));
    } else {
      recording_word(record + 0x348) = 0;
      recording_word(record + 0x344) = 0;
    }
    break;
  }
  case 2:
  case 3:
    if (const auto previous = recording_word(snapshot); previous == 1) {
      recording_word(record + 0x348) = one;
      const auto scalar = static_cast<long double>(
          transition_float(recording_word(record + 0x344)));
      const volatile float squared = static_cast<float>(scalar * scalar);
      store_transition_float(
          record + 0x344,
          static_cast<float>(1.0L - __builtin_sqrtl(1.0L - squared)));
    } else {
      recording_word(record + 0x348) = one;
      recording_word(record + 0x344) = 0;
    }
    recording_word(record + 0x350) = state == 2 ? one : 0xbf800000u;
    break;
  case 16:
    if (recording_word(snapshot) == 16)
      copy_transition_words(record + 0x171, record + 0x303, 6);
    break;
  case 19:
  case 20:
  case 21:
    for (unsigned offset = 0x165; offset != 0x171; offset += 4)
      recording_word(record + offset) = 0xffffffffu;
    break;
  }

  const auto kind = kind_slot;
  if (kind == 1) {
    reset_replay_snapshot_00568770(snapshot_address);
    recording_word(record + 0x338) = one;
    recording_word(record + 0x33c) = 0;
    const auto rate = task_get_rate_005f7760();
    kind_slot = static_cast<std::uint32_t>(rate);
    const auto ticks = static_cast<long double>(rate) * duration;
    const auto elapsed =
        static_cast<std::uint32_t>(core::binding_truncate_integer(ticks));
    recording_word(record + 0x340) = elapsed;
    return elapsed;
  }
  if (kind)
    return kind - 1;
  const auto rate = task_get_rate_005f7760();
  kind_slot = static_cast<std::uint32_t>(rate);
  if (1.0L / rate < duration) {
    recording_word(record + 0x334) = 0;
    recording_word(record + 0x338) = 0;
    const auto current = task_get_rate_005f7760();
    kind_slot = static_cast<std::uint32_t>(current);
    recording_word(record + 0x340) = 0;
    const auto ticks = static_cast<long double>(current) * duration;
    store_transition_float(record + 0x33c, static_cast<float>(1.0L / ticks));
    return static_cast<std::uint32_t>(current);
  }
  const auto raw = reset_replay_snapshot_00568770(snapshot_address);
  recording_word(record + 0x338) = one;
  recording_word(record + 0x33c) = 0;
  recording_word(record + 0x340) = 0;
  return raw;
}

// 00568820 takes the fourth argument from the current link.
std::uint32_t __fastcall
set_recording_transition_00568820(void *receiver, void *, std::uint32_t state,
                                  std::uint32_t kind, float duration) {
  auto *const record = static_cast<std::uint8_t *>(receiver);
  return static_cast<RecordingTransition *>(receiver)->set_00568930(
      state, kind, duration, recording_word(record + 0xc));
}

namespace {

void notify_recording_observer_00504a40() {
  if (const auto observer = recording_word(recording_observer_00b8d98d)) {
    using Notify = void(__thiscall *)(void *);
    reinterpret_cast<Notify>(model_word(model_word(observer, 0), 8))(
        reinterpret_cast<void *>(observer));
  }
}

// 00504A00 rechecks the same observer after its state callback.
void service_replay_observer_00504a00(std::uintptr_t observer) {
  using Callback = void(__thiscall *)(void *);
  const auto state = model_word(observer, 4);
  auto *const receiver = reinterpret_cast<void *>(observer);
  if (state == 1 || state == 2) {
    const auto table = model_word(observer, 0);
    reinterpret_cast<Callback>(model_word(table, (state - 1u) * 4u))(receiver);
  }
  if (model_word(observer, 4) && !model_word(observer, 8)) {
    const auto table = model_word(observer, 0);
    reinterpret_cast<Callback>(model_word(table, 8))(receiver);
  }
}

constexpr auto *replay_effect_rows = cell(0x00b84172);
constexpr auto *replay_effect_end = cell(0x00b84372);
constexpr auto *replay_default_speed = cell(0x00b8d9a2);
constexpr auto replay_default_reciprocal = 0x00b8d9a6u;
constexpr auto replay_reciprocal = 0x00b8d61eu;

} // namespace

// 00507B60 scans the 32 effect rows for a live event at row + 4.
__declspec(noinline) std::uint8_t __cdecl
next_replay_effect_00507b60(std::uint32_t *cursor) {
  auto row = recording_word(cursor);
  const auto end = reinterpret_cast<std::uintptr_t>(replay_effect_end);
  if (row == 0) {
    recording_word(cursor) =
        reinterpret_cast<std::uintptr_t>(replay_effect_rows);
  } else {
    row += 0x10;
    recording_word(cursor) = row;
    if (row >= end) {
      recording_word(cursor) = 0;
      return 0;
    }
  }
  do {
    row = recording_word(cursor);
    if (model_word(row, 4) != 0)
      return 1;
    row += 0x10;
    recording_word(cursor) = row;
  } while (row < end);
  recording_word(cursor) = 0;
  return 0;
}

namespace {

// 005076A0 stops at the first active effect of the requested kind.
bool find_replay_effect_005076a0(std::uint32_t *cursor, std::uint16_t kind) {
  while (next_replay_effect_00507b60(cursor)) {
    if (recording_half(model_word(recording_word(cursor), 4)) == kind)
      return true;
  }
  return false;
}

#pragma pack(push, 1)
struct ReplayFloatCell {
  volatile float value;
};
#pragma pack(pop)
static_assert(sizeof(ReplayFloatCell) == 4 && alignof(ReplayFloatCell) == 1);

__forceinline volatile float &replay_float(std::uintptr_t address) {
  return reinterpret_cast<ReplayFloatCell *>(address)->value;
}

__forceinline core::X87Order compare_effect_time(const volatile float &value) {
  return core::binding_compare_float(core::binding_load_float(value),
                                     recording_zero_006e9454);
}

__forceinline bool replay_effect_forward(core::X87Order direction) {
  return direction == core::X87Order::greater ||
         direction == core::X87Order::equal;
}

std::uintptr_t replay_effect_voice(std::uint8_t *row) {
  const auto holder = recording_word(row + 0xc);
  return holder ? model_word(holder, 8) : 0;
}

// 004ECBB0 converts the signed sample position returned by slot 2.
long double replay_voice_time_004ecbb0(std::uintptr_t voice) {
  using SamplePosition = std::int32_t(__thiscall *)(void *);
  const auto method = model_word(model_word(voice, 0), 8);
  const auto samples =
      reinterpret_cast<SamplePosition>(method)(reinterpret_cast<void *>(voice));
  return static_cast<long double>(samples) * 0x1.7c6f8cp-15f; // 006F29F0
}

// 005075A0 receives the row as the voice's user argument. Completion does not
// retire it.
void __cdecl release_replay_effect_voice_005075a0(void *row) {
  void *empty = nullptr;
  copy_transition_reference(
      recording_word(static_cast<std::uint8_t *>(row) + 0xc), &empty, 0);
  release_replay_voice_holder_004ecc70(&empty);
}

// 00507650 clears the record and event before releasing the voice.
void retire_replay_effect_00507650(std::uint8_t *row) {
  recording_word(row) = 0;
  recording_word(row + 4) = 0;
  void *empty = nullptr;
  copy_transition_reference(recording_word(row + 0xc), &empty, 0);
  release_replay_voice_holder_004ecc70(&empty);
}

void retire_replay_effect_kind(std::uint16_t kind) {
  std::uint32_t cursor = 0;
  while (find_replay_effect_005076a0(&cursor, kind))
    retire_replay_effect_00507650(
        reinterpret_cast<std::uint8_t *>(recording_word(&cursor)));
}

} // namespace

// 00508110 walks the 005081C0 event list by exact header identity.
__declspec(noinline) std::uint8_t __cdecl
find_replay_effect_resource_00508110(std::uint32_t *cursor, std::uint32_t) {
  const auto *const event_home =
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 12;
  recording_word(cursor) = 0;
  recording_word(cursor) = recording_word(cell(0x00b71662));
  if (!recording_word(cursor))
    return 0;
  const auto event = recording_word(event_home);
  std::uint32_t next;
  do {
    const auto node = recording_word(cursor);
    if (model_word(node, 4) == event)
      return 1;
    next = model_word(node, 0x10);
    recording_word(cursor) = next;
  } while (next);
  return 0;
}

namespace {

// 00507410 uses the all-slot 00507B30 scan, not the live-slot 00507B60 scan.
__declspec(noinline) std::uint32_t __cdecl
schedule_replay_effect_00507410(std::uint32_t, std::uint32_t, std::uint32_t) {
  auto *const homes = reinterpret_cast<std::uint32_t *>(
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8);
  const auto event = recording_word(homes + 1);
  std::uint8_t *free = nullptr;
  for (auto *row = replay_effect_rows; row != replay_effect_end; row += 0x10) {
    const auto current = recording_word(row + 4);
    if (!current) {
      if (!free)
        free = row;
    } else if (current == event) {
      return 1;
    }
  }
  if (!free)
    return 0;
  const auto record = recording_word(homes);
  const auto elapsed = recording_word(homes + 2);
  recording_word(free) = record;
  recording_word(free + 4) = event;
  recording_word(free + 8) = elapsed;
  if (recording_half(event) != 0x14 || recording_flag(0x00b8d623))
    return 1;

  recording_word(homes + 1) = 0;
  if (!find_replay_effect_resource_00508110(homes + 1, event))
    return 1;
  const auto node = recording_word(homes + 1);

  auto **const holder = reinterpret_cast<void **>(homes);
  auto **const created = construct_replay_voice_004ecbe0(
      holder, nullptr, model_word(node, 8), 0, 3, 0, 0x3f800000, 0, 0,
      reinterpret_cast<std::uintptr_t>(release_replay_effect_voice_005075a0),
      reinterpret_cast<std::uintptr_t>(free), 0);
  copy_transition_reference(recording_word(free + 0xc), created, 0);
  release_replay_voice_holder_004ecc70(holder);
  if (const auto voice = recording_word(free + 0xc))
    model_word(voice, 0x38) = recording_word(cell(0x00c00574));

  const auto resource = model_word(recording_word(homes + 1), 8);
  core::binding_store_float(homes, replay_voice_time_004ecbb0(resource));
  const auto &start_time =
      replay_float(reinterpret_cast<std::uintptr_t>(homes + 2));
  const auto &duration = replay_float(reinterpret_cast<std::uintptr_t>(homes));
  if (compare_effect_time(start_time) == core::X87Order::greater &&
      compare_effect_time(duration) == core::X87Order::greater) {
    const auto ratio = core::binding_divide_float(
        core::binding_load_float(start_time), duration);
    const auto voice = recording_word(free + 0xc);
    core::binding_store_float(homes + 2, ratio);
    const auto target = voice ? model_word(voice, 8) : 0;
    const auto argument = recording_word(homes + 2);
    using Seek = void(__thiscall *)(void *, std::uint32_t);
    const auto method = model_word(model_word(target, 0), 0x18);
    reinterpret_cast<Seek>(method)(reinterpret_cast<void *>(target), argument);
  }
  return 1;
}

__forceinline bool schedule_current_replay_effect(const void *payload) {
  return schedule_replay_effect_00507410(
             recording_word(recording_playback_cursor_00b8d60e),
             reinterpret_cast<std::uintptr_t>(payload) - 4, 0) != 0;
}

void resume_replay_effect_00502036(std::uint8_t *row) {
  if (!replay_effect_voice(row))
    return;
  network::effect_queue_detail::rotate_voice(
      reinterpret_cast<std::uintptr_t>(row + 0xc));
  const volatile float time =
      static_cast<float>(replay_voice_time_004ecbb0(replay_effect_voice(row)));
  const auto elapsed = replay_float(reinterpret_cast<std::uintptr_t>(row + 8));
  if (!(elapsed > 0.0f && time > 0.0f))
    return;
  const volatile float ratio =
      static_cast<float>(static_cast<long double>(elapsed) / time);
  const auto voice = replay_effect_voice(row);
  using SetPosition = void(__thiscall *)(void *, float);
  const auto method = model_word(model_word(voice, 0), 0x18);
  reinterpret_cast<SetPosition>(method)(reinterpret_cast<void *>(voice), ratio);
}

// 004ECD20 marks a newly paused voice without changing its reference count.
void pause_replay_effect_004ecd20(std::uint8_t *row) {
  if (const auto holder = recording_word(row + 0xc)) {
    const auto previous = recording_byte(holder + 0x155);
    recording_byte(holder + 0x155) = 1;
    recording_byte(holder + 0x156) = previous == 0;
  }
}

// 005073A0 clears every effect row, including inactive rows with a retained
// voice.
void clear_replay_effects_005073a0() {
  for (auto *row = replay_effect_rows; row != replay_effect_end; row += 0x10) {
    recording_word(row) = 0;
    recording_word(row + 4) = 0;
    recording_word(row + 8) = 0;
    std::uint32_t temporary;
    clear_transition_reference(recording_word(row + 0xc), &temporary);
  }
}

} // namespace

// 00507280 uses a separate linked list for the voice that supplies type 0x14's
// duration.
__declspec(noinline) long double __cdecl
replay_effect_duration_00507280(std::uint32_t kind, const void *data) {
  const auto payload = reinterpret_cast<std::uintptr_t>(data);
  switch (static_cast<std::uint16_t>(kind)) {
  case 0x13:
  case 0x15:
    return core::binding_load_float(replay_float(payload + 4));
  case 0x14: {
    auto *const cursor = reinterpret_cast<std::uint32_t *>(
        static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8);
    recording_word(cursor) = 0;
    if (find_replay_effect_resource_00508110(cursor, payload - 4)) {
      if (const auto voice = model_word(recording_word(cursor), 8))
        return replay_voice_time_004ecbb0(voice);
    }
    break;
  }
  case 0x19:
    if (recording_byte(payload + 4) & 0xfe)
      break;
    [[fallthrough]];
  case 0x16:
  case 0x1c:
    return core::binding_load_float(replay_float(payload));
  }
  return core::binding_load_float(recording_zero_006e9454);
}

namespace {

// 00507990 rounds the interpolated value before checking the limits.
void interpolate_replay_effect_00507990(std::uint8_t *row) {
  const auto event = recording_word(row + 4);
  const auto kind = recording_half(event);
  if (kind != 0x16 && kind != 0x1c)
    return;
  const auto duration = static_cast<long double>(replay_float(event + 4));
  auto *const output =
      recording_configuration_00b8d991 + (kind == 0x16 ? 1 : 5);
  if (kind == 0x16) {
    if (duration <= 0.0L) {
      recording_word(output) = 0x3f800000;
      return;
    }
    const auto fraction =
        replay_float(reinterpret_cast<std::uintptr_t>(row + 8)) / duration;
    replay_float(reinterpret_cast<std::uintptr_t>(output)) = static_cast<float>(
        recording_byte(event + 8) & 1 ? 1.0L - fraction : fraction);
  } else if (!(duration <= 0.0L)) {
    const auto start = static_cast<long double>(replay_float(event + 0xc));
    const auto end = static_cast<long double>(replay_float(event + 8));
    const auto fraction =
        replay_float(reinterpret_cast<std::uintptr_t>(row + 8)) / duration;
    replay_float(reinterpret_cast<std::uintptr_t>(output)) =
        static_cast<float>(fraction * (end - start) + start);
  } else {
    recording_word(output) = model_word(event, 8);
  }
  const auto value = replay_float(reinterpret_cast<std::uintptr_t>(output));
  if (value < 0.0f)
    recording_word(output) = 0;
  else if (value > 1.0f)
    recording_word(output) = 0x3f800000;
}

void finish_replay_effect(std::uint8_t *row, float step) {
  const auto event = recording_word(row + 4);
  switch (recording_half(event)) {
  case 0x16:
    recording_word(recording_configuration_00b8d991 + 1) =
        (step > 0.0f) != ((recording_byte(event + 8) & 1) != 0) ? 0x3f800000u
                                                                : 0u;
    break;
  case 0x1c:
    recording_word(recording_configuration_00b8d991 + 5) =
        model_word(event, step > 0.0f ? 8 : 0xc);
    break;
  case 0x14: {
    std::uint32_t temporary;
    clear_transition_reference(recording_word(row + 0xc), &temporary);
    break;
  }
  }
}

// 005077A0 advances the active effects before moving the recording cursor.
void update_replay_effects_005077a0(float step, bool seeking) {
  std::uint32_t cursor = 0;
  while (next_replay_effect_00507b60(&cursor)) {
    auto *const row = reinterpret_cast<std::uint8_t *>(recording_word(&cursor));
    const auto event = recording_word(row + 4);
    const auto pause =
        recording_half(event) == 0x19 && !(recording_byte(event + 8) & 0xfe);
    auto &elapsed = replay_float(reinterpret_cast<std::uintptr_t>(row + 8));
    elapsed = static_cast<float>(static_cast<long double>(step) + elapsed);
    if (!(pause && seeking) && !(elapsed < 0.0f)) {
      const auto header = recording_word(row + 4);
      const auto duration = replay_effect_duration_00507280(
          recording_half(header), reinterpret_cast<const void *>(header + 4));
      if (core::binding_compare_float(duration, elapsed) !=
          core::X87Order::less) {
        interpolate_replay_effect_00507990(row);
        continue;
      }
    }
    if (pause && !seeking) {
      if (!recording_word(recording_speed_00b8d61a) &&
          !recording_flag(replay_reciprocal) &&
          recording_word(recording_playback_active_00b8d60a) == 1) {
        change_recording_playback_00501fb0(0.0f, 1, 1);
        recording_word(replay_default_speed) = 1;
        recording_flag(replay_default_reciprocal) = 0;
      }
    } else {
      finish_replay_effect(row, step);
    }
    recording_word(row) = 0;
    recording_word(row + 4) = 0;
  }
}

void update_seek_effects(std::int32_t direction) {
  const auto interval = replay_float(
      reinterpret_cast<std::uintptr_t>(recording_interval_00b70630));
  const volatile float step =
      static_cast<float>(static_cast<long double>(direction) * interval);
  update_replay_effects_005077a0(step, true);
}

void set_seek_direction(std::int32_t direction) {
  recording_word(recording_playback_active_00b8d60a) = 1;
  recording_word(recording_speed_00b8d61a) =
      static_cast<std::uint32_t>(direction);
  recording_flag(replay_reciprocal) = 0;
  recording_word(recording_countdown_00b8d616) = 0xffffffffu;
}

// 00501D70 seeks to a marker, then replays the retained interval in the
// opposite direction.
void seek_playback_marker_00501d70(std::int32_t ticks, std::uint32_t record,
                                   std::uint32_t index,
                                   std::uint8_t ignore_markers) {
  recording_flag(0x00b8d991) = 0;
  recording_flag(0x00b8d623) = 1;
  clear_replay_effects_005073a0();
  const auto count = recording_word(recording_record_count_00b8d5f6);
  const auto target = static_cast<std::uint32_t>(ticks) + index;
  const auto direction =
      static_cast<std::int32_t>(target) > static_cast<std::int32_t>(count) &&
              static_cast<std::int32_t>(target - count) <
                  static_cast<std::int32_t>(index)
          ? -1
          : 1;
  recording_word(recording_playback_active_00b8d60a) = 1;
  recording_word(recording_speed_00b8d61a) =
      static_cast<std::uint32_t>(direction);
  recording_flag(replay_reciprocal) = 0;
  recording_word(recording_playback_cursor_00b8d60e) = record;
  recording_word(recording_playback_remaining_00b8d612) = index;
  recording_word(recording_countdown_00b8d616) = 0xffffffffu;
  if (record && !advance_controller_playback_00502f90(0))
    recording_word(recording_speed_00b8d61a) = 0;

  std::int32_t replay_ticks = 0;
  auto remaining = ticks;
  for (auto cursor = recording_word(recording_playback_cursor_00b8d60e);
       recording_word(recording_speed_00b8d61a) && remaining > 0 && cursor;
       cursor = recording_word(recording_playback_cursor_00b8d60e),
            --remaining) {
    update_seek_effects(direction);
    if (!advance_controller_playback_00502f90(direction)) {
      recording_word(recording_speed_00b8d61a) = 0;
      break;
    }
    if (!ignore_markers && (recording_byte(cursor + 6) & 1)) {
      replay_ticks = 0;
      remaining = ticks;
    } else {
      ++replay_ticks;
    }
  }

  clear_replay_effects_005073a0();
  const auto cursor = recording_word(recording_playback_cursor_00b8d60e);
  set_seek_direction(-direction);
  if (cursor) {
    update_seek_effects(-direction);
    if (!advance_controller_playback_00502f90(0))
      recording_word(recording_speed_00b8d61a) = 0;
  }
  while (replay_ticks-- > 0 && recording_word(recording_speed_00b8d61a) &&
         recording_word(recording_playback_cursor_00b8d60e)) {
    update_seek_effects(-direction);
    if (!advance_controller_playback_00502f90(-direction)) {
      recording_word(recording_speed_00b8d61a) = 0;
      break;
    }
  }
  clear_replay_effects_005073a0();
  recording_flag(0x00b8d623) = 0;
  set_seek_direction(1);
  if (recording_word(recording_playback_cursor_00b8d60e) &&
      !advance_controller_playback_00502f90(0))
    recording_word(recording_speed_00b8d61a) = 0;
}

// 00501D20 counts from both ends until one walk runs out.
std::uint32_t replay_record_index_00501d20(std::uint32_t record) {
  if (!record)
    return 0;
  auto next = record;
  std::uint32_t steps = 0;
  do {
    if (!next)
      return recording_word(recording_record_count_00b8d5f6) - steps;
    ++steps;
    record = previous_controller_record_005019f0(record);
    next = next_controller_record_005019b0(next);
  } while (record);
  return steps - 1u;
}

} // namespace

void __cdecl recording_callback_00508320(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  schedule_current_replay_effect(payload);
}

void __cdecl recording_callback_00508340(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  schedule_current_replay_effect(payload);
}

void __cdecl recording_callback_00508360(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  schedule_current_replay_effect(payload);
}

void __cdecl recording_callback_00508380(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t step) {
  retire_replay_effect_kind(0x16);
  if (!schedule_current_replay_effect(payload))
    return;
  const auto flags_address = reinterpret_cast<std::uintptr_t>(payload) + 4;
  auto &scale = recording_word(recording_configuration_00b8d991 + 1);
  if (compare_recording_step(step) == core::X87Order::greater) {
    scale = (recording_byte(flags_address) & 1) ? 0x3f800000u : 0u;
  } else if (compare_recording_step(step) == core::X87Order::less &&
             recording_flag(0x00b70e56)) {
    const auto flags = recording_byte(flags_address);
    scale = 0;
    if (!(flags & 2))
      scale = 0x3f800000u;
  }
}

void __cdecl recording_callback_00508440(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t step) {
  schedule_current_replay_effect(payload);
  const bool forward = replay_effect_forward(compare_recording_step(step));
  if (!forward && !recording_flag(0x00b70e56))
    return;
  const auto state =
      recording_byte(reinterpret_cast<std::uintptr_t>(payload) + !forward);
  set_recording_transition_00568820(replay_model_transition_00502f80(), nullptr,
                                    state, 0, 0.0f);
}

void __cdecl recording_callback_005084b0(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t step) {
  schedule_current_replay_effect(payload);
  const bool forward = replay_effect_forward(compare_recording_step(step));
  if (!forward && !recording_flag(0x00b70e56))
    return;
  const auto index = static_cast<std::int8_t>(
      recording_byte(reinterpret_cast<std::uintptr_t>(payload) + !forward));
  const auto model =
      index == -1
          ? 0
          : recording_model_at_005a9e70(static_cast<std::uint32_t>(index));
  auto *const transition = replay_model_transition_00502f80();
  const auto state =
      model_word(reinterpret_cast<std::uintptr_t>(transition), 4);
  static_cast<RecordingTransition *>(transition)
      ->set_00568930(state, 0, 0.0f, model);
}

void __cdecl recording_callback_00508520(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t step) {
  retire_replay_effect_kind(0x19);
  if (!schedule_current_replay_effect(payload) ||
      !replay_effect_forward(compare_recording_step(step)) ||
      !recording_word(recording_speed_00b8d61a))
    return;
  const auto flags = reinterpret_cast<std::uintptr_t>(payload) + 4;
  recording_word(recording_speed_00b8d61a) = recording_byte(flags) >> 1;
  recording_flag(replay_reciprocal) = recording_byte(flags) & 1;
  recording_word(replay_default_speed) = recording_byte(flags) >> 1;
  recording_flag(replay_default_reciprocal) = recording_byte(flags) & 1;
}

void __cdecl recording_callback_005085d0(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  schedule_current_replay_effect(payload);
}

void __cdecl recording_callback_005085f0(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t step) {
  schedule_current_replay_effect(payload);
  const bool forward = replay_effect_forward(compare_recording_step(step));
  if (!forward && !recording_flag(0x00b70e56))
    return;
  const auto address = reinterpret_cast<std::uintptr_t>(payload);
  const auto selected = recording_byte(address + (forward ? 1 : 2)) != 0;
  recording_flag(0x00b8d9a7 + recording_byte(address)) = selected;
}

void __cdecl recording_callback_00508650(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t step) {
  retire_replay_effect_kind(0x1c);
  if (!schedule_current_replay_effect(payload))
    return;
  const auto *const packet = static_cast<const std::uint8_t *>(payload);
  auto &output = recording_word(recording_configuration_00b8d991 + 5);
  if (compare_recording_step(step) == core::X87Order::greater) {
    output = recording_word(packet + 8);
  } else if (compare_recording_step(step) == core::X87Order::less &&
             recording_flag(0x00b70e56)) {
    output = recording_word(packet + 4);
  }
}

namespace {
// 00501A80 saves the live camera before switching to the replay models.
void prepare_replay_camera_00501a80() {
  auto *const saved_state = cell(0x00b8d985);
  auto *const saved_index = cell(0x00b8d989);
  auto *const live = cell(0x00c05a47); // 0055A120
  if (game_background_phase_0055a0b0() != 1) {
    auto *const subphase = cell(0x00c05844); // 0055A0D0
    bool save = recording_word(subphase) != 3 && recording_word(live + 4) != 0;
    if (!save && recording_word(subphase) == 3 &&
        recording_word(live + 4) != 0) {
      const auto state = recording_word(live + 4);
      if (state != replay_driving_view_00411520()) {
        save = true;
      } else {
        const auto model = recording_word(live + 0xc);
        const auto index = model ? model_word(model, 0x5b2) : 0xffffffffu;
        save = index != recording_word(cell(0x00c05996)); // 0055A610
      }
    }
    if (save) {
      recording_word(saved_state) = recording_word(live + 4);
      const auto model = recording_word(live + 0xc);
      recording_word(saved_index) =
          model ? model_word(model, 0x5b2) : 0xffffffffu;
    }
    set_recording_transition_00568820(live, nullptr, 0, 0, 0.0f);
  }
  const auto index = recording_word(saved_index);
  const auto model =
      static_cast<std::int32_t>(index) < 0
          ? 0u
          : reinterpret_cast<std::uintptr_t>(recording_models_00e0b2a8) +
                index * model_stride; // 005A9E70
  const auto state = recording_word(saved_state);
  reinterpret_cast<RecordingTransition *>(recording_transition_00b8d62d)
      ->set_00568930(state ? state : 0x13u, 0, 0.0f, model);
}

void start_replay_at_00501a80(std::uint32_t record, std::uint32_t index) {
  reset_recorded_state_00501bf0(0);
  if (!record)
    return;
  prepare_replay_camera_00501a80();
  if (static_cast<std::int32_t>(index) < 0)
    index = replay_record_index_00501d20(record);
  std::uint32_t model = 0;
  while (next_active_replay_model_005aa160(&model))
    stage_provider_00562b90(reinterpret_cast<void *>(model), 1);
  seek_playback_marker_00501d70(0x24, record, index, 0);
}

// 005021A0 receives the last record, its index, and the original seconds
// argument.
void start_recent_replay_005021a0(std::uint32_t record, std::uint32_t index,
                                  float seconds) {
  const auto rate = static_cast<long double>(task_get_rate_005f7760());
  auto ticks =
      static_cast<std::int32_t>(core::binding_truncate_integer(rate * seconds));
  const auto count = static_cast<std::int32_t>(
      recording_word(recording_record_count_00b8d5f6));
  if (ticks >= count) {
    start_replay_at_00501a80(recording_word(recording_oldest_00b6fe2c), 0);
    return;
  }
  if (!record) {
    start_replay_at_00501a80(0, index + 1u);
    return;
  }
  while (ticks > 0) {
    const auto previous = previous_controller_record_005019f0(record);
    if (!previous)
      break;
    record = previous;
    --index;
    --ticks;
  }
  start_replay_at_00501a80(record, index);
}
} // namespace

// Server 00501FB0..00502191 / Main 005024A0..00502681.
void __cdecl change_recording_playback_00501fb0(float seconds,
                                                std::int32_t start_paused,
                                                std::int32_t toggle_only) {
  notify_recording_observer_00504a40();
  const auto active = recording_word(recording_playback_active_00b8d60a);
  if (!active) {
    if (!last_controller_record_00501a30())
      return;
    const auto index = recording_word(recording_record_count_00b8d5f6) - 1u;
    start_recent_replay_005021a0(last_controller_record_00501a30(), index,
                                 seconds);
    recording_word(recording_speed_00b8d61a) =
        static_cast<std::uint8_t>(start_paused) == 0;
    return;
  }
  if (active != 1)
    return;

  const auto oldest =
      !toggle_only && recording_word(recording_mode_00b70634) == 1
          ? recording_word(recording_oldest_00b6fe2c)
          : 0u;
  if (!oldest || !(recording_byte(oldest + 6) & 4)) {
    if (recording_flag(replay_reciprocal)) {
      const auto speed =
          static_cast<std::int32_t>(recording_word(recording_speed_00b8d61a));
      recording_flag(replay_reciprocal) = 0;
      recording_word(recording_speed_00b8d61a) = speed < 0 ? 0xffffffffu : 1u;
    } else {
      recording_word(recording_speed_00b8d61a) =
          recording_word(recording_speed_00b8d61a) == 0;
    }
    return;
  }

  const auto resume = recording_word(recording_speed_00b8d61a) == 0;
  if (resume) {
    const auto reciprocal = recording_flag(replay_default_reciprocal);
    const auto speed = recording_word(replay_default_speed);
    recording_flag(replay_reciprocal) = reciprocal;
    recording_word(recording_speed_00b8d61a) = speed;
  } else {
    recording_word(recording_speed_00b8d61a) = 0;
    recording_flag(replay_reciprocal) = 0;
  }
  std::uint32_t cursor = 0;
  while (next_replay_effect_00507b60(&cursor)) {
    auto *const row = reinterpret_cast<std::uint8_t *>(recording_word(&cursor));
    if (recording_half(recording_word(row + 4)) != 0x14)
      continue;
    if (resume)
      resume_replay_effect_00502036(row);
    else
      pause_replay_effect_004ecd20(row);
  }
}

// Server 00502660..00502720. Only active playback needs a mode transition.
void __cdecl set_recording_mode_00502660(std::int32_t) {
  notify_recording_observer_00504a40();
  if (recording_word(recording_playback_active_00b8d60a) == 1) {
    recording_word(recording_playback_active_00b8d60a) = 0;
    reset_recorded_state_00501bf0(2);
    auto *const state = cell(0x00b8d985);
    auto *const index = cell(0x00b8d989);
    recording_word(state) = recording_word(recording_transition_00b8d62d + 4);
    const auto model = recording_word(recording_transition_00b8d62d + 0xc);
    recording_word(index) = model ? model_word(model, 0x5b2) : 0xffffffffu;
    set_recording_transition_00568820(recording_transition_00b8d62d, nullptr, 0,
                                      0, 0.0f);
    recording_word(recording_marker_cursor_00b8d625) = 0;
    *static_cast<volatile std::uint8_t *>(recording_marker_skipped_00b8d624) =
        0;
    const auto phase = game_background_phase_0055a0b0();
    auto *const live = cell(0x00c05a47);
    if ((phase == 4 || phase == 5) && !recording_word(live + 4)) {
      const auto saved_index = recording_word(index);
      const auto link =
          static_cast<std::int32_t>(saved_index) < 0
              ? 0u
              : reinterpret_cast<std::uintptr_t>(cell(0x00c110a0)) +
                    model_stride * saved_index;
      reinterpret_cast<RecordingTransition *>(live)->set_00568930(
          recording_word(state), 0, 0.0f, link);
    }
  }
  recording_word(recording_playback_cursor_00b8d60e) = 0;
}

namespace {
// 0057AA50 compares the exact input word, not the sign or magnitude.
bool replay_input_pressed_0057aa50(std::uint32_t input) {
  return recording_word(cell(0x00d34b88) + input * 10u) == 0x3f800000u;
}

// The controls at 00502380..00502653 start at the last record when idle.
bool start_replay_at_end(float seconds) {
  if (!last_controller_record_00501a30())
    return false;
  const auto index = recording_word(recording_record_count_00b8d5f6) - 1u;
  start_recent_replay_005021a0(last_controller_record_00501a30(), index,
                               seconds);
  return true;
}

// The forward path copies the float word. The reverse path uses x87 FCHS.
std::uint32_t replay_effect_step(bool reverse) {
  if (!reverse)
    return recording_word(recording_interval_00b70630);
  std::uint32_t bits;
  auto &interval = replay_float(
      reinterpret_cast<std::uintptr_t>(recording_interval_00b70630));
  core::binding_store_float(&bits, -core::binding_load_float(interval));
  return bits;
}

// 00502380 and 00502410 differ only in the direction of their single step.
void step_replay_frame(std::int32_t direction) {
  notify_recording_observer_00504a40();
  const auto active = recording_word(recording_playback_active_00b8d60a);
  if (active == 0) {
    if (start_replay_at_end(0.0f))
      recording_word(recording_speed_00b8d61a) = 0;
  } else if (active == 1) {
    const auto cursor = recording_word(recording_playback_cursor_00b8d60e);
    recording_word(recording_speed_00b8d61a) = 0;
    recording_flag(replay_reciprocal) = 0;
    recording_flag(0x00b8d991) = 1;
    const auto adjacent = direction < 0
                              ? previous_controller_record_005019f0(cursor)
                              : next_controller_record_005019b0(cursor);
    if (adjacent)
      update_replay_effects_005077a0(
          __builtin_bit_cast(float, replay_effect_step(direction < 0)), true);
    advance_controller_playback_00502f90(direction);
  }
}

// 005024B0 changes direction only when it first enters reciprocal playback.
void slow_replay_005024b0() {
  notify_recording_observer_00504a40();
  const auto active = recording_word(recording_playback_active_00b8d60a);
  if (active == 0) {
    if (start_replay_at_end(0.0f)) {
      recording_flag(replay_reciprocal) = 1;
      recording_word(recording_reciprocal_countdown_00b8d61f) = 0;
    }
  } else if (active == 1) {
    const bool was_reciprocal = recording_flag(replay_reciprocal) != 0;
    const auto speed =
        static_cast<std::int32_t>(recording_word(recording_speed_00b8d61a));
    if (!was_reciprocal) {
      recording_flag(replay_reciprocal) = 1;
      recording_word(recording_reciprocal_countdown_00b8d61f) = 0;
      recording_word(recording_speed_00b8d61a) = speed < 0 ? 0xffffffffu : 1u;
    } else if (speed < 0) {
      if (speed > -16)
        recording_word(recording_speed_00b8d61a) =
            static_cast<std::uint32_t>(speed - 1);
    } else if (speed < 16) {
      recording_word(recording_speed_00b8d61a) =
          static_cast<std::uint32_t>(speed + 1);
    }
  }
}

// 00502560 and 005025E0 enter whole-frame playback and cap its speed at 16.
void accelerate_replay(bool forward) {
  notify_recording_observer_00504a40();
  const auto active = recording_word(recording_playback_active_00b8d60a);
  auto &speed_word = recording_word(recording_speed_00b8d61a);
  const std::int32_t initial = forward ? 2 : -1;
  if (active == 0) {
    if (start_replay_at_end(0.0f))
      speed_word = static_cast<std::uint32_t>(initial);
  } else if (active == 1) {
    const auto speed = static_cast<std::int32_t>(speed_word);
    if ((forward && speed <= 0) || (!forward && speed >= 0))
      speed_word = static_cast<std::uint32_t>(initial);
    else if (forward ? speed < 16 : speed > -16)
      speed_word = static_cast<std::uint32_t>(speed + (forward ? 1 : -1));
    recording_flag(replay_reciprocal) = 0;
  }
}

// 00502730 and 00502790 preserve the marker across the mode change.
void seek_replay_boundary(bool end) {
  notify_recording_observer_00504a40();
  const auto active = recording_word(recording_playback_active_00b8d60a);
  if (active == 1) {
    const auto marker_tail = recording_flag(0x00b8d628);
    const auto marker = recording_word(recording_marker_skipped_00b8d624);
    set_recording_mode_00502660(1);
    recording_word(recording_marker_skipped_00b8d624) = marker;
    recording_flag(0x00b8d628) = marker_tail;
  } else if (active != 0) {
    return;
  }
  if (end) {
    if (!start_replay_at_end(1.0f))
      return;
    while (advance_controller_playback_00502f90(1)) {
    }
  } else {
    start_replay_at_00501a80(recording_word(recording_oldest_00b6fe2c), 0);
  }
  recording_word(recording_speed_00b8d61a) = 0;
}

using ReplayObserverMethod = void(__thiscall *)(void *);

// Server 00504870 returns a full EAX flag. The predicate returns AL.
__declspec(noinline) std::uint32_t __cdecl scan_replay_records_00504870(
    volatile std::uint32_t &result_record, volatile std::uint32_t &result_index,
    std::uint32_t &result_event, std::uint32_t record, std::uint32_t index,
    std::int32_t direction, network::replay_observer::Predicate accept,
    void *context, std::int32_t limit) {
  return network::replay_observer::scan(
      result_record, result_index, result_event, record, index, direction,
      accept, context, limit, recording_word(recording_begin_00b6fe20),
      recording_word(recording_end_00b6fe28),
      controller_event_alignment_005ad140, previous_controller_record_005019f0,
      next_controller_record_005019b0);
}

__declspec(noinline) void __thiscall
attach_replay_observer_005049a0(void *receiver, std::int32_t direction,
                                std::uint32_t limit) {
  network::replay_observer::attach(
      receiver, direction, limit,
      recording_word(recording_playback_cursor_00b8d60e),
      recording_word(recording_playback_remaining_00b8d612),
      recording_word(recording_record_count_00b8d5f6),
      recording_word(recording_observer_00b8d98d),
      last_controller_record_00501a30);
}

__declspec(noinline) void __thiscall
detach_replay_observer_005049f0(void *receiver) {
  network::replay_observer::detach(receiver,
                                   recording_word(recording_observer_00b8d98d));
}

// Server 00500370, including the second speed load on the non-reciprocal path.
__declspec(noinline) long double __cdecl replay_clock_multiplier_00500370() {
  if (!recording_playing_00501f70())
    return 0.0L;
  const auto speed = recording_word(recording_speed_00b8d61a);
  if (!speed)
    return 0.0L;
  if (!recording_flag(replay_reciprocal))
    return static_cast<std::int32_t>(recording_word(recording_speed_00b8d61a));
  const auto adjusted =
      speed + (static_cast<std::int32_t>(speed) < 0 ? -1u : 1u);
  return 1.0L / static_cast<std::int32_t>(adjusted);
}

__declspec(noinline) bool __cdecl
match_replay_lap_00505120(std::uint32_t record, std::uint32_t event,
                          std::int32_t direction, void *context) {
  return network::replay_observer::match_lap(record, event, direction, context);
}

__forceinline void close_replay_observer(void *receiver) {
  const auto address = reinterpret_cast<std::uintptr_t>(receiver);
  reinterpret_cast<ReplayObserverMethod>(model_word(model_word(address, 0), 8))(
      receiver);
}

__forceinline void stop_replay_for_search() {
  const auto marker_tail = recording_flag(0x00b8d628);
  const auto marker = recording_word(recording_marker_skipped_00b8d624);
  set_recording_mode_00502660(1);
  recording_word(recording_marker_skipped_00b8d624) = marker;
  recording_flag(0x00b8d628) = marker_tail;
}

__forceinline unsigned compare_replay_clock(long double threshold,
                                            long double current) {
  unsigned short status;
  __asm__ volatile("fcompp; fnstsw %%ax"
                   : "=a"(status)
                   : "t"(threshold), "u"(current)
                   : "st", "st(1)");
  return status;
}

__declspec(noinline) void __thiscall
update_replay_lap_search_00504ed0(void *receiver) {
  auto *const bytes = static_cast<std::uint8_t *>(receiver);
  auto &record = recording_word(bytes + 8);
  auto &index = recording_word(bytes + 0xc);
  const auto direction =
      static_cast<std::int32_t>(recording_word(bytes + 0x10));
  const auto limit = static_cast<std::int32_t>(recording_word(bytes + 0x14));
  const auto start_index = index;
  const auto start_record = record;
  std::uint32_t event;
  if (!scan_replay_records_00504870(
          record, index, event, start_record, start_index, direction,
          match_replay_lap_00505120, bytes + 0x18, limit)) {
    if (record || recording_word(bytes + 0x10) != 0xffffffffu)
      return;
  }
  if (!record) {
    const auto oldest = recording_word(recording_oldest_00b6fe2c);
    index = 0;
    record = oldest;
  }
  stop_replay_for_search();
  const float lead =
      static_cast<std::int32_t>(recording_word(bytes + 0x10)) < 0 ? 0.0f : 0.2f;
  const auto seek_index = index;
  const auto seek_record = record;
  start_recent_replay_005021a0(seek_record, seek_index, lead);

  const auto &saved = *reinterpret_cast<const volatile float *>(bytes + 0x21);
  unsigned short sign;
  long double value;
  __asm__ volatile("flds %2; fcomps %3; flds %2; fnstsw %%ax"
                   : "=a"(sign), "=t"(value)
                   : "m"(saved), "m"(recording_zero_006e9454));
  constexpr float epsilon = 0x1.a36e2ep-14f;
  const auto below_saved = [&] {
    const auto current = replay_clock_multiplier_00500370();
    const auto threshold =
        core::binding_subtract_float(core::binding_load_float(saved), epsilon);
    return (compare_replay_clock(threshold, current) & 0x4100u) == 0;
  };
  const auto above_saved = [&] {
    const auto current = replay_clock_multiplier_00500370();
    const auto threshold =
        core::binding_add_float(core::binding_load_float(saved), epsilon);
    return (compare_replay_clock(threshold, current) & 0x0500u) == 0x0100u;
  };
  if ((sign & 0x4100u) == 0) {
    constexpr float normal_forward = 0x1.fff2e4p-1f;
    if (core::binding_compare_float(value, normal_forward) ==
        core::X87Order::greater) {
      while (below_saved())
        accelerate_replay(true);
    } else {
      while (above_saved())
        slow_replay_005024b0();
    }
  } else if (core::binding_compare_float(value, recording_zero_006e9454) ==
             core::X87Order::less) {
    accelerate_replay(false);
    constexpr float normal_reverse = -0x1.fff2e4p-1f;
    if (core::binding_compare_float(core::binding_load_float(saved),
                                    normal_reverse) == core::X87Order::less) {
      while (above_saved())
        accelerate_replay(false);
    } else {
      while (below_saved())
        slow_replay_005024b0();
    }
  } else {
    change_recording_playback_00501fb0(0.0f, 0, 1);
  }
  close_replay_observer(receiver);
}

// The lap observer's state-two slot at 00508A30 is a native single RET.
__declspec(noinline) void __thiscall
update_replay_lap_terminal_00508a30(void *) {}

const ReplayObserverMethod replay_lap_methods_006f2fd0[]{
    update_replay_lap_search_00504ed0,
    update_replay_lap_terminal_00508a30,
    detach_replay_observer_005049f0,
};

std::uint32_t selected_recording_model_0055a610();

__forceinline long double
decode_recording_quantizer_005be600(std::uint32_t descriptor,
                                    std::int32_t code) {
  const auto *const fields =
      reinterpret_cast<const volatile float *>(cell(descriptor));
  const auto angle =
      core::binding_multiply_float(static_cast<long double>(code), fields[2]);
  return core::binding_multiply_float(core::binding_tan(angle), fields[3]);
}

// 005A27D0 writes each channel before rereading the next packed field.
__declspec(noinline) void __cdecl unpack_recorded_short_model_005a27d0(
    float *distance, float *lateral, float *height, float *heading,
    float *pitch, float *roll, std::uintptr_t packet) {
  const auto &scale =
      *reinterpret_cast<const volatile float *>(cell(0x00bce760));
  core::binding_store_float(
      distance,
      core::binding_multiply_float(
          static_cast<long double>(model_word(packet, 4) & 0xffffffu), scale));
  const auto lateral_code =
      static_cast<std::int32_t>(model_word(packet, 0xc) << 3) >> 15;
  core::binding_store_float(
      lateral, decode_recording_quantizer_005be600(0x00e0a6fc, lateral_code));
  const auto height_code = (model_word(packet, 8) >> 21) & 0x1ffu;
  core::binding_store_float(
      height, decode_recording_quantizer_005be600(0x00e0a6b0, height_code));
  const auto heading_code =
      static_cast<std::int32_t>(model_word(packet, 0xc) << 20) >> 20;
  constexpr float heading_scale = __builtin_bit_cast(float, 0x3ac92900u);
  core::binding_store_float(
      heading, core::binding_multiply_float(heading_code, heading_scale));
  const auto pitch_code =
      static_cast<std::int16_t>(recording_half(packet + 2u) << 6) >> 6;
  core::binding_store_float(
      pitch, decode_recording_quantizer_005be600(0x00e0a6cc, pitch_code));
  const auto roll_code =
      static_cast<std::int32_t>(model_word(packet, 8) << 22) >> 22;
  core::binding_store_float(
      roll, decode_recording_quantizer_005be600(0x00e0a714, roll_code));
}

__forceinline std::uint32_t record_float_bits(float value) {
  return __builtin_bit_cast(std::uint32_t, value);
}

__forceinline float record_float_from_bits(std::uint32_t bits) {
  return __builtin_bit_cast(float, bits);
}

__forceinline float magnitude_of_record_float(float value) {
  return record_float_from_bits(record_float_bits(value) & 0x7fffffffu);
}

__declspec(noinline) bool __cdecl incident_displacement_005acba0(float first,
                                                                 float second) {
  const volatile float delta =
      static_cast<float>(core::binding_subtract_float(first, second));
  constexpr float minimum = __builtin_bit_cast(float, 0x3d7e4b18u);
  return core::binding_compare_float(magnitude_of_record_float(delta),
                                     minimum) == core::X87Order::greater;
}

// The middle input is unused; 005ACBE0 passes zero lateral/seed to 00514C0A.
__declspec(noinline) bool __cdecl
incident_wrong_way_005acbe0(float distance, float, float heading) {
  float discarded, axis_x, axis_y;
  calculate_track_coordinates_00514c0a(
      &discarded, &discarded, &discarded, &discarded, &discarded, &discarded,
      &discarded, &axis_x, &axis_y, &discarded, &discarded,
      record_float_bits(distance), 0, 0);
  const auto x =
      core::binding_multiply_float(core::binding_cos(heading), axis_x);
  const auto y =
      core::binding_multiply_float(core::binding_sin(heading), axis_y);
  constexpr double zero = 0.0;
  return core::binding_compare_double(x + y, &zero) == core::X87Order::less;
}

__forceinline float incident_recorded_distance(std::uintptr_t packet) {
  constexpr float scale = __builtin_bit_cast(float, 0x3a03126fu);
  return static_cast<float>(
      core::binding_multiply_float(model_word(packet, 0) & 0x3ffffffu, scale));
}

__declspec(noinline) bool __cdecl
match_selected_incident_005acc60(std::uintptr_t current,
                                 std::uintptr_t previous,
                                 volatile std::uint32_t &result) {
  const auto model =
      recording_model_at_005a9e70(selected_recording_model_0055a610());
  const auto distance_code = model_word(current, 0) & 0x3ffffffu;
  const auto heading_code = model_word(current, 8);
  const auto active = recording_byte(model + 0x59a);
  constexpr float distance_scale = __builtin_bit_cast(float, 0x3a03126fu);
  constexpr float heading_scale = __builtin_bit_cast(float, 0x3ac92900u);
  const volatile float distance = static_cast<float>(
      core::binding_multiply_float(distance_code, distance_scale));
  const auto signed_heading =
      static_cast<std::int32_t>(heading_code << 10) >> 20;
  const volatile float heading = static_cast<float>(
      core::binding_multiply_float(signed_heading, heading_scale));
  if (!active || !incident_wrong_way_005acbe0(distance, 0.0f, heading))
    return false;
  if (!incident_displacement_005acba0(distance,
                                      incident_recorded_distance(previous)))
    return false;
  result = model;
  return true;
}

__declspec(noinline) bool __cdecl match_short_model_incident_005acd30(
    std::uintptr_t current, std::uint32_t remaining, std::uintptr_t previous,
    std::uint32_t previous_size, volatile std::uint32_t &result) {
  while (remaining != 0) {
    const auto index = recording_byte(current + 7) & 0x7fu;
    const auto model = recording_model_at_005a9e70(index);
    float distance, lateral, heading, discarded;
    unpack_recorded_short_model_005a27d0(&distance, &lateral, &discarded,
                                         &heading, &discarded, &discarded,
                                         current);
    if (recording_byte(model + 0x59a) &&
        incident_wrong_way_005acbe0(distance, lateral, heading)) {
      while (previous_size != 0 &&
             (recording_byte(previous + 7) & 0x7fu) != index) {
        previous += 0x10;
        previous_size -= 0x10;
      }
      if (previous_size != 0) {
        float other_distance;
        unpack_recorded_short_model_005a27d0(&other_distance, &discarded,
                                             &discarded, &discarded, &discarded,
                                             &discarded, previous);
        if (incident_displacement_005acba0(distance, other_distance)) {
          result = model;
          return true;
        }
      }
    }
    current += 0x10;
    remaining -= 0x10;
  }
  return false;
}

constexpr auto *incident_damage_packets_00e722f8 = cell(0x00e722f8);

__declspec(noinline) bool __cdecl
match_damage_incident_005ace80(std::uintptr_t packet, bool reverse,
                               volatile std::uint32_t &result) {
  const auto index = model_word(packet, 4) & 0x7fu;
  const auto model = recording_model_at_005a9e70(index);
  if (!recording_byte(model + 0x59a))
    return false;
  auto &previous =
      recording_word(incident_damage_packets_00e722f8 + 4u * index);
  const auto saved = previous;
  auto *const first = reinterpret_cast<const void *>(reverse ? saved : packet);
  auto *const second = reinterpret_cast<const void *>(reverse ? packet : saved);
  if (compare_damage_packets_0054ad90(first, second)) {
    result = model;
    return true;
  }
  if (compare_damage_packets_0054ad90(second, first))
    previous = packet;
  return false;
}

struct IncidentScanContext {
  volatile std::uint32_t selected_packet, short_packets, short_size, model;
};

__declspec(noinline) bool __cdecl
match_replay_incident_00504e00(std::uint32_t, std::uint32_t event,
                               std::int32_t direction, void *context) {
  auto &observed = *static_cast<IncidentScanContext *>(context);
  const auto packet = event + 4u;
  switch (recording_half(event)) {
  case 1: {
    const auto previous = observed.selected_packet;
    if (previous &&
        match_selected_incident_005acc60(packet, previous, observed.model))
      return true;
    observed.selected_packet = packet;
    return false;
  }
  case 3: {
    const auto previous = observed.short_packets;
    const auto size =
        static_cast<std::uint32_t>(recording_half(event + 2u)) - 4u;
    if (previous && match_short_model_incident_005acd30(packet, size, previous,
                                                        observed.short_size,
                                                        observed.model))
      return true;
    observed.short_size = size;
    observed.short_packets = packet;
    return false;
  }
  case 0xa:
    return match_damage_incident_005ace80(packet, direction == -1,
                                          observed.model);
  default:
    return false;
  }
}

void clear_recording_words(void *storage, unsigned count);

__declspec(noinline) void __thiscall
stop_replay_incident_search_00504af0(void *receiver) {
  detach_replay_observer_005049f0(receiver);
  clear_recording_words(incident_damage_packets_00e722f8, 48);
}

__declspec(noinline) void __thiscall
find_replay_incident_00504b00(void *receiver) {
  auto *const bytes = static_cast<std::uint8_t *>(receiver);
  IncidentScanContext observed{};
  auto &record = recording_word(bytes + 8);
  auto &index = recording_word(bytes + 0xc);
  const auto direction =
      static_cast<std::int32_t>(recording_word(bytes + 0x10));
  const auto limit = static_cast<std::int32_t>(recording_word(bytes + 0x14));
  const auto start_index = index;
  const auto start_record = record;
  std::uint32_t event;
  if (!scan_replay_records_00504870(
          record, index, event, start_record, start_index, direction,
          match_replay_incident_00504e00, &observed, limit))
    return;
  recording_word(bytes + 0x18) = observed.model;
  stop_replay_for_search();
  const auto seek_index = index;
  const auto seek_record = record;
  start_recent_replay_005021a0(seek_record, seek_index, 5.0f);
  const auto model = recording_word(bytes + 0x18);
  if (!model_word(model, 4))
    return;
  const auto transition_state =
      recording_word(recording_transition_00b8d62d + 4);
  reinterpret_cast<RecordingTransition *>(recording_transition_00b8d62d)
      ->set_00568930(transition_state, 0, 0.0f, model);
  recording_word(recording_speed_00b8d61a) = 1;
  recording_word(recording_playback_active_00b8d60a) = 1;
  recording_word(bytes + 4) = 2;
}

__forceinline float incident_track_gap(std::uint32_t first,
                                       std::uint32_t second) {
  return magnitude_of_record_float(
      static_cast<float>(track_pair_wrap_0051684a(first, second)));
}

__forceinline bool incident_below_speed(float speed, float feet_per_hour) {
  constexpr float feet_per_metre = __builtin_bit_cast(float, 0x4051eb85u);
  constexpr float hours_per_second = __builtin_bit_cast(float, 0x3991a2b4u);
  const auto threshold = core::binding_multiply_float(
      core::binding_divide_float(feet_per_hour, feet_per_metre),
      hours_per_second);
  return core::binding_compare_float(threshold, speed) ==
         core::X87Order::greater;
}

__declspec(noinline) void __thiscall
finish_replay_incident_search_00504bd0(void *receiver) {
  auto *const bytes = static_cast<std::uint8_t *>(receiver);
  const auto original_model = recording_word(bytes + 0x18);
  float speed = 0.0f;
  if (model_word(original_model, 4)) {
    const auto position = model_word(original_model, 0x5ae);
    speed = record_float_from_bits(model_word(position, 0x44));
    recording_word(bytes + 0x1c) = model_word(position, 0x3c);
    ++recording_word(bytes + 0x20);
    if (incident_below_speed(speed, 5280.0f))
      ++recording_word(bytes + 0x24);
    else
      recording_word(bytes + 0x24) = 0;
  }
  const auto primary_link = model_word(original_model, 4);
  if (primary_link) {
    const auto elapsed =
        static_cast<std::int32_t>(recording_word(bytes + 0x20));
    if (elapsed < static_cast<std::int32_t>(recording_word(bytes + 0x28)))
      return;
    if (static_cast<std::int32_t>(recording_word(bytes + 0x24)) <=
        static_cast<std::int32_t>(recording_word(bytes + 0x2c))) {
      if (elapsed <= static_cast<std::int32_t>(recording_word(bytes + 0x30)))
        return;
      if (!incident_below_speed(speed, 132000.0f)) {
        close_replay_observer(receiver);
        return;
      }
    }
  }
  std::uint32_t chosen = 0;
  if (primary_link) {
    const auto primary = model_word(model_word(primary_link - 4, 0x5ae), 0x3c);
    const auto secondary_link = model_word(original_model, 8);
    const auto secondary = model_word(
        model_word(secondary_link ? secondary_link - 4 : 0, 0x5ae), 0x3c);
    const auto first_gap =
        incident_track_gap(primary, recording_word(bytes + 0x1c));
    const auto second_gap =
        incident_track_gap(recording_word(bytes + 0x1c), secondary);
    const auto link =
        model_word(recording_word(bytes + 0x18),
                   core::binding_compare_float(second_gap, first_gap) ==
                           core::X87Order::greater
                       ? 4u
                       : 8u);
    if (link)
      chosen = link - 4;
  } else {
    std::uint32_t candidate = 0;
    float best = -1.0f;
    while (next_active_replay_model_005aa160(&candidate)) {
      if (!model_word(candidate, 4))
        continue;
      const auto linked = model_word(candidate, 8);
      const auto position =
          model_word(model_word(linked ? linked - 4 : 0, 0x5ae), 0x3c);
      const auto gap =
          incident_track_gap(recording_word(bytes + 0x1c), position);
      if (!chosen ||
          core::binding_compare_float(gap, best) == core::X87Order::less) {
        best = gap;
        chosen = candidate;
      }
    }
  }
  if (chosen) {
    const auto transition_state =
        recording_word(recording_transition_00b8d62d + 4);
    reinterpret_cast<RecordingTransition *>(recording_transition_00b8d62d)
        ->set_00568930(transition_state, 0, 0.0f, chosen);
  }
  close_replay_observer(receiver);
}

const ReplayObserverMethod replay_incident_methods_006f2fc4[]{
    find_replay_incident_00504b00,
    finish_replay_incident_search_00504bd0,
    stop_replay_incident_search_00504af0,
};
} // namespace

void __cdecl cpp_initializer_004ffea0() {
  recording_word(cell(0x00b6eb40)) =
      reinterpret_cast<std::uintptr_t>(replay_lap_methods_006f2fd0);
}

void __fastcall start_replay_lap_search_00504ea0(void *receiver, void *,
                                                 std::int32_t direction,
                                                 std::int32_t lap,
                                                 std::uint32_t elapsed_bits) {
  attach_replay_observer_005049a0(receiver, direction, 0x800);
  auto *const bytes = static_cast<std::uint8_t *>(receiver);
  recording_word(bytes + 0x18) = lap;
  recording_word(bytes + 0x1c) = elapsed_bits;
  *static_cast<volatile std::uint8_t *>(bytes + 0x20) = 0;
  core::binding_store_float(bytes + 0x21, replay_clock_multiplier_00500370());
}

void __cdecl cpp_initializer_004ffe80() {
  recording_word(cell(0x00b6eba8)) =
      reinterpret_cast<std::uintptr_t>(replay_incident_methods_006f2fc4);
}

void __fastcall start_replay_event_search_00504a90(void *receiver, void *,
                                                   std::int32_t direction) {
  attach_replay_observer_005049a0(receiver, direction, 0x438);
  auto *const bytes = static_cast<std::uint8_t *>(receiver);
  recording_word(bytes + 0x1c) = 0xbf800000u;
  recording_word(bytes + 0x20) = 0;
  recording_word(bytes + 0x24) = 0;
  recording_word(bytes + 0x28) =
      static_cast<std::uint32_t>(task_get_rate_005f7760()) * 15u;
  recording_word(bytes + 0x2c) =
      static_cast<std::uint32_t>(task_get_rate_005f7760()) * 5u;
  recording_word(bytes + 0x30) =
      static_cast<std::uint32_t>(task_get_rate_005f7760()) * 25u;
  for (unsigned index = 0; index != 48; ++index)
    recording_word(incident_damage_packets_00e722f8 + index * 4) =
        recording_model_at_005a9e70(index) + 0x1493;
}

namespace {

// 00502810 and 00502860 request the lap by index from the replay observer.
void seek_replay_lap(bool forward) {
  notify_recording_observer_00504a40();
  if (!recording_playing_00501f70()) {
    change_recording_playback_00501fb0(0.0f, 0, 1);
    return;
  }
  auto *const lap = cell(0x00e55d80); // 005AA310.
  auto *const observer = cell(0x00b6eb40);
  if (forward) {
    const auto next = recording_word(lap) + 1u;
    if (static_cast<std::int32_t>(next) >=
        static_cast<std::int32_t>(recording_word(cell(0x00c05a01))))
      return;
    start_replay_lap_search_00504ea0(
        observer, nullptr, 1,
        static_cast<std::int32_t>(recording_word(lap) + 1u), 0);
  } else {
    const auto elapsed = *reinterpret_cast<const volatile double *>(
        recording_elapsed_00e55d78); // 005AA350.
    const bool previous =
        elapsed < 5.0 && static_cast<std::int32_t>(recording_word(lap)) > 0;
    const auto target =
        recording_word(lap) - static_cast<std::uint32_t>(previous);
    start_replay_lap_search_00504ea0(observer, nullptr, -1,
                                     static_cast<std::int32_t>(target), 0);
  }
}

// 00504A50 and 00504A70 use the same observer with opposite directions.
void seek_replay_event(std::int32_t direction) {
  notify_recording_observer_00504a40();
  start_replay_event_search_00504a90(cell(0x00b6eba8), nullptr, direction);
}

std::uint32_t replay_speed_magnitude(std::uint32_t speed) {
  return static_cast<std::int32_t>(speed) < 0 ? 0u - speed : speed;
}
} // namespace

// Server 00503710..0050386E. Only the first pressed control is used.
void __cdecl pump_recording_controls_00503710() {
  const auto phase = game_background_phase_0055a0b0();
  if (phase != 4 && phase != 1 && phase != 5)
    return;

  if (replay_input_pressed_0057aa50(0x5a))
    return seek_replay_boundary(false); // 00502730
  if (replay_input_pressed_0057aa50(0x5b))
    return seek_replay_event(-1); // 00504A70
  if (replay_input_pressed_0057aa50(0x5c))
    return seek_replay_lap(false); // 00502860
  if (replay_input_pressed_0057aa50(0x5d))
    return accelerate_replay(false); // 005025E0
  if (replay_input_pressed_0057aa50(0x5e))
    return step_replay_frame(-1); // 00502410
  if (replay_input_pressed_0057aa50(0x5f))
    return change_recording_playback_00501fb0(0.0f, 1, 1);
  if (replay_input_pressed_0057aa50(0x60))
    return set_recording_mode_00502660(1);
  if (replay_input_pressed_0057aa50(0x61))
    return slow_replay_005024b0();
  if (replay_input_pressed_0057aa50(0x62))
    return step_replay_frame(1); // 00502380
  if (replay_input_pressed_0057aa50(0x63))
    return accelerate_replay(true); // 00502560
  if (replay_input_pressed_0057aa50(0x64))
    return seek_replay_lap(true); // 00502810
  if (replay_input_pressed_0057aa50(0x65))
    return seek_replay_event(1); // 00504A50
  if (replay_input_pressed_0057aa50(0x66))
    return seek_replay_boundary(true); // 00502790
}

// Server 00503590..00503706. Effects can change the speed before the cursor
// moves.
void __cdecl advance_recording_tick_00503590() {
  if (!*static_cast<const volatile std::uint8_t *>(
          default_model_ready_00b8e1cc))
    return;
  pump_recording_controls_00503710();
  if (recording_word(recording_playback_active_00b8d60a) == 1) {
    auto &speed_word = recording_word(recording_speed_00b8d61a);
    auto &reciprocal = recording_flag(replay_reciprocal);
    auto &effect_latch = recording_flag(0x00b8d991);
    const auto speed = static_cast<std::int32_t>(speed_word);
    if (speed != 0) {
      const auto bits = replay_effect_step(speed < 0);
      effect_latch = 0;
      update_replay_effects_005077a0(__builtin_bit_cast(float, bits), false);
    } else {
      std::uint32_t effect = 0;
      if (find_replay_effect_005076a0(&effect, 0x19) &&
          !(recording_byte(model_word(recording_word(&effect), 4) + 8u) &
            0xfeu) &&
          !effect_latch) {
        const auto bits = recording_word(recording_interval_00b70630);
        update_replay_effects_005077a0(__builtin_bit_cast(float, bits), false);
      }
    }

    auto &countdown = recording_word(recording_countdown_00b8d616);
    const auto next_countdown = countdown - 1u;
    const bool reciprocal_tick = reciprocal != 0;
    countdown = next_countdown;
    bool allow_gain = true;
    if (reciprocal_tick) {
      auto &delay = recording_word(recording_reciprocal_countdown_00b8d61f);
      const auto next_delay = delay - 1u;
      delay = next_delay;
      if (static_cast<std::int32_t>(next_delay) < 0) {
        if (!advance_controller_playback_00502f90(
                static_cast<std::int32_t>(speed_word))) {
          speed_word = 0;
          reciprocal = 0;
        }
        delay = replay_speed_magnitude(speed_word);
      }
    } else {
      auto remaining = replay_speed_magnitude(speed_word);
      while (remaining && recording_word(recording_playback_cursor_00b8d60e)) {
        if (!advance_controller_playback_00502f90(
                static_cast<std::int32_t>(speed_word))) {
          speed_word = 0;
          allow_gain = false;
          break;
        }
        --remaining;
      }
    }

    const bool use_gain = allow_gain && speed_word == 1 && !reciprocal;
    auto *const transition = replay_model_transition_00502f80();
    std::uint32_t gain = 0;
    if (use_gain) {
      auto &source = replay_float(reinterpret_cast<std::uintptr_t>(
          recording_configuration_00b8d991 + 5));
      const auto first = core::binding_load_float(source);
      const auto square = first * source;
      core::binding_store_float(&gain, square * source);
    }
    recording_word(transition) =
        gain; // 00568D80: one stack word, callee pops it.
    update_replay_view_005692f0(transition);
    if (!speed_word)
      update_recording_deadline_005031b0();
  }
  if (const auto observer = recording_word(recording_observer_00b8d98d))
    service_replay_observer_00504a00(observer);
}

// Server 005A9E70. Index multiplication retains native 32-bit wrap.
__declspec(noinline) std::uintptr_t __cdecl
recording_model_at_005a9e70(std::uint32_t index) {
  return reinterpret_cast<std::uintptr_t>(recording_models_00e0b2a8) +
         index * model_stride;
}

namespace {

constexpr auto worker_enabled = 0x00b70e58u;
constexpr auto worker_busy = 0x00b70e59u;

void pause_recording_worker() {
  recording_flag(worker_enabled) = 0;
  while (recording_flag(worker_busy))
    background_sleep_005f7aa0();
}

// 005075F0 visits the 32 effect holders by address.
void remove_recording_range_005075f0(std::uint32_t begin, std::uint32_t end) {
  auto *row = cell(0x00b84172);
  for (unsigned index = 0; index != 32; ++index, row += 0x10) {
    const auto address = recording_word(row + 4);
    if (!address || address < begin || address >= end)
      continue;
    retire_replay_effect_00507650(row);
  }
}

using FinishEvent = std::uint8_t(__thiscall *)(void *);
using DeleteEvent = void(__thiscall *)(void *, std::uint32_t);

std::uint8_t finish_event(std::uint32_t object) {
  return reinterpret_cast<FinishEvent>(model_word(model_word(object, 0), 4))(
      reinterpret_cast<void *>(object));
}

void delete_event(std::uint32_t object) {
  reinterpret_cast<DeleteEvent>(model_word(model_word(object, 0), 0))(
      reinterpret_cast<void *>(object), 1);
}

// 00508100 receives the event in the second foreground action argument.
void __cdecl finish_recording_event_00508100(void *, void *object) {
  finish_event(reinterpret_cast<std::uintptr_t>(object));
}

// 00508000 returns removed links to the free chain without clearing the
// borrowed payloads.
void remove_recording_events_00508000(std::uint32_t begin, std::uint32_t end) {
  auto *link = cell(0x00b71662);
  const auto free = cell(0x00b71666);
  while (const auto row = recording_word(link)) {
    const auto address = model_word(row, 4);
    if (address < begin || address >= end) {
      link = reinterpret_cast<std::uint8_t *>(row + 0x10);
      continue;
    }
    const auto type = recording_half(address);
    if (const auto object = model_word(row, 8)) {
      if (type == 0x13) {
        request_foreground_action_005f74b0(finish_recording_event_00508100,
                                           nullptr,
                                           reinterpret_cast<void *>(object));
        model_word(row, 8) = 0;
      } else if (type == 0x14 && !model_word(row, 0xc)) {
        delete_event(object);
        model_word(row, 8) = 0;
      }
    }
    model_word(row, 0) = 0;
    model_word(row, 4) = 0;
    recording_word(link) = model_word(row, 0x10);
    model_word(row, 0x10) = recording_word(free);
    recording_word(free) = row;
  }
}

// 00508260 releases parked events in reverse order and leaves the row count
// alone.
void finish_recording_reset_00508260() {
  const auto count =
      static_cast<std::int32_t>(recording_word(cell(0x00b8416e)));
  for (auto index = count; index > 0; --index) {
    auto *row =
        cell(0x00b72e6e) + static_cast<std::uint32_t>(index - 1) * 0x113u;
    const auto address = reinterpret_cast<std::uintptr_t>(row);
    const auto kind = recording_half(address + 0x104);
    if (kind == 0x13) {
      while (!finish_event(recording_word(row + 0x10a))) {
      }
      recording_word(row + 0x10a) = 0;
    } else if (kind == 0x14) {
      if (const auto object = recording_word(row + 0x10a))
        delete_event(object);
      recording_word(row + 0x10a) = 0;
    }
    if (const auto buffer = recording_word(row + 0x106))
      ::_memFree(reinterpret_cast<void *>(buffer));
    recording_word(row + 0x106) = 0;
    std::memset(row, 0, 0x100);
    recording_byte(address + 0x112) = 0;
    recording_word(row + 0x10e) = 0;
    recording_word(row + 0x100) = 0;
    recording_half(address + 0x104) = 0;
  }
}

// 00505210 also removes events from the temporary recording range.
void release_recording_scratch_00505210() {
  auto *const scratch = cell(0x00b70e41);
  if (const auto begin = recording_word(scratch)) {
    const auto end = begin + recording_word(scratch + 8);
    remove_recording_events_00508000(begin, end);
    ::_memFree(reinterpret_cast<void *>(recording_word(scratch)));
  }
  for (unsigned offset = 0; offset != 0x14; offset += 4)
    recording_word(scratch + offset) = 0;
}

void clear_recording_ranges() {
  release_recording_scratch_00505210();
  const auto end = recording_word(recording_end_00b6fe28);
  remove_recording_range_005075f0(recording_word(recording_begin_00b6fe20),
                                  end);
  const auto events_end = recording_word(recording_end_00b6fe28);
  remove_recording_events_00508000(recording_word(recording_begin_00b6fe20),
                                   events_end);
  finish_recording_reset_00508260();
}

void clear_recording_words(void *storage, unsigned count) {
  auto *word = static_cast<std::uint8_t *>(storage);
  for (; count != 0; --count, word += 4)
    recording_word(word) = 0;
}

// 00507BB0: the final pool node keeps its zero link.
void initialize_recording_event_pool_00507bb0() {
  auto *const pool = cell(0x00b71662);
  clear_recording_words(pool, 0x502);
  auto *const first = pool + 8;
  auto *const last = first + 0x13ec;
  for (auto *node = first; node != last; node += 0x14)
    recording_word(node + 0x10) = reinterpret_cast<std::uintptr_t>(node + 0x14);
  recording_word(pool) = 0;
  recording_word(pool + 4) = reinterpret_cast<std::uintptr_t>(first);
}

void initialize_recording_parked_events_005081f0() {
  clear_recording_words(cell(0x00b72e6e), 0x44c0);
  recording_word(cell(0x00b8416e)) = 0;
}

void initialize_recording_reset_map_005082f0() {
  recording_word(cell(0x00b84372)) = 0;
  clear_recording_words(cell(0x00b84376), 0x24a0);
}

std::uint32_t selected_recording_model_0055a610() {
  return recording_word(cell(0x00c05996));
}

} // namespace

// 00568530 resets the shared transition data and releases four references.
__declspec(noinline) void __thiscall RecordingTransition::initialize_00568530(
    std::uintptr_t model_head, std::uintptr_t model, std::uint32_t mode) {
  auto *const transition = reinterpret_cast<std::uint8_t *>(this);
  constexpr auto one = 0x3f800000u;
  clear_recording_words(cell(0x00c5b238), 0x2c);
  recording_half(reinterpret_cast<std::uintptr_t>(cell(0x00c5b2e8))) = 0;
  recording_flag(0x00c5b2e9) = 0;
  recording_word(cell(0x00c5b2e5)) = 0xffffffffu;
  recording_word(cell(0x00c5b2e1)) = 0;

  std::uint32_t temporary;
  const auto address = reinterpret_cast<std::uintptr_t>(transition);
  recording_word(transition) = one;
  clear_transition_reference(recording_word(transition + 8), &temporary);
  recording_word(transition + 4) = 0;
  recording_word(transition + 0xc) = 0;
  recording_byte(address + 0x162) = 0;
  clear_transition_reference(recording_word(transition + 0x192), &temporary);
  for (unsigned offset = 0x165; offset != 0x171; offset += 4)
    recording_word(transition + offset) = 0xffffffffu;
  clear_recording_words(transition + 0x171, 6);
  clear_transition_reference(recording_word(transition + 0x19a), &temporary);
  recording_word(transition + 0x196) = 0;
  recording_word(transition + 0x19e) = 0;
  recording_byte(address + 0x2f4) = 0;
  clear_transition_reference(recording_word(transition + 0x324), &temporary);
  for (unsigned offset = 0x2f7; offset != 0x303; offset += 4)
    recording_word(transition + offset) = 0xffffffffu;
  clear_recording_words(transition + 0x303, 6);

  recording_word(transition + 0x32c) = model;
  recording_word(transition + 0x328) = model_head;
  recording_word(transition + 0x330) = mode;
  recording_word(transition + 0x334) = 0;
  recording_word(transition + 0x338) = one;
  clear_recording_words(transition + 0x33c, 5);
  recording_word(transition + 0x350) = one;
  recording_word(transition + 0x354) = 0;
}

// Server 0054AEF0: the four packed words are copied forward before 0054AF20
// decodes them.
__declspec(noinline) void __fastcall
phase_four_provider_0054aef0(void *destination, void *, const void *packet) {
  auto *const output = static_cast<std::uint8_t *>(destination);
  network::copy_recording_bytes(output, packet, 0x10);

  // The eleven 21-byte descriptors at 006F46B8 advance by three bits.
  for (unsigned i = 0; i != 11; ++i) {
    const auto mask = i == 10 ? 3u : 7u;
    const auto code = (recording_word(output + 8) >> (3 * i)) & mask;
    const bool has_special_code = i < 7;
    auto *const target = output + 0x10 + 4 * i;
    if (has_special_code && code == mask) {
      static constexpr float special = 2.0f; // 006E94A0
      core::binding_store_float(target, core::binding_load_float(special));
    } else {
      const std::uint64_t value = code;
      const std::uint32_t divisor = mask - has_special_code;
      __asm__ volatile("fildll %1; fidivl %2; fstps %0"
                       : "=m"(*reinterpret_cast<core::X87FloatBytes *>(target))
                       : "m"(value), "m"(divisor)
                       : "st");
    }
  }

  static constexpr auto third =
      __builtin_bit_cast(float, 0x3eaaaaabu); // 006F39D0
  static constexpr auto fraction =
      __builtin_bit_cast(float, 0x3c820821u); // 006F4834
  const auto store_scaled = [output](unsigned offset, auto code,
                                     const float &scale) {
    auto &target = *reinterpret_cast<core::X87FloatBytes *>(output + offset);
    if constexpr (sizeof(code) == 4) {
      __asm__ volatile("fildl %1; fmuls %2; fstps %0"
                       : "=m"(target)
                       : "m"(code), "m"(scale)
                       : "st");
    } else {
      __asm__ volatile("fildll %1; fmuls %2; fstps %0"
                       : "=m"(target)
                       : "m"(code), "m"(scale)
                       : "st");
    }
  };
  for (unsigned i = 0; i != 4; ++i) {
    store_scaled(
        0x3c + 4 * i,
        std::uint64_t{(recording_word(output + 4) >> (7 + 2 * i)) & 3u}, third);
  }
  const auto address = reinterpret_cast<std::uintptr_t>(output);
  store_scaled(0x4c, static_cast<std::uint32_t>(recording_half(address) >> 14),
               third);
  store_scaled(0x50, (recording_half(address + 2) >> 12) & 3u, third);
  store_scaled(0x54,
               static_cast<std::uint32_t>(recording_half(address + 2) >> 14),
               third);
  store_scaled(0x58, std::uint64_t{recording_word(output + 0xc) & 0x3fu},
               fraction);
  store_scaled(0x5c, std::uint64_t{(recording_word(output + 0xc) >> 6) & 3u},
               third);
  store_scaled(0x60, std::uint64_t{(recording_word(output + 0xc) >> 8) & 3u},
               third);
  recording_word(output + 0x64) = 0;
}

// Server 00540140. Read the original packed words after publishing the model.
__declspec(noinline) void __fastcall
receive_record_controller_model_00540140(std::uint8_t *outer, void *,
                                         const void *) {
  const auto track = recording_word(cell(0x00c059da)); // 0055A200
  auto *payload = static_cast<const std::uint8_t *const volatile *>(
      _AddressOfReturnAddress())[1];
  if (recording_word(payload) != track)
    return;
  const auto session = recording_word(cell(0x00c05848)); // 00566D70
  const auto index =
      static_cast<std::int32_t>(recording_word(payload + 4) << 4) >> 4;
  if (static_cast<std::uint32_t>(index) != session)
    return;
  const auto row = recording_word(cell(0x00c0584c)); // 00566D80
  if (recording_word(payload + 4) >> 28 != row)
    return;

  payload += 8;
  std::uint32_t expanded[26];
  phase_four_provider_0054aef0(expanded, nullptr, payload);
  auto *const model = static_cast<std::uint8_t *>(
      model_render_record_00562a80(recording_word(expanded) & 0x7fu));
  auto *const packet = model + 0x1493; // 005928C0
  __movsd(reinterpret_cast<unsigned long *>(packet),
          reinterpret_cast<const unsigned long *>(expanded), 26);
  notify_render_damage_005928d0(model, 1);

  for (std::uint32_t offset = 0; offset != 12; offset += 4)
    recording_word(outer + 0x440 + offset) = recording_word(payload + offset);
  const auto last = recording_word(payload + 12);
  static_cast<volatile std::uint8_t *>(outer)[0x43f] = 0;
  recording_word(outer + 0x44c) = last;
}

// Initialized Server .data; 00582388 reads the same direction byte.
volatile std::uint8_t recorded_environment_forward_0074f197 = 1;

void __cdecl recording_callback_00582ba0(std::uint32_t,
                                         std::uint32_t step_bits) {
  recorded_environment_forward_0074f197 =
      compare_recording_step(step_bits) == core::X87Order::greater;
  recording_word(cell(0x00d763cc)) = 0;
}

void __cdecl recording_callback_00582be0(std::uint32_t, std::uint32_t size,
                                         void *payload,
                                         std::uint32_t step_bits) {
  const auto step = __builtin_bit_cast(float, step_bits);
  unsigned short status;
  __asm__ volatile("flds %2; fcomps %3; movb $1, %1; fnstsw %%ax"
                   : "=a"(status), "=m"(recorded_environment_forward_0074f197)
                   : "m"(step), "m"(recording_zero_006e9454)
                   : "st");
  if ((status & 0x4100u) != 0)
    recorded_environment_forward_0074f197 = 0;
  network::copy_recording_bytes(cell(0x00d68048), payload, size);
  recording_word(cell(0x00d763cc)) = size;
}

void __cdecl recording_callback_005ac920(std::uint32_t,
                                         std::uint32_t step_bits) {
  if (compare_recording_step(step_bits) == core::X87Order::less) {
    auto *snapshot = cell(0x00e70f30);
    for (unsigned index = 0; index != model_slots; ++index, snapshot += 0x68) {
      if (!recording_flag(0x00e724d4 + index))
        continue;
      auto *const output =
          reinterpret_cast<void *>(recording_model_at_005a9e70(index) + 0x1493);
      network::copy_recording_bytes(output, snapshot, 0x68);
    }
  }
  clear_recording_words(cell(0x00e724d4), 12);
}

void __cdecl recording_callback_005ac980(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  const auto address = reinterpret_cast<std::uintptr_t>(payload);
  const auto model =
      recording_model_at_005a9e70(model_word(address, 4) & 0x7fu);
  auto *const damage = reinterpret_cast<void *>(model + 0x1493);
  phase_four_provider_0054aef0(damage, nullptr, payload);

  const auto index = model_word(address, 4) & 0x7fu;
  if (!recording_flag(0x00e724d4 + index)) {
    network::copy_recording_bytes(cell(0x00e70f30 + index * 0x68u), damage,
                                  0x68);
    recording_flag(0x00e724d4 + (model_word(address, 4) & 0x7fu)) = 1;
  }
}

void __cdecl recording_callback_005861e0(std::uint32_t, std::uint32_t) {
  clear_recording_words(cell(0x00d76618), 8);
  auto &next_slot = recording_word(cell(0x00d76638));
  for (std::int32_t index = 0; index != 32; ++index) {
    if (recording_flag(0x00d76618 + index))
      continue;
    recording_flag(0x00d765f8 + index) = 0;
    if (static_cast<std::int32_t>(next_slot) > index)
      next_slot = index;
  }
}

void __cdecl recording_callback_00586220(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  const auto index = recording_word(payload) & 31u;
  recording_flag(0x00d765f8 + index) = 1;
  recording_flag(0x00d76618 + index) = 1;
  auto &next_slot = recording_word(cell(0x00d76638));
  auto cursor = next_slot;
  if (static_cast<std::int32_t>(cursor) >= static_cast<std::int32_t>(index)) {
    do {
      next_slot = ++cursor;
    } while (static_cast<std::int32_t>(cursor) < 32 &&
             recording_flag(0x00d765f8 + cursor));
  }

  const auto destination_index = recording_word(payload) & 31u;
  std::uintptr_t destination = 0;
  if (recording_flag(0x00d765f8 + destination_index)) {
    recording_flag(0x00d76618 + destination_index) = 1;
    destination = reinterpret_cast<std::uintptr_t>(
        cell(0x00d763f8 + 16u * destination_index));
  }
  // An aliased payload can make the second lookup fail; native still attempts
  // the copy.
  network::copy_recording_bytes(reinterpret_cast<void *>(destination), payload,
                                0x10);
}

// Server 005B4B80/90/A0 and 005B4BD0 initialize the same history used by the
// scene reset.
namespace {
constexpr auto *quad_history_00e8c200 = cell(0x00e8c200);
constexpr unsigned quad_history_mask = 0x3ff;
constexpr auto empty_quad_tick = 0x80000000u;
volatile std::uint32_t quad_latest_tick_00751318 = 0xffffffffu;
volatile std::uint32_t quad_previous_event_tick_00751324 = 0xffffffffu;

auto *quad_history_row(unsigned index) {
  return quad_history_00e8c200 + 8u + index * 0x23u;
}

// 005B4C60: invalidate the suffix, stopping at the first older signed
// timestamp.
void rewind_quad_history(std::uint32_t tick) {
  auto index = (recording_word(quad_history_00e8c200) - 1u) & quad_history_mask;
  while (static_cast<std::int32_t>(
             recording_word(quad_history_row(index) + 0x1f)) >=
         static_cast<std::int32_t>(tick)) {
    recording_word(quad_history_row(index) + 0x1f) = empty_quad_tick;
    index = (index - 1u) & quad_history_mask;
  }
  recording_word(quad_history_00e8c200) = (index + 1u) & quad_history_mask;
}

// 005B4C00: eight DWORDs, a WORD, then a BYTE, including on an overlapping
// input.
void append_quad_history(const std::uint8_t *input) {
  auto *const output = quad_history_row(recording_word(quad_history_00e8c200));
  network::copy_recording_bytes(output, input, 0x20);
  const auto dst = reinterpret_cast<std::uintptr_t>(output);
  const auto src = reinterpret_cast<std::uintptr_t>(input);
  recording_half(dst + 0x20) = recording_half(src + 0x20);
  recording_byte(dst + 0x22) = recording_byte(src + 0x22);

  const auto next =
      (recording_word(quad_history_00e8c200) + 1u) & quad_history_mask;
  const auto oldest = recording_word(quad_history_00e8c200 + 4);
  recording_word(quad_history_00e8c200) = next;
  if (next == oldest)
    recording_word(quad_history_00e8c200 + 4) =
        (oldest + 1u) & quad_history_mask;
  recording_word(quad_history_row(next) + 0x1f) = empty_quad_tick;
}

void invalidate_quad_history() {
  for (unsigned index = 0; index <= quad_history_mask; ++index)
    recording_word(quad_history_row(index) + 0x1f) = empty_quad_tick;
}
} // namespace

void __cdecl initialize_recording_quad_history_005b4b80() {
  invalidate_quad_history();
  recording_word(quad_history_00e8c200) = 0;
  recording_word(quad_history_00e8c200 + 4) = 0;
  invalidate_quad_history();
}

void __cdecl recording_callback_005b5270(std::uint32_t, std::uint32_t size,
                                         void *payload,
                                         std::uint32_t step_bits) {
  if (!payload || (size - 4u) % 0x23u != 0)
    return;
  const auto count = (size - 4u) / 0x23u;
  const auto step = __builtin_bit_cast(float, step_bits);
  std::uint32_t tick;
  unsigned short status;
  __asm__ volatile("flds %3; fcomps %4; movl (%2), %0; fnstsw %%ax"
                   : "=r"(tick), "=a"(status)
                   : "r"(payload), "m"(step), "m"(recording_zero_006e9454)
                   : "st", "memory");
  if ((status & 0x0500u) == 0x0100u) {
    const auto previous = quad_previous_event_tick_00751324;
    recording_word(cell(0x00eaa238)) = previous;
    rewind_quad_history(previous + 1u);
  } else {
    recording_word(cell(0x00eaa238)) = tick;
    rewind_quad_history(tick);
    auto *row = static_cast<const std::uint8_t *>(payload) + 4;
    for (unsigned i = 0; i != count; ++i, row += 0x23)
      append_quad_history(row);
  }
  quad_previous_event_tick_00751324 = tick;
  quad_latest_tick_00751318 = tick;
}

namespace {
constexpr auto *recorded_sound_pool_00bf7dd8 = cell(0x00bf7dd8);
constexpr std::uint32_t stationary_sound_velocity_006f4a98[3]{};

// The Server CRT registers this single-RET exit entry even though it has no
// work.
void __cdecl finish_recorded_sound_pool_00556f00() {}

void __cdecl release_recorded_sound_00557040(void *node) {
  auto *const bytes = static_cast<std::uint8_t *>(node);
  const auto finish = recording_word(bytes + 0x58);
  if (finish)
    reinterpret_cast<void(__cdecl *)()>(finish)();
  recording_word(node) = recording_word(recorded_sound_pool_00bf7dd8);
  recording_word(recorded_sound_pool_00bf7dd8) =
      reinterpret_cast<std::uintptr_t>(node);
}
} // namespace

void __cdecl cpp_initializer_00556e90() {
  auto *const pool = recorded_sound_pool_00bf7dd8;
  auto slot = reinterpret_cast<std::uintptr_t>(pool + 0x10);
  const auto end = slot + 25u * 0x5cu;
  unsigned stride = 0x5c;
  recording_word(pool + 4) = slot;
  recording_word(pool + 8) = 25u * stride;
  recording_word(pool + 0xc) = stride;
  do {
    recording_word(reinterpret_cast<void *>(slot)) = slot + stride;
    stride = recording_word(pool + 0xc);
    slot += stride;
  } while (slot < end);
  recording_word(reinterpret_cast<void *>(slot - stride)) = 0;
  recording_word(pool) = recording_word(pool + 4);
  register_exit_006c4a50(finish_recorded_sound_pool_00556f00);
}

// 00556F90. Native passes the incoming position slot as the temporary voice
// holder.
__declspec(noinline) std::uint32_t __cdecl play_recorded_sound_00556f90(
    std::uint32_t, const void *, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
  const auto slot = recording_word(recorded_sound_pool_00bf7dd8);
  if (!slot)
    return 0;
  auto *const node = reinterpret_cast<std::uint8_t *>(slot);
  recording_word(recorded_sound_pool_00bf7dd8) = recording_word(node);
  auto *const homes = reinterpret_cast<std::uint32_t *>(
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8);
  const auto position = recording_word(homes + 1);
  if (position) {
    write_track_position_005f53e0(node,
                                  reinterpret_cast<const void *>(position));
    core::write_track_velocity_005f59f0(
        node, stationary_sound_velocity_006f4a98); // Server 005F5500.
  }

  const auto finish = recording_word(homes + 8);
  const auto looping = recording_word(homes + 9);
  recording_word(node + 0x58) = finish;
  const auto bus = recording_word(homes + 5);
  const auto gain = recording_word(homes + 4);
  const auto flags = recording_word(homes + 3);
  const auto group = recording_word(homes + 2);
  const auto resource = recording_word(homes);
  auto **const holder = reinterpret_cast<void **>(homes + 1);
  construct_replay_voice_004ecbe0(
      holder, nullptr, resource, position ? slot : 0, group, flags, gain, bus,
      looping,
      reinterpret_cast<std::uintptr_t>(&release_recorded_sound_00557040), slot,
      0);
  const auto voice = recording_word(holder);
  if (voice) {
    const auto output = recording_word(homes + 6);
    const auto channel = recording_word(homes + 7);
    recording_word(reinterpret_cast<void *>(voice + 0x34)) = output;
    const auto current = recording_word(holder);
    recording_word(reinterpret_cast<void *>(current + 0x38)) = channel;
  }
  release_replay_voice_holder_004ecc70(holder);
  return voice != 0;
}

void __cdecl recording_callback_00557260(std::uint32_t, std::uint32_t count,
                                         void *payload, std::uint32_t) {
  if (static_cast<std::int32_t>(count) <= 0 || !payload)
    return;
  const auto *const packet = static_cast<const std::uint8_t *>(payload);
  const auto *const position = recording_word(packet) ||
                                       recording_word(packet + 4) ||
                                       recording_word(packet + 8)
                                   ? packet
                                   : nullptr;
  const auto gain = recording_word(packet + 0xc);
  const auto index = recording_word(packet + 0x10);
  const auto table = reinterpret_cast<std::uintptr_t>(sound_resources_00d8b3c8);
  const auto resource =
      recording_word(reinterpret_cast<const void *>(table + index * 4u));
  play_recorded_sound_00556f90(resource, position, 2, 0, gain, 6, 0, 0, 0, 1);
}

namespace {
constexpr auto *live_recorded_frame_rows_00bce8d8 = cell(0x00bce8d8);
constexpr auto *model_recorded_frame_rows_00bceb18 = cell(0x00bceb18);
constexpr unsigned recorded_frame_row_stride = 0x34;
constexpr float recorded_frame_half_turn = 0x1.921fb6p+1f;
constexpr float recorded_frame_turn = 0x1.921fb6p+2f;

volatile float &recorded_frame_float(const void *address) {
  return *static_cast<volatile float *>(const_cast<void *>(address));
}

std::uint32_t round_recorded_frame_word(long double value) {
  float result;
  core::binding_store_float(&result, value);
  return __builtin_bit_cast(std::uint32_t, result);
}

std::int32_t recorded_frame_signed_field(std::uint32_t word, unsigned first,
                                         unsigned width) {
  return static_cast<std::int32_t>(word << (32u - first - width)) >>
         (32u - width);
}

std::uint32_t wrap_recorded_frame_angle(long double angle) {
  float rounded;
  unsigned short status;
  __asm__ volatile("fcoms %3; fsts %0; fnstsw %%ax"
                   : "=m"(rounded), "=a"(status)
                   : "t"(angle), "m"(recorded_frame_turn));
  if ((status & 0x100u) == 0) {
    do {
      angle = core::binding_subtract_float(angle, recorded_frame_turn);
    } while ((static_cast<unsigned>(
                  core::binding_compare_float(angle, recorded_frame_turn)) &
              0x100u) == 0);
    core::binding_copy_float(&rounded, angle);
  }
  if (core::binding_compare_float(angle, recording_zero_006e9454) ==
      core::X87Order::less) {
    do {
      angle = core::binding_add_float(angle, recorded_frame_turn);
    } while (core::binding_compare_float(angle, recording_zero_006e9454) ==
             core::X87Order::less);
    core::binding_store_float(&rounded, angle);
  }
  return __builtin_bit_cast(std::uint32_t, rounded);
}

// 005238F0. The packet and frame may alias the row; keep native field order.
__declspec(noinline) void __cdecl
set_recorded_frame_row_005238f0(std::uint8_t *row, const std::uint8_t *packet,
                                const std::uint32_t *frame, std::uint32_t,
                                std::uint32_t, std::uint32_t, std::uint32_t,
                                std::uint32_t, std::uint32_t, std::uint32_t) {
  auto *const homes = reinterpret_cast<std::uint32_t *>(
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8);
  recording_word(row) = 0;
  if (!packet || !frame)
    return;

  const auto selector = recording_word(homes + 9);
  const auto mask = 1u << (selector & 31u);
  const auto flags = recording_word(packet + 8);
  recording_word(row) = 1;
  if ((flags >> 20) & mask)
    recording_word(row) = 3;
  if (recording_word(packet + 4) & 0x10000000u)
    recording_word(row) |= 4u;
  for (unsigned i = 0; i != 3; ++i)
    recording_word(row + 4 + 4 * i) = recording_word(frame + i);
  recording_word(row + 0x10) = recording_word(homes + 3);
  for (unsigned i = 0; i != 3; ++i)
    recording_word(row + 0x14 + 4 * i) = recording_word(frame + 9 + i);
  recording_word(row + 0x20) = recording_word(homes + 7);
  recording_word(row + 0x24) = recording_word(homes + 8);
  const auto model = recording_word(packet + 8) & 0xffu;
  recording_word(row + 0x30) = selector;
  recording_word(row + 0x2c) = model;
  recording_word(row + 0x28) = 0;
  if (recording_word(packet + 0xc) & mask & 0xfffu)
    recording_word(row + 0x28) = 1;
  if ((recording_word(packet + 0xc) >> 12) & mask & 0xfffu)
    recording_word(row + 0x28) |= 2u;

  // The comparison flags also distinguish unordered inputs. Keep the heading
  // and inverse weight on the x87 stack, and round only the native stores.
  __asm__ volatile(
      "flds 28(%[args]); fcomps %[zero]; fnstsw %%ax; testb $0x41, %%ah; jnz "
      "5f;"
      "fld1; fsubs 28(%[args]);"
      "fld %%st(0); fmuls 4(%[row]); flds 16(%[args]); fmuls 28(%[args]);"
      "faddp; fstps 4(%[row]);"
      "fld %%st(0); fmuls 8(%[row]); flds 20(%[args]); fmuls 28(%[args]);"
      "faddp; fstps 8(%[row]);"
      "flds 12(%[args]); fsubs %[half]; fstps (%[args]);"
      "flds 24(%[args]); fcoms (%[args]); fnstsw %%ax; testb $5, %%ah; jp 2f;"
      "flds (%[args]);"
      "1: fxch %%st(1); fadds %[turn]; fxch %%st(1);"
      "fld %%st(1); fcomp %%st(1); fnstsw %%ax; testb $5, %%ah; jnp 1b;"
      "fstp %%st(0);"
      "2: flds 12(%[args]); fadds %[half];"
      "3: fld %%st(1); fcomp %%st(1); fnstsw %%ax; testb $0x41, %%ah; jnz 4f;"
      "fxch %%st(1); fsubs %[turn]; fxch %%st(1); jmp 3b;"
      "4: fstp %%st(0); fxch %%st(1); fmuls 12(%[args]);"
      "fxch %%st(1); fmuls 28(%[args]); faddp; fstps 16(%[row]);"
      "5:"
      :
      : [args] "r"(homes), [row] "r"(row), [zero] "m"(recording_zero_006e9454),
        [half] "m"(recorded_frame_half_turn), [turn] "m"(recorded_frame_turn)
      : "eax", "cc", "memory", "st", "st(1)", "st(2)", "st(3)");
}
} // namespace

void __cdecl recording_callback_00524950(std::uint32_t, std::uint32_t) {
  auto *row = live_recorded_frame_rows_00bce8d8;
  for (std::int32_t i = 0; i < nr::physics::track_model_group_count_0040ecf0();
       ++i, row += recorded_frame_row_stride)
    set_recorded_frame_row_005238f0(row, nullptr, nullptr, 0, 0, 0, 0, 0, 0, i);
  row = model_recorded_frame_rows_00bceb18;
  do {
    for (unsigned i = 0; i != 2; ++i, row += recorded_frame_row_stride) {
      const auto selector =
          recording_word(auxiliary_group_selectors_0074aac0 + i);
      set_recorded_frame_row_005238f0(row, nullptr, nullptr, 0, 0, 0, 0, 0, 0,
                                      selector);
    }
  } while (row != cell(0x00bcfe98));
}

void __cdecl recording_callback_005249d0(std::uint32_t, std::uint32_t size,
                                         void *payload, std::uint32_t) {
  if (size < 0x10)
    return;
  const auto *const packet = static_cast<const std::uint8_t *>(payload);
  const auto lateral_bits = recording_word(packet + 4);
  const auto distance_bits = recording_word(packet);
  const auto lateral = round_recorded_frame_word(
      recorded_frame_signed_field(lateral_bits, 0, 17) * 0x1p-8L);
  const auto distance =
      round_recorded_frame_word(((distance_bits >> 2) & 0x1ffffffu) * 0x1p-9L);
  std::uint32_t frame[0x58 / 4];
  // Native leaves the frame's incoming cache hint as the caller's stack word.
  __asm__ volatile("" : "=m"(frame[0x54 / 4]));
  calculate_track_range_frame_005f5470(
      reinterpret_cast<TrackRangeFrame *>(frame), distance, lateral, 0);

  const auto angle_bits = recording_word(packet + 4);
  const auto kind = recording_word(packet) & 3u;
  const auto base_angle =
      round_recorded_frame_word(((angle_bits >> 17) & 0x7ffu) * 0x1.921fb6p-9L);
  if (kind == 3)
    return;

  const auto *cursor = packet;
  std::uint32_t x = 0, y = 0, angle = 0;
  if (kind == 1) {
    cursor += 0x14;
  } else if (kind == 2) {
    const auto position = recording_word(packet + 0x10);
    const auto heading = recording_word(packet + 0x14);
    cursor += 0x18;
    x = round_recorded_frame_word(core::binding_add_float(
        recorded_frame_signed_field(position, 12, 9) * 0x1p-6L,
        recorded_frame_float(frame)));
    y = round_recorded_frame_word(core::binding_add_float(
        recorded_frame_signed_field(position, 21, 9) * 0x1p-6L,
        recorded_frame_float(frame + 1)));
    angle = wrap_recorded_frame_angle(core::binding_add_float(
        recorded_frame_signed_field(heading, 0, 10) * 0x1.921fb6p-10L,
        recorded_frame_float(&base_angle)));
  }

  const auto selected = selected_recording_model_0055a610();
  const bool live = (recording_word(packet + 8) & 0xffu) == selected;
  if (live && nr::physics::track_model_group_count_0040ecf0() <= 0)
    return;
  unsigned group = 0;
  do {
    const auto selector =
        live ? group
             : recording_word(auxiliary_group_selectors_0074aac0 + group);
    const auto mask = (1u << (selector & 31u)) & 0xfffu;
    const bool changed =
        kind != 0 && (recording_word(packet + 0x10) & mask) != 0;
    const auto early_record =
        kind == 2 && changed ? recording_word(cursor) : 0u;
    const auto modes = recording_word(packet + 8);
    const bool base_pose = ((modes >> 8) & mask) != 0;
    auto *const row =
        live ? live_recorded_frame_rows_00bce8d8 +
                   group * recorded_frame_row_stride
             : model_recorded_frame_rows_00bceb18 +
                   (2u * (modes & 0xffu) + group) * recorded_frame_row_stride;
    if (changed && (kind == 2 || base_pose)) {
      const auto record = kind == 2 ? early_record : recording_word(cursor);
      const auto magnitude =
          round_recorded_frame_word((record & 0xffffu) * 10.0L);
      if (base_pose) {
        set_recorded_frame_row_005238f0(row, packet, frame, base_angle, 0, 0, 0,
                                        0, magnitude, selector);
      } else {
        const auto blend = round_recorded_frame_word(
            recording_byte(reinterpret_cast<std::uintptr_t>(cursor + 2)) *
            0x1.010102p-8L);
        set_recorded_frame_row_005238f0(row, packet, frame, base_angle, x, y,
                                        angle, blend, magnitude, selector);
      }
      cursor += 4;
    } else if (base_pose) {
      set_recorded_frame_row_005238f0(row, packet, frame, base_angle, 0, 0, 0,
                                      0, 0, selector);
    }
    ++group;
  } while (live ? static_cast<std::int32_t>(group) <
                      nr::physics::track_model_group_count_0040ecf0()
                : group != 2);
}

namespace {

using RecordingStepCallback = RecordingCallback<std::uint32_t>;
using RecordingEventCallback =
    RecordingCallback<std::uint32_t, void *, std::uint32_t>;

// 005AAD60 and 005AAE40 always write all three step columns.
void register_recording_steps_005aad60(unsigned kind,
                                       RecordingStepCallback begin,
                                       RecordingEventCallback event,
                                       RecordingStepCallback end = nullptr) {
  auto *const row = recording_handler_table_00e6eb28 + kind * 36u;
  recording_word(row + 20) = reinterpret_cast<std::uintptr_t>(begin);
  recording_word(row + 24) = reinterpret_cast<std::uintptr_t>(event);
  recording_word(row + 28) = reinterpret_cast<std::uintptr_t>(end);
}

void register_recording_event_005aae40(unsigned kind,
                                       RecordingEventCallback event) {
  register_recording_steps_005aad60(kind, nullptr, event);
}

// Both native entries consist of a single RET.
__declspec(noinline) void __cdecl
default_recording_event_005aad30(std::uint32_t, std::uint32_t, void *,
                                 std::uint32_t) {}
__declspec(noinline) void __cdecl reset_effect_handler_00508310(std::uint32_t) {
}

void __cdecl recording_callback_005aaff0(std::uint32_t) {
  recording_flag(0x00e72508) = 0;
}
void __cdecl recording_callback_005abb80(std::uint32_t) {
  recording_flag(0x00e72509) = 0;
}

namespace {
__forceinline const volatile float &replay_model_float(std::uintptr_t base,
                                                       unsigned offset = 0) {
  return *reinterpret_cast<const volatile float *>(base + offset);
}

__forceinline void store_replay_model_float(std::uintptr_t base,
                                            unsigned offset,
                                            long double value) {
  core::binding_store_float(reinterpret_cast<void *>(base + offset), value);
}

constexpr std::int32_t signed_replay_field(std::uint32_t word, unsigned shift,
                                           unsigned width) {
  return static_cast<std::int32_t>(word << (32u - shift - width)) >>
         (32u - width);
}

// 005F5870: project the planar direction onto the supplied surface normal.
__declspec(noinline) void __cdecl
replay_direction_angles_005f5870(float *yaw, float *pitch, float *roll,
                                 float *direction, std::uintptr_t normal) {
  const auto n = [normal](unsigned i) {
    return core::binding_load_float(replay_model_float(normal, i * 4u));
  };
  if (core::binding_compare_float(n(2), recording_zero_006e9454) ==
      core::X87Order::equal) {
    direction[2] = 0.0f;
    *yaw = 0.0f;
    *pitch = 0.0f;
    *roll = 0.0f;
    return;
  }
  const auto xz =
      core::binding_multiply_float(direction[0], replay_model_float(normal));
  const auto yz = core::binding_multiply_float(n(1), direction[1]);
  core::binding_store_float(
      direction + 2,
      -core::binding_divide_float(xz + yz, replay_model_float(normal, 8)));
  normalize_track_vector_005f6580(direction);
  const auto cross_z = core::binding_multiply_float(n(0), direction[1]) -
                       core::binding_multiply_float(n(1), direction[0]);
  const auto cross_x = core::binding_multiply_float(
                           direction[2], replay_model_float(normal, 4)) -
                       core::binding_multiply_float(n(1), direction[2]);
  const auto cross_y =
      core::binding_multiply_float(direction[0],
                                   replay_model_float(normal, 8)) -
      core::binding_multiply_float(direction[2], replay_model_float(normal));
  const float matrix[9]{
      direction[0], static_cast<float>(cross_x), static_cast<float>(n(0)),
      direction[1], static_cast<float>(cross_y), static_cast<float>(n(1)),
      direction[2], static_cast<float>(cross_z), static_cast<float>(n(2)),
  };
  extract_track_frame_angles_005f6fd0(yaw, pitch, roll, matrix);
}

// 0059F5E0, native ECX plus four words. Keep the asymmetric binary32 spills
// in the velocity differences, hemisphere test, and quaternion derivative.
__declspec(noinline) std::uint32_t __thiscall
predict_replay_auxiliary_0059f5e0(void *receiver, std::int32_t difference,
                                  std::uint32_t *frame, std::uint32_t rate_bits,
                                  std::uint32_t pitch_from_direction) {
  const auto auxiliary = reinterpret_cast<std::uintptr_t>(receiver);
  const auto sample = reinterpret_cast<std::uintptr_t>(frame);
  const auto aux = [auxiliary](unsigned offset)->const volatile float & {
    return replay_model_float(auxiliary, offset);
  };
  const auto next = [sample](unsigned offset)->const volatile float & {
    return replay_model_float(sample, offset);
  };
  constexpr float half = 0.5f, one = 1.0f, three_quarters = 0.75f;
  const auto dx = core::binding_subtract_float(next(0), aux(4));
  const auto dy = core::binding_subtract_float(next(4), aux(8));
  const volatile float dz =
      static_cast<float>(core::binding_subtract_float(next(8), aux(0xc)));
  const volatile float ticks = static_cast<float>(difference);
  const volatile float rate = static_cast<float>(
      core::binding_divide_float(record_float_from_bits(rate_bits), ticks));
  volatile float velocity[3]{
      static_cast<float>(core::binding_multiply_float(dx, rate)),
      static_cast<float>(core::binding_multiply_float(dy, rate)),
      static_cast<float>(core::binding_multiply_float(dz, rate)),
  };

  if (static_cast<std::uint8_t>(pitch_from_direction)) {
    float direction[3];
    if (recording_byte(auxiliary + 0x324) & 4u) {
      constexpr float numerator = __builtin_bit_cast(float, 0x3dd4fdf4u);
      constexpr float denominator = __builtin_bit_cast(float, 0x4148b439u);
      const auto z = core::binding_multiply_float(velocity[2], velocity[2]);
      const auto y = core::binding_multiply_float(velocity[1], velocity[1]);
      const auto x = core::binding_multiply_float(velocity[0], velocity[0]);
      const auto length =
          core::binding_multiply_float(__builtin_sqrtl((z + y) + x), numerator);
      const auto scale = core::binding_multiply_float(
          replay_model_float(
              reinterpret_cast<std::uintptr_t>(cell(0x00b8e2c8))),
          denominator);
      const auto weight = length / scale;
      direction[0] = static_cast<float>(core::binding_add_float(
          core::binding_multiply_float(weight, aux(0xb4)), velocity[0]));
      direction[1] = static_cast<float>(core::binding_add_float(
          core::binding_multiply_float(weight, aux(0xb8)), velocity[1]));
    } else {
      direction[0] = velocity[0];
      direction[1] = velocity[1];
    }
    float yaw, pitch, roll;
    replay_direction_angles_005f5870(&yaw, &pitch, &roll, direction,
                                     sample + 0x24);
    write_track_angles_005f55a0(frame, record_float_bits(yaw),
                                record_float_bits(pitch),
                                record_float_bits(roll));
  }

  if (recording_byte(auxiliary + 0x324) & 2u) {
    volatile float d[3];
    for (unsigned i = 0; i != 3; ++i)
      d[i] = static_cast<float>(
          core::binding_subtract_float(next(0x7c + 4 * i), aux(0x80 + 4 * i)));
    auto dw = core::binding_subtract_float(next(0x88), aux(0x8c));
    const auto z = core::binding_multiply_float(d[2], d[2]);
    const auto y = core::binding_multiply_float(d[1], d[1]);
    const auto x = core::binding_multiply_float(d[0], d[0]);
    const auto norm = ((z + y) + x) + dw * dw;
    if ((static_cast<unsigned>(core::binding_compare_float(norm, one)) &
         0x100u) == 0) {
      for (unsigned i = 0; i != 3; ++i)
        d[i] = static_cast<float>(
            core::binding_add_float(next(0x7c + 4 * i), aux(0x80 + 4 * i)));
      dw = core::binding_add_float(aux(0x8c), next(0x88));
    }

    const auto w = core::binding_load_float(next(0x88));
    const volatile float ux =
        static_cast<float>(core::binding_multiply_float(w, d[0]));
    const volatile float uy =
        static_cast<float>(core::binding_multiply_float(w, d[1]));
    const volatile float uz =
        static_cast<float>(core::binding_multiply_float(w, d[2]));
    const volatile float vx =
        static_cast<float>(core::binding_multiply_float(dw, next(0x7c)));
    const volatile float vy =
        static_cast<float>(core::binding_multiply_float(dw, next(0x80)));
    const auto vz = core::binding_multiply_float(dw, next(0x84));
    const auto wx = core::binding_subtract_float(ux, vx);
    const volatile float wy =
        static_cast<float>(core::binding_subtract_float(uy, vy));
    const volatile float wz =
        static_cast<float>(core::binding_load_float(uz) - vz);
    const auto cross_z = core::binding_multiply_float(d[1], next(0x7c)) -
                         core::binding_multiply_float(d[0], next(0x80));
    const volatile float cz = static_cast<float>(cross_z);
    const auto cross_x = core::binding_multiply_float(d[2], next(0x80)) -
                         core::binding_multiply_float(d[1], next(0x84));
    const volatile float cy =
        static_cast<float>(core::binding_multiply_float(d[0], next(0x84)) -
                           core::binding_multiply_float(d[2], next(0x7c)));
    const auto first = wx - cross_x;
    const auto second = core::binding_subtract_float(wy, cy);
    const volatile float third =
        static_cast<float>(core::binding_subtract_float(wz, cz));
    const auto twice_rate =
        core::binding_load_float(rate) + core::binding_load_float(rate);
    const volatile float rounded_rate = static_cast<float>(twice_rate);
    volatile float angular[3]{
        static_cast<float>(twice_rate * first),
        static_cast<float>(core::binding_multiply_float(second, rounded_rate)),
        static_cast<float>(core::binding_multiply_float(third, rounded_rate)),
    };

    volatile float old_velocity[3];
    for (unsigned i = 0; i != 3; ++i)
      old_velocity[i] = static_cast<float>(
          core::binding_multiply_float(aux(0x9c + 4 * i), half));
    for (auto &value : velocity)
      value = static_cast<float>(core::binding_multiply_float(value, half));
    for (unsigned i = 0; i != 3; ++i)
      velocity[i] = static_cast<float>(
          core::binding_add_float(velocity[i], old_velocity[i]));
    const auto tick_weight =
        core::binding_multiply_float(ticks, three_quarters);
    const auto previous_weight = core::binding_multiply_float(aux(0xc4), half);
    const bool blend = (recording_byte(auxiliary + 0x324) & 4u) != 0;
    store_replay_model_float(auxiliary, 0xc4, tick_weight + previous_weight);

    const auto ax = core::binding_subtract_float(velocity[0], aux(0x9c));
    const auto ay = core::binding_subtract_float(velocity[1], aux(0xa0));
    const volatile float az = static_cast<float>(
        core::binding_subtract_float(velocity[2], aux(0xa4)));
    volatile float acceleration[2]{
        static_cast<float>(core::binding_multiply_float(ax, rate)),
        static_cast<float>(core::binding_multiply_float(ay, rate)),
    };
    auto final_z = core::binding_multiply_float(az, rate);
    if (blend) {
      volatile float previous[3];
      for (unsigned i = 0; i != 3; ++i)
        previous[i] = static_cast<float>(
            core::binding_multiply_float(aux(0xb4 + 4 * i), half));
      for (auto &value : acceleration)
        value = static_cast<float>(core::binding_multiply_float(value, half));
      const volatile float z_half =
          static_cast<float>(core::binding_multiply_float(final_z, half));
      for (unsigned i = 0; i != 2; ++i)
        acceleration[i] = static_cast<float>(
            core::binding_add_float(acceleration[i], previous[i]));
      const volatile float z_average =
          static_cast<float>(core::binding_add_float(z_half, previous[2]));
      for (unsigned i = 0; i != 3; ++i)
        previous[i] = static_cast<float>(
            core::binding_multiply_float(aux(0xa8 + 4 * i), half));
      for (auto &value : angular)
        value = static_cast<float>(core::binding_multiply_float(value, half));
      for (unsigned i = 0; i != 3; ++i)
        angular[i] = static_cast<float>(
            core::binding_add_float(angular[i], previous[i]));
      final_z = core::binding_load_float(z_average);
    }
    store_replay_model_float(auxiliary, 0xbc, final_z);
    model_word(auxiliary, 0xb4) = record_float_bits(acceleration[0]);
    model_word(auxiliary, 0xb8) = record_float_bits(acceleration[1]);
    for (unsigned i = 0; i != 3; ++i)
      model_word(auxiliary, 0xa8 + 4 * i) = record_float_bits(angular[i]);
    model_word(auxiliary, 0x324) |= 4u;
  } else {
    const auto interval = core::binding_multiply_float(ticks, half);
    model_word(auxiliary, 0xa8) = 0;
    model_word(auxiliary, 0xac) = 0;
    model_word(auxiliary, 0xb0) = 0;
    store_replay_model_float(auxiliary, 0xc4, interval);
  }
  for (unsigned i = 0; i != 3; ++i)
    model_word(auxiliary, 0x9c + 4 * i) = record_float_bits(velocity[i]);
  const auto flags = model_word(auxiliary, 0x324) | 2u;
  model_word(auxiliary, 0x324) = flags;
  return flags;
}

// Both acceptance entries call slot +4 and then clear the interpolation state.
__forceinline void reset_replay_auxiliary_mode(std::uintptr_t row,
                                               std::uint32_t index) {
  using Callback = void(__thiscall *)(void *, std::uint32_t);
  auto *const receiver = reinterpret_cast<void *>(row);
  reinterpret_cast<Callback>(model_word(model_word(row, 0), 4))(receiver,
                                                                index);
  reset_model_aux_0059f5a0(receiver);
}

__forceinline void
prepare_replay_auxiliary_sample(std::uintptr_t row, std::uint32_t *frame,
                                std::uint32_t tick, std::uint32_t previous,
                                const volatile std::uint32_t *rate_home) {
  const auto difference = difference10_005ce6a0(tick, previous);
  model_word(row, 0x320) = static_cast<std::uint32_t>(difference);
  if (difference != 0) {
    auto *const receiver = reinterpret_cast<void *>(row);
    if (difference >= -36 && difference <= 36)
      predict_replay_auxiliary_0059f5e0(receiver, difference, frame, *rate_home,
                                        0);
    else
      reset_model_aux_0059f5a0(receiver);
  }
}

__forceinline void copy_replay_auxiliary_sample(std::uintptr_t row,
                                                const std::uint32_t *frame) {
  for (unsigned i = 0; i != 38; ++i)
    model_word(row, 4 + 4 * i) = recording_word(frame + i);
}

__forceinline long double replay_auxiliary_offset(std::uintptr_t row) {
  const auto delta = core::binding_subtract_float(
      replay_model_float(row, 0xc), replay_model_float(row, 0x24));
  return core::binding_multiply_float(delta, replay_model_float(row, 0x30));
}

__forceinline std::uint32_t replay_short_tick(std::uintptr_t packet) {
  return (recording_half(packet) >> 1u) & 0x3ffu;
}

// 0059FB40: retain the fresh mode/index/tick reads after frame and virtual
// calls. The two acceptance callbacks must use their declared ABI: a direct
// local call can omit arguments that are read only through
// __builtin_frame_address.
__declspec(noinline) std::uint32_t __thiscall
decode_replay_auxiliary_0059fb40(void *receiver, const void *packet_bytes,
                                 std::uint32_t) {
  const auto *const rate_home =
      reinterpret_cast<const volatile std::uint32_t *>(
          static_cast<const std::uint8_t *>(__builtin_frame_address(0)) + 12);
  const auto packet = reinterpret_cast<std::uintptr_t>(packet_bytes);
  const auto row = reinterpret_cast<std::uintptr_t>(receiver);
  float distance, lateral, height, heading, pitch, roll;
  std::uint32_t frame[38];
  __asm__ volatile(
      ""
      : "=m"(frame)); // Ambient words in the native stack frame are copied too.
  unpack_recorded_short_model_005a27d0(&distance, &lateral, &height, &heading,
                                       &pitch, &roll, packet);
  const auto background = in_background_005f8380();
  const auto index = recording_byte(packet + 7u) & 0x7fu;
  const auto model =
      background
          ? reinterpret_cast<std::uintptr_t>(
                model_render_record_00562a80(index))
          : reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
                index * 0x2214u;
  const auto state = model_word(model, 0x5ae);
  recording_word(frame + 0x54 / 4) = state ? model_word(state, 0x54) : 0;
  calculate_track_range_frame_005f5470(
      reinterpret_cast<TrackRangeFrame *>(frame), record_float_bits(distance),
      record_float_bits(lateral), record_float_bits(height));
  write_track_angles_005f55a0(frame, record_float_bits(heading),
                              record_float_bits(pitch),
                              record_float_bits(roll));
  const auto mode = 0u - ((model_word(packet, 8) >> 20u) & 1u);
  if (model_word(row, 0x328) != mode)
    reset_replay_auxiliary_mode(row, recording_byte(packet + 7) & 0x7fu);
  if (recording_byte(row + 0x324) & 1u) {
    const auto tick = replay_short_tick(packet);
    const auto previous = model_word(row, 0x314);
    prepare_replay_auxiliary_sample(row, frame, tick, previous, rate_home);
  }
  copy_replay_auxiliary_sample(row, frame);
  store_replay_model_float(row, 0xc0, replay_auxiliary_offset(row));
  const auto tick = replay_short_tick(packet);
  model_word(row, 0x314) = tick;
  const auto oldest = count10_005ce6c0(tick - 36u);
  const auto flags = model_word(row, 0x324);
  model_word(row, 0x318) = oldest;
  model_word(row, 0x324) = flags | 1u;
  const auto final_mode = 0u - ((model_word(packet, 8) >> 20u) & 1u);
  model_word(row, 0x328) = final_mode;
  return final_mode;
}

// 0059FCF0: the pushed index is for the mode callback; the tick is separate.
__declspec(noinline) std::uint32_t __thiscall
accept_replay_auxiliary_0059fcf0(void *receiver, std::uint32_t, std::uint32_t *,
                                 std::uint32_t, std::uint32_t, std::uint32_t) {
  const auto *const homes = reinterpret_cast<const volatile std::uint32_t *>(
      static_cast<const std::uint8_t *>(__builtin_frame_address(0)) + 8);
  const auto row = reinterpret_cast<std::uintptr_t>(receiver);
  const auto initial_mode = homes[4];
  if (model_word(row, 0x328) != initial_mode)
    reset_replay_auxiliary_mode(row, homes[0]);
  const auto flags = recording_byte(row + 0x324);
  const auto frame = reinterpret_cast<std::uint32_t *>(homes[1]);
  const auto tick = homes[2];
  if (flags & 1u) {
    const auto previous = model_word(row, 0x314);
    prepare_replay_auxiliary_sample(row, frame, tick, previous, homes + 3);
  }
  copy_replay_auxiliary_sample(row, frame);
  const auto offset = replay_auxiliary_offset(row);
  model_word(row, 0x314) = tick;
  store_replay_model_float(row, 0xc0, offset);
  model_word(row, 0x318) = count10_005ce6c0(tick - 36u);
  model_word(row, 0x324) |= 1u;
  const auto mode = homes[4];
  model_word(row, 0x328) = mode;
  return mode;
}

// 005A01D8..005A01F7 / 005A0012..005A0024: the flag read precedes the x87
// store.
__forceinline std::uint8_t
copy_received_auxiliary_frame(std::uintptr_t row, const std::uint32_t *frame) {
  auto *destination = reinterpret_cast<std::uint32_t *>(row + 4);
  unsigned count = 38;
  __asm__ volatile("rep movsl"
                   : "+D"(destination), "+S"(frame), "+c"(count)
                   :
                   : "memory");
  std::uint8_t flags;
  __asm__ volatile("flds 0xc(%1); fsubs 0x24(%1); fmuls 0x30(%1); movb "
                   "0x324(%1), %0; fstps 0xc0(%1)"
                   : "=&q"(flags)
                   : "r"(row)
                   : "st", "memory");
  return flags;
}

// 005A0207..005A0249 / 005A0033..005A0074: retain a wrapped window no older
// than 36 ticks.
__forceinline std::uint32_t
update_received_auxiliary_window(std::uintptr_t row, std::uint32_t tick,
                                 std::uint8_t flags,
                                 std::uint32_t accepted_flags) {
  model_word(row, 0x314) = tick;
  std::int32_t difference;
  std::uint32_t result;
  if (!(flags & 0x10u) ||
      (difference = difference10_005ce6a0(tick, model_word(row, 0x318))) > 36) {
    result = count10_005ce6c0(model_word(row, 0x314) - 36u);
    model_word(row, 0x318) = result;
  } else {
    result = static_cast<std::uint32_t>(difference);
  }
  model_word(row, 0x324) |= accepted_flags;
  return result;
}

struct LiveGroupedTwoScratch {
  float along, lateral;
  std::uint32_t frame[38];
};

struct LiveGroupedThreeScratch {
  float heading, pitch, roll, lateral, along;
  std::uint32_t heading_bits, cosine, sine;
  float direction[3];
  std::uint32_t frame[38];
};

static_assert(__builtin_offsetof(LiveGroupedTwoScratch, frame) == 0x8 &&
              sizeof(LiveGroupedTwoScratch) == 0xa0);
static_assert(__builtin_offsetof(LiveGroupedThreeScratch, frame) == 0x2c &&
              sizeof(LiveGroupedThreeScratch) == 0xc4);

// 005A2760/005A2790, including the signed position scale at 0051691A.
template <std::uint32_t Address>
__forceinline void unpack_live_grouped_coordinate(float &output,
                                                  std::uint32_t code) {
  __asm__ volatile("fildl %1; fmuls %2; fstps %0"
                   : "=m"(output)
                   : "m"(code), "m"(recording_word(cell(Address)))
                   : "st", "memory");
}

constexpr std::uint32_t live_grouped_height_006f5ea8 = 0x3ee9e89bu;

template <bool Three>
__forceinline std::uint32_t
accept_live_grouped_row(void *receiver, const volatile std::uint32_t *homes) {
  constexpr unsigned tick_home = Three ? 4 : 3;
  constexpr unsigned mode_home = tick_home + 2;
  using Scratch =
      std::conditional_t<Three, LiveGroupedThreeScratch, LiveGroupedTwoScratch>;
  Scratch scratch;
  // Native REP MOVSD includes frame words the frame writers leave untouched.
  __asm__ volatile("" : "=m"(scratch.frame));
  std::uint32_t heading, lateral, along;
  if constexpr (Three) {
    heading = homes[3];
    along = homes[1];
    lateral = homes[2];
  } else {
    lateral = homes[2];
    along = homes[1];
  }
  unpack_live_grouped_coordinate<0x00bce760>(scratch.along, along);
  unpack_live_grouped_coordinate<0x00e0a6ac>(scratch.lateral, lateral);
  if constexpr (Three)
    unpack_live_grouped_coordinate<0x00e0a6f4>(scratch.heading, heading);

  const auto background = in_background_005f8380();
  const auto index = homes[0];
  const auto model =
      background
          ? reinterpret_cast<std::uintptr_t>(
                model_render_record_00562a80(index))
          : reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
                index * 0x2214u; // 004F5480.
  long double elevation;
  if (const auto state = model_word(model, 0x5ae)) {
    recording_word(scratch.frame + 21) = model_word(state, 0x54);
    const auto current_state = model_word(model, 0x5ae);
    __asm__ volatile("flds 0x2c(%1)"
                     : "=t"(elevation)
                     : "r"(current_state)
                     : "memory");
  } else {
    __asm__ volatile("flds %2; movl $0, %1"
                     : "=t"(elevation), "=m"(scratch.frame[21])
                     : "m"(session_one_006e87d8)
                     : "memory");
  }
  std::uint32_t height;
  __asm__ volatile("flds %1; fdiv %%st(1), %%st; fstps %0; fstp %%st(0)"
                   : "=m"(height)
                   : "m"(live_grouped_height_006f5ea8), "t"(elevation)
                   : "st", "st(1)", "memory");
  const auto lateral_bits = recording_word(&scratch.lateral);
  const auto along_bits = recording_word(&scratch.along);
  // 005F5550 tails to the range-frame writer with unchanged argument words.
  calculate_track_range_frame_005f5470(
      reinterpret_cast<TrackRangeFrame *>(scratch.frame), along_bits,
      lateral_bits, height);

  if constexpr (Three) {
    recording_word(&scratch.heading_bits) = recording_word(&scratch.heading);
    __asm__ volatile("flds %2; fsincos; fstps %0; fstps %1"
                     : "=m"(scratch.cosine), "=m"(scratch.sine)
                     : "m"(scratch.heading_bits)
                     : "st", "st(1)", "memory");
    const auto sine = recording_word(&scratch.sine);
    const auto cosine = recording_word(&scratch.cosine);
    recording_word(scratch.direction + 1) = sine;
    recording_word(scratch.direction) = cosine;
    replay_direction_angles_005f5870(
        &scratch.heading, &scratch.pitch, &scratch.roll, scratch.direction,
        reinterpret_cast<std::uintptr_t>(scratch.frame + 9));
    const auto roll = recording_word(&scratch.roll);
    const auto pitch = recording_word(&scratch.pitch);
    const auto yaw = recording_word(&scratch.heading);
    write_track_angles_005f55a0(scratch.frame, yaw, pitch, roll);
  }

  const auto row = reinterpret_cast<std::uintptr_t>(receiver);
  const auto mode = homes[mode_home];
  if (model_word(row, 0x328) != mode)
    reset_replay_auxiliary_mode(row, index);

  auto flags = recording_byte(row + 0x324);
  const auto tick = homes[tick_home];
  if (flags & 1u) {
    const auto difference = difference10_005ce6a0(tick, model_word(row, 0x314));
    model_word(row, 0x320) = static_cast<std::uint32_t>(difference);
    if (difference > 0 && difference <= 36) {
      predict_replay_auxiliary_0059f5e0(receiver, difference, scratch.frame,
                                        homes[tick_home + 1], Three ? 0u : 1u);
    } else if (difference < -36) {
      reset_model_aux_0059f5a0(receiver);
    } else if (difference <= 0) {
      return static_cast<std::uint32_t>(difference);
    }
  }

  auto *target = reinterpret_cast<std::uint32_t *>(row + 4);
  auto *input = scratch.frame;
  unsigned count = 38;
  __asm__ volatile("rep movsl"
                   : "+D"(target), "+S"(input), "+c"(count)
                   :
                   : "memory");
  __asm__ volatile("flds 0xc(%1); fsubs 0x24(%1); movb 0x324(%1), %0; "
                   "movl %2, 0x314(%1); fmuls 0x30(%1); fstps 0xc0(%1)"
                   : "=&q"(flags)
                   : "r"(row), "r"(tick)
                   : "st", "memory");
  if (!(flags & 0x10u) ||
      difference10_005ce6a0(tick, model_word(row, 0x318)) > 36) {
    const auto oldest = count10_005ce6c0(model_word(row, 0x314) - 36u);
    model_word(row, 0x318) = oldest;
  }
  const auto final_flags = model_word(row, 0x324) | 1u;
  model_word(row, 0x328) = homes[mode_home];
  model_word(row, 0x324) = final_flags;
  return final_flags;
}

// 005A2880: 005F5540 tails to 005F53E0. The 005F5570 / 005F6950
// quaternion pair matches Main 005F5A60 / 005F6E40 except the three
// binary32 1.0 addresses (006E87D8 vs 006E97D8; neither image has fixups).
// 005F55D0 / 005F5500 match Main 005F5AC0 / 005F59F0 byte for byte.
__declspec(noinline) std::uint32_t __cdecl
decode_extended_frame_005a2880(void *output, const void *input) {
  const auto frame = reinterpret_cast<std::uintptr_t>(output);
  const auto packet = reinterpret_cast<std::uintptr_t>(input);
  model_word(frame, 0x54) = model_word(packet, 0x38);
  write_track_position_005f53e0(output,
                                reinterpret_cast<const void *>(packet + 4));
  core::write_track_quaternion_005f5a60(
      output, reinterpret_cast<const void *>(packet + 0x10));
  return set_track_velocity_005f55d0(
      frame, reinterpret_cast<const void *>(packet + 0x20),
      reinterpret_cast<const void *>(packet + 0x2c));
}

// 005A28C0: decode the two live channels before updating the model flags.
__declspec(noinline) void __cdecl
decode_live_extended_channels_005a28c0(void *model_pointer,
                                       const void *packet_pointer) {
  const auto packet = reinterpret_cast<std::uintptr_t>(packet_pointer);
  const auto model = reinterpret_cast<std::uintptr_t>(model_pointer);
  std::uint32_t first;
  const auto first_value = decode_recording_quantizer_005be600(
      0x00e0a730, (model_word(packet, 0x3c) >> 19u) & 0x3ffu);
  std::uint32_t header;
  __asm__ volatile("movzwl 2(%2), %0; fstps %1"
                   : "=&r"(header), "=m"(first)
                   : "r"(packet), "t"(first_value)
                   : "st", "memory");
  const auto second_value =
      decode_recording_quantizer_005be600(0x00e0a774, (header >> 10u) & 0x1fu);
  std::uint32_t second;
  core::binding_store_float(&second, second_value);

  bool interpolated = false;
  // 005A1490 and 005A14B0 read the model clock before the fresh packet tick.
  if (static_cast<std::int32_t>(model_word(model, 0x5b6)) <= 10) {
    const auto previous = model_word(model, 0x5bf);
    __asm__ volatile("" : : "r"(previous) : "memory");
    const auto tick = recording_half(packet + 2) & 0x3ffu;
    const auto difference = difference10_005ce6a0(tick, previous);
    const volatile auto stored_difference = difference;
    if (difference > 0) {
      __asm__ volatile("fildl %0; fdivrs %1; flds %2; fsubs 0x1508(%4); "
                       "fmul %%st(1), %%st; fstps 0x150c(%4); flds %3; "
                       "fsubs 0x1510(%4); fmul %%st(1), %%st; "
                       "fstps 0x1514(%4); fstp %%st(0)"
                       :
                       : "m"(stored_difference), "m"(session_one_006e87d8),
                         "m"(first), "m"(second), "r"(model)
                       : "st", "st(1)", "memory");
      interpolated = true;
    }
  }
  if (!interpolated) {
    model_word(model, 0x1508) = first;
    model_word(model, 0x150c) = 0;
    model_word(model, 0x1510) = second;
    model_word(model, 0x1514) = 0;
  }

  const auto packed_flags = model_word(packet, 0x3c);
  const auto flags =
      (model_word(model, 0x14fc) & ~7u) | ((packed_flags >> 14u) & 7u);
  model_word(model, 0x14fc) = flags;
  const auto extra_flag = (recording_half(packet + 2) >> 12u) & 8u;
  model_word(model, 0x14fc) = (flags & ~0x18u) | extra_flag;
  const auto blend =
      static_cast<std::int32_t>(model_word(packet, 0x3c) << 18) >> 25;
  core::binding_store_float(
      reinterpret_cast<void *>(model + 0x1554),
      decode_recording_quantizer_005be600(0x00e0a74c, blend));
  const auto mode = (model_word(packet, 0x3c) >> 17u) & 3u;
  constexpr std::uint8_t mode_masks[]{0, 0x80, 0x20, 0x60}; // 005A2A40.
  const auto current_flags = model_word(model, 0x14fc);
  recording_byte(model + 0x14fb) = 1;
  model_word(model, 0x14fc) = (current_flags & ~0xe0u) | mode_masks[mode];
}

// 005A2AE0: two rounded channels, followed by the packed model flags.
__declspec(noinline) void __cdecl
decode_replay_short_channels_005a2ae0(std::uintptr_t model,
                                      std::uintptr_t packet) {
  std::uint32_t first, second;
  core::binding_store_float(
      &first, decode_recording_quantizer_005be600(
                  0x00e0a730, (model_word(packet, 8) >> 10u) & 0x3ffu));
  core::binding_store_float(&second,
                            decode_recording_quantizer_005be600(
                                0x00e0a774, recording_half(packet) >> 11u));
  bool interpolated = false;
  if (static_cast<std::int32_t>(model_word(model, 0x5b6)) <= 10) {
    const auto previous = model_word(model, 0x5bf);
    // Materialize the model read before reading the packet header.
    __asm__ volatile("" : : "r"(previous) : "memory");
    const auto tick = replay_short_tick(packet);
    const auto difference = difference10_005ce6a0(tick, previous);
    if (difference > 0) {
      // Keep the reciprocal on the x87 stack across both binary32 stores.
      __asm__ volatile("fildl %0; fdivrs %1; flds %2; fsubs 0x1508(%4); "
                       "fmul %%st(1), %%st; fstps 0x150c(%4); flds %3; "
                       "fsubs 0x1510(%4); fmul %%st(1), %%st; "
                       "fstps 0x1514(%4); fstp %%st(0)"
                       :
                       : "m"(difference), "m"(session_one_006e87d8), "m"(first),
                         "m"(second), "r"(model)
                       : "st", "st(1)", "memory");
      interpolated = true;
    }
  }
  if (!interpolated) {
    model_word(model, 0x1508) = first;
    model_word(model, 0x150c) = 0;
    model_word(model, 0x1510) = second;
    model_word(model, 0x1514) = 0;
  }
  const auto packed = model_word(packet, 0xc);
  auto flags = (model_word(model, 0x14fc) & ~7u) | (packed >> 29u);
  model_word(model, 0x14fc) = flags;
  flags = (flags & ~0x18u) | ((model_word(packet, 4) >> 28u) & 8u);
  model_word(model, 0x14fc) = flags;
  store_replay_model_float(
      model, 0x1554,
      decode_recording_quantizer_005be600(
          0x00e0a74c,
          static_cast<std::int16_t>(recording_half(packet + 2)) >> 10));
  const auto mode = model_word(packet, 8) >> 30u;
  flags = model_word(model, 0x14fc) & ~0xe0u;
  recording_byte(model + 0x14fb) = 1;
  constexpr std::uint8_t mode_masks[]{0, 0x80, 0x20,
                                      0x60}; // 005A2A40 dispatch table.
  model_word(model, 0x14fc) = flags | mode_masks[mode];
}

constexpr float selected_replay_phase_scale =
    __builtin_bit_cast(float, 0x3bc90fdbu);
constexpr float selected_replay_turn = __builtin_bit_cast(float, 0x40c90fdbu);
constexpr unsigned replay_phase_offsets[]{0x10, 0x10, 0x14, 0x18};
constexpr unsigned replay_phase_shifts[]{2, 22, 12, 2};

struct ReplayPhaseHistory {
  std::uint32_t phase, direction, wrap;
};

ReplayPhaseHistory save_replay_phase_history(std::uintptr_t packet,
                                             bool mark_valid) {
  auto *const phase = cell(0x00e723b8);
  auto *const direction = cell(0x00e724c4);
  auto *const wrap = cell(0x00e722e8);
  const auto first_phase = (model_word(packet, 0x10) >> 2u) & 0x3ffu;
  recording_word(phase) = first_phase;
  for (unsigned i = 1; i != 4; ++i)
    recording_word(phase + 4u * i) =
        (model_word(packet, replay_phase_offsets[i]) >>
         replay_phase_shifts[i]) &
        0x3ffu;
  const auto first_direction = (model_word(packet, 0) >> 30u) & 1u;
  recording_word(direction) = first_direction;
  for (unsigned i = 1; i != 4; ++i)
    recording_word(direction + 4u * i) = model_word(packet, 0xc + 4u * i) & 1u;
  const auto first_wrap = model_word(packet, 0) >> 31u;
  recording_word(wrap) = first_wrap;
  recording_word(wrap + 4) = (model_word(packet, 0x10) >> 1u) & 1u;
  recording_word(wrap + 8) = (model_word(packet, 0x14) >> 1u) & 1u;
  const auto last_wrap = (model_word(packet, 0x18) >> 1u) & 1u;
  if (mark_valid)
    recording_flag(0x00e72509) = 1;
  recording_word(wrap + 12) = last_wrap;
  return {first_phase, first_direction, first_wrap};
}

void update_replay_phase_rates(std::uintptr_t model, std::uintptr_t packet,
                               const volatile std::uint32_t &step) {
  ReplayPhaseHistory previous;
  if (!recording_flag(0x00e72509))
    previous = save_replay_phase_history(packet, false);
  else {
    previous.phase = recording_word(cell(0x00e723b8));
    previous.direction = recording_word(cell(0x00e724c4));
    previous.wrap = recording_word(cell(0x00e722e8));
  }
  for (unsigned i = 0; i != 4; ++i) {
    const auto flags_offset = i == 0 ? 0u : 0xcu + 4u * i;
    if (compare_recording_step(step) != core::X87Order::less) {
      const auto flags = model_word(packet, flags_offset);
      previous.wrap = (flags >> (i == 0 ? 31u : 1u)) & 1u;
      previous.direction = (flags >> (i == 0 ? 30u : 0u)) & 1u;
    } else if (i != 0) {
      previous.wrap = recording_word(cell(0x00e722e8 + 4u * i));
      previous.direction = recording_word(cell(0x00e724c4 + 4u * i));
    }
    const bool subtract = (previous.direction ^ (compare_recording_step(step) ==
                                                 core::X87Order::less)) != 0;
    const auto phase = (model_word(packet, replay_phase_offsets[i]) >>
                        replay_phase_shifts[i]) &
                       0x3ffu;
    if (i != 0)
      previous.phase = recording_word(cell(0x00e723b8 + 4u * i));
    auto delta = static_cast<std::int32_t>(phase - previous.phase);
    if (subtract ? delta > 0 : delta < 0)
      delta += subtract ? -0x400 : 0x400;
    const auto angle =
        core::binding_multiply_float(delta, selected_replay_phase_scale);
    const auto turn = core::binding_multiply_float(
        static_cast<std::int32_t>(previous.wrap), selected_replay_turn);
    const auto offset = 0x1578 + 4u * i;
    store_replay_model_float(model, offset,
                             subtract ? angle - turn : angle + turn);
    const auto rate = task_get_rate_005f7760();
    store_replay_model_float(
        model, offset,
        core::binding_multiply_float(rate, replay_model_float(model, offset)));
  }
  save_replay_phase_history(packet, true);
}
} // namespace
} // namespace

// 005A0270 / 005A0480: ECX is the row, EDX is unused and the words are stacked.
__declspec(noinline) std::uint32_t __fastcall
accept_grouped_three_005a0270(void *row, void *, std::uint32_t, std::uint32_t,
                              std::uint32_t, std::uint32_t, std::uint32_t,
                              std::uint32_t, std::uint32_t) {
  const auto *const homes = reinterpret_cast<const volatile std::uint32_t *>(
      static_cast<const std::uint8_t *>(__builtin_frame_address(0)) + 8);
  return accept_live_grouped_row<true>(row, homes);
}

__declspec(noinline) std::uint32_t __fastcall
accept_grouped_two_005a0480(void *row, void *, std::uint32_t, std::uint32_t,
                            std::uint32_t, std::uint32_t, std::uint32_t,
                            std::uint32_t) {
  const auto *const homes = reinterpret_cast<const volatile std::uint32_t *>(
      static_cast<const std::uint8_t *>(__builtin_frame_address(0)) + 8);
  return accept_live_grouped_row<false>(row, homes);
}

// 005A00A0..005A0269, called at 00545671 with ECX=row and two stack words.
// Unlike 0059FB40, the live receiver drops differences in [-36, 0].
__declspec(noinline) void __thiscall
decode_short_005a00a0(void *receiver, std::uint8_t *packet_bytes,
                      std::uint32_t rate_bits) {
  __asm__ volatile("" : : "m"(rate_bits));
  const auto *const rate_home =
      reinterpret_cast<const volatile std::uint32_t *>(
          static_cast<const std::uint8_t *>(__builtin_frame_address(0)) + 12);
  const auto packet = reinterpret_cast<std::uintptr_t>(packet_bytes);
  const auto row = reinterpret_cast<std::uintptr_t>(receiver);
  struct Scratch {
    float roll, height, pitch, distance, heading, lateral;
    std::uint32_t frame[38];
  } scratch;
  static_assert(__builtin_offsetof(Scratch, frame) == 0x18 &&
                sizeof(Scratch) == 0xb0);
  __asm__ volatile(
      ""
      : "=m"(scratch.frame)); // The copy includes the ambient frame words.
  // Keep TU-local calls at their stock stack ABI rather than Clang's local
  // register ABI.
  decltype(&unpack_recorded_short_model_005a27d0) volatile unpack =
      &unpack_recorded_short_model_005a27d0;
  unpack(&scratch.distance, &scratch.lateral, &scratch.height, &scratch.heading,
         &scratch.pitch, &scratch.roll, packet);

  const auto background = in_background_005f8380();
  const auto index = recording_byte(packet + 7) & 0x7fu;
  // 004F5480 computes the foreground row as 00ACBAA0 + index * 0x2214.
  const auto model =
      background
          ? reinterpret_cast<std::uintptr_t>(
                model_render_record_00562a80(index))
          : reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
                index * 0x2214u;
  const auto state = model_word(model, 0x5ae);
  recording_word(scratch.frame + 0x54 / 4) =
      state ? model_word(state, 0x54) : 0;
  const auto height = recording_word(&scratch.height);
  const auto lateral = recording_word(&scratch.lateral);
  const auto distance = recording_word(&scratch.distance);
  // 005A012D -> 005F5550 -> 005F5470, with the same raw argument words.
  calculate_track_range_frame_005f5470(
      reinterpret_cast<TrackRangeFrame *>(scratch.frame), distance, lateral,
      height);
  const auto pitch = recording_word(&scratch.pitch);
  const auto roll = recording_word(&scratch.roll);
  const auto heading = recording_word(&scratch.heading);
  write_track_angles_005f55a0(scratch.frame, heading, pitch, roll);

  const auto mode = 0u - ((model_word(packet, 8) >> 20) & 1u);
  if (model_word(row, 0x328) != mode)
    reset_replay_auxiliary_mode(row, recording_byte(packet + 7) & 0x7fu);
  if (recording_byte(row + 0x324) & 1u) {
    const auto tick = replay_short_tick(packet);
    const auto difference = difference10_005ce6a0(tick, model_word(row, 0x314));
    model_word(row, 0x320) = static_cast<std::uint32_t>(difference);
    if (difference > 0 && difference <= 36) {
      decltype(&predict_replay_auxiliary_0059f5e0) volatile predict =
          &predict_replay_auxiliary_0059f5e0;
      predict(receiver, difference, scratch.frame, *rate_home, 0);
    } else if (difference < -36) {
      reset_model_aux_0059f5a0(receiver);
    } else if (difference <= 0) {
      __asm__ volatile("" : : "a"(difference));
      return;
    }
  }
  const auto flags = copy_received_auxiliary_frame(row, scratch.frame);
  update_received_auxiliary_window(row, replay_short_tick(packet), flags, 1u);
  // 005A024F rereads the packet mode after the two wrapped-count calls.
  const auto final_mode = 0u - ((model_word(packet, 8) >> 20) & 1u);
  model_word(row, 0x328) = final_mode;
  __asm__ volatile("" : : "a"(final_mode));
}

// 0055AE00: the phase caller marks the packet seen after this returns.
void __cdecl accept_live_short_model_0055ae00(std::uint8_t *packet_bytes) {
  const auto packet = reinterpret_cast<std::uintptr_t>(packet_bytes);
  auto *const model =
      model_render_record_00562a80(recording_byte(packet + 7) & 0x7fu);
  const auto model_address = reinterpret_cast<std::uintptr_t>(model);
  if (!recording_byte(model_address + 0x59a))
    return;

  const auto index = recording_byte(packet + 7) & 0x7fu;
  const auto rate = recording_word(cell(0x00c07814));
  decode_short_005a00a0(cell(0x00c07818) + index * auxiliary_stride,
                        packet_bytes, rate);
  decode_replay_short_channels_005a2ae0(model_address, packet);
  receive_track_reset_short_005a1320(model, nullptr, packet_bytes);
}

// 0059FEA0..005A0091, called at 00545385 under the 00545350 packet guard.
__declspec(noinline) std::uint32_t __thiscall
decode_extended_0059fea0(void *receiver, std::uint8_t *packet_bytes,
                         std::uint32_t rate_bits) {
  __asm__ volatile("" : : "m"(rate_bits));
  const auto *const rate_home =
      reinterpret_cast<const volatile std::uint32_t *>(
          static_cast<const std::uint8_t *>(__builtin_frame_address(0)) + 12);
  const auto packet = reinterpret_cast<std::uintptr_t>(packet_bytes);
  const auto row = reinterpret_cast<std::uintptr_t>(receiver);
  std::uint32_t frame[38];
  __asm__ volatile(""
                   : "=m"(frame)); // The decoder leaves some words untouched.
  decltype(&decode_extended_frame_005a2880) volatile decode =
      &decode_extended_frame_005a2880;
  decode(frame, packet_bytes);
  model_word(row, 0xc4) = 0;
  model_word(row, 0xc8) = 0;
  model_word(row, 0xb4) = 0;
  model_word(row, 0xb8) = 0;
  model_word(row, 0xbc) = 0;

  const auto encoded = model_word(packet, 0x3c);
  if (model_word(row, 0x328) != 0u - (encoded >> 31))
    reset_replay_auxiliary_mode(row, encoded & 0x7fu);
  if (recording_byte(row + 0x324) & 1u) {
    const auto tick = recording_half(packet + 2) & 0x3ffu;
    const auto difference = difference10_005ce6a0(tick, model_word(row, 0x314));
    model_word(row, 0x320) = static_cast<std::uint32_t>(difference);
    if (difference > 0 && difference <= 36) {
      if (recording_byte(row + 0x324) & 2u) {
        // 0059FF43..0059FFA7: spill each difference to binary32, then apply
        // rate/delta in x87.
        __asm__ volatile("flds 0xc(%0); fsubs 0x9c(%1); fstps 0xb4(%1);"
                         "flds 0x10(%0); fsubs 0xa0(%1); fstps 0xb8(%1);"
                         "flds 0x14(%0); fsubs 0xa4(%1); fstps 0xbc(%1);"
                         "fildl 0x320(%1); fdivrs %2;"
                         "fld %%st(0); fmuls 0xb4(%1); fstps 0xb4(%1);"
                         "fld %%st(0); fmuls 0xb8(%1); fstps 0xb8(%1);"
                         "fmuls 0xbc(%1); fstps 0xbc(%1)"
                         :
                         : "r"(frame), "r"(row), "m"(*rate_home)
                         : "st", "st(1)", "memory");
      }
    } else if (difference < -36) {
      reset_model_aux_0059f5a0(receiver);
    } else if (difference <= 0) {
      return static_cast<std::uint32_t>(difference);
    }
  }

  const auto z = recording_word(frame + 5);
  const auto x = recording_word(frame + 3);
  const auto y = recording_word(frame + 4);
  model_word(row, 0xa4) = z;
  const auto angular_z = recording_word(frame + 37);
  model_word(row, 0x9c) = x;
  const auto angular_x = recording_word(frame + 35);
  model_word(row, 0xa0) = y;
  const auto angular_y = recording_word(frame + 36);
  model_word(row, 0xb0) = angular_z;
  model_word(row, 0xa8) = angular_x;
  model_word(row, 0xac) = angular_y;
  const auto flags = copy_received_auxiliary_frame(row, frame);
  const auto result = update_received_auxiliary_window(
      row, recording_half(packet + 2) & 0x3ffu, flags, 7u);
  model_word(row, 0x328) = 0u - (model_word(packet, 0x3c) >> 31);
  return result;
}

// 0055BF30: dispatch the grouped kind or accept one active extended model.
void __cdecl accept_live_extended_model_0055bf30(std::uint8_t *packet_bytes) {
  const auto packet = reinterpret_cast<std::uintptr_t>(packet_bytes);
  const auto kind = recording_half(packet) >> 10u;
  if (kind == 1) {
    receive_grouped_model_packet_005b0970(cell(0x00c071a8), packet_bytes);
    return;
  }
  if (kind != 0)
    return;

  auto *const model =
      model_render_record_00562a80(model_word(packet, 0x3c) & 0x7fu);
  const auto model_address = reinterpret_cast<std::uintptr_t>(model);
  if (!recording_byte(model_address + 0x59a))
    return;

  const auto index = model_word(packet, 0x3c) & 0x7fu;
  const auto rate = recording_word(cell(0x00c07814));
  decode_extended_0059fea0(cell(0x00c07818) + index * auxiliary_stride,
                           packet_bytes, rate);
  decode_live_extended_channels_005a28c0(model, packet_bytes);
  receive_embedded_car_packet_005a1250(model, nullptr, packet_bytes);
  const auto seen_index = model_word(packet, 0x3c) & 0x7fu;
  recording_flag(0x00c071a8 + seen_index) = 1;
}

namespace {

// 005ABAB0: consume the short packets in storage order, reloading the owner
// byte after each call chain.
void __cdecl recording_callback_005abab0(std::uint32_t, std::uint32_t bytes,
                                         void *payload, std::uint32_t) {
  auto packet = reinterpret_cast<std::uintptr_t>(payload);
  while (bytes != 0) {
    const auto model =
        recording_model_at_005a9e70(recording_byte(packet + 7) & 0x7fu);
    if (recording_byte(model + 0x59a)) {
      const auto index = recording_byte(packet + 7) & 0x7fu;
      decltype(&decode_replay_auxiliary_0059fb40) volatile decode =
          &decode_replay_auxiliary_0059fb40;
      const auto rate = recording_word(recording_model_rate_00e4c534);
      decode(recording_auxiliary_00e4c538 + index * auxiliary_stride,
             reinterpret_cast<const void *>(packet), rate);
      decode_replay_short_channels_005a2ae0(model, packet);
      receive_track_reset_short_005a1320(
          reinterpret_cast<void *>(model), nullptr,
          reinterpret_cast<std::uint8_t *>(packet));
      recording_flag(0x00e723f4 + (recording_byte(packet + 7) & 0x7fu)) = 1;
    }
    packet += 0x10;
    bytes -= 0x10;
  }
}

// 005ABB90: selected-model frame and 36-byte channel packet.
__declspec(noinline) void __cdecl recording_callback_005abb90(std::uint32_t,
                                                              std::uint32_t,
                                                              void *,
                                                              std::uint32_t) {
  const auto *const homes = reinterpret_cast<const volatile std::uint32_t *>(
      static_cast<const std::uint8_t *>(__builtin_frame_address(0)) + 8);
  if (homes[1] != 0x24u)
    return;
  const auto model =
      recording_model_at_005a9e70(selected_model_index_0055a610());
  const auto packet = homes[2];
  const auto word = [packet](unsigned offset) -> std::uint32_t {
    return model_word(packet, offset);
  };
  constexpr float distance_scale = __builtin_bit_cast(float, 0x3a03126fu);
  constexpr float heading_scale = __builtin_bit_cast(float, 0x3ac92900u);
  constexpr float byte_scale = __builtin_bit_cast(float, 0x3b808081u);
  constexpr float angular_scale = __builtin_bit_cast(float, 0x3b004020u);
  constexpr float track_scale = __builtin_bit_cast(float, 0x3d61c387u);
  const auto quantized = [&](unsigned offset, unsigned shift, unsigned width,
                             std::uint32_t descriptor) {
    return decode_recording_quantizer_005be600(
        descriptor, signed_replay_field(word(offset), shift, width));
  };
  const auto distance_code = word(0) & 0x3ffffffu;
  const auto lateral_code = signed_replay_field(word(4), 0, 20);
  const volatile float distance = static_cast<float>(
      core::binding_multiply_float(distance_code, distance_scale));
  const auto lateral =
      decode_recording_quantizer_005be600(0x00e723dc, lateral_code);
  const auto height_code = word(4) >> 20u;
  const volatile float y = static_cast<float>(lateral);
  const auto height =
      decode_recording_quantizer_005be600(0x00e722b0, height_code);
  const auto channel_1508 = word(8) & 0x3ffu;
  const volatile float z = static_cast<float>(height);
  store_replay_model_float(
      model, 0x1508,
      decode_recording_quantizer_005be600(0x00e72458, channel_1508));
  model_word(model, 0x150c) = 0;
  store_replay_model_float(
      model, 0x1530,
      core::binding_multiply_float(signed_replay_field(word(8), 10, 12),
                                   heading_scale));
  store_replay_model_float(model, 0x1534, quantized(8, 22, 10, 0x00e722cc));
  const auto roll = quantized(0xc, 0, 10, 0x00e7243c);
  const auto state = model_word(model, 0x5ae);
  store_replay_model_float(model, 0x1538, roll);

  std::uint32_t frame[38];
  __asm__ volatile(""
                   : "=m"(frame)); // Preserve the native frame's ambient words.
  recording_word(frame + 0x54 / 4) = state ? model_word(state, 0x54) : 0;
  const auto z_bits = record_float_bits(z);
  const auto y_bits = record_float_bits(y);
  const auto x_bits = record_float_bits(distance);
  calculate_track_range_frame_005f5470(
      reinterpret_cast<TrackRangeFrame *>(frame), x_bits, y_bits, z_bits);
  const auto roll_bits = model_word(model, 0x1538);
  const auto pitch_bits = model_word(model, 0x1534);
  const auto yaw_bits = model_word(model, 0x1530);
  write_track_angles_005f55a0(frame, yaw_bits, pitch_bits, roll_bits);
  const auto mode = 0u - (word(0x20) & 1u);
  const auto tick = recording_word(recording_tick_00e55d90);
  const auto index = selected_model_index_0055a610();
  decltype(&accept_replay_auxiliary_0059fcf0) volatile accept =
      &accept_replay_auxiliary_0059fcf0;
  const auto rate = recording_word(recording_model_rate_00e4c534);
  accept(recording_auxiliary_00e4c538 + index * auxiliary_stride, index, frame,
         tick, rate, mode);

  const auto channel_1510 = (word(0xc) >> 17u) & 0xffu;
  model_word(model, 0x1514) = 0;
  store_replay_model_float(
      model, 0x1510, core::binding_multiply_float(channel_1510, byte_scale));
  store_replay_model_float(model, 0x1554, quantized(0xc, 25, 7, 0x00e72474));
  const auto flag_bits = (word(0) >> 23u) & 8u;
  const auto flags = (model_word(model, 0x14fc) & ~0x18u) | flag_bits;
  model_word(model, 0x14fc) = flags;
  model_word(model, 0x14fc) = (flags & ~7u) | ((word(0) >> 27u) & 7u);
  for (unsigned i = 0; i != 4; ++i)
    store_replay_model_float(
        model, 0x1568 + 4u * i,
        core::binding_multiply_float(
            (word(replay_phase_offsets[i]) >> replay_phase_shifts[i]) & 0x3ffu,
            selected_replay_phase_scale));
  update_replay_phase_rates(model, packet, homes[3]);

  store_replay_model_float(
      model, 0x1558,
      core::binding_multiply_float(signed_replay_field(word(0x10), 12, 10),
                                   angular_scale));
  store_replay_model_float(
      model, 0x155c,
      core::binding_multiply_float(signed_replay_field(word(0x14), 2, 10),
                                   angular_scale));
  store_replay_model_float(
      model, 0x1560,
      core::binding_multiply_float(signed_replay_field(word(0x14), 22, 10),
                                   angular_scale));
  store_replay_model_float(
      model, 0x1564,
      core::binding_multiply_float(signed_replay_field(word(0x18), 12, 10),
                                   angular_scale));
  const auto channel_151c = (word(0x18) >> 22u) & 0x7fu;
  model_word(model, 0x152c) = 0x415ccccdu;
  store_replay_model_float(
      model, 0x151c, core::binding_multiply_float(channel_151c, track_scale));
  const auto offset =
      reinterpret_cast<std::uintptr_t>(model_render_configuration_004284f0(
          reinterpret_cast<void *>(model + 0x58e))) +
      0x1c0u;
  const auto low_offset = word(0x18) >> 29u;
  const auto x_offset = signed_replay_field(word(0x1c), 0, 4) * 8 +
                        static_cast<std::int32_t>(low_offset);
  store_replay_model_float(
      model, 0x153c,
      core::binding_add_float(
          decode_recording_quantizer_005be600(0x00e724a0, x_offset),
          replay_model_float(offset)));
  store_replay_model_float(
      model, 0x1540,
      core::binding_add_float(quantized(0x1c, 4, 7, 0x00e724a0),
                              replay_model_float(offset, 4)));
  const auto z_offset = core::binding_add_float(
      quantized(0x1c, 11, 7, 0x00e724a0), replay_model_float(offset, 8));
  model_word(model, 0x1548) = model_word(model, 0x1530);
  store_replay_model_float(model, 0x1544, z_offset);
  store_replay_model_float(
      model, 0x154c,
      core::binding_add_float(quantized(0x1c, 18, 7, 0x00e72424),
                              replay_model_float(model, 0x1534)));
  store_replay_model_float(
      model, 0x1550,
      core::binding_add_float(quantized(0x1c, 25, 7, 0x00e72424),
                              replay_model_float(model, 0x1538)));
  store_replay_model_float(
      model, 0x1500,
      core::binding_multiply_float((word(0x20) >> 1u) & 0xffu, byte_scale));
  store_replay_model_float(
      model, 0x1504,
      core::binding_multiply_float((word(0x20) >> 9u) & 0xffu, byte_scale));
  store_replay_model_float(
      model, 0x15b4,
      core::binding_multiply_float((word(0x20) >> 17u) & 0xffu, byte_scale));
  recording_flag(0x00e723f4 + selected_model_index_0055a610()) = 1;
}

void __cdecl recording_callback_005ac4d0(std::uint32_t, std::uint32_t) {
  model_word(recording_model_at_005a9e70(selected_recording_model_0055a610()),
             0x15ac) = 0;
}

void __cdecl recording_callback_005ac4f0(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  const auto model =
      recording_model_at_005a9e70(selected_recording_model_0055a610());
  const auto count = recording_word(payload) & 0x3fu;
  core::binding_store_float(reinterpret_cast<void *>(model + 0x15ac),
                            static_cast<long double>(count) *
                                __builtin_bit_cast(float, 0x3c820821u));
}

void __cdecl recording_callback_005ac530(std::uint32_t, std::uint32_t) {
  const auto model =
      recording_model_at_005a9e70(selected_recording_model_0055a610());
  clear_recording_words(reinterpret_cast<void *>(model + 0x11cb), 4);
}

void __cdecl recording_callback_005ac560(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  const auto model =
      recording_model_at_005a9e70(selected_recording_model_0055a610());
  const auto address = reinterpret_cast<std::uintptr_t>(payload);
  const auto store = [model](unsigned offset, std::uint32_t count) {
    core::binding_store_float(reinterpret_cast<void *>(model + offset),
                              static_cast<long double>(count) *
                                  __builtin_bit_cast(float, 0x3c820821u));
  };
  model_word(model, 0x120b) = model_word(address, 0) & 7u;
  store(0x11cb, (model_word(address, 0) >> 3) & 0x3fu);
  store(0x11db, (model_word(address, 0) >> 9) & 0x3fu);
  store(0x11eb, (model_word(address, 0) >> 15) & 0x3fu);
  model_word(model, 0x120f) = (model_word(address, 0) >> 21) & 7u;
  store(0x11cf, recording_byte(address + 3) & 0x3fu);
  store(0x11df, model_word(address, 4) & 0x3fu);
  store(0x11ef, (model_word(address, 4) >> 6) & 0x3fu);
  model_word(model, 0x1213) = (model_word(address, 4) >> 12) & 7u;
  store(0x11d3, (model_word(address, 4) >> 15) & 0x3fu);
  store(0x11e3, (model_word(address, 4) >> 21) & 0x3fu);
  store(0x11f3, model_word(address, 8) & 0x3fu);
  model_word(model, 0x1217) = (model_word(address, 8) >> 6) & 7u;
  store(0x11d7, (model_word(address, 8) >> 9) & 0x3fu);
  store(0x11e7, (model_word(address, 8) >> 15) & 0x3fu);
  store(0x11f7, (model_word(address, 8) >> 21) & 0x3fu);
}

void __cdecl recording_callback_005ac740(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  const auto model =
      recording_model_at_005a9e70(selected_recording_model_0055a610());
  const auto store = [model](unsigned offset, long double value) {
    core::binding_store_float(reinterpret_cast<void *>(model + offset), value);
  };
  constexpr auto scale = __builtin_bit_cast(float, 0x3f972e5du);
  store(0x1520,
        static_cast<long double>(recording_word(payload) & 0x7fu) * scale);
  store(0x1524,
        static_cast<long double>((recording_word(payload) >> 7) & 0x7fu) *
            scale);
  store(0x1528,
        static_cast<long double>((recording_word(payload) >> 14) & 0x7fu) *
            __builtin_bit_cast(float, 0x3d61c387u));
  const auto code = (recording_word(payload) >> 21) & 0x3ffu;
  const auto descriptor = reinterpret_cast<std::uintptr_t>(cell(0x00e72458));
  const auto angle =
      static_cast<long double>(code) * replay_float(descriptor + 8);
  store(0x1518,
        core::binding_tan(angle) * replay_float(descriptor + 0xc)); // 005BE600.
}

void __cdecl recording_callback_005aba90(std::uint32_t, std::uint32_t) {
  clear_recording_words(cell(0x00e723f4), 12);
}

void __cdecl recording_callback_005abb30(std::uint32_t, std::uint32_t) {
  for (unsigned index = 0; index != model_slots; ++index) {
    if (recording_flag(0x00e723f4 + index) ||
        !model_word(recording_model_at_005a9e70(index), 4))
      continue;
    auto *const auxiliary =
        recording_auxiliary_00e4c538 + index * auxiliary_stride;
    reset_model_aux_0059f5a0(auxiliary);
    recording_word(auxiliary + 0x270) = index;
  }
}

// 005AA200 and 005AA230 invalidate results only when the selection changes.
void set_recorded_selection(std::uint32_t address, std::uint32_t value) {
  auto &selection = recording_word(cell(address));
  if (selection == value)
    return;
  recording_word(recording_result_countdown_00e55d94) = 0xffffffffu;
  network::reset_recorded_results_00593fc0(recording_results_00e6e8dc);
  selection = value;
}

void set_recorded_time_005aa260(double value) {
  const auto bits = __builtin_bit_cast(std::uint64_t, value);
  recording_word(recording_elapsed_00e55d78) = static_cast<std::uint32_t>(bits);
  recording_word(recording_elapsed_00e55d78 + 4) =
      static_cast<std::uint32_t>(bits >> 32);
}

void __cdecl recording_callback_005ac7e0(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  const auto address = reinterpret_cast<std::uintptr_t>(payload);
  const auto packed = recording_half(address + 2);
  const auto selection =
      static_cast<std::int16_t>(static_cast<std::uint16_t>(packed << 4)) >> 8;
  set_recorded_selection(0x00e55d80, static_cast<std::uint32_t>(selection));
  set_recorded_selection(0x00e55d84, recording_byte(address + 2) & 0xfu);
  recording_word(cell(0x00e55d88)) = recording_half(address + 2) >> 12;
  recording_word(cell(0x00e55d8c)) = recording_byte(address + 1);
  set_recorded_time_005aa260(static_cast<double>(replay_float(address + 4)));
}

void __cdecl recording_callback_005aca70(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  set_recorded_selection(0x00e55d80, recording_word(payload) & 0xfu);
  recording_word(cell(0x00e55d88)) = (recording_word(payload) >> 4) & 0xfu;
  const auto ticks = static_cast<std::int32_t>(recording_word(payload)) >> 8;
  const auto time =
      static_cast<long double>(ticks) * __builtin_bit_cast(float, 0x3c23d70au);
  set_recorded_time_005aa260(static_cast<double>(time));
  const auto index = recording_word(payload) & 0xfu;
  auto *const config = cell(0x00c0599a); // 0055A190.
  if (static_cast<std::int32_t>(index) <
      static_cast<std::int32_t>(recording_word(config + 0x67))) {
    const auto class_id = recording_half(
        reinterpret_cast<std::uintptr_t>(config + 0x6b + index * 8u));
    recording_word(cell(0x00e55d8c)) = static_cast<std::int16_t>(class_id);
  }
}

void update_recorded_row_00598d20(const void *payload, std::int32_t index) {
  const auto address = reinterpret_cast<std::uintptr_t>(cell(0x00d945b0)) +
                       static_cast<std::uint32_t>(index) * 10u;
  recording_half(address + 4) = 0;
  model_word(address, 6) = 0;
  recording_byte(address) = 0;
  if (payload) {
    const auto source = reinterpret_cast<std::uintptr_t>(payload);
    model_word(address, 0) = recording_word(payload);
    model_word(address, 4) = model_word(source, 4);
    recording_half(address + 8) = recording_half(source + 8);
  }
}

void __cdecl recording_callback_00598cf0(std::uint32_t, std::uint32_t) {
  for (int index = 1; index <= 25; ++index) {
    if (recording_flag(0x00d945b0 + index * 10u))
      update_recorded_row_00598d20(nullptr, index);
  }
}

void __cdecl recording_callback_00598d60(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  const auto index = recording_byte(reinterpret_cast<std::uintptr_t>(payload));
  update_recorded_row_00598d20(payload, static_cast<std::int8_t>(index));
}

// Apply the single-model tick shift at 005A0630 to the entire model bank.
void shift_recorded_auxiliary_ticks(std::uint32_t delta) {
  auto *auxiliary = recording_auxiliary_00e4c538;
  for (unsigned index = 0; index != model_slots;
       ++index, auxiliary += auxiliary_stride) {
    const auto first = recording_word(auxiliary + 0x314) + delta;
    const auto second = recording_word(auxiliary + 0x318);
    recording_word(auxiliary + 0x314) = first & 0x3ffu; // 005CE6C0.
    recording_word(auxiliary + 0x318) = (second + delta) & 0x3ffu;
  }
}

void __cdecl recording_callback_005ac9e0(std::uint32_t, std::uint32_t) {
  auto &pending = recording_word(cell(0x00e72514));
  if (const auto delta = pending) {
    shift_recorded_auxiliary_ticks(delta);
    pending = 0;
  }
}

void __cdecl recording_callback_005aca20(std::uint32_t, std::uint32_t,
                                         void *payload,
                                         std::uint32_t step_bits) {
  const auto step =
      static_cast<long double>(__builtin_bit_cast(float, step_bits));
  if (!(step >= 0.0L)) {
    recording_word(cell(0x00e72514)) = 0u - recording_word(payload);
    return;
  }
  shift_recorded_auxiliary_ticks(recording_word(payload));
}

void __cdecl recording_callback_005ac840(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  const auto address = reinterpret_cast<std::uintptr_t>(payload);
  const auto model = recording_model_at_005a9e70(recording_byte(address));
  for (unsigned i = 0; i != 3; ++i) {
    core::binding_store_float(
        reinterpret_cast<void *>(model + 0x119a + i * 4),
        static_cast<long double>(recording_byte(address + 1 + i)) *
            __builtin_bit_cast(float, 0x3b808081u));
  }
}

void __cdecl replay_ambient_event(std::uint32_t kind, std::uint32_t size,
                                  void *payload, std::uint32_t) {
  apply_replay_ambient_event_00592fe0(
      kind, size, static_cast<const std::int8_t *>(payload));
}

void __cdecl recording_callback_005acad0(std::uint32_t, std::uint32_t) {
  recording_word(cell(0x00e7250c)) = 5;
  recording_flag(0x00e72510) = 1;
}

void __cdecl recording_callback_005acaf0(std::uint32_t, std::uint32_t,
                                         void *payload, std::uint32_t) {
  auto &clear = recording_flag(0x00e72510);
  auto &row = recording_word(cell(0x00e7250c));
  if (clear) {
    clrDebugWin();
    clear = 0;
  }
  const auto index = row;
  const auto print = XYdprintf;
  print(0, index, static_cast<const char *>(payload));
  const auto next = row + 1u;
  row = next;
  if (static_cast<std::int32_t>(next) > 23)
    row = 0;
}

// 005AAA00 builds the nine-column callback table, then installs its overrides.
void initialize_recording_handlers_005aaa00() {
  auto *const table = recording_handler_table_00e6eb28;
  clear_recording_words(table, 0x900);
  for (unsigned kind = 0; kind != 0xff; ++kind)
    register_recording_event_005aae40(kind, default_recording_event_005aad30);

  // 005AADD0 writes all nine columns, including the empty entries in row 1.
  auto *const first = table + 36;
  recording_word(first) =
      reinterpret_cast<std::uintptr_t>(recording_callback_005aaff0);
  clear_recording_words(first + 4, 3);
  recording_word(first + 16) =
      reinterpret_cast<std::uintptr_t>(recording_callback_005abb80);
  register_recording_steps_005aad60(1, nullptr, recording_callback_005abb90);
  recording_word(first + 32) = 0;

  // Server 005AAA5E..005AAB0C call the Server descriptor builder at 005BE550.
  initialize_track_reset_descriptor_005be550(cell(0x00e722cc), 16.0f,
                                             0x1.921fb6p+0f, 10, 1);
  initialize_track_reset_descriptor_005be550(cell(0x00e7243c), 16.0f,
                                             0x1.921fb6p+1f, 10, 1);
  initialize_track_reset_descriptor_005be550(cell(0x00e722b0), 1024.0f, 50.0f,
                                             12, 0);
  initialize_track_reset_descriptor_005be550(cell(0x00e723dc), 512.0f, 300.0f,
                                             20, 1);
  initialize_track_reset_descriptor_005be550(cell(0x00e72458), 16.0f, 32000.0f,
                                             10, 0);
  initialize_track_reset_descriptor_005be550(cell(0x00e72474), 128.0f,
                                             0x1.0c1524p-1f, 7, 1);
  initialize_track_reset_descriptor_005be550(cell(0x00e724a0), 256.0f, 0.3f, 7,
                                             1);
  initialize_track_reset_descriptor_005be550(cell(0x00e72424), 256.0f,
                                             0x1.41b2f8p-1f, 7, 1);

  register_recording_steps_005aad60(0x11, recording_callback_005ac4d0,
                                    recording_callback_005ac4f0);
  register_recording_steps_005aad60(0x20, recording_callback_005ac530,
                                    recording_callback_005ac560);
  register_recording_event_005aae40(2, recording_callback_005ac740);
  register_recording_steps_005aad60(3, recording_callback_005aba90,
                                    recording_callback_005abab0,
                                    recording_callback_005abb30);
  register_recording_event_005aae40(4, recording_callback_005ac7e0);
  register_recording_steps_005aad60(5, recording_callback_00582ba0,
                                    recording_callback_00582be0);
  register_recording_event_005aae40(0xe, recording_callback_005b5270);
  register_recording_event_005aae40(6, recording_callback_00557260);
  register_recording_event_005aae40(8, recording_callback_005ac840);
  register_recording_event_005aae40(0x12, replay_ambient_event);
  register_recording_steps_005aad60(9, recording_callback_00598cf0,
                                    recording_callback_00598d60);
  register_recording_steps_005aad60(0xa, recording_callback_005ac920,
                                    recording_callback_005ac980);
  register_recording_steps_005aad60(0xb, recording_callback_005861e0,
                                    recording_callback_00586220);
  register_recording_steps_005aad60(0xc, recording_callback_005ac9e0,
                                    recording_callback_005aca20);
  register_recording_event_005aae40(0xd, recording_callback_005aca70);
  register_recording_steps_005aad60(0x10, recording_callback_00524950,
                                    recording_callback_005249d0);

  // 005AAD90 writes the reset, three step columns, and release in row 0x13.
  auto *const effect = table + 0x13 * 36;
  recording_word(effect + 16) =
      reinterpret_cast<std::uintptr_t>(reset_effect_handler_00508310);
  register_recording_event_005aae40(0x13, recording_callback_00508320);
  recording_word(effect + 32) = 0;
  register_recording_event_005aae40(0x14, recording_callback_00508340);
  register_recording_event_005aae40(0x15, recording_callback_00508360);
  register_recording_event_005aae40(0x16, recording_callback_00508380);
  register_recording_event_005aae40(0x17, recording_callback_00508440);
  register_recording_event_005aae40(0x18, recording_callback_005084b0);
  register_recording_event_005aae40(0x19, recording_callback_00508520);
  register_recording_event_005aae40(0x1a, recording_callback_005085d0);
  register_recording_event_005aae40(0x1b, recording_callback_005085f0);
  register_recording_event_005aae40(0x1c, recording_callback_00508650);
  constexpr unsigned default_kinds[]{0x64, 0x65, 0x66, 0x67,
                                     0x68, 0x69, 0x74, 0x75};
  for (unsigned kind : default_kinds)
    register_recording_event_005aae40(kind, default_recording_event_005aad30);
  register_recording_steps_005aad60(0x7d, recording_callback_005acad0,
                                    recording_callback_005acaf0);
}

} // namespace

// Server 004FFFE0..00500233. A zero request still sets up the controller.
__declspec(noinline) std::uint32_t __cdecl
initialize_recording_004fffe0(std::uint32_t size, std::uint32_t) {
  auto *const homes = reinterpret_cast<volatile std::uint32_t *>(
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8);
  auto &retry = *reinterpret_cast<const volatile std::uint8_t *>(homes + 1);
  void *volatile allocation = nullptr;
  std::uintptr_t base = 0;
  if (size != 0) {
    do {
      const auto status = ::_memAlloc(const_cast<void **>(&allocation), size);
      if (status == 0 && retry != 0)
        size =
            static_cast<std::uint32_t>(static_cast<std::int32_t>(size) >> 2) *
            3u;
      base = reinterpret_cast<std::uintptr_t>(allocation);
    } while (base == 0 && retry != 0 &&
             static_cast<std::int32_t>(size) > 0x400000);
  }
  recording_word(recording_allocation_00b6fe18) = 0;
  if (size != 0) {
    recording_word(recording_allocation_00b6fe18) = base;
    if (base == 0)
      return 0;
  }
  const auto padding =
      controller_event_alignment_005ad140(size != 0 ? base : 0);
  base = recording_word(recording_allocation_00b6fe18) + padding;
  recording_word(recording_allocated_size_00b6fe1c) = size;
  recording_word(recording_begin_00b6fe20) = base;
  recording_word(recording_capacity_00b6fe24) = size - padding;
  recording_word(recording_end_00b6fe28) = base;
  recording_word(recording_oldest_00b6fe2c) = 0;
  recording_half(reinterpret_cast<std::uintptr_t>(cell(0x00b6fe30))) = 0;
  recording_word(recording_mode_00b70634) = 0;

  homes[1] = static_cast<std::uint32_t>(task_get_rate_005f7760());
  recording_flag(worker_enabled) = 1;
  const auto rate =
      static_cast<long double>(static_cast<std::int32_t>(homes[1]));
  recording_word(recording_saved_header_00b70638) = 0;
  recording_word(recording_saved_cursor_00b7063c) = 0;
  recording_flag(0x00b70e40) = 0;
  const auto interval = 1.0L / rate;
  clear_recording_words(cell(0x00b70e41), 5);
  recording_flag(0x00b70e55) = 0;
  recording_flag(0x00b70e56) = 1;
  recording_flag(0x00b70e57) = 1;
  recording_flag(worker_busy) = 0;
  core::binding_store_float(recording_interval_00b70630, interval);

  format_006c4a91(reinterpret_cast<char *>(cell(0x00b70e5a)), "%s\\%s",
                  ::fileGetHomeDir(), "lesson");
  format_006c4a91(reinterpret_cast<char *>(cell(0x00b7125e)), "%s\\%s",
                  ::fileGetHomeDir(), "exports_imports");
  clear_replay_effects_005073a0(); // 00507390 is the jump to this body.
  initialize_recording_event_pool_00507bb0();
  initialize_recording_parked_events_005081f0();
  initialize_recording_reset_map_005082f0();

  auto *const config = recording_configuration_00b8d991;
  recording_flag(0x00b8d991) = 0;
  recording_word(config + 1) = 0x3f800000u;
  recording_word(config + 5) = 0x3f800000u;
  recording_word(config + 9) = 19;
  recording_word(config + 13) = selected_recording_model_0055a610();
  const auto cursor = recording_word(recording_begin_00b6fe20);
  recording_half(reinterpret_cast<std::uintptr_t>(config + 22)) = 0;
  recording_word(config + 17) = 1;
  recording_flag(0x00b8d9a6) = 0;
  recording_flag(0x00b8d9a9) = 0;
  recording_flag(0x00b8d9a8) = 1;
  recording_word(recording_record_count_00b8d5f6) = 0;
  recording_word(recording_cursor_00b8d606) = cursor;
  recording_word(recording_stage_00b8d5fa) = 0;
  recording_word(recording_header_00b8d5fe) = 0;
  recording_word(recording_event_header_00b8d602) = 0;
  recording_word(recording_playback_active_00b8d60a) = 0;
  recording_word(recording_playback_cursor_00b8d60e) = 0;
  recording_word(recording_playback_remaining_00b8d612) = 0;
  recording_word(recording_speed_00b8d61a) = 0;
  recording_flag(0x00b8d61e) = 0;
  recording_flag(0x00b8d623) = 0;
  recording_flag(0x00b8d624) = 0;
  recording_word(recording_marker_cursor_00b8d625) = 0;
  recording_word(recording_wrapped_00b8d629) = 0;
  recording_word(cell(0x00b8d985)) = 0;
  recording_word(cell(0x00b8d989)) = selected_recording_model_0055a610();
  recording_word(recording_result_countdown_00e55d94) = 0xffffffffu;
  recording_flag(0x00b8e1cc) = 1;
  initialize_recording_handlers_005aaa00();
  const auto model =
      recording_model_at_005a9e70(selected_recording_model_0055a610());
  reinterpret_cast<RecordingTransition *>(recording_transition_00b8d62d)
      ->initialize_00568530(
          reinterpret_cast<std::uintptr_t>(recording_model_head_00e4c528),
          model, 2);
  return 1;
}

bool __cdecl recording_ready_00500310() {
  return recording_flag(0x00b8e1cc) &&
         recording_word(recording_begin_00b6fe20) != 0;
}

bool __cdecl recording_playing_00501f70() {
  return recording_ready_00500310() &&
         recording_word(recording_playback_active_00b8d60a) != 0;
}

// Server 00500240..005002D9.
void __cdecl shutdown_recording_00500240() {
  release_session_transition_00568740(recording_transition_00b8d62d);
  if (in_background_005f8380())
    pause_recording_worker();
  notify_recording_observer_00504a40();
  clear_recording_ranges();
  const auto buffer = recording_word(cell(0x00b6fe18));
  recording_flag(0x00b70e56) = 1;
  recording_flag(0x00b70e55) = 0;
  ::_memFree(reinterpret_cast<void *>(buffer));
  recording_flag(0x00b8e1cc) = 0;
  if (in_background_005f8380())
    recording_flag(worker_enabled) = 1;
}

// Server 00500FB0..00501080.
std::uint32_t __cdecl reset_recording_00500fb0() {
  notify_recording_observer_00504a40();
  pause_recording_worker();
  clear_recording_ranges();
  recording_flag(0x00b70e56) = 1;
  if (recording_playing_00501f70())
    set_recording_mode_00502660(1);
  if (recording_active_00500f90())
    stop_recording_00501640();
  const auto begin = recording_word(recording_begin_00b6fe20);
  recording_word(recording_oldest_00b6fe2c) = 0;
  recording_word(recording_record_count_00b8d5f6) = 0;
  recording_word(recording_header_00b8d5fe) = 0;
  recording_word(recording_event_header_00b8d602) = 0;
  recording_word(recording_playback_cursor_00b8d60e) = 0;
  recording_word(recording_playback_remaining_00b8d612) = 0;
  recording_flag(0x00b8d624) = 0;
  recording_word(recording_marker_cursor_00b8d625) = 0;
  recording_word(recording_wrapped_00b8d629) = 0;
  recording_word(recording_observer_00b8d98d) = 0;
  recording_word(recording_end_00b6fe28) = begin;
  recording_word(recording_cursor_00b8d606) = begin;
  recording_flag(worker_enabled) = 1;
  return begin;
}

namespace {
// Server 00501A70..00501A76. Read the count before finding the last record.
__declspec(noinline) std::uint32_t __cdecl
last_controller_record_index_00501a70() {
  return recording_word(recording_record_count_00b8d5f6) - 1u;
}

// Server 00503A00..00503A40. Type 13 stores the row in its low four payload
// bits.
bool __cdecl match_recorded_row_00503a00(std::uint32_t, std::uint32_t event,
                                         std::int32_t direction,
                                         void *context) {
  if (recording_half(event) != 13)
    return false;
  if (!context)
    return true;
  if (direction != 1 && direction != -1)
    return false;
  const auto row = static_cast<std::int32_t>(model_word(event, 4) & 15u);
  const auto target = *static_cast<const volatile std::int32_t *>(context);
  return direction == 1 ? row >= target : row <= target;
}
} // namespace

// Server 00501090..0050127F. The stage calls this at 00566C32 with the new row.
// Stock address evidence:
// .local/startup-integration-check/paired-stage-recording-native.json.
__declspec(noinline) void __cdecl stage_provider_00501090(std::int32_t row) {
  if (recording_active_00500f90())
    stop_recording_00501640();
  if (recording_playing_00501f70())
    set_recording_mode_00502660(1);
  notify_recording_observer_00504a40();
  pause_recording_worker();

  if (row == 0) {
    reset_recording_00500fb0();
    recording_flag(worker_enabled) = 1;
    return;
  }

  auto target = static_cast<std::int32_t>(static_cast<std::uint32_t>(row) - 1u);
  const auto last_index = last_controller_record_index_00501a70();
  const auto last = last_controller_record_00501a30();
  volatile std::uint32_t found, index;
  std::uint32_t event;
  std::uint32_t previous = 0;
  if (scan_replay_records_00504870(found, index, event, last, last_index, -1,
                                   match_recorded_row_00503a00, &target, -1)) {
    const auto minimum =
        static_cast<std::uint32_t>(task_get_rate_005f7760()) * 5u;
    if (static_cast<std::int32_t>(index) > static_cast<std::int32_t>(minimum))
      previous = previous_controller_record_005019f0(found);
  }

  if (!previous) {
    reset_recording_00500fb0();
    recording_flag(worker_enabled) = 1;
    return;
  }

  auto &cursor = recording_word(recording_cursor_00b8d606);
  auto &end = recording_word(recording_end_00b6fe28);
  auto &header = recording_word(recording_header_00b8d5fe);
  auto &count = recording_word(recording_record_count_00b8d5f6);
  const auto record = found;
  if (record > recording_word(recording_oldest_00b6fe2c)) {
    const bool wraps = record > cursor;
    remove_recording_range_005075f0(record, end);
    if (wraps) {
      const auto range_end = cursor;
      remove_recording_range_005075f0(recording_word(recording_begin_00b6fe20),
                                      range_end);
    }
    const auto event_end = end;
    remove_recording_events_00508000(found, event_end);
    if (wraps) {
      const auto event_wrap_end = cursor;
      remove_recording_events_00508000(recording_word(recording_begin_00b6fe20),
                                       event_wrap_end);
    }
    const auto new_end = found;
    end = new_end;
    cursor = new_end;
    const auto new_count = index;
    header = previous;
    count = new_count;
  } else {
    remove_recording_range_005075f0(record, cursor);
    const auto event_end = cursor;
    remove_recording_events_00508000(found, event_end);
    const auto new_cursor = found;
    const auto new_count = index;
    header = previous;
    cursor = new_cursor;
    count = new_count;
  }
  recording_flag(worker_enabled) = 1;
}

// 005A9F70 inserts before the first equal or larger distance, or before the
// tail.
void __cdecl activate_replay_model_005a9f70(void *object) {
  const auto model = reinterpret_cast<std::uintptr_t>(object);
  model_word(model, 0x1182) = 2; // 00562DF0.
  const auto motion_flags = model_word(model, 0x14fc);
  model_word(model, 0x1508) = 0x43960000;
  model_word(model, 0x1518) = 0x43960000;
  model_word(model, 0x150c) = 0;
  model_word(model, 0x1510) = 0;
  model_word(model, 0x1514) = 0;
  model_word(model, 0x14fc) = motion_flags & 0xffffffe7u;
  model_word(model, 0x1590) = 0;
  model_word(model, 0x1483) = 0;
  for (unsigned offset = 0x1196; offset != 0x11a6; offset += 4)
    model_word(model, offset) = 0; // 005630D0.

  auto &head = recording_word(recording_model_head_00e4c528);
  const auto first = head;
  if (!first) {
    model_word(model, 8) = model + 4u;
    model_word(model, 4) = model + 4u;
    head = model;
  } else {
    auto current = first;
    for (;;) {
      const auto next = replay_model_link(model_word(current, 4));
      if (next == first ||
          replay_model_distance(current) >= replay_model_distance(model))
        break;
      current = next;
    }
    const auto previous = replay_model_link(model_word(current, 8));
    model_word(model, 8) = previous ? previous + 4u : 0;
    model_word(replay_model_link(model_word(current, 8)), 4) = model + 4u;
    model_word(model, 4) = current + 4u;
    model_word(current, 8) = model + 4u;
    if (current == head &&
        replay_model_distance(current) >= replay_model_distance(model))
      head = model;
  }
  ++recording_word(recording_model_count_00e4c52c);
}

namespace {
enum class RenderReferenceGroup { audio, holder, direct };

template <RenderReferenceGroup Group>
__forceinline void replace_replay_render_ref(std::uint32_t slot, void **home) {
  auto *const holder = clear_replay_voice_holder_004ecbd0(home);
  auto &reference = model_word(slot, 0);
  const auto old = reference;
  if (old == recording_word(holder))
    return;

  if constexpr (Group == RenderReferenceGroup::audio) {
    if (old)
      release_audio_reference_004c0d90(reinterpret_cast<void *>(old));
  } else {
    release_replay_ref(old);
  }

  const auto replacement = recording_word(holder);
  reference = replacement;
  if constexpr (Group == RenderReferenceGroup::holder) {
    retain_audio_voice_reference_00483bb0(reinterpret_cast<void **>(slot));
  } else if (replacement) {
    ++model_word(replacement, 4);
  }
}

template <RenderReferenceGroup Group>
__forceinline void release_replay_render_group(std::uint32_t first,
                                               void **home) {
#pragma clang loop unroll(disable)
  for (unsigned i = 0; i != 4; ++i) {
    const auto slot = first + 4u * i;
    if (!model_word(slot, 0))
      continue;
    replace_replay_render_ref<Group>(slot, home);
    release_replay_voice_holder_004ecc70(home);
  }
}

__attribute__((used, noinline)) bool __fastcall
release_replay_model_render_body(void **home) {
  const auto model = recording_word(home);
  release_replay_render_group<RenderReferenceGroup::audio>(model + 0x1186,
                                                           home);
  release_replay_render_group<RenderReferenceGroup::holder>(model + 0x11a6,
                                                            home);
  release_replay_render_group<RenderReferenceGroup::direct>(model + 0x11bb,
                                                            home);
  const auto last = model + 0x13af;
  if (!model_word(last, 0))
    return false;
  replace_replay_render_ref<RenderReferenceGroup::direct>(last, home);
  return true;
}

__forceinline void unlink_rendered_model(void **home,
                                         volatile std::uint32_t &head,
                                         volatile std::uint32_t &count) {
  const auto model = recording_word(home);
  const auto first = replay_model_link(model_word(model, 4));
  if (first == model) {
    head = 0;
  } else {
    if (head == model)
      head = first;

    const auto link8 = model_word(model, 8);
    const auto normalized8 = link8 == 0 || link8 == 4 ? 0 : link8;
    const auto first_neighbor = replay_model_link(model_word(model, 4));
    model_word(first_neighbor, 8) = normalized8;

    const auto link4 = model_word(model, 4);
    const auto normalized4 = link4 == 0 || link4 == 4 ? 0 : link4;
    const auto second_neighbor = replay_model_link(model_word(model, 8));
    model_word(second_neighbor, 4) = normalized4;
  }
  const auto before = count;
  recording_word(home) = model;
  count = before - 1u;
  model_word(model, 4) = 0;
}

__attribute__((used, noinline)) void __fastcall
unlink_replay_model_links(void **home) {
  unlink_rendered_model(home, recording_word(recording_model_head_00e4c528),
                        recording_word(recording_model_count_00e4c52c));
}

__attribute__((used, noinline)) void __fastcall
unlink_client_model_links(void **home) {
  unlink_rendered_model(home, recording_word(cell(0x00c077d8)),
                        recording_word(cell(0x00c077dc)));
}
} // namespace

// Server 00562E00..00562F3A. The caller's argument word is the holder.
__declspec(naked) void __cdecl release_replay_model_render_00562e00(void *) {
  __asm {
    lea ecx, [esp + 4]
    call release_replay_model_render_body
    test al, al
    jz no_final_holder
    lea ecx, [esp + 4]
    jmp release_replay_voice_holder_004ecc70
  no_final_holder:
    ret
  }
}

// Server 005AA080..005AA128. Keep the original argument home across the tail.
__declspec(naked) void __cdecl unlink_replay_model_005aa080(void *) {
  __asm {
    lea ecx, [esp + 4]
    call unlink_replay_model_links
    jmp release_replay_model_render_00562e00
  }
}

// Server 00563240..005632E8. Same splice and tail, using the client ring.
__declspec(naked) void __cdecl unlink_client_model_00563240(void *) {
  __asm {
    lea ecx, [esp + 4]
    call unlink_client_model_links
    jmp release_replay_model_render_00562e00
  }
}

// Server 005A9ED0. Unlink can run its own cleanup before the packet reset.
__attribute__((disable_tail_calls)) void __cdecl
reset_recorded_model_005a9ed0(std::uint32_t index) {
  auto *const linked =
      reinterpret_cast<std::uint8_t *>(recording_model_at_005a9e70(index));
  if (recording_word(linked + 4))
    unlink_replay_model_005aa080(linked);

  auto *const row = reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(recording_models_00e0b2a8) +
      index * model_stride);
  *static_cast<volatile std::uint8_t *>(row + 0x59a) = 1;
  stage_provider_00562b90(row, 1);
  release_replay_model_render_00562e00(row);
}

// Server 00562CD0 uses the client-model bank at 00C110A0.
__attribute__((disable_tail_calls)) void __cdecl
reset_client_model_00562cd0(std::uint32_t index) {
  auto *const linked =
      static_cast<std::uint8_t *>(model_render_record_00562a80(index));
  if (recording_word(linked + 4))
    unlink_client_model_00563240(linked);

  auto *const row = reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(cell(0x00c110a0)) +
      index * model_stride);
  *static_cast<volatile std::uint8_t *>(row + 0x59a) = 1;
  stage_provider_00562b90(row, 1);
  for (std::uint32_t offset = 0; offset != 16; offset += 4)
    recording_word(row + 0x120b + offset) = 0;
  for (std::uint32_t offset = 0; offset != 16; offset += 4)
    recording_word(row + 0x11fb + offset) = 0;
  for (std::uint32_t offset = 0; offset != 16; offset += 4) {
    recording_word(row + 0x121b + offset) = 0x3f800000u;
    recording_word(row + 0x122b + offset) = 0;
  }
  reset_background_model_interfaces_00538dd0(index);
  release_replay_model_render_00562e00(row);
}

// Server 005A9F30 clears the active byte even when the row is not linked.
void __cdecl remove_remote_recorded_model_005a9f30(unsigned index) {
  auto *const row = recording_models_00e0b2a8 + index * model_stride;
  if (recording_word(row + 4))
    unlink_replay_model_005aa080(row);
  *static_cast<volatile std::uint8_t *>(row + 0x59a) = 0;
}

// 00501BF0..00501D11 resets the 48 replay slots before running the selected
// callbacks.
void __cdecl reset_recorded_state_00501bf0(std::int32_t mode) {
  const auto rate =
      static_cast<float>(static_cast<long double>(task_get_rate_005f7760()));
  std::uint32_t bits;
  std::memcpy(&bits, &rate, sizeof(bits));
  recording_word(recording_model_rate_00e4c534) = bits;
  bits = recording_word(recording_model_rate_00e4c534);
  float rounded_rate;
  std::memcpy(&rounded_rate, &bits, sizeof(rounded_rate));
  const auto step =
      static_cast<float>(1.0L / static_cast<long double>(rounded_rate));
  std::memcpy(&bits, &step, sizeof(bits));
  recording_word(recording_model_step_00e4c530) = bits;

  for (unsigned index = 0; index != model_slots; ++index) {
    auto *const slot = recording_auxiliary_00e4c538 + auxiliary_stride * index;
    reset_model_aux_0059f5a0(slot);
    recording_word(slot + 0x270) = index;
    recording_word(slot + 0x328) = 5000;
  }
  std::uint32_t model = 0;
  while (next_active_replay_model_005aa160(&model)) {
    if (model_word(model, 4))
      unlink_replay_model_005aa080(reinterpret_cast<void *>(model));
  }
  reset_server_replay_lists_005aa1c0();
  if (mode == 1 || mode == 2)
    run_replay_reset_callbacks(0x18);
  if (mode == 0 || mode == 1)
    run_replay_reset_callbacks(8);
  if (mode == 0 || mode == 2) {
    auto *const config = recording_configuration_00b8d991;
    const auto address = reinterpret_cast<std::uintptr_t>(config);
    recording_byte(address) = 0;
    recording_word(config + 1) = 0x3f800000;
    recording_word(config + 5) = 0x3f800000;
    recording_word(config + 9) = 19;
    recording_word(config + 13) = recording_word(cell(0x00c05996)); // 0055A610.
    recording_half(address + 22) = 0;
    recording_word(config + 17) = 1;
    recording_byte(address + 21) = 0;
    recording_byte(address + 24) = 0;
    recording_byte(address + 23) = 1;
  }
}

// 005ADE40/005ADED0 initialize and publish the separate Server free list.
void __cdecl cpp_initializer_005ade40() {
  auto *const home = effect_free_head_00e7a6f8;
  auto node = reinterpret_cast<std::uintptr_t>(home + 0x10);
  const auto end = node + 0x1a00;
  auto stride = 0x68u;
  recording_word(home + 4) = node;
  recording_word(home + 8) = 0x1a00;
  recording_word(home + 12) = stride;
  do {
    model_word(node, 0) = node + stride;
    stride = recording_word(home + 12);
    node += stride;
  } while (node < end);
  model_word(node - stride, 0) = 0;
  recording_word(home) = recording_word(home + 4);
  register_exit_006c4a50(finish_server_effect_pool_005adeb0);
}

void __cdecl cpp_initializer_005adec0() {
  recording_word(effect_free_cell_00e7c120) =
      reinterpret_cast<std::uintptr_t>(effect_free_head_00e7a6f8);
}

// Server 005AE0E0..005AE163. Save the next node before dropping voice
// ownership.
void __cdecl flush_replay_effects_005ae0e0() {
  auto current = recording_word(effect_active_00e7c12c);
  while (current) {
    const auto next = model_word(current, 0x64);
    std::uint32_t empty = 0;
    copy_transition_reference(model_word(current, 0), &empty, 0);
    release_replay_ref(recording_word(&empty));
    release_replay_ref(model_word(current, 0));
    auto &free = model_word(recording_word(effect_free_cell_00e7c120), 0);
    model_word(current, 0) = free;
    free = current;
    current = next;
  }
  recording_word(effect_active_00e7c12c) = 0;
  recording_word(effect_write_00e7c130) = 0;
  recording_word(effect_read_00e7c134) = 0;
}

// 005AE170 drains queued entries before the active effects are updated.
void __cdecl update_replay_effects_005ae170() {
  for (;;) {
    const auto tail = recording_word(effect_write_00e7c130);
    if (tail == recording_word(effect_read_00e7c134))
      break;
    spawn_replay_effect_005ae1e0();
  }
  network::effect_queue_detail::refresh_active_effects(
      recording_word(effect_active_00e7c12c));
}

// 00503210..00503495 reuses the incoming argument slot as its model cursor.
__declspec(noinline) void __cdecl
update_recorded_models_00503210(std::int32_t direction) {
  auto *const cursor =
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8;
  adjust_replay_time_005aa2a0(direction);
  const auto tick = recording_word(recording_tick_00e55d90);
  for (unsigned index = 0; index != model_slots; ++index) {
    auto *const auxiliary =
        recording_auxiliary_00e4c538 + index * auxiliary_stride;
    advance_replay_auxiliary_005a0670(
        auxiliary, nullptr, tick,
        recording_word(recording_model_step_00e4c530));
  }
  update_replay_ambient_00593020(1);
  if (recording_word(recording_session_00c711d0)) {
    publish_replay_time(0xb8);
    publish_replay_time(0xc0);
  }
  update_replay_effects_005ae170();
  recording_word(cursor) = 0;
  while (next_active_replay_model_005aa160(cursor)) {
    auto model = recording_word(cursor);
    const auto index = model_word(model, 0x5b2);
    const auto auxiliary =
        reinterpret_cast<std::uintptr_t>(recording_auxiliary_00e4c538) +
        index * auxiliary_stride;
    if (recording_byte(auxiliary + 0x324) & 0x10u) { // 005A0F00.
      model_word(model, 0x5ae) = auxiliary + 0x164u;
      if (!model_word(model, 4)) {
        activate_replay_model_005a9f70(reinterpret_cast<void *>(model));
        model = recording_word(cursor);
      }
      render_replay_model_005632f0(reinterpret_cast<void *>(model), 1);
    } else {
      if (model_word(model, 4)) {
        unlink_replay_model_005aa080(reinterpret_cast<void *>(model));
        model = recording_word(cursor);
      }
      model_word(model, 0x5ae) = 0;
    }
  }
  if (static_cast<std::int32_t>(
          recording_word(recording_model_count_00e4c52c)) > 1)
    order_replay_models();
  const auto countdown = --recording_word(recording_result_countdown_00e55d94);
  if (static_cast<std::int32_t>(countdown) <= 0) {
    update_replay_results_005034a0();
    recording_word(recording_result_countdown_00e55d94) =
        static_cast<std::uint32_t>(task_get_rate_005f7760()) * 6u;
  }
}

namespace {
// 004F5480 and 00573E80 select the physics row or the published client row.
const std::uint8_t *replay_result_model(std::uint32_t identity,
                                        bool in_server) {
  if (in_server)
    return cell(0x00acbaa0 + identity * 0x2214u + 0x1186u);
  const auto row = 0x00c717a0 + identity * 206u;
  return recording_byte(reinterpret_cast<std::uintptr_t>(cell(row))) ||
                 recording_byte(reinterpret_cast<std::uintptr_t>(cell(row + 1)))
             ? cell(row + 7)
             : nullptr;
}

// 00594AE0 refreshes the 48 rows and the mirrored leader at the same stride.
void refresh_replay_result_states_00594ae0(std::uint8_t *results) {
  auto identity_slot = reinterpret_cast<std::uintptr_t>(results + 9);
  for (unsigned row = 0; row != 49; ++row, identity_slot += 10) {
    if (recording_byte(identity_slot) == 0xff)
      continue;
    const bool in_server = in_server_005f83a0();
    const auto *const model =
        replay_result_model(recording_byte(identity_slot), in_server);
    recording_byte(identity_slot - 1) =
        model ? recording_byte(reinterpret_cast<std::uintptr_t>(model + 0xa4))
              : 0;
  }
}
} // namespace

// 005034A0 publishes a valid session even if it has no model grid.
void __cdecl update_replay_results_005034a0() {
  const auto phase = recording_word(cell(0x00c05840)); // 0055A0B0
  const auto selected = recording_word(
      cell(phase == 1 ? 0x00e55d80 : 0x00c05848)); // 005AA310 or 00566D70
  auto *const results = recording_results_00e6e8dc;
  network::reset_recorded_results_00593fc0(results);
  if (selected == 0xffffffffu)
    return;
  const auto kind_slot =
      reinterpret_cast<std::uintptr_t>(cell(0x00c0599a + 0x6b + selected * 8));
  const auto kind = static_cast<std::int16_t>(recording_half(kind_slot));
  if (kind <= 0 || kind > 7)
    return;

  auto *const records = records_interface_00bdfea8; // 00538610
  using ReadGrid = network::RecordedGridView *(__thiscall *)(StartupRecords *,
                                                             std::uint32_t);
  const auto methods = recording_word(records);
  const auto read = reinterpret_cast<ReadGrid>(model_word(methods, 0x2c));
  if (auto *const source = read(records, selected)) {
    auto *const destination =
        reinterpret_cast<network::RecordedGridView *>(recording_grid_00e55d98);
    destination->copy_rows_00543470(source, 0); // Server 00542F80
    const auto seconds = static_cast<long double>(
        *reinterpret_cast<const volatile double *>(recording_elapsed_00e55d78));
    const double cutoff = static_cast<double>(seconds);
    std::uint32_t bits[2];
    std::memcpy(bits, &cutoff, sizeof(cutoff));
    if (kind == 7)
      network::rank_recorded_race_00593e50(results, source, bits[0], bits[1],
                                           0);
    else
      network::rank_recorded_best_00594150(results, source, bits[0], bits[1], 0,
                                           0); // 00593C60
  }
  recording_word(results + 0x1ee) = 0;
  recording_word(results + 0x1ea) = selected;
  refresh_replay_result_states_00594ae0(results);
}

float replay_ambient_fade_0074f9f0 = 1.0f;

namespace {
constexpr unsigned ambient_capacity = 60;
constexpr std::int32_t ambient_profile_file = 0x28;
constexpr std::int32_t ambient_profile_save = 2;
constexpr char ambient_section[] = "CrowdSound";
constexpr char ambient_profile_file_name[] = "track.ini";
constexpr auto *ambient_profile_guard = cell(0x00d8b36c);
constexpr auto *ambient_load_flag = cell(0x00d8b374);
constexpr auto *ambient_count_description = cell(0x00d8b396);
constexpr auto *ambient_position_description = cell(0x00d8b397);
using AmbientProfile = core::BoundedStringProfile<64>;
using AmbientKeyBank = char[ambient_capacity][24];
using AmbientTextBank = char[ambient_capacity][64];
using AmbientProfileBank = AmbientProfile[ambient_capacity];
static_assert(sizeof(AmbientProfile) == 0xa6 &&
              offsetof(AmbientProfile, default_value) == 0x26);
static_assert(0x00d875f8 + sizeof(AmbientProfileBank) == 0x00d89ce0);

auto &ambient_keys() {
  return *reinterpret_cast<AmbientKeyBank *>(cell(0x00d86130));
}
auto &ambient_texts() {
  return *reinterpret_cast<AmbientTextBank *>(cell(0x00d866d0));
}
auto &ambient_profiles() {
  return *reinterpret_cast<AmbientProfileBank *>(cell(0x00d875f8));
}

constexpr auto *ambient_rows = cell(0x00d89ce8);
constexpr auto *ambient_count = cell(0x00d8b378);
constexpr auto *ambient_session = cell(0x00d8b37c);
constexpr auto *ambient_sent = cell(0x00d8b380);
constexpr auto *ambient_target = cell(0x00d8b384);
constexpr auto *ambient_mix = cell(0x00d8b388);
constexpr auto *ambient_active = cell(0x00d8b38d);
constexpr auto *ambient_tick = cell(0x00d8b390);
constexpr auto *ambient_live = cell(0x00d8b394);
constexpr auto *ambient_fading = cell(0x00d8b395);
constexpr double minimum_gain = 0.0001; // 006EE6D8
constexpr float silence = 0;

volatile float &ambient_float(void *address) {
  return *static_cast<volatile float *>(address);
}
volatile std::uint8_t &ambient_flag(void *address) {
  return *static_cast<volatile std::uint8_t *>(address);
}
std::int32_t ambient_size() {
  return static_cast<std::int32_t>(recording_word(ambient_count));
}
void **ambient_slot(std::uint32_t index) {
  return reinterpret_cast<void **>(ambient_rows + index * 0x60u + 0x5c);
}

// 00592F60 destroys the string profiles, not the 00592C40 voice holders.
void __cdecl destroy_ambient_profiles_00592f60() {
  for (unsigned i = ambient_capacity; i != 0;)
    server_season_destroy_005cf7e2(&ambient_profiles()[--i].value, nullptr);
}

void start_ambient_profiles() {
  auto &guard = ambient_flag(ambient_profile_guard);
  const auto prior = guard;
  if (prior & 1)
    return;
  guard = prior | 1;
  const auto *table = track_ini_profile_methods_006eea4c();
  for (auto &profile : ambient_profiles()) {
    auto &fields =
        *reinterpret_cast<core::ProfileStartupWords *>(&profile.value);
    fields.table = table;
    core::clear_profile_startup_fields(fields);
  }
  register_exit_006c4a50(destroy_ambient_profiles_00592f60);
}

// 006D79F7 writes base-ten indices. The validated count bounds them to two
// digits.
void write_ambient_key(char *key, unsigned index) {
  std::memcpy(key, "pos_", 4);
  auto *digit = key + 4;
  if (index >= 10)
    *digit++ = static_cast<char>('0' + index / 10);
  *digit++ = static_cast<char>('0' + index % 10);
  *digit = '\0';
}

template <class Float>
unsigned ambient_compare(long double left, const volatile Float &right) {
  unsigned short status;
  if constexpr (sizeof(Float) == sizeof(float)) {
    __asm__ volatile("fcomps %2; fnstsw %%ax"
                     : "=a"(status)
                     : "t"(left), "m"(right)
                     : "st");
  } else {
    __asm__ volatile("fcompl %2; fnstsw %%ax"
                     : "=a"(status)
                     : "t"(left), "m"(right)
                     : "st");
  }
  return status;
}

bool ambient_less(unsigned status) { return (status & 0x500u) == 0x100u; }
bool ambient_greater(unsigned status) { return (status & 0x4100u) == 0; }
long double read_ambient(void *address) {
  return core::binding_load_float(ambient_float(address));
}

// 00566D90 reads the selected session, not the replay index.
std::int32_t ambient_session_kind() {
  const auto *selection = cell(0x00c05848);
  const auto *row = recording_word(selection) == 0xffffffffu
                        ? nullptr
                        : cell(0x00c05a05 + recording_word(selection) * 8);
  return static_cast<std::int16_t>(
      recording_half(reinterpret_cast<std::uintptr_t>(row)));
}

void assign_ambient(void **slot, void **source, bool retain_helper) {
  auto &holder = *static_cast<void *volatile *>(slot);
  auto &incoming = *static_cast<void *volatile *>(source);
  auto *const old = holder;
  if (old == incoming)
    return;
  release_replay_ref(reinterpret_cast<std::uintptr_t>(old));
  auto *const next = incoming;
  holder = next;
  if (retain_helper)
    retain_audio_voice_reference_00483bb0(slot);
  else if (next)
    ++model_word(reinterpret_cast<std::uintptr_t>(next), 4);
}

void clear_ambient_slot(void **slot, bool retain_helper) {
  void *empty = nullptr;
  assign_ambient(slot, &empty, retain_helper);
  release_replay_ref(
      reinterpret_cast<std::uintptr_t>(*static_cast<void *volatile *>(&empty)));
}

void clear_ambient_slots(bool retain_helper) {
  for (std::int32_t i = 0; i < ambient_size(); ++i)
    clear_ambient_slot(ambient_slot(i), retain_helper);
}

void make_ambient_slots(std::uint32_t group, bool retain_helper) {
  for (std::int32_t i = 0; i < ambient_size(); ++i) {
    auto **slot = ambient_slot(i);
    const auto position = reinterpret_cast<std::uintptr_t>(slot) - 0x58;
    const auto resource = reinterpret_cast<std::uintptr_t>(
        static_cast<void *volatile &>(sound_resources_00d8b3c8[10]));
    void *temporary;
    auto **created = construct_replay_voice_004ecbe0(
        &temporary, nullptr, resource, position, group, 0, 0, 6, 1, 0, 0, 0);
    assign_ambient(slot, created, retain_helper);
    release_replay_ref(reinterpret_cast<std::uintptr_t>(
        *static_cast<void *volatile *>(&temporary)));
    if (*static_cast<void *volatile *>(slot))
      continue;
    ambient_flag(ambient_active) = 0;
    for (std::int32_t made = 0; made < i; ++made)
      clear_ambient_slot(ambient_slot(made), false);
    return;
  }
}

// 00593160 opens group one for live races and group two during replay.
void prepare_replay_ambient_00593160(bool forced) {
  if (!forced) {
    ambient_flag(ambient_live) = 1;
    if (ambient_session_kind() ==
        static_cast<std::int32_t>(recording_word(ambient_session)))
      return;
    recording_word(ambient_session) = ambient_session_kind();
    recording_word(ambient_tick) = 0;
    recording_word(ambient_sent) = 0;
    if (ambient_session_kind() == 7) {
      recording_word(ambient_target) = 0x3ecccccdu;
      ambient_flag(ambient_active) = 1;
      make_ambient_slots(1, true);
    } else {
      ambient_flag(ambient_active) = 0;
      recording_word(ambient_target) = 0;
      clear_ambient_slots(true);
    }
    return;
  }
  const auto previous =
      ambient_compare(read_ambient(ambient_sent), minimum_gain);
  ambient_flag(ambient_live) = 0;
  recording_word(ambient_session) = 0;
  if ((ambient_less(previous) || !ambient_flag(ambient_active)) &&
      ambient_greater(
          ambient_compare(read_ambient(ambient_target), minimum_gain))) {
    recording_word(ambient_sent) = recording_word(ambient_target);
    ambient_flag(ambient_active) = 1;
    make_ambient_slots(2, false);
    return;
  }
  if (ambient_greater(
          ambient_compare(read_ambient(ambient_sent), minimum_gain)) &&
      ambient_less(
          ambient_compare(read_ambient(ambient_target), minimum_gain))) {
    ambient_flag(ambient_active) = 0;
    clear_ambient_slots(false);
  }
}

// 005934A0 rounds the scaled gain separately for each voice.
void apply_replay_ambient_gain_005934a0(volatile const float &gain,
                                        bool fixed) {
  for (std::int32_t i = 0; i < ambient_size(); ++i) {
    std::uint32_t bits;
    if (fixed)
      bits = recording_word(ambient_target);
    else
      core::binding_store_float(
          &bits, read_ambient(&replay_ambient_fade_0074f9f0) * gain);
    set_replay_voice_holder_gain_004ecca0(ambient_slot(i), nullptr, bits);
  }
}

// 00593530 records one byte even when event storage is redirected during
// playback.
void publish_replay_ambient_00593530(const volatile float &gain) {
  begin_controller_event_00501380(18);
  if (auto *const payload = static_cast<volatile std::uint8_t *>(
          reserve_controller_event_00501530(1))) {
    const auto scaled = core::binding_load_float(gain) * 255.0L;
    *payload =
        static_cast<std::uint8_t>(core::binding_truncate_integer(scaled));
  }
  commit_controller_event_00501550();
}

// 00592C40 releases the static holders in reverse order.
void __cdecl release_ambient_holders_00592c40() {
  for (unsigned i = ambient_capacity; i != 0;)
    release_replay_ref(reinterpret_cast<std::uintptr_t>(
        *static_cast<void *volatile *>(ambient_slot(--i))));
}
} // namespace

// 00592C00 initializes all 60 holders before registering their exit function.
void __cdecl cpp_initializer_00592c00() {
  for (unsigned i = 0; i != ambient_capacity; ++i)
    *static_cast<void *volatile *>(ambient_slot(i)) = nullptr;
  register_exit_006c4a50(release_ambient_holders_00592c40);
}

// 00592EE0 publishes an ambient row only after the track conversion returns.
void __cdecl add_replay_ambient_position_00592ee0(std::uint32_t x,
                                                  std::uint32_t y,
                                                  std::uint32_t z) {
  const auto count = ambient_size();
  if (count >= static_cast<std::int32_t>(ambient_capacity))
    return;
  const std::uint32_t position[]{x, y, z};
  auto *row = ambient_rows + static_cast<std::uint32_t>(count) * 0x60u;
  recording_word(row) = 0;
  write_track_position_005f53e0(row + 4, position);
  const auto next = recording_word(ambient_count);
  row = ambient_rows + next * 0x60u;
  recording_word(row + 0x18) = 0;
  recording_word(row + 0x14) = 0;
  recording_word(row + 0x10) = 0;
  recording_word(ambient_count) = next + 1;
}

// Two profile loads: first discover the count, then register that many position
// keys.
void __cdecl read_replay_ambient_profile_00592c90() {
  start_ambient_profiles();

  core::SeriesIntegerProfile number;
  std::uint32_t requested;
  server_construct_profile_005cf812(
      &number.value, nullptr, ambient_profile_file, ambient_section,
      "num_sources", reinterpret_cast<const char *>(ambient_count_description),
      ambient_profile_save, ambient_profile_save);
  number.destination = &requested;
  // 00592D0D copies the untouched count slot into both profile values.
  __asm__ volatile("" : "=m"(requested));
  const auto seed = requested;
  number.default_value = seed;
  number.current_value = seed;
  number.value.table =
      static_cast<void **>(const_cast<void *>(startup_integer_methods()));

  const auto count = [&] {
    return static_cast<std::int32_t>(
        static_cast<const volatile std::uint32_t &>(requested));
  };
  ::ProfileManager::Load(ambient_profile_file, ambient_profile_file_name);
  recording_word(ambient_count) = 0;
  if (static_cast<std::uint32_t>(count()) < ambient_capacity) {
    auto &profiles = ambient_profiles();
    auto &keys = ambient_keys();
    auto &texts = ambient_texts();
    for (std::int32_t i = 0; i < count(); ++i) {
      auto &profile = profiles[i];
      write_ambient_key(keys[i], i);
      server_season_initialize_005cf7d6(
          &profile.value, nullptr, ambient_profile_file, ambient_section,
          keys[i], reinterpret_cast<const char *>(ambient_position_description),
          ambient_profile_save, ambient_profile_save);
      profile.destination = texts[i];
      core::copy_n_006c4b00(profile.default_value, texts[i], sizeof(texts[i]));
      core::copy_n_006c4b00(profile.current_value, profile.default_value,
                            sizeof(texts[i]));
    }
    ::ProfileManager::Load(ambient_profile_file, ambient_profile_file_name);
    for (std::int32_t i = 0; i < count(); ++i)
      server_season_uninitialize_005cf7d0(&profiles[i].value, nullptr);
    for (std::int32_t i = 0; i < count(); ++i) {
      float position[3];
      if (scan_track_profile_position(texts[i], position)) {
        add_replay_ambient_position_00592ee0(
            __builtin_bit_cast(std::uint32_t, position[0]),
            __builtin_bit_cast(std::uint32_t, position[1]),
            __builtin_bit_cast(std::uint32_t, position[2]));
      }
    }
  }
  server_season_destroy_005cf7e2(&number.value, nullptr);
}

// 00572B75 calls this after the track directory and its sections are ready.
std::int32_t __cdecl load_replay_ambient_00592c60() {
  read_replay_ambient_profile_00592c90();
  replay_ambient_fade_0074f9f0 = 1.0f;
  recording_word(ambient_session) = 0;
  recording_word(ambient_mix) = 0;
  ambient_flag(ambient_load_flag) = 0;
  ambient_flag(ambient_fading) = 0;
  return 1;
}

void __cdecl clear_replay_ambient_00592f80() { clear_ambient_slots(false); }

// 00592FE0 treats the recorded byte as signed.
void __cdecl apply_replay_ambient_event_00592fe0(std::uint32_t, std::uint32_t,
                                                 const std::int8_t *payload) {
  constexpr auto step = __builtin_bit_cast(float, 0x3b808081u);
  core::binding_store_float(ambient_target,
                            static_cast<std::int32_t>(*payload) *
                                static_cast<long double>(step));
}

void __cdecl reset_replay_ambient_gain_00593000() {
  recording_word(ambient_target) = 0;
  recording_word(ambient_sent) = 0;
}

// 00593020 reuses its mode slot as the float gain for the current frame.
void __cdecl update_replay_ambient_00593020(std::int32_t mode) {
  auto &gain = ambient_float(&mode);
  auto tick = (recording_word(ambient_tick) + 1) & 0x80000003u;
  if (static_cast<std::int32_t>(tick) < 0)
    tick = ((tick - 1) | 0xfffffffcu) + 1;
  recording_word(ambient_tick) = tick;
  if (static_cast<std::uint8_t>(static_cast<volatile std::int32_t &>(mode)) !=
      0) {
    prepare_replay_ambient_00593160(true);
    apply_replay_ambient_gain_005934a0(silence, true);
    return;
  }

  bool fade = ambient_flag(ambient_fading) != 0;
  if (!fade) {
    const auto client = reinterpret_cast<std::uintptr_t>(startup_slot_00bdfeb4);
    if (recording_byte(client + 0x2c) & 4) {
      ambient_flag(ambient_fading) = 1;
      replay_ambient_fade_0074f9f0 = 1;
    } else
      fade = ambient_flag(ambient_fading) != 0;
  }
  if (fade) {
    auto &fade_gain = ambient_float(&replay_ambient_fade_0074f9f0);
    if (!ambient_greater(
            ambient_compare(core::binding_load_float(fade_gain), silence)))
      return;
    const auto next =
        core::binding_load_float(fade_gain) - static_cast<long double>(0.02f);
    core::binding_store_float(&replay_ambient_fade_0074f9f0, next);
    if (ambient_less(ambient_compare(next, silence))) {
      clear_replay_ambient_00592f80();
      gain = 0;
      publish_replay_ambient_00593530(gain);
      return;
    }
  }

  prepare_replay_ambient_00593160(false);
  gain = 0;
  if (ambient_session_kind() == 7) {
    const auto fade_target =
        (1.0L - ambient_float(ambient_target)) * ambient_float(ambient_mix);
    core::binding_store_float(&mode,
                              fade_target + ambient_float(ambient_target));
    apply_replay_ambient_gain_005934a0(gain, false);
  }
  const auto status = ambient_compare(core::binding_load_float(gain),
                                      ambient_float(ambient_sent)) &
                      0x4400u;
  if (status != 0 && status != 0x4400u)
    return;
  const auto counter = recording_word(ambient_tick);
  recording_word(ambient_sent) = recording_word(&mode);
  if (counter == 1 || ambient_less(ambient_compare(
                          core::binding_load_float(gain), minimum_gain)))
    publish_replay_ambient_00593530(gain);
}
} // namespace nr2003::server
