#include "game_background.h"
#include "game_server_track_extended.h"
#include "graphics/main_model_draw_dependencies.h"
#include "network/context_status_ratio.h"
#include "network/record_bank_insertion.h"
#include "network/record_controller.h"
#include "network/record_controller_phase.h"
#include "network/recording_playback_reset.h"
#include "network/session_queues.h"
#include "network/session_transfer_match.h"
#include "physics/crew_texture_load.h"
#include "physics/track_startup.h"
#include "runtime/rts.h"
#include "session_model_geometry.h"
#include "task_thread.h"
#include "x87_integer.h"
#include "x87_trig.h"

#include <cstdint>
#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
#include "embedded_car_interface.h"
#include "game_server_track_dependencies.h"
#include "graphics/main_model_render_selection.h"
#include "network/server_context_lifecycle.h"
#include "network/server_context_protocol.h"
#include "recorded_model_activation.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
struct StartupBackground;
extern StartupBackground *volatile background_interface_00bdfeb0;
struct StartupRecords;
struct StartupInterface76a1b0;
struct StartupInterface86aea0;
struct StartupInterface7a5a08;
struct StartupLapRecords;
struct StartupNamedRecord7bd4a0;
extern StartupRecords *volatile records_interface_00bdfea8;
extern StartupInterface76a1b0 *volatile startup_slot_00bdfeac;
extern StartupInterface86aea0 *volatile startup_slot_00bdfeb4;
extern StartupInterface7a5a08 *volatile startup_slot_00bdfeb8;
extern StartupNamedRecord7bd4a0 *volatile *volatile startup_slot_00bdfecc;
std::int32_t __cdecl game_background_phase_0055a0b0();
void __cdecl advance_recording_tick_00503590();
void __cdecl set_game_background_phase_0055a000(std::int32_t);
std::int32_t __cdecl background_count_005f77c0();
void __cdecl set_background_count_005f7810(std::int32_t);
void __cdecl play_focused_input_effects_005d0440();
std::int32_t __cdecl context_state_005c2850(const void *);
bool __cdecl in_background_005f8380();
std::int32_t __thiscall lap_count_00543ed0(const StartupLapRecords *,
                                           std::int32_t);
std::int32_t __cdecl task_get_rate_005f7760();
std::uint32_t __cdecl interrupt_count_005f77e0();
void __cdecl format_socket_status_00619150(char *, std::int32_t, std::int32_t,
                                           const char *);
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
bool __cdecl is_socket_context_005c2800(const void *);
bool __cdecl recording_playing_00501f70();
std::uint8_t __cdecl recording_active_00500f90();
void __cdecl stop_recording_00501640();
void __fastcall update_replay_view_005692f0(void *);
void __cdecl finalize_background_race_00566c50();
void __cdecl leave_background_session_0055a420();
void __cdecl accept_background_start_0055ac50(const std::uint8_t *);
void __cdecl sync_background_replay_0055b970(const std::uint8_t *);
void __cdecl resume_background_race_0055c260(const std::uint8_t *);
void __cdecl refresh_local_replay_view_00574810();
std::uintptr_t __cdecl recording_model_at_005a9e70(std::uint32_t);
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void *,
                                                void *);
void __cdecl reset_local_replay_setup_0055a570();
std::uint8_t *__cdecl reset_local_replay_parameters_00559380();
void __cdecl update_client_transfer_005b57c0(void *);
void __cdecl update_background_phase_three_0055aa90();
void __cdecl update_background_phase_four_0055af60();
void __cdecl update_background_phase_five_0055c030();
void __cdecl finish_background_disconnect_0055a9f0();
void __cdecl suspend_foreground_requests_005f8550();
void __cdecl resume_foreground_requests_005f85d0();
const std::uint8_t *__cdecl background_configuration_0055a190();
std::uint32_t __cdecl prepare_background_models_0055a340();
void __cdecl reset_background_session_selection_00566940();
void __cdecl select_background_stage_00566960(std::int32_t row,
                                              std::uint32_t mode,
                                              std::uint32_t stage);
std::uint32_t __cdecl car_context_004233a0();
std::int32_t __cdecl first_nonzero_class_004233c0();
void __cdecl select_background_car_setup_00424710(std::int32_t car_class,
                                                  std::uint32_t car_context);
void __cdecl apply_background_setup_scale_00562aa0();
void __cdecl set_background_model_scale_005479a0(std::uint32_t);
void __cdecl request_background_replay_0055a450(std::int32_t);
void __cdecl initialize_background_configuration_0055a160();
std::int32_t __cdecl context_mode_005c2830(void *);
void __cdecl close_primary_context_005c2420(void *);
volatile std::uint8_t client_driver_notices_enabled_0075132a = 1;
std::uint32_t __cdecl decode_server_chat_005b5b40(void *, void *, char *,
                                                  std::int32_t, const char *);
void __cdecl copy_weekend_configuration_0056e1c0(std::uint8_t *,
                                                 const std::uint8_t *);
std::int32_t __cdecl set_game_background_index_0055a640(std::int32_t);
void __cdecl refresh_background_driver_00573b30(const void *);
void __cdecl remove_background_driver_00573df0(std::uint32_t);
void __cdecl receive_lookup_reply_0055a660(std::uint32_t, const void *);
void __cdecl receive_session_pairs_0055a6a0(std::uint32_t, const void *);
void __fastcall reset_record_controller_input_0053fe30(std::uint8_t *, void *);
void __fastcall reset_record_controller_modes_0053ffc0(std::uint8_t *, void *);
void __fastcall receive_session_summary_0053bd80(void *, void *, const void *);
void __fastcall receive_session_update_0053beb0(void *, void *, const void *);
void __fastcall receive_session_records_0053adc0(void *, void *, const void *);
void __fastcall receive_session_record_update_0053ae30(void *, void *,
                                                       const void *);
void __fastcall receive_race_value_0053e360(void *, void *, const void *);
void __fastcall receive_model_flags_0053e3c0(void *, void *, const void *);
void __fastcall receive_race_word_0053c9c0(void *, void *, const void *);
void __fastcall receive_race_flag_0053e390(void *, void *, const void *);
void __fastcall receive_model_state_0053e450(void *, void *, const void *);
void __cdecl update_session_standings_0059f0a0();
void __cdecl deactivate_recording_session_005bae00();
void __cdecl finish_client_recording_0059bc20();

void __cdecl begin_controller_event_00501380(std::uint16_t);
void *__cdecl reserve_controller_event_00501530(std::int32_t);
void __cdecl commit_controller_event_00501550();
void __cdecl finish_controller_record_00501610();
void *__fastcall reset_model_aux_0059f5a0(void *);
void __cdecl enable_recording_00501280();
void __cdecl begin_controller_record_005012a0();
void __cdecl append_controller_event_005014f0(std::int32_t, const void *);
void __cdecl phase_four_provider_00550560();
void __cdecl phase_four_provider_00550640();
long double __cdecl phase_four_provider_005244a0();
void __cdecl phase_four_provider_00524490(float);
void __fastcall phase_four_provider_00540b90(void *);
void __cdecl accept_live_short_model_0055ae00(std::uint8_t *);
void __fastcall phase_four_provider_0054aef0(void *, void *, const void *);
void __cdecl phase_four_provider_00592870(void *);
void __cdecl accept_phase_four_transition_0055bfc0(std::uint8_t *);
void __cdecl accept_live_extended_model_0055bf30(std::uint8_t *);
void __cdecl phase_four_provider_0055bae0();
void __cdecl phase_four_provider_00538ea0();
void __cdecl phase_four_provider_0055ae60();
void __cdecl phase_four_provider_0055af20(void *);
void __cdecl phase_four_provider_0050dd90();
void __fastcall phase_four_provider_005a3c10(void *, void *, std::uint32_t,
                                             std::uint32_t, void *);
void __cdecl phase_four_provider_00572520(void *, void *);
void __thiscall bind_auxiliary_position_005213d0(void *, std::uint32_t,
                                                 const void *);
void __fastcall restore_recorded_track_positions_0053fea0(std::uint8_t *);
struct TrackRangeDirectory;
struct TrackRangePoint;
extern std::uint8_t track_range_directory_00bdae08[];
const TrackRangePoint *__thiscall
resolve_track_range_point_00535d90(TrackRangeDirectory *, std::int32_t);
void __fastcall apply_recorded_pit_lane_points_00540060(std::uint8_t *);
std::int32_t __fastcall phase_four_provider_0053fdc0(void *, void *,
                                                     std::int32_t *);
std::uint32_t __cdecl is_callback_dispatch_handle_005b2490(const void *);
long double __cdecl interpolate_track_controller_005672e1(const void *, float);
#else
#include "background_configuration_file.h"
#include "background_snapshot_compare.h"
#include "crt_formatted_output.h"
#include "embedded_car_interface.h"
#include "game_server_model_updates.h"
#include "game_server_session_initialize.h"
#include "game_server_session_transition.h"
#include "game_server_track_controller.h"
#include "game_server_track_updates.h"
#include "menus/audio_root.h"
#include "network/communication.h"
#include "network/context_packets.h"
#include "network/context_protocol.h"
#include "network/recording_events.h"
#include "network/recording_lifecycle.h"
#include "network/recording_playback.h"
#include "network/recording_playback_results.h"
#include "network/recording_result_state.h"
#include "network/session_activation.h"
#include "network/session_chat.h"
#include "network/session_contexts.h"
#include "network/session_protected_double.h"
#include "network/session_transfer_submit.h"
#include "network/session_transition.h"
#include "network/socket_service.h"
#include "network/transport_client.h"
#include "physics/model_damage_totals.h"
#include "physics/model_initialize.h"
#include "physics/model_wear.h"
#include "physics/pit_lane_query.h"
#include "physics/track_coordinates.h"
#include "physics/track_edges.h"
#include "series_flag.h"
#include "session_model_lifetime.h"
#include "task_scheduler.h"
#include "vehicle_state_startup.h"

namespace nr2003::network {
long double __cdecl context_latency_005c32d0(std::uint8_t *) __asm__(
    "?context_latency_005c32d0@network@nr2003@@YANPAE@Z");
}

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
extern std::uint8_t active_background_session_00c081a2;
void *__cdecl server_background_interface_00538b20();
void __cdecl advance_recording_tick_00503a80();
void __fastcall update_replay_view_005697e0(void *);
void __cdecl finalize_background_race_00567140();
void __cdecl play_focused_input_effects_005d0930();
void __cdecl accept_background_start_0055b140(const std::uint8_t *);
void __cdecl sync_background_replay_0055be60(const std::uint8_t *);
void __cdecl resume_background_race_0055c750(const std::uint8_t *);
void __cdecl refresh_local_replay_view_00574d00();
void __cdecl reset_local_replay_setup_0055aa60();
std::uint8_t *__cdecl reset_local_replay_parameters_00559870();
std::int32_t __cdecl background_track_key_0055a6f0();
std::int32_t __cdecl background_session_row_0055a6b0();
void __cdecl update_client_transfer_005b5cb0(void *);
void __cdecl update_background_phase_three_0055af80();
void __cdecl update_background_phase_four_0055b450();
void __cdecl update_background_phase_five_0055c520();
void __cdecl leave_background_session_0055a910();
void __cdecl suspend_foreground_requests_005f8a40();
void __cdecl resume_foreground_requests_005f8ac0();
std::uint32_t __cdecl prepare_background_models_0055a830();
void __cdecl reset_background_session_selection_00566e30();
void __cdecl select_background_stage_00566e50(std::int32_t row,
                                              std::uint32_t mode,
                                              std::uint32_t stage);
void __cdecl select_background_car_setup_00424710(std::int32_t car_class,
                                                  std::uint32_t car_context);
void __cdecl apply_background_setup_scale_00562f90();
void __cdecl set_background_model_scale_00547e90(std::uint32_t);
void __cdecl request_background_replay_0055a940(std::int32_t);
void __cdecl initialize_background_configuration_0055a650();
volatile std::uint8_t client_driver_notices_enabled_007522c2 = 1;
std::uint32_t __cdecl decode_server_chat_005b6030(void *, void *, char *,
                                                  std::int32_t, const char *);
void __cdecl remove_background_driver_005742e0(std::uint32_t);
void __cdecl receive_lookup_reply_0055ab50(std::uint32_t, const void *);
void __cdecl receive_session_pairs_0055ab90(std::uint32_t, const void *);
void __fastcall receive_session_summary_0053c270(void *, void *, const void *);
void __fastcall receive_session_update_0053c3a0(void *, void *, const void *);
void __fastcall receive_session_records_0053b2b0(void *, void *, const void *);
void __fastcall receive_session_record_update_0053b320(void *, void *,
                                                       const void *);
void __fastcall receive_race_value_0053e850(void *, void *, const void *);
void __fastcall receive_model_flags_0053e8b0(void *, void *, const void *);
void __fastcall receive_race_word_0053ceb0(void *, void *, const void *);
void __fastcall receive_race_flag_0053e880(void *, void *, const void *);
void __fastcall receive_model_state_0053e940(void *, void *, const void *);
void __cdecl update_session_standings_0059f590();
void __cdecl finish_client_recording_0059c110();

void __cdecl phase_four_provider_00550a50();
void __cdecl phase_four_provider_00550b30();
long double __cdecl phase_four_provider_00524990();
void __cdecl phase_four_provider_00524980(float);
void __cdecl accept_live_short_model_0055b2f0(std::uint8_t *);
void __cdecl phase_four_provider_00592d60(void *);
void __cdecl phase_four_provider_0055c4b0(std::uint8_t *);
void __cdecl phase_four_provider_0055c420(std::uint8_t *);
void __cdecl phase_four_provider_0055bfd0();
void __cdecl phase_four_provider_00539390();
void __cdecl phase_four_provider_0055b350();
void __cdecl phase_four_provider_0055b410(void *);
void __cdecl phase_four_provider_0050e280();
void __cdecl phase_four_provider_00572a10(void *, void *);
void __fastcall restore_recorded_track_positions_00540390(std::uint8_t *);
void __fastcall apply_recorded_pit_lane_points_00540550(std::uint8_t *);
std::int32_t __fastcall phase_four_provider_005402b0(void *, void *,
                                                     std::int32_t *);
std::uint32_t __cdecl is_callback_dispatch_handle_005b2980(const void *);
#endif

// 00428A20 in both images constructs the foreground owners from the driver and
// model records.
void __cdecl load_foreground_driver_objects_00428a20(
    std::uint8_t *first, std::uint8_t *second, std::uint8_t *third,
    std::uint8_t *fourth, std::uint8_t *driver, std::uint8_t *model);

namespace {
#pragma pack(push, 1)
template <class T> struct Packed {
  T value;
};
#pragma pack(pop)

template <class T> volatile T &field(std::uint8_t *base, unsigned offset) {
  return reinterpret_cast<volatile Packed<T> *>(base + offset)->value;
}

template <class T>
const volatile T &field(const std::uint8_t *base, unsigned offset) {
  return reinterpret_cast<const volatile Packed<T> *>(base + offset)->value;
}

void copy_transfer_bytes(std::uint8_t *destination, const std::uint8_t *source,
                         std::uint32_t size) {
  std::uint32_t offset = 0;
  for (; offset != (size & ~3u); offset += 4)
    field<std::uint32_t>(destination, offset) =
        field<std::uint32_t>(source, offset);
  for (; offset != size; ++offset)
    field<std::uint8_t>(destination, offset) =
        field<std::uint8_t>(source, offset);
}

#if defined(NR2003_SERVER_FOREGROUND)
std::uint8_t *cell(unsigned address) {
  return server_zero_state_00760000 + (address - 0x760000);
}
std::uint8_t *context() { return field<std::uint8_t *>(cell(0x00c07204), 0); }
std::uint8_t *recorder() {
  return reinterpret_cast<std::uint8_t *>(background_interface_00bdfeb0);
}
messageQueue *status_queue() {
  return reinterpret_cast<messageQueue *>(cell(0x00c0585c));
}
constexpr unsigned weekend_packet = 0x00c06168;
constexpr unsigned summary_counters = 0x00b8eb04;
constexpr unsigned summary_labels = 0x00b8e8a0;
constexpr unsigned lookup_sequence = 0x00f77688;
constexpr unsigned lookup_pending = 0x00f771dc;
constexpr unsigned lookup_response = 0x00f772e8;
constexpr unsigned lookup_worker = 0x00f771d8;
constexpr unsigned lookup_deadline = 0x00c05daa;
constexpr unsigned connect_packet = 0x00c058b0;
constexpr unsigned waiting_status_ticks = 0x00c07244;
constexpr unsigned replay_status_ticks = 0x00c07250;
constexpr unsigned replay_view_rows = 0x00c717a0;
constexpr unsigned replay_view_lock = 0x00da28b0;
constexpr unsigned replay_view_deferred = 0x00c71260;
constexpr unsigned replay_view_deferred_count = 0x00c73e78;
constexpr unsigned resume_rows = 0x00c07818;
constexpr unsigned resume_clock = 0x00c06530;
constexpr unsigned resume_tick = 0x00c07214;
constexpr unsigned resume_transition = 0x00c05a47;
constexpr unsigned replay_session_index = 0x00c05848;
constexpr unsigned replay_session_row = 0x00c0584c;
constexpr unsigned replay_session_stage = 0x00c05850;
constexpr unsigned replay_sync_ticks = 0x00c07240;
constexpr unsigned background_model_scale = 0x00bee770;

void shift_replay_ticks(std::uint8_t *row, std::uint32_t delta) {
  const auto first = (field<std::uint32_t>(row, 0x314) + delta) & 0x3ffu;
  const auto second = field<std::uint32_t>(row, 0x318);
  field<std::uint32_t>(row, 0x314) = first;
  field<std::uint32_t>(row, 0x318) = (second + delta) & 0x3ffu;
}
auto background_count() {
  return static_cast<std::uint32_t>(background_count_005f77c0());
}
void set_background_count(std::uint16_t count) {
  set_background_count_005f7810(count);
}
void set_live_phase() { set_game_background_phase_0055a000(4); }
void play_focused_effects() { play_focused_input_effects_005d0440(); }

bool valid_context() { return is_socket_context_005c2800(context()); }
bool status_requested() {
  return field<std::uint32_t>(cell(0x00d34b88), 0x4a * 10) == 0x3f800000;
}
auto latency() { return context_latency_005c2de0(context()); }
auto receive_ratio() { return context_status_ratio_005c2e30(context()); }
void format_measurement(char *text, int id, double value) {
  format_006c4a91(text, "@#%d %5.3f", id, value);
}
auto send_available() { return context_send_available_005c2950(context()); }
void send_packet(const std::uint8_t *packet) {
  enqueue_context_packets_005c29d0(context(), 1, packet);
}
auto track_key() {
  return static_cast<std::uint32_t>(background_track_key_0055a200());
}
void accept_start(const std::uint8_t *packet) {
  accept_background_start_0055ac50(packet);
}
void sync_replay(const std::uint8_t *packet) {
  sync_background_replay_0055b970(packet);
}
void resume_race(const std::uint8_t *packet) {
  resume_background_race_0055c260(packet);
}
void end_race() { finalize_background_race_00566c50(); }
void leave_session() { leave_background_session_0055a420(); }
void refresh_replay_view() { refresh_local_replay_view_00574810(); }
void stop_recording() { stop_recording_00501640(); }
bool recording_active() { return recording_active_00500f90() != 0; }
void tick_replay() {
  if (!recording_playing_00501f70())
    update_replay_view_005692f0(cell(0x00c05a47));
  advance_recording_tick_00503590();
}

auto phase() { return game_background_phase_0055a0b0(); }
auto context_state() { return context_state_005c2850(context()); }
auto tick() { return interrupt_count_005f77e0(); }
auto rate() { return static_cast<std::uint32_t>(task_get_rate_005f7760()); }
bool query_available() { return field<std::int32_t>(cell(0x00f9bde4), 0) == 2; }
auto subphase() { return field<std::int32_t>(cell(0x00c05844), 0); }
void set_subphase(std::int32_t n) {
  field<std::int32_t>(cell(0x00c05844), 0) = n;
}
void disconnect() { set_game_background_phase_0055a000(6); }
void update_transfer() { update_client_transfer_005b57c0(context()); }
void clear_input() { clear_context_received_005c2ac0(context()); }
bool submit(std::uint8_t type, std::uint32_t size, const void *data) {
  return submit_context_transfer_005c33c0(context(), type, size, data);
}
void format_status(char *text, int code) {
  format_socket_status_00619150(text, 0x20, code + 0x4b0, nullptr);
}

constexpr auto suspend_foreground_requests =
    suspend_foreground_requests_005f8550;
constexpr auto resume_foreground_requests = resume_foreground_requests_005f85d0;
constexpr auto configuration = background_configuration_0055a190;
constexpr auto load_session_track = load_session_track_0055a2c0;
constexpr auto prepare_background_models = prepare_background_models_0055a340;
constexpr auto reset_background_selection =
    reset_background_session_selection_00566940;
constexpr auto select_background_stage = select_background_stage_00566960;
constexpr auto apply_background_setup_scale =
    apply_background_setup_scale_00562aa0;
constexpr unsigned setup_scale_configuration = 0x00c023c0;
constexpr unsigned setup_scale_track_type = 0x00bdad70;
constexpr unsigned setup_gear_rates = 0x00c524a8;
constexpr unsigned setup_inverse_gear_rates = 0x00c52488;
constexpr unsigned setup_gear_shift_limits = 0x00c52468;
constexpr unsigned setup_shift_ceiling = 0x00c07798;
constexpr auto setup_scale_controller = selected_double_controller_00519b10;

const volatile float &setup_scale_field(unsigned index) {
  // Server 00557870 only forms this address.
  return field<float>(cell(setup_scale_configuration), 4u * index);
}
constexpr auto set_background_model_scale = set_background_model_scale_005479a0;
constexpr auto request_background_replay = request_background_replay_0055a450;
constexpr auto context_mode = context_mode_005c2830;
constexpr auto close_context = close_primary_context_005c2420;
constexpr auto remote_context_state = context_state_005c2850;
constexpr auto remote_task_rate = task_get_rate_005f7760;
constexpr auto format_start_error = format_socket_status_00619150;
constexpr unsigned background_start_clock = 0x00c05854;
constexpr unsigned background_start_latch = 0x00c05d9f;
constexpr auto reset_background_configuration =
    initialize_background_configuration_0055a160;
bool submit_start_failure() {
  return submit_context_transfer_005c33c0(context(), 1, 0, nullptr);
}
#else
std::uint8_t *cell(unsigned address) {
  return main_zero_state_00761000 + (address - 0x761000);
}
std::uint8_t *context() { return game_background_context_00c08194; }
std::uint8_t *recorder() {
  return static_cast<std::uint8_t *>(server_background_interface_00538b20());
}
messageQueue *status_queue() { return network::client_local_queue_0055c800(); }
constexpr unsigned weekend_packet = 0x00c070f8;
constexpr unsigned summary_counters = 0x00b8fa94;
constexpr unsigned summary_labels = 0x00b8f830;
constexpr unsigned lookup_sequence = 0x00f78618;
constexpr unsigned lookup_pending = 0x00f7816c;
constexpr unsigned lookup_response = 0x00f78278;
constexpr unsigned lookup_worker = 0x00f78168;
constexpr unsigned lookup_deadline = 0x00c06d3a;
constexpr unsigned connect_packet = 0x00c06840;
constexpr unsigned waiting_status_ticks = 0x00c081d4;
constexpr unsigned replay_status_ticks = 0x00c081e0;
constexpr unsigned replay_view_rows = 0x00c72730;
constexpr unsigned replay_view_lock = 0x00da3840;
constexpr unsigned replay_view_deferred = 0x00c721f0;
constexpr unsigned replay_view_deferred_count = 0x00c74e08;
constexpr unsigned resume_rows = 0x00c087a8;
constexpr unsigned resume_clock = 0x00c074c0;
constexpr unsigned resume_tick = 0x00c081a4;
constexpr unsigned replay_session_index = 0x00c067d8;
constexpr unsigned replay_session_row = 0x00c067dc;
constexpr unsigned replay_session_stage = 0x00c067e0;
constexpr unsigned replay_sync_ticks = 0x00c081d0;
constexpr unsigned background_model_scale = 0x00bef700;

void shift_replay_ticks(std::uint8_t *row, std::uint32_t delta) {
  reinterpret_cast<ServerSessionAuxiliary *>(row)->shift_ticks_005a0b20(delta);
}
auto background_count() {
  return static_cast<std::uint32_t>(network::background_count_005f7cb0());
}
void set_background_count(std::uint16_t count) {
  network::set_background_count_005f7d00(count);
}
void set_live_phase() { set_game_background_phase_0055a4f0(4); }
void play_focused_effects() { play_focused_input_effects_005d0930(); }

bool valid_context() { return network::valid_context_005c2cf0(context()); }
bool status_requested() {
  return (session_input_active_0057af40(0x4a) & 0xff) != 0;
}
auto latency() { return network::context_latency_005c32d0(context()); }
auto receive_ratio() {
  return network::context_status_ratio_005c3320(context());
}
void format_measurement(char *text, int id, double value) {
  format_006c4f81(text, "@#%d %5.3f", id, value);
}
auto send_available() {
  return network::context_send_available_005c2e40(context());
}
void send_packet(const std::uint8_t *packet) {
  network::enqueue_context_packets_005c2ec0(context(), 1, packet);
}
auto track_key() { return background_track_key_0055a6f0(); }
void accept_start(const std::uint8_t *packet) {
  accept_background_start_0055b140(packet);
}
void sync_replay(const std::uint8_t *packet) {
  sync_background_replay_0055be60(packet);
}
void resume_race(const std::uint8_t *packet) {
  resume_background_race_0055c750(packet);
}
void end_race() { finalize_background_race_00567140(); }
void leave_session() { leave_background_session_0055a910(); }
void refresh_replay_view() { refresh_local_replay_view_00574d00(); }
void stop_recording() { network::stop_recording_00501b30(); }
bool recording_active() { return network::recording_active_00501480() != 0; }
void tick_replay() {
  if ((nr::physics::check_default_model_00502460() & 0xff) == 0)
    update_replay_view_005697e0(network::default_session_transition_0055a610());
  advance_recording_tick_00503a80();
}

auto phase() { return game_background_phase_0055a5a0(); }
auto context_state() { return network::context_state_005c2d40(context()); }
auto tick() {
  return static_cast<std::uint32_t>(network::interrupt_count_005f7cd0());
}
auto rate() {
  return static_cast<std::uint32_t>(network::task_rate_005f7c50());
}
bool query_available() { return game_server_view_active_0061f420(); }
auto subphase() { return game_background_request_0055a5c0(); }
void set_subphase(std::int32_t n) { set_game_background_request_0055a5b0(n); }
void disconnect() { set_game_background_phase_0055a4f0(6); }
void update_transfer() { update_client_transfer_005b5cb0(context()); }
void clear_input() { network::clear_context_received_005c2fb0(context()); }
bool submit(std::uint8_t type, std::uint32_t size, const void *data) {
  return (network::submit_context_transfer_005c38b0(context(), type, size,
                                                    data) &
          0xffu) != 0;
}
void format_status(char *text, int code) {
  network::format_network_message_00619640(text, 0x20, code + 0x4b0, nullptr);
}

constexpr auto suspend_foreground_requests =
    suspend_foreground_requests_005f8a40;
constexpr auto resume_foreground_requests = resume_foreground_requests_005f8ac0;
constexpr auto configuration = background_configuration_0055a680;
constexpr auto load_session_track = nr::physics::load_session_track_0055a7b0;
constexpr auto prepare_background_models = prepare_background_models_0055a830;
constexpr auto reset_background_selection =
    reset_background_session_selection_00566e30;
constexpr auto select_background_stage = select_background_stage_00566e50;
constexpr auto apply_background_setup_scale =
    apply_background_setup_scale_00562f90;
constexpr unsigned setup_scale_configuration = 0x00c03350;
constexpr unsigned setup_scale_track_type = 0x00bdbd00;
constexpr unsigned setup_gear_rates = 0x00c53438;
constexpr unsigned setup_inverse_gear_rates = 0x00c53418;
constexpr unsigned setup_gear_shift_limits = 0x00c533f8;
constexpr unsigned setup_shift_ceiling = 0x00c08728;
constexpr auto setup_scale_controller =
    network::selected_double_controller_0051a000;

const volatile float &setup_scale_field(unsigned index) {
  auto *const configuration =
      reinterpret_cast<network::ProtectedDoubleConfiguration *>(
          cell(setup_scale_configuration));
  return *reinterpret_cast<const volatile float *>(
      configuration->field_00557d60(index));
}
constexpr auto set_background_model_scale = set_background_model_scale_00547e90;
constexpr auto request_background_replay = request_background_replay_0055a940;
constexpr auto context_mode = network::context_mode_005c2d20;
constexpr auto close_context = network::close_primary_context_005c2910;
constexpr auto remote_context_state = network::context_state_005c2d40;
constexpr auto remote_task_rate = network::task_rate_005f7c50;
constexpr auto format_start_error = network::format_network_message_00619640;
constexpr unsigned background_start_clock = 0x00c067e4;
constexpr unsigned background_start_latch = 0x00c06d2f;
constexpr auto reset_background_configuration =
    initialize_background_configuration_0055a650;
bool submit_start_failure() {
  return network::submit_context_transfer_005c38b0(context(), 1, 0, nullptr) !=
         0;
}
#endif

// Main 005C3290 / Server 005C2DA0 keep the tick conversion in x87.
long double remote_start_delay(std::uint8_t *socket) {
  if (remote_context_state(socket) != 2)
    return 0.0L;
  const auto ticks = field<std::uint8_t>(socket, 0x22);
  return static_cast<long double>(ticks) / remote_task_rate();
}

void set_resume_transition_rate(std::uint32_t bits) {
#if defined(NR2003_SERVER_FOREGROUND)
  field<std::uint32_t>(cell(resume_transition), 0) = bits;
#else
  nr2003::network::default_session_transition_0055a610()
      ->set_replay_rate_00569270(bits);
#endif
}

// Main 0055A740 / Server 0055A250 store the clock in two words.
void publish_background_clock(std::uint8_t *packet) {
  const auto delay = remote_start_delay(context());
  const auto start = static_cast<double>(
      nr2003::core::binding_add_float(delay, field<float>(packet, 4)));
  const auto bits = __builtin_bit_cast(std::uint64_t, start);
  auto *const clock = cell(background_start_clock);
  field<std::uint32_t>(clock, 0) = static_cast<std::uint32_t>(bits);
  field<std::uint32_t>(clock, 4) = static_cast<std::uint32_t>(bits >> 32);
}

// Main 00562F90..00563062 / Server 00562AA0..00562B72.
void publish_background_setup_scale() {
  using namespace nr2003::core;
  constexpr float zero = 0.0f;
  constexpr float one = 1.0f;
  constexpr float rate_units = 0x1.31999ap+3f;
  constexpr float shift_margin = 100.0f;
  constexpr float third_gear_scale = 0x1.99999ap-2f;
  // Main 0074E928 / Server 0074D990. The track loader keeps the type in 0..5.
  static constexpr float track_scales[]{0x1.eb851ep-2f, 0x1.eb851ep-2f,
                                        0x1.0f5c28p-1f, 0x1.0f5c28p-1f,
                                        0x1.666666p-1f, 0x1.666666p-1f};

  auto *const rates = cell(setup_gear_rates);
  auto *const inverse_rates = cell(setup_inverse_gear_rates);
  for (unsigned gear = 0; gear != 8; ++gear) {
    const auto &final_drive = setup_scale_field(0x6e);
    const auto &ratio = setup_scale_field(0x66 + gear);
    auto rate = binding_multiply_float(binding_load_float(final_drive), ratio);
    rate = binding_multiply_float(rate, rate_units);

    // Compare and store without rounding the x87 value used for the inverse.
    unsigned short status;
    __asm__ volatile("fcoms %3; fsts %1; fnstsw %%ax"
                     : "=a"(status), "=m"(field<float>(rates, 4u * gear))
                     : "t"(rate), "m"(zero));
    if ((status & 0x4400u) == 0x4000u)
      field<std::uint32_t>(inverse_rates, 4u * gear) = 0;
    else
      binding_store_float(inverse_rates + 4u * gear,
                          binding_load_float(one) / rate);
  }

  const auto *const controller = setup_scale_controller();
  const auto *const model = field<const std::uint8_t *>(controller, 0x56a);
  const auto ceiling = binding_subtract_float(
      binding_load_float(field<float>(model, 0x2c)), shift_margin);
  const auto track_type = field<std::uint32_t>(cell(setup_scale_track_type), 0);
  auto *const stored_ceiling = cell(setup_shift_ceiling);
  binding_store_float(stored_ceiling, ceiling);

  auto *const limits = cell(setup_gear_shift_limits);
  for (unsigned gear = 0; gear != 3; ++gear)
    field<std::uint32_t>(limits, 4u * gear) = 0;
  binding_store_float(limits + 12,
                      binding_multiply_float(
                          binding_load_float(field<float>(stored_ceiling, 0)),
                          third_gear_scale));
  for (unsigned gear = 4; gear != 8; ++gear) {
    auto limit =
        binding_divide_float(binding_load_float(field<float>(rates, 4u * gear)),
                             field<float>(rates, 4u * (gear - 1)));
    limit = binding_multiply_float(limit, track_scales[track_type]);
    limit = binding_multiply_float(limit, field<float>(stored_ceiling, 0));
    binding_store_float(limits + 4u * gear, limit);
  }
}

// Main 0055B140 / Server 0055AC50 accept only the current track key.
void accept_background_start(const std::uint8_t *packet) {
  const auto key = static_cast<std::uint32_t>(track_key());
  auto *const bytes = const_cast<std::uint8_t *>(packet);
  if (field<std::uint32_t>(bytes, 8) != key)
    return;

  suspend_foreground_requests();
  const auto *const current_setup = configuration();
  const bool ready =
      load_session_track(current_setup) && prepare_background_models();
  resume_foreground_requests();
  if (!ready) {
    clear_input();
    reset_background_configuration();
    unsigned reason = 0x7d7;
    if (context_mode(context()) == 1) {
      // Server 005C3300 has the same body as Main 005C37F0 apart from the RTS
      // import.
      if ((network::matching_context_transfer_005c37f0(context(), 1, nullptr) &
           0xffu) != 0 ||
          !submit_start_failure())
        return;
      reason = 0x7d6;
    } else {
      close_context(context());
    }
    char status[32];
    format_start_error(status, sizeof status, reason, nullptr);
    status_queue()->write(2, status);
    return;
  }

  set_live_phase();
  reset_background_selection();
  const auto control = field<std::uint16_t>(bytes, 2);
  select_background_stage(static_cast<std::int8_t>(control >> 4), control & 15u,
                          control >> 12);
  publish_background_clock(bytes);
  field<std::uint8_t>(cell(background_start_latch), 0) = 0;
  const auto selection = car_context_004233a0();
  const auto car_class = first_nonzero_class_004233c0();
  select_background_car_setup_00424710(car_class, selection);
#if defined(NR2003_SERVER_FOREGROUND)
  reset_local_replay_setup_0055a570();
#else
  reset_local_replay_setup_0055aa60();
#endif
  apply_background_setup_scale();
  set_background_model_scale(
      (field<std::uint32_t>(const_cast<std::uint8_t *>(current_setup), 0x4c) >>
       22) &
      3u);
  const auto replay = field<std::uint8_t>(bytes, 0) >> 6;
  if (replay)
    request_background_replay(replay == 1 ? 1 : 2);
  clear_input();
}

// Main 00547E90..00547EB7 / Server 005479A0..005479C7.
void update_background_model_scale(std::uint32_t mode) {
  // Both native callers mask the mode to two bits.
  static constexpr float rates[]{0.0f, 0x1.333334p-3f, 0x1.333334p-1f, 1.0f};
  auto &scale = field<float>(cell(background_model_scale), 0);
  scale = static_cast<float>(nr2003::core::binding_load_float(rates[mode]));
#if defined(NR2003_SERVER_FOREGROUND)
  auto &selection = field<std::uint32_t>(cell(replay_session_index), 0);
  const auto *row =
      selection == 0xffffffffu ? nullptr : cell(0x00c05a05 + selection * 8u);
  const auto kind = field<std::int16_t>(row, 0);
#else
  const auto kind = network::selected_session_kind_00567280();
#endif
  if (kind == 5)
    scale = rates[3];
}

// Main 0055BE60..0055BFC5 / Server 0055B970..0055BAD5.
void synchronize_background_replay(std::uint8_t *packet) {
  const auto key = static_cast<std::uint32_t>(track_key());
  if (field<std::uint32_t>(packet, 8) != key) {
    end_race();
    leave_session();
    return;
  }

  auto &index = field<std::int32_t>(cell(replay_session_index), 0);
  auto &row = field<std::uint32_t>(cell(replay_session_row), 0);
  auto &latch = field<std::uint8_t>(cell(background_start_latch), 0);
  const auto control = field<std::uint16_t>(packet, 2);
  if (static_cast<std::int8_t>(control >> 4) != index ||
      (control & 15u) != row) {
    if (index != -1) {
      end_race();
      if (recording_active())
        stop_recording();
    }
    const auto next = field<std::uint16_t>(packet, 2);
    select_background_stage(static_cast<std::int8_t>(next >> 4), next & 15u,
                            next >> 12);
    publish_background_clock(packet);
    const auto config =
        field<std::uint32_t>(const_cast<std::uint8_t *>(configuration()), 0x4c);
    set_background_model_scale((config >> 22) & 3u);
    latch = 0;
    clear_input();
    return;
  }

  publish_background_clock(packet);
  field<std::uint32_t>(cell(replay_session_stage), 0) =
      field<std::uint16_t>(packet, 2) >> 12;
  const auto replay = field<std::uint8_t>(packet, 0) >> 6;
  if (replay == 0) {
    if (subphase() == 1 || subphase() == 2) {
      // Main 0055AA40 / Server 0055A550 reset the transition rate before the
      // request.
      set_resume_transition_rate(0x3f800000u);
      set_subphase(0);
    }
    latch = 1;
    return;
  }

  const auto request = replay == 1 ? 1 : 2;
  if (subphase() != request)
    request_background_replay(request);
  auto &ticks = field<std::uint32_t>(cell(replay_sync_ticks), 0);
  ticks = ticks + 1u;
  const auto limit = remote_task_rate();
  if (static_cast<std::int32_t>(ticks) > limit) {
    latch = 1;
    ticks = 0;
  }
}

constexpr std::uint32_t replay_view_row_stride = 0xce;

std::uint8_t *replay_view_row(std::uint32_t index) {
  return reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(cell(replay_view_rows)) +
      index * replay_view_row_stride);
}

std::uint8_t *foreground_replay_model(std::uint32_t index) {
#if defined(NR2003_SERVER_FOREGROUND)
  const auto model = (phase() == 1 || recording_playing_00501f70())
                         ? recording_model_at_005a9e70(index)
                         : reinterpret_cast<std::uintptr_t>(
                               model_render_record_00562a80(index));
#else
  const auto model = reinterpret_cast<std::uintptr_t>(
      phase() == 1 || (nr::physics::check_default_model_00502460() & 0xff)
          ? network::recorded_model_at_005aa360(index)
          : server_model_interface_00562f70(index));
#endif
  return reinterpret_cast<std::uint8_t *>(model + 0x58e);
}

// Main 00574840 / Server 00574350 cache the crew view for a loaded replay row.
void *lookup_crew_texture(std::uint32_t index) {
  auto *const row = replay_view_row(index);
  if (!field<std::uint8_t>(row, 3))
    return field<void *>(row, 0xc6);

  if (!field<std::uint8_t>(row, 5)) {
    if (auto *const previous = field<void *>(row, 0xca)) {
      auto *const methods = *static_cast<void **volatile *>(previous);
      using Method = void(__thiscall *)(void *);
      const auto target = reinterpret_cast<void *volatile *>(methods)[1];
      reinterpret_cast<Method>(target)(previous);
    }
    auto *const model = foreground_replay_model(index);
    field<void *>(row, 0xca) = load_crew_texture_004288e0(row + 7, model);
    field<std::uint8_t>(row, 5) = 1;
  }
  return field<void *>(row, 0xca);
}

#if defined(NR2003_SERVER_FOREGROUND)
auto selected_replay_view_row() { return selected_model_index_0055a610(); }

// Server 00574400, including its recording-source predicate at 00574270.
void load_foreground_replay_driver(std::uint32_t index, std::uint8_t *row) {
  load_foreground_driver_objects_00428a20(row + 0xb6, row + 0xba, row + 0xbe,
                                          row + 0xc6, row + 7,
                                          foreground_replay_model(index));
}

void __cdecl foreground_replay_view_ready_00574770(void *, void *) {
#else
auto selected_replay_view_row() {
  return static_cast<std::uint32_t>(selected_server_model_0055ab00());
}

// Main 005748F0, including its recording-source predicate at 00574760.
void load_foreground_replay_driver(std::uint32_t index, std::uint8_t *row) {
  load_foreground_driver_objects_00428a20(row + 0xb6, row + 0xba, row + 0xbe,
                                          row + 0xc6, row + 7,
                                          foreground_replay_model(index));
}

void __cdecl foreground_replay_view_ready_00574c60(void *, void *) {
#endif
  for (std::uint32_t index = 0; index != 48; ++index) {
    auto *const row = replay_view_row(index);
    if (!field<std::uint8_t>(row, 3) || !field<std::uint8_t>(row, 0))
      continue;
    if (field<void *>(row, 0xb6))
      core::background_detail::remove_foreground_driver(
          row, index, field<std::uint8_t>(cell(replay_view_lock), 0) != 0,
          cell(replay_view_deferred),
          core::background_detail::background_field<std::uint32_t>(
              cell(replay_view_deferred_count), 0));
    load_foreground_replay_driver(index, row);
    for (unsigned flag = 2; flag != 6; ++flag)
      field<std::uint8_t>(row, flag) = 0;
  }
}

// The paired dispatchers share control flow, but not their mutable providers.
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto decode_transfer_chat = decode_server_chat_005b5b40;
messageQueue *formatted_queue() {
  return reinterpret_cast<messageQueue *>(cell(0x00c05878));
}
constexpr auto format_driver_notice = format_socket_status_00619150;
constexpr auto format_driver_name = format_006c4a91;
constexpr unsigned transfer_latches = 0x00c07208;
constexpr unsigned driver_option_bits = 0x00c05da0;
constexpr unsigned recording_stop_gate = 0x00eaa2ac;
constexpr unsigned fallback_weekend = 0x00bdfd88;
constexpr unsigned packed_session_slots = 0x00bda650;
constexpr auto &driver_notices_enabled = client_driver_notices_enabled_0075132a;
constexpr auto remove_transfer_driver = remove_background_driver_00573df0;
constexpr auto refresh_transfer_driver = refresh_background_driver_00573b30;
constexpr auto select_transfer_driver = set_game_background_index_0055a640;
constexpr auto set_transfer_phase = set_game_background_phase_0055a000;
constexpr auto receive_lookup_reply = receive_lookup_reply_0055a660;
constexpr auto receive_session_pairs = receive_session_pairs_0055a6a0;
constexpr auto reset_controller_input = reset_record_controller_input_0053fe30;
constexpr auto reset_controller_modes = reset_record_controller_modes_0053ffc0;
constexpr auto receive_session_summary = receive_session_summary_0053bd80;
constexpr auto receive_session_update = receive_session_update_0053beb0;
constexpr auto receive_controller_slots =
    receive_record_controller_slots_005400e0;
constexpr auto receive_session_records = receive_session_records_0053adc0;
constexpr auto receive_session_record_update =
    receive_session_record_update_0053ae30;
constexpr auto receive_race_value = receive_race_value_0053e360;
constexpr auto receive_model_flags = receive_model_flags_0053e3c0;
constexpr auto receive_race_word = receive_race_word_0053c9c0;
constexpr auto receive_race_flag = receive_race_flag_0053e390;
constexpr auto receive_model_state = receive_model_state_0053e450;
constexpr auto update_session_standings = update_session_standings_0059f0a0;
constexpr auto deactivate_recording_session =
    deactivate_recording_session_005bae00;
constexpr auto accept_controller_position =
    accept_record_controller_position_00540bb0;
constexpr auto receive_controller_model =
    receive_record_controller_model_00540140;
constexpr auto finish_client_recording = finish_client_recording_0059bc20;
constexpr auto insert_transfer_bank =
    network::insert_outer_record_bank_00540690;
void *transfer_records() { return records_interface_00bdfea8; } // 00538610
void *transfer_summary() { return startup_slot_00bdfeac; }      // 00538620
void *transfer_race() { return startup_slot_00bdfeb4; }         // 00538640
void *transfer_model() { return startup_slot_00bdfeb8; }        // 00538650
void *transfer_named_record(std::uint32_t index) {
  return startup_slot_00bdfecc[index];
} // 005386A0
void set_transfer_configuration(const std::uint8_t *bytes) { // 0055A170
  copy_weekend_configuration_0056e1c0(
      const_cast<std::uint8_t *>(configuration()), bytes);
}
std::uint8_t *transfer_driver(std::uint32_t slot) { // 00573E80
  auto *const row = replay_view_row(slot);
  return field<std::uint8_t>(row, 0) || field<std::uint8_t>(row, 1) ? row + 7
                                                                    : nullptr;
}
bool active_transfer_driver(std::uint32_t slot) { // 00573EC0
  return field<std::uint8_t>(replay_view_row(slot), 0) != 0;
}
#else
constexpr auto decode_transfer_chat = decode_server_chat_005b6030;
constexpr auto formatted_queue = network::client_formatted_queue_0055c810;
constexpr auto format_driver_notice = network::format_network_message_00619640;
constexpr auto format_driver_name = format_006c4f81;
constexpr unsigned transfer_latches = 0x00c08198;
constexpr unsigned driver_option_bits = 0x00c06d30;
constexpr unsigned recording_stop_gate = 0x00eab23c;
constexpr unsigned fallback_weekend = 0x00be0d18;
constexpr unsigned packed_session_slots = 0x00bdb5e0;
constexpr auto &driver_notices_enabled = client_driver_notices_enabled_007522c2;
constexpr auto remove_transfer_driver = remove_background_driver_005742e0;
constexpr auto refresh_transfer_driver = refresh_background_driver_00574020;
constexpr auto select_transfer_driver = set_game_background_index_0055ab30;
constexpr auto set_transfer_phase = set_game_background_phase_0055a4f0;
constexpr auto receive_lookup_reply = receive_lookup_reply_0055ab50;
constexpr auto receive_session_pairs = receive_session_pairs_0055ab90;
constexpr auto reset_controller_input =
    network::reset_record_controller_input_00540320;
constexpr auto reset_controller_modes =
    network::reset_record_controller_modes_005404b0;
constexpr auto receive_session_summary = receive_session_summary_0053c270;
constexpr auto receive_session_update = receive_session_update_0053c3a0;
constexpr auto receive_controller_slots =
    receive_record_controller_slots_005405d0;
constexpr auto receive_session_records = receive_session_records_0053b2b0;
constexpr auto receive_session_record_update =
    receive_session_record_update_0053b320;
constexpr auto receive_race_value = receive_race_value_0053e850;
constexpr auto receive_model_flags = receive_model_flags_0053e8b0;
constexpr auto receive_race_word = receive_race_word_0053ceb0;
constexpr auto receive_race_flag = receive_race_flag_0053e880;
constexpr auto receive_model_state = receive_model_state_0053e940;
constexpr auto update_session_standings = update_session_standings_0059f590;
constexpr auto deactivate_recording_session =
    network::deactivate_recording_session_005bb2f0;
constexpr auto accept_controller_position =
    network::accept_record_controller_position_005410a0;
constexpr auto receive_controller_model =
    receive_record_controller_model_00540630;
constexpr auto finish_client_recording = finish_client_recording_0059c110;
constexpr auto insert_transfer_bank =
    network::insert_outer_record_bank_00540b80;
constexpr auto transfer_records = background_first_object_00538b00;
constexpr auto transfer_summary = background_second_object_00538b10;
constexpr auto transfer_race = network::client_race_interface_00538b30;
constexpr auto transfer_model = background_model_interface_00538b40;
constexpr auto transfer_named_record = background_record_interface_00538b90;
constexpr auto transfer_driver = network::client_model_record_00574370;
void set_transfer_configuration(const std::uint8_t *bytes) { // 0055A660
  copy_weekend_configuration_0056e6b0(configuration(), bytes);
}
bool active_transfer_driver(std::uint32_t slot) { // 005743B0
  return field<std::uint8_t>(network::client_model_records_00c72730,
                             slot * replay_view_row_stride) != 0;
}
#endif

bool driver_options_changed(std::uint8_t *row) {
  auto *const options = cell(driver_option_bits);
  const auto first = field<std::uint8_t>(options, 0);
  if (first != (field<std::uint8_t>(row, 0xae) & 1u))
    return true;
  const auto second = field<std::uint8_t>(options, 1);
  return second != ((field<std::uint8_t>(row, 0xae) >> 1) & 1u);
}

void write_driver_option_bits(std::uint8_t *row) {
  field<std::uint8_t>(cell(driver_option_bits), 0) =
      field<std::uint8_t>(row, 0xae) & 1u;
  field<std::uint8_t>(cell(driver_option_bits), 1) =
      (field<std::uint8_t>(row, 0xae) >> 1) & 1u;
}

// Main 005B6B10 / Server 005B6620 use the decoded number to find the sender.
__declspec(noinline) void
format_received_transfer_chat(char *output, int capacity, const char *text,
                              std::uint8_t *number, std::uint32_t flags) {
  auto *cursor = output;
  if (field<std::uint32_t>(number, 4) != UINT32_MAX) {
    for (std::uint32_t slot = 0; slot != 48; ++slot) {
      auto *const row = transfer_driver(slot);
      if (!row)
        continue;
      const auto sender = field<std::uint32_t>(row, 0x9c);
      if (sender != field<std::uint32_t>(number, 4))
        continue;
      if (capacity <= 18)
        break;
      *cursor++ = '(';
      if (field<std::uint8_t>(row, 0x24)) {
        for (unsigned i = 0; i != 8; ++i) {
          const auto byte = field<char>(row, 0x24 + i);
          if (!byte)
            break;
          *cursor++ = byte;
        }
      } else {
        if (const auto byte = field<char>(row, 0x00))
          *cursor++ = byte;
        if (const auto byte = field<char>(row, 0x10))
          *cursor++ = byte;
      }
      while (field<char>(number, 0) == ' ')
        ++number;
      *cursor++ = '#';
      while (const auto byte = field<char>(number++, 0))
        *cursor++ = byte;
      *cursor++ = ')';
      if (flags & 0x10u) {
        *cursor++ = '-';
        *cursor++ = '-';
        *cursor++ = '>';
      }
      *cursor++ = ' ';
      break;
    }
  }
  core::copy_n_006c4b00(cursor, text, capacity - (cursor - output) - 1);
  output[capacity - 1] = '\0';
}

void format_transfer_driver_name(char *name, std::uint8_t *row) {
  auto *const first = reinterpret_cast<const char *>(row);
  auto *const last = first + 0x10;
  auto *const alternate = first + 0x24;
  const char *end = alternate;
  while (*static_cast<const volatile char *>(end))
    ++end;
  if (end != alternate)
    format_driver_name(name, "%s", alternate);
  else if (field<std::uint8_t>(row, 0))
    format_driver_name(name, "%s %s", first, last);
  else
    format_driver_name(name, "%s", last);
}

void publish_driver_notice(const char *name, std::uint32_t reason) {
  char message[0x40];
  format_driver_notice(message, sizeof message, reason, name);
  status_queue()->write(1, message);
}

void receive_transfer_driver_rows(std::uint8_t *row, std::uint32_t count) {
  for (; count; --count, row += 0xaf) {
    if (!field<std::uint8_t>(row, 0xac) && driver_notices_enabled) {
      bool notify = true;
      if (active_transfer_driver(field<std::uint32_t>(row, 0xa8)) &&
          transfer_driver(field<std::uint32_t>(row, 0xa8))) {
        auto *const prior = transfer_driver(field<std::uint32_t>(row, 0xa8));
        const auto prior_key = field<std::uint32_t>(prior, 0xa4);
        notify = prior_key != field<std::uint32_t>(row, 0xa4);
      }
      if (notify) {
        char full_name[0x100], name[0x20];
        format_transfer_driver_name(full_name, row);
        core::copy_n_006c4b00(name, full_name, 0x1f);
        name[0x1f] = '\0';
        publish_driver_notice(name, 0x81c);
      }
    }
    if (transfer_driver(field<std::uint32_t>(row, 0xa8))) {
      auto *const prior = transfer_driver(field<std::uint32_t>(row, 0xa8));
      const auto prior_key = field<std::uint32_t>(prior, 0xa4);
      if (prior_key == field<std::uint32_t>(row, 0xa4)) {
        const auto selected = selected_replay_view_row();
        if (field<std::uint32_t>(row, 0xa8) == selected &&
            driver_options_changed(row)) {
          const unsigned level =
              (phase() == 4 || phase() == 5) && subphase() == 3 ? 1 : 2;
          const auto bits = field<std::uint8_t>(row, 0xae);
          status_queue()->write(level,
                                bits & 2u ? 0x888ul : 0x88aul - (bits & 1u));
        }
      }
    }
    refresh_transfer_driver(row);
    const auto selected = selected_replay_view_row();
    if (field<std::uint32_t>(row, 0xa8) == selected)
      write_driver_option_bits(row);
  }
}

template <unsigned Slot, class Argument>
void call_transfer_slot(void *object, Argument argument) {
  using Method = void(__thiscall *)(void *, Argument);
  const auto table =
      field<std::uint8_t *>(static_cast<std::uint8_t *>(object), 0);
  field<Method>(table, Slot)(object, argument);
}

bool matches_summary_selection(const std::uint8_t *packet, unsigned offset) {
  if (phase() < 4 || phase() > 5)
    return false;
#if defined(NR2003_SERVER_FOREGROUND)
  const auto session =
      field<std::uint32_t>(cell(replay_session_index), 0); // 00566D70
#else
  const auto session = network::selected_recorded_session_00567260();
#endif
  if ((field<std::uint8_t>(packet, offset) & 0xfu) != session)
    return false;
#if defined(NR2003_SERVER_FOREGROUND)
  const auto row =
      field<std::uint32_t>(cell(replay_session_row), 0); // 00566D80
#else
  const auto row =
      static_cast<std::uint32_t>(background_session_row_0055a6b0()); // 00567270
#endif
  return (static_cast<std::uint32_t>(field<std::uint8_t>(packet, offset)) >>
          4) == row;
}

using SummaryRow = std::uint8_t[0x14];
constexpr double summary_seconds_per_tick = 0x1.0624dd2f1a9fcp-10;
constexpr double summary_time_limit = 0x1.0624dd1eb851fp+18;

std::uint8_t *summary_grid_cell(std::uint8_t *grid, std::uint32_t lane,
                                std::uint32_t lap) {
  const auto shift = field<std::uint32_t>(grid, 8) & 31u;
  auto *const cells = field<std::uint8_t *>(grid, 0xc);
  return reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(cells) + ((lane << shift) + lap) * 4u);
}

#if defined(NR2003_SERVER_FOREGROUND)
} // namespace
// ECX holds the grid; lane and the remaining arguments stay on the stack.
__declspec(noinline) void __fastcall apply_summary_grid_entry_00543240(
    network::RecordedGridView *view, void *, std::int32_t lane,
#else
// Main 00543730: insert a time, fill gaps, then rebuild the cache.
__declspec(noinline) void __thiscall apply_summary_grid_entry(
    network::RecordedGridView *view, std::int32_t lane,
#endif
    std::int32_t lap, double seconds, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth) {
  const auto cutoff = core::binding_compare_double(
      core::binding_load_double(&seconds), &summary_time_limit);
  if (!(static_cast<unsigned>(cutoff) & 0x100u))
    return;
  auto *const grid = reinterpret_cast<std::uint8_t *>(view);
  if (lane < 0 || lane >= field<std::int32_t>(grid, 0) || lap < 0 ||
      lap >= field<std::int32_t>(grid, 4))
    return;

  const auto ticks = core::binding_truncate_integer(
      core::binding_load_double(&seconds) * 1000.0L + 0.5L);
  constexpr std::uint32_t tick_mask = 0x0fffffffu;
  constexpr std::uint32_t present_mask = 0x1fffffffu;
  field<std::uint32_t>(summary_grid_cell(grid, lane, lap), 0) =
      (static_cast<std::uint32_t>(ticks) & tick_mask) | ((first & 1u) << 28) |
      ((second & 1u) << 29) | ((third & 1u) << 30) | ((fourth & 1u) << 31);

  while (lap != 0) {
    auto &previous =
        field<std::uint32_t>(summary_grid_cell(grid, lane, --lap), 0);
    if (previous & present_mask)
      break;
    previous = (first & 0x80000000u) | 0x10000000u;
  }
  const auto previous =
      field<std::uint32_t>(summary_grid_cell(grid, lane, lap), 0);
  if ((previous & present_mask) != 0 &&
      core::binding_compare_double(
          static_cast<long double>(previous & tick_mask) *
              summary_seconds_per_tick,
          &seconds) == core::X87Order::greater)
    view->reset_00544240();
  view->recompute_005442c0();
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace {
#endif

// Main 00543650 / Server 00543160: apply the highest lap, fastest time first.
__declspec(noinline) void __thiscall
apply_summary_grid_batch(network::RecordedGridView *view,
                         const SummaryRow *rows, std::int32_t count) {
  std::int32_t best = -1;
  std::int32_t highest_lap = -1;
  double fastest = 0x1.fffffffffffffp+1023;
  for (std::int32_t i = 0; i < count; ++i) {
    const auto lap = field<std::int32_t>(rows[i], 4);
    if (lap > highest_lap ||
        (lap == highest_lap && core::binding_compare_double(
                                   core::binding_load_double(&fastest),
                                   rows[i] + 8) == core::X87Order::greater)) {
      best = i;
      highest_lap = lap;
      fastest = field<double>(rows[i], 8);
    }
  }
  const auto apply = [view](const SummaryRow &row) {
#if defined(NR2003_SERVER_FOREGROUND)
    apply_summary_grid_entry_00543240(
        view, nullptr, field<std::int32_t>(row, 0), field<std::int32_t>(row, 4),
#else
    apply_summary_grid_entry(
        view, field<std::int32_t>(row, 0), field<std::int32_t>(row, 4),
#endif
        field<double>(row, 8), field<std::uint8_t>(row, 0x10),
        field<std::uint8_t>(row, 0x11), field<std::uint8_t>(row, 0x12),
        field<std::uint8_t>(row, 0x13));
  };
  if (best >= 0)
    apply(rows[best]);
  for (std::int32_t i = 0; i < count; ++i)
    if (i != best)
      apply(rows[i]);
}

// Main 005447F0 / Server 00544300: replace the requested lane prefix as raw
// DWORDs.
__declspec(noinline) void __thiscall
replace_summary_grid_prefix(network::RecordedGridView *view, std::uint32_t lane,
                            std::int32_t count, const std::uint8_t *words) {
  auto *const grid = reinterpret_cast<std::uint8_t *>(view);
  if (count >= field<std::int32_t>(grid, 4))
    return;
#if defined(NR2003_SERVER_FOREGROUND)
  const auto cached = lap_count_00543ed0(
      reinterpret_cast<const StartupLapRecords *>(view), lane);
#else
  const auto cached = reinterpret_cast<nr::physics::ModelLapRecords *>(view)
                          ->lap_count_005443c0(lane);
#endif
  copy_transfer_bytes(summary_grid_cell(grid, lane, 0), words,
                      static_cast<std::uint32_t>(count) * 4u);
  if (cached != -1)
    view->reset_00544240();
  view->recompute_005442c0();
}

using TransferRecordQuery = std::int32_t(__thiscall *)(void *);

template <unsigned Slot>
std::int32_t read_transfer_record_slot(std::uint8_t *object) {
  const auto table = field<std::uint8_t *>(object, 0);
  return field<TransferRecordQuery>(table, Slot)(object);
}

// Main 00535950 / Server 00535460: expand seven wire bytes to eight in the
// shared slots.
__declspec(noinline) void __thiscall
unpack_session_record_slots(std::uint8_t *slots, const std::uint8_t *packet) {
  if (field<std::uint8_t>(packet, 2) != 0) {
    auto *output = slots;
    const auto *input = packet + 5;
    unsigned i = 0;
    do {
      field<std::uint32_t>(output, 0) = field<std::uint32_t>(input, 0);
      field<std::uint8_t>(output, 4) = field<std::uint8_t>(input, 4) & 0x1fu;
      field<std::uint8_t>(output, 5) = field<std::uint8_t>(input, 6);
      field<std::uint16_t>(output, 6) =
          (field<std::uint16_t>(input, 4) >> 5) & 0x1ffu;
      input += 7;
      output += 8;
    } while (++i < field<std::uint8_t>(packet, 2));
  }
  field<std::uint32_t>(slots, 0x3ec) = field<std::uint8_t>(packet, 2);
}

void publish_context_status() {
  char text[0x50];
  text[0] = '\0';
  if (auto *const current = context()) {
    unsigned long ignored;
    if (reinterpret_cast<messageQueue *>(current + 0x86)
            ->read(&ignored, text, sizeof text))
      status_queue()->write(1, text);
  }
}

// Server 0050CCE0, Main 0050D1D0. The other bytes in each label stay intact.
void clear_session_summary() {
  auto *const counters = cell(summary_counters);
  for (unsigned offset = 0; offset != 12; offset += 4)
    field<std::uint32_t>(counters, offset) = 0;
  for (unsigned row = 0; row != 3; ++row)
    field<std::uint8_t>(cell(summary_labels), row * 0x50) = 0;
}

void reject_connection(int reason) {
  char text[0x20];
  format_status(text, reason);
  if (reason == 0x10)
    text[0x1f] = '\0';
  status_queue()->write(4, text);
  disconnect();
}

// Server 00625DC0, Main 006262B0.
bool start_lookup() {
  if (!query_available())
    return false;
  auto &sequence = field<std::uint32_t>(cell(lookup_sequence), 0);
  const auto value = sequence + 1u;
  sequence = value;
  field<std::uint32_t>(cell(lookup_pending), 0) = value;
  return true;
}

// Server 00625E30, Main 00626320. Leave a nonempty response live until it is
// queued.
bool lookup_result(std::uint32_t &size, bool &failed) {
  if (field<std::uint32_t>(cell(lookup_pending), 0))
    return false;
  auto *const response = cell(lookup_response);
  const auto status = field<std::int32_t>(response, 0);
  if (!status)
    return false;
  size = field<std::uint32_t>(response, 4);
  failed = status == 2;
  if (!failed && size)
    return true;
  auto *const worker = field<std::uint8_t *>(cell(lookup_worker), 0);
  field<std::uint32_t>(response, 0) = 0;
  field<std::uint32_t>(worker, 0x217c) = 0;
  return true;
}

void advance_connecting() {
  switch (subphase()) {
  case 0:
    if (!start_lookup()) {
      reject_connection(0x0f);
      return;
    }
    {
      const auto timeout = rate() * 120u;
      field<std::uint32_t>(cell(lookup_deadline), 0) = timeout + tick();
    }
    set_subphase(1);
    return;
  case 1: {
    clear_input();
    std::uint32_t size;
    bool failed;
    if (lookup_result(size, failed)) {
      if (failed)
        reject_connection(0x10);
      else if (!size)
        set_subphase(2);
      else if (submit(0x45, size, cell(lookup_response) + 8))
        field<std::uint32_t>(cell(lookup_response), 0) = 0;
    }
    const auto now = static_cast<std::int32_t>(tick());
    if (now > field<std::int32_t>(cell(lookup_deadline), 0))
      reject_connection(0x10);
    return;
  }
  case 2:
    if (submit(3, 0xe6, cell(connect_packet)))
      set_subphase(3);
    return;
  case 3:
    clear_input();
    return;
  }
}

void update_connecting() {
  switch (context_state()) {
  case 0:
  case 3:
  case 4:
    disconnect();
    break;
  case 2:
    update_transfer();
    if (phase() == 2)
      advance_connecting();
    break;
  }
}

void publish_connection_measurements(unsigned counter) {
  if (!valid_context())
    return;
  auto &ticks = field<std::uint32_t>(cell(counter), 0);
  const auto next = ticks - 1u;
  ticks = next;
  if (static_cast<std::int32_t>(next) >= 0 || !status_requested())
    return;
  char message[0x80];
  format_measurement(message, 0x464, static_cast<double>(latency() * 2.0L));
  status_queue()->write(1, message);
  format_measurement(message, 0x465, static_cast<double>(receive_ratio()));
  status_queue()->write(1, message);
  ticks = rate();
}

int receive_used() { return ::ringbufUsed(context() + 0x11f9); }
int receive_packet(std::uint8_t *packet) {
  ::ringbufRead(packet, 1, context() + 0x11f9);
  return network::packet_type_005c3650(packet);
}

void wait_for_background_start() {
  const auto state = static_cast<std::uint32_t>(context_state());
  if (state > 4)
    return;
  if (state != 2) {
    disconnect();
    return;
  }
  update_transfer();
  std::uint8_t packet[16];
  while (receive_used() > 0 && phase() == 3) {
    if (receive_packet(packet) == 5)
      accept_start(packet);
  }
  if (phase() == 3 && send_available() > 0) {
    std::uint8_t request[16]{7};
    field<std::uint32_t>(request, 4) = static_cast<std::uint32_t>(track_key());
    send_packet(request);
  }
  publish_connection_measurements(waiting_status_ticks);
}

// Server 0055C260 / Main 0055C750. The phase setter clears the subphase.
void resume_after_replay(const std::uint8_t *packet) {
  if (packet[0] & 0x40u)
    return;
  const auto &packet_ticks =
      reinterpret_cast<const volatile Packed<std::uint32_t> *>(packet + 4)
          ->value;
  const auto shift = packet_ticks;
  auto *row = cell(resume_rows);
  for (unsigned i = 0; i != 48; ++i, row += 0x32c)
    shift_replay_ticks(row, shift);

  const auto published_tick = packet_ticks;
  const auto clock = field<std::uint32_t>(cell(resume_clock), 0);
  field<std::uint32_t>(cell(resume_tick), 0) = published_tick;
  const auto target = static_cast<std::uint16_t>(packet_ticks + clock - 1u);
  const auto delta = static_cast<std::uint16_t>(background_count() - target);
  if (delta)
    set_background_count(
        static_cast<std::uint16_t>(background_count() + delta));

  const auto saved_subphase = subphase();
  set_live_phase();
  set_subphase(saved_subphase);
  set_resume_transition_rate(0x3f800000u);
  play_focused_effects();
}

// Server 00574870 / Main 00574D60: only flagged local rows trigger a refresh.
bool local_view_needs_refresh() {
  auto *row = cell(replay_view_rows);
  for (unsigned i = 0; i != 48; ++i, row += 0xce) {
    if (field<std::uint8_t>(row, 3) && field<std::uint8_t>(row, 0))
      return true;
  }
  return false;
}

void update_background_replay() {
  const auto state = static_cast<std::uint32_t>(context_state());
  if (state > 4)
    return;
  if (state != 2) {
    end_race();
    disconnect();
    return;
  }
  update_transfer();
  std::uint8_t packet[16];
  while (phase() == 5 && receive_used() > 0) {
    switch (receive_packet(packet)) {
    case 4:
      end_race();
      leave_session();
      break;
    case 5:
      sync_replay(packet);
      break;
    case 6:
      resume_race(packet);
      break;
    }
  }
  if (phase() == 5) {
    tick_replay();
    clear_session_summary();
    if (send_available() > 0) {
      const std::uint8_t waiting[16]{0x4b};
      send_packet(waiting);
    }
  }
  if (phase() == 5 && subphase() != 3 && local_view_needs_refresh()) {
    stop_recording();
    refresh_replay_view();
    clear_input();
  }
  publish_connection_measurements(replay_status_ticks);
}

// Main 0055B450 / Server 0055AF60. Address-only providers retain their native
// call shape; the two images do not share recorder, queue or model state.
#if defined(NR2003_SERVER_FOREGROUND)
constexpr unsigned live_status_ticks = 0x00c0724c;
constexpr unsigned live_seen_models = 0x00c071a8;
constexpr unsigned live_model_expiry = 0x00c06448;
constexpr unsigned live_engine = 0x00e0a798;
constexpr unsigned live_engine_argument = 0x00c061e0;
constexpr auto live_begin_recording = enable_recording_00501280;
constexpr auto live_begin_record = begin_controller_record_005012a0;
constexpr auto live_begin_event = begin_controller_event_00501380;
constexpr auto live_append_event = append_controller_event_005014f0;
constexpr auto live_commit_event = commit_controller_event_00501550;
constexpr auto live_reserve_event = reserve_controller_event_00501530;
constexpr auto live_finish_record = finish_controller_record_00501610;
constexpr auto live_finish_mode_two = phase_four_provider_00550560;
constexpr auto live_finish_mode_three = phase_four_provider_00550640;
constexpr auto live_read_float = phase_four_provider_005244a0;
constexpr auto live_write_float = phase_four_provider_00524490;
constexpr auto live_accept_short_model = accept_live_short_model_0055ae00;
constexpr auto live_expand_model = phase_four_provider_00592870;
constexpr auto live_accept_transition = accept_phase_four_transition_0055bfc0;
constexpr auto live_accept_extended = accept_live_extended_model_0055bf30;
constexpr auto live_simulate = phase_four_provider_0055bae0;
constexpr auto live_update_view = update_replay_view_005692f0;
constexpr auto live_check_view_clock = phase_four_provider_00538ea0;
constexpr auto live_set_packet_type = set_packet_count_005c3180;
constexpr auto live_build_extended = build_embedded_car_packet_005a1b50;
constexpr auto live_build_short = build_live_short_model_packet_005a1d90;
constexpr auto live_record_selected = phase_four_provider_0055ae60;
constexpr auto live_record_model = phase_four_provider_0055af20;
constexpr auto live_replay_playing = recording_playing_00501f70;
constexpr auto live_replay_transition = replay_model_transition_00502f80;
constexpr auto live_default_transition = active_model_transition_0055a120;
constexpr auto live_recording_tick = advance_recording_tick_00503590;
constexpr auto live_after_refresh = phase_four_provider_0050dd90;
constexpr auto live_recorder_configuration =
    apply_record_controller_track_0053f850;
constexpr auto live_foreground_callback = phase_four_provider_00572520;
constexpr auto live_request_foreground = request_foreground_action_005f74b0;
constexpr auto live_recorder_first = restore_recorded_track_positions_0053fea0;
constexpr auto live_recorder_second = apply_recorded_pit_lane_points_00540060;
constexpr auto live_recorder_poll = phase_four_provider_0053fdc0;
constexpr auto live_engine_lock = lock_protected_005f53a0;
constexpr auto live_engine_unlock = unlock_protected_005f53b0;
constexpr auto live_send = enqueue_context_packets_005c29d0;

std::uint32_t live_session_index() {
  return field<std::uint32_t>(cell(replay_session_index), 0);
}
std::uint32_t live_session_stage() {
  return field<std::uint32_t>(cell(replay_session_stage), 0);
}
std::uint8_t *live_model(std::uint32_t index) {
  return static_cast<std::uint8_t *>(model_render_record_00562a80(index));
}
void live_reset_model_aux(std::uint8_t *row) { reset_model_aux_0059f5a0(row); }
void live_reset_position() { phase_four_provider_00540b90(recorder()); }
void live_copy_model_packet(void *output, const void *packet) {
  phase_four_provider_0054aef0(output, nullptr, packet);
}
std::uint8_t *live_record_list() { return cell(0x00c077d8); }
std::uint8_t *live_engine_object() { return cell(live_engine); }
void live_begin_engine(std::uint32_t index, std::uint32_t key,
                       void *configuration) {
  phase_four_provider_005a3c10(live_engine_object(), nullptr, index, key,
                               configuration);
}
int live_receive_used() { return ::ringbufUsed(context() + 0x11f9); }
void live_receive(std::uint8_t *socket, std::int32_t count,
                  std::uint8_t *output) {
  ::ringbufRead(output, count, socket + 0x11f9);
}
std::uint32_t live_packet_type(const std::uint8_t *packet) {
  const auto header = field<std::uint16_t>(packet, 0);
  return header & 1u ? ((header >> 1) & 0x1fu) + 1u : 0;
}
#else
constexpr unsigned live_status_ticks = 0x00c081dc;
constexpr unsigned live_seen_models = 0x00c08138;
constexpr unsigned live_model_expiry = 0x00c073d8;
constexpr unsigned live_engine_argument = 0x00c07170;
constexpr auto live_begin_recording = network::enable_recording_00501770;
constexpr auto live_begin_record = network::begin_controller_record_00501790;
constexpr auto live_begin_event = network::begin_controller_event_00501870;
constexpr auto live_append_event = network::append_controller_event_005019e0;
constexpr auto live_commit_event = network::commit_controller_event_00501a40;
constexpr auto live_reserve_event = network::reserve_controller_event_00501a20;
constexpr auto live_finish_record = network::finish_controller_record_00501b00;
constexpr auto live_finish_mode_two = phase_four_provider_00550a50;
constexpr auto live_finish_mode_three = phase_four_provider_00550b30;
constexpr auto live_read_float = phase_four_provider_00524990;
constexpr auto live_write_float = phase_four_provider_00524980;
constexpr auto live_accept_short_model = accept_live_short_model_0055b2f0;
constexpr auto live_expand_model = phase_four_provider_00592d60;
constexpr auto live_accept_transition = phase_four_provider_0055c4b0;
constexpr auto live_accept_extended = phase_four_provider_0055c420;
constexpr auto live_simulate = phase_four_provider_0055bfd0;
constexpr auto live_update_view = update_replay_view_005697e0;
constexpr auto live_check_view_clock = phase_four_provider_00539390;
constexpr auto live_set_packet_type = network::set_packet_count_005c3670;
constexpr auto live_build_extended = build_embedded_car_packet_005a2040;
constexpr auto live_build_short = build_live_short_model_packet_005a2280;
constexpr auto live_record_selected = phase_four_provider_0055b350;
constexpr auto live_record_model = phase_four_provider_0055b410;
constexpr auto live_replay_transition = network::recording_transition_00503470;
constexpr auto live_default_transition =
    network::default_session_transition_0055a610;
constexpr auto live_recording_tick = advance_recording_tick_00503a80;
constexpr auto live_after_refresh = phase_four_provider_0050e280;
constexpr auto live_recorder_configuration =
    network::apply_record_controller_track_0053fd40;
constexpr auto live_foreground_callback = phase_four_provider_00572a10;
constexpr auto live_request_foreground = request_foreground_action_005f79a0;
constexpr auto live_recorder_first = restore_recorded_track_positions_00540390;
constexpr auto live_recorder_second = apply_recorded_pit_lane_points_00540550;
constexpr auto live_recorder_poll = phase_four_provider_005402b0;
constexpr auto live_engine_lock = network::lock_protected_005f5890;
constexpr auto live_engine_unlock = network::unlock_protected_005f58a0;
constexpr auto live_send = network::enqueue_context_packets_005c2ec0;
constexpr auto live_session_index =
    network::selected_session_mode_index_0055a6a0;
constexpr auto live_session_stage = network::record_controller_stage_0055a730;
constexpr auto live_model = server_model_interface_00562f70;
constexpr auto live_reset_model_aux =
    nr::physics::initialize_model_aux_0059fa90;
constexpr auto live_packet_type = network::packet_type_005c3650;

bool live_replay_playing() {
  return (nr::physics::check_default_model_00502460() & 0xff) != 0;
}
void live_reset_position() {
  network::reset_record_controller_position_00541080(recorder(), nullptr);
}
void live_copy_model_packet(void *output, const void *packet) {
  static_cast<ServerSessionPacket *>(output)->copy_0054b3e0(packet);
}
std::uint8_t *live_record_list() {
  return background_configuration_view_00c08768;
}
std::uint8_t *live_engine_object() { return alternate_session_engine_00e0b728; }
void live_begin_engine(std::uint32_t index, std::uint32_t key,
                       void *configuration) {
  reinterpret_cast<ServerSessionEngine *>(live_engine_object())
      ->begin_session_005a4100(index, key, configuration);
}
int live_receive_used() {
  return network::context_receive_used_005c2ea0(context());
}
void live_receive(std::uint8_t *socket, std::int32_t count,
                  std::uint8_t *output) {
  network::read_context_received_005c2f70(socket, count, output);
}
#endif

bool live_replay_request() { return subphase() == 1 || subphase() == 2; }
std::uint32_t live_recorder_mode() {
  return field<std::uint32_t>(recorder(), 0x438);
}

bool live_service_recorder_request() {
  if (phase() != 4 || subphase() != 3 || !live_recorder_mode() ||
      !field<std::uint8_t>(recorder(), 0x43d) ||
      field<std::uint32_t>(recorder(), 0x42c) == 0xc3fa0000u)
    return false;
  if (live_recorder_mode() == 2) {
    stop_recording();
    live_finish_mode_two();
    clear_input();
    return true;
  }
  if (live_recorder_mode() == 3) {
    stop_recording();
    live_finish_mode_three();
    live_write_float(static_cast<float>(live_read_float()));
    clear_input();
    return true;
  }
  live_reset_position();
  return false;
}

void live_record_clock() {
  if ((background_count() & 7u) != 7)
    return;
  live_begin_event(0xd);
  if (auto *output = static_cast<std::uint8_t *>(live_reserve_event(4))) {
    const auto index = live_session_index();
    auto bits = (field<std::uint32_t>(output, 0) & ~0xfu) | (index & 0xfu);
    field<std::uint32_t>(output, 0) = bits;
    const auto stage = static_cast<std::uint32_t>(live_session_stage());
    bits = (bits & ~0xf0u) | ((stage << 4) & 0xf0u);
    field<std::uint32_t>(output, 0) = bits;
    static constexpr double scale = 100.0;
    long double clock;
    __asm__ volatile("fldl %1; fmull %2"
                     : "=t"(clock)
                     : "m"(field<double>(cell(background_start_clock), 0)),
                       "m"(scale));
    // Both CRT variants wait after saving the control word as well as before.
    std::uint16_t control;
    __asm__ volatile("fstcw %0; fwait" : "=m"(control) : "t"(clock) : "memory");
    const auto truncate = static_cast<std::uint16_t>(control | 0x0c00u);
    std::int64_t ticks;
    __asm__ volatile("fldcw %2; fistpll %0; fldcw %3"
                     : "=m"(ticks)
                     : "t"(clock), "m"(truncate), "m"(control)
                     : "st", "memory");
    field<std::uint32_t>(output, 0) =
        (field<std::uint32_t>(output, 0) & 0xffu) |
        (static_cast<std::uint32_t>(ticks) << 8);
  }
  live_commit_event();
}

void live_dispatch_packet(std::uint8_t *packet, std::uint8_t *extended,
                          std::uint8_t *model_packet, std::uint8_t *seen) {
  switch (live_packet_type(packet)) {
  case 0: {
    const auto index = selected_replay_view_row();
    if ((field<std::uint32_t>(packet, 4) >> 24 & 0x7fu) != index) {
      live_accept_short_model(packet);
      field<std::uint8_t>(seen, field<std::uint32_t>(packet, 4) >> 24 & 0x7fu) =
          1;
    }
    break;
  }
  case 4:
    end_race();
    leave_session();
    break;
  case 5:
    live_begin_event(4);
    live_append_event(16, packet);
    live_commit_event();
    sync_replay(packet);
    break;
  case 6:
    live_accept_transition(packet);
    break;
  case 0x10: {
    live_copy_model_packet(model_packet, packet);
    live_expand_model(model_packet);
    auto *model = live_model(field<std::uint32_t>(model_packet, 4) & 0x7fu);
    copy_transfer_bytes(model + 0x1493, model_packet, 0x68);
    break;
  }
  case 0x20: {
    const auto header = field<std::uint32_t>(packet, 0);
    const auto count = static_cast<std::int32_t>((header >> 6) & 0xfu);
    if (!count) {
      live_accept_extended(packet);
      break;
    }
    const auto third = field<std::uint32_t>(packet, 8);
    const auto second = field<std::uint32_t>(packet, 4);
    field<std::uint32_t>(extended, 0) = header;
    field<std::uint32_t>(extended, 8) = third;
    auto *const socket = context();
    field<std::uint32_t>(extended, 4) = second;
    field<std::uint32_t>(extended, 12) = field<std::uint32_t>(packet, 12);
    live_receive(socket, count, extended + 16);
    live_accept_extended(extended);
    break;
  }
  }
}

void live_expire_models(const std::uint8_t *seen) {
  unsigned i = 0;
  while (i != 48 && !field<std::uint8_t>(seen, i))
    ++i;
  if (i == 48)
    return;
  auto *row = cell(resume_rows);
  auto *expiry = cell(live_model_expiry);
  for (i = 0; i != 48; ++i, row += 0x32c, expiry += 4) {
    if (field<std::uint8_t>(seen, i)) {
      field<std::uint32_t>(expiry, 0) = 3;
    } else if (i != selected_replay_view_row() &&
               field<std::uint32_t>(live_model(i), 4)) {
      const auto left = field<std::uint32_t>(expiry, 0) - 1u;
      field<std::uint32_t>(expiry, 0) = left;
      if (static_cast<std::int32_t>(left) <= 0) {
        live_reset_model_aux(row);
        field<std::uint32_t>(row, 0x270) = i;
      }
    }
  }
}

void live_send_sync(std::uint8_t *packet) {
  auto &latch = field<std::uint8_t>(cell(background_start_latch), 0);
  if (!latch || send_available() <= 0)
    return;
  live_set_packet_type(packet, 5);
  const auto index = live_session_index();
  const auto stage = static_cast<std::uint32_t>(live_session_stage());
  const auto mode = field<std::uint8_t>(packet, 2) & 0xfu;
  field<std::uint16_t>(packet, 2) =
      static_cast<std::uint16_t>(mode | ((index & 0xffu) << 4) | (stage << 12));
  const unsigned replay = subphase() == 1 ? 1 : subphase() == 2 ? 2 : 0;
  const auto low = field<std::uint8_t>(packet, 0);
  const auto header = field<std::uint16_t>(packet, 0);
  field<std::uint16_t>(packet, 0) =
      header ^ static_cast<std::uint16_t>((low ^ (replay << 6)) & 0xc0u);
  const auto key = track_key();
  auto *const socket = context();
  field<std::uint32_t>(packet, 8) = static_cast<std::uint32_t>(key);
  field<std::uint32_t>(packet, 12) = 0;
  live_send(socket, 1, packet);
  latch = 0;
}

// Re-evaluate playback and the published transition after each provider.
bool live_needs_view_packet(std::uint8_t *model, bool had_model) {
  if (had_model && field<std::uint32_t>(model, 4)) {
    if (live_replay_playing()) {
      auto *transition =
          reinterpret_cast<std::uint8_t *>(live_replay_transition());
      if (field<std::uint8_t *>(transition, 0xc) != model)
        return !live_replay_request();
      transition = reinterpret_cast<std::uint8_t *>(live_replay_transition());
      if (field<std::uint32_t>(transition, 4) == 0x11)
        return !live_replay_request();
    }
    if (live_replay_playing())
      return false;
    auto *transition =
        reinterpret_cast<std::uint8_t *>(live_default_transition());
    if (field<std::uint8_t *>(transition, 0xc) == model &&
        field<std::uint32_t>(transition, 4) != 0x11)
      return false;
  }
  return !live_replay_request();
}

void live_send_model(std::uint8_t *short_packet, std::uint8_t *extended) {
  auto *const model = live_model(selected_replay_view_row());
  const bool had_model = field<std::uint32_t>(model, 4) != 0;
  if (had_model) {
    if (context_mode(context()) != 1) {
      if ((static_cast<std::uint32_t>(send_available()) << 4) >= 0x40u) {
        live_build_extended(extended);
        const auto header = field<std::uint32_t>(extended, 0);
        auto *const socket = context();
        live_send(socket, ((header >> 6) & 0xfu) + 1, extended);
      } else if (send_available() > 0) {
        live_build_short(short_packet);
        send_packet(short_packet);
      }
    }
    live_record_selected();
  }
  if (!live_needs_view_packet(model, had_model))
    return;
  live_set_packet_type(extended, 0x12);
  std::uint32_t index = 0x7f;
  if (live_replay_playing()) {
    auto *transition =
        reinterpret_cast<std::uint8_t *>(live_replay_transition());
    if (field<std::uint8_t *>(transition, 0xc)) {
      transition = reinterpret_cast<std::uint8_t *>(live_replay_transition());
      index =
          field<std::uint32_t>(field<std::uint8_t *>(transition, 0xc), 0x5b2);
    }
  } else {
    auto *const transition =
        reinterpret_cast<std::uint8_t *>(live_default_transition());
    if (auto *const current = field<std::uint8_t *>(transition, 0xc))
      index = field<std::uint32_t>(current, 0x5b2);
  }
  const auto header = field<std::uint32_t>(extended, 0);
  field<std::uint32_t>(extended, 4) = 0;
  const auto low = field<std::uint16_t>(extended, 0);
  field<std::uint16_t>(extended, 0) =
      low ^ static_cast<std::uint16_t>(((index << 6) ^ header) & 0x1fc0u);
  if (send_available() > 0)
    send_packet(extended);
}

void live_record_models() {
  auto *const list = live_record_list();
#if defined(NR2003_SERVER_FOREGROUND)
  const auto count = field<std::int32_t>(list, 4);
#else
  const auto count =
      field<std::int32_t>(background_configuration_view_00c0876c, 0);
#endif
  const auto selected =
      field<std::uint32_t>(live_model(selected_replay_view_row()), 4) != 0;
  if (count > static_cast<std::int32_t>(selected)) {
    live_begin_event(3);
    if (auto *node = field<std::uint8_t *>(list, 0)) {
      for (;;) {
        const auto link = field<std::uintptr_t>(node, 4);
        auto *const next =
            reinterpret_cast<std::uint8_t *>(link ? link - 4u : 0u);
        live_record_model(node);
        const auto *const head = field<std::uint8_t *>(list, 0);
        if (next == head)
          break;
        node = next;
      }
    }
    live_commit_event();
  }
  live_finish_record();
}

void live_service_transfers(char *status) {
  auto *const latches = cell(transfer_latches);
  if (!field<std::uint8_t>(latches, 1) && field<std::uint8_t>(latches, 0)) {
    live_recorder_configuration(recorder(), nullptr, cell(weekend_packet));
    const auto key = static_cast<std::uint32_t>(track_key());
    const auto index = live_session_index();
    live_begin_engine(index, key, cell(live_engine_argument));
    stop_recording();
    auto *const engine = live_engine_object();
    std::uint32_t ready = 1;
    auto *const lock = engine + 0xbc;
    live_engine_lock(lock);
    auto *const first = field<std::uint8_t *>(engine, 0xb0);
    auto *const second = field<std::uint8_t *>(engine, 0xb8);
    const auto first_word = field<std::uint32_t>(first, 0);
    const auto second_word = field<std::uint32_t>(second, 0);
    live_engine_unlock(lock);
    live_request_foreground(
        live_foreground_callback, &ready,
        reinterpret_cast<void *>(
            static_cast<std::uintptr_t>(first_word ^ second_word)));
    field<std::uint8_t>(latches, 1) = 1;
  }

  if (!field<std::uint8_t>(recorder(), 0x452) &&
      field<std::uint8_t>(recorder(), 0x451))
    live_recorder_first(recorder());
  if (!field<std::uint8_t>(recorder(), 0x48c) &&
      field<std::uint8_t>(recorder(), 0x48b))
    live_recorder_second(recorder());
  if (!field<std::uint8_t>(latches, 3) && field<std::uint8_t>(latches, 2)) {
    std::int32_t reason;
    if (!live_recorder_poll(recorder(), nullptr, &reason)) {
      format_start_error(status, 0x20, reason, nullptr);
      status_queue()->write(4, status);
      if (context_mode(context()) != 1)
        close_context(context());
      else if (!submit_start_failure())
        return;
    }
    field<std::uint8_t>(latches, 3) = 1;
  }
}

void live_publish_measurements(char *status) {
  if (!valid_context())
    return;
  auto &ticks = field<std::uint32_t>(cell(live_status_ticks), 0);
  const auto next = ticks - 1u;
  ticks = next;
  if (static_cast<std::int32_t>(next) >= 0 || !status_requested())
    return;
  auto delay = latency();
  __asm__ volatile("fadd %%st(0), %%st(0)" : "+t"(delay));
  format_measurement(status, 0x464, static_cast<double>(delay));
  status_queue()->write(1, status);
  format_measurement(status, 0x465, static_cast<double>(receive_ratio()));
  status_queue()->write(1, status);
  ticks = rate();
}

void update_background_live() {
  const auto state = static_cast<std::uint32_t>(context_state());
  if (state > 4)
    return;
  if (state != 2) {
    end_race();
    disconnect();
    return;
  }
  if (!recording_active() && !live_replay_request())
    live_begin_recording();
  live_begin_record();
  auto *const pending_tick = cell(resume_tick);
  if (field<std::uint32_t>(pending_tick, 0)) {
    live_begin_event(0xc);
    live_append_event(4, pending_tick);
    live_commit_event();
    field<std::uint32_t>(pending_tick, 0) = 0;
  }
  update_transfer();
  if (live_service_recorder_request())
    return;
  live_record_clock();

  // The packet slots overlap the extended-packet and status scratch exactly
  // where the native frame reuses them. Do not zero their untouched bytes.
  std::uint8_t scratch[0x188];
  auto *const packet = scratch;
  auto *const short_packet = scratch + 0x10;
  auto *const extended = scratch + 0x20;
  auto *const model_packet = scratch + 0x120;
  auto *const seen = cell(live_seen_models);
  for (unsigned i = 0; i != 48; i += 4)
    field<std::uint32_t>(seen, i) = 0;
  const auto index = live_session_index();
  while (live_receive_used() > 0 && phase() == 4 &&
         live_session_index() == index) {
    live_receive(context(), 1, packet);
    live_dispatch_packet(packet, extended, model_packet, seen);
  }
  live_expire_models(seen);

  if (phase() == 4 && live_session_index() == index) {
    if (!live_replay_request()) {
      live_simulate();
    } else {
      live_update_view(live_default_transition());
      live_check_view_clock();
    }
    live_send_sync(short_packet);
    live_send_model(short_packet, extended);
    live_record_models();
  }
  live_recording_tick();
  if (phase() == 4 && live_session_index() == index) {
    if (subphase() != 3 && local_view_needs_refresh()) {
      stop_recording();
      refresh_replay_view();
      clear_input();
    }
    live_after_refresh();
  }
  auto *const status = reinterpret_cast<char *>(extended);
  live_service_transfers(status);
  live_publish_measurements(status);
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Keep this in a separate translation unit from the binder so the compiler
// writes both stack arguments that the binder reads through its frame pointer.
__declspec(noinline) void __cdecl
bind_recorded_auxiliary_position_00524420(std::uint32_t index,
                                          const void *point) {
  bind_auxiliary_position_005213d0(cell(0x00bd01a0), index, point);
}
#else
// Main 00524910 calls the position binder through the 00521940 jump thunk.
__declspec(noinline) void __cdecl
bind_recorded_auxiliary_position_00524910(std::uint32_t index,
                                          const void *point) {
  auto *const control =
      reinterpret_cast<VehicleAuxiliaryControl *>(cell(0x00bd1130));
  control->bind_position_005218c0(index, point);
}
#endif

// Main [00540390, 00540433), Server [0053FEA0, 0053FF43).
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void __fastcall
restore_recorded_track_positions_0053fea0(std::uint8_t *recorder) {
  constexpr auto bind_position = bind_recorded_auxiliary_position_00524420;
  constexpr unsigned grid_base = 0x00bdcfb0;
#else
__declspec(noinline) void __fastcall
restore_recorded_track_positions_00540390(std::uint8_t *recorder) {
  constexpr auto bind_position = bind_recorded_auxiliary_position_00524910;
  constexpr unsigned grid_base = 0x00bddf40;
#endif
  for (unsigned offset = 0; offset != 0x18; offset += 4)
    field<std::uint32_t>(recorder, 0x453 + offset) =
        field<std::uint32_t>(recorder, 0x46d + offset);
  field<std::uint16_t>(recorder, 0x46b) = field<std::uint16_t>(recorder, 0x485);

  const auto pit_index = field<std::uint8_t>(recorder, 0x453);
  if (pit_index != 0xff) {
#if defined(NR2003_SERVER_FOREGROUND)
    const auto *point = resolve_track_range_point_00535d90(
        reinterpret_cast<TrackRangeDirectory *>(track_range_directory_00bdae08),
        pit_index);
#else
    const auto *point =
        nr::physics::pit_lane_map_00bdbd98.entry_00536280(pit_index);
#endif
    if (point) {
      auto *const destination = const_cast<std::uint8_t *>(
          reinterpret_cast<const std::uint8_t *>(point));
      field<std::uint32_t>(destination, 0) =
          field<std::uint32_t>(recorder, 0x455);
      field<std::uint32_t>(destination, 4) =
          field<std::uint32_t>(recorder, 0x459);
      field<std::uint32_t>(destination, 8) =
          field<std::uint32_t>(recorder, 0x45d);
      bind_position(field<std::uint8_t>(recorder, 0x453), point);
    }
  }

  const auto grid_index = field<std::uint8_t>(recorder, 0x454);
  if (grid_index != 0xff) {
    const auto address = reinterpret_cast<std::uintptr_t>(cell(grid_base)) +
                         8u + grid_index * 12u;
    if (address) {
      auto *const destination = reinterpret_cast<std::uint8_t *>(address);
      field<std::uint32_t>(destination, 0) =
          field<std::uint32_t>(recorder, 0x461);
      field<std::uint32_t>(destination, 4) =
          field<std::uint32_t>(recorder, 0x465);
      field<std::uint32_t>(destination, 8) =
          field<std::uint32_t>(recorder, 0x469);
    }
  }
  field<std::uint8_t>(recorder, 0x452) = 1;
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void __fastcall
apply_recorded_pit_lane_points_00540060(std::uint8_t *recorder) {
  auto *const directory = track_range_directory_00bdae08;
#else
__declspec(noinline) void __fastcall
apply_recorded_pit_lane_points_00540550(std::uint8_t *recorder) {
  auto &directory = nr::physics::pit_lane_map_00bdbd98;
#endif
  auto *source = recorder + 0x48d;
  for (std::int32_t index = 0; index < field<std::int32_t>(recorder, 0x487);
       ++index, source += 0xc) {
#if defined(NR2003_SERVER_FOREGROUND)
    if (index >= field<std::int32_t>(directory, 4))
      break;
    const auto *point = resolve_track_range_point_00535d90(
        reinterpret_cast<TrackRangeDirectory *>(directory), index);
#else
    if (index >= directory.total_entries_00536170())
      break;
    const auto *point = directory.entry_00536280(index);
#endif
    if (point) {
      auto *destination = const_cast<std::uint8_t *>(
          reinterpret_cast<const std::uint8_t *>(point));
      field<std::uint32_t>(destination, 0) = field<std::uint32_t>(source, 0);
      field<std::uint32_t>(destination, 4) = field<std::uint32_t>(source, 4);
      field<std::uint32_t>(destination, 8) = field<std::uint32_t>(source, 8);
    }
  }
  field<std::uint8_t>(recorder, 0x48c) = 1;
}

__declspec(noinline) void __cdecl reset_model_frame_filter_00410b30() {
#if defined(NR2003_SERVER_FOREGROUND)
  auto *const state = cell(0x00762750);
#else
  auto *const state = cell(0x007636e0);
#endif
  field<std::uint32_t>(state, 0) = 0;
  field<std::uint32_t>(state, 4) = 0;
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void __cdecl reset_model_draw_feature_flags_0055e350() {
  auto *const flags = cell(0x00c07750);
  constexpr auto model_draw_feature = model_draw_feature_00548510;
#else
__declspec(noinline) void __cdecl reset_model_draw_feature_flags_0055e840() {
  auto *const flags = cell(0x00c086e0);
  constexpr auto model_draw_feature = graphics::model_draw_feature_00548a00;
#endif
  for (std::uint32_t index = 0; index != 9; ++index)
    field<std::uint32_t>(flags, index * 4u) =
        static_cast<std::uint8_t>(model_draw_feature(index)) != 0;
  field<std::uint8_t>(flags, 0x24) = 1;
}

namespace {
enum : unsigned {
  curve_20_output_home = 4,
  // The remaining homes are addressed after saving ESI.
  curve_20_sample_stride = sizeof(std::uint32_t),
  curve_20_slope_home = curve_20_output_home + 2 * curve_20_sample_stride,
  curve_20_knee_home = curve_20_slope_home + curve_20_sample_stride,
  curve_20_width_home = curve_20_knee_home + curve_20_sample_stride,
  curve_20_correction_home = curve_20_width_home + curve_20_sample_stride,
  curve_20_first_sample = 0xc,
  curve_20_sample_count = 20,
  curve_20_compare_mask = 0x4100,
};
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
extern const std::uint32_t model_reset_curve_20_factor_006f4b1c = 0x421d7ae1u;
extern const std::uint32_t model_reset_curve_20_factor_006f4b2c = 0x408e5604u;
extern const std::uint32_t model_reset_curve_20_factor_006f4cd0 = 0xc4bb8000u;

__declspec(naked) void __cdecl build_model_reset_curve_20_0055dfa0(
#else
extern const std::uint32_t model_reset_curve_20_factor_006f5b1c = 0x421d7ae1u;
extern const std::uint32_t model_reset_curve_20_factor_006f5b2c = 0x408e5604u;
extern const std::uint32_t model_reset_curve_20_factor_006f5cd0 = 0xc4bb8000u;

__declspec(naked) void __cdecl build_model_reset_curve_20_0055e490(
#endif
    void *output, float slope, float knee, float width, float correction) {
  // The incoming knee home alternates between the signed index and rounded
  // x. Use the original homes throughout, even if a sample write aliases one.
  __asm {
        mov eax, dword ptr [esp + curve_20_output_home]
        push esi
        fld dword ptr [esp + curve_20_knee_home]
        fsub dword ptr [esp + curve_20_width_home]
        xor ecx, ecx
        lea esi, [eax + curve_20_first_sample]
        mov dword ptr [esp + curve_20_knee_home], ecx
        mov edx, esi
    sample_loop:
        fild dword ptr [esp + curve_20_knee_home]
        fmul dword ptr [SESSION_MODEL_PROFILE(menus::audio_percent_scale_006ea4a4, session_percent_006e94a4)]
        fst dword ptr [esp + curve_20_knee_home]
        fmul dword ptr [esp + curve_20_slope_home]
        fld dword ptr [esp + curve_20_knee_home]
        fcomp st(2)
        fnstsw ax
        and eax, curve_20_compare_mask
        jne store_sample
        fld dword ptr [esp + curve_20_knee_home]
        fsub st(0), st(2)
        fdiv dword ptr [esp + curve_20_width_home]
        fld st(0)
        fmul st(0), st(1)
        fmul st(0), st(1)
        fmul dword ptr [esp + curve_20_correction_home]
        faddp st(2), st(0)
        fstp st(0)
    store_sample:
        fstp dword ptr [edx]
        inc ecx
        add edx, curve_20_sample_stride
        cmp ecx, curve_20_sample_count
        mov dword ptr [esp + curve_20_knee_home], ecx
        jl sample_loop
        fstp st(0)
        fld dword ptr [SESSION_MODEL_PROFILE(model_reset_curve_20_factor_006f5b1c, model_reset_curve_20_factor_006f4b1c)]
        fmul dword ptr [SESSION_MODEL_PROFILE(model_reset_curve_20_factor_006f5b2c, model_reset_curve_20_factor_006f4b2c)]
        fmul dword ptr [SESSION_MODEL_PROFILE(model_reset_curve_20_factor_006f5cd0, model_reset_curve_20_factor_006f4cd0)]
        fmul dword ptr [SESSION_MODEL_PROFILE(session_geometry_scale_006ee5e4, session_geometry_scale_006ed5e4)]
        fstp dword ptr [esi]
        pop esi
        ret
  }
}

namespace {
enum : unsigned {
  interpolated_curve_stride = sizeof(std::uint32_t),
  interpolated_curve_output_home = 0xc, // After the first two pushes.
  interpolated_curve_angle_home = 0xc,  // After all four pushes.
  interpolated_curve_scale_home = 0x18,
  interpolated_curve_upper_home = 0x1c,
  interpolated_curve_lower_home = 0x24,
  interpolated_curve_call_args = 2 * interpolated_curve_stride,
  interpolated_curve_scale_before_cleanup =
      interpolated_curve_scale_home + interpolated_curve_call_args,
  interpolated_curve_lower_count = 35,
  interpolated_curve_upper_count = 34,
  interpolated_curve_first_sample = 0xc,
  interpolated_curve_center =
      interpolated_curve_first_sample +
      interpolated_curve_lower_count * interpolated_curve_stride,
  interpolated_curve_upper_start =
      interpolated_curve_center + interpolated_curve_stride,
};
} // namespace

extern const std::uint32_t
    SESSION_MODEL_PROFILE(model_reset_interpolated_curve_table_006f5b50,
                          model_reset_interpolated_curve_table_006f4b50)[28] = {
        0x00000000u, 0x42c80000u, 0x00000017u, 0x00000000u, 0x44160000u,
        0x44728000u, 0x449d8000u, 0x44b7c000u, 0x44c94000u, 0x44d84000u,
        0x44e38000u, 0x44ed8000u, 0x44f64000u, 0x44fdc000u, 0x45020000u,
        0x45052000u, 0x45084000u, 0x450b6000u, 0x450e8000u, 0x4511a000u,
        0x45156000u, 0x4518d000u, 0x451c4000u, 0x45200000u, 0x4523c000u,
        0x45282000u, 0x452c8000u, 0x45318000u,
    };
extern const std::uint32_t SESSION_MODEL_PROFILE(
    model_reset_interpolated_curve_factor_006ee488,
    model_reset_interpolated_curve_factor_006ed488) = 0xbf19999au;

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) void __cdecl build_model_reset_interpolated_curve_0055e020(
#else
__declspec(naked) void __cdecl build_model_reset_interpolated_curve_0055e510(
#endif
    void *output, float angle_scale, float upper_multiplier,
    std::uint32_t unused_fourth, float lower_multiplier,
    std::uint32_t unused_sixth) {
  // The saved ECX slot is the rounded angle home. Reload the original
  // argument homes even when an output store aliases one of them.
  __asm__ volatile(
      "pushl %%ecx\n\t"
      "pushl %%ebx\n\t"
      "movl %c[output_home](%%esp), %%ebx\n\t"
      "pushl %%esi\n\t"
      "pushl %%edi\n\t"
      "movl $0xbeb33333, %c[angle_home](%%esp)\n\t"
      "leal %c[first_sample](%%ebx), %%esi\n\t"
      "movl $%c[lower_count], %%edi\n"
      "1:\n\t"
      "flds %c[angle_home](%%esp)\n\t"
      "fmuls %c[scale_home](%%esp)\n\t"
      "pushl %%ecx\n\t"
      "fchs\n\t"
      "fstps (%%esp)\n\t"
      "pushl $%c[table]\n\t"
      "call %P[entry]\n\t"
      "fmuls %c[scale_before_cleanup](%%esp)\n\t"
      "addl $%c[call_args], %%esp\n\t"
      "addl $%c[stride], %%esi\n\t"
      "decl %%edi\n\t"
      "fmuls %c[lower_home](%%esp)\n\t"
      "fstps -%c[stride](%%esi)\n\t"
      "flds %c[angle_home](%%esp)\n\t"
      "fadds %[step]\n\t"
      "fstps %c[angle_home](%%esp)\n\t"
      "jne 1b\n\t"
      "flds %c[angle_home](%%esp)\n\t"
      "fadds %[step]\n\t"
      "movl $0, %c[center](%%ebx)\n\t"
      "leal %c[upper_start](%%ebx), %%esi\n\t"
      "movl $%c[upper_count], %%edi\n\t"
      "fstps %c[angle_home](%%esp)\n"
      "2:\n\t"
      "flds %c[angle_home](%%esp)\n\t"
      "fmuls %c[scale_home](%%esp)\n\t"
      "pushl %%ecx\n\t"
      "fstps (%%esp)\n\t"
      "pushl $%c[table]\n\t"
      "call %P[entry]\n\t"
      "fmuls %c[scale_before_cleanup](%%esp)\n\t"
      "addl $%c[call_args], %%esp\n\t"
      "addl $%c[stride], %%esi\n\t"
      "decl %%edi\n\t"
      "fmuls %c[upper_home](%%esp)\n\t"
      "fmuls %[factor]\n\t"
      "fstps -%c[stride](%%esi)\n\t"
      "flds %c[angle_home](%%esp)\n\t"
      "fadds %[step]\n\t"
      "fstps %c[angle_home](%%esp)\n\t"
      "jne 2b\n\t"
      "popl %%edi\n\t"
      "popl %%esi\n\t"
      "popl %%ebx\n\t"
      "popl %%ecx\n\t"
      "ret"
      :
      : [output_home] "i"(interpolated_curve_output_home),
        [angle_home] "i"(interpolated_curve_angle_home),
        [scale_home] "i"(interpolated_curve_scale_home),
        [upper_home] "i"(interpolated_curve_upper_home),
        [lower_home] "i"(interpolated_curve_lower_home),
        [scale_before_cleanup] "i"(interpolated_curve_scale_before_cleanup),
        [call_args] "i"(interpolated_curve_call_args),
        [stride] "i"(interpolated_curve_stride),
        [lower_count] "i"(interpolated_curve_lower_count),
        [upper_count] "i"(interpolated_curve_upper_count),
        [first_sample] "i"(interpolated_curve_first_sample),
        [center] "i"(interpolated_curve_center),
        [upper_start] "i"(interpolated_curve_upper_start),
        [table] "i"(&SESSION_MODEL_PROFILE(
            model_reset_interpolated_curve_table_006f5b50,
            model_reset_interpolated_curve_table_006f4b50)[0]),
        [entry] "i"(
            &SESSION_MODEL_PROFILE(interpolate_track_controller_005677d1,
                                   interpolate_track_controller_005672e1)),
        [step] "m"(SESSION_MODEL_PROFILE(menus::audio_percent_scale_006ea4a4,
                                         session_percent_006e94a4)),
        [factor] "m"(SESSION_MODEL_PROFILE(
            model_reset_interpolated_curve_factor_006ee488,
            model_reset_interpolated_curve_factor_006ed488))
      : "eax", "ecx", "edx", "cc", "memory", "st", "st(1)", "st(2)", "st(3)",
        "st(4)", "st(5)", "st(6)", "st(7)");
}

#if defined(NR2003_SERVER_FOREGROUND)
extern const std::uint32_t model_reset_curve_width_coefficient_006f4cd4 =
    0x3c8efa39u;
extern const std::uint32_t server_damage_event_limit_006f4838 = 0xbe4ccccdu;

__declspec(noinline) void __cdecl
build_model_reset_shape_curve_0055e400(void *output, float floor, float width) {
  const auto &width_coefficient = model_reset_curve_width_coefficient_006f4cd4;
  const auto &logarithm_input =
      model_bank_property_detail::bank_delta_tolerance_006e9668;
  const auto &one = session_one_006e87d8;
  const auto &x_origin = server_damage_event_limit_006f4838;
  const auto &x_step = session_percent_006e94a4;
#else
extern const std::uint32_t model_reset_curve_width_coefficient_006f5cd4 =
    0x3c8efa39u;

__declspec(noinline) void __cdecl
build_model_reset_shape_curve_0055e8f0(void *output, float floor, float width) {
  const auto &width_coefficient = model_reset_curve_width_coefficient_006f5cd4;
  const auto &logarithm_input = nr::physics::track_edge_constant_006ea668;
  const auto &one = nr::physics::track_one_006e97d8;
  const auto &x_origin = server_damage_event_limit_006f5838;
  const auto &x_step = menus::audio_percent_scale_006ea4a4;
#endif
  constexpr int sample_stride = sizeof(std::uint32_t);
  constexpr int sample_count = 41;
  constexpr int first_sample = 0xc;
  constexpr int last_sample = first_sample + (sample_count - 1) * sample_stride;
  constexpr int second_sample = first_sample + sample_stride;
  constexpr int penultimate_sample = last_sample - sample_stride;

  // Keep x, the range and the exponent coefficient live on the x87 stack.
  // GNU fdivrp with these operands encodes the native DE F9.
  __asm__ volatile(
      "flds %[width]\n\t"
      "fmuls %[width_coefficient]\n\t"
      "fldln2\n\t"
      "movl %[output], %%edx\n\t"
      "movl %[sample_count], %%ecx\n\t"
      "fldl %[logarithm_input]\n\t"
      "leal %c[first_sample](%%edx), %%eax\n\t"
      "fyl2x\n\t"
      "fld %%st(1)\n\t"
      "fmul %%st(2), %%st\n\t"
      "fdivrp %%st, %%st(1)\n\t"
      "fchs\n\t"
      "fstp %%st(1)\n\t"
      "flds %[one]\n\t"
      "fsubs %[floor]\n\t"
      "flds %[x_origin]\n"
      "1:\n\t"
      "fld %%st(0)\n\t"
      "fmul %%st(1), %%st\n\t"
      "addl %[sample_stride], %%eax\n\t"
      "decl %%ecx\n\t"
      "fmul %%st(3), %%st\n\t"
      "fchs\n\t"
      "fldl2e\n\t"
      "fmulp %%st, %%st(1)\n\t"
      "fld %%st(0)\n\t"
      "frndint\n\t"
      "fxch %%st(1)\n\t"
      "fsub %%st(1), %%st\n\t"
      "f2xm1\n\t"
      "fld1\n\t"
      "faddp %%st, %%st(1)\n\t"
      "fscale\n\t"
      "fstp %%st(1)\n\t"
      "fld %%st(2)\n\t"
      "fmulp %%st, %%st(1)\n\t"
      "fadds %[floor]\n\t"
      "fstps %c[previous](%%eax)\n\t"
      "fadds %[x_step]\n\t"
      "jne 1b\n\t"
      "movl %c[second_sample](%%edx), %%eax\n\t"
      "movl %c[penultimate_sample](%%edx), %%ecx\n\t"
      "fstp %%st(0)\n\t"
      "fstp %%st(0)\n\t"
      "movl %%eax, %c[first_sample](%%edx)\n\t"
      "movl %%ecx, %c[last_sample](%%edx)\n\t"
      "fstp %%st(0)"
      :
      : [output] "m"(output), [floor] "m"(floor), [width] "m"(width),
        [width_coefficient] "m"(width_coefficient),
        [logarithm_input] "m"(logarithm_input), [one] "m"(one),
        [x_origin] "m"(x_origin), [x_step] "m"(x_step),
        [sample_count] "i"(sample_count), [sample_stride] "i"(sample_stride),
        [previous] "i"(-sample_stride), [first_sample] "i"(first_sample),
        [second_sample] "i"(second_sample), [last_sample] "i"(last_sample),
        [penultimate_sample] "i"(penultimate_sample)
      : "eax", "ecx", "edx", "cc", "memory", "st", "st(1)", "st(2)", "st(3)",
        "st(4)", "st(5)");
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint32_t __cdecl
reset_callback_record_slots_005bc8e0() {
  constexpr unsigned count_flags = 0x00ede298;
  constexpr unsigned clear_following = 0x00edfa08;
  constexpr unsigned next_slot_index = 0x00eda5a0;
  constexpr unsigned active_slot_indices = 0x00ebecf0;
  constexpr unsigned active_slot_count = 0x00ebecec;
  constexpr unsigned end_index = 0x00ec302c;
  constexpr unsigned capacity = 0x00ec3028;
  constexpr unsigned list_cursor = 0x00ebf334;
  constexpr unsigned list_origin = 0x00ebe680;
#else
__declspec(noinline) std::uint32_t __cdecl
reset_callback_record_slots_005bcdd0() {
  constexpr unsigned count_flags = 0x00edf228;
  constexpr unsigned clear_following = 0x00ee0998;
  constexpr unsigned next_slot_index = 0x00edb530;
  constexpr unsigned active_slot_indices = 0x00ebfc80;
  constexpr unsigned active_slot_count = 0x00ebfc7c;
  constexpr unsigned end_index = 0x00ec3fbc;
  constexpr unsigned capacity = 0x00ec3fb8;
  constexpr unsigned list_cursor = 0x00ec02c4;
  constexpr unsigned list_origin = 0x00ebf610;
#endif
  constexpr std::uint32_t first_count = 0x5dc;
  constexpr std::uint32_t slot_count = 0x190;
  auto *destination = cell(count_flags);
  auto count = first_count;
  __asm__ volatile("rep stosl"
                   : "+D"(destination), "+c"(count)
                   : "a"(0u)
                   : "memory");
  destination = cell(clear_following);
  count = slot_count;
  __asm__ volatile("rep stosl"
                   : "+D"(destination), "+c"(count)
                   : "a"(0u)
                   : "memory");

  field<std::uint32_t>(cell(next_slot_index), 0) = 1;
  auto *const indices = cell(active_slot_indices);
  for (std::uint32_t i = 0; i != slot_count; ++i)
    field<std::uint32_t>(indices, i * 4) = i + first_count;
  field<std::uint32_t>(cell(active_slot_count), 0) = 0;
  field<std::uint32_t>(cell(end_index), 0) = first_count + slot_count;
  field<std::uint32_t>(cell(capacity), 0) = 0xdac;
  field<std::uint8_t *>(cell(list_cursor), 0) = cell(list_origin);
  return first_count + slot_count - 1; // Native EAX holds the last index.
}

struct CallbackDispatchCursors {
  std::uint8_t *volatile cursor;
  std::uint8_t *volatile head;
};
static_assert(sizeof(CallbackDispatchCursors) == 8);

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto *dispatch_arena = server_zero_state_00760000;
constexpr auto *dispatch_slots = dispatch_arena + 0x5deec0;
constexpr auto *dispatch_cursor_origin = dispatch_arena + 0x5e3ce8;
constexpr auto *dispatch_head_origin = dispatch_arena + 0x5e6d58;
constexpr auto *dispatch_ready = dispatch_arena + 0x5e6dd0;
#else
constexpr auto *dispatch_arena = main_zero_state_00761000;
constexpr auto *dispatch_slots = dispatch_arena + 0x5dee50;
constexpr auto *dispatch_cursor_origin = dispatch_arena + 0x5e3c78;
constexpr auto *dispatch_head_origin = dispatch_arena + 0x5e6ce8;
constexpr auto *dispatch_ready = dispatch_arena + 0x5e6d60;
#endif
} // namespace

// The adjacent writable pointers start with two arena relocations.
CallbackDispatchCursors callback_dispatch_cursors{dispatch_cursor_origin,
                                                  dispatch_head_origin};

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint32_t __cdecl reset_callback_dispatch_0057c440() {
#else
__declspec(noinline) std::uint32_t __cdecl reset_callback_dispatch_0057c930() {
#endif
  auto *destination = dispatch_slots;
  std::uint32_t count = 0x1388;
  __asm__ volatile("rep stosl"
                   : "+D"(destination), "+c"(count)
                   : "a"(0u)
                   : "memory");

  auto *cursor = callback_dispatch_cursors.cursor;
  while (cursor != dispatch_cursor_origin) {
    cursor -= 4;
    callback_dispatch_cursors.cursor = cursor;
    auto *const target = field<std::uint8_t *>(cursor, 0);
    field<std::uint32_t>(target, 0) = 0;
    cursor = callback_dispatch_cursors.cursor;
  }

#if defined(NR2003_SERVER_FOREGROUND)
  const auto result = reset_callback_record_slots_005bc8e0();
#else
  const auto result = reset_callback_record_slots_005bcdd0();
#endif
  field<std::uint32_t>(dispatch_ready, 0) = 0;
  callback_dispatch_cursors.head = dispatch_head_origin;
  return result;
}

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr unsigned dispatch_handle_origin = 0x00ebafd0;
constexpr unsigned dispatch_handle_limit = 0x00ebe680;
constexpr unsigned dispatch_lookup_origin = 0x00d3a0a0;
constexpr unsigned dispatch_secondary_slot_index = 0x00ec302c;
constexpr unsigned dispatch_next_slot_index = 0x00eda5a0;
#else
constexpr unsigned dispatch_handle_origin = 0x00ebbf60;
constexpr unsigned dispatch_handle_limit = 0x00ebf610;
constexpr unsigned dispatch_lookup_origin = 0x00d3b030;
constexpr unsigned dispatch_secondary_slot_index = 0x00ec3fbc;
constexpr unsigned dispatch_next_slot_index = 0x00edb530;
#endif

std::uint8_t *dispatch_handle_slot(std::uint32_t index) {
  return reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(cell(dispatch_handle_origin)) +
      static_cast<std::uintptr_t>(index) * 4u);
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint32_t __cdecl
already_registered_0057c3a0(const void *handle) {
#else
__declspec(noinline) std::uint32_t __cdecl
already_registered_0057c890(const void *handle) {
#endif
  const auto target = reinterpret_cast<std::uintptr_t>(
      field<std::uint8_t *>(static_cast<const std::uint8_t *>(handle), 0));
  return target >=
             reinterpret_cast<std::uintptr_t>(cell(dispatch_handle_origin)) &&
         target < reinterpret_cast<std::uintptr_t>(cell(dispatch_handle_limit));
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint8_t *__cdecl
find_record_0057c370(const void *handle) {
#else
__declspec(noinline) std::uint8_t *__cdecl
find_record_0057c860(const void *handle) {
#endif
  const auto target = reinterpret_cast<std::uintptr_t>(
      field<std::uint8_t *>(static_cast<const std::uint8_t *>(handle), 0));
  const auto origin =
      reinterpret_cast<std::uintptr_t>(cell(dispatch_lookup_origin));
  if (target < origin ||
      target >= reinterpret_cast<std::uintptr_t>(dispatch_slots))
    return nullptr;
  return field<std::uint8_t *>(dispatch_slots,
                               (target - origin) & ~std::uintptr_t{3});
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint32_t __cdecl next_callback_slot_005bc880() {
#else
__declspec(noinline) std::uint32_t __cdecl next_callback_slot_005bcd70() {
#endif
  auto &counter = field<std::uint32_t>(cell(dispatch_next_slot_index), 0);
  const auto index = counter;
  counter = index + 1u;
  return index;
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint32_t __cdecl
callback_slot_from_handle_005bc890(void *handle) {
#else
__declspec(noinline) std::uint32_t __cdecl
callback_slot_from_handle_005bcd80(void *handle) {
#endif
  auto &counter = field<std::uint32_t>(cell(dispatch_secondary_slot_index), 0);
  const auto index = counter;
  field<std::uint8_t *>(static_cast<std::uint8_t *>(handle), 0) =
      dispatch_handle_slot(index);
  const auto next = counter + 1u;
  counter = next;
  return next;
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uintptr_t __cdecl registrar_0057c4c0(void *handle) {
  constexpr auto already_registered = already_registered_0057c3a0;
  constexpr auto find_record = find_record_0057c370;
  constexpr auto is_callback_dispatch_handle =
      is_callback_dispatch_handle_005b2490;
  constexpr auto callback_slot_from_handle = callback_slot_from_handle_005bc890;
  constexpr auto next_callback_slot = next_callback_slot_005bc880;
#else
__declspec(noinline) std::uintptr_t __cdecl registrar_0057c9b0(void *handle) {
  constexpr auto already_registered = already_registered_0057c890;
  constexpr auto find_record = find_record_0057c860;
  constexpr auto is_callback_dispatch_handle =
      is_callback_dispatch_handle_005b2980;
  constexpr auto callback_slot_from_handle = callback_slot_from_handle_005bcd80;
  constexpr auto next_callback_slot = next_callback_slot_005bcd70;
#endif
  if (const auto registered = already_registered(handle))
    return registered;

  auto *const handle_bytes = static_cast<std::uint8_t *>(handle);
  if (auto *const record = find_record(handle)) {
    field<std::uint8_t *>(handle_bytes, 0) = record;
    return reinterpret_cast<std::uintptr_t>(record);
  }

  if (is_callback_dispatch_handle(handle))
    callback_slot_from_handle(handle);
  else
    field<std::uint8_t *>(handle_bytes, 0) =
        dispatch_handle_slot(next_callback_slot());

  auto *const cursor = callback_dispatch_cursors.cursor;
  field<std::uint8_t *>(cursor, 0) = handle_bytes;
  const auto next =
      reinterpret_cast<std::uintptr_t>(callback_dispatch_cursors.cursor) + 4u;
  callback_dispatch_cursors.cursor = reinterpret_cast<std::uint8_t *>(next);
  return next;
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint8_t *__cdecl
write_record_0057c4a0(void *handle, std::uint32_t) {
  registrar_0057c4c0(handle);
#else
__declspec(noinline) std::uint8_t *__cdecl
write_record_0057c990(void *handle, std::uint32_t) {
  registrar_0057c9b0(handle);
#endif
  auto *const target =
      field<std::uint8_t *>(static_cast<std::uint8_t *>(handle), 0);
  // Read the original value slot after registration and the handle reload.
  const auto *const frame =
      static_cast<const std::uint8_t *>(__builtin_frame_address(0));
  const auto value = field<std::uint32_t>(frame, 0xc);
  field<std::uint32_t>(target, 0) = value;
  return target;
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint8_t *__cdecl
reserve_callback_record_0057c540(void *handle) {
  callback_slot_from_handle_005bc890(handle);
#else
__declspec(noinline) std::uint8_t *__cdecl
reserve_callback_record_0057ca30(void *handle) {
  callback_slot_from_handle_005bcd80(handle);
#endif
  auto *const cursor = callback_dispatch_cursors.cursor;
  field<std::uint8_t *>(cursor, 0) = static_cast<std::uint8_t *>(handle);
  auto *const next = reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(callback_dispatch_cursors.cursor) + 4u);
  callback_dispatch_cursors.cursor = next;
  return next;
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint8_t *__cdecl
write_reserved_callback_record_0057c520(void *handle, std::uint32_t) {
  reserve_callback_record_0057c540(handle);
#else
__declspec(noinline) std::uint8_t *__cdecl
write_reserved_callback_record_0057ca10(void *handle, std::uint32_t) {
  reserve_callback_record_0057ca30(handle);
#endif
  auto *const target =
      field<std::uint8_t *>(static_cast<std::uint8_t *>(handle), 0);
  // Read the original value slot after reserving and reloading the handle.
  const auto *const frame =
      static_cast<const std::uint8_t *>(__builtin_frame_address(0));
  const auto value = field<std::uint32_t>(frame, 0xc);
  field<std::uint32_t>(target, 0) = value;
  return target;
}

// The destination pointer loads between the two source loads.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) volatile std::uint32_t *__cdecl
copy_callback_value_0057cec0(volatile std::uint32_t *volatile *destination,
                             const volatile std::uint32_t *volatile *source) {
#else
__declspec(noinline) volatile std::uint32_t *__cdecl
copy_callback_value_0057d3b0(volatile std::uint32_t *volatile *destination,
                             const volatile std::uint32_t *volatile *source) {
#endif
  const auto *const input = *source;
  auto *const output = *destination;
  *output = *input;
  return output;
}

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl accept_background_start_0055ac50(const std::uint8_t *packet) {
#else
void __cdecl accept_background_start_0055b140(const std::uint8_t *packet) {
#endif
  accept_background_start(packet);
}

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl sync_background_replay_0055b970(const std::uint8_t *packet) {
#else
void __cdecl sync_background_replay_0055be60(const std::uint8_t *packet) {
#endif
  synchronize_background_replay(const_cast<std::uint8_t *>(packet));
}

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl apply_background_setup_scale_00562aa0() {
#else
void __cdecl apply_background_setup_scale_00562f90() {
#endif
  publish_background_setup_scale();
}

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl set_background_model_scale_005479a0(std::uint32_t mode) {
#else
void __cdecl set_background_model_scale_00547e90(std::uint32_t mode) {
#endif
  update_background_model_scale(mode);
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0055A660 / 00625D90 / 00625E00.
void __cdecl receive_lookup_reply_0055a660(std::uint32_t size,
                                           const void *payload) {
#else
// Main 0055AB50 / 00626280 / 006262F0.
void __cdecl receive_lookup_reply_0055ab50(std::uint32_t size,
                                           const void *payload) {
#endif
  if (!valid_context() || phase() != 2 || subphase() != 1)
    return;
  auto *const request = cell(lookup_pending);
  const auto sequence = field<std::int32_t>(request, 0);
  const auto completed = field<std::int32_t>(request, 4);
  if (sequence <= completed) {
    const auto *worker = field<std::uint8_t *>(cell(lookup_worker), 0);
    if (!field<std::uint32_t>(worker, 0x217c))
      return;
  }
  copy_transfer_bytes(request + 12, static_cast<const std::uint8_t *>(payload),
                      size);
  field<std::uint32_t>(request, 8) = size;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0055A6A0..0055A73E.
void __cdecl receive_session_pairs_0055a6a0(std::uint32_t size,
                                            const void *payload) {
  auto *const table = cell(0x00c05dae);
#else
// Main 0055AB90..0055AC2E.
void __cdecl receive_session_pairs_0055ab90(std::uint32_t size,
                                            const void *payload) {
  auto *const table = cell(0x00c06d3e);
#endif
  const auto *const pairs = static_cast<const std::uint8_t *>(payload);
  const auto count = size >> 1;
  field<std::uint32_t>(table, 0) = field<std::uint32_t>(table, 0) + 1u;
  auto *row = table + 4;
  for (std::uint32_t index = 0; index != 48; ++index, row += 9) {
    if (index >= count || !(field<std::uint8_t>(pairs, index * 2u) & 1u)) {
      field<std::uint8_t>(row, 0) = 0;
      field<std::uint32_t>(row, 1) = 0;
      field<std::uint32_t>(row, 5) = 0;
      continue;
    }
    field<std::uint8_t>(row, 0) = 1;
    const auto ticks = field<std::uint8_t>(pairs, index * 2u + 1u) & 0x7fu;
    field<float>(row, 1) = static_cast<float>(
        (static_cast<long double>(ticks) / remote_task_rate()) * 0.5L);
    const auto ratio = field<std::uint8_t>(pairs, index * 2u) >> 1;
    field<float>(row, 5) =
        static_cast<float>(static_cast<long double>(ratio) * 0.01f);
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
void __fastcall receive_session_summary_0053bd80(void *owner, void *,
                                                 const void *payload) {
#else
void __fastcall receive_session_summary_0053c270(void *owner, void *,
                                                 const void *payload) {
#endif
  const auto *const packet = static_cast<const std::uint8_t *>(payload);
  if (!matches_summary_selection(packet, 0))
    return;
  auto remaining = static_cast<std::int32_t>(field<std::uint8_t>(packet, 1));
  const auto *input = packet + 2;
  alignas(8) SummaryRow rows[48];
  while (remaining > 0) {
    const auto count = remaining < 48 ? remaining : 48;
    remaining -= count;
    for (std::int32_t i = 0; i < count; ++i, input += 8) {
      auto &row = rows[i];
      field<std::uint32_t>(row, 0) = field<std::uint8_t>(input, 6) & 0x7fu;
      field<std::uint32_t>(row, 4) = field<std::uint16_t>(input, 4);
      core::binding_store_double(
          row + 8, static_cast<long double>(field<std::uint32_t>(input, 0)) *
                       summary_seconds_per_tick);
      field<std::uint8_t>(row, 0x10) = field<std::uint8_t>(input, 6) >> 7;
      field<std::uint8_t>(row, 0x11) = field<std::uint8_t>(input, 7) & 1u;
      field<std::uint8_t>(row, 0x12) =
          (field<std::uint16_t>(input, 6) >> 9) & 1u;
      field<std::uint8_t>(row, 0x13) =
          (field<std::uint16_t>(input, 6) >> 10) & 1u;
    }
    auto *const grid = field<network::RecordedGridView *>(
        static_cast<std::uint8_t *>(owner), 0x24);
    apply_summary_grid_batch(grid, rows, count);
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
void __fastcall receive_session_update_0053beb0(void *owner, void *,
                                                const void *payload) {
#else
void __fastcall receive_session_update_0053c3a0(void *owner, void *,
                                                const void *payload) {
#endif
  const auto *const packet = static_cast<const std::uint8_t *>(payload);
  if (!matches_summary_selection(packet, 1))
    return;
  const auto count = field<std::uint16_t>(packet, 2);
  const auto lane = field<std::uint8_t>(packet, 0);
  auto *const grid = field<network::RecordedGridView *>(
      static_cast<std::uint8_t *>(owner), 0x24);
  replace_summary_grid_prefix(grid, lane, count, packet + 4);
}

#if defined(NR2003_SERVER_FOREGROUND)
void __fastcall receive_session_records_0053adc0(void *owner, void *,
                                                 const void *payload) {
#else
void __fastcall receive_session_records_0053b2b0(void *owner, void *,
                                                 const void *payload) {
#endif
  auto *const object = static_cast<std::uint8_t *>(owner);
  const auto *const packet = static_cast<const std::uint8_t *>(payload);
  const auto table = field<std::uint8_t *>(object, 0);
  const auto session = field<std::int32_t>(packet, 0x1ea);
  const auto row = field<std::int32_t>(packet, 0x1ee);
  if (session >= field<TransferRecordQuery>(table, 0x34)(object) &&
      (session != read_transfer_record_slot<0x34>(object) ||
       row != read_transfer_record_slot<0x38>(object)) &&
      session != 8)
    return;

  const auto index = static_cast<std::uint32_t>(session);
  const auto destination =
      reinterpret_cast<std::uintptr_t>(object) + 0x2cu + index * 0x208u;
  copy_transfer_bytes(reinterpret_cast<std::uint8_t *>(destination), packet,
                      0x208);
  field<std::uint8_t>(object, index + 0x1274u) = 1;
  field<std::uint8_t>(object, index + 0xac99au) = 0;
}

#if defined(NR2003_SERVER_FOREGROUND)
void __fastcall receive_session_record_update_0053ae30(void *owner, void *,
                                                       const void *payload) {
#else
void __fastcall receive_session_record_update_0053b320(void *owner, void *,
                                                       const void *payload) {
#endif
  auto *const object = static_cast<std::uint8_t *>(owner);
  const auto *const packet = static_cast<const std::uint8_t *>(payload);
  const auto session = read_transfer_record_slot<0x34>(object);
  if (field<std::int8_t>(packet, 0) != session)
    return;
  const auto row = read_transfer_record_slot<0x38>(object);
  if (field<std::int8_t>(packet, 1) != row)
    return;
  auto *const slots = cell(packed_session_slots);
  unpack_session_record_slots(slots, packet);
  field<std::uint8_t>(slots, 0x3f0) = 1;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Preserve the native x87 conversion, including its NaN and exception behavior.
// Server 0053E360..0053E38E.
void __fastcall receive_race_value_0053e360(void *owner, void *,
                                            const void *payload) {
#else
// Main 0053E850..0053E87E.
void __fastcall receive_race_value_0053e850(void *owner, void *,
                                            const void *payload) {
#endif
  if (phase() < 4 || phase() > 5)
    return;
  __asm {
        mov edx, owner
        mov eax, payload
        fld qword ptr [eax + 2]
        movsx eax, word ptr [eax]
        lea eax, [eax + 2 * eax]
        fstp qword ptr [edx + 4 * eax + 09Fh]
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0053E390..0053E3BD.
void __fastcall receive_race_flag_0053e390(void *owner, void *,
                                           const void *payload) {
#else
// Main 0053E880..0053E8AD.
void __fastcall receive_race_flag_0053e880(void *owner, void *,
                                           const void *payload) {
#endif
  if (phase() < 4 || phase() > 5)
    return;
  auto *const object = static_cast<std::uint8_t *>(owner);
  const auto *const packet = static_cast<const std::uint8_t *>(payload);
  const auto index = field<std::uint8_t>(packet, 0) & 0x7fu;
  field<std::uint8_t>(object, 0x137 + index) = field<std::uint8_t>(packet, 1);
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0053E3C0..0053E442.
void __fastcall receive_model_flags_0053e3c0(void *owner, void *,
                                             const void *payload) {
#else
// Main 0053E8B0..0053E932.
void __fastcall receive_model_flags_0053e8b0(void *owner, void *,
                                             const void *payload) {
#endif
  if (phase() < 4 || phase() > 5)
    return;
  auto *const object = static_cast<std::uint8_t *>(owner);
  const auto *const packet = static_cast<const std::uint8_t *>(payload);
  const auto index = field<std::uint8_t>(packet, 4);
  field<std::uint32_t>(object, 0x24 + 4u * index) =
      field<std::uint32_t>(packet, 0);
  if (!(field<std::uint8_t>(packet, 0) & 0xfu))
    return;

  const auto list_offset =
      (field<std::uint8_t>(packet, 2) & 1u) ? 0x1a8u : 0xa4u;
  const auto count_offset = list_offset + 0x100u;
  const auto count = field<std::int32_t>(object, count_offset);
  if (count >= 64)
    return;

  const auto append_index = field<std::uint8_t>(packet, 4);
  const auto entry = reinterpret_cast<std::uintptr_t>(object) + list_offset +
                     4u * static_cast<std::uint32_t>(count);
  field<std::uint32_t>(reinterpret_cast<std::uint8_t *>(entry), 0) =
      append_index;
  field<std::uint32_t>(object, count_offset) =
      field<std::uint32_t>(object, count_offset) + 1u;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0053C9C0..0053C9E5.
void __fastcall receive_race_word_0053c9c0(void *owner, void *,
                                           const void *payload) {
#else
// Main 0053CEB0..0053CED5.
void __fastcall receive_race_word_0053ceb0(void *owner, void *,
                                           const void *payload) {
#endif
  if (phase() < 4 || phase() > 5)
    return;
  auto *const object = static_cast<std::uint8_t *>(owner);
  const auto *const packet = static_cast<const std::uint8_t *>(payload);
  field<std::uint16_t>(object, 0x36) = field<std::uint16_t>(packet, 0);
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0053E450..0053E476.
void __fastcall receive_model_state_0053e450(void *owner, void *,
                                             const void *payload) {
#else
// Main 0053E940..0053E966.
void __fastcall receive_model_state_0053e940(void *owner, void *,
                                             const void *payload) {
#endif
  if (phase() < 4 || phase() > 5)
    return;
  auto *const object = static_cast<std::uint8_t *>(owner);
  const auto *const packet = static_cast<const std::uint8_t *>(payload);
  field<std::uint8_t>(object, 0x2ac) = field<std::uint8_t>(packet, 0);
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint8_t *__cdecl
clear_selected_finish_packet_00550f90() {
  const bool background = in_background_005f8380();
  const auto index = selected_model_index_0055a610();
  // 004F5480 computes an unchecked, wrapping address in the rule model bank.
  auto *const row =
      background
          ? static_cast<std::uint8_t *>(model_render_record_00562a80(index))
          : reinterpret_cast<std::uint8_t *>(
                reinterpret_cast<std::uintptr_t>(cell(0x00acbaa0)) +
                index * 0x2214u);
#else
__declspec(noinline) std::uint8_t *__cdecl
clear_selected_finish_packet_00551480() {
  const bool background = in_background_005f8870();
  const auto index = selected_server_model_0055ab00();
  auto *const row =
      background
          ? server_model_interface_00562f70(static_cast<std::uint32_t>(index))
          : nr::physics::get_model_record_004f5970(index);
#endif
  // Native EAX retains the address of the tested DWORD on the zero path.
  if (field<std::uint32_t>(row, 4) == 0)
    return row + 4;

#if defined(NR2003_SERVER_FOREGROUND)
  const auto selected = selected_model_index_0055a610();
  auto *const base = cell(background ? 0x00c078e4 : 0x00b31f5c);
#else
  const auto selected =
      static_cast<std::uint32_t>(selected_server_model_0055ab00());
  auto *const base = cell(background ? 0x00c08874 : 0x00b32eec);
#endif
  auto *const packet = reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(base) + selected * 0x32cu);
  field<std::uint32_t>(packet, 0x168) = 0;
  field<std::uint32_t>(packet, 0x164) = 0;
  field<std::uint32_t>(packet, 0x160) = 0;
  field<std::uint32_t>(packet, 0x16c) = 0;
  field<std::uint32_t>(packet, 0x170) = 0;
  field<std::uint32_t>(packet, 0x174) = 0;
  return packet;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005B5CA0, native byte selectors 0x40–0xD3.
__declspec(noinline) void __cdecl
dispatch_client_transfer_005b5ca0(std::uint8_t *, std::uint8_t, std::uint32_t,
                                  void *) {
#else
// Main 005B6190, native byte selectors 0x40–0xD3.
__declspec(noinline) void __cdecl
dispatch_client_transfer_005b6190(std::uint8_t *, std::uint8_t, std::uint32_t,
                                  void *) {
#endif
  const auto *const homes =
      static_cast<const volatile std::uint32_t *>(_AddressOfReturnAddress()) +
      1;
  const auto payload = [homes] {
    return reinterpret_cast<std::uint8_t *>(homes[3]);
  };
  const auto kind = static_cast<std::uint8_t>(homes[1]);
  switch (kind) {
  case 0x40: {
    std::uint32_t number[]{0, UINT32_MAX};
    std::uint32_t flags;
    char decoded[0x100], formatted[0x120];
    if (decode_transfer_chat(number, &flags, decoded, sizeof decoded,
                             reinterpret_cast<const char *>(payload()))) {
      const auto type = flags;
      format_received_transfer_chat(formatted, sizeof formatted, decoded,
                                    reinterpret_cast<std::uint8_t *>(number),
                                    type);
      formatted_queue()->write(type, formatted);
    }
    return;
  }
  case 0x41: {
    auto *const bytes = payload();
    const auto type = field<std::uint32_t>(bytes, 0);
    status_queue()->write(type, reinterpret_cast<const char *>(bytes + 4));
    return;
  }
  case 0x42: {
    const auto current_phase = phase();
    if (current_phase != 3 && current_phase != 4)
      return;
    const auto key = static_cast<std::uint32_t>(track_key());
    auto *const bytes = payload();
    if (field<std::uint32_t>(bytes, 0x40) == key)
      return;
    if (current_phase == 4) {
      end_race();
      leave_session();
    }
    set_transfer_configuration(bytes);
    return;
  }
  case 0x43: {
    auto *const bytes = payload();
    auto *const row = transfer_driver(field<std::uint32_t>(bytes, 0));
    if (row && !field<std::uint8_t>(row, 0xac) && driver_notices_enabled) {
      char full_name[0x100], name[0x20];
      format_transfer_driver_name(full_name, row);
      core::copy_n_006c4b00(name, full_name, 0x1f);
      const auto reason = field<std::uint32_t>(bytes, 4);
      name[0x1f] = '\0';
      publish_driver_notice(name, reason ? reason : 0x81b);
    }
    remove_transfer_driver(field<std::uint32_t>(bytes, 0));
    return;
  }
  case 0x44: {
    auto *const controller = recorder();
    call_transfer_slot<0x2c>(controller, homes[2]);
    field<std::uint8_t>(cell(transfer_latches), 3) = 0;
    field<std::uint8_t>(cell(transfer_latches), 2) = 1;
    return;
  }
  case 0x45: {
    const auto *const bytes = payload();
    receive_lookup_reply(homes[2], bytes);
    return;
  }
  case 0x80: {
    auto *const row = payload();
    select_transfer_driver(field<std::uint32_t>(row, 0xa8));
    refresh_transfer_driver(row);
    write_driver_option_bits(row);
    status_queue()->write(1ul, 0x7ddul);
    field<std::uint8_t>(cell(transfer_latches), 2) = 0;
    field<std::uint8_t>(cell(transfer_latches), 3) = 0;
    field<std::uint8_t>(cell(transfer_latches), 0) = 0;
    field<std::uint8_t>(cell(transfer_latches), 1) = 0;
    reset_controller_input(recorder(), nullptr);
    reset_controller_modes(recorder(), nullptr);
    set_transfer_phase(3);
    return;
  }
  case 0x81: {
    const auto *const bytes = payload();
    status_queue()->write(2, reinterpret_cast<const char *>(bytes));
    set_transfer_phase(6);
    return;
  }
  case 0x82: {
    const auto count = homes[2] / 0xafu;
    if (count)
      receive_transfer_driver_rows(payload(), count);
    return;
  }
  case 0x83: {
    const auto *const bytes = payload();
    receive_session_summary(transfer_summary(), nullptr, bytes);
    return;
  }
  case 0x84: {
    const auto size = homes[2];
    auto *const bytes = payload();
    auto *const weekend = cell(weekend_packet);
    copy_transfer_bytes(weekend, bytes, size);
    insert_transfer_bank(recorder(), nullptr, 1, weekend, size, 0);
    if (context_mode(reinterpret_cast<std::uint8_t *>(homes[0])) == 1) {
      static_cast<void>(recorder());
      insert_transfer_bank(recorder(), nullptr, 1, cell(fallback_weekend), 0xda,
                           0);
    }
    field<std::uint8_t>(cell(transfer_latches), 1) = 0;
    field<std::uint8_t>(cell(transfer_latches), 0) = 1;
    return;
  }
  case 0x85:
    field<std::uint8_t>(recorder(), 0x451) =
        1; // Main 00540360 / Server 0053FE70.
    return;
  case 0x86: {
    const auto *const bytes = payload();
    receive_session_update(transfer_summary(), nullptr, bytes);
    return;
  }
  case 0x87: {
    const auto *const bytes = payload();
    receive_session_pairs(homes[2], bytes);
    return;
  }
  case 0x88:
    field<std::uint8_t>(recorder(), 0x48b) =
        1; // Main 00540500 / Server 00540010.
    return;
  case 0x89: {
    const auto count = homes[2] >> 1;
    const auto *const bytes = payload();
    receive_controller_slots(recorder(), nullptr, count, bytes);
    return;
  }
  case 0xc0: {
    const auto *const bytes = payload();
    receive_session_records(transfer_records(), nullptr, bytes);
    update_session_standings();
    return;
  }
  case 0xc1: {
    const auto *const bytes = payload();
    receive_session_record_update(transfer_records(), nullptr, bytes);
    return;
  }
  case 0xc2: {
    const auto *const bytes = payload();
    receive_race_value(transfer_race(), nullptr, bytes);
    return;
  }
  case 0xc3: {
    const auto *const bytes = payload();
    receive_model_flags(transfer_model(), nullptr, bytes);
    return;
  }
  case 0xc4: {
    const auto *const bytes = payload();
    receive_race_word(transfer_race(), nullptr, bytes);
    return;
  }
  case 0xc5: {
    const auto *const bytes = payload();
    receive_race_flag(transfer_race(), nullptr, bytes);
    return;
  }
  case 0xc6: {
    const auto *const bytes = payload();
    receive_model_state(transfer_model(), nullptr, bytes);
    return;
  }
  case 0xc7: {
    auto *const bytes = payload();
    const auto index = field<std::uint8_t>(bytes, 0);
    receive_race_word(transfer_named_record(index), nullptr, bytes + 1);
    return;
  }
  case 0xc8:
    if (!field<std::uint8_t>(cell(recording_stop_gate), 0))
      deactivate_recording_session();
    return;
  case 0xc9: {
    const auto *const words =
        reinterpret_cast<const std::uint32_t *>(payload());
    accept_controller_position(recorder(), nullptr, words);
    return;
  }
  case 0xca: {
    auto *const records = transfer_records();
    call_transfer_slot<0x5c>(records, payload());
    return;
  }
  case 0xcb: {
    auto *const records = transfer_records();
    call_transfer_slot<0x60>(records, payload());
    return;
  }
  case 0xd1: {
    const auto *const bytes = payload();
    receive_controller_model(recorder(), nullptr, bytes);
    return;
  }
  case 0xd3:
    finish_client_recording();
    return;
  default:
    return;
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 0055A7F0.
void __cdecl update_background_phase_two_0055a7f0() { update_connecting(); }

// Server 0055AA90 / 0055C030.
void __cdecl update_background_phase_three_0055aa90() {
  wait_for_background_start();
}
void __cdecl update_background_phase_four_0055af60() {
  update_background_live();
}
void __cdecl update_background_phase_five_0055c030() {
  update_background_replay();
}
void __cdecl resume_background_race_0055c260(const std::uint8_t *packet) {
  resume_after_replay(packet);
}

// Server 00574810. The foreground pass is requested even when the selected row
// needs no reset.
void __cdecl refresh_local_replay_view_00574810() {
  if (field<std::uint8_t>(replay_view_row(selected_replay_view_row()), 3) &&
      field<std::uint8_t>(replay_view_row(selected_replay_view_row()), 0)) {
    reset_local_replay_setup_0055a570();
    reset_local_replay_parameters_00559380();
  }
  request_foreground_action_005f74b0(foreground_replay_view_ready_00574770,
                                     nullptr, nullptr);
}

// Server 0055CEA0. A phase update follows even if the status queue is empty.
void __cdecl publish_game_background_0055cea0() {
  publish_context_status();
  switch (game_background_phase_0055a0b0()) {
  case 1:
    clear_session_summary();
    advance_recording_tick_00503590();
    break;
  case 2:
    update_background_phase_two_0055a7f0();
    break;
  case 3:
    update_background_phase_three_0055aa90();
    break;
  case 4:
    update_background_phase_four_0055af60();
    break;
  case 5:
    update_background_phase_five_0055c030();
    break;
  case 6:
    finish_background_disconnect_0055a9f0();
    break;
  }
}
#else
// Main 0055AEE0. A final transfer may change the context before closure.
void __cdecl finish_background_disconnect_0055aee0() {
  const auto state = network::context_state_005c2d40(context());
  if (state != 0) {
    if (state > 0 && state <= 4) {
      update_client_transfer_005b5cb0(context());
      network::close_primary_context_005c2910(context());
    }
    return;
  }
  if (static_cast<volatile std::uint8_t &>(active_background_session_00c081a2))
    leave_background_session_0055a910();
  if (network::context_mode_005c2d20(context()) != 1)
    release_background_models_004346f0();
  set_game_background_index_0055ab30(-1);
  set_game_background_phase_0055a4f0(0);
  network::release_client_transport_005c3550(
      network::context_socket_005c2e30(context()));
  network::release_primary_context_005c28c0(context());
  game_background_context_00c08194 = nullptr;
}

// Main 0055ACE0.
void __cdecl update_background_phase_two_0055ace0() { update_connecting(); }

// Main 0055AF80 / 0055C520.
void __cdecl update_background_phase_three_0055af80() {
  wait_for_background_start();
}
void __cdecl update_background_phase_four_0055b450() {
  update_background_live();
}
void __cdecl update_background_phase_five_0055c520() {
  update_background_replay();
}
void __cdecl resume_background_race_0055c750(const std::uint8_t *packet) {
  resume_after_replay(packet);
}

// Main 00574D00. The second flag is read from the newly selected row.
void __cdecl refresh_local_replay_view_00574d00() {
  if (field<std::uint8_t>(replay_view_row(selected_replay_view_row()), 3) &&
      field<std::uint8_t>(replay_view_row(selected_replay_view_row()), 0)) {
    reset_local_replay_setup_0055aa60();
    reset_local_replay_parameters_00559870();
  }
  request_foreground_action_005f79a0(foreground_replay_view_ready_00574c60,
                                     nullptr, nullptr);
}

// Main 0055D390. Phase zero and values outside 1..6 have no handler.
void __cdecl publish_game_background_0055d390() {
  publish_context_status();
  switch (game_background_phase_0055a5a0()) {
  case 1:
    clear_session_summary();
    advance_recording_tick_00503a80();
    break;
  case 2:
    update_background_phase_two_0055ace0();
    break;
  case 3:
    update_background_phase_three_0055af80();
    break;
  case 4:
    update_background_phase_four_0055b450();
    break;
  case 5:
    update_background_phase_five_0055c520();
    break;
  case 6:
    finish_background_disconnect_0055aee0();
    break;
  }
}
#endif

#if defined(NR2003_SERVER_FOREGROUND)
void *__cdecl lookup_crew_texture_00574350(std::uint32_t index) {
#else
void *__cdecl lookup_crew_texture_00574840(std::uint32_t index) {
#endif
  return lookup_crew_texture(index);
}
}
