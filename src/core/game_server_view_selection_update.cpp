#include <cstdint>
#include <cstring>

#include "game_server_track_wrap.h"
#include "menus/sound_dispatch_voice.h"
#include "physics/model_initialize.h"
#include "physics/track_frame.h"
#include "session_model_lifecycle.h"
#include "x87_integer.h"
#include "x87_trig.h"

#if !defined(NR2003_SERVER_FOREGROUND)
#include "background_configuration_file.h"
#include "menus/audio_tick.h"
#include "menus/menu_voice_lifecycle.h"
#include "menus/sound_resource_startup.h"
#include "network/recording_events.h"
#include "network/recording_playback_reset.h"
#include "network/session_activation.h"
#include "network/session_transition.h"
#include "physics/track_coordinates.h"
namespace nr2003::network {
std::int32_t __cdecl context_mode_005c2d20(const std::uint8_t *);
std::uint32_t __cdecl selected_session_mode_index_0055a6a0();
std::uint32_t __cdecl set_selected_session_mode_index_0055a6c0(std::uint32_t);
void __cdecl lock_protected_005f5890(void *);
void __cdecl unlock_protected_005f58a0(void *);
std::int32_t __cdecl set_record_controller_stage_0055a720(std::int32_t);
} // namespace nr2003::network
#else
#include "graphics/main_model_render_selection.h"
#include "network/context_protected.h"
#include "session_model_geometry.h"
#endif

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

#if !defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::menus {
std::uint32_t __cdecl set_renderer_gamma_005d4f10(std::uint32_t);
}
#endif

#if !defined(NR2003_SERVER_FOREGROUND)
namespace nr::physics {
std::int32_t __cdecl check_default_model_00502460();
}
#endif

namespace nr2003::core {
#if defined(NR2003_SERVER_FOREGROUND)
double __cdecl server_random_uniform_005f51c0(std::uint32_t);
#else
long double __cdecl random_uniform_x87_005f56b0(unsigned) __asm__(
    "?random_uniform_005f56b0@core@nr2003@@YAXI@Z");
std::uint32_t __cdecl server_configuration_limits_enabled_0056e130();
std::int32_t __cdecl game_server_phase_00544e60();
std::int32_t __cdecl server_selection_wait_0056e170();
void __cdecl refresh_server_selection_limits_004f8dc0();
extern std::uint8_t game_server_records_00be11a7[];
extern std::uint8_t main_zero_state_00761000[0x84f000];
float __cdecl sampled_input_value_0057af30(std::int32_t);
std::uint32_t __cdecl sampled_input_is_one_0057af40(std::int32_t);
bool __cdecl input_binding_is_not_axis_0057af60(std::int32_t);
std::uint64_t __cdecl rdtsc_005cfcfc();
std::uint64_t __cdecl task_cpu_rate_005f7fb0();
void __cdecl crt_x87_pow_006c5c40();
extern volatile float cockpit_look_smoothing_0074eb94,
    cockpit_look_dead_zone_0074eb98;
extern volatile std::uint32_t renderer_gamma_0072c860;
extern volatile std::uint8_t renderer_gamma_enabled_0072c864;
void __fastcall refresh_replay_view_inputs_00569450(std::uint8_t *);
void __cdecl forward_track_position_005f5a30(void *, const void *);
void __cdecl set_track_pose_005f5a40(std::uint32_t, std::uint32_t,
                                     std::uint32_t, std::uint32_t);
std::uint32_t __cdecl write_track_angles_005f5a90(void *, std::uint32_t,
                                                  std::uint32_t, std::uint32_t);
std::uint32_t __cdecl set_track_velocity_005f5ac0(std::uint32_t, const void *,
                                                  const void *);
void __cdecl compose_replay_basis_005f6b50(float *, const float *,
                                           const float *);
void __cdecl build_replay_basis_005f6f20(float *, float, float, float);
std::uint32_t __cdecl extract_track_frame_angles_005f74c0(void *, void *,
                                                          void *, const void *);
std::int32_t __thiscall rebuild_replay_view_snapshot_00569b10(std::uint8_t *,
                                                              std::uint8_t *);
void __thiscall apply_replay_view_snapshot_audio_00569280(std::uint8_t *,
                                                          std::uint8_t *,
                                                          float);
extern std::uint8_t server_selection_cooldown_00b6e950[];
void __cdecl finalize_background_race_00567140();
std::int32_t __cdecl set_background_session_row_0055a6d0(std::int32_t);
std::int32_t __cdecl background_track_key_0055a6f0();
void __cdecl initialize_session_packets_00551800();
void __cdecl begin_background_interfaces_00539180();
void __cdecl request_foreground_action_005f79a0(void(__cdecl *)(void *, void *),
                                                void *, void *);
std::int32_t __cdecl selected_server_model_0055ab00();
std::uint8_t *__cdecl server_model_interface_00562f70(std::uint32_t);
std::uint32_t __cdecl copy_session_model_00433cb0(std::uint32_t, void *,
                                                  void *);
void __thiscall stage_begin_bank_00578610(void *) __asm__(
    "?begin_session_00578610@ServerModelBank@core@nr2003@@QAEXXZ");
void __thiscall stage_begin_engine_005a4100(
    void *, std::uint32_t, std::uint32_t,
    void *) __asm__("?begin_session_005a4100@ServerSessionEngine@core@nr2003@@"
                    "QAEXIIPAX@Z");
void __cdecl phase_four_provider_00572a10(void *, void *);
void __cdecl stage_provider_00583200();
std::uint8_t *__cdecl reset_local_replay_parameters_00559870();
void __cdecl reset_foreground_newspaper_0059f740();
void __cdecl stage_provider_005248d0(void *);
void __cdecl set_model_pit_slot_00524af0(std::uint32_t, std::uint32_t);
void __cdecl stage_provider_00501580(std::int32_t);
void __cdecl stage_provider_005b5900();
#endif
} // namespace nr2003::core

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t dedicated_mode_veto_00c5e489;
extern std::uint8_t dedicated_mode_default_00c5c3ee;
extern std::uint8_t dedicated_mode_override_00c5e495;
std::uint32_t *__cdecl server_launch_limits_0074def0();
std::int32_t __cdecl race_phase_00544970();
std::int32_t __cdecl context_index_005c2920(const std::uint8_t *);
std::int32_t __cdecl context_state_005c2850(const void *);
bool __cdecl next_state_context_005c28c0(std::uint8_t **);
std::int32_t __cdecl task_get_rate_005f7760();
std::uint32_t __cdecl interrupt_count_005f77e0();
std::uint32_t __stdcall reset_replay_snapshot_00568770(std::uintptr_t);
float __cdecl sampled_input_value_0057aa40(std::int32_t);
std::uint32_t __cdecl sampled_input_is_one_0057aa50(std::int32_t);
bool __cdecl input_binding_is_not_axis_0057aa70(std::int32_t);
std::uint64_t __cdecl rdtsc_005cf80c();
extern std::uint64_t cpu_rate_00f717c8;
extern void *renderer_00f5d8e4;
long double __cdecl crt_power_006c5750(long double, long double);
std::uint32_t __fastcall set_recording_transition_00568820(void *, void *,
                                                           std::uint32_t,
                                                           std::uint32_t,
                                                           float);
const std::uint8_t *__cdecl background_configuration_0055a190();
std::int32_t __cdecl background_track_key_0055a200();
extern volatile float cockpit_look_smoothing_0074dbfc,
    cockpit_look_dead_zone_0074dc00;
extern volatile std::uint32_t renderer_gamma_0072b860;
extern volatile std::uint8_t renderer_gamma_enabled_0072b864;
void __fastcall refresh_replay_view_inputs_00568f60(std::uint8_t *);
bool __cdecl recording_playing_00501f70();
std::uint8_t __cdecl recording_active_00500f90();
void __cdecl stop_recording_00501640();
void __cdecl set_recording_mode_00502660(std::int32_t);
void __cdecl unlink_client_model_00563240(void *);
extern void *sound_resources_00d8b3c8[41];
void **__fastcall construct_replay_voice_004ecbe0(void **, void *,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t);
void __cdecl write_track_position_005f53e0(void *, const void *);
struct TrackRangeFrame;
void __cdecl calculate_track_range_frame_005f5470(TrackRangeFrame *,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t);
std::uint32_t __cdecl write_track_angles_005f55a0(void *, std::uint32_t,
                                                  std::uint32_t, std::uint32_t);
std::uint32_t __cdecl set_track_velocity_005f55d0(std::uint32_t, const void *,
                                                  const void *);
void __cdecl compose_replay_basis_005f6660(float *, const float *,
                                           const float *);
std::uint32_t __cdecl transform_replay_vector_005f6830(float *, const float *,
                                                       const float *);
void __cdecl build_replay_basis_005f6a30(float *, float, float, float);
std::uint32_t __cdecl extract_track_frame_angles_005f6fd0(void *, void *,
                                                          void *, const void *);
std::int32_t __thiscall rebuild_replay_view_snapshot_00569620(std::uint8_t *,
                                                              std::uint8_t *);
void __thiscall apply_replay_view_snapshot_audio_00568d90(std::uint8_t *,
                                                          std::uint8_t *,
                                                          float);
float __cdecl track_length_0051692a();
void __cdecl finalize_background_race_00566c50();
void *__fastcall reset_model_aux_0059f5a0(void *);
void __cdecl initialize_session_packets_00551310();
std::int32_t __cdecl context_mode_005c2830(void *);
std::uint32_t __cdecl copy_session_model_00433cb0(std::uint32_t, void *,
                                                  void *);
void __fastcall phase_four_provider_005a3c10(void *, void *, std::uint32_t,
                                             std::uint32_t, void *);
void __cdecl phase_four_provider_00572520(void *, void *);
void __cdecl request_foreground_action_005f74b0(void(__cdecl *)(void *, void *),
                                                void *, void *);
void __cdecl reset_track_render_pool_00582d10();
std::uint8_t *__cdecl reset_local_replay_parameters_00559380();
void __cdecl stage_provider_00562b90(void *, std::uint32_t);
void __cdecl stage_provider_00538c90();
void __cdecl reset_foreground_newspaper_0059f250();
void __cdecl stage_provider_005243e0(void *);
void __cdecl set_model_pit_slot_00524600(std::uint32_t, std::uint32_t);
void __cdecl stage_provider_00501090(std::int32_t);
void __cdecl stage_provider_005b5410();
#else
namespace nr2003::network {
std::int32_t __cdecl context_index_005c2e10(const std::uint8_t *);
std::int32_t __cdecl context_state_005c2d40(const std::uint8_t *);
bool __cdecl next_state_context_005c2db0(std::uint8_t **);
std::int32_t __cdecl task_rate_005f7c50();
std::int32_t __cdecl interrupt_count_005f7cd0();
} // namespace nr2003::network
namespace nr2003::core {
std::uint8_t *__cdecl background_configuration_0055a680();
#endif
namespace {
#pragma pack(push, 1)
template <class T> struct Packed {
  T value;
};
#pragma pack(pop)

template <class T>
volatile T &field(std::uint8_t *record, unsigned offset = 0) {
  return reinterpret_cast<volatile Packed<T> *>(record + offset)->value;
}

constexpr unsigned record_stride = 0x3ec;
constexpr unsigned model_offset = 0x18f;
constexpr unsigned visited_offset = 0x196;
constexpr unsigned chosen_tick = 0x197;

#if defined(NR2003_SERVER_FOREGROUND)
std::uint8_t *cell(std::uint32_t address) {
  return server_zero_state_00760000 + (address - 0x760000);
}
std::uint8_t *records() { return cell(0x00be0088); }
std::uint8_t *cooldown() { return cell(0x00b6d9c0); }
bool next_context(std::uint8_t **p) { return next_state_context_005c28c0(p); }
auto context_state(const std::uint8_t *p) { return context_state_005c2850(p); }
auto context_index(const std::uint8_t *p) { return context_index_005c2920(p); }
auto clock() { return interrupt_count_005f77e0(); }
auto rate() { return static_cast<std::uint32_t>(task_get_rate_005f7760()); }
auto phase() { return race_phase_00544970(); }
long double random_fraction() {
  return core::server_random_uniform_005f51c0(0);
}

// Server 0056DC10/0056DC40. A veto blocks all three ways to enable selection.
bool limits_enabled() {
  return !static_cast<volatile std::uint8_t &>(dedicated_mode_veto_00c5e489) &&
         (field<std::uint8_t>(cell(0x00c5e488)) ||
          static_cast<volatile std::uint8_t &>(
              dedicated_mode_default_00c5c3ee) ||
          static_cast<volatile std::uint8_t &>(
              dedicated_mode_override_00c5e495)) &&
         field<std::uint8_t>(cell(0x00c5e48a));
}

volatile std::int32_t &launch_limit(unsigned index) {
  return reinterpret_cast<volatile std::int32_t *>(
      server_launch_limits_0074def0())[index];
}

// Server 0056DC80.
int wait_minutes() {
  auto &wait = launch_limit(1);
  const auto value = wait;
  if (value >= 0)
    return value;
  wait = 0;
  return 0;
}

std::uint8_t rating_limit(volatile std::int32_t &first,
                          volatile std::int32_t &second) {
  const auto value = first;
  if (value < 0 || second < 0)
    return 0xff;
  if (value <= 10)
    return static_cast<std::uint8_t>(value);
  first = 10;
  return 10;
}

// Server 004F88D0 reads both rating limits again for every pair.
void refresh_limits() {
  field<std::uint8_t>(cell(0x00beae69)) = 0;
  auto &latency = field<float>(cell(0x00c5e48c));
  float max_latency;
  if (latency < 0.0f) {
    latency = 0.0f;
    max_latency = 0.0f;
  } else {
    max_latency = latency;
  }
  field<float>(cell(0x00beaea9)) = max_latency;
  auto &low = field<std::int32_t>(cell(0x00c5e490));
  auto &high = launch_limit(4);
  for (unsigned i = 0; i != 4; ++i) {
    field<std::uint8_t>(cell(0x00beaead), i) = rating_limit(low, high);
    field<std::uint8_t>(cell(0x00beaeb1), i) = rating_limit(high, low);
  }
  auto &min_laps_per_incident = launch_limit(5);
  const auto value = min_laps_per_incident;
  if (value > 255)
    min_laps_per_incident = 255;
  field<std::uint8_t>(cell(0x00beaeb5)) =
      value <= 0 ? 0 : (value > 255 ? 255 : value);
}
#else
std::uint8_t *records() {
  return reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7) -
      model_offset);
}
std::uint8_t *cooldown() { return server_selection_cooldown_00b6e950; }
bool next_context(std::uint8_t **p) {
  return network::next_state_context_005c2db0(p);
}
auto context_state(const std::uint8_t *p) {
  return network::context_state_005c2d40(p);
}
auto context_index(const std::uint8_t *p) {
  return network::context_index_005c2e10(p);
}
auto clock() {
  return static_cast<std::uint32_t>(network::interrupt_count_005f7cd0());
}
auto rate() {
  return static_cast<std::uint32_t>(network::task_rate_005f7c50());
}
auto phase() { return game_server_phase_00544e60(); }
long double random_fraction() { return random_uniform_x87_005f56b0(0); }
bool limits_enabled() {
  return (server_configuration_limits_enabled_0056e130() & 0xffu) != 0;
}
int wait_minutes() { return server_selection_wait_0056e170(); }
void refresh_limits() { refresh_server_selection_limits_004f8dc0(); }
#endif

std::uint8_t *record(std::int32_t index) {
  return records() + static_cast<std::uint32_t>(index) * record_stride;
}
auto *model(std::uint8_t *row) {
  return field<std::uint8_t *>(row, model_offset);
}

void mark_updated(std::uint8_t *excluded, std::uint32_t slot) {
  std::uint8_t *context = nullptr;
  while (next_context(&context)) {
    if (context == excluded || context_state(context) != 2)
      continue;
    auto *const row = record(context_index(context));
    const auto bit = 1u << (slot & 31u);
    const auto word = (slot >> 5) * 4u;
    field<std::uint32_t>(row, 0x19b + word) &= ~bit;
    field<std::uint32_t>(row, 0x19f) &= 0xfffeffffu;
    auto &queued = field<std::uint32_t>(row, 0x1a3 + word);
    const auto pending = queued;
    if (!(pending & bit))
      queued = pending | bit;
  }
}

void update_views() {
  if (!limits_enabled())
    return;
  const auto now = static_cast<std::int32_t>(clock());
  if (field<std::int32_t>(cooldown()) > now)
    return;
  const auto interval = rate() * 3u;
  field<std::uint32_t>(cooldown()) = interval + clock();

  std::int32_t available[44], chosen[44];
  int available_count = 0, chosen_count = 0, protected_count = 0;
  std::uint8_t *context = nullptr;
  while (next_context(&context)) {
    const auto index = context_index(context);
    if (context_state(context) != 2)
      continue;
    auto *const row = record(index);
    auto *const car = model(row);
    if (!car || field<std::uint8_t>(car, 0x1232))
      continue;
    const auto flags = field<std::uint8_t>(car, 0x1234);
    if (flags & 2u)
      ++protected_count;
    if (flags & 1u)
      chosen[chosen_count++] = index;
    else if (!field<std::uint8_t>(row, visited_offset))
      available[available_count++] = index;
  }
  if (protected_count > 1)
    return;

  const auto wait = wait_minutes();
  if (wait > 0 && chosen_count > protected_count && phase() == 1) {
    for (int i = 0; i < chosen_count; ++i) {
      auto *const row = record(chosen[i]);
      if (field<std::uint8_t>(model(row), 0x1234) & 2u)
        continue;
      const auto ticks = rate() * static_cast<std::uint32_t>(wait) * 60u;
      const auto deadline = field<std::uint32_t>(row, chosen_tick) + ticks;
      if (static_cast<std::int32_t>(clock()) <=
          static_cast<std::int32_t>(deadline))
        continue;
      field<std::uint8_t>(model(row), 0x1234) &= 0xfeu;
      mark_updated(nullptr, field<std::uint32_t>(model(row), 0x5b2));
      if (i + 1 < chosen_count)
        std::memmove(chosen + i, chosen + i + 1,
                     (chosen_count - i - 1) * sizeof(chosen[0]));
      --chosen_count;
    }
  }
  if (chosen_count == 1)
    refresh_limits();
  else if (chosen_count > 1)
    return;
  if (!available_count)
    return;

  const auto initial = static_cast<std::int32_t>(
      core::binding_truncate_integer(random_fraction() * available_count));
  auto index = initial;
  do {
    index = (index + 1) % available_count;
  } while (index != initial &&
           field<std::uint8_t>(record(available[index]), visited_offset));
  auto *const row = record(available[index]);
  if (field<std::uint8_t>(row, visited_offset))
    return;
  field<std::uint8_t>(model(row), 0x1234) |= 1u;
  field<std::uint8_t>(row, visited_offset) = 1;
  const auto tick = clock();
  auto *const selected = model(row);
  field<std::uint32_t>(row, chosen_tick) = tick;
  mark_updated(nullptr, field<std::uint32_t>(selected, 0x5b2));
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto *replay_camera_banks =
    server_zero_state_00760000 + (0x00c57610 - 0x00760000);
constexpr auto *replay_track_length =
    server_zero_state_00760000 + (0x00bac988 - 0x00760000);
constexpr auto refresh_replay_view_inputs = refresh_replay_view_inputs_00568f60;
constexpr auto rebuild_replay_view_snapshot =
    rebuild_replay_view_snapshot_00569620;
constexpr auto apply_replay_view_snapshot_audio =
    apply_replay_view_snapshot_audio_00568d90;
constexpr auto replay_task_rate = task_get_rate_005f7760;
void reset_previous_snapshot(std::uint8_t *snapshot) {
  reset_replay_snapshot_00568770(reinterpret_cast<std::uintptr_t>(snapshot));
}
constexpr auto replay_input_value = sampled_input_value_0057aa40;
constexpr auto replay_input_pressed = sampled_input_is_one_0057aa50;
constexpr auto replay_input_is_digital = input_binding_is_not_axis_0057aa70;
constexpr auto replay_input_timestamp = rdtsc_005cf80c;
constexpr auto replay_input_configuration = background_configuration_0055a190;
constexpr auto &replay_look_smoothing = cockpit_look_smoothing_0074dbfc;
constexpr auto &replay_look_dead_zone = cockpit_look_dead_zone_0074dc00;
constexpr auto &replay_gamma = renderer_gamma_0072b860;
constexpr auto &replay_gamma_enabled = renderer_gamma_enabled_0072b864;
constexpr unsigned replay_phase_address = 0x00c05840,
                   replay_subphase_address = 0x00c05844;
constexpr unsigned replay_fov_degrees_address = 0x00893f58;
constexpr unsigned replay_fov_upper_address = 0x00c563dc,
                   replay_fov_lower_address = 0x00c5b2ec;
constexpr unsigned replay_input_receiver_address = 0x00c5b2f0;

// 005F7AC0 -> 005F8E50 reads the low word before the high word.
std::uint64_t replay_input_cpu_rate() {
  auto *const rate = reinterpret_cast<std::uint8_t *>(&cpu_rate_00f717c8);
  const auto low = field<std::uint32_t>(rate);
  const auto high = field<std::uint32_t>(rate, 4);
  return (std::uint64_t{high} << 32) | low;
}

long double replay_look_decay(long double exponent) {
  return crt_power_006c5750(0.5L, exponent);
}

void set_replay_transition(std::uint8_t *view, std::uint32_t kind) {
  set_recording_transition_00568820(view, nullptr, kind, 0, 0.0f);
}

// Server 005D4A20..005D4A33, retaining the renderer's thiscall and raw gamma
// word.
void set_replay_renderer_gamma(std::uint32_t gamma) {
  auto *const renderer = static_cast<void *volatile &>(renderer_00f5d8e4);
  auto **const table = field<void **>(static_cast<std::uint8_t *>(renderer));
  using SetGamma = std::uint32_t(__thiscall *)(void *, std::uint32_t);
  reinterpret_cast<SetGamma>(table[0x168 / 4])(renderer, gamma);
}
#else
std::uint8_t *cell(std::uint32_t address) {
  return main_zero_state_00761000 + (address - 0x761000);
}

constexpr auto *replay_camera_banks =
    main_zero_state_00761000 + (0x00c585a0 - 0x00761000);
constexpr auto *replay_track_length =
    main_zero_state_00761000 + (0x00bad918 - 0x00761000);
constexpr auto refresh_replay_view_inputs = refresh_replay_view_inputs_00569450;
constexpr auto rebuild_replay_view_snapshot =
    rebuild_replay_view_snapshot_00569b10;
constexpr auto apply_replay_view_snapshot_audio =
    apply_replay_view_snapshot_audio_00569280;
constexpr auto replay_task_rate = network::task_rate_005f7c50;
void reset_previous_snapshot(std::uint8_t *snapshot) {
  network::reset_session_snapshot_00568c60(snapshot);
}
constexpr auto replay_input_value = sampled_input_value_0057af30;
constexpr auto replay_input_pressed = sampled_input_is_one_0057af40;
constexpr auto replay_input_is_digital = input_binding_is_not_axis_0057af60;
constexpr auto replay_input_timestamp = rdtsc_005cfcfc;
constexpr auto replay_input_cpu_rate = task_cpu_rate_005f7fb0;
constexpr auto replay_input_configuration = background_configuration_0055a680;
constexpr auto &replay_look_smoothing = cockpit_look_smoothing_0074eb94;
constexpr auto &replay_look_dead_zone = cockpit_look_dead_zone_0074eb98;
constexpr auto &replay_gamma = renderer_gamma_0072c860;
constexpr auto &replay_gamma_enabled = renderer_gamma_enabled_0072c864;
constexpr unsigned replay_phase_address = 0x00c067d0,
                   replay_subphase_address = 0x00c067d4;
constexpr unsigned replay_fov_degrees_address = 0x00894ee8;
constexpr unsigned replay_fov_upper_address = 0x00c5736c,
                   replay_fov_lower_address = 0x00c5c27c;
constexpr unsigned replay_input_receiver_address = 0x00c5c280;
constexpr auto set_replay_renderer_gamma = menus::set_renderer_gamma_005d4f10;

// The native intrinsic consumes exponent in ST0 and base in ST1, returning ST0.
long double replay_look_decay(long double exponent) {
  __asm__ volatile("call *%[entry]"
                   : "+t"(exponent)
                   : "u"(0.5L), [entry] "r"(&crt_x87_pow_006c5c40)
                   : "st(1)", "eax", "ecx", "edx", "cc", "memory");
  return exponent;
}

void set_replay_transition(std::uint8_t *view, std::uint32_t kind) {
  reinterpret_cast<network::SessionTransition *>(view)->set_linked_00568d10(
      kind, 0, 0.0f);
}
#endif

void refresh_digital_replay_look(std::uint8_t *view) {
  field<std::uint32_t>(view, 0x354) = 0;
  const bool left = replay_input_pressed(0x54);
  const auto left_kind = field<std::int32_t>(view, 4);
  if (left) {
    if (left_kind == 1 && field<float>(view, 0x344) == 0.0f)
      set_replay_transition(view, 2);
  } else if (left_kind == 2) {
    set_replay_transition(view, 1);
  }

  const bool right = replay_input_pressed(0x55);
  const auto right_kind = field<std::int32_t>(view, 4);
  if (right) {
    if (right_kind == 1 && field<float>(view, 0x344) == 0.0f)
      set_replay_transition(view, 3);
  } else if (right_kind == 3) {
    set_replay_transition(view, 1);
  }
}

void refresh_analog_replay_look(std::uint8_t *view) {
  const volatile float right = replay_input_value(0x55);
  const auto left = replay_input_value(0x54);
  volatile float target = static_cast<long double>(right) - left;
  if (replay_look_dead_zone < 1.0f && replay_look_dead_zone > 0.0f) {
    const auto lower_threshold = -replay_look_dead_zone;
    if (lower_threshold > target) {
      const auto dead_zone = static_cast<long double>(replay_look_dead_zone);
      const auto shifted = dead_zone + target;
      target = static_cast<float>(shifted / (1.0L - replay_look_dead_zone));
    } else {
      const auto current = target;
      if (current > replay_look_dead_zone) {
        const auto sample = static_cast<long double>(target);
        const auto shifted = sample - replay_look_dead_zone;
        target = static_cast<float>(shifted / (1.0L - replay_look_dead_zone));
      } else {
        target = 0.0f;
      }
    }
  }

  auto &low = field<std::uint32_t>(view, 0x18a);
  auto &high = field<std::uint32_t>(view, 0x18e);
  const auto initial_low = low;
  const auto initial_high = high;
  const auto now = replay_input_timestamp();
  if ((initial_low | initial_high) == 0) {
    low = static_cast<std::uint32_t>(now);
    const auto initial_target = target;
    high = static_cast<std::uint32_t>(now >> 32);
    field<float>(view, 0x354) = initial_target;
    return;
  }

  const auto prior_high = high;
  const auto prior_low = low;
  const auto prior = (std::uint64_t{prior_high} << 32) | prior_low;
  const volatile double cycles =
      static_cast<double>(static_cast<std::int64_t>(now - prior));
  const auto frequency = replay_input_cpu_rate();
  constexpr auto sign = std::uint64_t{1} << 63;
  high = static_cast<std::uint32_t>(now >> 32);
  const auto magnitude =
      static_cast<long double>(static_cast<std::int64_t>(frequency & ~sign));
  const auto signed_high_bit =
      static_cast<long double>(static_cast<std::int64_t>(frequency & sign));
  low = static_cast<std::uint32_t>(now);
  const volatile float seconds =
      static_cast<float>(cycles / (magnitude - signed_high_bit));
  if (seconds > 0.0f) {
    const auto decay = replay_look_decay(
        static_cast<long double>(replay_look_smoothing) / seconds);
    const auto next = (1.0L - decay) * target;
    field<float>(view, 0x354) =
        static_cast<float>(next + decay * field<float>(view, 0x354));
  }
}

std::uint32_t cycle_replay_kind(std::int32_t kind, bool forward) {
  // Main 006EC798/006EC7F0; Server 006EB798/006EB7F0.
  constexpr std::uint32_t next[]{1, 13, 1, 1, 5, 10, 1, 1, 1, 1, 1,
                                 1, 1,  4, 1, 1, 1,  1, 1, 1, 1, 1};
  constexpr std::uint32_t previous[]{1, 10, 1, 1, 13, 4, 1, 1, 1, 1, 5,
                                     1, 1,  1, 1, 1,  1, 1, 1, 1, 1, 1};
  auto *const settings =
      const_cast<std::uint8_t *>(replay_input_configuration());
  if (field<std::uint32_t>(settings, 0x4c) & 0x00080000u)
    return 1;
  return (forward ? next : previous)[kind];
}

void adjust_replay_gamma(std::int32_t step) {
  if (!replay_gamma_enabled)
    return;
  const auto gamma = static_cast<std::int32_t>(replay_gamma);
  if (step > 0 ? gamma >= 250 : gamma <= 100)
    return;
  replay_gamma = static_cast<std::uint32_t>(gamma + step);
  const volatile float argument =
      static_cast<long double>(static_cast<std::int32_t>(replay_gamma)) * 0.01f;
  set_replay_renderer_gamma(
      __builtin_bit_cast(std::uint32_t, static_cast<float>(argument)));
}

void adjust_replay_fov(bool increase) {
  constexpr float degrees_to_radians = 0x1.1df472p-6f;
  constexpr float radians_to_degrees = 0x1.ca5dc2p+5f;
  constexpr float step = 0x1.1df46ap-6f;
  auto &fov = field<float>(cell(replay_fov_degrees_address));
  const auto radians = static_cast<long double>(fov) * degrees_to_radians;
  const auto next = increase ? radians + step : radians - step;
  volatile float argument = static_cast<float>(next);
  auto &limit = field<float>(
      cell(increase ? replay_fov_upper_address : replay_fov_lower_address));
  if (increase ? next > limit : next < limit)
    argument = limit;
  fov = static_cast<float>(static_cast<long double>(radians_to_degrees) *
                           argument);
}

void refresh_replay_inputs(std::uint8_t *view) {
  if (field<std::int32_t>(cell(replay_phase_address)) == 4) {
    auto &subphase = field<std::int32_t>(cell(replay_subphase_address));
    if (subphase == 1 || subphase == 2)
      return;
  }
  if (replay_input_is_digital(0x54))
    refresh_digital_replay_look(view);
  else
    refresh_analog_replay_look(view);

  if (replay_input_pressed(0x56)) {
    set_replay_transition(
        view, cycle_replay_kind(field<std::int32_t>(view, 4), true));
  } else if (replay_input_pressed(0x57)) {
    set_replay_transition(
        view, cycle_replay_kind(field<std::int32_t>(view, 4), false));
  }
  if (replay_input_pressed(0x71))
    adjust_replay_gamma(-1);
  if (replay_input_pressed(0x72))
    adjust_replay_gamma(1);
  if (replay_input_pressed(0x6d))
    adjust_replay_fov(true);
  if (replay_input_pressed(0x6e))
    adjust_replay_fov(false);

  auto &receiver_cell =
      field<std::uint8_t *>(cell(replay_input_receiver_address));
  auto *const initial_receiver = receiver_cell;
  const auto kind = field<std::int32_t>(view, 4);
  auto **const table = field<void **>(initial_receiver);
  const auto non_cockpit = static_cast<std::uint8_t>(kind < 1 || kind > 3);
  auto *const receiver = receiver_cell;
  using Notify = void(__thiscall *)(void *, std::uint8_t);
  field<Notify>(reinterpret_cast<std::uint8_t *>(table), 0xb4)(receiver,
                                                               non_cockpit);
}

// Main 00516DAA / Server 005168BA. The loop does not reduce positive distances.
long double forward_marker_distance(float position, float boundary) {
  auto distance = static_cast<long double>(boundary) - position;
  while (distance < 0.0L)
    distance += field<float>(replay_track_length);
  return distance;
}

// Main 00569A60/00569AD0 / Server 00569570/005695E0.
std::int32_t replay_camera_marker(std::uint8_t *bank, float position) {
  auto count = field<std::int32_t>(bank);
  auto *marker = bank + 4;
  for (std::int32_t index = 0; index < count; ++index, marker += 0x39) {
    auto *const next_marker = bank + 4 + 0x39 * ((index + 1) % count);
    const volatile float next_boundary =
        static_cast<long double>(field<float>(next_marker, 0xc)) +
        field<float>(next_marker);
    const volatile float boundary =
        static_cast<long double>(field<float>(marker, 0xc)) +
        field<float>(marker);
    const volatile float rounded_distance =
        forward_marker_distance(boundary, position);
    if (forward_marker_distance(next_boundary, position) > rounded_distance)
      return index;
    count = field<std::int32_t>(bank);
  }
  return 0;
}

// The native FST stores binary32 but leaves the unrounded value live for each
// clamp.
void slew_replay_view_angle(std::uint8_t *view) {
  auto &current = field<float>(view, 0x344);
  auto &target = field<float>(view, 0x348);
  if (current < target) {
    const auto step =
        1.0L / (static_cast<long double>(replay_task_rate()) * 0.1f);
    const auto next = step + current;
    current = static_cast<float>(next);
    if (next > target)
      field<std::uint32_t>(view, 0x344) = field<std::uint32_t>(view, 0x348);
  } else if (current > target) {
    const auto step =
        1.0L / (static_cast<long double>(replay_task_rate()) * 0.1f);
    const auto next = current - step;
    current = static_cast<float>(next);
    if (next < target)
      field<std::uint32_t>(view, 0x344) = field<std::uint32_t>(view, 0x348);
  }

  constexpr float max_angle = 0x1.921fb6p-1f;
  auto &angle = field<float>(view, 0x34c);
  if (current <= 0.0f) {
    angle = 0.0f;
  } else if (current < 1.0f) {
    if (target == 0.0f) {
      const auto value = static_cast<long double>(current);
      angle = static_cast<float>((value * value) * max_angle);
    } else {
      const auto complement = 1.0L - current;
      angle = static_cast<float>((1.0L - complement * complement) * max_angle);
    }
  } else {
    angle = max_angle;
  }
}

// Packed camera records and replay state are specific to each image.
#if defined(NR2003_SERVER_FOREGROUND)
constexpr unsigned wide_camera = 0xc5b200, high_camera = 0xc5b1d8;
constexpr unsigned offset_camera = 0xc575dc, chase_camera = 0xc5b228;
constexpr unsigned fixed_cameras = 0xc563e8, grid_cameras = 0xc564c0;
constexpr unsigned stationary_velocity = 0xc5b300;
constexpr unsigned replay_speed = 0xb8d61a;
// 005F5540 tail-jumps to 005F53E0; 005F5550 forwards the four stack words to
// 005F5470.
constexpr auto camera_position = write_track_position_005f53e0;
void camera_pose(std::uint32_t frame, std::uint32_t x, std::uint32_t y,
                 std::uint32_t z) {
  calculate_track_range_frame_005f5470(
      reinterpret_cast<TrackRangeFrame *>(frame), x, y, z);
}
constexpr auto camera_angles = write_track_angles_005f55a0;
constexpr auto camera_velocity = set_track_velocity_005f55d0;
constexpr auto camera_transform = transform_replay_vector_005f6830;
constexpr auto camera_basis = build_replay_basis_005f6a30;
constexpr auto camera_compose = compose_replay_basis_005f6660;
constexpr auto camera_extract_angles = extract_track_frame_angles_005f6fd0;
constexpr auto replay_playing = recording_playing_00501f70;
constexpr auto make_chase_voice = construct_replay_voice_004ecbe0;
constexpr auto release_chase_voice = release_replay_voice_holder_004ecc70;
auto &chase_sound = sound_resources_00d8b3c8[40];
#else
constexpr unsigned wide_camera = 0xc5c190, high_camera = 0xc5c168;
constexpr unsigned offset_camera = 0xc5856c, chase_camera = 0xc5c1b8;
constexpr unsigned fixed_cameras = 0xc57378, grid_cameras = 0xc57450;
constexpr unsigned stationary_velocity = 0xc5c290;
constexpr unsigned replay_speed = 0xb8e5aa, wrap_lower = 0xba7218,
                   wrap_upper = 0xbad934;
constexpr auto camera_position = forward_track_position_005f5a30;
constexpr auto camera_pose = set_track_pose_005f5a40;
constexpr auto camera_angles = write_track_angles_005f5a90;
constexpr auto camera_velocity = set_track_velocity_005f5ac0;
constexpr auto camera_transform = menus::transform_audio_voice_vector_005f6d20;
constexpr auto camera_basis = build_replay_basis_005f6f20;
constexpr auto camera_compose = compose_replay_basis_005f6b50;
constexpr auto camera_extract_angles = extract_track_frame_angles_005f74c0;
bool replay_playing() {
  return (nr::physics::check_default_model_00502460() & 0xff) != 0;
}
constexpr auto make_chase_voice = menus::create_menu_voice_holder_004ed0d0;
void release_chase_voice(void **holder) {
  network::release_session_object_holder_004ed160(holder);
}
auto &chase_sound = menus::sound_resources_00d8c358[40];
#endif

using core::binding_atan;
using core::binding_tan;
using Word = std::uint32_t;
using Bytes = std::uint8_t;
constexpr float camera_radians_per_degree = 0x1.1df472p-6f;

Word float_word(float value) { return __builtin_bit_cast(Word, value); }
Word pointer_word(const void *value) {
  return reinterpret_cast<std::uintptr_t>(value);
}

void copy_camera_vector(Bytes *output, Bytes *source) {
  for (unsigned i = 0; i != 12; i += 4)
    field<Word>(output, i) = field<Word>(source, i);
}

void add_camera_vector(Bytes *output, Bytes *left, Bytes *right) {
  const auto x =
      static_cast<long double>(field<float>(left)) + field<float>(right);
  const auto y =
      static_cast<long double>(field<float>(left, 4)) + field<float>(right, 4);
  const auto z =
      static_cast<long double>(field<float>(left, 8)) + field<float>(right, 8);
  field<float>(output) = static_cast<float>(x);
  field<float>(output, 4) = static_cast<float>(y);
  field<float>(output, 8) = static_cast<float>(z);
}

Bytes *linked_camera_model(Bytes *link) { return field<Bytes *>(link, 0x5ae); }
const float *camera_model_basis(Bytes *link) {
  return reinterpret_cast<const float *>(linked_camera_model(link) + 0x58);
}

void place_linked_camera(Bytes *frame, Bytes *link, float (&world)[3],
                         const float *local) {
  camera_transform(world, camera_model_basis(link), local);
  auto *const bytes = reinterpret_cast<Bytes *>(world);
  add_camera_vector(bytes, bytes, linked_camera_model(link));
  camera_position(frame, world);
}

void set_linked_camera_angles(Bytes *frame, Bytes *link, float yaw, float pitch,
                              float roll) {
  float rotation[9];
  camera_basis(rotation, yaw, pitch, roll);
  camera_compose(rotation, camera_model_basis(link), rotation);
  Word out_yaw, out_pitch, out_roll;
  camera_extract_angles(&out_yaw, &out_pitch, &out_roll, rotation);
  camera_angles(frame, out_yaw, out_pitch, out_roll);
}

void set_linked_camera_velocity(Bytes *frame, Bytes *link) {
  auto *const model = linked_camera_model(link);
  camera_velocity(pointer_word(frame), model + 0xc, model + 0x8c);
}

// Main 00569BAC / Server 005696BC. Both initialized offset triples have only
// static read refs.
void rebuild_cockpit_camera(Bytes *view, Bytes *frame, Bytes *link) {
  static const volatile float offset[]{0.1f, 0.0f,
                                       0.1f}; // 0074EBBC / 0074DC24.
  const auto x =
      static_cast<long double>(field<float>(link, 0x153c)) + offset[0];
  const auto y =
      static_cast<long double>(field<float>(link, 0x1540)) + offset[1];
  const auto z =
      static_cast<long double>(field<float>(link, 0x1544)) + offset[2];
  float position[]{static_cast<float>(x), static_cast<float>(y),
                   static_cast<float>(z)};
  place_linked_camera(frame, link, position, position);
  const volatile float roll =
      static_cast<long double>(field<float>(link, 0x1550)) -
      field<float>(link, 0x1538);
  const volatile float pitch =
      static_cast<long double>(field<float>(link, 0x154c)) -
      field<float>(link, 0x1534);
  const auto yaw_base = static_cast<long double>(field<float>(view, 0x350)) *
                        field<float>(view, 0x34c);
  const auto yaw_analog =
      static_cast<long double>(field<float>(view, 0x354)) * 0x1.921fb6p-1f;
  set_linked_camera_angles(
      frame, link, static_cast<float>(yaw_base - yaw_analog), pitch, roll);
  set_linked_camera_velocity(frame, link);
}

void rebuild_height_camera(Bytes *frame, Bytes *link, Bytes *preset) {
  float local[]{field<float>(preset), field<float>(preset, 4), 0.0f};
  float position[3];
  camera_transform(position, camera_model_basis(link), local);
  auto *const bytes = reinterpret_cast<Bytes *>(position);
  add_camera_vector(bytes, bytes, linked_camera_model(link));
  const auto height = static_cast<long double>(field<float>(preset, 0x18)) +
                      field<float>(preset, 8);
  position[2] = static_cast<float>(
      height + field<float>(linked_camera_model(link), 0x20));
  camera_position(frame, position);
  const auto roll = field<Word>(preset, 0x14);
  const auto pitch = field<Word>(preset, 0x10);
  const auto yaw = static_cast<long double>(field<float>(link, 0x1530)) +
                   field<float>(preset, 0xc);
  camera_angles(frame, float_word(static_cast<float>(yaw)), pitch, roll);
  set_linked_camera_velocity(frame, link);
}

void rebuild_offset_camera(Bytes *frame, Bytes *link, Bytes *preset,
                           const float *offset) {
  float position[3];
  place_linked_camera(frame, link, position, offset);
  const auto roll = field<float>(preset, 0x14);
  const auto pitch = field<float>(preset, 0x10);
  const auto yaw = field<float>(preset, 0xc);
  set_linked_camera_angles(frame, link, yaw, pitch, roll);
  set_linked_camera_velocity(frame, link);
}

// Main 0056A940 / Server 0056A450 takes the frame, not the containing snapshot.
void update_camera_focal_scale(Bytes *frame) {
  const auto half_angle =
      static_cast<long double>(field<float>(frame, 0x98)) * 0.5f;
  const auto scale = 1.0 / binding_tan(half_angle);
  field<float>(frame, 0xa4) =
      scale < 0.5f ? 0.5f : (scale > 20.0f ? 20.0f : static_cast<float>(scale));
}

void rebuild_fixed_camera(Bytes *snapshot, Bytes *frame, unsigned index) {
  auto *const preset = cell(fixed_cameras + 0x24 * index);
  camera_position(frame, preset);
  const auto roll = field<Word>(preset, 0x14);
  const auto pitch = field<Word>(preset, 0x10);
  const auto yaw = field<Word>(preset, 0xc);
  camera_angles(frame, yaw, pitch, roll);
  auto *const zero = cell(stationary_velocity);
  camera_velocity(pointer_word(frame), zero, zero);
  copy_camera_vector(snapshot + 0xa4, preset + 0x18);
  update_camera_focal_scale(frame);
}

// Main 00500860 / Server 00500370 return ST0, rereading speed on the direct
// path.
long double replay_clock_multiplier() {
  if (!replay_playing())
    return 0.0L;
  auto *const speed_cell = cell(replay_speed);
  const auto word = field<Word>(speed_cell);
  if (!word)
    return 0.0L;
  if (!field<Bytes>(speed_cell, 4))
    return field<std::int32_t>(speed_cell);
  const auto adjusted = static_cast<std::int32_t>(
      word + (static_cast<std::int32_t>(word) < 0 ? -1u : 1u));
  return 1.0L / adjusted;
}

float chase_frame_step() {
  if (!replay_playing())
    return static_cast<float>(1.0L / replay_task_rate());
  const volatile float multiplier = replay_clock_multiplier();
  volatile float magnitude =
      __builtin_bit_cast(float, float_word(multiplier) & 0x7fffffffu);
  if ((replay_input_pressed(0x62) & 0xffu) ||
      (replay_input_pressed(0x5e) & 0xffu))
    magnitude = static_cast<float>(30.0L / replay_task_rate());
  return static_cast<float>(static_cast<long double>(magnitude) /
                            replay_task_rate());
}

void attach_chase_camera_voice(Bytes *snapshot) {
  auto &holder = field<Bytes *>(snapshot, 0x18e);
  if (auto *const old = holder; old && field<Word>(old, 8))
    return;
  auto &sound = static_cast<void *volatile &>(chase_sound);
  if (!sound)
    return;
  const Word mode = replay_playing() ? 2u : 1u;
  void *temporary;
  auto **const replacement =
      make_chase_voice(&temporary, nullptr, pointer_word(sound), 0, mode, 0,
                       0x3f800000u, 6, 0, 0, 0, 0);
  auto *const previous = holder;
  if (previous != *static_cast<void *volatile *>(replacement)) {
    if (previous) {
      auto &count = field<Word>(previous, 4);
      const Word remaining = count - 1u;
      count = remaining;
      if (remaining == 0) {
        using Delete = void(__thiscall *)(Bytes *, Word);
        field<Delete>(field<Bytes *>(previous))(previous, 1);
      }
    }
    auto *const next =
        static_cast<Bytes *>(*static_cast<void *volatile *>(replacement));
    holder = next;
    if (next)
      field<Word>(next, 4) += 1u;
  }
  release_chase_voice(&temporary);
}

void camera_aim(const float (&delta)[3], float &yaw, float &pitch) {
  yaw = static_cast<float>(binding_atan(delta[1], delta[0]));
  const auto y = static_cast<long double>(delta[1]);
  const auto x = static_cast<long double>(delta[0]);
  pitch = static_cast<float>(binding_atan(-static_cast<long double>(delta[2]),
                                          __builtin_sqrtl(y * y + x * x)));
}

// Main 0056A052 / Server 00569B62. Persistent chase position and velocity are
// packed.
void rebuild_chase_camera(Bytes *snapshot, Bytes *frame, Bytes *link) {
  auto *const position = snapshot + 0x16d;
  auto *const velocity = snapshot + 0x179;
  auto *const settings = cell(chase_camera);
  auto *const model_position = linked_camera_model(link) + 0x18;
  float dx = static_cast<long double>(field<float>(position)) -
             field<float>(model_position);
  float dy = static_cast<long double>(field<float>(position, 4)) -
             field<float>(model_position, 4);
  float height_delta = static_cast<long double>(field<float>(position, 8)) -
                       field<float>(model_position, 8);
  const auto radial =
      static_cast<long double>(dy) * dy + static_cast<long double>(dx) * dx;
  const volatile float radial_word = static_cast<float>(radial);
  long double desired_x = 0.0L, desired_y = 0.0L;
  if (radial > 62500.0f ||
      static_cast<long double>(field<float>(settings)) * 0.5f > height_delta ||
      static_cast<long double>(field<float>(settings)) * 1.5f < height_delta) {
    float offset[]{0x1.1ad7c2p+4f, 0x1.1ad7c2p+4f, field<float>(settings)};
    add_camera_vector(position, reinterpret_cast<Bytes *>(offset),
                      linked_camera_model(link) + 0x18);
    height_delta = field<float>(settings);
    copy_camera_vector(velocity, linked_camera_model(link) + 0xc);
    field<Word>(velocity, 8) = 0;
    desired_x = field<float>(velocity);
    desired_y = field<float>(velocity, 4);
  } else if (!(radial_word <= 625.0f)) {
    volatile float gain = (static_cast<long double>(radial_word) - 625.0f) *
                          0x1.0f259cp-16f * 275.0f;
    if (radial_word > 0.01f)
      gain = static_cast<float>(
          -(static_cast<long double>(gain) / __builtin_sqrtl(radial_word)));
    if (__builtin_bit_cast(float, float_word(dx) & 0x7fffffffu) < 25.0f)
      dx = 0.0f;
    if (__builtin_bit_cast(float, float_word(dy) & 0x7fffffffu) < 25.0f)
      dy = 0.0f;
    desired_y = static_cast<long double>(gain) * dy;
    desired_x = static_cast<long double>(gain) * dx;
  }

  const volatile float desired_z =
      static_cast<long double>(field<float>(settings)) - height_delta;
  float acceleration[]{
      static_cast<float>(desired_x - field<float>(velocity)),
      static_cast<float>(desired_y - field<float>(velocity, 4)),
      static_cast<float>(static_cast<long double>(desired_z) -
                         field<float>(velocity, 8))};
  const auto z2 = static_cast<long double>(acceleration[2]) * acceleration[2];
  const auto y2 = static_cast<long double>(acceleration[1]) * acceleration[1];
  const auto x2 = static_cast<long double>(acceleration[0]) * acceleration[0];
  const auto length = __builtin_sqrtl((z2 + y2) + x2);
  constexpr float max_acceleration = 0x1.39999ap+6f;
  if (length > max_acceleration) {
    const auto factor = max_acceleration / length;
    for (auto &component : acceleration)
      component = static_cast<float>(component * factor);
  }
  const volatile float seconds = chase_frame_step();
  for (auto &component : acceleration)
    component =
        static_cast<float>(static_cast<long double>(component) * seconds);
  add_camera_vector(velocity, reinterpret_cast<Bytes *>(acceleration),
                    velocity);
  float step[3];
  for (unsigned i = 0; i != 3; ++i)
    step[i] = static_cast<float>(static_cast<long double>(seconds) *
                                 field<float>(velocity, i * 4));
  add_camera_vector(position, reinterpret_cast<Bytes *>(step), position);

  auto *const model = linked_camera_model(link);
  const float delta[]{
      static_cast<float>(static_cast<long double>(field<float>(model)) -
                         field<float>(position)),
      static_cast<float>(static_cast<long double>(field<float>(model, 4)) -
                         field<float>(position, 4)),
      static_cast<float>(static_cast<long double>(field<float>(model, 8)) -
                         field<float>(position, 8))};
  float yaw, pitch;
  camera_aim(delta, yaw, pitch);
  camera_position(frame, position);
  camera_velocity(pointer_word(frame), velocity, cell(stationary_velocity));
  camera_angles(frame, float_word(yaw), float_word(pitch), 0);
  copy_camera_vector(snapshot + 0xa4, settings + 4);
  field<float>(snapshot, 0xb0) = 10.0f;
  attach_chase_camera_voice(snapshot);
}

// Main 00516D3A / Server 0051684A: one signed correction, not the marker-search
// loop.
long double signed_camera_distance(float from, float to) {
#if defined(NR2003_SERVER_FOREGROUND)
  return nr2003::server::track_pair_wrap_0051684a(
      __builtin_bit_cast(std::uint32_t, from),
      __builtin_bit_cast(std::uint32_t, to));
#else
  auto distance = static_cast<long double>(to) - from;
  if (distance < field<float>(cell(wrap_lower)))
    distance += field<float>(replay_track_length);
  else if (distance > field<float>(cell(wrap_upper)))
    distance -= field<float>(replay_track_length);
  return distance;
#endif
}

// Main 0056A5BE / Server 0056A0CE. Mode 1 keeps three lens words; mode 2 only
// the first.
void rebuild_marker_camera(Bytes *snapshot, Bytes *frame, Bytes *link,
                           unsigned index) {
  const auto track_position =
      field<float>(linked_camera_model(field<Bytes *>(snapshot, 8)), 0x3c);
  const auto selected = field<std::int32_t>(snapshot, 0x161 + index * 4u);
  auto *const bank = replay_camera_banks + 0xe44 * index;
  auto *const marker = bank + 4 + 0x39 * selected;
  field<Bytes>(snapshot, 0x185) = field<Bytes>(marker, 0x38);
  const auto z = field<Word>(marker, 8);
  const auto y = field<Word>(marker, 4);
  const auto x = field<Word>(marker);
  camera_pose(pointer_word(frame), x, y, z);
  auto *const zero = cell(stationary_velocity);
  camera_velocity(pointer_word(frame), zero, zero);
  auto *const lens = snapshot + 0xa4;
  if (field<Word>(marker, 0x10) == 1) {
    const auto roll = field<Word>(marker, 0x28);
    const auto pitch = field<Word>(marker, 0x24);
    const auto yaw = field<Word>(marker, 0x20);
    camera_angles(frame, yaw, pitch, roll);
    field<Word>(lens) = field<Word>(marker, 0x2c);
    field<Word>(lens, 4) = field<Word>(marker, 0x30);
    const auto lens_roll = field<Word>(marker, 0x34);
    field<Bytes>(snapshot, 0x15f) = 0;
    field<Word>(lens, 8) = lens_roll;
  } else {
    auto *const model = linked_camera_model(link);
    float delta[3];
    delta[0] = static_cast<float>(
        static_cast<long double>(field<float>(model)) - field<float>(frame));
    const auto dy = static_cast<long double>(field<float>(model, 4)) -
                    field<float>(frame, 4);
    const auto next_index =
        static_cast<std::int32_t>(static_cast<Word>(selected) + 1u) %
        field<std::int32_t>(bank);
    delta[1] = static_cast<float>(dy);
    delta[2] =
        static_cast<float>(static_cast<long double>(field<float>(model, 8)) -
                           field<float>(frame, 8));
    auto *const next_marker = bank + 4 + 0x39 * next_index;
    float yaw, pitch;
    camera_aim(delta, yaw, pitch);
    camera_angles(frame, float_word(yaw), float_word(pitch), 0);
    if (field<Word>(marker, 0x10) == 2) {
      copy_camera_vector(lens, marker + 0x2c);
    } else {
      const auto distance =
          signed_camera_distance(track_position, field<float>(marker));
      long double fraction;
      unsigned zoom_offset;
      if (distance > 0.0L) {
        const auto negative_span =
            -static_cast<long double>(field<float>(marker, 0xc));
        fraction = -((negative_span - distance) / field<float>(marker, 0xc));
        zoom_offset = 0x14;
      } else {
        const auto start = field<float>(marker);
        const volatile float first_end =
            static_cast<long double>(field<float>(next_marker)) +
            field<float>(next_marker, 0xc);
        const volatile float span = signed_camera_distance(start, first_end);
        const volatile float second_end =
            static_cast<long double>(field<float>(next_marker)) +
            field<float>(next_marker, 0xc);
        fraction = (static_cast<long double>(span) -
                    signed_camera_distance(track_position, second_end)) /
                   span;
        zoom_offset = 0x18;
      }
      field<Word>(lens) = 0x3fae3da8u;
      field<Word>(lens, 4) = 0;
      field<Word>(lens, 8) = 0xbe000000u;
      const auto dy64 = static_cast<long double>(delta[1]);
      const auto dx64 = static_cast<long double>(delta[0]);
      const auto dz64 = static_cast<long double>(delta[2]);
      const auto fov = binding_atan(
          2.0, __builtin_sqrtl((dy64 * dy64 + dx64 * dx64) + dz64 * dz64));
      const auto change =
          static_cast<long double>(field<float>(marker, zoom_offset + 4)) -
          field<float>(marker, zoom_offset);
      const auto zoom = change * fraction + field<float>(marker, zoom_offset);
      field<float>(lens) = static_cast<float>(fov / zoom);
    }
    field<Word>(lens, 4) = 0;
    field<Word>(lens, 8) = 0;
  }
  update_camera_focal_scale(frame);
}

void clamp_snapshot_fov(Bytes *snapshot) {
  const auto minimum =
      static_cast<long double>(camera_radians_per_degree) * 0.25f;
  const auto maximum =
      static_cast<long double>(camera_radians_per_degree) * 110.0f;
  auto &fov = field<float>(snapshot, 0xa4);
  if (minimum > fov)
    fov = static_cast<float>(minimum);
  else if (maximum < fov)
    fov = static_cast<float>(maximum);
}

// Main 00569B10..0056A8F3 / Server 00569620..0056A403: 21 selectors, 12 native
// targets.
std::int32_t rebuild_snapshot(Bytes *view, Bytes *snapshot) {
  const auto initial_kind = field<std::int32_t>(snapshot);
  field<Bytes>(snapshot, 0x15f) =
      initial_kind == 16 || (initial_kind >= 19 && initial_kind <= 21);
  const auto delay_kind = field<std::int32_t>(snapshot);
  field<Bytes>(snapshot, 0x185) = 0;
  if (!delay_kind)
    return 0;
  auto &delay = field<Word>(view, 0x340);
  const auto remaining = delay - 1u;
  delay = remaining;
  if (static_cast<std::int32_t>(remaining) >= 0)
    return 0;

  const auto link_kind = field<std::int32_t>(snapshot);
  auto *const link = field<Bytes *>(snapshot, 8);
  auto *const frame = snapshot + 0xc;
  if (link_kind != 17 && link_kind != 18 && (!link || !field<Word>(link, 4))) {
    if (field<Bytes>(snapshot, 0x15e))
      return 0;
    rebuild_fixed_camera(snapshot, frame, 0);
    clamp_snapshot_fov(snapshot);
    return 1;
  }
  const auto kind = field<std::int32_t>(snapshot);
  switch (kind) {
  case 1:
  case 2:
  case 3:
    rebuild_cockpit_camera(view, frame, link);
    break;
  case 4:
  case 6:
  case 8:
    rebuild_height_camera(frame, link,
                          cell(kind == 8 ? high_camera : wide_camera));
    break;
  case 5:
  case 7: {
    auto *const preset = cell(offset_camera);
    const float offset[]{field<float>(preset), field<float>(preset, 4),
                         field<float>(preset, 0x18)};
    rebuild_offset_camera(frame, link, preset, offset);
    break;
  }
  case 10:
  case 11:
  case 12:
  case 13:
  case 14:
  case 15: {
    auto *const selected = field<Bytes *>(view, 0xc);
    const auto row = field<Word>(selected, 0x596);
    const auto column = field<Word>(selected, 0x592);
    const auto index = (column + row * 4u) * 6u + static_cast<Word>(kind - 10);
    auto *const preset = cell(grid_cameras + 0x24 * index);
    rebuild_offset_camera(frame, link, preset,
                          reinterpret_cast<const float *>(preset));
    break;
  }
  case 16:
    rebuild_chase_camera(snapshot, frame, link);
    break;
  case 17:
  case 18:
    rebuild_fixed_camera(snapshot, frame, static_cast<unsigned>(kind - 17));
    break;
  case 19:
  case 20:
  case 21:
    rebuild_marker_camera(snapshot, frame, link,
                          static_cast<unsigned>(kind - 19));
    break;
  default:
    return 0;
  }
  if (kind < 9 || (kind >= 10 && kind <= 15)) {
    auto &height = field<float>(snapshot, 0x14);
    const auto separation =
        static_cast<long double>(height) - field<float>(snapshot, 0x2c);
    if (kind >= 4 && kind <= 8) {
      field<float>(snapshot, 0xb0) = 0.4f;
      if (separation < 1.0f)
        height = static_cast<float>(
            static_cast<long double>(field<float>(snapshot, 0x2c)) + 1.0f);
    } else {
      field<float>(snapshot, 0xb0) = 0.2f;
      if (separation < 0.07f) {
        field<Bytes>(snapshot, 0x15e) = 0;
        return 0;
      }
    }
  }
  clamp_snapshot_fov(snapshot);
  return 1;
}

void update_replay_view(std::uint8_t *view) {
  refresh_replay_view_inputs(view);
  auto *const active = view + 4;
  auto *const previous = view + 0x196;
  auto &blend = field<float>(view, 0x338);
  if (blend < 1.0f) {
    const auto next =
        static_cast<long double>(field<float>(view, 0x33c)) + blend;
    blend = static_cast<float>(next);
    if (next >= 1.0L) {
      reset_previous_snapshot(previous);
      blend = 1.0f;
    }
  }

  const auto kind = field<std::int32_t>(active);
  if (kind >= 19 && kind <= 21) {
    if (auto *const link = field<std::uint8_t *>(view, 0xc);
        link && field<std::uint32_t>(link, 4)) {
      auto *const model = field<std::uint8_t *>(link, 0x5ae);
      const auto position = field<float>(model, 0x3c);
      const auto bank = kind - 19;
      field<std::int32_t>(view, 0x165 + 4 * bank) =
          replay_camera_marker(replay_camera_banks + 0xe44 * bank, position);
    }
  }

  if (rebuild_replay_view_snapshot(view, active))
    field<std::uint8_t>(view, 0x162) = 1;
  if (blend < 1.0f && rebuild_replay_view_snapshot(view, previous))
    field<std::uint8_t>(view, 0x2f4) = 1;

  const auto gain = static_cast<long double>(field<float>(view));
  apply_replay_view_snapshot_audio(view, active,
                                   static_cast<float>(gain * blend));
  if (blend < 1.0f)
    apply_replay_view_snapshot_audio(
        view, previous,
        static_cast<float>((1.0L - blend) * field<float>(view)));

  const auto active_kind = field<std::int32_t>(active);
  if (active_kind >= 1 && active_kind <= 3)
    slew_replay_view_angle(view);
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr unsigned stage_session_clock = 0x00c05854;
constexpr unsigned stage_clock = 0x00c07810;
constexpr unsigned stage_aux = 0x00c07818;
constexpr unsigned stage_models = 0x00c110a0;
constexpr unsigned stage_context = 0x00c07204;
constexpr unsigned stage_engine_enabled = 0x00c07208;
constexpr unsigned stage_engine = 0x00e0a798;
constexpr auto stage_finalize = finalize_background_race_00566c50;
constexpr auto stage_rate = task_get_rate_005f7760;
constexpr auto stage_reset_aux = reset_model_aux_0059f5a0;
constexpr auto &stage_one = session_one_006e87d8;
constexpr auto stage_initialize_packets = initialize_session_packets_00551310;
constexpr auto stage_reset_packet = stage_provider_00562b90;
constexpr auto stage_track_length = track_length_0051692a;
constexpr auto stage_configuration = background_configuration_0055a190;
constexpr auto stage_lock = lock_protected_005f53a0;
constexpr auto stage_unlock = unlock_protected_005f53b0;
constexpr auto stage_request_foreground = request_foreground_action_005f74b0;
constexpr auto stage_foreground_callback = phase_four_provider_00572520;
constexpr auto stage_begin_interfaces = stage_provider_00538c90;
constexpr auto stage_reset_tables = stage_provider_00584fb0;
constexpr auto stage_reset_scene = reset_track_render_pool_00582d10;
constexpr auto stage_reset_parameters = reset_local_replay_parameters_00559380;
constexpr auto stage_reset_state = reset_foreground_newspaper_0059f250;
constexpr auto stage_set_model = stage_provider_005243e0;
constexpr auto stage_set_model_slot = set_model_pit_slot_00524600;
constexpr auto stage_restart_recording = stage_provider_00501090;
constexpr auto stage_after_recording = stage_provider_005b5410;

auto stage_selection_index() {
  return field<std::int32_t>(cell(0x00c05848));
} // 0055A1B0
void stage_set_selection(std::int32_t row, std::uint32_t mode,
                         std::uint32_t stage) {
  field<std::int32_t>(cell(0x00c05848)) = row;
  field<std::uint32_t>(cell(0x00c0584c)) = mode;
  field<std::uint32_t>(cell(0x00c05850)) = stage;
  field<std::uint32_t>(cell(stage_session_clock)) = 0;
  field<std::uint32_t>(cell(stage_session_clock), 4) = 0;
}
auto stage_context_mode() {
  return context_mode_005c2830(field<void *>(cell(stage_context)));
}
void stage_begin_bank() { // 00578120
  field<std::uint32_t>(cell(0x00c73e90), 0x6c14) = 0;
  field<std::uint32_t>(cell(0x00d34964)) = 0;
  field<std::uint8_t>(cell(0x00cb6368)) = 0;
  field<std::uint8_t>(cell(0x00c73e90), 0x995c) = 0;
}
void stage_begin_engine(std::int32_t row) {
  const auto key = background_track_key_0055a200();
  phase_four_provider_005a3c10(cell(stage_engine), nullptr, row, key,
                               cell(0x00c061e0));
}
auto stage_selected_model() {
  return model_render_record_00562a80(selected_model_index_0055a610());
}
#else
constexpr unsigned stage_session_clock = 0x00c067e4;
constexpr unsigned stage_clock = 0x00c087a0;
constexpr unsigned stage_aux = 0x00c087a8;
constexpr unsigned stage_models = 0x00c12030;
constexpr unsigned stage_engine_enabled = 0x00c08198;
constexpr unsigned stage_engine = 0x00e0b728;
constexpr auto stage_finalize = finalize_background_race_00567140;
constexpr auto stage_rate = network::task_rate_005f7c50;
constexpr auto stage_reset_aux = nr::physics::initialize_model_aux_0059fa90;
constexpr auto &stage_one = nr::physics::track_one_006e97d8;
constexpr auto stage_initialize_packets = initialize_session_packets_00551800;
constexpr auto stage_reset_packet = network::reset_model_packet_00563080;
constexpr auto stage_track_length = nr::physics::track_length_00516e1a;
constexpr auto stage_configuration = background_configuration_0055a680;
constexpr auto stage_lock = network::lock_protected_005f5890;
constexpr auto stage_unlock = network::unlock_protected_005f58a0;
constexpr auto stage_request_foreground = request_foreground_action_005f79a0;
constexpr auto stage_foreground_callback = phase_four_provider_00572a10;
constexpr auto stage_begin_interfaces = begin_background_interfaces_00539180;
constexpr auto stage_reset_tables = stage_provider_005854a0;
constexpr auto stage_reset_scene = stage_provider_00583200;
constexpr auto stage_reset_parameters = reset_local_replay_parameters_00559870;
constexpr auto stage_reset_state = reset_foreground_newspaper_0059f740;
constexpr auto stage_set_model = stage_provider_005248d0;
constexpr auto stage_set_model_slot = set_model_pit_slot_00524af0;
constexpr auto stage_restart_recording = stage_provider_00501580;
constexpr auto stage_after_recording = stage_provider_005b5900;

auto stage_selection_index() {
  return static_cast<std::int32_t>(
      network::selected_session_mode_index_0055a6a0());
}
void stage_set_selection(std::int32_t row, std::uint32_t mode,
                         std::uint32_t stage) {
  network::set_selected_session_mode_index_0055a6c0(row);
  set_background_session_row_0055a6d0(static_cast<std::int32_t>(mode));
  network::set_record_controller_stage_0055a720(
      static_cast<std::int32_t>(stage));
  field<std::uint32_t>(cell(stage_session_clock)) =
      0; // 0055A740 writes two DWORDs.
  field<std::uint32_t>(cell(stage_session_clock), 4) = 0;
}
auto stage_context_mode() {
  return network::context_mode_005c2d20(game_background_context_00c08194);
}
void stage_begin_bank() { stage_begin_bank_00578610(cell(0x00c74e20)); }
void stage_begin_engine(std::int32_t row) {
  const auto key = background_track_key_0055a6f0();
  stage_begin_engine_005a4100(cell(stage_engine), row, key, cell(0x00c07170));
}
auto stage_selected_model() {
  return server_model_interface_00562f70(selected_server_model_0055ab00());
}
#endif

constexpr unsigned stage_row_stride = 0x15b8;
constexpr unsigned stage_aux_stride = 0x32c;
constexpr unsigned stage_row_count = 48;

// 005669F0 / 00566500 advance once, and clear the cursor at the end.
bool stage_next_model(void *volatile &cursor, std::uint8_t *start) {
  const auto previous = reinterpret_cast<std::uintptr_t>(cursor);
  if (!previous) {
    cursor = start;
    return true;
  }
  const auto next = previous + stage_row_stride;
  cursor = reinterpret_cast<void *>(next);
  if (next < reinterpret_cast<std::uintptr_t>(start) +
                 stage_row_stride * stage_row_count)
    return true;
  cursor = nullptr;
  return false;
}

bool stage_next_active(void *volatile &cursor, std::uint8_t *start) {
  for (;;) {
    stage_next_model(cursor, start);
    auto *const model = static_cast<std::uint8_t *>(cursor);
    if (!model || field<std::uint8_t>(model, 0x59a))
      return cursor != nullptr;
  }
}

bool stage_next_recorded(void *&cursor) {
#if defined(NR2003_SERVER_FOREGROUND)
  return stage_next_active(cursor, cell(0x00e0b2a8)); // 005AA160
#else
  return network::next_active_recorded_model_005aa650(&cursor);
#endif
}

void stage_reset_auxiliary_clock() {
  const auto rate = stage_rate();
  const float rate_f = static_cast<float>(rate);
  field<float>(cell(stage_clock), 4) = rate_f;
  field<float>(cell(stage_clock)) =
      static_cast<float>(static_cast<long double>(stage_one) / static_cast<long double>(rate_f));
  auto *aux = cell(stage_aux);
  for (std::uint32_t i = 0; i != stage_row_count;
       ++i, aux += stage_aux_stride) {
    stage_reset_aux(aux);
    field<std::uint32_t>(aux, 0x270) = i;
    field<std::uint32_t>(aux, 0x328) = 5000;
  }
}

void prepare_background_replay_request() {
  void *volatile cursor = nullptr;
  auto *const first = cell(stage_models);
  while (stage_next_active(cursor, first)) {
    auto *const model = static_cast<std::uint8_t *>(cursor);
    if (field<std::uint32_t>(model, 4) != 0) {
#if defined(NR2003_SERVER_FOREGROUND)
      unlink_client_model_00563240(model);
#else
      network::unlink_client_model_00563730(model);
#endif
    }
  }
  stage_reset_auxiliary_clock();
}

void stage_initialize_model(std::uint8_t *model) {
  using Initialize = void(__thiscall *)(void *);
  auto *const table = field<std::uint8_t *>(model);
  field<Initialize>(table)(model);
}

void stage_update_distance(std::uint8_t *model) {
  const auto scale = field<float>(model, 0x586);
  auto *const configuration = const_cast<std::uint8_t *>(stage_configuration());
  const std::int64_t units =
      (field<std::uint32_t>(configuration, 0x50) & 3u) + 1u;
  const float multiplier = static_cast<float>(units);
  auto length = static_cast<long double>(stage_track_length()) * static_cast<long double>(multiplier);
  field<std::uint32_t>(model, 0x550) = 0;
  constexpr auto milli = __builtin_bit_cast(float, 0x3a83126fu);
  length = length * static_cast<long double>(scale) * static_cast<long double>(milli);
  core::binding_store_float(model + 0x54c, length);
}

void select_background_stage(std::int32_t row, std::uint32_t mode,
                             std::uint32_t stage) {
  const bool restart_recording =
      stage_selection_index() != -1 && row <= stage_selection_index();
  if (stage_selection_index() != -1)
    stage_finalize();

  stage_reset_auxiliary_clock();
  stage_initialize_packets();
  stage_set_selection(row, mode, stage);

  void *cursor = nullptr;
  auto &current = static_cast<void *volatile &>(cursor);
  auto *const start = cell(stage_models);
  while (stage_next_active(current, start)) {
    stage_initialize_model(static_cast<std::uint8_t *>(current));
    stage_reset_packet(current, 1);
    if (stage_context_mode() != 1) {
      auto *const model = static_cast<std::uint8_t *>(current);
      const auto index = field<std::uint32_t>(model, 0x5b2);
      auto *const auxiliary =
          cell(stage_aux + 0xccu + index * stage_aux_stride);
      copy_session_model_00433cb0(index, model + 0x58e, auxiliary);
    }
    stage_update_distance(static_cast<std::uint8_t *>(current));
  }

  current = nullptr;
  while (stage_next_recorded(cursor))
    stage_initialize_model(static_cast<std::uint8_t *>(current));
  if (stage_context_mode() != 1)
    stage_begin_bank();
  if (field<std::uint8_t>(cell(stage_engine_enabled)) &&
      field<std::uint8_t>(cell(stage_engine_enabled), 1))
    stage_begin_engine(row);

  std::uint32_t status;
  static_cast<volatile std::uint32_t &>(status) = 1;
  auto *const engine = cell(stage_engine);
  auto *const lock = engine + 0xbc;
  stage_lock(lock);
  auto *const data = field<std::uint8_t *>(engine, 0xb8);
  auto *const key = field<std::uint8_t *>(engine, 0xb0);
  const auto key_word = field<std::uint32_t>(key);
  const auto value = key_word ^ field<std::uint32_t>(data);
  stage_unlock(lock);
  stage_request_foreground(stage_foreground_callback, &status,
                           reinterpret_cast<void *>(value));

  stage_begin_interfaces();
  stage_reset_tables();
  stage_reset_scene();
  stage_reset_parameters(); // Stock Main 00567094 (00559870) / Server 00566BA4 (00559380)
  // 0057DD80 / 0057D890 return immediately.
  stage_reset_state();
  stage_set_model(stage_selected_model());

  current = nullptr;
  while (stage_next_model(current, start)) {
    const auto context_mode = stage_context_mode();
    auto *const model = static_cast<std::uint8_t *>(current);
    if (context_mode != 1 || !field<std::uint8_t>(model, 0x59b))
      stage_set_model_slot(field<std::uint32_t>(model, 0x5b2), 0xff);
  }
  if (restart_recording) {
    stage_restart_recording(stage_selection_index());
    stage_after_recording();
  }
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0055A450. A pending request skips the entire entry sequence.
void __cdecl request_background_replay_0055a450(std::int32_t request) {
  auto &pending = field<std::int32_t>(cell(0x00c05844)); // 0055A0D0 / 0055A0C0
  if (pending != 0) {
    pending = request;
    return;
  }
  prepare_background_replay_request();
  pending = request;
  if (recording_playing_00501f70())
    set_recording_mode_00502660(1);
  if (recording_active_00500f90())
    stop_recording_00501640();
  auto *const transition =
      static_cast<std::uint8_t *>(active_model_transition_0055a120());
  field<std::uint32_t>(transition) = 0; // 00568D80
}

// Server 0056B220 returns the stored byte, not a normalized bool.
std::uint8_t __fastcall
background_view_snapshot_ready_0056b220(const void *view) {
  return *reinterpret_cast<const volatile std::uint8_t *>(
      static_cast<const std::uint8_t *>(view) + 0x162u);
}

// Server 00566DE0 tail-jumps to the qword load at 0055A270.
long double __cdecl background_session_clock_00566de0() {
  return core::binding_load_double(cell(stage_session_clock));
}

// Server 004F7A30 and 004FA8E0.
void __cdecl mark_race_model_updated_004f7a30(std::uint8_t *context,
                                              std::uint32_t slot) {
  mark_updated(context, slot);
}
void __cdecl update_race_views_004fa8e0() { update_views(); }
// Server 00568F60..005692EA.
void __fastcall refresh_replay_view_inputs_00568f60(std::uint8_t *view) {
  refresh_replay_inputs(view);
}
std::int32_t __thiscall
rebuild_replay_view_snapshot_00569620(std::uint8_t *view,
                                      std::uint8_t *snapshot) {
  return rebuild_snapshot(view, snapshot);
}
// Server 005692F0..0056956F.
void __fastcall update_replay_view_005692f0(void *view) {
  update_replay_view(static_cast<std::uint8_t *>(view));
}
// Server 00566960..00566C42.
void __cdecl select_background_stage_00566960(std::int32_t row,
                                              std::uint32_t mode,
                                              std::uint32_t stage) {
  select_background_stage(row, mode, stage);
}
#else
// Main 0055A940 has the same request, clock, and recorder order.
void __cdecl request_background_replay_0055a940(std::int32_t request) {
  if (game_background_request_0055a5c0() != 0) {
    set_game_background_request_0055a5b0(request);
    return;
  }
  prepare_background_replay_request();
  set_game_background_request_0055a5b0(request);
  if ((nr::physics::check_default_model_00502460() & 0xff) != 0)
    network::set_recording_mode_00502b50(1);
  if (network::recording_active_00501480())
    network::stop_recording_00501b30();
  network::default_session_transition_0055a610()->set_replay_rate_00569270(0);
}

// Main 0056B710 returns the stored byte, not a normalized bool.
std::uint8_t __fastcall
background_view_snapshot_ready_0056b710(const void *view) {
  return *reinterpret_cast<const volatile std::uint8_t *>(
      static_cast<const std::uint8_t *>(view) + 0x162u);
}

// Main 005672D0 tail-jumps to the qword load at 0055A760.
long double __cdecl background_session_clock_005672d0() {
  return core::binding_load_double(cell(stage_session_clock));
}

// Main 004F7F20 and 004FADD0.
void __cdecl mark_server_model_updated_004f7f20(std::uint8_t *context,
                                                std::uint32_t slot) {
  mark_updated(context, slot);
}
void __cdecl update_game_server_views_004fadd0() { update_views(); }
// Main 00569450..005697DA.
void __fastcall refresh_replay_view_inputs_00569450(std::uint8_t *view) {
  refresh_replay_inputs(view);
}
std::int32_t __thiscall
rebuild_replay_view_snapshot_00569b10(std::uint8_t *view,
                                      std::uint8_t *snapshot) {
  return rebuild_snapshot(view, snapshot);
}
// Main 005697E0..00569A5F.
void __fastcall update_replay_view_005697e0(void *view) {
  update_replay_view(static_cast<std::uint8_t *>(view));
}
// Main 00566E50..00567132.
void __cdecl select_background_stage_00566e50(std::int32_t row,
                                              std::uint32_t mode,
                                              std::uint32_t stage) {
  select_background_stage(row, mode, stage);
}
#endif
}
