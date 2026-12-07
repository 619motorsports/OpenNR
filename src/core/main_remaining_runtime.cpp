#include "../platform/ptr32.h"
#include "background_configuration_file.h"
#include "background_state_acquire.h"
#include "embedded_car_interface.h"
#include "game_background.h"
#include "game_background_assist_callbacks.h"
#include "game_current_view_rate.h"
#include "game_main.h"
#include "game_server.h"
#include "game_server_session_step.h"
#include "game_server_session_transition.h"
#include "game_server_track_initialize.h"
#include "graphics/main_model_render_particles.h"
#include "graphics/main_model_render_quad_queue.h"
#include "graphics/main_model_render_selection.h"
#include "graphics/particle_system_runtime.h"
#include "menus/application_profile.h"
#include "menus/audio_backend_dispatch.h"
#include "menus/audio_impact_sounds.h"
#include "menus/audio_startup.h"
#include "menus/audio_tick.h"
#include "menus/session_ready.h"
#include "menus/window_dialog_virtual.h"
#include "model_frame_lookups.h"
#include "network/context_protocol.h"
#include "network/record_controller.h"
#include "network/record_controller_phase.h"
#include "network/recording_ambient.h"
#include "network/recording_events.h"
#include "network/recording_lifecycle.h"
#include "network/recording_metadata.h"
#include "network/recording_playback.h"
#include "network/recording_replay_effects.h"
#include "network/server_activation.h"
#include "network/session_activation.h"
#include "network/session_chat.h"
#include "network/session_control_submit.h"
#include "network/session_transition.h"
#include "network/socket_service.h"
#include "physics/model_lap_discovery_value.h"
#include "physics/model_wear.h"
#include "physics/multibody_solver.h"
#include "physics/pit_lane_query.h"
#include "physics/session_collision_contacts.h"
#include "physics/session_collision_helpers.h"
#include "physics/session_collision_primitive_delete.h"
#include "physics/track_fields.h"
#include "physics/track_frame.h"
#include "physics/track_model_resources.h"
#include "physics/vehicle_damage_runtime.h"
#include "platform_input.h"
#include "recorded_model_activation.h"
#include "runtime/rts.h"
#include "session_model_geometry.h"
#include "task_scheduler.h"
#include "vehicle_state_startup.h"

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <intrin.h>

struct piffChunk;
__declspec(dllimport) success __cdecl fileOpenRead(PapyFile **, const char *);
__declspec(dllimport) success __cdecl fileCreate(PapyFile **, const char *);
__declspec(dllimport) success __cdecl fileDelete(const char *);
__declspec(dllimport) success __cdecl fileMkDir(const char *);
__declspec(dllimport) success __cdecl piffStartChunk(PapyFile *, piffChunk *, unsigned long, unsigned long);
__declspec(dllimport) success __cdecl piffEndChunk(PapyFile *, piffChunk *);
__declspec(dllimport) success __cdecl piffWriteChunk(PapyFile *, unsigned long, unsigned long, long, void *);
__declspec(dllimport) success __cdecl piffWriteChunkHeader(PapyFile *, unsigned long, unsigned long, long);

namespace nr::physics {
extern unsigned char model_aux_records_00b32e20[48][0x32C];
std::uint8_t *__cdecl get_model_record_004f5970(std::int32_t);
std::int32_t __cdecl check_default_model_00502460();
std::int32_t __cdecl default_model_ready_00500800();
void __cdecl reset_track_path_status_0050d1d0();
std::uint32_t __cdecl load_current_track_00572b90(const std::uint8_t *);
std::uint32_t __cdecl load_track_configuration_00538560(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl calculate_track_coordinates_005150fa(
    float *, float *, float *, float *, float *, float *, float *, float *,
    float *, float *, float *, float, float, std::uint32_t);
std::uint32_t __fastcall initialize_model_aux_0059fa90(void *);
} // namespace nr::physics

namespace nr2003::menus {
std::int32_t __cdecl mem_allocate_005cfce4(void **, std::uint32_t);
void __cdecl mem_free_005cfccc(void *);
std::uint32_t __cdecl lap_crt_wide_length_006c5c1a(std::uint32_t);
void *__cdecl create_sound_sample_resource_004ed320(const char *, float, std::int32_t);
std::uint32_t __cdecl load_named_stp_005d3a80(const char *, void **);
bool __cdecl bind_bitmap_005d3930(void *, void **);
void __cdecl prune_registered_audio_voices_004eec20();
extern std::uint32_t profile_input_keys_00f5cd90[];
} // namespace nr2003::menus

namespace nr2003::core {
struct BackgroundFirstObject;
BackgroundFirstObject *__cdecl background_first_object_00538b00();
std::uint8_t *__cdecl server_model_interface_00562f70(std::uint32_t);
void __cdecl reset_input_profile_bindings_0057a500();
void __cdecl clear_invalid_input_axis_bindings_0057a740();
void __cdecl begin_input_binding_capture_0057a870(std::int32_t, std::int32_t);
void __cdecl clear_input_profile_filters_0057ab90(std::uint32_t);
void __cdecl rebuild_input_key_filter_0057c790();
void __cdecl suspend_recording_force_feedback_00550070(std::uint8_t);
void __cdecl set_control_pair_override_005500b0(std::uint8_t);
void __cdecl reset_session_model_state_00550530();
void __cdecl prepare_phase_four_setup_00550c40();
void __cdecl reset_recorded_banks_005512d0();
void __cdecl initialize_session_packets_00551800();
void __cdecl start_session_auxiliary_00524930();
void __cdecl stage_provider_005b5900();
void __cdecl set_game_background_phase_0055a4f0(std::int32_t);
std::int32_t __cdecl set_game_background_request_0055a5b0(std::int32_t);
std::int32_t __cdecl set_game_background_index_0055ab30(std::int32_t);
void __cdecl suspend_foreground_requests_005f8a40();
void __cdecl resume_foreground_requests_005f8ac0();
void __cdecl forward_track_position_005f5a30(void *, const void *);
void *__cdecl write_track_quaternion_005f5a60(void *, const void *);
std::uint32_t __cdecl set_track_velocity_005f5ac0(std::uint32_t, const void *, const void *);
void __cdecl background_sleep_005f7f90();
bool __cdecl in_background_005f8870();
void __cdecl request_foreground_action_005f79a0(void(__cdecl *)(void *, void *), void *, void *);
void __cdecl phase_four_provider_00572a10(void *, void *);
void __cdecl release_foreground_track_session_00573bc0(void *, void *);
std::uint32_t __cdecl read_weekend_configuration_0056e700(void *, void *);
char *__cdecl series_directory_0056c0c0(std::int32_t);
std::int32_t __cdecl compare_strings_006c6530(const char *, const char *);
wchar_t *__cdecl crt_wide_copy_006c5ac2(wchar_t *, const wchar_t *);
float *__cdecl build_track_normal_basis_005f5e50(float *, float *, float *);
void __cdecl build_replay_basis_005f6f20(float *, float, float, float);
void __cdecl compose_replay_basis_005f6b50(float *, const float *, const float *);
std::uint32_t __cdecl extract_track_frame_angles_005f74c0(void *, void *, void *, const void *);
std::uint32_t __cdecl build_track_quaternion_005f7200(void *, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl query_save_game_info_0059c870(void *);
std::uint8_t *__fastcall finish_session_setup_calibration_00558770(std::uint8_t *);
void __cdecl build_background_file_names_0059c990(char *, char *, std::int32_t, std::int32_t, const char *);
void __cdecl build_background_replay_names_0059ca90(char *, char *, std::int32_t, std::int32_t, const char *);
} // namespace nr2003::core

namespace nr2003::network {
struct ClientRaceFlags;
ClientRaceFlags *__cdecl client_race_interface_00538b30();
std::int32_t __cdecl controller_stage_thunk_005672e0();
SessionTransition *__cdecl default_session_transition_0055a610();
std::uint8_t *__cdecl initialize_selected_double_00550c60();
std::uint8_t *__cdecl selected_double_controller_0051a000();
void __cdecl queue_record_controller_event_005acdd0(const void *);
void __cdecl seek_replay_incident_forward_00504f40();
void __cdecl seek_replay_incident_backward_00504f60();
std::int32_t __cdecl selected_session_kind_00567280();
std::uint32_t __cdecl selected_session_mode_index_0055a6a0();
void __cdecl update_recorded_model_render_005637e0(void *, std::uint32_t);
void __cdecl set_recording_position_00501f70(std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl notify_recording_observer_00504f30();
std::uint32_t __cdecl initialize_recording_005004d0(std::uint32_t, std::uint32_t);
void __cdecl shutdown_recording_00500730();
std::uint8_t __cdecl recording_active_00501480();
void __cdecl begin_controller_event_00501870(std::uint16_t);
void *__cdecl reserve_controller_event_00501a20(std::uint32_t);
void __cdecl commit_controller_event_00501a40();
void __cdecl stop_recording_00501b30();
std::uint32_t __cdecl next_controller_record_00501ea0(std::uint32_t);
std::uint32_t __cdecl previous_record_00501ee0(std::uint32_t);
std::uint32_t __cdecl last_controller_record_00501f20();
void __cdecl seek_recording_backward_00502690(std::uint32_t, std::uint32_t, float);
bool __cdecl advance_controller_playback_00503480(std::int32_t);
std::uint32_t __cdecl scan_replay_records_00504d60(
    volatile std::uint32_t &, volatile std::uint32_t &, std::uint32_t &, std::uint32_t, std::uint32_t,
    std::int32_t, bool(__cdecl *)(std::uint32_t, std::uint32_t, std::int32_t, void *),
    void *, std::int32_t);
void __cdecl prepare_recording_reset_00505700();
void __cdecl clear_recorded_seek_effects_00507890();
std::uint32_t __cdecl insert_recorded_effect_00507900(std::uint32_t, void *, std::uint32_t);
void __cdecl remove_recording_range_00507ae0(std::uint32_t, std::uint32_t);
std::uint8_t __cdecl find_recorded_effect_kind_00507b90(std::uint32_t *, std::uint32_t);
void __cdecl update_replay_effects_00507c90(std::uint32_t, std::uint8_t);
void __cdecl remove_recording_events_005084f0(std::uint32_t, std::uint32_t);
std::uint8_t __cdecl find_recorded_resource_00508600(std::uint32_t *, std::uint32_t);
std::uint32_t __cdecl controller_event_alignment_005ad630(std::uint32_t);
void __cdecl format_network_message_00619640(char *, std::int32_t, std::int32_t, const char *);
std::int32_t __cdecl task_rate_005f7c50();
std::uint8_t __cdecl model_frame_enabled_00551880();
void __cdecl reset_model_packet_00563080(void *, std::uint32_t);
std::uint8_t *__cdecl client_model_record_00574370(std::uint32_t);
void __cdecl initialize_remote_client_models_005aa340();
void __cdecl reset_client_view_00574000();
void __cdecl clear_ambient_voices_00593470();
void __cdecl flush_scene_effects_005ae5d0();
void __cdecl recycle_scene_effect_005ae3f0(void *, std::uint32_t);
std::uint32_t __fastcall clear_session_object_holder_004ed0c0(void **);
std::uint32_t __fastcall release_session_object_holder_004ed160(void **, std::uint32_t);
std::uint32_t __fastcall record_controller_has_position_00541060(std::uint8_t *);
std::uint8_t *__fastcall record_controller_position_005410f0(std::uint8_t *);
void __fastcall reset_record_controller_position_00541080(std::uint8_t *, void *);
void __fastcall read_recorded_grid_body_005445e0(void *, void *, void *, void *);
std::int32_t __cdecl context_mode_005c2d20(const std::uint8_t *);
void __cdecl clear_context_received_005c2fb0(std::uint8_t *);
extern std::uint8_t preparation_state_007522b8[];
} // namespace nr2003::network

namespace nr2003::core {
extern std::uint8_t track_notify_rows_00749378[];
} // namespace nr2003::core

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[];
void __cdecl refresh_background_driver_00574020(void *);
void __cdecl load_foreground_replay_drivers_00574c60(void *, void *);
} // namespace nr2003::core

namespace nr::physics {
// Main 0055E1E0 (mirrors Server 0055DCF0): marshals spring state, invokes the
// installed model evaluator in [00E84B90 + idx*4], and writes output impulse.
float __cdecl solve_variant_model_0055e1e0(
    float *out_force, std::uint32_t stiffness_bits, float *out_point,
    const float *in_vel, std::uint32_t *state, std::uint32_t model_index,
    float n_x, float n_y, float n_z, float n_d, std::uint32_t material) {
  auto cell = [](std::uint32_t offset) -> std::uint8_t * {
    return nr2003::core::main_zero_state_00761000 + offset;
  };
  auto word_at = [&](std::uint32_t offset) -> std::uint32_t & {
    return *reinterpret_cast<std::uint32_t *>(cell(offset));
  };
  auto fptr_at = [&](std::uint32_t offset) -> float * {
    return *reinterpret_cast<float **>(cell(offset));
  };

  word_at(0x4a7620) = state[3];
  word_at(0x4a728c) = state[4];
  word_at(0x4a7444) = stiffness_bits;
  const std::uint32_t material_offset = model_index * 0xa39u;
  word_at(0x492ce0 + material_offset) = material;

  float *const nx_slot = fptr_at(0x4a7628);
  const std::uint32_t callback = word_at(0x723b90 + model_index * 4u);
  if (!nx_slot || !callback) {
    if (out_force) {
      out_force[0] = 0.0f;
      out_force[1] = 0.0f;
      out_force[2] = 0.0f;
    }
    if (out_point) {
      out_point[0] = 0.0f;
      out_point[1] = 0.0f;
      out_point[2] = 0.0f;
    }
    return 0.0f;
  }

  *nx_slot = n_x;
  *fptr_at(0x4a762c) = n_y;
  *fptr_at(0x4a7630) = n_z;
  *fptr_at(0x4a7568) = n_d;

  *fptr_at(0x4a7304) = in_vel[0];
  *fptr_at(0x4a7308) = in_vel[1];
  *fptr_at(0x4a730c) = in_vel[2];

  *reinterpret_cast<std::uint32_t *>(fptr_at(0x4a7538)) = state[0];
  *reinterpret_cast<std::uint32_t *>(fptr_at(0x4a753c)) = state[1];
  *reinterpret_cast<std::uint32_t *>(fptr_at(0x4a7540)) = state[2];

  reinterpret_cast<void(__cdecl *)()>(callback)();

  out_force[0] = *fptr_at(0x4a75cc);
  out_force[1] = *fptr_at(0x4a75d0);
  out_force[2] = *fptr_at(0x4a75d4);

  state[3] = word_at(0x4a7620);
  state[4] = word_at(0x4a728c);

  out_point[0] = *fptr_at(0x4a7554);
  out_point[1] = *fptr_at(0x4a7558);
  out_point[2] = *fptr_at(0x4a755c);

  const std::uint32_t mode = word_at(0x4a7284);
  auto *const state_f = reinterpret_cast<float *>(state);
  if (mode == 2u) {
    state_f[0] = out_point[0];
    state_f[1] = out_point[1];
    state_f[2] = out_point[2];
  } else if (mode == 1u) {
    const float scale = *reinterpret_cast<const float *>(cell(0x4a7624));
    state_f[0] = out_point[0] - scale * (*fptr_at(0x4a7594));
    state_f[1] = out_point[1] - scale * (*fptr_at(0x4a7598));
    state_f[2] = out_point[2] - scale * (*fptr_at(0x4a759c));
  }

  *reinterpret_cast<float *>(cell(0x493418u + material_offset)) = *fptr_at(0x4a72a0);
  *reinterpret_cast<float *>(cell(0x49341cu + material_offset)) = *fptr_at(0x4a72a4);
  *reinterpret_cast<float *>(cell(0x493420u + material_offset)) = *fptr_at(0x4a72a8);
  *reinterpret_cast<float *>(cell(0x49340cu + material_offset)) = out_point[0];
  *reinterpret_cast<float *>(cell(0x493410u + material_offset)) = out_point[1];
  *reinterpret_cast<float *>(cell(0x493414u + material_offset)) = out_point[2];

  // Stock 0055E399..0055E3D1: fabs(out_force[0]) * *(float*)0x006EA50C (0.25f) + fabs(out_force[1]).
  return std::fabs(out_force[0]) * 0.25f + std::fabs(out_force[1]);
}
} // namespace nr::physics

namespace nr2003::physics {
// Main 004348D0 / 004348C0: collision no-op update/remove slots.
static std::uint32_t __fastcall main_collision_no_update_004348d0(void *, void *) {
  return 0;
}
static void __fastcall main_collision_no_remove_004348c0(void *, void *) {}

bool __fastcall query_collision_normal_distance_00579870(void *, void *,
                                                         std::uint32_t,
                                                         std::uint32_t,
                                                         std::uint32_t);
bool __fastcall query_collision_normal_00577280(void *, void *, std::uint32_t,
                                                std::uint32_t, std::uint32_t,
                                                std::uint32_t);

namespace {
using Word = CollisionWord;
using core::main_zero_state_00761000;
using core::model_material_response_00579e50;
using menus::transform_audio_voice_vector_005f6d20;
using menus::transform_listener_vector_005f6dc0;
using nr::physics::solve_variant_model_0055e1e0;

constexpr float variant_a_zero = 0.0f;            // Main 006EA454
constexpr float variant_a_spring_clip = 1.3f;     // Main 006F5868 (0x3FA66666)
} // namespace

// Main 00576E00..0057726F (mirrors Server 00576910): Variant A collision contact
// solver — transforms contact vectors, invokes solve_variant_model_0055e1e0,
// queues the contact event, and applies reaction force/torque to the peer body.
static void __fastcall solve_variant_a_contact_00576e00(
    void *self_ptr, void *, Word peer_arg, Word geom_arg, Word local_pt_arg,
    Word, Word state_arg) {
  auto *const self = static_cast<std::uint8_t *>(self_ptr);
  auto *const peer = reinterpret_cast<std::uint8_t *>(peer_arg);
  auto *const geom = reinterpret_cast<std::uint8_t *>(geom_arg);
  auto *const local_pt = reinterpret_cast<const float *>(local_pt_arg);
  auto *const state = reinterpret_cast<Word *>(state_arg);

  if ((*reinterpret_cast<const Word *>(geom + 0x04) & 0x40000000u) != 0)
    return;

  float peer_vel[3];
  const float *vel_ptr = nullptr;
  auto *const peer_body = *reinterpret_cast<std::uint8_t **>(peer + 0x04);
  if (peer_body) {
    auto *const self_body = *reinterpret_cast<std::uint8_t **>(self + 0x04);
    float world_offset[3];
    float peer_omega[3];
    transform_audio_voice_vector_005f6d20(
        world_offset, reinterpret_cast<const float *>(self_body + 0xf0),
        local_pt);
    transform_audio_voice_vector_005f6d20(
        peer_omega, reinterpret_cast<const float *>(peer_body + 0xf0),
        reinterpret_cast<const float *>(peer_body + 0x124));
    const auto *const self_pos = reinterpret_cast<const float *>(self_body + 0x98);
    const auto *const peer_pos = reinterpret_cast<const float *>(peer_body + 0x98);
    const float diff[3] = {
        self_pos[0] - peer_pos[0],
        self_pos[1] - peer_pos[1],
        self_pos[2] - peer_pos[2],
    };
    const auto *const peer_lin_vel =
        reinterpret_cast<const float *>(peer_body + 0xa4);
    peer_vel[0] = (peer_omega[1] * diff[2] - peer_omega[2] * diff[1]) +
                  peer_lin_vel[0];
    peer_vel[1] = (peer_omega[2] * diff[0] - diff[2] * peer_omega[0]) +
                  peer_lin_vel[1];
    peer_vel[2] = (diff[1] * peer_omega[0] - peer_omega[1] * diff[0]) +
                  peer_lin_vel[2];
    vel_ptr = peer_vel;
  } else {
    vel_ptr = reinterpret_cast<const float *>(main_zero_state_00761000 + 0x5d4910);
  }

  main_zero_state_00761000[0x5562f8] = 0;
  *reinterpret_cast<Word *>(main_zero_state_00761000 + 0x51d790) = 0;
  *reinterpret_cast<Word *>(main_zero_state_00761000 + 0x51d78c) = 0;

  using QueryPlane = const float *(__thiscall *)(void *, void *);
  const auto *const geom_vtbl = *reinterpret_cast<const QueryPlane *const *>(geom);
  const float *const plane = geom_vtbl[3](geom, peer_body);

  auto *const self_body = *reinterpret_cast<std::uint8_t **>(self + 0x04);
  float stiffness = *reinterpret_cast<const float *>(self_body + 0x1ac);
  if (peer_body) {
    stiffness *= *reinterpret_cast<const float *>(peer_body + 0x1ac);
  }

  float out_force[3] = {0.0f, 0.0f, 0.0f};
  float out_point[3] = {0.0f, 0.0f, 0.0f};
  float impulse = 0.0f;
  const Word material = *reinterpret_cast<const Word *>(geom + 0x04) & 0x3fffffffu;
  if (*reinterpret_cast<const Word *>(self_body + 0x1a0) != 0 ||
      static_cast<std::int32_t>(material) < 0x11) {
    Word stiffness_bits = 0;
    std::memcpy(&stiffness_bits, &stiffness, sizeof(stiffness_bits));
    const Word model_index = *reinterpret_cast<const Word *>(self + 0x41);
    impulse = solve_variant_model_0055e1e0(
        out_force, stiffness_bits, out_point, vel_ptr, state, model_index,
        plane[0], plane[1], plane[2], plane[3], material);
  }

  const float response = model_material_response_00579e50(material) * impulse;
  float normal_copy[3] = {plane[0], plane[1], plane[2]};
  const auto extra_flag = main_zero_state_00761000[0x5562f8];
  if (response > variant_a_spring_clip ||
      (impulse > variant_a_zero && extra_flag != 0)) {
    const Word contact_flag = extra_flag != 0 ? 0x2000000u : 0u;
    float transformed_point[3];
    const float *contact_point = out_point;
    auto *const cur_peer_body = *reinterpret_cast<std::uint8_t **>(peer + 0x04);
    if (cur_peer_body) {
      transform_listener_vector_005f6dc0(
          transformed_point,
          reinterpret_cast<const float *>(cur_peer_body + 0xf0), out_point);
      contact_point = transformed_point;
    }
    void *peer_arg_body = cur_peer_body;
    if (!peer_arg_body ||
        *reinterpret_cast<const std::int32_t *>(cur_peer_body + 0x1a4) < 0) {
      peer_arg_body = nullptr;
    }
    const Word self_flags = *reinterpret_cast<const Word *>(self + 0x10);
    const Word aux_lo = *reinterpret_cast<const Word *>(main_zero_state_00761000 + 0x51d78c);
    const float aux_hi = *reinterpret_cast<const float *>(main_zero_state_00761000 + 0x51d790);
    queue_model_contact_0054a760(
        self, impulse, self_flags | contact_flag, material, out_force,
        local_pt, contact_point, self_body + 0xa4, aux_lo, aux_hi,
        peer_arg_body, normal_copy);
  }

  auto *const reaction_body = *reinterpret_cast<std::uint8_t **>(peer + 0x04);
  if (!reaction_body)
    return;
  const float force_sq = out_force[2] * out_force[2] +
                         out_force[1] * out_force[1] +
                         out_force[0] * out_force[0];
  if (!(force_sq > variant_a_zero))
    return;
  if (*reinterpret_cast<const Word *>(reaction_body + 0x1a0) == 0)
    return;

  auto *const force_acc = reinterpret_cast<float *>(reaction_body + 0x160);
  force_acc[0] -= out_force[0];
  force_acc[1] -= out_force[1];
  force_acc[2] -= out_force[2];

  const auto *const body_pos = reinterpret_cast<const float *>(reaction_body + 0x98);
  const float rx = out_point[0] - body_pos[0];
  const float ry = out_point[1] - body_pos[1];
  const float rz = out_point[2] - body_pos[2];
  const float torque_z = out_force[1] * rx - ry * out_force[0];
  const float torque_x = ry * out_force[2] - rz * out_force[1];
  const float torque_y = rz * out_force[0] - out_force[2] * rx;
  auto *const torque_acc = reinterpret_cast<float *>(reaction_body + 0x16c);
  torque_acc[0] -= torque_x;
  torque_acc[1] -= torque_y;
  torque_acc[2] -= torque_z;
}

// Main 006F60B4: 6-slot vtable for CollisionVariantA.
extern "C" const void *const main_collision_variant_a_vtable_006f60b4[6] = {
    reinterpret_cast<const void *>(&delete_collision_variant_a_005798c0),
    reinterpret_cast<const void *>(&query_collision_normal_distance_00579870),
    reinterpret_cast<const void *>(&query_collision_normal_00577280),
    reinterpret_cast<const void *>(&main_collision_no_update_004348d0),
    reinterpret_cast<const void *>(&main_collision_no_remove_004348c0),
    reinterpret_cast<const void *>(&solve_variant_a_contact_00576e00),
};
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:?collision_variant_a_table_006f60b4@physics@nr2003@@3QBEB=_main_collision_variant_a_vtable_006f60b4")
NR_UNIX_DATA_ALIAS("_ZN6nr20037physics34collision_variant_a_table_006f60b4E", "main_collision_variant_a_vtable_006f60b4");
} // namespace nr2003::physics

namespace nr2003::core {
extern char selected_player_profile_0073b6b0[];
extern std::uint8_t server_selected_auxiliary_00c087a8[];
extern volatile std::uint8_t low_speed_steering_ratio_enabled_0074c9a0;
extern volatile std::uint32_t steering_ffb_mode_0074c974;
extern volatile std::uint32_t steering_ffb_scalar_0074c980;
extern volatile std::uint32_t steering_ffb_scalar_0074c9a4;

bool __cdecl background_running_005f7c90();
long double __cdecl background_session_clock_005672d0();
void *__cdecl background_auxiliary_interface_00538b60();
void *__cdecl server_background_interface_00538b20();
void *__cdecl background_model_interface_00538b40();
std::int32_t __cdecl background_track_key_0055a6f0();
std::uint8_t __fastcall background_view_snapshot_ready_0056b710(const void *);
void __cdecl prepare_phase_four_setup_00550c40();
void __cdecl reset_recorded_banks_005512d0();
void __cdecl suspend_recording_force_feedback_00550070(std::uint8_t);
void __cdecl start_session_auxiliary_00524930();
std::uint8_t __cdecl session_ready_0043f840();
void __cdecl apply_chassis_force_feedback_005bb010(std::uint32_t);

struct TrackControllerState {
  void __thiscall update_background_lap_0051bf10();
};

namespace {
template <class T = std::uint32_t>
volatile T &cell_at(std::uint32_t va) {
  return *reinterpret_cast<volatile T *>(main_zero_state_00761000 +
                                         (va - 0x00761000u));
}

template <class T = std::uint32_t>
volatile T &field_at(void *base, std::uint32_t offset = 0) {
  return *reinterpret_cast<volatile T *>(reinterpret_cast<std::uintptr_t>(base) +
                                         offset);
}

template <class T = std::uint32_t>
const volatile T &field_at(const void *base, std::uint32_t offset = 0) {
  return *reinterpret_cast<const volatile T *>(reinterpret_cast<std::uintptr_t>(base) +
                                               offset);
}

void step_if_due(void *iface, double clock, std::uint32_t time_off = 0x0c,
                 std::uint32_t slot_off = 0x20) {
  if (iface == nullptr)
    return;
  const double due = *reinterpret_cast<const volatile double *>(
      static_cast<const std::uint8_t *>(iface) + time_off);
  if (due <= clock) {
    auto *const vtable = *reinterpret_cast<void **const *>(iface);
    using StepFn = void(__thiscall *)(void *);
    reinterpret_cast<StepFn>(vtable[slot_off / 4])(iface);
  }
}

// Main 006EDD28..006EDDA7 (128 bytes immediately following setup_ratios at 006ED7E0).
constexpr std::uint8_t setup_angle_tail_006edd28[128] = {
    0x80, 0xd8, 0x6e, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x80, 0x3e, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x3d,
    0x42, 0x00, 0xc0, 0x3d, 0x42, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3e, 0x00, 0x00,
    0x00, 0x00, 0xc0, 0x3d, 0x42, 0x00, 0xc0, 0x3d, 0x42, 0x00, 0x00, 0x00,
    0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x80, 0x3e, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x3d, 0x42, 0x00, 0xc0, 0x3d,
    0x42, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x80, 0x3e, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x3d,
    0x42, 0x00, 0xc0, 0x3d, 0x42, 0x00, 0x00, 0x00, 0x03, 0x00, 0x0c, 0x00,
    0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x01, 0x00,
};
} // namespace

// Main 0042531D tail lookup: reads image words past the 0x548-byte setup_ratios
// table starting at 006ED7E0 + 0x548 = 006EDD28.
std::int32_t __cdecl read_setup_angle_image_word(std::uint32_t byte_offset) {
  constexpr std::uint32_t table_bytes = 169u * 8u;
  if (byte_offset >= table_bytes &&
      byte_offset - table_bytes + sizeof(std::int32_t) <=
          sizeof(setup_angle_tail_006edd28)) {
    std::int32_t value = 0;
    std::memcpy(&value, setup_angle_tail_006edd28 + (byte_offset - table_bytes),
                sizeof(value));
    return value;
  }
  return 0;
}

// Main 00539390..0053954B, 444 bytes: steps all background phase-four
// interfaces whose scheduled timestamp (+0x0C / +0x1C) has been reached.
void __cdecl phase_four_provider_00539390() {
  const double clock = static_cast<double>(background_session_clock_005672d0());
  if (auto *const rec0 = background_record_interface_00538b90(0)) {
    if (*reinterpret_cast<const volatile double *>(
            static_cast<const std::uint8_t *>(rec0) + 0x0c) <= clock) {
      for (std::uint32_t i = 0; i < 26; ++i)
        step_if_due(background_record_interface_00538b90(i), clock);
    }
  }
  if (auto *const named0 = background_named_interface_00538b70(0)) {
    if (*reinterpret_cast<const volatile double *>(
            static_cast<const std::uint8_t *>(named0) + 0x0c) <= clock) {
      for (std::uint32_t i = 0; i < 2; ++i)
        step_if_due(background_named_interface_00538b70(i), clock);
    }
  }
  if (auto *const player0 = background_player_interface_00538b80(0)) {
    if (*reinterpret_cast<const volatile double *>(
            static_cast<const std::uint8_t *>(player0) + 0x0c) <= clock) {
      for (std::uint32_t i = 0; i < 2; ++i)
        step_if_due(background_player_interface_00538b80(i), clock);
    }
  }
  step_if_due(background_auxiliary_interface_00538b60(), clock);
  step_if_due(network::record_controller_receiver_00538b50(), clock);
  step_if_due(server_background_interface_00538b20(), clock);
  step_if_due(background_model_interface_00538b40(), clock);
  step_if_due(network::client_race_interface_00538b30(), clock);
  step_if_due(background_second_object_00538b10(), clock);
  step_if_due(background_first_object_00538b00(), clock);
  step_if_due(server_background_interface_00538b20(), clock, 0x1c, 0x24);
}

// Main 00550A50..00550B2C: phase-four replay controller phase-2 transition.
void __cdecl phase_four_provider_00550a50() {
  if (!network::model_frame_enabled_00551880())
    return;
  auto *const bg = server_background_interface_00538b20();
  if (field_at<std::uint32_t>(bg, 0x438) != 2u ||
      field_at<std::uint32_t>(bg, 0x42c) == 0xc3fa0000u)
    return;
  network::reset_model_packet_00563080(
      server_model_interface_00562f70(static_cast<std::uint32_t>(selected_server_model_0055ab00())),
      1);
  prepare_phase_four_setup_00550c40();
  network::initialize_selected_double_00550c60();
  reset_recorded_banks_005512d0();
  if (auto *const hook = cell_at<void(__cdecl *)()>(0x00bf63c4))
    hook();
  auto *const model =
      server_model_interface_00562f70(static_cast<std::uint32_t>(selected_server_model_0055ab00()));
  field_at<std::uint32_t>(model, 0x1518) = 0;
  suspend_recording_force_feedback_00550070(0);
  start_session_auxiliary_00524930();
  cell_at<std::uint8_t>(0x00bf6eb9) = 0;
}

// Main 00550B30..00550BB9: phase-four replay controller phase-3 transition.
void __cdecl phase_four_provider_00550b30() {
  if (network::model_frame_enabled_00551880()) {
    auto *const bg = server_background_interface_00538b20();
    if (field_at<std::uint32_t>(bg, 0x438) == 3u &&
        field_at<std::uint32_t>(bg, 0x42c) != 0xc3fa0000u) {
      if (auto *const hook = cell_at<void(__cdecl *)()>(0x00bf63c4))
        hook();
      suspend_recording_force_feedback_00550070(0);
      cell_at<std::uint8_t>(0x00bf6eb9) = 0;
    }
  }
  network::reset_record_controller_position_00541080(
      static_cast<std::uint8_t *>(server_background_interface_00538b20()),
      nullptr);
}

namespace {
struct RenderCarPoseSnapshot {
  float prev_pos[3];
  float cur_pos[3];
  float vel[3];
  float prev_quat[4]; // x, y, z, w
  float cur_quat[4];  // x, y, z, w
  float prev_s;
  float cur_s;
  float prev_d;
  float cur_d;
  float prev_track_z;
  float cur_track_z;
  // Sub-tick animated channels matching stock NR2003.exe 005BA170..005BA6C4
  // (CurrentViewSnapshotInterpolation::interpolate_005ba170).
  float prev_steer;
  float cur_steer;
  float prev_rpm;
  float cur_rpm;
  float prev_wheel_z[4];
  float cur_wheel_z[4];
  float prev_wheel_spin[4];
  float cur_wheel_spin[4];
  float wheel_omega[4];
  float prev_head_pos[3];
  float cur_head_pos[3];
  float prev_head_pitch;
  float cur_head_pitch;
  float prev_head_roll;
  float cur_head_roll;
  float prev_body_pitch;
  float cur_body_pitch;
  float prev_body_roll;
  float cur_body_roll;
  std::uint8_t valid;
  std::uint8_t missing_ticks;
};

struct PlayerSubstepPose {
  float pos[3];
  float vel[3];
  float quat[4];
  float s;
  float d;
  float track_z;
  float steer;
  float body_pitch;
  float body_roll;
};

struct PlayerSubstepStaging {
  std::atomic<std::uint32_t> seq{0u};
  std::uint32_t car_idx{48u};
  std::uint8_t valid{0u};
  std::uint8_t pending_mask{0u};
  PlayerSubstepPose pending[8]{};
  PlayerSubstepPose published[8]{};
};

PlayerSubstepStaging g_player_288hz_staging{};

struct RenderPoseSnapshotBuffer {
  std::uint64_t end_rdtsc{0ull};
  std::uint64_t tick_cycles{0ull};
  std::uint32_t player_substep_car_idx{48u};
  std::uint8_t has_player_substeps{0u};
  PlayerSubstepPose player_substeps[8]{};
  RenderCarPoseSnapshot cars[48]{};
};

struct RenderPoseSnapshotTable {
  std::atomic<std::uint32_t> seq{0u};
  std::atomic<std::uint32_t> active_idx{0u};
  std::uint64_t prev_wake_tsc{0ull};
  std::uint32_t last_player_substep_seq{0u};
  RenderPoseSnapshotBuffer buffers[2]{};
};

RenderPoseSnapshotTable g_render_pose_snapshot{};
RenderPoseSnapshotTable g_replay_render_pose_snapshot{};

struct FrozenRenderPoseFrame {
  bool active{false};
  bool has_cached_frame{false};
  bool has_player_substeps{false};
  std::uint32_t player_substep_car_idx{48u};
  std::uint64_t end_rdtsc{0ull};
  std::uint64_t tick_cycles{0ull};
  float alpha{1.0f};
  PlayerSubstepPose player_substeps[8]{};
  RenderCarPoseSnapshot cars[48]{};
};

FrozenRenderPoseFrame g_frozen_render_frame{};

float compute_render_pose_alpha(std::uint64_t end_rdtsc,
                                std::uint64_t tick_cycles,
                                bool is_replay) {
  if ((!is_replay && game_background_phase_0055a5a0() == 5) ||
      (is_replay && cell_at<std::int32_t>(0x00b8e5aa) == 0) ||
      tick_cycles == 0ull || end_rdtsc == 0ull)
    return 1.0f;
  const std::uint64_t now_tsc = rdtsc_005cfcfc();
  // Match stock NR2003.exe 005B9F27..005B9F85 (refresh_current_view_rate_005b9ed0):
  // elapsed = sel_ts - counter, alpha = 1.0 - elapsed / interval, with small
  // extrapolation margin instead of hard-clamping at [0, 1] so slightly late
  // 36Hz ticks never freeze for a frame and snap on the next tick.
  const std::int64_t interval = static_cast<std::int64_t>(tick_cycles);
  std::int64_t elapsed = static_cast<std::int64_t>(end_rdtsc - now_tsc);
  const std::int64_t lower = -(interval >> 2);              // alpha <= 1.25 (~6.9ms late)
  const std::int64_t upper = interval + (interval >> 3);    // alpha >= -0.125
  if (elapsed < lower)
    elapsed = lower;
  else if (elapsed > upper)
    elapsed = upper;
  return static_cast<float>(
      1.0 - static_cast<double>(elapsed) / static_cast<double>(interval));
}

float wrap_lerp_angle_f(float a0, float a1, float alpha) {
  constexpr float kPi = 3.14159265358979323846f;
  constexpr float kTwoPi = 6.28318530717958647692f;
  float diff = a1 - a0;
  if (diff > kPi)
    diff -= kTwoPi;
  else if (diff < -kPi)
    diff += kTwoPi;
  float res = a0 + diff * alpha;
  if (res > kPi)
    res -= kTwoPi;
  else if (res < -kPi)
    res += kTwoPi;
  return res;
}

void interpolate_render_car_pose(const RenderCarPoseSnapshot &snap, float alpha,
                                 float out_pos[3], float out_vel[3],
                                 float out_quat[4], float *out_s, float *out_d,
                                 float *out_track_z) {
  for (unsigned k = 0; k < 3u; ++k) {
    out_pos[k] = snap.prev_pos[k] + (snap.cur_pos[k] - snap.prev_pos[k]) * alpha;
    if (out_vel)
      out_vel[k] = snap.vel[k];
  }
  const float dot = snap.prev_quat[0] * snap.cur_quat[0] +
                    snap.prev_quat[1] * snap.cur_quat[1] +
                    snap.prev_quat[2] * snap.cur_quat[2] +
                    snap.prev_quat[3] * snap.cur_quat[3];
  const float sign = (dot < 0.0f) ? -1.0f : 1.0f;
  float q[4];
  for (unsigned k = 0; k < 4u; ++k)
    q[k] = snap.prev_quat[k] + (sign * snap.cur_quat[k] - snap.prev_quat[k]) * alpha;
  const float n2 = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
  if (n2 > 1e-8f) {
    const float inv_n = 1.0f / std::sqrt(n2);
    for (unsigned k = 0; k < 4u; ++k)
      out_quat[k] = q[k] * inv_n;
  } else {
    for (unsigned k = 0; k < 4u; ++k)
      out_quat[k] = snap.cur_quat[k];
  }
  if (out_s) {
    const float s_alpha = (alpha < 0.0f) ? 0.0f : (alpha > 1.0f ? 1.0f : alpha);
    const float ds = snap.cur_s - snap.prev_s;
    *out_s = (std::fabs(ds) > 100.0f)
                 ? ((s_alpha < 0.5f) ? snap.prev_s : snap.cur_s)
                 : (snap.prev_s + ds * s_alpha);
  }
  if (out_d)
    *out_d = snap.prev_d + (snap.cur_d - snap.prev_d) * alpha;
  if (out_track_z)
    *out_track_z = snap.prev_track_z + (snap.cur_track_z - snap.prev_track_z) * alpha;
}

void interpolate_render_car_anim(const RenderCarPoseSnapshot &snap, float alpha,
                                 float *out_steer, float *out_rpm,
                                 float out_wheel_z[4], float out_wheel_spin[4],
                                 float out_head_pos[3], float *out_head_pitch,
                                 float *out_head_roll, float *out_body_pitch,
                                 float *out_body_roll) {
  if (out_steer)
    *out_steer = snap.prev_steer + (snap.cur_steer - snap.prev_steer) * alpha;
  if (out_rpm)
    *out_rpm = snap.prev_rpm + (snap.cur_rpm - snap.prev_rpm) * alpha;
  if (out_wheel_z) {
    for (unsigned w = 0; w < 4u; ++w)
      out_wheel_z[w] = snap.prev_wheel_z[w] +
                       (snap.cur_wheel_z[w] - snap.prev_wheel_z[w]) * alpha;
  }
  if (out_wheel_spin) {
    // Match stock NR2003.exe 005BA570..005BA680: integrate wheel phase from
    // wheel_omega * (1 / task_rate) * alpha and wrap modulo 2*pi.
    const std::int32_t rate = network::task_rate_005f7c50();
    const float inv_rate = (rate > 0) ? (1.0f / static_cast<float>(rate)) : (1.0f / 36.0f);
    constexpr float kTwoPi = 6.28318530717958647692f;
    constexpr float kInvTwoPi = 0.15915494309189533577f;
    for (unsigned w = 0; w < 4u; ++w) {
      const float omega = snap.wheel_omega[w];
      if (std::isfinite(omega) && std::fabs(omega) > 1e-4f) {
        float phase = snap.prev_wheel_spin[w] + omega * inv_rate * alpha;
        const float turns = std::round(phase * kInvTwoPi);
        if (turns != 0.0f)
          phase -= turns * kTwoPi;
        out_wheel_spin[w] = phase;
      } else {
        out_wheel_spin[w] =
            wrap_lerp_angle_f(snap.prev_wheel_spin[w], snap.cur_wheel_spin[w], alpha);
      }
    }
  }
  if (out_head_pos) {
    for (unsigned k = 0; k < 3u; ++k)
      out_head_pos[k] = snap.prev_head_pos[k] +
                        (snap.cur_head_pos[k] - snap.prev_head_pos[k]) * alpha;
  }
  if (out_head_pitch)
    *out_head_pitch =
        wrap_lerp_angle_f(snap.prev_head_pitch, snap.cur_head_pitch, alpha);
  if (out_head_roll)
    *out_head_roll =
        wrap_lerp_angle_f(snap.prev_head_roll, snap.cur_head_roll, alpha);
  if (out_body_pitch)
    *out_body_pitch =
        wrap_lerp_angle_f(snap.prev_body_pitch, snap.cur_body_pitch, alpha);
  if (out_body_roll)
    *out_body_roll =
        wrap_lerp_angle_f(snap.prev_body_roll, snap.cur_body_roll, alpha);
}

void select_player_substep_segment(const RenderCarPoseSnapshot &snap,
                                   const PlayerSubstepPose substeps[8],
                                   float alpha, PlayerSubstepPose &p0,
                                   PlayerSubstepPose &p1, float &t) {
  const float u = alpha * 8.0f;
  unsigned seg = 0u;
  if (u <= 0.0f) {
    seg = 0u;
    t = u;
  } else if (u >= 8.0f) {
    seg = 7u;
    t = 1.0f + (u - 8.0f);
  } else {
    seg = static_cast<unsigned>(u);
    if (seg > 7u)
      seg = 7u;
    t = u - static_cast<float>(seg);
  }

  if (seg == 0u) {
    for (unsigned k = 0; k < 3u; ++k) {
      p0.pos[k] = snap.prev_pos[k];
      p0.vel[k] = substeps[0].vel[k];
    }
    for (unsigned k = 0; k < 4u; ++k)
      p0.quat[k] = snap.prev_quat[k];
    p0.s = snap.prev_s;
    p0.d = snap.prev_d;
    p0.track_z = snap.prev_track_z;
    p0.steer = snap.prev_steer;
    p0.body_pitch = snap.prev_body_pitch;
    p0.body_roll = snap.prev_body_roll;
  } else {
    p0 = substeps[seg - 1u];
  }
  p1 = substeps[seg];
}

void interpolate_player_288hz_pose(const RenderCarPoseSnapshot &snap,
                                   const PlayerSubstepPose substeps[8],
                                   float alpha, float out_pos[3],
                                   float out_vel[3], float out_quat[4],
                                   float *out_s, float *out_d,
                                   float *out_track_z) {
  PlayerSubstepPose p0{}, p1{};
  float t = 0.0f;
  select_player_substep_segment(snap, substeps, alpha, p0, p1, t);

  for (unsigned k = 0; k < 3u; ++k) {
    out_pos[k] = p0.pos[k] + (p1.pos[k] - p0.pos[k]) * t;
    if (out_vel)
      out_vel[k] = p0.vel[k] + (p1.vel[k] - p0.vel[k]) * t;
  }
  const float dot = p0.quat[0] * p1.quat[0] + p0.quat[1] * p1.quat[1] +
                    p0.quat[2] * p1.quat[2] + p0.quat[3] * p1.quat[3];
  const float sign = (dot < 0.0f) ? -1.0f : 1.0f;
  float q[4];
  for (unsigned k = 0; k < 4u; ++k)
    q[k] = p0.quat[k] + (sign * p1.quat[k] - p0.quat[k]) * t;
  const float n2 = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
  if (n2 > 1e-8f) {
    const float inv_n = 1.0f / std::sqrt(n2);
    for (unsigned k = 0; k < 4u; ++k)
      out_quat[k] = q[k] * inv_n;
  } else {
    for (unsigned k = 0; k < 4u; ++k)
      out_quat[k] = p1.quat[k];
  }
  if (out_s) {
    const float s_t = (t < 0.0f) ? 0.0f : (t > 1.0f ? 1.0f : t);
    const float ds = p1.s - p0.s;
    *out_s = (std::fabs(ds) > 100.0f) ? ((s_t < 0.5f) ? p0.s : p1.s)
                                      : (p0.s + ds * s_t);
  }
  if (out_d)
    *out_d = p0.d + (p1.d - p0.d) * t;
  if (out_track_z)
    *out_track_z = p0.track_z + (p1.track_z - p0.track_z) * t;
}

void interpolate_player_288hz_anim(const RenderCarPoseSnapshot &snap,
                                   const PlayerSubstepPose substeps[8],
                                   float alpha, float *out_steer,
                                   float *out_rpm, float out_wheel_z[4],
                                   float out_wheel_spin[4],
                                   float out_head_pos[3], float *out_head_pitch,
                                   float *out_head_roll, float *out_body_pitch,
                                   float *out_body_roll) {
  interpolate_render_car_anim(snap, alpha, out_steer, out_rpm, out_wheel_z,
                              out_wheel_spin, out_head_pos, out_head_pitch,
                              out_head_roll, out_body_pitch, out_body_roll);
  PlayerSubstepPose p0{}, p1{};
  float t = 0.0f;
  select_player_substep_segment(snap, substeps, alpha, p0, p1, t);
  if (out_steer)
    *out_steer = p0.steer + (p1.steer - p0.steer) * t;
  if (out_body_pitch)
    *out_body_pitch = wrap_lerp_angle_f(p0.body_pitch, p1.body_pitch, t);
  if (out_body_roll)
    *out_body_roll = wrap_lerp_angle_f(p0.body_roll, p1.body_roll, t);
}

void publish_render_pose_snapshot_impl(RenderPoseSnapshotTable &table,
                                       bool is_replay) {
  const std::uint64_t now_tsc = rdtsc_005cfcfc();
  const std::uint64_t cpu_hz = task_cpu_rate_005f7fb0();
  const std::int32_t rate = network::task_rate_005f7c50();
  const std::uint64_t nominal_tick_cycles =
      (rate > 0 && cpu_hz > 0ull) ? (cpu_hz / static_cast<std::uint64_t>(rate)) : 0ull;

  std::uint64_t expected_tick_cycles = nominal_tick_cycles;
  if (is_replay && nominal_tick_cycles > 0ull) {
    const std::int32_t spd = cell_at<std::int32_t>(0x00b8e5aa);
    const std::uint8_t recip = cell_at<std::uint8_t>(0x00b8e5ae);
    const std::uint32_t abs_spd =
        (spd < 0) ? static_cast<std::uint32_t>(-spd)
                  : static_cast<std::uint32_t>(spd);
    if (recip != 0u && abs_spd > 1u && abs_spd <= 32u)
      expected_tick_cycles = nominal_tick_cycles * abs_spd;
  }

  // Use the phase-locked task timer grid (game_wake_0055a640 == expected_task_wake_005f7ff0,
  // or recorded_deadline_005aa900 in replay) exactly like stock read_current_view_00599a80
  // and refresh_current_view_rate_005b9ed0, avoiding OS Sleep() wake-up jitter.
  // Guard against 32-bit low/high rollover tearing on expected_wake_low/high.
  const std::uint32_t cur_buf_idx = table.active_idx.load(std::memory_order_relaxed) & 1u;
  const std::uint32_t next_buf_idx = cur_buf_idx ^ 1u;
  const auto &prev_buf = table.buffers[cur_buf_idx];
  auto &dst_buf = table.buffers[next_buf_idx];

  const std::uint64_t wake_tsc =
      is_replay ? network::recorded_deadline_005aa900() : game_wake_0055a640();
  std::uint64_t end_rdtsc = now_tsc + expected_tick_cycles;
  std::uint64_t tick_cycles = expected_tick_cycles;
  bool same_tick = false;
  if (wake_tsc != 0ull && nominal_tick_cycles > 0ull) {
    const std::int64_t wake_offset = static_cast<std::int64_t>(wake_tsc - now_tsc);
    const std::int64_t min_offset = -static_cast<std::int64_t>(expected_tick_cycles * 2ull);
    const std::int64_t max_offset = static_cast<std::int64_t>(expected_tick_cycles * 4ull);
    const bool wake_sane = (wake_offset >= min_offset && wake_offset <= max_offset);
    if (wake_sane) {
      end_rdtsc = wake_tsc;
      const std::uint64_t prev_wake = table.prev_wake_tsc;
      if (is_replay && prev_wake != 0ull && wake_tsc == prev_wake) {
        same_tick = true;
        if (prev_buf.tick_cycles >= (nominal_tick_cycles >> 2) &&
            prev_buf.tick_cycles <= (nominal_tick_cycles << 5)) {
          tick_cycles = prev_buf.tick_cycles;
        }
      } else if (prev_wake != 0ull && wake_tsc > prev_wake) {
        const std::uint64_t delta = wake_tsc - prev_wake;
        if (is_replay) {
          if (delta >= (nominal_tick_cycles >> 2) &&
              delta <= (nominal_tick_cycles << 5)) {
            tick_cycles = delta;
          }
        } else {
          // Live 36 Hz cadence: keep tick_cycles tightly bounded around nominal
          // so scheduler hiccups never stretch interpolation speed for a tick.
          const std::uint64_t lo = nominal_tick_cycles - (nominal_tick_cycles >> 3);
          const std::uint64_t hi = nominal_tick_cycles + (nominal_tick_cycles >> 3);
          if (delta >= lo && delta <= hi) {
            tick_cycles = delta;
          }
        }
      }
      table.prev_wake_tsc = wake_tsc;
    } else if (table.prev_wake_tsc != 0ull) {
      const std::uint64_t predicted = table.prev_wake_tsc + expected_tick_cycles;
      const std::int64_t pred_offset = static_cast<std::int64_t>(predicted - now_tsc);
      if (pred_offset >= min_offset && pred_offset <= max_offset) {
        end_rdtsc = predicted;
      }
      table.prev_wake_tsc = end_rdtsc;
    }
  }

  std::uint8_t *const aux_base =
      is_replay ? (main_zero_state_00761000 + (0x00e4d4c8u - 0x00761000u))
                : server_selected_auxiliary_00c087a8;
  const bool allow_grace_hold =
      !is_replay && (game_background_phase_0055a5a0() == 4);
  const float inv_rate =
      (rate > 0) ? (1.0f / static_cast<float>(rate)) : (1.0f / 36.0f);

  dst_buf.end_rdtsc = end_rdtsc;
  dst_buf.tick_cycles = tick_cycles;
  for (std::uint32_t i = 0; i < 48u; ++i) {
    const auto &prev_snap = prev_buf.cars[i];
    auto &dst = dst_buf.cars[i];
    auto *const model =
        is_replay ? reinterpret_cast<std::uint8_t *>(network::recorded_model_at_005aa360(i))
                  : server_model_interface_00562f70(i);
    const bool model_active =
        (model != nullptr && field_at<std::uint8_t>(model, 0x59a) != 0u);
    bool have_cur_pose = false;
    const std::uint8_t *cur = nullptr;
    const std::uint8_t *aux_prev = nullptr;
    float cx = 0.0f, cy = 0.0f, cz = 0.0f;
    if (model_active && field_at<std::uint8_t *>(model, 0x5ae) != nullptr) {
      const auto slot = field_at<std::uint32_t>(model, 0x5b2);
      if (slot < 48u) {
        const auto *const aux = aux_base + slot * 0x32cu;
        cur = aux + 0x164u;
        aux_prev = aux + 0x0ccu;
        cx = field_at<float>(cur, 0x00u);
        cy = field_at<float>(cur, 0x04u);
        cz = field_at<float>(cur, 0x08u);
        have_cur_pose = std::isfinite(cx) && std::isfinite(cy) && std::isfinite(cz) &&
                        (cx != 0.0f || cy != 0.0f || cz != 0.0f);
      }
    }

    if (!have_cur_pose) {
      // Bridge transient 1-4 tick auxiliary resync dropouts in live driving so
      // active cars never blink out of existence while aux re-establishes bit 0x10.
      if (allow_grace_hold && model_active && prev_snap.valid != 0u &&
          prev_snap.missing_ticks < 4u) {
        dst = prev_snap;
        for (unsigned k = 0; k < 3u; ++k) {
          dst.prev_pos[k] = prev_snap.cur_pos[k];
          const float v = std::isfinite(prev_snap.vel[k]) ? prev_snap.vel[k] : 0.0f;
          dst.cur_pos[k] = prev_snap.cur_pos[k] + v * inv_rate;
          dst.prev_head_pos[k] = prev_snap.cur_head_pos[k];
        }
        for (unsigned k = 0; k < 4u; ++k) {
          dst.prev_quat[k] = prev_snap.cur_quat[k];
          dst.prev_wheel_z[k] = prev_snap.cur_wheel_z[k];
          dst.prev_wheel_spin[k] = prev_snap.cur_wheel_spin[k];
        }
        dst.prev_s = prev_snap.cur_s;
        dst.prev_d = prev_snap.cur_d;
        dst.prev_track_z = prev_snap.cur_track_z;
        dst.prev_steer = prev_snap.cur_steer;
        dst.prev_rpm = prev_snap.cur_rpm;
        dst.prev_head_pitch = prev_snap.cur_head_pitch;
        dst.prev_head_roll = prev_snap.cur_head_roll;
        dst.prev_body_pitch = prev_snap.cur_body_pitch;
        dst.prev_body_roll = prev_snap.cur_body_roll;
        dst.missing_ticks = static_cast<std::uint8_t>(prev_snap.missing_ticks + 1u);
        dst.valid = 1u;
      } else {
        dst.valid = 0u;
        dst.missing_ticks = 0u;
      }
      continue;
    }

    const float cur_steer = field_at<float>(model, 0x1554u);
    const float cur_rpm = field_at<float>(model, 0x1508u);
    float cur_wz[4], cur_ws[4], cur_wo[4];
    for (unsigned w = 0; w < 4u; ++w) {
      cur_wz[w] = field_at<float>(model, 0x1558u + 4u * w);
      cur_ws[w] = field_at<float>(model, 0x1568u + 4u * w);
      cur_wo[w] = field_at<float>(model, 0x1578u + 4u * w);
    }
    const float cur_hp[3] = {field_at<float>(model, 0x153cu),
                             field_at<float>(model, 0x1540u),
                             field_at<float>(model, 0x1544u)};
    const float cur_head_pitch = field_at<float>(model, 0x154cu);
    const float cur_head_roll = field_at<float>(model, 0x1550u);
    const float cur_body_pitch = field_at<float>(model, 0x1534u);
    const float cur_body_roll = field_at<float>(model, 0x1538u);

    // True double-buffered previous pose: prefer the previous snapshot's cur_*
    // (guarantees prev(N) == cur(N-1) even when AI advance_005a0b60 switches
    // aux+0xcc to aux+0x27c), falling back to aux+0xcc only on initial spawn.
    // During multi-step replay fast-forward/rewind within the same 36Hz tick
    // (same_tick == true), keep prev_* anchored at the start of the tick.
    bool keep_prev_snap = false;
    bool use_prev_snap = false;
    if (prev_snap.valid != 0u) {
      if (same_tick) {
        const float sdx = cx - prev_snap.prev_pos[0];
        const float sdy = cy - prev_snap.prev_pos[1];
        const float sdz = cz - prev_snap.prev_pos[2];
        keep_prev_snap = (sdx * sdx + sdy * sdy + sdz * sdz < 625.0f);
      } else {
        const float sdx = cx - prev_snap.cur_pos[0];
        const float sdy = cy - prev_snap.cur_pos[1];
        const float sdz = cz - prev_snap.cur_pos[2];
        use_prev_snap = (sdx * sdx + sdy * sdy + sdz * sdz < 625.0f);
      }
    }

    if (keep_prev_snap) {
      dst = prev_snap;
    } else if (use_prev_snap) {
      for (unsigned k = 0; k < 3u; ++k) {
        dst.prev_pos[k] = prev_snap.cur_pos[k];
        dst.prev_head_pos[k] = prev_snap.cur_head_pos[k];
      }
      for (unsigned k = 0; k < 4u; ++k) {
        dst.prev_quat[k] = prev_snap.cur_quat[k];
        dst.prev_wheel_z[k] = prev_snap.cur_wheel_z[k];
        dst.prev_wheel_spin[k] = prev_snap.cur_wheel_spin[k];
      }
      dst.prev_s = prev_snap.cur_s;
      dst.prev_d = prev_snap.cur_d;
      dst.prev_track_z = prev_snap.cur_track_z;
      dst.prev_steer = prev_snap.cur_steer;
      dst.prev_rpm = prev_snap.cur_rpm;
      dst.prev_head_pitch = prev_snap.cur_head_pitch;
      dst.prev_head_roll = prev_snap.cur_head_roll;
      dst.prev_body_pitch = prev_snap.cur_body_pitch;
      dst.prev_body_roll = prev_snap.cur_body_roll;
    } else {
      const float px = field_at<float>(aux_prev, 0x00u);
      const float py = field_at<float>(aux_prev, 0x04u);
      const float pz = field_at<float>(aux_prev, 0x08u);
      const float dx = cx - px;
      const float dy = cy - py;
      const float dz = cz - pz;
      const bool aux_prev_ok =
          std::isfinite(px) && std::isfinite(py) && std::isfinite(pz) &&
          (px != 0.0f || py != 0.0f || pz != 0.0f) &&
          (dx * dx + dy * dy + dz * dz < 625.0f);
      dst.prev_pos[0] = aux_prev_ok ? px : cx;
      dst.prev_pos[1] = aux_prev_ok ? py : cy;
      dst.prev_pos[2] = aux_prev_ok ? pz : cz;
      for (unsigned k = 0; k < 4u; ++k) {
        const float cq = field_at<float>(cur, 0x7cu + k * 4u);
        dst.prev_quat[k] = aux_prev_ok ? field_at<float>(aux_prev, 0x7cu + k * 4u) : cq;
        dst.prev_wheel_z[k] = cur_wz[k];
        dst.prev_wheel_spin[k] = cur_ws[k];
      }
      for (unsigned k = 0; k < 3u; ++k)
        dst.prev_head_pos[k] = cur_hp[k];
      dst.prev_s = aux_prev_ok ? field_at<float>(aux_prev, 0x3cu) : field_at<float>(cur, 0x3cu);
      dst.prev_d = aux_prev_ok ? field_at<float>(aux_prev, 0x40u) : field_at<float>(cur, 0x40u);
      dst.prev_track_z = aux_prev_ok ? field_at<float>(aux_prev, 0x20u) : field_at<float>(cur, 0x20u);
      dst.prev_steer = cur_steer;
      dst.prev_rpm = cur_rpm;
      dst.prev_head_pitch = cur_head_pitch;
      dst.prev_head_roll = cur_head_roll;
      dst.prev_body_pitch = cur_body_pitch;
      dst.prev_body_roll = cur_body_roll;
    }

    dst.cur_pos[0] = cx;
    dst.cur_pos[1] = cy;
    dst.cur_pos[2] = cz;
    dst.vel[0] = field_at<float>(cur, 0x0cu);
    dst.vel[1] = field_at<float>(cur, 0x10u);
    dst.vel[2] = field_at<float>(cur, 0x14u);
    for (unsigned k = 0; k < 4u; ++k) {
      dst.cur_quat[k] = field_at<float>(cur, 0x7cu + k * 4u);
      dst.cur_wheel_z[k] = cur_wz[k];
      dst.cur_wheel_spin[k] = cur_ws[k];
      dst.wheel_omega[k] = cur_wo[k];
    }
    for (unsigned k = 0; k < 3u; ++k)
      dst.cur_head_pos[k] = cur_hp[k];
    dst.cur_steer = cur_steer;
    dst.cur_rpm = cur_rpm;
    dst.cur_head_pitch = cur_head_pitch;
    dst.cur_head_roll = cur_head_roll;
    dst.cur_body_pitch = cur_body_pitch;
    dst.cur_body_roll = cur_body_roll;

    const bool cq_finite = std::isfinite(dst.cur_quat[0]) &&
                           std::isfinite(dst.cur_quat[1]) &&
                           std::isfinite(dst.cur_quat[2]) &&
                           std::isfinite(dst.cur_quat[3]);
    const float cq_n2 = cq_finite
                            ? (dst.cur_quat[0] * dst.cur_quat[0] +
                               dst.cur_quat[1] * dst.cur_quat[1] +
                               dst.cur_quat[2] * dst.cur_quat[2] +
                               dst.cur_quat[3] * dst.cur_quat[3])
                            : 0.0f;
    const bool pq_finite = std::isfinite(dst.prev_quat[0]) &&
                           std::isfinite(dst.prev_quat[1]) &&
                           std::isfinite(dst.prev_quat[2]) &&
                           std::isfinite(dst.prev_quat[3]);
    const float pq_n2 = pq_finite
                            ? (dst.prev_quat[0] * dst.prev_quat[0] +
                               dst.prev_quat[1] * dst.prev_quat[1] +
                               dst.prev_quat[2] * dst.prev_quat[2] +
                               dst.prev_quat[3] * dst.prev_quat[3])
                            : 0.0f;
    if (cq_n2 < 0.25f) {
      if (pq_n2 >= 0.25f) {
        const float inv_n = 1.0f / std::sqrt(pq_n2);
        for (unsigned k = 0; k < 4u; ++k)
          dst.cur_quat[k] = dst.prev_quat[k] * inv_n;
      } else {
        dst.cur_quat[0] = 0.0f;
        dst.cur_quat[1] = 0.0f;
        dst.cur_quat[2] = 0.0f;
        dst.cur_quat[3] = 1.0f;
      }
    } else if (std::fabs(cq_n2 - 1.0f) > 1e-3f) {
      const float inv_n = 1.0f / std::sqrt(cq_n2);
      for (unsigned k = 0; k < 4u; ++k)
        dst.cur_quat[k] *= inv_n;
    }
    if (pq_n2 < 0.25f) {
      for (unsigned k = 0; k < 4u; ++k)
        dst.prev_quat[k] = dst.cur_quat[k];
    }

    dst.cur_s = field_at<float>(cur, 0x3cu);
    dst.cur_d = field_at<float>(cur, 0x40u);
    dst.cur_track_z = field_at<float>(cur, 0x20u);
    dst.missing_ticks = 0u;
    dst.valid = 1u;
  }

  // Attach the 8 exact 288 Hz RK2 player substeps recorded by the server during
  // this 36 Hz tick (only when newly published and tightly continuous at BOTH
  // start and end with [prev_pos, cur_pos] so a stale/ahead server tick never
  // splices backward into the player car trajectory).
  dst_buf.has_player_substeps = 0u;
  dst_buf.player_substep_car_idx = 48u;
  if (!is_replay && network::model_frame_enabled_00551880() != 0u) {
    PlayerSubstepPose staged[8]{};
    std::uint32_t staged_car = 48u;
    std::uint32_t staged_seq = 0u;
    std::uint8_t staged_valid = 0u;
    bool copied = false;
    for (int attempt = 0; attempt < 16; ++attempt) {
      const std::uint32_t s1 =
          g_player_288hz_staging.seq.load(std::memory_order_acquire);
      if ((s1 & 1u) != 0u) {
        YieldProcessor();
        continue;
      }
      staged_valid = g_player_288hz_staging.valid;
      staged_car = g_player_288hz_staging.car_idx;
      if (staged_valid != 0u) {
        std::memcpy(staged, g_player_288hz_staging.published, sizeof(staged));
      }
      std::atomic_thread_fence(std::memory_order_acquire);
      const std::uint32_t s2 =
          g_player_288hz_staging.seq.load(std::memory_order_acquire);
      if (s1 == s2) {
        staged_seq = s1;
        copied = true;
        break;
      }
      YieldProcessor();
    }
    if (copied && staged_valid != 0u && staged_car < 48u &&
        staged_seq != table.last_player_substep_seq &&
        dst_buf.cars[staged_car].valid != 0u &&
        dst_buf.cars[staged_car].missing_ticks == 0u) {
      const auto &car = dst_buf.cars[staged_car];
      const float edx = staged[7].pos[0] - car.cur_pos[0];
      const float edy = staged[7].pos[1] - car.cur_pos[1];
      const float edz = staged[7].pos[2] - car.cur_pos[2];
      const float sdx = car.cur_pos[0] - car.prev_pos[0];
      const float sdy = car.cur_pos[1] - car.prev_pos[1];
      const float sdz = car.cur_pos[2] - car.prev_pos[2];
      const float exp0_x = car.prev_pos[0] + sdx * 0.125f;
      const float exp0_y = car.prev_pos[1] + sdy * 0.125f;
      const float exp0_z = car.prev_pos[2] + sdz * 0.125f;
      const float bdx = staged[0].pos[0] - exp0_x;
      const float bdy = staged[0].pos[1] - exp0_y;
      const float bdz = staged[0].pos[2] - exp0_z;
      if ((edx * edx + edy * edy + edz * edz < 0.25f) &&
          (bdx * bdx + bdy * bdy + bdz * bdz < 0.25f) &&
          (sdx * sdx + sdy * sdy + sdz * sdz < 625.0f)) {
        std::memcpy(dst_buf.player_substeps, staged, sizeof(staged));
        dst_buf.player_substep_car_idx = staged_car;
        dst_buf.has_player_substeps = 1u;
        table.last_player_substep_seq = staged_seq;
      }
    }
  }

  // Publish the fully-populated inactive buffer atomically (~5 ns critical section).
  table.seq.fetch_add(1u, std::memory_order_release);
  table.active_idx.store(next_buf_idx, std::memory_order_release);
  table.seq.fetch_add(1u, std::memory_order_release);
}

void publish_render_pose_snapshot() {
  publish_render_pose_snapshot_impl(g_render_pose_snapshot, false);
}

void begin_render_pose_frame_from(RenderPoseSnapshotTable &table,
                                  bool is_replay) {
  std::uint64_t end_rdtsc = 0ull;
  std::uint64_t tick_cycles = 0ull;
  std::uint8_t has_substeps = 0u;
  std::uint32_t substep_car = 48u;
  bool copied = false;
  for (int attempt = 0; attempt < 64; ++attempt) {
    const std::uint32_t s1 = table.seq.load(std::memory_order_acquire);
    if ((s1 & 1u) != 0u) {
      YieldProcessor();
      continue;
    }
    const std::uint32_t idx = table.active_idx.load(std::memory_order_acquire) & 1u;
    const auto &src = table.buffers[idx];
    std::memcpy(g_frozen_render_frame.cars, src.cars,
                sizeof(g_frozen_render_frame.cars));
    end_rdtsc = src.end_rdtsc;
    tick_cycles = src.tick_cycles;
    has_substeps = src.has_player_substeps;
    substep_car = src.player_substep_car_idx;
    if (has_substeps != 0u) {
      std::memcpy(g_frozen_render_frame.player_substeps, src.player_substeps,
                  sizeof(g_frozen_render_frame.player_substeps));
    }
    std::atomic_thread_fence(std::memory_order_acquire);
    const std::uint32_t s2 = table.seq.load(std::memory_order_acquire);
    if (s1 == s2) {
      copied = true;
      break;
    }
    YieldProcessor();
  }
  if (copied) {
    g_frozen_render_frame.end_rdtsc = end_rdtsc;
    g_frozen_render_frame.tick_cycles = tick_cycles;
    g_frozen_render_frame.has_player_substeps = (!is_replay && has_substeps != 0u);
    g_frozen_render_frame.player_substep_car_idx = substep_car;
    g_frozen_render_frame.alpha =
        compute_render_pose_alpha(end_rdtsc, tick_cycles, is_replay);
    g_frozen_render_frame.has_cached_frame = true;
    g_frozen_render_frame.active = true;
  } else if (g_frozen_render_frame.has_cached_frame) {
    g_frozen_render_frame.alpha = compute_render_pose_alpha(
        g_frozen_render_frame.end_rdtsc, g_frozen_render_frame.tick_cycles,
        is_replay);
    g_frozen_render_frame.active = true;
  } else {
    g_frozen_render_frame.active = false;
    g_frozen_render_frame.has_player_substeps = false;
    g_frozen_render_frame.player_substep_car_idx = 48u;
  }
}
} // namespace

// Native 288 Hz player substep recorder: invoked after EVERY 1/288s RK2 substep
// (sub_iter = 0..7) from visit_session_models_005b2190 during live driving.
// Captures each exact 288 Hz 16-body player chassis pose into a lock-free
// 8-substep staging buffer without stalling the 36 Hz task scheduler or racing
// with the client/background timeline.
void __cdecl publish_live_288hz_render_pose_snapshot_0055bfd0(
    std::uint32_t sub_iter, std::uint32_t sub_count) {
  if (sub_count != 8u || sub_iter >= 8u)
    return;
  if (network::model_frame_enabled_00551880() == 0u)
    return;
  const auto selected_idx = static_cast<std::uint32_t>(selected_server_model_0055ab00());
  if (selected_idx >= 48u)
    return;

  if (sub_iter == 0u)
    g_player_288hz_staging.pending_mask = 0u;

  const float px = cell_at<float>(0x00bf6d40u);
  const float py = cell_at<float>(0x00bf6d48u);
  const float pz = cell_at<float>(0x00bf6d50u);
  if (!std::isfinite(px) || !std::isfinite(py) || !std::isfinite(pz) ||
      (px == 0.0f && py == 0.0f && pz == 0.0f))
    return;
  const float qx = cell_at<float>(0x00bf6d58u);
  const float qy = cell_at<float>(0x00bf6d5cu);
  const float qz = cell_at<float>(0x00bf6d60u);
  const float qw = cell_at<float>(0x00bf6d64u);
  if (!std::isfinite(qx) || !std::isfinite(qy) || !std::isfinite(qz) ||
      !std::isfinite(qw) ||
      (qx * qx + qy * qy + qz * qz + qw * qw < 0.25f))
    return;

  const auto *const srv_aux_base =
      reinterpret_cast<const std::uint8_t *>(nr::physics::model_aux_records_00b32e20);
  const auto *const srv_cur = srv_aux_base + selected_idx * 0x32cu + 0x164u;

  auto &dst = g_player_288hz_staging.pending[sub_iter];
  dst.pos[0] = px;
  dst.pos[1] = py;
  dst.pos[2] = pz;
  dst.vel[0] = cell_at<float>(0x00bf6d44u);
  dst.vel[1] = cell_at<float>(0x00bf6d4cu);
  dst.vel[2] = cell_at<float>(0x00bf6d54u);
  dst.quat[0] = qx;
  dst.quat[1] = qy;
  dst.quat[2] = qz;
  dst.quat[3] = qw;
  dst.s = field_at<float>(srv_cur, 0x3cu);
  dst.d = field_at<float>(srv_cur, 0x40u);
  dst.track_z = field_at<float>(srv_cur, 0x20u);
  dst.steer = (cell_at<float>(0x00bf6d7cu) + cell_at<float>(0x00bf6d94u)) * 0.5f;
  float yaw_tmp = 0.0f;
  extract_track_frame_angles_005f74c0(&yaw_tmp, &dst.body_pitch, &dst.body_roll,
                                      srv_cur + 0x58u);
  g_player_288hz_staging.pending_mask =
      static_cast<std::uint8_t>(g_player_288hz_staging.pending_mask | (1u << sub_iter));

  if (sub_iter + 1u == sub_count && g_player_288hz_staging.pending_mask == 0xffu) {
    g_player_288hz_staging.seq.fetch_add(1u, std::memory_order_release);
    std::memcpy(g_player_288hz_staging.published, g_player_288hz_staging.pending,
                sizeof(g_player_288hz_staging.published));
    g_player_288hz_staging.car_idx = selected_idx;
    g_player_288hz_staging.valid = 1u;
    g_player_288hz_staging.seq.fetch_add(1u, std::memory_order_release);
  }
}

void __cdecl publish_replay_render_pose_snapshot_0055bfd0() {
  publish_render_pose_snapshot_impl(g_replay_render_pose_snapshot, true);
}

// Freeze all 48 car snapshots + a single rdtsc alpha once at the start of a
// foreground render frame so camera evaluation and all 48 car 3DO transforms
// sample the exact same instant (eliminating camera-vs-car relative jitter).
void __cdecl begin_render_pose_frame_0055bfd0() {
  begin_render_pose_frame_from(g_render_pose_snapshot, false);
}

void __cdecl begin_replay_render_pose_frame_0055bfd0() {
  begin_render_pose_frame_from(g_replay_render_pose_snapshot, true);
}

void __cdecl end_render_pose_frame_0055bfd0() {
  g_frozen_render_frame.active = false;
  g_frozen_render_frame.has_player_substeps = false;
  g_frozen_render_frame.player_substep_car_idx = 48u;
}

// Tear-free pose reader for foreground 3D rendering of BOTH the player car and
// AI cars: evaluates the exact 8-substep 288 Hz RK2 trajectory for the live
// player car and smooth phase-locked interpolation for AI cars and replays.
bool __cdecl sample_interpolated_car_pose_0055bfd0(
    std::uint32_t car_idx, float out_pos[3], float out_vel[3], float out_quat[4],
    float *out_s, float *out_d, float *out_track_z) {
  if (car_idx >= 48u)
    return false;
  if (g_frozen_render_frame.active) {
    const auto &snap = g_frozen_render_frame.cars[car_idx];
    if (snap.valid == 0u)
      return false;
    if (g_frozen_render_frame.has_player_substeps &&
        car_idx == g_frozen_render_frame.player_substep_car_idx) {
      interpolate_player_288hz_pose(snap, g_frozen_render_frame.player_substeps,
                                    g_frozen_render_frame.alpha, out_pos,
                                    out_vel, out_quat, out_s, out_d,
                                    out_track_z);
    } else {
      interpolate_render_car_pose(snap, g_frozen_render_frame.alpha, out_pos,
                                  out_vel, out_quat, out_s, out_d, out_track_z);
    }
    return true;
  }

  const bool is_replay =
      (game_background_phase_0055a5a0() == 1) ||
      ((nr::physics::check_default_model_00502460() & 0xff) != 0);
  const auto &src_table =
      is_replay ? g_replay_render_pose_snapshot : g_render_pose_snapshot;
  RenderCarPoseSnapshot snap{};
  PlayerSubstepPose substeps[8]{};
  std::uint64_t end_rdtsc = 0ull;
  std::uint64_t tick_cycles = 0ull;
  std::uint8_t has_substeps = 0u;
  std::uint32_t substep_car = 48u;
  bool copied = false;
  for (int attempt = 0; attempt < 64; ++attempt) {
    const std::uint32_t s1 = src_table.seq.load(std::memory_order_acquire);
    if ((s1 & 1u) != 0u) {
      YieldProcessor();
      continue;
    }
    const std::uint32_t idx =
        src_table.active_idx.load(std::memory_order_acquire) & 1u;
    const auto &src = src_table.buffers[idx];
    snap = src.cars[car_idx];
    end_rdtsc = src.end_rdtsc;
    tick_cycles = src.tick_cycles;
    has_substeps = src.has_player_substeps;
    substep_car = src.player_substep_car_idx;
    if (!is_replay && has_substeps != 0u && car_idx == substep_car) {
      std::memcpy(substeps, src.player_substeps, sizeof(substeps));
    }
    std::atomic_thread_fence(std::memory_order_acquire);
    const std::uint32_t s2 = src_table.seq.load(std::memory_order_acquire);
    if (s1 == s2) {
      copied = true;
      break;
    }
    YieldProcessor();
  }
  if (!copied || snap.valid == 0u)
    return false;

  const float alpha = compute_render_pose_alpha(end_rdtsc, tick_cycles, is_replay);
  if (!is_replay && has_substeps != 0u && car_idx == substep_car) {
    interpolate_player_288hz_pose(snap, substeps, alpha, out_pos, out_vel,
                                  out_quat, out_s, out_d, out_track_z);
  } else {
    interpolate_render_car_pose(snap, alpha, out_pos, out_vel, out_quat, out_s,
                                out_d, out_track_z);
  }
  return true;
}

// Tear-free animation reader (steering wheel, wheels, suspension Z, tach RPM,
// cockpit driver head offset & pitch/roll): uses 288 Hz substep steering/body
// angles for the live player car and smooth interpolation for AI & replays.
bool __cdecl sample_interpolated_car_anim_0055bfd0(
    std::uint32_t car_idx, float *out_steer, float *out_rpm,
    float out_wheel_z[4], float out_wheel_spin[4], float out_head_pos[3],
    float *out_head_pitch, float *out_head_roll, float *out_body_pitch,
    float *out_body_roll) {
  if (car_idx >= 48u)
    return false;
  if (g_frozen_render_frame.active) {
    const auto &snap = g_frozen_render_frame.cars[car_idx];
    if (snap.valid == 0u)
      return false;
    if (g_frozen_render_frame.has_player_substeps &&
        car_idx == g_frozen_render_frame.player_substep_car_idx) {
      interpolate_player_288hz_anim(
          snap, g_frozen_render_frame.player_substeps,
          g_frozen_render_frame.alpha, out_steer, out_rpm, out_wheel_z,
          out_wheel_spin, out_head_pos, out_head_pitch, out_head_roll,
          out_body_pitch, out_body_roll);
    } else {
      interpolate_render_car_anim(snap, g_frozen_render_frame.alpha, out_steer,
                                  out_rpm, out_wheel_z, out_wheel_spin,
                                  out_head_pos, out_head_pitch, out_head_roll,
                                  out_body_pitch, out_body_roll);
    }
    return true;
  }

  const bool is_replay =
      (game_background_phase_0055a5a0() == 1) ||
      ((nr::physics::check_default_model_00502460() & 0xff) != 0);
  const auto &src_table =
      is_replay ? g_replay_render_pose_snapshot : g_render_pose_snapshot;
  RenderCarPoseSnapshot snap{};
  PlayerSubstepPose substeps[8]{};
  std::uint64_t end_rdtsc = 0ull;
  std::uint64_t tick_cycles = 0ull;
  std::uint8_t has_substeps = 0u;
  std::uint32_t substep_car = 48u;
  bool copied = false;
  for (int attempt = 0; attempt < 64; ++attempt) {
    const std::uint32_t s1 = src_table.seq.load(std::memory_order_acquire);
    if ((s1 & 1u) != 0u) {
      YieldProcessor();
      continue;
    }
    const std::uint32_t idx =
        src_table.active_idx.load(std::memory_order_acquire) & 1u;
    const auto &src = src_table.buffers[idx];
    snap = src.cars[car_idx];
    end_rdtsc = src.end_rdtsc;
    tick_cycles = src.tick_cycles;
    has_substeps = src.has_player_substeps;
    substep_car = src.player_substep_car_idx;
    if (!is_replay && has_substeps != 0u && car_idx == substep_car) {
      std::memcpy(substeps, src.player_substeps, sizeof(substeps));
    }
    std::atomic_thread_fence(std::memory_order_acquire);
    const std::uint32_t s2 = src_table.seq.load(std::memory_order_acquire);
    if (s1 == s2) {
      copied = true;
      break;
    }
    YieldProcessor();
  }
  if (!copied || snap.valid == 0u)
    return false;

  const float alpha = compute_render_pose_alpha(end_rdtsc, tick_cycles, is_replay);
  if (!is_replay && has_substeps != 0u && car_idx == substep_car) {
    interpolate_player_288hz_anim(snap, substeps, alpha, out_steer, out_rpm,
                                  out_wheel_z, out_wheel_spin, out_head_pos,
                                  out_head_pitch, out_head_roll, out_body_pitch,
                                  out_body_roll);
  } else {
    interpolate_render_car_anim(snap, alpha, out_steer, out_rpm, out_wheel_z,
                                out_wheel_spin, out_head_pos, out_head_pitch,
                                out_head_roll, out_body_pitch, out_body_roll);
  }
  return true;
}

// Main 0055BFD0..0055C204: advances phase-four background simulation clock,
// alternate session engine, all 48 auxiliary model rows, and active model render state.
void __cdecl phase_four_provider_0055bfd0() {
  const auto rate = network::task_rate_005f7c50();
  if (rate != 0)
    cell_at<double>(0x00c067e4) += 1.0 / static_cast<double>(rate);
  const bool emit_event = (network::background_count_005f7cb0() & 0x1f) == 0;
  auto *const selected =
      server_model_interface_00562f70(static_cast<std::uint32_t>(selected_server_model_0055ab00()));
  if (cell_at<std::uint8_t>(0x00b8fac4) == 0 ||
      game_background_request_0055a5c0() == 2 || nr::physics::check_default_model_00502460() != 0 ||
      field_at<void *>(network::default_session_transition_0055a610(), 0x0c) != selected ||
      field_at<std::uint32_t>(selected, 4) == 0) {
    nr::physics::reset_track_path_status_0050d1d0();
  }

  const double bg_clock = static_cast<double>(background_session_clock_005672d0());
  const auto selector = cell_at<std::uint32_t>(0x00c067d8);
  reinterpret_cast<ServerStepEngine *>(
      main_zero_state_00761000 + (0x00e0b728u - 0x00761000u))
      ->advance_005a4cc0(selector, bg_clock,
                         main_zero_state_00761000 + (0x00c07170u - 0x00761000u));

  const auto bg_count = static_cast<std::uint32_t>(network::background_count_005f7cb0());
  const auto step_rate = cell_at<std::uint32_t>(0x00c087a0);
  for (std::uint32_t i = 0; i < 48u; ++i) {
    auto *const aux = reinterpret_cast<ServerStepAuxiliary *>(
        server_selected_auxiliary_00c087a8 + i * 0x32cu);
    aux->advance_005a0b60(bg_count, step_rate);
  }

  for (std::uint32_t i = 0; i < 48u; ++i) {
    auto *const model = server_model_interface_00562f70(i);
    if (model == nullptr || field_at<std::uint8_t>(model, 0x59a) == 0)
      continue;
    reinterpret_cast<TrackControllerState *>(model + 0x0c)->update_background_lap_0051bf10();
    const auto slot = field_at<std::uint32_t>(model, 0x5b2);
    std::uint8_t *state = nullptr;
    auto *const aux = reinterpret_cast<ServerStepAuxiliary *>(
        server_selected_auxiliary_00c087a8 + slot * 0x32cu);
    if (aux->query_state_005a13f0(&state) != 0) {
      field_at<std::uint8_t *>(model, 0x5ae) = state;
      if (field_at<std::uint32_t>(model, 4) == 0)
        network::link_client_model_00563620(model);
      network::update_recorded_model_render_005637e0(model, 0);
      if (emit_event)
        network::queue_record_controller_event_005acdd0(model + 0x1493);
    } else {
      if (field_at<std::uint32_t>(model, 4) != 0)
        network::unlink_client_model_00563730(model);
      field_at<std::uint8_t *>(model, 0x5ae) = nullptr;
    }
  }
  publish_render_pose_snapshot();

  // Stock 0055C347: process client/player collision damage events (00BF39F0),
  // wheel/suspension damage queue (00BEF3B8), controller damage delays (00BF39EC),
  // and fuel fire ignition checks (0054A2A0).
  nr::physics::process_client_damage_events_00549c40();

  // Stock 0055C380..0055C3B8: update live replay view, step all phase-four
  // background interfaces (including client_race_interface_00538b30 for live
  // session clock/timer progression), and update ambient/car audio voices.
  if ((nr::physics::check_default_model_00502460() & 0xff) == 0) {
    extern void __fastcall update_replay_view_005697e0(void *);
    update_replay_view_005697e0(network::default_session_transition_0055a610());
  }
  // Stock 0055C395..0055C3A9: gearshift audio, primary particles, 3D debris, quad/skid flush.
  menus::play_pending_gearshift_sound_005503f0();
  network::update_primary_particles_00583b30();
  network::update_debris_particles_00585b50();
  network::flush_model_render_quad_stage_005b5920();
  phase_four_provider_00539390();
  network::update_ambient_voices_00593510(0);
}

// Main 0059EF30..0059F081, 338 bytes: populates the 12-byte out-of-car info
// snapshot at 00DEEFE0 (speed, traffic status, pit flag, session flag, attention).
void __cdecl read_out_of_car_info_0059ef30(void **out_snapshot, std::uint32_t) {
  const auto phase = game_background_phase_0055a5a0();
  if (phase < 4 || phase > 5) {
    *out_snapshot = nullptr;
    return;
  }
  const auto *const cfg = background_configuration_0055a680();
  const auto mode_idx = network::selected_session_mode_index_0055a6a0();
  auto *const model =
      server_model_interface_00562f70(static_cast<std::uint32_t>(selected_server_model_0055ab00()));
  const auto kind_word = *reinterpret_cast<const std::uint16_t *>(
      cfg + static_cast<std::size_t>(mode_idx) * 8u + 0x6bu);
  cell_at<std::uint8_t>(0x00deefe9) = (kind_word == 7u) ? 1u : 0u;

  if (!network::model_frame_enabled_00551880() ||
      model == nullptr ||
      field_at<std::uint32_t>(model, 4) == 0 ||
      field_at<std::uint8_t *>(model, 0x5ae) == nullptr) {
    cell_at<std::uint32_t>(0x00deefe0) = 0;
    cell_at<std::uint32_t>(0x00deefe4) = 0;
    cell_at<std::uint8_t>(0x00deefe8) = 1;
    cell_at<std::uint8_t>(0x00deefea) = 0;
    cell_at<std::uint8_t>(0x00deefeb) = 0;
    *out_snapshot = main_zero_state_00761000 + (0x00deefe0 - 0x00761000);
    return;
  }

  const auto *const vel = reinterpret_cast<const float *>(
      field_at<std::uint8_t *>(model, 0x5ae) + 0x0c);
  const float speed = std::sqrt(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
  cell_at<float>(0x00deefe0) = speed;
  cell_at<std::uint32_t>(0x00deefe4) = (speed > 1.0f) ? 2u : 0u;
  auto *const bg_iface = background_model_interface_00538b40();
  cell_at<std::uint8_t>(0x00deefe8) =
      (bg_iface != nullptr && field_at<std::uint8_t>(bg_iface, 0x2ac) != 0) ? 1u : 0u;

  bool restricted = false;
  if (network::selected_session_kind_00567280() == 7) {
    if (network::controller_stage_thunk_005672e0() < 4 ||
        (bg_iface != nullptr && field_at<std::uint8_t>(bg_iface, 0x2ac) != 0))
      restricted = true;
  }
  cell_at<std::uint8_t>(0x00deefea) = restricted ? 0u : 1u;
  cell_at<std::uint8_t>(0x00deefeb) =
      reinterpret_cast<VehicleAuxiliaryControl *>(
          main_zero_state_00761000 + (0x00bd1130 - 0x00761000))
          ->requires_attention_00523990();
  *out_snapshot = main_zero_state_00761000 + (0x00deefe0 - 0x00761000);
}

// Main 00599A80..00599D60+: populates and rotates the current view snapshot
// buffer (00DA13F8.. / selected_current_view_row_005b9e70) when background
// simulation is active.
void __cdecl read_current_view_00599a80(void **out_snapshot, std::uint32_t) {
  const auto phase = game_background_phase_0055a5a0();
  const auto req = game_background_request_0055a5c0();
  if (mode_0056e2b0() != 0) {
    *out_snapshot = nullptr;
    return;
  }
  if (auto *const svc = reinterpret_cast<std::uint8_t *>(acquire_background_state_service_0059b7a0())) {
    if (field_at<std::uint8_t>(svc, 2) != 0) {
      *out_snapshot = nullptr;
      return;
    }
  }
  if (!background_running_005f7c90()) {
    *out_snapshot = nullptr;
    return;
  }
  const bool is_replay = nr::physics::check_default_model_00502460() != 0;
  if (phase != 1 && phase != 5 && !is_replay &&
      (phase != 4 || (req >= 1 && req <= 2))) {
    *out_snapshot = nullptr;
    return;
  }

  const std::uint64_t deadline =
      is_replay ? network::recorded_deadline_005aa900() : game_wake_0055a640();
  const std::uint32_t tick =
      is_replay ? network::recorded_tick_005aa6a0()
                : static_cast<std::uint32_t>(network::background_count_005f7cb0());
  auto *const trans = is_replay
                          ? static_cast<void *>(network::recording_transition_00503470())
                          : static_cast<void *>(network::default_session_transition_0055a610());

  std::uint8_t header[23]{};
  const auto track_key = static_cast<std::uint32_t>(background_track_key_0055a6f0());
  const std::uint32_t cam_mode = field_at<std::uint32_t>(trans, 4);
  auto *const focus = field_at<std::uint8_t *>(trans, 0x0c);
  const std::uint32_t focus_slot =
      focus ? field_at<std::uint32_t>(focus, 0x5b2) : 0xffffffffu;
  std::memcpy(header + 0x00, &track_key, 4);
  std::memcpy(header + 0x04, &phase, 4);
  std::memcpy(header + 0x08, &req, 4);
  std::memcpy(header + 0x0c, &cam_mode, 4);
  std::memcpy(header + 0x10, &focus_slot, 4);
  header[0x14] = background_view_snapshot_ready_0056b710(trans);
  header[0x15] = is_replay ? 1u : 0u;
  float replay_mult = 0.0f;
  if (is_replay) {
    const auto spd = cell_at<std::int32_t>(0x00b8e5aa);
    const auto recip = cell_at<std::uint8_t>(0x00b8e5ae);
    if (spd != 0)
      replay_mult = recip ? (1.0f / static_cast<float>(spd)) : static_cast<float>(spd);
  }
  header[0x16] = is_replay
                     ? static_cast<std::uint8_t>(classify_playback_scalar_0059a900(replay_mult))
                     : 0u;

  auto *cur_row = reinterpret_cast<std::uint8_t *>(
      const_cast<current_view_rate::Row *>(selected_current_view_row_005b9e70()));
  const auto cur_lo = field_at<std::uint32_t>(cur_row, 0);
  const auto cur_hi = field_at<std::uint32_t>(cur_row, 4);
  const bool same =
      (cur_lo == static_cast<std::uint32_t>(deadline & 0xffffffffu)) &&
      (cur_hi == static_cast<std::uint32_t>(deadline >> 32u)) &&
      std::memcmp(header, cur_row + 0x10, 23) == 0;
  if (!same) {
    rotate_current_view_005b9eb0();
    cur_row = reinterpret_cast<std::uint8_t *>(
        const_cast<current_view_rate::Row *>(selected_current_view_row_005b9e70()));
    std::memcpy(cur_row + 0x10, header, 23);
    field_at<std::uint32_t>(cur_row, 0) = static_cast<std::uint32_t>(deadline & 0xffffffffu);
    field_at<std::uint32_t>(cur_row, 4) = static_cast<std::uint32_t>(deadline >> 32u);
    field_at<std::uint32_t>(cur_row, 8) = tick;
    field_at<std::uint32_t>(cur_row, 0x0c) = *reinterpret_cast<std::uint32_t *>(out_snapshot);

    cell_at<std::uint32_t>(0x00da13fd) = cell_at<std::uint32_t>(0x00c72158);
    cell_at<std::uint32_t>(0x00da1401) = cell_at<std::uint32_t>(0x00c7215c);
    cell_at<std::uint32_t>(0x00da13f9) = cell_at<std::uint32_t>(0x00c72160);
    auto *const view_rec = main_zero_state_00761000 + (0x00c72168u - 0x00761000u);
    cell_at<void *>(0x00da1405) = view_rec;

    auto *const lock_a = main_zero_state_00761000 + (0x00e0b7e4u - 0x00761000u);
    network::lock_protected_005f5890(lock_a);
    const auto *const pa0 = cell_at<const std::uint32_t *>(0x00e0b7d8);
    const auto *const pa1 = cell_at<const std::uint32_t *>(0x00e0b7e0);
    const std::uint32_t val_a = (pa0 && pa1) ? (*pa0 ^ *pa1) : 0u;
    network::unlock_protected_005f58a0(lock_a);
    field_at<std::uint32_t>(view_rec, 0x10) = val_a;

    auto *const lock_b = main_zero_state_00761000 + (0x00e0b7b8u - 0x00761000u);
    network::lock_protected_005f5890(lock_b);
    const auto *const pb0 = cell_at<const std::uint32_t *>(0x00e0b7ac);
    const auto *const pb1 = cell_at<const std::uint32_t *>(0x00e0b7b4);
    const std::uint32_t val_b = (pb0 && pb1) ? (*pb0 ^ *pb1) : 0u;
    network::unlock_protected_005f58a0(lock_b);
    field_at<std::uint32_t>(view_rec, 0x24) = val_b;

    if (!is_replay) {
      cell_at<std::uint8_t>(0x00da13f8) = 1;
      const auto group_count = nr::physics::track_model_group_count_0040ecf0();
      for (std::int32_t i = 0; i < group_count; ++i) {
        copy_live_shared_stage_row_005249e0(
            main_zero_state_00761000 + (0x00da1a74u - 0x00761000u) + static_cast<std::uint32_t>(i) * 0x34u,
            static_cast<std::uint32_t>(i));
      }
      const auto sel = selected_server_model_0055ab00();
      for (std::int32_t i = 0; i < 48; ++i) {
        if (i != sel) {
          copy_live_model_stage_row_00524a10(
              main_zero_state_00761000 + (0x00da1cb0u - 0x00761000u) + static_cast<std::uint32_t>(i) * 0x34u,
              static_cast<std::uint32_t>(i), 10);
        }
      }
    }
  }
  *out_snapshot = cur_row;
}

// Main 004888F0..0048891C, 45 bytes: loads players\<lastPlayer>\player.ini
// (group 20) and controls.cfg (0043F1C0), checks player profile and controls
// readiness, applies startup graphics, control assists, and audio options
// (matching stock 00444BB0 -> 00444FA3..00444FAD / server_player_profile_load),
// and returns the foreground window state object at 008C5BD0.
void __cdecl apply_player_graphics_00441e50();
std::uint32_t __cdecl apply_control_assists_00443180();
std::int32_t __cdecl load_player_controls_0043f1c0();

void *__cdecl foreground_window_004888f0() {
  static volatile std::uint8_t player_profile_missing_0073b6aa = 1;
  static volatile std::uint8_t player_controls_missing_0073b6ab = 1;

  const char *const home = ::fileGetHomeDir();
  bool loaded_player = false;
  if (home && home[0] != '\0') {
    if (selected_player_profile_0073b6b0[0] == '\0' &&
        static_cast<int>(::fileChDir(home)) != 0 &&
        static_cast<int>(::fileChDir("players")) != 0) {
      char found_dir[260] = {};
      if (static_cast<int>(::fileFindFirstDir(found_dir, "*")) != 0) {
        do {
          if (found_dir[0] != '\0' && found_dir[0] != '.') {
            if (static_cast<int>(::fileChDir(found_dir)) != 0) {
              const bool has_ini = ::fileExists("player.ini");
              ::fileChDir("..");
              if (has_ini) {
                std::strncpy(selected_player_profile_0073b6b0, found_dir, 0x404u);
                selected_player_profile_0073b6b0[0x404u] = '\0';
                break;
              }
            }
          }
        } while (static_cast<int>(::fileFindNextDir(found_dir)) != 0);
        ::fileFindDone();
      }
      ::fileChDir(home);
    }

    if (selected_player_profile_0073b6b0[0] != '\0' &&
        static_cast<int>(::fileChDir(home)) != 0 &&
        static_cast<int>(::fileChDir("players")) != 0 &&
        static_cast<int>(::fileChDir(selected_player_profile_0073b6b0)) != 0) {
      loaded_player = (static_cast<int>(::ProfileManager::Load(20, "player.ini")) != 0);
      ::fileChDir(home);
    }
  }

  load_player_controls_0043f1c0();
  player_profile_missing_0073b6aa = loaded_player ? 0u : 1u;
  player_controls_missing_0073b6ab = session_ready_0043f840() ? 0u : 1u;
  apply_player_graphics_00441e50();
  apply_control_assists_00443180();
  nr2003::menus::apply_audio_options_00443fc0();
  return main_zero_state_00761000 + (0x008c5bd0 - 0x00761000);
}

// Main 00541A30..00542652: StageLapRecorder::record_car_00541a30 — updates lap
// progress, remaining laps, pit stall lap offset, fuel/tire projections, and sample totals.
struct StageLapRecorder {
  void __thiscall record_car_00541a30(std::uint8_t *car);
};

void __thiscall StageLapRecorder::record_car_00541a30(std::uint8_t *car) {
  auto &countdown = field_at<std::int32_t>(car, 0x1fba);
  const auto prev = countdown;
  countdown = prev - 1;
  if (prev > 0)
    return;
  const float track_pos = field_at<float>(car, 0x186a);
  if (track_pos < 0.0f || field_at<std::uint8_t>(car, 0x1fb8) != 0) {
    countdown = 1;
    return;
  }

  auto *const self = reinterpret_cast<std::uint8_t *>(this);
  const auto car_slot = field_at<std::int32_t>(car, 0x5b2);
  auto *const iface = nr::physics::model_interface_00538ab0();
  // NR2003.exe 00541AD3 / 00541B25: model_interface->vtable[0x30] takes zero
  // stack arguments (ret 0); the preceding push in stock code is for 005443C0.
  using GetLapRecFn = void *(__thiscall *)(void *);
  auto *const vt = *reinterpret_cast<void **const *>(iface);

  auto *const lap_rec = reinterpret_cast<GetLapRecFn>(vt[0x30 / 4])(iface);
  const auto completed = reinterpret_cast<nr::physics::ModelLapRecords *>(lap_rec)->lap_count_005443c0(car_slot);
  const double track_len = static_cast<double>(nr::physics::track_length_00516e1a());
  const double frac = (track_len != 0.0) ? (static_cast<double>(track_pos) / track_len) : 0.0;
  double total_laps = static_cast<double>(completed) + frac;
  if (total_laps < 0.0)
    total_laps = 0.0;
  field_at<double>(self, 0x00) = total_laps;

  std::uint32_t scratch_lap = 0;
  auto *const leader_rec = reinterpret_cast<GetLapRecFn>(vt[0x30 / 4])(iface);
  const auto leader_laps = static_cast<std::int32_t>(
      nr::physics::read_model_lap_value_005443e0(leader_rec, nullptr, &scratch_lap));
  const auto session_laps = server_session_laps_00509a00();
  field_at<double>(self, 0x08) = static_cast<double>(session_laps - leader_laps) - frac;

  const auto pit_idx = field_at<std::int32_t>(car, 0x1397);
  auto *const pit_map = reinterpret_cast<nr::physics::PitLaneMap *>(
      main_zero_state_00761000 + (0x00bdbd98u - 0x00761000u));
  const float *const pit_entry = pit_map->entry_00536280(pit_idx);
  const double pit_lap_frac =
      (pit_entry != nullptr && track_len != 0.0) ? (static_cast<double>(*pit_entry) / track_len) : 0.0;
  field_at<double>(self, 0x70) = pit_lap_frac;
  field_at<double>(self, 0x78) = std::floor(total_laps + 1.0 - pit_lap_frac) + pit_lap_frac;

  auto *const fuel_cfg = field_at<std::uint8_t *>(car, 0x58a);
  if (fuel_cfg != nullptr && field_at<float>(fuel_cfg, 0x24) != 0.0f) {
    field_at<double>(self, 0x60) =
        (1.0 / static_cast<double>(field_at<float>(fuel_cfg, 0x24))) *
        static_cast<double>(field_at<float>(car, 0x21e0));
  }

  using GetDamageFn = void *(__thiscall *)(void *);
  auto *const dmg = reinterpret_cast<GetDamageFn>((*reinterpret_cast<void **const *>(car))[1])(car);
  const std::uint16_t dmg_bits = dmg ? (field_at<std::uint16_t>(dmg, 2) & 0x0fffu) : 0u;
  double wear_sum = 0.0;
  for (std::uint32_t w = 0; w < 4u; ++w) {
    wear_sum += static_cast<double>(field_at<float>(car, 0x1cceu + w * 4u));
    field_at<double>(self, 0x18u + w * 8u) =
        (((dmg_bits >> (w * 2u)) & 3u) != 0) ? 20.0 : 0.0;
  }
  double tire_rate = static_cast<double>(field_at<float>(car, 0x21e4)) * wear_sum * 0.25;
  if (tire_rate < 1e-4)
    tire_rate = 1e-4;
  field_at<double>(self, 0x10) = tire_rate;

  double fuel_rate = 1e-4;
  if (fuel_cfg != nullptr && field_at<float>(fuel_cfg, 0x24) != 0.0f) {
    fuel_rate = (static_cast<double>(field_at<float>(car, 0x54c)) /
                 static_cast<double>(field_at<float>(fuel_cfg, 0x24))) *
                static_cast<double>(field_at<float>(car, 0x21e0));
    if (fuel_rate < 1e-4)
      fuel_rate = 1e-4;
  }
  field_at<double>(self, 0x38) = fuel_rate;

  const double limiting_rate = (tire_rate > fuel_rate) ? tire_rate : fuel_rate;
  field_at<double>(self, 0x68) = (1.0 / limiting_rate) - 0.5;

  auto *const sampler = reinterpret_cast<VehicleAuxiliarySwitches *>(car + 0x733);
  sampler->refresh_samples_00521000();
  field_at<double>(self, 0x58) = static_cast<double>(sampler->sum_switch_value_loss_00520fb0());
  field_at<double>(self, 0x48) = static_cast<double>(sampler->current_total_00521140());
  field_at<double>(self, 0x50) = static_cast<double>(sampler->activity_total_00521150());
}

namespace {
// Main 005BB5F0..005BC0C4: recovered task-update callback wrappers.
void __cdecl cb_005bb5f0(std::uint32_t payload) {
  auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  float rate = 0.0f;
  std::memcpy(&rate, p, 4);
  network::change_recording_playback_005024a0(rate, p[4], 0);
}
void __cdecl cb_005bb610(std::uint32_t) { network::slow_replay_005029a0(); }
void __cdecl cb_005bb620(std::uint32_t) { network::set_recording_mode_00502b50(0); }
void __cdecl cb_005bb630(std::uint32_t) { network::accelerate_replay_forward_00502a50(); }
void __cdecl cb_005bb640(std::uint32_t) { network::accelerate_replay_reverse_00502ad0(); }
void __cdecl cb_005bb650(std::uint32_t) { network::step_replay_forward_00502870(0); }
void __cdecl cb_005bb660(std::uint32_t) { network::step_replay_reverse_00502900(0); }
void __cdecl cb_005bb690(std::uint32_t) { network::seek_next_replay_lap_00502d00(0); }
void __cdecl cb_005bb6a0(std::uint32_t) { network::seek_previous_replay_lap_00502d50(0); }
void __cdecl cb_005bb6d0(std::uint32_t) { network::seek_replay_incident_forward_00504f40(); }
void __cdecl cb_005bb6e0(std::uint32_t) { network::seek_replay_incident_backward_00504f60(); }
void __cdecl cb_005bb6f0(std::uint32_t) { network::seek_next_replay_checkpoint_00502dc0(0); }
void __cdecl cb_005bb700(std::uint32_t) { network::seek_previous_replay_checkpoint_00502ec0(0); }
void __cdecl cb_005bb710(std::uint32_t payload) {
  const auto target = *reinterpret_cast<const std::int32_t *>(payload);
  network::seek_replay_checkpoint_at_00502fb0(target, 0);
}
// Stock NR2003.exe 005BBAC0..005BBB00 (slot 050): set active camera kind on
// recording_transition_00503470 (replay, 0.2f blend) or default_session_transition_0055a610 (live, 0.0f).
void __cdecl cb_005bbac0(std::uint32_t payload) {
  (void)game_background_phase_0055a5a0();
  const auto cam = *reinterpret_cast<const std::uint32_t *>(payload);
  if (nr::physics::check_default_model_00502460() != 0) {
    network::recording_transition_00503470()->set_linked_00568d10(cam, 0, 0.2f);
  } else {
    network::default_session_transition_0055a610()->set_linked_00568d10(cam, 0, 0.0f);
  }
}
// Stock NR2003.exe 005BBBD0..005BBC4A (slot 053): set focused car model on
// recording_transition_00503470 (replay) or default_session_transition_0055a610 (live).
void __cdecl cb_005bbbd0(std::uint32_t payload) {
  (void)game_background_phase_0055a5a0();
  const auto idx = *reinterpret_cast<const std::uint32_t *>(payload);
  if (nr::physics::check_default_model_00502460() != 0) {
    void *const model = (idx == 0xffffffffu) ? nullptr : network::recorded_model_at_005aa360(idx);
    auto *const tr = network::recording_transition_00503470();
    tr->set_00568e20(field_at<std::uint32_t>(tr, 4), 0, 0.0f, model);
  } else {
    void *const model = (idx == 0xffffffffu) ? nullptr : server_model_interface_00562f70(idx);
    auto *const tr = network::default_session_transition_0055a610();
    tr->set_00568e20(field_at<std::uint32_t>(tr, 4), 0, 0.0f, model);
  }
}
// Stock NR2003.exe 005BBC50..005BBE32 (slot 054): advance focused car model on
// recording_transition_00503470 (replay) or default_session_transition_0055a610 (live).
void __cdecl cb_005bbc50(std::uint32_t) {
  (void)game_background_phase_0055a5a0();
  if (nr::physics::check_default_model_00502460() != 0) {
    auto *const tr = network::recording_transition_00503470();
    auto *const cur = field_at<std::uint8_t *>(tr, 0x0c);
    if (cur != nullptr && field_at<std::uintptr_t>(cur, 4) != 0) {
      auto *const next = reinterpret_cast<void *>(field_at<std::uintptr_t>(cur, 4) - 4u);
      tr->set_00568e20(field_at<std::uint32_t>(tr, 4), 0, 0.0f, next);
      return;
    }
    std::uint32_t sel = static_cast<std::uint32_t>(selected_server_model_0055ab00());
    auto *mdl = reinterpret_cast<std::uint8_t *>(network::recorded_model_at_005aa360(sel));
    if (mdl == nullptr || field_at<std::uintptr_t>(mdl, 4) == 0) {
      for (std::uint32_t i = 0; i < 48u; ++i) {
        auto *const cand = reinterpret_cast<std::uint8_t *>(network::recorded_model_at_005aa360(i));
        if (cand != nullptr && field_at<std::uintptr_t>(cand, 4) != 0) {
          sel = field_at<std::uint32_t>(cand, 0x5b2);
          break;
        }
      }
    }
    tr->set_00568e20(field_at<std::uint32_t>(tr, 4), 0, 0.0f, network::recorded_model_at_005aa360(sel));
  } else {
    auto *const tr = network::default_session_transition_0055a610();
    auto *const cur = field_at<std::uint8_t *>(tr, 0x0c);
    if (cur != nullptr && field_at<std::uintptr_t>(cur, 4) != 0) {
      auto *const next = reinterpret_cast<void *>(field_at<std::uintptr_t>(cur, 4) - 4u);
      tr->set_00568e20(field_at<std::uint32_t>(tr, 4), 0, 0.0f, next);
      return;
    }
    std::uint32_t sel = static_cast<std::uint32_t>(selected_server_model_0055ab00());
    auto *mdl = server_model_interface_00562f70(sel);
    if (mdl == nullptr || field_at<std::uintptr_t>(mdl, 4) == 0) {
      for (std::uint32_t i = 0; i < 48u; ++i) {
        auto *const cand = server_model_interface_00562f70(i);
        if (cand != nullptr && field_at<std::uintptr_t>(cand, 4) != 0) {
          sel = field_at<std::uint32_t>(cand, 0x5b2);
          break;
        }
      }
    }
    tr->set_00568e20(field_at<std::uint32_t>(tr, 4), 0, 0.0f, server_model_interface_00562f70(sel));
  }
}
// Stock NR2003.exe 005BBE40..005BC022 (slot 055): retreat focused car model on
// recording_transition_00503470 (replay) or default_session_transition_0055a610 (live).
void __cdecl cb_005bbe40(std::uint32_t) {
  (void)game_background_phase_0055a5a0();
  if (nr::physics::check_default_model_00502460() != 0) {
    auto *const tr = network::recording_transition_00503470();
    auto *const cur = field_at<std::uint8_t *>(tr, 0x0c);
    if (cur != nullptr && field_at<std::uintptr_t>(cur, 4) != 0) {
      const auto prev_link = field_at<std::uintptr_t>(cur, 8);
      void *const prev = prev_link ? reinterpret_cast<void *>(prev_link - 4u) : nullptr;
      tr->set_00568e20(field_at<std::uint32_t>(tr, 4), 0, 0.0f, prev);
      return;
    }
    std::uint32_t sel = static_cast<std::uint32_t>(selected_server_model_0055ab00());
    auto *mdl = reinterpret_cast<std::uint8_t *>(network::recorded_model_at_005aa360(sel));
    if (mdl == nullptr || field_at<std::uintptr_t>(mdl, 4) == 0) {
      for (std::uint32_t i = 0; i < 48u; ++i) {
        auto *const cand = reinterpret_cast<std::uint8_t *>(network::recorded_model_at_005aa360(i));
        if (cand != nullptr && field_at<std::uintptr_t>(cand, 4) != 0) {
          sel = field_at<std::uint32_t>(cand, 0x5b2);
          break;
        }
      }
    }
    tr->set_00568e20(field_at<std::uint32_t>(tr, 4), 0, 0.0f, network::recorded_model_at_005aa360(sel));
  } else {
    auto *const tr = network::default_session_transition_0055a610();
    auto *const cur = field_at<std::uint8_t *>(tr, 0x0c);
    if (cur != nullptr && field_at<std::uintptr_t>(cur, 4) != 0) {
      const auto prev_link = field_at<std::uintptr_t>(cur, 8);
      void *const prev = prev_link ? reinterpret_cast<void *>(prev_link - 4u) : nullptr;
      tr->set_00568e20(field_at<std::uint32_t>(tr, 4), 0, 0.0f, prev);
      return;
    }
    std::uint32_t sel = static_cast<std::uint32_t>(selected_server_model_0055ab00());
    auto *mdl = server_model_interface_00562f70(sel);
    if (mdl == nullptr || field_at<std::uintptr_t>(mdl, 4) == 0) {
      for (std::uint32_t i = 0; i < 48u; ++i) {
        auto *const cand = server_model_interface_00562f70(i);
        if (cand != nullptr && field_at<std::uintptr_t>(cand, 4) != 0) {
          sel = field_at<std::uint32_t>(cand, 0x5b2);
          break;
        }
      }
    }
    tr->set_00568e20(field_at<std::uint32_t>(tr, 4), 0, 0.0f, server_model_interface_00562f70(sel));
  }
}
void __cdecl cb_005badb0(std::uint32_t payload) {
  network::activate_client_session_005badb0(reinterpret_cast<void *>(payload));
}
void __cdecl cb_005bae70(std::uint32_t payload) {
  network::submit_client_activation_005bae70(reinterpret_cast<const void *>(payload));
}
void __cdecl cb_005bae90(std::uint32_t payload) {
  network::close_client_activation_005bae90(reinterpret_cast<void *>(payload));
}
void __cdecl cb_005baea0(std::uint32_t) { network::activate_discovery_adapters_005baea0(); }
void __cdecl cb_005baf20(std::uint32_t) { network::stop_activation_discovery_005baf20(); }

// Main 0074C9A4 (FFB strength), 0074C980 (shift_delay) & 0074C974 (transmission mode)
// are defined in game_server_session_step.cpp.

// Slots 67..76: force feedback & steering/assist parameter setters (00550290..00550380, 005500c0, 00550110).
void __cdecl cb_005bb020(std::uint32_t payload) {
  steering_ffb_scalar_0074c9a4 = *reinterpret_cast<const std::uint32_t *>(payload);
}
void __cdecl cb_005bb030(std::uint32_t payload) {
  cell_at<std::uint32_t>(0x00bf6f24) = *reinterpret_cast<const std::uint32_t *>(payload);
}
void __cdecl cb_005bb040(std::uint32_t payload) {
  cell_at<std::uint32_t>(0x00bf6f20) = *reinterpret_cast<const std::uint32_t *>(payload);
}
void __cdecl cb_005bb050(std::uint32_t payload) {
  const auto val = *reinterpret_cast<const std::uint32_t *>(payload);
  if (val == 0) {
    steering_ffb_scalar_0074c980 = 0x3df5c28fu; // 0.12f (stock 00550340)
    steering_ffb_mode_0074c974 = 0;
  } else {
    steering_ffb_scalar_0074c980 =
        (cell_at<std::uint32_t>(0x00bf6f0c) == 0u) ? 0x3db851ecu : 0x3d3851ecu; // 0.09f / 0.045f
    steering_ffb_mode_0074c974 = val;
  }
}
void __cdecl cb_005bb060(std::uint32_t payload) {
  const auto val = *reinterpret_cast<const std::uint32_t *>(payload);
  if (val <= 2u)
    cell_at<std::uint32_t>(0x00bf6f0c) = val;
  if (steering_ffb_mode_0074c974 == 0u) {
    steering_ffb_scalar_0074c980 = 0x3df5c28fu; // 0.12f (stock 00550380)
  } else {
    steering_ffb_scalar_0074c980 =
        (cell_at<std::uint32_t>(0x00bf6f0c) == 0u) ? 0x3db851ecu : 0x3d3851ecu; // 0.09f / 0.045f
  }
}
void __cdecl cb_005bb070(std::uint32_t payload) {
  const float val = *reinterpret_cast<const float *>(payload);
  cell_at<float>(0x00bf6f00) = (val < 0.0f) ? 0.0f : ((val > 1.0f) ? 1.0f : val);
}
void __cdecl cb_005bb080(std::uint32_t payload) {
  const float v = *reinterpret_cast<const float *>(payload) * 0.01f;
  cell_at<float>(0x00bf6f30) = (v > 0.0f) ? v : 0.0f;
}
void __cdecl cb_005bb0a0(std::uint32_t payload) {
  const float v = *reinterpret_cast<const float *>(payload) * 0.01f;
  cell_at<float>(0x00bf6f34) = (v > 0.0f) ? v : 0.0f;
}
void __cdecl cb_005bb0c0(std::uint32_t payload) {
  const float v = *reinterpret_cast<const float *>(payload) * 0.01f;
  cell_at<float>(0x00bf6f38) = (v > 0.0f) ? v : 0.0f;
}
void __cdecl cb_005bb0e0(std::uint32_t payload) {
  low_speed_steering_ratio_enabled_0074c9a0 = *reinterpret_cast<const std::uint8_t *>(payload);
}

void place_selected_vehicle_005512f0(float s, float d, float yaw_offset);
bool lookup_track_spawn_pose(std::uint32_t slot, bool race_mode, float &out_s, float &out_d, float &out_yaw);

// Offline local-host pit/tow reset helper: places the player car at its pit stall
// and clears record-controller pending phase flags so RETURN TO PIT / CALL TOW TRUCK
// can be invoked cleanly without waiting on unrecovered server-side 0041AE20/0041AE40.
static void offline_return_selected_to_pit(std::uint8_t *bg) {
  auto *const ctx = cell_at<std::uint8_t *>(0x00c08194);
  if (ctx == nullptr || network::context_mode_005c2d20(ctx) != 1)
    return;
  const auto sel = static_cast<std::uint32_t>(selected_server_model_0055ab00());
  float s = 0.0f, d = 0.0f, yaw = 0.0f;
  if (!lookup_track_spawn_pose(sel, false, s, d, yaw))
    lookup_track_spawn_pose(sel, true, s, d, yaw);
  place_selected_vehicle_005512f0(s, d, yaw);
  field_at<std::uint32_t>(bg, 0x438) = 0;
  field_at<std::uint8_t>(bg, 0x43c) = 0;
  field_at<std::uint8_t>(bg, 0x43d) = 0;
}

void __cdecl cb_005bb180(std::uint32_t) {
  auto *const bg = static_cast<std::uint8_t *>(server_background_interface_00538b20());
  using Fn = void(__thiscall *)(void *);
  reinterpret_cast<Fn>((*reinterpret_cast<void **const *>(bg))[0x38 / 4])(bg);
  offline_return_selected_to_pit(bg);
}
void __cdecl cb_005bb190(std::uint32_t) {
  auto *const bg = static_cast<std::uint8_t *>(server_background_interface_00538b20());
  using Fn = void(__thiscall *)(void *);
  reinterpret_cast<Fn>((*reinterpret_cast<void **const *>(bg))[0x3c / 4])(bg);
  offline_return_selected_to_pit(bg);
}
void __cdecl cb_005bb1c0(std::uint32_t payload) {
  network::submit_client_report_005bb1c0(reinterpret_cast<const void *>(payload));
}
void __cdecl cb_005bb1e0(std::uint32_t payload) {
  network::submit_client_external_005bb1e0(reinterpret_cast<const void *>(payload));
}
void __cdecl cb_005bb220(std::uint32_t payload) {
  network::submit_client_phase_step_005bb220(reinterpret_cast<const void *>(payload));
}
void __cdecl cb_005bb240(std::uint32_t payload) {
  network::submit_client_phase_select_005bb240(reinterpret_cast<const void *>(payload));
}
void __cdecl cb_005bb260(std::uint32_t) { network::submit_client_close_request_005bb260(); }
void __cdecl cb_005bb280(std::uint32_t);
void place_selected_vehicle_005512f0(float s, float d, float yaw_offset);
bool lookup_track_spawn_pose(std::uint32_t slot, bool race_mode, float &out_s, float &out_d, float &out_yaw);
void place_ai_vehicle_at_track_pose(std::uint32_t slot, float s, float d, float yaw_offset);

void __cdecl cb_005bc030(std::uint32_t) {
  network::submit_context_transfer_005c38b0(cell_at<std::uint8_t *>(0x00c08194), 7, 0, nullptr);
}
void __cdecl cb_005bc050(std::uint32_t) {
  network::submit_context_transfer_005c38b0(cell_at<std::uint8_t *>(0x00c08194), 8, 0, nullptr);
}
void __cdecl cb_005bc070(std::uint32_t) {
  if (game_background_request_0055a5c0() == 1)
    return;
  if (network::submit_context_transfer_005c38b0(cell_at<std::uint8_t *>(0x00c08194), 9, 0, nullptr) != 0 &&
      game_background_request_0055a5c0() == 3) {
    network::deactivate_recording_session_005bb2f0();
  }
}
void __cdecl cb_005bc0b0(std::uint32_t) {
  network::submit_context_transfer_005c38b0(cell_at<std::uint8_t *>(0x00c08194), 10, 0, nullptr);
}
void __cdecl cb_005bc0f0(std::uint32_t payload) {
  prepare_background_transfer_005bc0f0(reinterpret_cast<void *>(payload));
}
void __cdecl cb_005bb380(std::uint32_t payload) {
  network::submit_client_kind_0d_005bb380(reinterpret_cast<const void *>(payload));
}
void __cdecl cb_005bb3a0(std::uint32_t payload) {
  network::submit_client_kind_02_005bb3a0(reinterpret_cast<const void *>(payload));
}
void __cdecl cb_005bb3c0(std::uint32_t payload) {
  network::submit_client_kind_05_005bb3c0(reinterpret_cast<const void *>(payload));
}
void __cdecl cb_005bb3e0(std::uint32_t payload) {
  if (game_background_bind_queue_0074daf8 != nullptr)
    game_background_bind_queue_0074daf8(1, reinterpret_cast<void *>(payload));
}
void __cdecl cb_005bb400(std::uint32_t payload) {
  if (game_background_bind_queue_0074daf8 != nullptr)
    game_background_bind_queue_0074daf8(3, reinterpret_cast<void *>(payload));
}
void __cdecl cb_005bb420(std::uint32_t payload) {
  network::submit_client_timed_text_005bb420(reinterpret_cast<const void *>(payload));
}
void __cdecl cb_005bb530(std::uint32_t payload) {
  network::submit_client_local_text_005bb530(reinterpret_cast<const void *>(payload));
}
void __cdecl cb_005bb2f0(std::uint32_t) { network::deactivate_recording_session_005bb2f0(); }
void __cdecl cb_005bb340(std::uint32_t) {
  auto *const bg = server_background_interface_00538b20();
  using Fn = void(__thiscall *)(void *);
  reinterpret_cast<Fn>((*reinterpret_cast<void **const *>(bg))[0x34 / 4])(bg);
}

// ---- Replay editing, playback, camera, input, and session helpers for the 57 remaining task callbacks ----

inline void wait_replay_editor_idle() {
  cell_at<std::uint8_t>(0x00b71de8) = 0;
  while (cell_at<volatile std::uint8_t>(0x00b71de9) != 0)
    background_sleep_005f7f90();
}

// Main 00501CF0: remaining bytes available in the active replay tape buffer.
std::uint32_t replay_buffer_free_bytes_00501cf0() {
  const auto wr = cell_at<std::uint32_t>(0x00b8e596);
  const auto scratch_lo = reinterpret_cast<std::uintptr_t>(
      main_zero_state_00761000 + (0x00b715d0u - 0x00761000u));
  const auto scratch_hi = reinterpret_cast<std::uintptr_t>(
      main_zero_state_00761000 + (0x00b71dd0u - 0x00761000u));
  if (wr >= scratch_lo && wr < scratch_hi)
    return static_cast<std::uint32_t>(scratch_hi - wr);
  return cell_at<std::uint32_t>(0x00b70db4) - wr + cell_at<std::uint32_t>(0x00b70db0);
}

// Main 00508050: iterates active replay effect slots in [00B85102..00B85302) (stride 0x10).
bool next_active_effect_slot_00508050(std::uint32_t *cursor) {
  const auto base = reinterpret_cast<std::uintptr_t>(
      main_zero_state_00761000 + (0x00b85102u - 0x00761000u));
  const auto end = reinterpret_cast<std::uintptr_t>(
      main_zero_state_00761000 + (0x00b85302u - 0x00761000u));
  auto cur = static_cast<std::uintptr_t>(*cursor);
  cur = (cur == 0) ? base : (cur + 0x10u);
  while (cur < end) {
    *cursor = static_cast<std::uint32_t>(cur);
    if (*reinterpret_cast<const std::uint32_t *>(cur + 4) != 0)
      return true;
    cur += 0x10u;
  }
  *cursor = 0;
  return false;
}

// Main 005086B0: iterates replay resource linked list rooted at [00B725F2] (next at +0x10).
bool next_replay_resource_005086b0(std::uint32_t *cursor) {
  auto *node = reinterpret_cast<std::uint8_t *>(*cursor);
  node = (node == nullptr) ? cell_at<std::uint8_t *>(0x00b725f2)
                           : field_at<std::uint8_t *>(node, 0x10);
  *cursor = nr::platform::ptr_to_u32(node);
  return node != nullptr;
}

// Main 00507FB0: shifts active effect pointers within [lo, hi) by delta.
void shift_active_effects_00507fb0(std::uint32_t lo, std::uint32_t hi, std::int32_t delta) {
  std::uint32_t cur = 0;
  while (next_active_effect_slot_00508050(&cur)) {
    auto *const p = reinterpret_cast<std::uint32_t *>(cur);
    if (p[0] >= lo && p[0] < hi)
      p[0] = static_cast<std::uint32_t>(static_cast<std::int32_t>(p[0]) + delta);
    if (p[1] >= lo && p[1] < hi)
      p[1] = static_cast<std::uint32_t>(static_cast<std::int32_t>(p[1]) + delta);
  }
}

// Main 00508640: shifts replay resource pointers within [lo, hi) by delta.
void shift_replay_resources_00508640(std::uint32_t lo, std::uint32_t hi, std::int32_t delta) {
  std::uint32_t cur = 0;
  while (next_replay_resource_005086b0(&cur)) {
    auto *const p = reinterpret_cast<std::uint32_t *>(cur);
    if (p[0] >= lo && p[0] < hi)
      p[0] = static_cast<std::uint32_t>(static_cast<std::int32_t>(p[0]) + delta);
    if (p[1] >= lo && p[1] < hi)
      p[1] = static_cast<std::uint32_t>(static_cast<std::int32_t>(p[1]) + delta);
  }
}

// Main 00506310: returns replay resource directory string (00B71DEA if flag!=0 else 00B721EE).
const char *replay_resource_dir_00506310(std::uint8_t is_stamp) {
  return reinterpret_cast<const char *>(
      main_zero_state_00761000 + ((is_stamp ? 0x00b71deau : 0x00b721eeu) - 0x00761000u));
}

// Main 00508700: looks up embedded replay resource record by name in [00B73DFE] (stride 0x113).
std::uint8_t *find_embedded_resource_00508700(const char *name) {
  const auto count = cell_at<std::int32_t>(0x00b850fe);
  auto *entry = main_zero_state_00761000 + (0x00b73dfeu - 0x00761000u);
  for (std::int32_t i = 0; i < count; ++i, entry += 0x113u) {
    if (compare_strings_006c6530(name, reinterpret_cast<const char *>(entry)) == 0)
      return entry;
  }
  return nullptr;
}

// Main 00508270 / 00508220: foreground stamp bitmap loader for replay effect 0x13.
void __cdecl replay_load_stamp_fg_00508270(void *out_ptr, void *arg_ptr) {
  auto *const out = reinterpret_cast<std::uint32_t *>(out_ptr);
  const auto *const name = *reinterpret_cast<const char *const *>(arg_ptr);
  const auto is_stp = *(reinterpret_cast<const std::uint8_t *>(arg_ptr) + 4);
  void *bmp = nullptr;
  const bool chdir_ok =
      static_cast<int>(::fileChDir(replay_resource_dir_00506310(is_stp))) != 0 ||
      (static_cast<int>(::fileChDir(::fileGetHomeDir())) != 0 &&
       static_cast<int>(::fileChDir(is_stp ? "lesson" : "exports_imports")) != 0);
  if (chdir_ok) {
    if (is_stp != 0 && menus::load_named_stp_005d3a80(name, &bmp) != 0 &&
        menus::bind_bitmap_005d3930(bmp, reinterpret_cast<void **>(out))) {
      out[1] = 1;
      return;
    }
  }
  out[0] = 0;
  out[1] = 0;
}

std::uint32_t load_replay_stamp_00508220(const char *name, std::uint8_t is_stp, void **out_handle) {
  struct {
    const char *name;
    std::uint8_t is_stp;
  } req{name, is_stp};
  std::uint32_t res[2] = {0, 0};
  if (in_background_005f8870())
    request_foreground_action_005f79a0(replay_load_stamp_fg_00508270, res, &req);
  else
    replay_load_stamp_fg_00508270(res, &req);
  *out_handle = reinterpret_cast<void *>(res[0]);
  return res[1];
}

// Main 00508370 / 00508320: foreground AddRef/clone for embedded replay stamp resource.
void __cdecl replay_clone_stamp_fg_00508370(void *out_ptr, void *obj) {
  using Fn = void(__thiscall *)(void *);
  reinterpret_cast<Fn>((*reinterpret_cast<void **const *>(obj))[0])(obj);
  *reinterpret_cast<std::uint32_t *>(out_ptr) = 1;
}

std::uint32_t clone_replay_stamp_00508320(void **out_handle, void *src_obj) {
  std::uint32_t ok = 0;
  request_foreground_action_005f79a0(replay_clone_stamp_fg_00508370, &ok, src_obj);
  if (ok == 1) {
    *out_handle = src_obj;
    return 1;
  }
  *out_handle = nullptr;
  return 0;
}

// Main 005080E0: binds a sound (0x14) or stamp (0x13) resource node onto the active list at [00B725F2].
std::uint32_t bind_replay_resource_005080e0(std::uint32_t frame_addr, std::uint8_t *ev,
                                            std::uint32_t embedded_mode) {
  const auto kind = field_at<std::uint16_t>(ev, 0);
  if (kind != 0x14u && kind != 0x13u)
    return 1;
  auto *const node = cell_at<std::uint8_t *>(0x00b725f6);
  if (node == nullptr)
    return 0;
  if (embedded_mode == 0) {
    if (kind == 0x14u) {
      const std::uint8_t is_lesson_res = ev[4] & 1u;
      const bool chdir_ok =
          static_cast<int>(::fileChDir(replay_resource_dir_00506310(is_lesson_res))) != 0 ||
          (static_cast<int>(::fileChDir(::fileGetHomeDir())) != 0 &&
           static_cast<int>(::fileChDir(is_lesson_res ? "lesson" : "exports_imports")) != 0);
      if (!chdir_ok)
        return 0;
      void *const snd = menus::create_sound_sample_resource_004ed320(
          reinterpret_cast<const char *>(ev + 5), 1.0f, 0);
      field_at<void *>(node, 8) = snd;
      if (snd == nullptr)
        return 0;
      field_at<std::uint32_t>(snd, 4) = 0;
    } else {
      void *handle = nullptr;
      if (load_replay_stamp_00508220(reinterpret_cast<const char *>(ev + 0x11),
                                     ev[0x10] & 1u, &handle) == 0) {
        return 0;
      }
      field_at<void *>(node, 8) = handle;
    }
  } else if (embedded_mode == 1) {
    if (kind == 0x14u) {
      auto *const emb = find_embedded_resource_00508700(reinterpret_cast<const char *>(ev + 5));
      if (emb == nullptr)
        return 0;
      field_at<void *>(node, 8) = field_at<void *>(emb, 0x10a);
      ++field_at<std::uint32_t>(emb, 0x10e);
    } else {
      auto *const emb = find_embedded_resource_00508700(reinterpret_cast<const char *>(ev + 0x11));
      if (emb == nullptr)
        return 0;
      void *handle = nullptr;
      if (clone_replay_stamp_00508320(&handle, field_at<void *>(emb, 0x10a)) != 1)
        return 0;
      field_at<void *>(node, 8) = handle;
      ++field_at<std::uint32_t>(emb, 0x10e);
    }
  } else {
    return 0;
  }
  auto *const next_free = field_at<std::uint8_t *>(node, 0x10);
  field_at<std::uint32_t>(node, 0) = frame_addr;
  field_at<std::uint8_t *>(node, 4) = ev;
  field_at<std::uint32_t>(node, 0x0c) = embedded_mode;
  cell_at<std::uint8_t *>(0x00b725f6) = next_free;
  field_at<std::uint8_t *>(node, 0x10) = cell_at<std::uint8_t *>(0x00b725f2);
  cell_at<std::uint8_t *>(0x00b725f2) = node;
  return 1;
}

// Main 00508390: clones replay resources overlapping [lo, hi) shifted by delta.
std::uint32_t clone_replay_resources_00508390(std::uint32_t lo, std::uint32_t hi, std::int32_t delta) {
  std::uint32_t cur = 0;
  while (next_replay_resource_005086b0(&cur)) {
    auto *const node = reinterpret_cast<std::uint8_t *>(cur);
    const auto ev_addr = field_at<std::uint32_t>(node, 4);
    if (ev_addr >= lo && ev_addr < hi) {
      const auto new_frame = static_cast<std::uint32_t>(
          static_cast<std::int32_t>(field_at<std::uint32_t>(node, 0)) + delta);
      auto *const new_ev = reinterpret_cast<std::uint8_t *>(
          static_cast<std::int32_t>(ev_addr) + delta);
      if (bind_replay_resource_005080e0(new_frame, new_ev, field_at<std::uint32_t>(node, 0x0c)) == 0) {
        network::remove_recording_events_005084f0(
            static_cast<std::uint32_t>(static_cast<std::int32_t>(lo) + delta),
            static_cast<std::uint32_t>(static_cast<std::int32_t>(hi) + delta));
        return 0;
      }
    }
  }
  return 1;
}

// Main 00506A20: returns true if replay effect kind requires running 00506400 state propagation.
bool effect_needs_recompute_00506a20(std::uint16_t kind) {
  switch (kind) {
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x1a:
    return false;
  default:
    return true;
  }
}

// Main 00506400: walks all replay frames from [00B70DBC] and propagates cumulative
// fade/camera/speed/visibility/volume-fade previous-state fields.
void recompute_replay_effect_chain_00506400() {
  float fade_val = 1.0f;
  float vol_fade_val = 1.0f;
  std::uint32_t cam_type = 0x13u;
  std::int32_t cam_car = selected_server_model_0055ab00();
  std::uint32_t speed_val = 1u;
  std::uint8_t speed_flag = 0u;
  std::uint8_t vis_flags[4] = {0, 0, 1, 0};

  auto frame = cell_at<std::uint32_t>(0x00b70dbc);
  while (frame != 0) {
    const auto first_frame = cell_at<std::uint32_t>(0x00b70dbc);
    auto *const fptr = reinterpret_cast<std::uint8_t *>(frame);
    std::int32_t rem = static_cast<std::int32_t>(field_at<std::uint16_t>(fptr, 0)) - 8;
    auto *ev = fptr + 8;
    while (rem > 0) {
      if (reinterpret_cast<std::uintptr_t>(ev) == cell_at<std::uint32_t>(0x00b70db8))
        ev = reinterpret_cast<std::uint8_t *>(cell_at<std::uint32_t>(0x00b70db0));
      const auto kind = field_at<std::uint16_t>(ev, 0);
      switch (kind) {
      case 0x16: {
        if (frame == first_frame) {
          const auto b = ev[8];
          ev[8] = static_cast<std::uint8_t>((((~b) << 1) ^ b) & 2u ^ b);
        } else {
          const std::uint8_t bit = (fade_val == 0.0f) ? 1u : 0u;
          ev[8] = static_cast<std::uint8_t>((((bit << 1) ^ ev[8]) & 2u) ^ ev[8]);
        }
        fade_val = (ev[8] & 1u) ? 0.0f : 1.0f;
        break;
      }
      case 0x17:
        if (frame == first_frame) {
          ev[5] = ev[4];
          cam_type = ev[4];
        } else {
          ev[5] = static_cast<std::uint8_t>(cam_type);
          cam_type = ev[4];
        }
        break;
      case 0x18:
        if (frame == first_frame) {
          ev[5] = ev[4];
          cam_car = static_cast<std::int8_t>(ev[4]);
        } else {
          ev[5] = static_cast<std::uint8_t>(cam_car);
          cam_car = static_cast<std::int8_t>(ev[4]);
        }
        break;
      case 0x19: {
        const auto prev_packed = static_cast<std::uint8_t>((static_cast<std::uint8_t>(speed_val) << 1) | (speed_flag & 1u));
        ev[9] = prev_packed;
        speed_flag = ev[8] & 1u;
        speed_val = static_cast<std::uint32_t>(ev[8]) >> 1;
        break;
      }
      case 0x1b: {
        const auto idx = ev[4];
        if (frame == first_frame)
          ev[6] = ev[5];
        else if (idx < 4u)
          ev[6] = vis_flags[idx];
        if (idx < 4u)
          vis_flags[idx] = (ev[5] != 0) ? 1u : 0u;
        break;
      }
      case 0x1c:
        if (frame == first_frame)
          field_at<float>(ev, 0x0c) = field_at<float>(ev, 8);
        else
          field_at<float>(ev, 0x0c) = vol_fade_val;
        vol_fade_val = field_at<float>(ev, 8);
        break;
      default:
        break;
      }
      const auto sz = field_at<std::uint16_t>(ev, 2);
      const auto pad = network::controller_event_alignment_005ad630(
          nr::platform::ptr_to_u32(ev) + sz);
      const auto step = static_cast<std::int32_t>(sz + pad);
      rem -= step;
      ev += step;
    }
    frame = network::next_controller_record_00501ea0(frame);
  }
  cell_at<std::uint8_t>(0x00b71de6) = 1;
}

// Main 00505E00: expands the replay tape buffer by 1 MB chunks when free space < need.
std::uint32_t ensure_replay_buffer_space_00505e00(std::uint32_t need) {
  if (static_cast<std::int32_t>(replay_buffer_free_bytes_00501cf0()) >= static_cast<std::int32_t>(need))
    return 1;
  std::uint32_t add = 0x100000u;
  if (static_cast<std::int32_t>(need + 3u) > 0x100000)
    add = (((need + 3u - 0x100001u) >> 20) + 2u) << 20;
  const auto new_cap = cell_at<std::uint32_t>(0x00b70dac) + add;
  void *raw = nullptr;
  if (menus::mem_allocate_005cfce4(&raw, new_cap) == 0) {
    network::client_local_queue_0055c800()->write(2, "Could not increase replay tape size.");
    return 0;
  }
  const auto align = network::controller_event_alignment_005ad630(nr::platform::ptr_to_u32(raw));
  auto *const new_base = static_cast<std::uint8_t *>(raw) + align;
  const auto old_lo = cell_at<std::uint32_t>(0x00b70db0);
  const auto old_hi = cell_at<std::uint32_t>(0x00b70db8);
  std::memcpy(new_base, reinterpret_cast<const void *>(old_lo), old_hi - old_lo);
  menus::mem_free_005cfccc(cell_at<void *>(0x00b70da8));
  cell_at<std::uint32_t>(0x00b70dac) = new_cap;
  cell_at<std::uint32_t>(0x00b70db4) = new_cap - align;
  cell_at<void *>(0x00b70da8) = raw;
  const auto delta = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(new_base) - old_lo);
  shift_replay_resources_00508640(old_lo, old_hi, delta);
  shift_active_effects_00507fb0(old_lo, old_hi, delta);
  const auto fix = [&](std::uint32_t addr) {
    auto &v = cell_at<std::uint32_t>(addr);
    if (v >= old_lo && v <= old_hi)
      v = static_cast<std::uint32_t>(static_cast<std::int32_t>(v) + delta);
  };
  fix(0x00b70db0);
  fix(0x00b70db8);
  fix(0x00b70dbc);
  fix(0x00b8e58e);
  fix(0x00b8e592);
  fix(0x00b8e596);
  fix(0x00b8e59e);
  fix(0x00b8e5b5);
  return 1;
}

// Main 00506790: splices the staged controller event at [00B715D0] into target_frame.
std::uint32_t splice_staged_effect_00506790(std::uint32_t at_end, std::uint32_t target_frame,
                                            std::uint32_t embedded_mode) {
  if (target_frame == 0)
    target_frame = cell_at<std::uint32_t>(0x00b8e59e);
  const auto base_scratch = reinterpret_cast<std::uintptr_t>(
      main_zero_state_00761000 + (0x00b715d0u - 0x00761000u));
  const auto pad0 = network::controller_event_alignment_005ad630(static_cast<std::uint32_t>(base_scratch));
  auto *const staged = reinterpret_cast<std::uint8_t *>(base_scratch + pad0 + 8u);
  const auto raw_sz = field_at<std::uint16_t>(staged, 2);
  const auto total_sz = static_cast<std::uint16_t>(
      raw_sz + network::controller_event_alignment_005ad630(raw_sz));
  const char *err = "Programming error";
  if (target_frame != 0 && cell_at<std::uint8_t>(0x00b71dd0) != 0 && total_sz > 0)
    err = "Could not expand tape";
  if (ensure_replay_buffer_space_00505e00(total_sz) != 0)
    err = "Frame would be too large";
  if (target_frame == 0 ||
      static_cast<std::uint32_t>(field_at<std::uint16_t>(reinterpret_cast<void *>(target_frame), 0)) + total_sz >= 0xffffu) {
    network::client_local_queue_0055c800()->write(2, err);
    return 0;
  }
  const auto next_frame = network::next_controller_record_00501ea0(target_frame);
  auto *const fptr = reinterpret_cast<std::uint8_t *>(target_frame);
  if (next_frame != 0) {
    field_at<std::uint16_t>(reinterpret_cast<void *>(next_frame), 2) =
        static_cast<std::uint16_t>(field_at<std::uint16_t>(fptr, 0) + total_sz);
  }
  field_at<std::uint16_t>(fptr, 0) = static_cast<std::uint16_t>(field_at<std::uint16_t>(fptr, 0) + total_sz);
  const auto ins_addr = (at_end == 0) ? (target_frame + 8u)
                                      : (target_frame + field_at<std::uint16_t>(fptr, 0));
  const auto old_hi = cell_at<std::uint32_t>(0x00b70db8);
  const auto tail_bytes = old_hi - ins_addr;
  std::memmove(reinterpret_cast<void *>(ins_addr + total_sz),
               reinterpret_cast<const void *>(ins_addr), tail_bytes);
  std::memcpy(reinterpret_cast<void *>(ins_addr), staged, total_sz);
  shift_active_effects_00507fb0(ins_addr, old_hi, static_cast<std::int32_t>(total_sz));
  shift_replay_resources_00508640(ins_addr, old_hi, static_cast<std::int32_t>(total_sz));
  const auto ok_act = network::insert_recorded_effect_00507900(
      target_frame, reinterpret_cast<void *>(ins_addr), 0);
  if (ok_act != 0) {
    if (bind_replay_resource_005080e0(target_frame, reinterpret_cast<std::uint8_t *>(ins_addr),
                                      embedded_mode) != 0) {
      const auto fix = [&](std::uint32_t addr) {
        auto &v = cell_at<std::uint32_t>(addr);
        if (v >= ins_addr && v <= old_hi)
          v += total_sz;
      };
      fix(0x00b8e59e);
      fix(0x00b70db8);
      fix(0x00b8e58e);
      fix(0x00b8e596);
      fix(0x00b8e5b5);
      if (effect_needs_recompute_00506a20(field_at<std::uint16_t>(staged, 0))) {
        if (cell_at<std::uint8_t>(0x00b71de7) != 0)
          recompute_replay_effect_chain_00506400();
        else
          cell_at<std::uint8_t>(0x00b71de6) = 0;
      }
      cell_at<std::uint8_t>(0x00b71de5) = 1;
      return 1;
    }
    err = "Could not add item to resource table.  Table too small?";
    network::remove_recording_range_00507ae0(ins_addr, ins_addr + total_sz);
  } else {
    err = "Could not add item to active table.  Table too small?";
  }
  shift_active_effects_00507fb0(ins_addr + total_sz, old_hi + total_sz, -static_cast<std::int32_t>(total_sz));
  shift_replay_resources_00508640(ins_addr + total_sz, old_hi + total_sz, -static_cast<std::int32_t>(total_sz));
  std::memmove(reinterpret_cast<void *>(ins_addr),
               reinterpret_cast<const void *>(ins_addr + total_sz), tail_bytes);
  std::memset(reinterpret_cast<void *>(ins_addr + tail_bytes), 0, total_sz);
  if (next_frame != 0) {
    field_at<std::uint16_t>(reinterpret_cast<void *>(next_frame), 2) =
        static_cast<std::uint16_t>(field_at<std::uint16_t>(fptr, 0) - total_sz);
  }
  field_at<std::uint16_t>(fptr, 0) = static_cast<std::uint16_t>(field_at<std::uint16_t>(fptr, 0) - total_sz);
  network::client_local_queue_0055c800()->write(2, err);
  return 0;
}

// Main 00507270: locates the replay frame containing event pointer ev_addr.
std::uint32_t find_frame_for_effect_00507270(std::uint32_t ev_addr) {
  auto frame = cell_at<std::uint32_t>(0x00b8e59e);
  if (frame == 0)
    frame = cell_at<std::uint32_t>(0x00b70dbc);
  while (frame != 0 && ev_addr < frame)
    frame = network::previous_record_00501ee0(frame);
  while (frame != 0 &&
         frame + field_at<std::uint16_t>(reinterpret_cast<const void *>(frame), 0) < ev_addr) {
    frame = network::next_controller_record_00501ea0(frame);
  }
  return frame;
}

// Main 00506680: inserts stamp effect (kind 0x13) into target_frame.
std::uint32_t insert_stamp_effect_00506680(std::uint32_t at_end, std::uint32_t target_frame,
                                           const char *name, std::uint8_t flags,
                                           std::uint16_t x, std::uint16_t y,
                                           std::uint32_t w, std::uint32_t h,
                                           std::uint8_t bit1, std::uint32_t embedded_mode) {
  network::notify_recording_observer_00504f30();
  wait_replay_editor_idle();
  network::begin_controller_event_00501870(0x13);
  const auto slen = std::strlen(name) + 1u;
  auto *const buf = static_cast<std::uint8_t *>(network::reserve_controller_event_00501a20(slen + 0x0du));
  if (buf != nullptr) {
    std::memset(buf, 0, 0x0eu);
    field_at<std::uint32_t>(buf, 0) = w;
    field_at<std::uint32_t>(buf, 4) = h;
    field_at<std::uint16_t>(buf, 8) = x;
    field_at<std::uint16_t>(buf, 0x0a) = y;
    buf[0x0c] = static_cast<std::uint8_t>(((bit1 & 1u) << 1) | (flags & 1u));
    std::memcpy(buf + 0x0d, name, slen);
    network::commit_controller_event_00501a40();
    if (cell_at<std::uint8_t>(0x00b71dd0) != 0 &&
        splice_staged_effect_00506790(at_end, target_frame, embedded_mode) != 0) {
      cell_at<std::uint8_t>(0x00b71de8) = 1;
      return 1;
    }
  } else {
    network::commit_controller_event_00501a40();
  }
  network::client_local_queue_0055c800()->write(2, "Could not insert stamp item.");
  cell_at<std::uint8_t>(0x00b71de8) = 1;
  return 0;
}

// Main 00506AA0: inserts sound sample effect (kind 0x14) into target_frame.
std::uint32_t insert_sound_effect_00506aa0(std::uint32_t at_end, std::uint32_t target_frame,
                                           const char *name, std::uint8_t flags,
                                           std::uint32_t embedded_mode) {
  network::notify_recording_observer_00504f30();
  wait_replay_editor_idle();
  network::begin_controller_event_00501870(0x14);
  const auto slen = std::strlen(name) + 1u;
  auto *const buf = static_cast<std::uint8_t *>(network::reserve_controller_event_00501a20(slen + 1u));
  if (buf != nullptr) {
    buf[0] = flags & 1u;
    std::memcpy(buf + 1, name, slen);
    network::commit_controller_event_00501a40();
    if (cell_at<std::uint8_t>(0x00b71dd0) != 0 &&
        splice_staged_effect_00506790(at_end, target_frame, embedded_mode) != 0) {
      cell_at<std::uint8_t>(0x00b71de8) = 1;
      return 1;
    }
  } else {
    network::commit_controller_event_00501a40();
  }
  network::client_local_queue_0055c800()->write(2, "Could not insert sound sample item.");
  cell_at<std::uint8_t>(0x00b71de8) = 1;
  return 0;
}

// Main 00506BB0: inserts text stamp effect (kind 0x15) into target_frame.
std::uint32_t insert_text_effect_00506bb0(std::uint32_t at_end, std::uint32_t target_frame,
                                          const wchar_t *text, std::uint16_t a,
                                          std::uint16_t b, std::uint16_t c,
                                          std::uint8_t d, std::uint32_t e, std::uint32_t f) {
  network::notify_recording_observer_00504f30();
  wait_replay_editor_idle();
  network::begin_controller_event_00501870(0x15);
  const auto wlen = menus::lap_crt_wide_length_006c5c1a(nr::platform::ptr_to_u32(text));
  auto *const buf = static_cast<std::uint8_t *>(network::reserve_controller_event_00501a20(wlen * 2u + 0x11u));
  if (buf != nullptr) {
    std::memset(buf, 0, 0x11u);
    field_at<std::uint32_t>(buf, 0) = e;
    field_at<std::uint32_t>(buf, 4) = f;
    field_at<std::uint16_t>(buf, 8) = a;
    field_at<std::uint16_t>(buf, 0x0a) = b;
    field_at<std::uint16_t>(buf, 0x0c) = c;
    buf[0x0e] = d;
    crt_wide_copy_006c5ac2(reinterpret_cast<wchar_t *>(buf + 0x0f), text);
    network::commit_controller_event_00501a40();
    if (cell_at<std::uint8_t>(0x00b71dd0) != 0 &&
        splice_staged_effect_00506790(at_end, target_frame, 0) != 0) {
      cell_at<std::uint8_t>(0x00b71de8) = 1;
      return 1;
    }
  } else {
    network::commit_controller_event_00501a40();
  }
  network::client_local_queue_0055c800()->write(2, "Could not insert stamp item.");
  cell_at<std::uint8_t>(0x00b71de8) = 1;
  return 0;
}

// Main 005072C0: deletes a replay effect item by its buffer address.
std::uint32_t delete_replay_effect_005072c0(std::uint32_t ev_addr) {
  const auto frame = find_frame_for_effect_00507270(ev_addr);
  if (frame == 0 || cell_at<std::uint32_t>(0x00b8e5b9) != 0)
    return 0;
  auto *const fptr = reinterpret_cast<std::uint8_t *>(frame);
  std::int32_t rem = static_cast<std::int32_t>(field_at<std::uint16_t>(fptr, 0)) - 8;
  auto *ev = fptr + 8;
  while (rem > 0) {
    if (nr::platform::ptr_to_u32(ev) == ev_addr) {
      const auto kind = field_at<std::uint16_t>(ev, 0);
      network::notify_recording_observer_00504f30();
      wait_replay_editor_idle();
      const auto raw_sz = field_at<std::uint16_t>(ev, 2);
      const auto step = static_cast<std::uint32_t>(
          raw_sz + network::controller_event_alignment_005ad630(raw_sz));
      const auto ev_end = ev_addr + step;
      network::remove_recording_events_005084f0(ev_addr, ev_end);
      network::remove_recording_range_00507ae0(ev_addr, ev_end);
      const auto next_frame = network::next_controller_record_00501ea0(frame);
      if (next_frame != 0) {
        field_at<std::uint16_t>(reinterpret_cast<void *>(next_frame), 2) =
            static_cast<std::uint16_t>(
                field_at<std::uint16_t>(reinterpret_cast<void *>(next_frame), 2) - step);
      }
      field_at<std::uint16_t>(fptr, 0) = static_cast<std::uint16_t>(field_at<std::uint16_t>(fptr, 0) - step);
      const auto old_hi = cell_at<std::uint32_t>(0x00b70db8);
      if (old_hi > ev_end) {
        std::memmove(reinterpret_cast<void *>(ev_addr),
                     reinterpret_cast<const void *>(ev_end), old_hi - ev_end);
      }
      const auto neg_step = -static_cast<std::int32_t>(step);
      shift_active_effects_00507fb0(ev_end, old_hi, neg_step);
      shift_replay_resources_00508640(ev_end, old_hi, neg_step);
      const auto fix = [&](std::uint32_t addr) {
        auto &v = cell_at<std::uint32_t>(addr);
        if (v >= ev_addr && v <= old_hi)
          v = static_cast<std::uint32_t>(static_cast<std::int32_t>(v) + neg_step);
      };
      fix(0x00b70db8);
      fix(0x00b70dbc);
      fix(0x00b8e58e);
      fix(0x00b8e592);
      fix(0x00b8e596);
      fix(0x00b8e59e);
      fix(0x00b8e5b5);
      cell_at<std::uint8_t>(0x00b71de8) = 1;
      if (kind == 0x16u)
        cell_at<float>(0x00b8e922) = 1.0f;
      else if (kind == 0x1cu)
        cell_at<float>(0x00b8e926) = 1.0f;
      if (effect_needs_recompute_00506a20(kind)) {
        if (cell_at<std::uint8_t>(0x00b71de7) != 0)
          recompute_replay_effect_chain_00506400();
        else
          cell_at<std::uint8_t>(0x00b71de6) = 0;
      }
      cell_at<std::uint8_t>(0x00b71de5) = 1;
      return 1;
    }
    const auto sz = field_at<std::uint16_t>(ev, 2);
    const auto pad = network::controller_event_alignment_005ad630(
        nr::platform::ptr_to_u32(ev) + sz);
    const auto step = static_cast<std::int32_t>(sz + pad);
    rem -= step;
    ev += step;
  }
  network::client_local_queue_0055c800()->write(2, "Programing error? - could not find item to delete");
  return 0;
}

// Main 005056B0: counts replay frames from start_frame through end_frame (inclusive).
std::uint32_t count_replay_frames_005056b0(std::uint32_t start_frame, std::uint32_t end_frame) {
  if (start_frame == 0 || end_frame == 0)
    return 0;
  std::uint32_t count = 1;
  auto cur = start_frame;
  while (cur != end_frame) {
    ++count;
    cur = network::next_controller_record_00501ea0(cur);
    if (cur == 0)
      break;
  }
  return count;
}

// Main 00503D60: circular ring ordering check (returns true if a precedes b relative to 00B70DBC).
bool replay_frame_before_00503d60(std::uint32_t a, std::uint32_t b) {
  const auto head = cell_at<std::uint32_t>(0x00b70dbc);
  if (b > a)
    return (a < head) ? (b < head) : (b > head);
  if (b < a)
    return (a < head) ? (b >= head) : (b < head);
  return false;
}

// Main 00503EC0: byte distance from a to b in the replay circular buffer.
std::uint32_t replay_byte_distance_00503ec0(std::uint32_t a, std::uint32_t b) {
  if (a <= b)
    return b - a;
  return (cell_at<std::uint32_t>(0x00b70db8) - cell_at<std::uint32_t>(0x00b70db0)) - a + b;
}

// Main 00503DB0: resolves replay save range (whole tape or marked selection +-10 frames).
void resolve_replay_save_range_00503db0(std::uint32_t *out_frames, std::uint32_t *out_bytes,
                                        std::uint32_t *out_first, std::uint32_t *out_last,
                                        std::uint8_t selection_only) {
  const auto mark = cell_at<std::uint32_t>(0x00b8e5b5);
  const auto cur = cell_at<std::uint32_t>(0x00b8e59e);
  if (selection_only != 0 && mark != 0 && cur != 0) {
    auto f = replay_frame_before_00503d60(mark, cur) ? mark : cur;
    std::uint32_t first = 0;
    for (int i = 0; i < 10 && f != 0; ++i) {
      first = f;
      f = network::previous_record_00501ee0(f);
    }
    *out_first = first;
    auto l = replay_frame_before_00503d60(mark, cur) ? cur : mark;
    std::uint32_t last = 0;
    for (int i = 0; i < 10 && l != 0; ++i) {
      last = l;
      l = network::next_controller_record_00501ea0(l);
    }
    *out_last = last;
    *out_frames = count_replay_frames_005056b0(first, last);
    *out_bytes = replay_byte_distance_00503ec0(first, last) +
                 field_at<std::uint16_t>(reinterpret_cast<const void *>(last), 0);
  } else {
    const auto first = cell_at<std::uint32_t>(0x00b70dbc);
    const auto last = network::last_controller_record_00501f20();
    *out_first = first;
    *out_last = last;
    *out_frames = cell_at<std::uint32_t>(0x00b8e586);
    *out_bytes = replay_byte_distance_00503ec0(first, last) +
                 field_at<std::uint16_t>(reinterpret_cast<const void *>(last), 0);
  }
}

// Main 00504200: writes replay tape bytes in 512 KB chunks.
std::uint32_t write_replay_chunks_00504200(PapyFile *file, const void *src, std::int32_t bytes) {
  auto *p = static_cast<const std::uint8_t *>(src);
  while (bytes > 0x80000) {
    if (static_cast<int>(::fileWrite(file, p, 0x80000)) == 0)
      return 0;
    p += 0x80000;
    bytes -= 0x80000;
  }
  return static_cast<std::uint32_t>(static_cast<int>(::fileWrite(file, p, static_cast<unsigned long>(bytes))) != 0);
}

// Main 00504060: scan predicate matching event kind 4 (session/lap marker).
bool __cdecl is_session_marker_event_00504060(std::uint32_t, std::uint32_t ev_addr,
                                              std::int32_t, void *) {
  return field_at<std::uint16_t>(reinterpret_cast<const void *>(ev_addr), 0) == 4u;
}

// Main 005033A0: scan predicate matching event kind == ctx->kind and frame != ctx->skip_frame.
bool __cdecl match_replay_event_kind_005033a0(std::uint32_t frame, std::uint32_t ev_addr,
                                              std::int32_t, void *ctx_ptr) {
  const auto *const ctx = reinterpret_cast<const std::uint8_t *>(ctx_ptr);
  if (frame == field_at<std::uint32_t>(ctx, 0))
    return false;
  return field_at<std::uint16_t>(reinterpret_cast<const void *>(ev_addr), 0) ==
         field_at<std::uint16_t>(ctx, 4);
}

// Main 00502820: steps from start_frame (at start_idx) to target_idx.
std::uint32_t step_replay_to_index_00502820(std::uint32_t target_idx, std::uint32_t start_frame,
                                            std::uint32_t start_idx) {
  auto cur = start_frame;
  auto idx = start_idx;
  if (cur == 0) {
    cur = cell_at<std::uint32_t>(0x00b70dbc);
    idx = 0;
  }
  while (idx > target_idx && cur != 0) {
    cur = network::previous_record_00501ee0(cur);
    --idx;
  }
  while (idx < target_idx && cur != 0) {
    cur = network::next_controller_record_00501ea0(cur);
    ++idx;
  }
  return cur;
}

// Main 00500E00: posts replay save completion status code to client_local_queue.
void notify_replay_save_status_00500e00(std::uint32_t ok, std::uint8_t selection_only) {
  std::uint32_t msg = 0x7dbu;
  if (ok != 0) {
    if (selection_only != 0 && cell_at<std::uint32_t>(0x00b8e5b5) != 0 &&
        cell_at<std::uint32_t>(0x00b8e59e) != 0) {
      msg = (cell_at<std::uint8_t>(0x00b8e5b4) != 0) ? 0x7d8u : 0x7d9u;
    } else {
      msg = 0x7dau;
    }
  }
  network::client_local_queue_0055c800()->write(2, msg);
}

// Main 005AD650: reads PIFF 'RPHD' replay header chunk into hdr_buf (0x83C bytes).
std::uint32_t read_replay_header_005ad650(void *hdr_buf, PapyFile *file) {
  unsigned long id = 0;
  unsigned long ver = 0;
  long sz = 0;
  if (static_cast<int>(::piffPeekChunkHeader(&id, &ver, &sz, file)) == 0 ||
      id != 0x52504844ul || ver > 1ul) {
    return 0;
  }
  if (sz == 0x3c) {
    if (static_cast<int>(::piffReadChunk(hdr_buf, 0x52504844ul, ver, sz, file)) == 0)
      return 0;
    field_at<std::uint16_t>(hdr_buf, 0x3c) = 0;
    return 1;
  }
  if (sz < 0x83c && static_cast<int>(::piffReadChunk(hdr_buf, 0x52504844ul, 1ul, sz, file)) != 0)
    return 1;
  return 0;
}

// Main 005AA870: loads the replay track and runs foreground phase_four_provider_00572a10.
std::uint32_t load_replay_track_005aa870(const std::uint8_t *cfg) {
  if (nr::physics::load_current_track_00572b90(cfg) == 0)
    return 0;
  cell_at<std::uint8_t>(0x00e6faac) = 1;
  const std::uint32_t flag = (field_at<std::uint32_t>(cfg, 0x58) != 0) ? 2u : 0u;
  request_foreground_action_005f79a0(
      phase_four_provider_00572a10,
      const_cast<std::uint8_t **>(&cfg),
      reinterpret_cast<void *>(flag));
  return 1;
}

// Main 005AA8C0: waits for pending background state and unloads the replay track.
void unload_replay_track_005aa8c0() {
  while (cell_at<volatile std::uint8_t>(0x00da3840) != 0) {
    network::clear_context_received_005c2fb0(cell_at<std::uint8_t *>(0x00c08194));
    background_sleep_005f7f90();
  }
  if (cell_at<std::uint8_t>(0x00e6faac) != 0) {
    network::clear_ambient_voices_00593470();
    network::flush_scene_effects_005ae5d0();
    request_foreground_action_005f79a0(release_foreground_track_session_00573bc0, nullptr, nullptr);
    menus::prune_registered_audio_voices_004eec20();
    cell_at<std::uint8_t>(0x00e6faac) = 0;
  }
}

struct ReplayLoadRequest {
  const char *filename;
  const char *dir;
  const char *alt_name;
  std::uint32_t mode;
};

// Main 00500FD0: foreground phase 1 of replay load — validates 'RPLY' v5 header and loads track config.
void __cdecl replay_load_phase1_00500fd0(void *out_ok, void *req_ptr) {
  auto *const ok = reinterpret_cast<std::uint32_t *>(out_ok);
  const auto *const req = reinterpret_cast<const ReplayLoadRequest *>(req_ptr);
  *ok = 0;
  const char *open_name = nullptr;
  PapyFile *file = nullptr;
  unsigned long id = 0, ver = 0;
  long sz = 0;
  std::uint8_t hdr[0x840] = {};
  std::uint8_t wknd[0xb0] = {};
  if (req->dir != nullptr) {
    if (static_cast<int>(::fileChDir(req->dir)) == 0 &&
        !(req->mode == 1u && static_cast<int>(::fileChDir(::fileGetHomeDir())) != 0 &&
          static_cast<int>(::fileChDir("lesson")) != 0))
      goto fail;
  } else {
    if (static_cast<int>(::fileChDir(::fileGetHomeDir())) == 0 ||
        static_cast<int>(::fileChDir("replay")) == 0)
      goto fail;
  }
  open_name = req->alt_name;
  if ((!open_name || open_name[0] == '\0' || !::fileExists(open_name)) &&
      req->filename && req->filename[0] != '\0' && ::fileExists(req->filename)) {
    open_name = req->filename;
  }
  if (!open_name || !::fileExists(open_name))
    goto fail;
  if (static_cast<int>(::fileOpenRead(&file, open_name)) == 0)
    goto fail;
  if (static_cast<int>(::piffReadChunkHeader(&id, &ver, &sz, file)) != 0 &&
      id == 0x52504c59ul && ver == 5ul &&
      read_replay_header_005ad650(hdr, file) != 0) {
    set_game_background_index_0055ab30(field_at<std::int32_t>(hdr, 0x0c));
    if (read_weekend_configuration_0056e700(wknd, file) != 0 &&
        static_cast<int>(::fileChDir(::fileGetHomeDir())) != 0 &&
        static_cast<int>(::fileChDir("tracks")) != 0 &&
        static_cast<int>(::fileChDir(reinterpret_cast<const char *>(wknd))) != 0) {
      const auto night = ((~field_at<std::uint32_t>(wknd, 0x4c)) >> 24) & 1u;
      if (nr::physics::load_track_configuration_00538560(night, 0) != 0) {
        std::memcpy(main_zero_state_00761000 + (0x00c0692au - 0x00761000u), wknd, 0xad);
        if (static_cast<int>(::fileClose(file)) != 0) {
          *ok = 1;
          return;
        }
      }
    }
  }
  ::fileClose(file);
fail:
  network::client_local_queue_0055c800()->write(4, 0x7dc);
}

// Main 00505FA0..005062DF: scans loaded replay frames to bind lesson/script sound (0x14)
// and stamp (0x13) resources from lesson.dat / exports_imports, insert recorded effects,
// apply scripted camera/focus/speed/HUD state, and populate waypoints at 00B85302/00B85306.
std::uint32_t scan_replay_lesson_events_00505fa0() {
  const auto first_frame = cell_at<std::uint32_t>(0x00b70dbc);
  if (first_frame == 0)
    return 1;
  const auto mode = cell_at<std::uint32_t>(0x00b715c4);
  const auto has_script = static_cast<std::uint8_t>(
      (field_at<std::uint8_t>(reinterpret_cast<void *>(first_frame), 6) >> 2) & 1u);
  const bool is_lesson = (has_script != 0 && mode == 1u);
  const bool is_editor = (mode == 2u);
  if (!has_script && !is_lesson && !is_editor)
    return 1;
  if (is_lesson)
    cell_at<std::uint8_t>(0x00b8e5b3) = 1;

  std::uint32_t ok = 1;
  std::uint32_t frame = first_frame;
  std::uint32_t frame_idx = 0;
  while (frame != 0 && ok == 1u) {
    if (is_editor)
      field_at<std::uint8_t>(reinterpret_cast<void *>(frame), 6) |= 4u;
    if (is_lesson) {
      float step = cell_at<float>(0x00b715c0);
      if (cell_at<std::uint8_t>(0x00b8e936) != 0) {
        step = static_cast<float>(cell_at<std::int32_t>(0x00b8e932) + 1) * step;
      }
      std::uint32_t step_bits = 0;
      std::memcpy(&step_bits, &step, sizeof(step_bits));
      network::update_replay_effects_00507c90(step_bits, 1);
    }
    if (has_script || is_lesson) {
      std::int32_t rem =
          static_cast<std::int32_t>(field_at<std::uint16_t>(reinterpret_cast<void *>(frame), 0)) - 8;
      auto *ev = reinterpret_cast<std::uint8_t *>(frame + 8u);
      bool is_waypoint = false;
      while (rem > 0 && ok == 1u) {
        const auto kind = field_at<std::uint16_t>(ev, 0);
        if (has_script) {
          if (kind == 0x14u) {
            if (bind_replay_resource_005080e0(frame, ev, static_cast<std::uint32_t>(~ev[4]) & 1u) == 0 &&
                !is_lesson) {
              return 0;
            }
          } else if (kind == 0x13u) {
            if (bind_replay_resource_005080e0(frame, ev, static_cast<std::uint32_t>(~ev[0x10]) & 1u) == 0 &&
                !is_lesson) {
              ok = 0;
            }
          }
        }
        if (is_lesson) {
          switch (kind) {
          case 0x13u:
          case 0x14u:
          case 0x15u:
          case 0x16u:
          case 0x1cu:
            network::insert_recorded_effect_00507900(frame, ev, 0);
            break;
          case 0x17u:
            cell_at<std::uint32_t>(0x00b8e92a) = ev[4];
            break;
          case 0x18u:
            cell_at<std::int32_t>(0x00b8e92e) = static_cast<std::int8_t>(ev[4]);
            break;
          case 0x19u:
            if (ev[8] == 0) {
              network::update_replay_effects_00507c90(field_at<std::uint32_t>(ev, 4), 1);
              cell_at<std::uint32_t>(0x00b8e932) = 1;
              cell_at<std::uint8_t>(0x00b8e936) = 0;
            } else {
              cell_at<std::uint32_t>(0x00b8e932) = static_cast<std::uint32_t>(ev[8]) >> 1;
              cell_at<std::uint8_t>(0x00b8e936) = ev[8] & 1u;
            }
            break;
          case 0x1au:
            is_waypoint = true;
            break;
          case 0x1bu:
            cell_at<std::uint8_t>(0x00b8e937u + ev[4]) = (ev[5] != 0) ? 1u : 0u;
            break;
          default:
            break;
          }
        }
        if (ok == 0)
          break;
        const auto sz = static_cast<std::uint32_t>(field_at<std::uint16_t>(ev, 2));
        const auto pad = network::controller_event_alignment_005ad630(
            nr::platform::ptr_to_u32(ev) + sz);
        const auto step_bytes = static_cast<std::int32_t>(sz + pad);
        if (step_bytes <= 0)
          break;
        rem -= step_bytes;
        ev += step_bytes;
      }
      if (is_waypoint && ok == 1u) {
        auto &wp_count = cell_at<std::uint32_t>(0x00b85302);
        if (wp_count >= 0x80u) {
          ok = 0;
        } else {
          auto *const wp = main_zero_state_00761000 + (0x00b85306u - 0x00761000u) + wp_count * 0x125u;
          ++wp_count;
          field_at<std::uint32_t>(wp, 0) = frame_idx;
          field_at<std::uint32_t>(wp, 4) = frame;
          field_at<std::uint32_t>(wp, 8) = 0;
          std::memset(wp + 0x0c, 0, 0x100u);
          std::memcpy(wp + 0x10c, main_zero_state_00761000 + (0x00b8e921u - 0x00761000u), 0x19u);
          std::uint32_t cur = 0;
          while (field_at<std::uint32_t>(wp, 8) < 0x20u && next_active_effect_slot_00508050(&cur)) {
            auto *const slot_ptr = reinterpret_cast<std::uint8_t *>(cur);
            const auto idx = field_at<std::uint32_t>(wp, 8);
            field_at<std::uint32_t>(wp, 0x0c + idx * 8u) = field_at<std::uint32_t>(slot_ptr, 4);
            field_at<std::uint32_t>(wp, 0x10 + idx * 8u) = field_at<std::uint32_t>(slot_ptr, 8);
            field_at<std::uint32_t>(wp, 8) = idx + 1u;
          }
          if (cur != 0)
            ok = 0;
        }
      }
    }
    frame = network::next_controller_record_00501ea0(frame);
    ++frame_idx;
  }
  if (is_lesson)
    cell_at<std::uint8_t>(0x00b8e5b3) = 0;
  return ok;
}

// Main 005011A0: foreground phase 2 of replay load — reads tape 'RPTP' and activates replay buffer.
void __cdecl replay_load_phase2_005011a0(void *out_ok, void *req_ptr) {
  auto *const ok = reinterpret_cast<std::uint32_t *>(out_ok);
  const auto *const req = reinterpret_cast<const ReplayLoadRequest *>(req_ptr);
  *ok = 0;
  const char *open_name = nullptr;
  PapyFile *file = nullptr;
  unsigned long id = 0, ver = 0;
  long sz = 0;
  std::uint8_t hdr[0x840] = {};
  std::uint8_t wknd[0xb0] = {};
  bool rec_inited = false;
  if (req->dir != nullptr) {
    if (static_cast<int>(::fileChDir(req->dir)) == 0 &&
        !(req->mode == 1u && static_cast<int>(::fileChDir(::fileGetHomeDir())) != 0 &&
          static_cast<int>(::fileChDir("lesson")) != 0))
      goto fail;
  } else {
    if (static_cast<int>(::fileChDir(::fileGetHomeDir())) == 0 ||
        static_cast<int>(::fileChDir("replay")) == 0)
      goto fail;
  }
  open_name = req->alt_name;
  if ((!open_name || open_name[0] == '\0' || !::fileExists(open_name)) &&
      req->filename && req->filename[0] != '\0' && ::fileExists(req->filename)) {
    open_name = req->filename;
  }
  if (!open_name || !::fileExists(open_name))
    goto fail;
  if (static_cast<int>(::fileOpenRead(&file, open_name)) == 0)
    goto fail;
  if (static_cast<int>(::piffReadChunkHeader(&id, &ver, &sz, file)) != 0 &&
      id == 0x52504c59ul && ver == 5ul &&
      read_replay_header_005ad650(hdr, file) != 0) {
    set_game_background_index_0055ab30(field_at<std::int32_t>(hdr, 0x0c));
    if (read_weekend_configuration_0056e700(wknd, file) != 0 &&
        (req->mode == 1u ||
         compare_strings_006c6530(series_directory_0056c0c0(-1),
                                  reinterpret_cast<const char *>(wknd + 0x20)) == 0)) {
      std::memcpy(main_zero_state_00761000 + (0x00c0692au - 0x00761000u), wknd, 0xad);
      network::initialize_remote_client_models_005aa340();
      // Stock 005012C4 -> 005934F0: clear ambient/spotter sound timers.
      cell_at<std::uint32_t>(0x00d8c314) = 0;
      cell_at<std::uint32_t>(0x00d8c310) = 0;
      // Stock 005012CE (00574EF0 -> 00574F40 -> 00574FB0): reset driver view and
      // parse 'DRLS' chunk ('DRNT' 0xAF-byte driver entries, slot at +0xA8 in 0..47).
      network::reset_client_view_00574000();
      {
        unsigned long cid = 0, cver = 0;
        long csz = 0;
        if (static_cast<int>(::piffPeekChunkHeader(&cid, &cver, &csz, file)) != 0 &&
            cid == 0x44524c53ul) {
          if (static_cast<int>(::piffReadChunkHeader(&cid, &cver, &csz, file)) != 0 &&
              csz > 0) {
            long rem = (csz + 3L) & ~3L;
            while (rem >= 12L) {
              unsigned long scid = 0, sver = 0;
              long ssz = 0;
              if (static_cast<int>(::piffPeekChunkHeader(&scid, &sver, &ssz, file)) == 0 ||
                  ssz < 0)
                break;
              const long step = 12L + ((ssz + 3L) & ~3L);
              if (step > rem)
                break;
              if (scid == 0x44524e54ul && ssz == 0xafL) {
                std::uint8_t drnt_buf[0xb0] = {};
                if (static_cast<int>(::piffReadChunk(drnt_buf, 0x44524e54ul, sver, ssz, file)) == 0)
                  break;
                const auto slot = field_at<std::int32_t>(drnt_buf, 0xa8);
                if (slot >= 0 && slot < 48)
                  refresh_background_driver_00574020(drnt_buf);
              } else {
                if (static_cast<int>(::piffReadChunkHeader(&scid, &sver, &ssz, file)) == 0)
                  break;
                if (ssz > 0)
                  ::fileSeekFromCurrent(file, (ssz + 3L) & ~3L);
              }
              rem -= step;
            }
            if (rem > 0)
              ::fileSeekFromCurrent(file, rem);
          }
        }
      }
      // Stock 005012E2 (00574C60): instantiate foreground 3D car models & audio voices.
      load_foreground_replay_drivers_00574c60(nullptr, nullptr);
      const auto first_sess = field_at<std::int32_t>(hdr, 0x34);
      const auto last_sess = field_at<std::int32_t>(hdr, 0x38);
      auto *const bg0 = background_first_object_00538b00();
      using GetGridFn = void *(__thiscall *)(void *, std::int32_t);
      std::uint32_t grid_ok = 1;
      for (std::int32_t s = first_sess; s <= last_sess && grid_ok != 0; ++s) {
        auto *const grid = reinterpret_cast<GetGridFn>(
            (*reinterpret_cast<void **const *>(bg0))[0x2c / 4])(bg0, s);
        if (grid != nullptr)
          network::read_recorded_grid_body_005445e0(grid, nullptr, &grid_ok, &file);
      }
      if (grid_ok != 0) {
        const auto tape_bytes = field_at<std::uint32_t>(hdr, 4);
        const auto alloc_bytes = tape_bytes + 4u + ((req->mode == 2u) ? 0x400000u : 0u);
        if (network::initialize_recording_005004d0(alloc_bytes, 0) != 0) {
          // Keep 0x00B71DE8 = 0 until cb_005bb590 finishes positioning/pausing (or rollback)
          // so lessons_on_tick_004875c0 cannot push driving_school.win prematurely.
          cell_at<std::uint8_t>(0x00b71de8) = 0;
          rec_inited = true;
          crt_wide_copy_006c5ac2(
              reinterpret_cast<wchar_t *>(main_zero_state_00761000 + (0x00b70dc0u - 0x00761000u)),
              reinterpret_cast<const wchar_t *>(hdr + 0x3c));
          // Advance past any intervening chunks before 'RPTP'.
          {
            unsigned long cid = 0, cver = 0;
            long csz = 0;
            for (int skip_guard = 0; skip_guard < 32; ++skip_guard) {
              if (static_cast<int>(::piffPeekChunkHeader(&cid, &cver, &csz, file)) == 0)
                break;
              if (cid == 0x52505450ul)
                break;
              if (static_cast<int>(::piffReadChunkHeader(&cid, &cver, &csz, file)) == 0 ||
                  csz < 0)
                break;
              if (csz > 0)
                ::fileSeekFromCurrent(file, (csz + 3L) & ~3L);
            }
          }
          auto *const dst = cell_at<void *>(0x00b70db0);
          if (static_cast<int>(::piffReadChunk(dst, 0x52505450ul, 0ul, static_cast<long>(tape_bytes), file)) != 0) {
            const auto base = cell_at<std::uint32_t>(0x00b70db0);
            cell_at<std::uint32_t>(0x00b70dbc) = base;
            cell_at<std::uint32_t>(0x00b70db8) = base + tape_bytes;
            field_at<std::uint16_t>(reinterpret_cast<void *>(base), 2) = 0;
            cell_at<std::uint32_t>(0x00b8e586) = field_at<std::uint32_t>(hdr, 0);
            cell_at<std::uint32_t>(0x00b8e596) = base + tape_bytes;
            cell_at<std::uint32_t>(0x00b8e592) = 0;
            cell_at<std::uint32_t>(0x00b8e58e) = base + tape_bytes - field_at<std::uint32_t>(hdr, 8);
            cell_at<std::uint32_t>(0x00b715c4) = req->mode;
            if (static_cast<int>(::fileClose(file)) != 0) {
              file = nullptr;
              // Stock 005013A1 (00505FA0): bind lesson narration sounds (0x14), stamps (0x13),
              // scripted effects, and waypoint table (00B85302/00B85306).
              if (scan_replay_lesson_events_00505fa0() != 0) {
                *ok = 1;
                return;
              }
            }
          }
        }
      }
    }
  }
  if (rec_inited)
    network::shutdown_recording_00500730();
  if (file != nullptr)
    ::fileClose(file);
fail:
  network::client_local_queue_0055c800()->write(4, 0x7dc);
}

// Main 00500C40: foreground replay save callback.
void __cdecl replay_save_cb_00500c40(void *out_ok, void *req_ptr) {
  auto *const ok = reinterpret_cast<std::uint32_t *>(out_ok);
  const auto *const name = *reinterpret_cast<const char *const *>(req_ptr);
  const auto sel_only = *(reinterpret_cast<const std::uint8_t *>(req_ptr) + 4);
  *ok = 0;
  std::uint32_t frames = 0, bytes = 0, first = 0, last = 0;
  resolve_replay_save_range_00503db0(&frames, &bytes, &first, &last, sel_only);
  if (static_cast<std::int32_t>(bytes) > 0 &&
      static_cast<int>(::fileChDir(::fileGetHomeDir())) != 0 &&
      static_cast<int>(::fileChDir("replay")) != 0) {
    PapyFile *file = nullptr;
    if (static_cast<int>(::fileCreate(&file, name)) != 0) {
      std::uint8_t rply_chunk[16] = {};
      if (static_cast<int>(::piffStartChunk(file, reinterpret_cast<piffChunk *>(rply_chunk),
                                            0x52504c59ul, 5ul)) != 0) {
        std::uint8_t hdr[0x840] = {};
        field_at<std::uint32_t>(hdr, 0) = frames;
        field_at<std::uint32_t>(hdr, 4) = bytes;
        field_at<std::uint32_t>(hdr, 8) =
            field_at<std::uint16_t>(reinterpret_cast<const void *>(last), 0);
        field_at<std::int32_t>(hdr, 0x0c) = selected_server_model_0055ab00();
        const auto *const rec = network::client_model_record_00574370(
            static_cast<std::uint32_t>(selected_server_model_0055ab00()));
        if (rec != nullptr)
          std::memcpy(hdr + 0x10, rec, 36);
        crt_wide_copy_006c5ac2(
            reinterpret_cast<wchar_t *>(hdr + 0x3c),
            reinterpret_cast<const wchar_t *>(main_zero_state_00761000 + (0x00b70dc0u - 0x00761000u)));
        volatile std::uint32_t out_f = 0, out_e = 0;
        std::uint32_t out_i = 0;
        if (network::scan_replay_records_00504d60(out_f, out_e, out_i, first, 0xffffffffu, 1,
                                                  is_session_marker_event_00504060, nullptr, -1) != 0) {
          field_at<std::int32_t>(hdr, 0x34) =
              static_cast<std::int16_t>(field_at<std::uint16_t>(reinterpret_cast<void *>(static_cast<std::uint32_t>(out_e)), 6) << 4) >> 8;
          if (network::scan_replay_records_00504d60(out_f, out_e, out_i, last, 0xffffffffu, -1,
                                                    is_session_marker_event_00504060, nullptr, -1) != 0) {
            field_at<std::int32_t>(hdr, 0x38) =
                static_cast<std::int16_t>(field_at<std::uint16_t>(reinterpret_cast<void *>(static_cast<std::uint32_t>(out_e)), 6) << 4) >> 8;
          }
        } else {
          field_at<std::int32_t>(hdr, 0x34) = 0;
          field_at<std::int32_t>(hdr, 0x38) =
              field_at<std::int32_t>(background_configuration_0055a680(), 0x67);
        }
        const auto wlen = menus::lap_crt_wide_length_006c5c1a(nr::platform::ptr_to_u32(hdr + 0x3c));
        const auto hdr_sz = 0x3cu + wlen * 2u + (field_at<std::uint16_t>(hdr, 0x3c) != 0 ? 2u : 0u);
        if (static_cast<int>(::piffWriteChunk(file, 0x52504844ul, 1ul, static_cast<long>(hdr_sz), hdr)) != 0) {
          auto end_ptr = last + field_at<std::uint16_t>(reinterpret_cast<const void *>(last), 0);
          const auto hi = cell_at<std::uint32_t>(0x00b70db8);
          if (end_ptr > hi)
            end_ptr += cell_at<std::uint32_t>(0x00b70db0) - hi;
          if (static_cast<int>(::piffWriteChunkHeader(file, 0x52505450ul, 0ul, static_cast<long>(bytes))) != 0) {
            std::uint32_t tape_ok = 0;
            if (first < end_ptr) {
              tape_ok = write_replay_chunks_00504200(file, reinterpret_cast<const void *>(first),
                                                     static_cast<std::int32_t>(bytes));
            } else if (write_replay_chunks_00504200(file, reinterpret_cast<const void *>(first),
                                                    static_cast<std::int32_t>(hi - first)) != 0) {
              const auto lo = cell_at<std::uint32_t>(0x00b70db0);
              tape_ok = write_replay_chunks_00504200(file, reinterpret_cast<const void *>(lo),
                                                     static_cast<std::int32_t>(end_ptr - lo));
            }
            if (tape_ok != 0) {
              std::uint8_t rprs_chunk[16] = {};
              if (static_cast<int>(::piffStartChunk(file, reinterpret_cast<piffChunk *>(rprs_chunk),
                                                    0x52505253ul, 0ul)) != 0 &&
                  static_cast<int>(::piffEndChunk(file, reinterpret_cast<piffChunk *>(rprs_chunk))) != 0) {
                *ok = 1;
              }
            }
          }
        }
        if (static_cast<int>(::piffEndChunk(file, reinterpret_cast<piffChunk *>(rply_chunk))) == 0)
          *ok = 0;
      }
      if (static_cast<int>(::fileClose(file)) == 0)
        *ok = 0;
      if (*ok == 0)
        ::fileDelete(name);
    }
  }
  notify_replay_save_status_00500e00(*ok, sel_only);
  cell_at<std::uint32_t>(0x00b8e5b5) = 0;
  cell_at<std::uint8_t>(0x00b8e5b4) = 0;
}

// Main 00501460: foreground replay close callback.
void __cdecl replay_close_cb_00501460(void *, void *) {
  if (nr::physics::check_default_model_00502460() != 0)
    network::set_recording_mode_00502b50(1);
  network::shutdown_recording_00500730();
}

// Main 00411570 / 00411630: replay camera cycle lookup tables (cases 1..21).
std::uint32_t next_replay_camera_00411570(std::uint32_t cam) {
  switch (cam) {
  case 1: return 6;
  case 6: return 7;
  case 7: return 8;
  case 8: return 0xd;
  case 10: return 0xb;
  case 11: return 0xf;
  case 13: return 0xa;
  case 14: return 0x10;
  case 15: return 0xe;
  case 17: return 0x12;
  case 18: return 1;
  case 19: return 0x14;
  case 20: return 0x15;
  case 21: return 0x11;
  default: return 0x13;
  }
}

std::uint32_t prev_replay_camera_00411630(std::uint32_t cam) {
  switch (cam) {
  case 1: return 0x12;
  case 6: return 1;
  case 7: return 6;
  case 8: return 7;
  case 10: return 0xd;
  case 11: return 0xa;
  case 13: return 8;
  case 14: return 0xf;
  case 15: return 0xb;
  case 16: return 0xe;
  case 17: return 0x15;
  case 18: return 0x11;
  case 19: return 0x10;
  case 21: return 0x14;
  default: return 0x13;
  }
}

// Main 0057AB00 / 0057C5D0 / 0057C680 / 0057C410 / 0057A7E0: input profile filter & binding helpers.
void apply_input_profile_filters_0057ab00(std::uint32_t mask) {
  if ((mask & 3u) != 0)
    suspend_recording_force_feedback_00550070(0);
  auto &active = cell_at<std::uint32_t>(0x00d3b028);
  active |= mask;
  for (std::uint32_t addr = 0x00d37cc8u; addr < 0x00d39523u; addr += 0x1du) {
    if ((active & cell_at<std::uint32_t>(addr - 8u)) != 0) {
      const auto kind = cell_at<std::uint32_t>(addr);
      if (kind == 4u) {
        const auto key = cell_at<std::uint32_t>(addr + 4u) & 0xffu;
        auto &state =
            reinterpret_cast<volatile std::uint32_t *>(menus::profile_input_keys_00f5cd90)[key];
        if ((state & 2u) != 0)
          state &= ~2u;
      } else if (kind == 2u) {
        const auto btn_mask = cell_at<std::uint32_t>(addr + 4u);
        if (btn_mask != 0u && platform_active_00f5d4f0 != 0u)
          input_button_changes_00f5d4ec &= ~btn_mask;
      }
    }
  }
  rebuild_input_key_filter_0057c790();
}

void set_input_binding_mask_0057c5d0(std::int32_t slot, std::uint32_t mask) {
  cell_at<std::uint8_t>(0x00d3b025) = 1;
  cell_at<std::uint32_t>(0x00d37cc0u + static_cast<std::uint32_t>(slot) * 0x1du) = mask;
  rebuild_input_key_filter_0057c790();
}

void clear_input_binding_0057c680(std::int32_t slot) {
  cell_at<std::uint8_t>(0x00d3b025) = 1;
  cell_at<std::uint32_t>(0x00d37cc8u + static_cast<std::uint32_t>(slot) * 0x1du) = 0;
  rebuild_input_key_filter_0057c790();
}

bool find_conflicting_input_binding_0057c410(std::int32_t *out_idx, std::int32_t start,
                                             const std::uint8_t *ref) {
  for (std::int32_t i = start; i < 0xd7; ++i) {
    const auto base = 0x00d37cb8u + static_cast<std::uint32_t>(i) * 0x1du;
    auto *const ent = main_zero_state_00761000 + (base - 0x00761000u);
    if (ent == ref)
      continue;
    if ((field_at<std::uint32_t>(ent, 8) & field_at<std::uint32_t>(ref, 8)) == 0)
      continue;
    const auto kind = field_at<std::uint32_t>(ent, 0x10);
    if (kind != field_at<std::uint32_t>(ref, 0x10))
      continue;
    if ((kind == 1u && field_at<std::uint32_t>(ent, 0x14) == field_at<std::uint32_t>(ref, 0x14) &&
         ent[0x1c] == ref[0x1c]) ||
        ((kind == 2u || kind == 4u) &&
         field_at<std::uint32_t>(ent, 0x14) == field_at<std::uint32_t>(ref, 0x14) &&
         field_at<std::uint32_t>(ent, 0x18) == field_at<std::uint32_t>(ref, 0x18))) {
      *out_idx = i;
      return true;
    }
  }
  return false;
}

void resolve_input_binding_conflicts_0057a7e0(std::int32_t slot) {
  const auto *const ref = main_zero_state_00761000 +
                          (0x00d37cb8u + static_cast<std::uint32_t>(slot) * 0x1du - 0x00761000u);
  std::int32_t idx = 0;
  while (idx < 0xd7 && find_conflicting_input_binding_0057c410(&idx, idx, ref)) {
    if (cell_at<std::uint32_t>(0x00d37cc4u + static_cast<std::uint32_t>(idx) * 0x1du) != 0) {
      clear_input_binding_0057c680(idx);
    } else if (cell_at<std::uint32_t>(0x00d37cc4u + static_cast<std::uint32_t>(slot) * 0x1du) != 0) {
      clear_input_binding_0057c680(slot);
      return;
    } else {
      ++idx;
    }
  }
}

// Main 00550710: computes lateral track placement offset for resetting the driving car.
float compute_reset_lateral_00550710(float longitudinal) {
  const float scale = cell_at<float>(0x00bf6df8);
  const auto *const tbl = *reinterpret_cast<const std::uint8_t *const *volatile *>(
      track_notify_rows_00749378);
  const auto idx1 = static_cast<std::int32_t>(scale * longitudinal);
  const float left_d = field_at<float>(tbl[1], static_cast<std::uint32_t>(idx1) * 28u + 0x14u);
  const float right_d = field_at<float>(tbl[2], static_cast<std::uint32_t>(idx1) * 28u + 0x14u);
  const float center_d = field_at<float>(tbl[0], static_cast<std::uint32_t>(idx1) * 28u + 0x14u);
  if ((right_d - center_d) > (center_d - left_d))
    return right_d - 0.7f;
  return left_d + 0.7f;
}

// Main 00551480 / 00551520 / 005512F0: places the selected vehicle at (s, d, heading) on track.
void clear_selected_car_velocities_00551480() {
  const auto sel = selected_server_model_0055ab00();
  std::uint8_t *base = nullptr;
  if (in_background_005f8870()) {
    if (field_at<std::uint32_t>(server_model_interface_00562f70(static_cast<std::uint32_t>(sel)), 4) == 0)
      return;
    base = main_zero_state_00761000 + (0x00c08874u - 0x00761000u) + static_cast<std::uint32_t>(sel) * 0x32cu;
  } else {
    if (field_at<std::uint32_t>(nr::physics::get_model_record_004f5970(sel), 4) == 0)
      return;
    base = main_zero_state_00761000 + (0x00b32eecu - 0x00761000u) + static_cast<std::uint32_t>(sel) * 0x32cu;
  }
  for (std::uint32_t off = 0x160u; off <= 0x174u; off += 4u)
    field_at<std::uint32_t>(base, off) = 0;
}

// Reads a car's spawn pose (dlong, dlat, heading_rad) from track.ini's loaded
// starting_grid (0x00BDDF40, for Race) or pit_lane_map_00bdbd98 (stall_0..42, for Practice/Qual/Happy Hour).
bool lookup_track_spawn_pose(std::uint32_t slot, bool race_mode,
                             float &out_s, float &out_d, float &out_yaw) {
  auto try_grid = [&]() -> bool {
    const auto grid_count = cell_at<std::int32_t>(0x00bddf44);
    if (grid_count <= 0)
      return false;
    const auto idx = slot % static_cast<std::uint32_t>(grid_count);
    const std::uint32_t base = 0x00bddf48u + idx * 12u;
    const float s = cell_at<float>(base + 0u);
    const float d = cell_at<float>(base + 4u);
    const float h = cell_at<float>(base + 8u);
    if (s <= -500.0f)
      return false;
    out_s = s;
    out_d = d;
    out_yaw = h;
    return true;
  };
  auto try_pit = [&]() -> bool {
    const auto total = nr::physics::pit_lane_map_00bdbd98.total_entries_00536170();
    if (total <= 0)
      return false;
    const auto idx = static_cast<std::int32_t>(slot % static_cast<std::uint32_t>(total));
    const float *const entry = nr::physics::pit_lane_map_00bdbd98.entry_00536280(idx);
    if (entry == nullptr || entry[0] <= -500.0f)
      return false;
    out_s = entry[0];
    out_d = entry[1];
    out_yaw = entry[2];
    return true;
  };
  if (race_mode)
    return try_grid() || try_pit();
  return try_pit() || try_grid();
}

void write_aux_pose_state(std::uint8_t *aux, float x, float y, float z,
                          float s, float d, const float (&rot_mat)[9],
                          const std::uint32_t (&quat)[4]) {
  if (aux == nullptr)
    return;
  auto *const ps = aux + 0x164u;
  std::memset(ps, 0, 0x98u);
  float pos[3] = {x, y, z};
  float zero_vel[3] = {0.0f, 0.0f, 0.0f};
  forward_track_position_005f5a30(ps, pos);
  write_track_quaternion_005f5a60(ps, quat);
  set_track_velocity_005f5ac0(nr::platform::ptr_to_u32(ps), zero_vel, zero_vel);
  field_at<float>(ps, 0x3cu) = s;
  field_at<float>(ps, 0x40u) = d;
  for (std::uint32_t i = 0; i < 9u; ++i)
    field_at<float>(ps, 0x58u + i * 4u) = rot_mat[i];
  std::memcpy(aux + 0x04u, ps, 0x98u);
  std::memset(aux + 0x9cu, 0, 0x24u);
  field_at<std::uint8_t>(aux, 0x324u) =
      static_cast<std::uint8_t>(field_at<std::uint8_t>(aux, 0x324u) | 0x16u);
}

void ensure_client_model_embedded_car_initialized(std::uint8_t *cli_mdl) {
  if (cli_mdl == nullptr || field_at<void *>(cli_mdl, 0x57a) != nullptr)
    return;
  const auto slot = field_at<std::uint32_t>(cli_mdl, 0x5b2);
  auto *const client = network::client_model_record_00574370(slot);
  std::uint32_t key[3] = {
      car_context_004233a0(),
      client != nullptr ? field_at<std::uint32_t>(client, 0x90) : 0u,
      client != nullptr ? field_at<std::uint32_t>(client, 0x94) : 0u,
  };
  if (client != nullptr && map_car_configuration_00432cf0(key) != nullptr) {
    initialize_recorded_model_geometry_00562e80(cli_mdl);
  }
  if (field_at<void *>(cli_mdl, 0x57a) == nullptr)
    field_at<void *>(cli_mdl, 0x57a) = cli_mdl;
}

void place_ai_vehicle_at_track_pose(std::uint32_t slot, float s, float d, float yaw_offset) {
  if (slot >= 48u)
    return;
  float x = 0, y = 0, z = 0, adj_z = 0, nx = 0, ny = 0, nz = 1.0f, tx = 1.0f, ty = 0, mat = 0, sec = 0;
  nr::physics::calculate_track_coordinates_005150fa(
      &x, &y, &z, &adj_z, &nx, &ny, &nz, &tx, &ty, &mat, &sec, s, d, 0);
  float basis[9] = {}, yaw_mat[9] = {}, rot_mat[9] = {};
  float tvec[3] = {tx, ty, 0.0f};
  float nvec[3] = {nx, ny, nz};
  build_track_normal_basis_005f5e50(basis, tvec, nvec);
  build_replay_basis_005f6f20(yaw_mat, yaw_offset, 0.0f, 0.0f);
  compose_replay_basis_005f6b50(rot_mat, basis, yaw_mat);
  std::uint32_t ang[3] = {};
  extract_track_frame_angles_005f74c0(&ang[0], &ang[1], &ang[2], rot_mat);
  std::uint32_t quat[4] = {};
  build_track_quaternion_005f7200(quat, ang[0], ang[1], ang[2]);

  const auto stride = slot * 0x32cu;
  auto *const cli_aux = main_zero_state_00761000 + (0x00c087a8u - 0x00761000u) + stride;
  write_aux_pose_state(cli_aux, x, y, z + 0.35f, s, d, rot_mat, quat);
  auto *const srv_aux = main_zero_state_00761000 + (0x00b32e20u - 0x00761000u) + stride;
  write_aux_pose_state(srv_aux, x, y, z + 0.35f, s, d, rot_mat, quat);

  if (auto *const cli_mdl = server_model_interface_00562f70(slot)) {
    ensure_client_model_embedded_car_initialized(cli_mdl);
    field_at<std::uint8_t>(cli_mdl, 0x59a) = 1;
    field_at<std::uint8_t *>(cli_mdl, 0x5ae) = cli_aux + 0x164u;
    field_at<std::uint32_t>(cli_mdl, 0x1530) = ang[0];
    field_at<std::uint32_t>(cli_mdl, 0x1534) = ang[1];
    field_at<std::uint32_t>(cli_mdl, 0x1538) = ang[2];
  }
  if (auto *const srv_mdl = nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(slot))) {
    field_at<std::uint8_t *>(srv_mdl, 0x5ae) = srv_aux + 0x164u;
    if (auto *const frame = field_at<std::uint8_t *>(srv_mdl, 0x1a76))
      std::memcpy(frame, srv_aux + 0x164u, 0x98u);
  }
}

void place_selected_vehicle_005512f0(float s, float d, float yaw_offset) {
  float x = 0, y = 0, z = 0, adj_z = 0, nx = 0, ny = 0, nz = 1.0f, tx = 1.0f, ty = 0, mat = 0, sec = 0;
  nr::physics::calculate_track_coordinates_005150fa(
      &x, &y, &z, &adj_z, &nx, &ny, &nz, &tx, &ty, &mat, &sec, s, d, 0);
  float basis[9] = {}, yaw_mat[9] = {}, rot_mat[9] = {};
  float tvec[3] = {tx, ty, 0.0f};
  float nvec[3] = {nx, ny, nz};
  build_track_normal_basis_005f5e50(basis, tvec, nvec);
  build_replay_basis_005f6f20(yaw_mat, yaw_offset, 0.0f, 0.0f);
  compose_replay_basis_005f6b50(rot_mat, basis, yaw_mat);
  std::uint32_t ang[3] = {};
  extract_track_frame_angles_005f74c0(&ang[0], &ang[1], &ang[2], rot_mat);
  initialize_session_packets_00551800();
  const auto sel = selected_server_model_0055ab00();
  const auto stride = static_cast<std::uint32_t>(sel) * 0x32cu;
  auto *const cli_aux = main_zero_state_00761000 + (0x00c087a8u - 0x00761000u) + stride;
  nr::physics::initialize_model_aux_0059fa90(cli_aux);
  cell_at<std::int32_t>(0x00c08a18u + stride) = sel;
  auto *const srv_aux = main_zero_state_00761000 + (0x00b32e20u - 0x00761000u) + stride;
  if (network::context_mode_005c2d20(cell_at<const std::uint8_t *>(0x00c08194)) == 1) {
    nr::physics::initialize_model_aux_0059fa90(srv_aux);
    cell_at<std::int32_t>(0x00b33090u + stride) = sel;
  }
  clear_selected_car_velocities_00551480();
  reset_session_model_state_00550530();
  cell_at<float>(0x00bf6d40) = x;
  cell_at<float>(0x00bf6d48) = y;
  cell_at<float>(0x00bf6d50) = z + 0.5f; // Stock 0055141A: *(float*)0x006EA44C = 0.5f
  cell_at<std::uint32_t>(0x00bf6384) = 0;
  cell_at<std::uint32_t>(0x00bf6ea8) = 0;
  cell_at<std::uint32_t>(0x00bf6d44) = 0;
  cell_at<std::uint32_t>(0x00bf6d4c) = 0;
  cell_at<std::uint32_t>(0x00bf6d54) = 0;
  std::uint32_t quat[4] = {};
  build_track_quaternion_005f7200(quat, ang[0], ang[1], ang[2]);
  for (int i = 0; i < 4; ++i)
    cell_at<std::uint32_t>(0x00bf6d58u + static_cast<std::uint32_t>(i) * 4u) = quat[i];
  for (std::uint32_t off = 0x00bf6d68u; off <= 0x00bf6dc4u; off += 4u)
    cell_at<std::uint32_t>(off) = 0;
  // Main 005516AA..00551729: seed initial engine speed (rad/s = RPM * 2*pi/60)
  // and clear remaining state coordinates through 00BF6DF0.
  float init_engine_rad_s = 0.0f;
  if (auto *const ctrl = network::selected_double_controller_0051a000())
    init_engine_rad_s = field_at<float>(ctrl, 0x484) * 0.104719758f; // Main 006F59C8
  cell_at<float>(0x00bf6dc8) = init_engine_rad_s;
  for (std::uint32_t off = 0x00bf6dccu; off <= 0x00bf6df0u; off += 4u)
    cell_at<std::uint32_t>(off) = 0;
  // Main 0055172A..00551775: calibrate setup parameters (00558770), reset
  // auxiliary positions (005503D0), stop recording (00501B30), and compile
  // all 9 multi-body vehicle dynamics kernels (00551760 -> 005B2F20).
  finish_session_setup_calibration_00558770(
      main_zero_state_00761000 + (0x00c055c0u - 0x00761000u));
  set_auxiliary_positions_005503d0(-1000000.0f, -1000000.0f);
  network::stop_recording_00501b30();
  if (auto *const chassis = cell_at<void *>(0x00bf6e1c)) {
    nr::physics::multibody_compile_vehicle_005b2f20(
        chassis,
        reinterpret_cast<const float *>(
            main_zero_state_00761000 + (0x00bf6d40u - 0x00761000u)));
  }
  // Immediately publish placed pose into client/server auxiliary pos_state (+0x164)
  // and bind model+0x5AE so cameras and renderers see the car on frame 1.
  write_aux_pose_state(cli_aux, x, y, z + 0.5f, s, d, rot_mat, quat);
  write_aux_pose_state(srv_aux, x, y, z + 0.5f, s, d, rot_mat, quat);
  if (auto *const cli_mdl = server_model_interface_00562f70(static_cast<std::uint32_t>(sel))) {
    ensure_client_model_embedded_car_initialized(cli_mdl);
    field_at<std::uint8_t>(cli_mdl, 0x59a) = 1;
    field_at<std::uint8_t *>(cli_mdl, 0x5ae) = cli_aux + 0x164u;
    field_at<std::uint32_t>(cli_mdl, 0x1530) = ang[0];
    field_at<std::uint32_t>(cli_mdl, 0x1534) = ang[1];
    field_at<std::uint32_t>(cli_mdl, 0x1538) = ang[2];
  }
  if (auto *const srv_mdl = nr::physics::get_model_record_004f5970(sel)) {
    if (field_at<void *>(srv_mdl, 0x57a) == nullptr) {
      std::uint32_t key[3] = {
          car_context_004233a0(),
          field_at<std::uint32_t>(srv_mdl, 0x1216),
          field_at<std::uint32_t>(srv_mdl, 0x121a),
      };
      if (map_car_configuration_00432cf0(key) != nullptr)
        prepare_embedded_car_004f6190(srv_mdl);
      if (field_at<void *>(srv_mdl, 0x57a) == nullptr)
        field_at<void *>(srv_mdl, 0x57a) = srv_mdl;
    }
    field_at<std::uint8_t>(srv_mdl, 0x59a) = 1;
    field_at<std::uint8_t *>(srv_mdl, 0x5ae) = srv_aux + 0x164u;
  }
  // Main 00551445..00551468: enable local player physics frame (00BF6E04 = 1),
  // clear timer 00BF6F18, ensure sub-step count (00BF6E9C >= 1), and notify bg+0x43E.
  ++cell_at<std::uint32_t>(0x00bf63da);
  cell_at<std::uint8_t>(0x00bf6e04) = 1;
  cell_at<std::uint32_t>(0x00bf6f18) = 0;
  ++cell_at<std::uint32_t>(0x00c0819c);
  if (cell_at<std::uint32_t>(0x00bf6e9c) == 0u)
    cell_at<std::uint32_t>(0x00bf6e9c) = 8u;
  if (auto *const bg = server_background_interface_00538b20())
    field_at<std::uint8_t>(bg, 0x43e) = 1;
}

// Main 0059C4D0 / 0059C3B0: foreground save-game writer & dispatcher for slot 97.
void __cdecl save_game_fg_0059c4d0(void *out_ok, void *req_ptr) {
  auto *const ok = reinterpret_cast<std::uint32_t *>(out_ok);
  const auto *const req = reinterpret_cast<const char *>(req_ptr);
  *ok = 0;
  if (static_cast<int>(::fileChDir(::fileGetHomeDir())) != 0 &&
      static_cast<int>(::fileChDir(req)) != 0) {
    if (static_cast<int>(::fileChDir("savegame")) == 0) {
      if (static_cast<int>(::fileMkDir("savegame")) == 0 ||
          static_cast<int>(::fileChDir("savegame")) == 0) {
        return;
      }
    }
  }
  PapyFile *file = nullptr;
  if (static_cast<int>(::fileCreate(&file, req + 0x40)) == 0)
    return;
  if (static_cast<int>(::fileWrite(file, req + 0x80, 0x34)) != 0 &&
      static_cast<int>(::fileWrite(file, background_configuration_0055a680(), 0xad)) != 0 &&
      static_cast<int>(::fileClose(file)) != 0) {
    *ok = 1;
    return;
  }
  ::fileClose(file);
}

void save_game_0059c3b0(const char *custom_name) {
  std::uint8_t info[0xb8] = {};
  const auto st = query_save_game_info_0059c870(info + 4);
  if (st != 3u) {
    network::client_local_queue_0055c800()->write(4, 0x7f9);
    return;
  }
  field_at<std::uint32_t>(info, 0xb0) = field_at<std::uint32_t>(info, 4);
  auto *const status = reinterpret_cast<ServerModelStatus *>(background_first_object_00538b00());
  field_at<std::uint32_t>(info, 0xb4) = (status->flag_00539850() != 0) ? 1u : 0u;
  const auto sel = selected_server_model_0055ab00();
  field_at<std::int32_t>(info, 0xac) = sel;
  const auto *const rec = network::client_model_record_00574370(static_cast<std::uint32_t>(sel));
  if (rec != nullptr)
    std::memcpy(info + 0x88, rec, 36);
  if (custom_name == nullptr) {
    build_background_file_names_0059c990(
        reinterpret_cast<char *>(info + 8), reinterpret_cast<char *>(info + 0x48),
        0x40, 0x40, reinterpret_cast<const char *>(background_configuration_0055a680()));
  } else {
    build_background_replay_names_0059ca90(
        reinterpret_cast<char *>(info + 8), reinterpret_cast<char *>(info + 0x48),
        0x40, 0x40, custom_name);
  }
  std::uint32_t ok = 0;
  request_foreground_action_005f79a0(save_game_fg_0059c4d0, &ok, info + 8);
  if (ok == 1u)
    network::client_local_queue_0055c800()->write(2, 0x8ca);
  else
    network::client_local_queue_0055c800()->write(4, 0x7f9);
}

// ---- Recovered task-update callback wrappers for all 57 remaining slots ----

// Slot 000 (005BB590 -> 00500EA0): load replay file.
void __cdecl cb_005bb590(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  const char *dir =
      (p[0x200] != 0) ? reinterpret_cast<const char *>(p + 0x200) : nullptr;
  if (dir == nullptr && p[0x100] != 0) {
    const auto *const alt_dir = reinterpret_cast<const char *>(p + 0x100);
    const DWORD attrs = ::GetFileAttributesA(alt_dir);
    if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0)
      dir = alt_dir;
  }
  ReplayLoadRequest req{
      reinterpret_cast<const char *>(p + 0x100),
      dir,
      reinterpret_cast<const char *>(p),
      field_at<std::uint32_t>(p, 0x604),
  };
  network::notify_recording_observer_00504f30();
  cell_at<std::uint8_t>(0x00b71de8) = 0;
  wait_replay_editor_idle();
  suspend_foreground_requests_005f8a40();
  std::uint32_t ok = 0;
  request_foreground_action_005f79a0(replay_load_phase1_00500fd0, &ok, &req);
  if (ok == 1u) {
    set_game_background_phase_0055a4f0(1);
    if (load_replay_track_005aa870(background_configuration_0055a680()) != 0) {
      request_foreground_action_005f79a0(replay_load_phase2_005011a0, &ok, &req);
      if (ok != 0) {
        network::set_recording_position_00501f70(cell_at<std::uint32_t>(0x00b70dbc), 0, 0);
        std::uint32_t cur = 0;
        if (network::find_recorded_effect_kind_00507b90(&cur, 0x19) == 0)
          network::change_recording_playback_005024a0(0.0f, 1, 1);
      } else {
        unload_replay_track_005aa8c0();
        set_game_background_phase_0055a4f0(0);
      }
    } else {
      set_game_background_phase_0055a4f0(0);
    }
  }
  resume_foreground_requests_005f8ac0();
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

// Slot 001 (005BB5C0 -> 00500BE0): save replay file.
void __cdecl cb_005bb5c0(std::uint32_t payload) {
  if (network::recording_active_00501480() != 0)
    network::stop_recording_00501b30();
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  struct {
    const char *name;
    std::uint8_t sel_only;
  } req{reinterpret_cast<const char *>(p), p[0x100]};
  std::uint32_t ok = 0;
  request_foreground_action_005f79a0(replay_save_cb_00500c40, &ok, &req);
  if (ok == 1u && req.sel_only == 0)
    cell_at<std::uint8_t>(0x00b71de5) = 0;
}

// Slot 002 (005BB5E0 -> 00501410): close active replay and unload track.
void __cdecl cb_005bb5e0(std::uint32_t) {
  wait_replay_editor_idle();
  request_foreground_action_005f79a0(replay_close_cb_00501460, nullptr, nullptr);
  unload_replay_track_005aa8c0();
  set_game_background_index_0055ab30(-1);
  set_game_background_phase_0055a4f0(0);
}

// Slot 010 (005BB670 -> 00502C20): seek replay to start.
void __cdecl cb_005bb670(std::uint32_t) {
  network::notify_recording_observer_00504f30();
  const auto mode = cell_at<std::uint32_t>(0x00b8e59a);
  if (mode == 1u) {
    const auto saved_b8 = cell_at<std::uint8_t>(0x00b8e5b8);
    const auto saved_b4 = cell_at<std::uint32_t>(0x00b8e5b4);
    network::set_recording_mode_00502b50(1);
    cell_at<std::uint32_t>(0x00b8e5b4) = saved_b4;
    cell_at<std::uint8_t>(0x00b8e5b8) = saved_b8;
  } else if (mode != 0u) {
    return;
  }
  network::set_recording_position_00501f70(cell_at<std::uint32_t>(0x00b70dbc), 0, 0);
  cell_at<std::uint32_t>(0x00b8e5aa) = 0;
}

// Slot 011 (005BB680 -> 00502C80): seek replay to end.
void __cdecl cb_005bb680(std::uint32_t) {
  network::notify_recording_observer_00504f30();
  const auto mode = cell_at<std::uint32_t>(0x00b8e59a);
  if (mode == 1u) {
    const auto saved_b8 = cell_at<std::uint8_t>(0x00b8e5b8);
    const auto saved_b4 = cell_at<std::uint32_t>(0x00b8e5b4);
    network::set_recording_mode_00502b50(1);
    cell_at<std::uint32_t>(0x00b8e5b4) = saved_b4;
    cell_at<std::uint8_t>(0x00b8e5b8) = saved_b8;
  } else if (mode != 0u) {
    return;
  }
  const auto last = network::last_controller_record_00501f20();
  if (last == 0)
    return;
  network::seek_recording_backward_00502690(last, cell_at<std::uint32_t>(0x00b8e586) - 1u, 1.0f);
  while (network::advance_controller_playback_00503480(1)) {}
  cell_at<std::uint32_t>(0x00b8e5aa) = 0;
}

// Shared tail for slots 014 / 015 (005030E5..005031B3): jump to replay marker entry at idx.
void seek_replay_marker_entry(std::int32_t idx) {
  network::clear_recorded_seek_effects_00507890();
  auto *const entry = main_zero_state_00761000 +
                      (0x00b85306u + static_cast<std::uint32_t>(idx) * 0x125u - 0x00761000u);
  if (nr::physics::check_default_model_00502460() != 0)
    network::set_recording_mode_00502b50(1);
  network::set_recording_position_00501f70(
      field_at<std::uint32_t>(entry, 4), field_at<std::uint32_t>(entry, 0), 1);
  std::memcpy(main_zero_state_00761000 + (0x00b8e921u - 0x00761000u), entry + 0x10c, 0x19);
  cell_at<std::uint32_t>(0x00b8e5aa) = cell_at<std::uint32_t>(0x00b8e932);
  cell_at<std::uint8_t>(0x00b8e5ae) = cell_at<std::uint8_t>(0x00b8e936);
  void *model = nullptr;
  if (cell_at<std::int32_t>(0x00b8e92e) != -1)
    model = network::recorded_model_at_005aa360(field_at<std::uint32_t>(entry, 0x119));
  auto *const tr = reinterpret_cast<network::SessionTransition *>(
      main_zero_state_00761000 + (0x00b8e5bdu - 0x00761000u));
  tr->set_00568e20(cell_at<std::uint32_t>(0x00b8e92a), 0, 0.0f, model);
  network::clear_recorded_seek_effects_00507890();
  const auto eff_count = field_at<std::int32_t>(entry, 8);
  for (std::int32_t i = 0; i < eff_count; ++i) {
    auto *const pair = entry + 0x0c + static_cast<std::uint32_t>(i) * 8u;
    network::insert_recorded_effect_00507900(
        field_at<std::uint32_t>(entry, 4),
        field_at<void *>(pair, 0),
        field_at<std::uint32_t>(pair, 4));
  }
}

// Slot 014 (005BB6B0 -> 00503090): seek next replay marker.
void __cdecl cb_005bb6b0(std::uint32_t) {
  wait_replay_editor_idle();
  const auto count = cell_at<std::int32_t>(0x00b85302);
  const auto cur = cell_at<std::uint32_t>(0x00b8e59e);
  for (std::int32_t i = 0; i < count; ++i) {
    if (cell_at<std::uint32_t>(0x00b8530au + static_cast<std::uint32_t>(i) * 0x125u) > cur) {
      seek_replay_marker_entry(i);
      break;
    }
  }
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

// Slot 015 (005BB6C0 -> 005031C0): seek previous replay marker.
void __cdecl cb_005bb6c0(std::uint32_t) {
  wait_replay_editor_idle();
  const auto cur_idx = cell_at<std::int32_t>(0x00b8e5a2);
  for (std::int32_t i = cell_at<std::int32_t>(0x00b85302) - 1; i >= 0; --i) {
    const auto m_idx = cell_at<std::int32_t>(0x00b85306u + static_cast<std::uint32_t>(i) * 0x125u);
    if ((i == 0 && m_idx < cur_idx) || (m_idx + network::task_rate_005f7c50() < cur_idx)) {
      seek_replay_marker_entry(i);
      break;
    }
  }
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

// Slot 021 (005BB730 -> 00501DD0): set replay edit mark at current frame.
void __cdecl cb_005bb730(std::uint32_t) {
  if (cell_at<std::uint32_t>(0x00b8e596) != 0 && nr::physics::check_default_model_00502460() != 0) {
    cell_at<std::uint8_t>(0x00b8e5b4) = 0;
    cell_at<std::uint32_t>(0x00b8e5b5) = cell_at<std::uint32_t>(0x00b8e59e);
  }
}

// Slot 022 (005BB740 -> 00501E00): clear replay edit mark.
void __cdecl cb_005bb740(std::uint32_t) {
  cell_at<std::uint32_t>(0x00b8e5b5) = 0;
  cell_at<std::uint8_t>(0x00b8e5b4) = 0;
}

// Slot 023 (005BB750 -> 00505750): cut or delete selected replay frame range.
void __cdecl cb_005bb750(std::uint32_t payload) {
  const auto copy_to_clip = *reinterpret_cast<const std::uint8_t *>(payload);
  if (cell_at<std::uint32_t>(0x00b8e5b5) == 0 || cell_at<std::uint32_t>(0x00b8e59e) == 0)
    return;
  wait_replay_editor_idle();
  const auto cur = cell_at<std::uint32_t>(0x00b8e59e);
  const auto mark = cell_at<std::uint32_t>(0x00b8e5b5);
  const auto lo = (cur > mark) ? mark : cur;
  const auto hi_frame = (cur > mark) ? cur : mark;
  const auto prev = network::previous_record_00501ee0(lo);
  const auto next = network::next_controller_record_00501ea0(hi_frame);
  if (prev == 0 && next == 0) {
    network::client_local_queue_0055c800()->write(2, 0x86e);
    cell_at<std::uint8_t>(0x00b71de8) = 1;
    return;
  }
  const auto cut_bytes = hi_frame - lo + field_at<std::uint16_t>(reinterpret_cast<const void *>(hi_frame), 0);
  network::remove_recording_range_00507ae0(lo, lo + cut_bytes);
  const auto cut_frames = count_replay_frames_005056b0(lo, hi_frame);
  std::int32_t msg_id = 0x86f;
  if (copy_to_clip != 0) {
    network::prepare_recording_reset_00505700();
    void *clip = nullptr;
    if (menus::mem_allocate_005cfce4(&clip, cut_bytes) != 0) {
      cell_at<void *>(0x00b71dd1) = clip;
      std::memcpy(clip, reinterpret_cast<const void *>(lo), cut_bytes);
      field_at<std::uint16_t>(clip, 2) = 0;
      const auto clip_addr = nr::platform::ptr_to_u32(clip);
      cell_at<std::uint32_t>(0x00b71dd9) = cut_bytes;
      cell_at<std::uint32_t>(0x00b71dd5) =
          clip_addr + cut_bytes - field_at<std::uint16_t>(reinterpret_cast<const void *>(hi_frame), 0);
      const auto off = (lo == cur) ? 0u : (cut_frames - 1u);
      cell_at<std::uint32_t>(0x00b71ddd) = cell_at<std::uint32_t>(0x00b8e5a2) - off;
      cell_at<std::uint32_t>(0x00b71de1) = cut_frames;
      msg_id = 0x870;
      shift_replay_resources_00508640(lo, lo + cut_bytes,
                                      static_cast<std::int32_t>(clip_addr - lo));
    } else {
      network::remove_recording_events_005084f0(lo, lo + cut_bytes);
      msg_id = 0x871;
    }
  } else {
    network::remove_recording_events_005084f0(lo, lo + cut_bytes);
  }
  if (prev != 0)
    field_at<std::uint8_t>(reinterpret_cast<void *>(prev), 6) |= 1u;
  if (next != 0) {
    field_at<std::uint16_t>(reinterpret_cast<void *>(next), 2) =
        (prev != 0) ? field_at<std::uint16_t>(reinterpret_cast<const void *>(prev), 0) : 0u;
    const auto old_hi = cell_at<std::uint32_t>(0x00b70db8);
    shift_replay_resources_00508640(next, old_hi, -static_cast<std::int32_t>(cut_bytes));
    std::memmove(reinterpret_cast<void *>(lo), reinterpret_cast<const void *>(next), old_hi - next);
  }
  cell_at<std::uint32_t>(0x00b70db8) -= cut_bytes;
  if (cell_at<std::uint32_t>(0x00b8e58e) == hi_frame) {
    cell_at<std::uint32_t>(0x00b8e58e) = prev;
    cell_at<std::uint32_t>(0x00b8e596) =
        prev + field_at<std::uint16_t>(reinterpret_cast<const void *>(prev), 0);
  } else {
    cell_at<std::uint32_t>(0x00b8e58e) -= cut_bytes;
    cell_at<std::uint32_t>(0x00b8e596) -= cut_bytes;
  }
  if (cur == lo) {
    if (next == 0) {
      cell_at<std::uint32_t>(0x00b8e59e) = prev;
      --cell_at<std::uint32_t>(0x00b8e5a2);
      cell_at<std::uint32_t>(0x00b8e5b5) = prev;
    } else {
      cell_at<std::uint32_t>(0x00b8e5b5) = lo;
    }
  } else {
    cell_at<std::uint32_t>(0x00b8e59e) = (next != 0) ? lo : prev;
    cell_at<std::uint32_t>(0x00b8e5a2) =
        cell_at<std::uint32_t>(0x00b8e5a2) + ((next != 0) ? 1u : 0u) - cut_frames;
    cell_at<std::uint32_t>(0x00b8e5b5) = (next != 0) ? lo : prev;
  }
  cell_at<std::uint32_t>(0x00b8e586) -= cut_frames;
  char num[32] = {};
  char msg[64] = {};
  std::snprintf(num, sizeof(num), "%d", static_cast<int>(cut_frames));
  network::format_network_message_00619640(msg, sizeof(msg), msg_id, num);
  network::client_local_queue_0055c800()->write(2, msg);
  if (cell_at<std::uint8_t>(0x00b71de7) != 0)
    recompute_replay_effect_chain_00506400();
  else
    cell_at<std::uint8_t>(0x00b71de6) = 0;
  cell_at<std::uint8_t>(0x00b71de5) = 1;
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

// Slot 024 (005BB760 -> 00505A70): copy selected replay frame range to clipboard.
void __cdecl cb_005bb760(std::uint32_t) {
  if (cell_at<std::uint32_t>(0x00b8e5b5) == 0 || cell_at<std::uint32_t>(0x00b8e59e) == 0)
    return;
  wait_replay_editor_idle();
  const auto cur = cell_at<std::uint32_t>(0x00b8e59e);
  const auto mark = cell_at<std::uint32_t>(0x00b8e5b5);
  const auto lo = (cur > mark) ? mark : cur;
  const auto hi_frame = (cur > mark) ? cur : mark;
  const auto copy_bytes = hi_frame - lo + field_at<std::uint16_t>(reinterpret_cast<const void *>(hi_frame), 0);
  const auto copy_frames = count_replay_frames_005056b0(lo, hi_frame);
  network::prepare_recording_reset_00505700();
  void *clip = nullptr;
  if (menus::mem_allocate_005cfce4(&clip, copy_bytes) != 0) {
    cell_at<void *>(0x00b71dd1) = clip;
    const auto clip_addr = nr::platform::ptr_to_u32(clip);
    clone_replay_resources_00508390(lo, lo + copy_bytes, static_cast<std::int32_t>(clip_addr - lo));
    std::memcpy(clip, reinterpret_cast<const void *>(lo), copy_bytes);
    field_at<std::uint16_t>(clip, 2) = 0;
    cell_at<std::uint32_t>(0x00b71dd9) = copy_bytes;
    cell_at<std::uint32_t>(0x00b71dd5) =
        clip_addr + copy_bytes - field_at<std::uint16_t>(reinterpret_cast<const void *>(hi_frame), 0);
    const auto off = (lo == cur) ? 0u : (copy_frames - 1u);
    cell_at<std::uint32_t>(0x00b71ddd) = cell_at<std::uint32_t>(0x00b8e5a2) - off;
    cell_at<std::uint32_t>(0x00b71de1) = copy_frames;
    char msg[128] = {};
    std::snprintf(msg, sizeof(msg), "Copied %d frames to the clipboard", static_cast<int>(copy_frames));
    network::client_local_queue_0055c800()->write(2, msg);
  }
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

// Slot 025 (005BB770 -> 00505BC0): paste replay clipboard after current frame.
void __cdecl cb_005bb770(std::uint32_t) {
  wait_replay_editor_idle();
  const auto cur = cell_at<std::uint32_t>(0x00b8e59e);
  const auto clip = cell_at<std::uint32_t>(0x00b71dd1);
  const auto clip_bytes = cell_at<std::uint32_t>(0x00b71dd9);
  if (cur == 0 || clip == 0 || ensure_replay_buffer_space_00505e00(clip_bytes) == 0) {
    network::client_local_queue_0055c800()->write(2, "No tape on clipboard, or could not paste");
    cell_at<std::uint8_t>(0x00b71de8) = 1;
    return;
  }
  const auto cur_now = cell_at<std::uint32_t>(0x00b8e59e);
  field_at<std::uint16_t>(reinterpret_cast<void *>(cur_now), 6) |= 1u;
  const auto next = network::next_controller_record_00501ea0(cur_now);
  const auto clip_last = cell_at<std::uint32_t>(0x00b71dd5);
  if (next != 0) {
    field_at<std::uint16_t>(reinterpret_cast<void *>(next), 2) =
        field_at<std::uint16_t>(reinterpret_cast<const void *>(clip_last), 0);
  }
  const auto ins_addr = cur_now + field_at<std::uint16_t>(reinterpret_cast<const void *>(cur_now), 0);
  const auto old_hi = cell_at<std::uint32_t>(0x00b70db8);
  const auto tail = static_cast<std::int32_t>(old_hi - ins_addr);
  if (tail > 0) {
    std::memmove(reinterpret_cast<void *>(ins_addr + clip_bytes),
                 reinterpret_cast<const void *>(ins_addr), static_cast<std::size_t>(tail));
    shift_replay_resources_00508640(ins_addr, old_hi, static_cast<std::int32_t>(clip_bytes));
    shift_active_effects_00507fb0(ins_addr, old_hi, static_cast<std::int32_t>(clip_bytes));
  }
  std::memcpy(reinterpret_cast<void *>(ins_addr), reinterpret_cast<const void *>(clip), clip_bytes);
  clone_replay_resources_00508390(clip, clip + clip_bytes, static_cast<std::int32_t>(ins_addr - clip));
  field_at<std::uint16_t>(reinterpret_cast<void *>(ins_addr), 2) =
      field_at<std::uint16_t>(reinterpret_cast<const void *>(cur_now), 0);
  const auto last_pasted =
      ins_addr + clip_bytes - field_at<std::uint16_t>(reinterpret_cast<const void *>(clip_last), 0);
  field_at<std::uint16_t>(reinterpret_cast<void *>(last_pasted), 6) |= 1u;
  const auto paste_frames = cell_at<std::uint32_t>(0x00b71de1);
  cell_at<std::uint32_t>(0x00b8e586) += paste_frames;
  const auto fix = [&](std::uint32_t addr) {
    auto &v = cell_at<std::uint32_t>(addr);
    if (v >= ins_addr && v <= old_hi)
      v += clip_bytes;
  };
  fix(0x00b70db8);
  fix(0x00b8e58e);
  fix(0x00b8e592);
  fix(0x00b8e596);
  if (cell_at<std::uint32_t>(0x00b8e58e) == cur_now) {
    cell_at<std::uint32_t>(0x00b8e58e) =
        cell_at<std::uint32_t>(0x00b70db8) -
        field_at<std::uint16_t>(reinterpret_cast<const void *>(clip_last), 0);
  }
  char msg[128] = {};
  std::snprintf(msg, sizeof(msg), "Pasted %d frames.", static_cast<int>(paste_frames));
  network::client_local_queue_0055c800()->write(2, msg);
  if (cell_at<std::uint8_t>(0x00b71de7) != 0)
    recompute_replay_effect_chain_00506400();
  else
    cell_at<std::uint8_t>(0x00b71de6) = 0;
  cell_at<std::uint8_t>(0x00b71de5) = 1;
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

// Slot 026 (005BB780 -> 00502720): seek replay to normalized fraction [0..1].
void __cdecl cb_005bb780(std::uint32_t payload) {
  const float frac = *reinterpret_cast<const float *>(payload);
  network::notify_recording_observer_00504f30();
  const auto mode = cell_at<std::uint32_t>(0x00b8e59a);
  std::uint32_t prev_frame = 0;
  std::int32_t prev_idx = 0;
  if (mode == 1u) {
    prev_frame = cell_at<std::uint32_t>(0x00b8e59e);
    prev_idx = cell_at<std::int32_t>(0x00b8e5a2);
    const auto saved_b4 = cell_at<std::uint32_t>(0x00b8e5b4);
    const auto saved_b8 = cell_at<std::uint8_t>(0x00b8e5b8);
    network::set_recording_mode_00502b50(1);
    cell_at<std::uint32_t>(0x00b8e5b4) = saved_b4;
    cell_at<std::uint8_t>(0x00b8e5b8) = saved_b8;
  } else if (mode != 0u) {
    return;
  }
  const auto total = cell_at<std::int32_t>(0x00b8e586);
  std::int32_t target = static_cast<std::int32_t>(static_cast<float>(total - 1) * frac);
  if (target >= total - 5)
    target = total - 5;
  if (target < 0)
    target = 0;
  std::uint32_t anchor = (frac > 0.5f) ? network::last_controller_record_00501f20()
                                       : cell_at<std::uint32_t>(0x00b70dbc);
  std::int32_t anchor_idx = (frac > 0.5f) ? (total - 1) : 0;
  if (anchor == 0)
    return;
  if (prev_frame != 0 && std::abs(target - prev_idx) < std::abs(target - anchor_idx)) {
    anchor = prev_frame;
    anchor_idx = prev_idx;
  }
  const auto frame = step_replay_to_index_00502820(
      static_cast<std::uint32_t>(target), anchor, static_cast<std::uint32_t>(anchor_idx));
  network::set_recording_position_00501f70(frame, static_cast<std::uint32_t>(target), 0);
  cell_at<std::uint32_t>(0x00b8e5aa) = 0;
}

// Slot 027 (005BB7A0 -> 00500B20): set replay description wide string at 00B70DC0.
void __cdecl cb_005bb7a0(std::uint32_t payload) {
  if (nr::physics::default_model_ready_00500800() == 0)
    return;
  wait_replay_editor_idle();
  const auto *const text = reinterpret_cast<const wchar_t *>(payload);
  auto *const dst = reinterpret_cast<wchar_t *>(
      main_zero_state_00761000 + (0x00b70dc0u - 0x00761000u));
  if (text == nullptr || text[0] == L'\0') {
    dst[0] = L'\0';
  } else if (menus::lap_crt_wide_length_006c5c1a(payload) < 0x400u) {
    crt_wide_copy_006c5ac2(dst, text);
  }
  cell_at<std::uint8_t>(0x00b71de5) = 1;
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

// Slots 028..037: replay effect insertion callbacks (005BB7B0..005BB8F0).
void __cdecl cb_005bb7b0(std::uint32_t payload) {
  const auto frame = cell_at<std::uint32_t>(0x00b8e59e);
  if (frame == 0)
    return;
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  insert_stamp_effect_00506680(0, frame, reinterpret_cast<const char *>(p), p[0x20],
                               field_at<std::uint16_t>(p, 0x21), field_at<std::uint16_t>(p, 0x23),
                               field_at<std::uint32_t>(p, 0x25), field_at<std::uint32_t>(p, 0x29),
                               static_cast<std::uint8_t>(field_at<std::uint32_t>(p, 0x2d)), 0);
}

void __cdecl cb_005bb7e0(std::uint32_t payload) {
  const auto frame = cell_at<std::uint32_t>(0x00b8e59e);
  if (frame == 0)
    return;
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  insert_sound_effect_00506aa0(0, frame, reinterpret_cast<const char *>(p), p[0x20], 0);
}

void __cdecl cb_005bb800(std::uint32_t payload) {
  const auto frame = cell_at<std::uint32_t>(0x00b8e59e);
  if (frame == 0)
    return;
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  insert_text_effect_00506bb0(0, frame, reinterpret_cast<const wchar_t *>(p),
                              field_at<std::uint16_t>(p, 0x1000), field_at<std::uint16_t>(p, 0x1002),
                              field_at<std::uint16_t>(p, 0x1004), p[0x1006],
                              field_at<std::uint32_t>(p, 0x1007), field_at<std::uint32_t>(p, 0x100b));
}

void __cdecl cb_005bb840(std::uint32_t payload) {
  const auto frame = cell_at<std::uint32_t>(0x00b8e59e);
  if (frame == 0)
    return;
  const auto *const p = reinterpret_cast<const std::uint32_t *>(payload);
  network::notify_recording_observer_00504f30();
  wait_replay_editor_idle();
  std::uint32_t cur = 0;
  if (network::find_recorded_effect_kind_00507b90(&cur, 0x16) != 0) {
    network::client_local_queue_0055c800()->write(2, "Can not have overlapping fade items.");
    cell_at<std::uint8_t>(0x00b71de8) = 1;
    return;
  }
  network::begin_controller_event_00501870(0x16);
  auto *const buf = static_cast<std::uint8_t *>(network::reserve_controller_event_00501a20(5));
  if (buf != nullptr) {
    field_at<std::uint32_t>(buf, 0) = p[0];
    buf[4] = (p[1] == 0) ? 1u : 0u;
    network::commit_controller_event_00501a40();
    if (cell_at<std::uint8_t>(0x00b71dd0) != 0 && splice_staged_effect_00506790(0, frame, 0) != 0) {
      cell_at<std::uint8_t>(0x00b71de8) = 1;
      return;
    }
  } else {
    network::commit_controller_event_00501a40();
  }
  network::client_local_queue_0055c800()->write(2, "Could not insert fade item");
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

void __cdecl cb_005bb860(std::uint32_t payload) {
  const auto frame = cell_at<std::uint32_t>(0x00b8e59e);
  if (frame == 0)
    return;
  const auto val = *reinterpret_cast<const std::uint8_t *>(payload);
  network::notify_recording_observer_00504f30();
  wait_replay_editor_idle();
  std::uint32_t cur = 0;
  if (network::find_recorded_effect_kind_00507b90(&cur, 0x17) == 0) {
    network::begin_controller_event_00501870(0x17);
    auto *const buf = static_cast<std::uint8_t *>(network::reserve_controller_event_00501a20(2));
    if (buf != nullptr) {
      buf[0] = val;
      buf[1] = 0;
      network::commit_controller_event_00501a40();
      if (cell_at<std::uint8_t>(0x00b71dd0) != 0)
        splice_staged_effect_00506790(0, frame, 0);
    } else {
      network::commit_controller_event_00501a40();
    }
  }
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

void __cdecl cb_005bb880(std::uint32_t payload) {
  const auto frame = cell_at<std::uint32_t>(0x00b8e59e);
  if (frame == 0)
    return;
  const auto val = *reinterpret_cast<const std::uint8_t *>(payload);
  network::notify_recording_observer_00504f30();
  wait_replay_editor_idle();
  std::uint32_t cur = 0;
  if (network::find_recorded_effect_kind_00507b90(&cur, 0x18) == 0) {
    network::begin_controller_event_00501870(0x18);
    auto *const buf = static_cast<std::uint8_t *>(network::reserve_controller_event_00501a20(2));
    if (buf != nullptr) {
      buf[0] = val;
      buf[1] = 0;
      network::commit_controller_event_00501a40();
      if (cell_at<std::uint8_t>(0x00b71dd0) != 0)
        splice_staged_effect_00506790(0, frame, 0);
    } else {
      network::commit_controller_event_00501a40();
    }
  }
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

void __cdecl cb_005bb8a0(std::uint32_t payload) {
  const auto frame = cell_at<std::uint32_t>(0x00b8e59e);
  if (frame == 0)
    return;
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  network::notify_recording_observer_00504f30();
  wait_replay_editor_idle();
  network::begin_controller_event_00501870(0x19);
  auto *const buf = static_cast<std::uint8_t *>(network::reserve_controller_event_00501a20(6));
  if (buf != nullptr) {
    std::memset(buf, 0, 6);
    field_at<std::uint32_t>(buf, 0) = field_at<std::uint32_t>(p, 5);
    buf[4] = static_cast<std::uint8_t>((p[0] << 1) | ((p[4] != 0) ? 1u : 0u));
    network::commit_controller_event_00501a40();
    if (cell_at<std::uint8_t>(0x00b71dd0) != 0)
      splice_staged_effect_00506790(0, frame, 0);
  } else {
    network::commit_controller_event_00501a40();
  }
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

void __cdecl cb_005bb8c0(std::uint32_t) {
  const auto frame = cell_at<std::uint32_t>(0x00b8e59e);
  if (frame == 0)
    return;
  network::notify_recording_observer_00504f30();
  wait_replay_editor_idle();
  network::begin_controller_event_00501870(0x1a);
  network::commit_controller_event_00501a40();
  if (cell_at<std::uint8_t>(0x00b71dd0) != 0)
    splice_staged_effect_00506790(0, frame, 0);
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

void __cdecl cb_005bb8d0(std::uint32_t payload) {
  const auto frame = cell_at<std::uint32_t>(0x00b8e59e);
  if (frame == 0)
    return;
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  network::notify_recording_observer_00504f30();
  wait_replay_editor_idle();
  network::begin_controller_event_00501870(0x1b);
  auto *const buf = static_cast<std::uint8_t *>(network::reserve_controller_event_00501a20(3));
  if (buf != nullptr) {
    buf[0] = static_cast<std::uint8_t>(field_at<std::uint32_t>(p, 1));
    buf[1] = (p[0] != 0) ? 1u : 0u;
    buf[2] = 0;
    network::commit_controller_event_00501a40();
    if (cell_at<std::uint8_t>(0x00b71dd0) != 0)
      splice_staged_effect_00506790(0, frame, 0);
  } else {
    network::commit_controller_event_00501a40();
  }
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

void __cdecl cb_005bb8f0(std::uint32_t payload) {
  const auto frame = cell_at<std::uint32_t>(0x00b8e59e);
  if (frame == 0)
    return;
  const auto *const p = reinterpret_cast<const std::uint32_t *>(payload);
  network::notify_recording_observer_00504f30();
  wait_replay_editor_idle();
  std::uint32_t cur = 0;
  if (network::find_recorded_effect_kind_00507b90(&cur, 0x1c) != 0) {
    network::client_local_queue_0055c800()->write(2, "Can not have overlapping volume fade items.");
    cell_at<std::uint8_t>(0x00b71de8) = 1;
    return;
  }
  network::begin_controller_event_00501870(0x1c);
  auto *const buf = static_cast<std::uint8_t *>(network::reserve_controller_event_00501a20(0x0c));
  if (buf != nullptr) {
    std::memset(buf, 0, 0x0c);
    field_at<std::uint32_t>(buf, 0) = p[1];
    field_at<std::uint32_t>(buf, 4) = p[0];
    network::commit_controller_event_00501a40();
    if (cell_at<std::uint8_t>(0x00b71dd0) != 0 && splice_staged_effect_00506790(0, frame, 0) != 0) {
      cell_at<std::uint8_t>(0x00b71de8) = 1;
      return;
    }
  } else {
    network::commit_controller_event_00501a40();
  }
  network::client_local_queue_0055c800()->write(2, "Could not insert volume fade item");
  cell_at<std::uint8_t>(0x00b71de8) = 1;
}

// Slots 038..041: replay effect deletion & replacement (005BB910..005BB970).
void __cdecl cb_005bb910(std::uint32_t payload) {
  delete_replay_effect_005072c0(*reinterpret_cast<const std::uint32_t *>(payload));
}

void __cdecl cb_005bb920(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  const auto ev_addr = field_at<std::uint32_t>(p, 0x31);
  const auto frame = find_frame_for_effect_00507270(ev_addr);
  std::uint32_t res_node = 0;
  std::uint32_t emb_mode = 0;
  if (network::find_recorded_resource_00508600(&res_node, ev_addr) != 0 && res_node != 0)
    emb_mode = field_at<std::uint32_t>(reinterpret_cast<const void *>(res_node), 0x0c);
  if (frame != 0 && delete_replay_effect_005072c0(ev_addr) != 0) {
    insert_stamp_effect_00506680(0, frame, reinterpret_cast<const char *>(p), p[0x20],
                                 field_at<std::uint16_t>(p, 0x21), field_at<std::uint16_t>(p, 0x23),
                                 field_at<std::uint32_t>(p, 0x25), field_at<std::uint32_t>(p, 0x29),
                                 static_cast<std::uint8_t>(field_at<std::uint32_t>(p, 0x2d)), emb_mode);
  }
}

void __cdecl cb_005bb950(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  const auto ev_addr = field_at<std::uint32_t>(p, 0x21);
  const auto frame = find_frame_for_effect_00507270(ev_addr);
  std::uint32_t res_node = 0;
  std::uint32_t emb_mode = 0;
  if (network::find_recorded_resource_00508600(&res_node, ev_addr) != 0 && res_node != 0)
    emb_mode = field_at<std::uint32_t>(reinterpret_cast<const void *>(res_node), 0x0c);
  if (frame != 0 && delete_replay_effect_005072c0(ev_addr) != 0)
    insert_sound_effect_00506aa0(0, frame, reinterpret_cast<const char *>(p), p[0x20], emb_mode);
}

void __cdecl cb_005bb970(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  const auto ev_addr = field_at<std::uint32_t>(p, 0x100f);
  const auto frame = find_frame_for_effect_00507270(ev_addr);
  if (frame != 0 && delete_replay_effect_005072c0(ev_addr) != 0) {
    insert_text_effect_00506bb0(0, frame, reinterpret_cast<const wchar_t *>(p),
                                field_at<std::uint16_t>(p, 0x1000), field_at<std::uint16_t>(p, 0x1002),
                                field_at<std::uint16_t>(p, 0x1004), p[0x1006],
                                field_at<std::uint32_t>(p, 0x1007), field_at<std::uint32_t>(p, 0x100b));
  }
}

// Slots 042..047: in-place replay effect property editors (005BB9C0..005BBA60).
void __cdecl cb_005bb9c0(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint32_t *>(payload);
  auto *const ev = reinterpret_cast<std::uint8_t *>(p[2]);
  field_at<std::uint32_t>(ev, 4) = p[0];
  ev[8] = static_cast<std::uint8_t>((ev[8] & ~1u) | ((p[1] == 0) ? 1u : 0u));
  if (effect_needs_recompute_00506a20(0x16))
    recompute_replay_effect_chain_00506400();
  cell_at<std::uint8_t>(0x00b71de5) = 1;
}

void __cdecl cb_005bb9e0(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint32_t *>(payload);
  auto *const ev = reinterpret_cast<std::uint8_t *>(p[1]);
  ev[4] = static_cast<std::uint8_t>(p[0]);
  if (effect_needs_recompute_00506a20(0x17))
    recompute_replay_effect_chain_00506400();
  cell_at<std::uint8_t>(0x00b71de5) = 1;
}

void __cdecl cb_005bba00(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint32_t *>(payload);
  auto *const ev = reinterpret_cast<std::uint8_t *>(p[1]);
  ev[4] = static_cast<std::uint8_t>(p[0]);
  if (effect_needs_recompute_00506a20(0x18))
    recompute_replay_effect_chain_00506400();
  cell_at<std::uint8_t>(0x00b71de5) = 1;
}

void __cdecl cb_005bba20(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  auto *const ev = field_at<std::uint8_t *>(p, 9);
  ev[8] = static_cast<std::uint8_t>((p[0] << 1) | (p[4] & 1u));
  field_at<std::uint32_t>(ev, 4) = field_at<std::uint32_t>(p, 5);
  if (effect_needs_recompute_00506a20(0x19))
    recompute_replay_effect_chain_00506400();
  cell_at<std::uint8_t>(0x00b71de5) = 1;
}

void __cdecl cb_005bba40(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  auto *const ev = field_at<std::uint8_t *>(p, 5);
  ev[4] = static_cast<std::uint8_t>(field_at<std::uint32_t>(p, 1));
  ev[5] = p[0];
  if (effect_needs_recompute_00506a20(0x1b))
    recompute_replay_effect_chain_00506400();
  cell_at<std::uint8_t>(0x00b71de5) = 1;
}

void __cdecl cb_005bba60(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint32_t *>(payload);
  auto *const ev = reinterpret_cast<std::uint8_t *>(p[2]);
  field_at<std::uint32_t>(ev, 4) = p[1];
  field_at<std::uint32_t>(ev, 8) = p[0];
  if (effect_needs_recompute_00506a20(0x1c))
    recompute_replay_effect_chain_00506400();
  cell_at<std::uint8_t>(0x00b71de5) = 1;
}

// Slots 048 / 049 (005BBA80 -> 00503300, 005BBAA0 -> 005033D0): seek next/prev replay event by kind.
void __cdecl cb_005bba80(std::uint32_t payload) {
  const auto next = network::next_controller_record_00501ea0(cell_at<std::uint32_t>(0x00b8e59e));
  if (next == 0)
    return;
  struct {
    std::uint32_t skip_frame;
    std::uint16_t kind;
  } ctx{next, *reinterpret_cast<const std::uint16_t *>(payload)};
  volatile std::uint32_t out_f = 0, out_e = 0;
  std::uint32_t out_i = 0;
  if (network::scan_replay_records_00504d60(
          out_f, out_e, out_i, next, cell_at<std::uint32_t>(0x00b8e5a2) + 1u, 1,
          match_replay_event_kind_005033a0, &ctx, -1) != 0) {
    const bool was_paused = (cell_at<std::uint32_t>(0x00b8e5aa) == 0);
    network::set_recording_mode_00502b50(1);
    network::set_recording_position_00501f70(out_f, out_i, 1);
    if (was_paused)
      network::change_recording_playback_005024a0(0.0f, 0, 1);
  }
}

void __cdecl cb_005bbaa0(std::uint32_t payload) {
  const auto prev = network::previous_record_00501ee0(cell_at<std::uint32_t>(0x00b8e59e));
  if (prev == 0)
    return;
  struct {
    std::uint32_t skip_frame;
    std::uint16_t kind;
  } ctx{prev, *reinterpret_cast<const std::uint16_t *>(payload)};
  volatile std::uint32_t out_f = 0, out_e = 0;
  std::uint32_t out_i = 0;
  if (network::scan_replay_records_00504d60(
          out_f, out_e, out_i, prev, cell_at<std::uint32_t>(0x00b8e5a2) - 1u, -1,
          match_replay_event_kind_005033a0, &ctx, -1) != 0) {
    const bool was_paused = (cell_at<std::uint32_t>(0x00b8e5aa) == 0);
    network::set_recording_mode_00502b50(1);
    network::set_recording_position_00501f70(out_f, out_i, 1);
    if (was_paused)
      network::change_recording_playback_005024a0(0.0f, 0, 1);
  }
}

// Slots 051 / 052 (005BBB10..005BBB66 / 005BBB70..005BBBC6): cycle next/previous camera
// on recording_transition_00503470 (replay, 0.2f) or default_session_transition_0055a610 (live, 0.0f).
void __cdecl cb_005bbb10(std::uint32_t) {
  (void)game_background_phase_0055a5a0();
  if (nr::physics::check_default_model_00502460() != 0) {
    auto *const tr = network::recording_transition_00503470();
    tr->set_linked_00568d10(next_replay_camera_00411570(field_at<std::uint32_t>(tr, 4)), 0, 0.2f);
  } else {
    auto *const tr = network::default_session_transition_0055a610();
    tr->set_linked_00568d10(next_replay_camera_00411570(field_at<std::uint32_t>(tr, 4)), 0, 0.0f);
  }
}

void __cdecl cb_005bbb70(std::uint32_t) {
  (void)game_background_phase_0055a5a0();
  if (nr::physics::check_default_model_00502460() != 0) {
    auto *const tr = network::recording_transition_00503470();
    tr->set_linked_00568d10(prev_replay_camera_00411630(field_at<std::uint32_t>(tr, 4)), 0, 0.2f);
  } else {
    auto *const tr = network::default_session_transition_0055a610();
    tr->set_linked_00568d10(prev_replay_camera_00411630(field_at<std::uint32_t>(tr, 4)), 0, 0.0f);
  }
}

// Slots 061..065: input profile binding and filter commands (005BAF40..005BAFB0).
void __cdecl cb_005baf40(std::uint32_t) { reset_input_profile_bindings_0057a500(); }
void __cdecl cb_005baf50(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::int32_t *>(payload);
  begin_input_binding_capture_0057a870(p[0], p[1]);
}
void __cdecl cb_005baf70(std::uint32_t) { clear_invalid_input_axis_bindings_0057a740(); }
void __cdecl cb_005baf80(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint32_t *>(payload);
  const auto clear_mask = p[0] & ~p[1];
  if (clear_mask != 0)
    clear_input_profile_filters_0057ab90(clear_mask);
  if (p[1] != 0)
    apply_input_profile_filters_0057ab00(p[1]);
}
void __cdecl cb_005bafb0(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::int32_t *>(payload);
  const auto count = p[0];
  for (std::int32_t i = 0; i < count; ++i)
    set_input_binding_mask_0057c5d0(p[1 + i * 2], static_cast<std::uint32_t>(p[2 + i * 2]));
  for (std::int32_t i = 0; i < count; ++i) {
    if (p[2 + i * 2] != 0)
      resolve_input_binding_conflicts_0057a7e0(p[1 + i * 2]);
  }
  clear_invalid_input_axis_bindings_0057a740();
}

// Slot 077 (005BB0F0 -> 0057A520): set input flag byte at 00D3B02C.
void __cdecl cb_005bb0f0(std::uint32_t payload) {
  cell_at<std::uint8_t>(0x00d3b02c) = *reinterpret_cast<const std::uint8_t *>(payload);
}

// Slot 082 (005BB150 -> 00559840): apply car setup bytes to 00C055C0.
void __cdecl cb_005bb150(std::uint32_t payload) {
  const auto *const p = reinterpret_cast<const std::uint8_t *>(payload);
  if (p[0xefd] == 0)
    return;
  auto *const dst = main_zero_state_00761000 + (0x00c055c0u - 0x00761000u);
  if (p != dst)
    std::memcpy(dst, p, 0xefd);
  if (network::model_frame_enabled_00551880() != 0)
    initialize_session_packets_00551800();
  network::initialize_selected_double_00550c60();
}

// Slot 083 (005BB170 -> 005507E0): tow / reset driving car back onto track.
void __cdecl cb_005bb170(std::uint32_t) {
  if (game_background_request_0055a5c0() != 3)
    return;
  const auto sel = static_cast<std::uint32_t>(selected_server_model_0055ab00());
  auto *const mdl = server_model_interface_00562f70(sel);
  if (field_at<std::uint32_t>(mdl, 4) == 0)
    return;
  network::stop_recording_00501b30();
  network::reset_model_packet_00563080(mdl, 1);
  network::initialize_selected_double_00550c60();
  prepare_phase_four_setup_00550c40();
  reset_recorded_banks_005512d0();
  const auto *const pos_obj = field_at<const std::uint8_t *>(mdl, 0x5ae);
  const float s = field_at<float>(pos_obj, 0x3c);
  place_selected_vehicle_005512f0(s, compute_reset_lateral_00550710(s), 0.0f);
  using HookFn = void(__cdecl *)();
  if (auto *const hook = cell_at<HookFn>(0x00bf63c4))
    hook();
}

// Slot 086 (005BB1A0 -> 00525B30): apply vehicle auxiliary command on 00BD1130.
void __cdecl cb_005bb1a0(std::uint32_t payload) {
  reinterpret_cast<VehicleAuxiliaryControl *>(
      main_zero_state_00761000 + (0x00bd1130u - 0x00761000u))
      ->apply_command_005237d0(reinterpret_cast<const void *>(payload));
}

// Slot 087 (005BB1B0 -> 00451550 -> 00447A30): push command word onto 0089D068 queue.
void __cdecl cb_005bb1b0(std::uint32_t payload) {
  const auto val = *reinterpret_cast<const std::uint32_t *>(payload);
  auto *const q = main_zero_state_00761000 + (0x0089d068u - 0x00761000u);
  auto &count = field_at<std::uint32_t>(q, 0xe5);
  auto *const node = field_at<std::uint8_t *>(q, 0xd9);
  if (count == 0x10u || node == nullptr)
    return;
  auto *const head = field_at<std::uint8_t *>(q, 0xdd);
  if (head == nullptr) {
    field_at<std::uint8_t *>(q, 0xdd) = node;
    field_at<std::uint8_t *>(q, 0xd9) = field_at<std::uint8_t *>(node, 4);
    field_at<std::uint8_t *>(node, 4) = nullptr;
    field_at<std::uint8_t *>(node, 8) = nullptr;
  } else {
    auto *const tail = field_at<std::uint8_t *>(q, 0xe1);
    field_at<std::uint8_t *>(tail, 4) = node;
    field_at<std::uint8_t *>(q, 0xd9) = field_at<std::uint8_t *>(node, 4);
    field_at<std::uint8_t *>(node, 8) = tail;
    field_at<std::uint8_t *>(node, 4) = nullptr;
  }
  field_at<std::uint8_t *>(q, 0xe1) = node;
  field_at<std::uint32_t>(node, 0) = val;
  ++count;
}

// Slot 097 (005BC0D0 -> 0059C3A0 / 0059C620 -> 0059C3B0): save game / named save.
void __cdecl cb_005bc0d0(std::uint32_t payload) {
  const auto *const name = reinterpret_cast<const char *>(payload);
  save_game_0059c3b0((name != nullptr && name[0] != '\0') ? name : nullptr);
}

// Slot 106 (005BB280 -> 00550930 + 004503A0): enter driving mode & notify 0089D068.
void __cdecl cb_005bb280(std::uint32_t) {
  const auto req = game_background_request_0055a5c0();
  if (req == 3) {
    // Re-entering driving.win while already in driving mode: ensure driving
    // input filters and force feedback are re-enabled (driving_on_close mutes them).
    suspend_recording_force_feedback_00550070(0);
    set_control_pair_override_005500b0(0);
    apply_input_profile_filters_0057ab00(0x03u);
    return;
  }
  if (req != 0)
    return;
  set_game_background_request_0055a5b0(3);
  network::set_recording_mode_00502b50(1);
  network::stop_recording_00501b30();
  const auto sel = static_cast<std::uint32_t>(selected_server_model_0055ab00());
  auto *const mdl = server_model_interface_00562f70(sel);
  ensure_client_model_embedded_car_initialized(mdl);
  network::default_session_transition_0055a610()->set_00568e20(1, 0, 0.0f, mdl);
  const auto kind = network::selected_session_kind_00567280();
  const std::uint32_t reset_flag = (kind == 5 || kind == 7) ? 0u : 1u;
  network::reset_model_packet_00563080(mdl, reset_flag);
  prepare_phase_four_setup_00550c40();
  network::initialize_selected_double_00550c60();
  reset_recorded_banks_005512d0();
  using HookFn = void(__cdecl *)();
  if (auto *const hook = cell_at<HookFn>(0x00bf63c4))
    hook();
  auto *const bg = static_cast<std::uint8_t *>(server_background_interface_00538b20());
  if (network::model_frame_enabled_00551880() == 0 &&
      network::record_controller_has_position_00541060(bg) != 0) {
    const auto *const pos = network::record_controller_position_005410f0(bg);
    place_selected_vehicle_005512f0(
        field_at<float>(pos, 0), field_at<float>(pos, 4), field_at<float>(pos, 8));
    network::reset_record_controller_position_00541080(bg, nullptr);
    field_at<std::uint32_t>(mdl, 0x1518) = 0;
    suspend_recording_force_feedback_00550070(0);
    cell_at<std::uint8_t>(0x00bf6f34) = 1;
  }
  network::reset_record_controller_position_00541080(bg, nullptr);

  // Offline local-host fallback: if the server has not yet published a record-controller
  // spawn pose, place the player car (and any active AI cars without a pose) at their
  // track.ini pit-stall / starting-grid coordinates immediately.
  auto *const ctx = cell_at<std::uint8_t *>(0x00c08194);
  if (ctx != nullptr && network::context_mode_005c2d20(ctx) == 1) {
    const bool is_race = (kind == 7);
    if (network::model_frame_enabled_00551880() == 0) {
      float s = 0.0f, d = 0.0f, yaw = 0.0f;
      if (!lookup_track_spawn_pose(sel, is_race, s, d, yaw)) {
        if (auto *const srv_mdl = nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(sel))) {
          if (auto *const phys = field_at<const std::uint8_t *>(srv_mdl, 0x5ae)) {
            s = field_at<float>(phys, 0x3c);
            d = field_at<float>(phys, 0x40);
          }
        }
      }
      place_selected_vehicle_005512f0(s, d, yaw);
      if (mdl != nullptr)
        field_at<std::uint32_t>(mdl, 0x1518) = 0;
      cell_at<std::uint8_t>(0x00bf6f34) = 1;
    }
    for (std::uint32_t i = 0; i < 48u; ++i) {
      if (i == sel)
        continue;
      auto *const srv_mdl = nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(i));
      if (srv_mdl == nullptr || field_at<std::uint32_t>(srv_mdl, 4) == 0u)
        continue;
      auto *const cli_mdl = server_model_interface_00562f70(i);
      const bool active = (field_at<std::uint8_t>(srv_mdl, 0x59a) != 0) ||
                          (cli_mdl != nullptr && field_at<std::uint8_t>(cli_mdl, 0x59a) != 0);
      if (!active)
        continue;
      const bool has_pose = (cli_mdl != nullptr && field_at<void *>(cli_mdl, 0x5ae) != nullptr);
      if (!has_pose) {
        float s = 0.0f, d = 0.0f, yaw = 0.0f;
        bool have_pose = false;
        if (!is_race) {
          const auto stall_idx = field_at<std::int32_t>(srv_mdl, 0x1397);
          const auto total = nr::physics::pit_lane_map_00bdbd98.total_entries_00536170();
          if (stall_idx >= 0 && stall_idx < total) {
            if (const float *const entry = nr::physics::pit_lane_map_00bdbd98.entry_00536280(stall_idx);
                entry != nullptr && entry[0] > -500.0f) {
              s = entry[0];
              d = entry[1];
              yaw = entry[2];
              have_pose = true;
            }
          }
        }
        if (!have_pose)
          have_pose = lookup_track_spawn_pose(i, is_race, s, d, yaw);
        if (have_pose)
          place_ai_vehicle_at_track_pose(i, s, d, yaw);
      }
    }
  }

  start_session_auxiliary_00524930();
  suspend_recording_force_feedback_00550070(0);
  set_control_pair_override_005500b0(0);
  // Activate driving input profile filter bits (bits 0 and 1: steer/throttle/brake/clutch/shift).
  apply_input_profile_filters_0057ab00(0x03u);
  auto *const obj = main_zero_state_00761000 + (0x0089d068u - 0x00761000u);
  using StartFn = void(__thiscall *)(void *);
  reinterpret_cast<StartFn>((*reinterpret_cast<void **const *>(obj))[0])(obj);
}

// Slot 109 (005BB350 -> 005B5940): toggle render stage pause byte 007522B8.
void __cdecl cb_005bb350(std::uint32_t payload) {
  if (payload == 0)
    return;
  const auto flag = static_cast<std::uint8_t>((*reinterpret_cast<const std::uint32_t *>(payload) >> 8) & 1u);
  network::preparation_state_007522b8[0] = flag;
  if (flag == 0)
    stage_provider_005b5900();
}

// Slot 110 (005BB370 -> 005AE400): release and recycle all active scene effects at 00E7D0BC.
void __cdecl cb_005bb370(std::uint32_t) {
  auto *node = cell_at<std::uint8_t *>(0x00e7d0bc);
  while (node != nullptr) {
    auto *const next = field_at<std::uint8_t *>(node, 0x64);
    void *holder = nullptr;
    network::clear_session_object_holder_004ed0c0(&holder);
    auto *const cur_obj = field_at<std::uint8_t *>(node, 0);
    if (cur_obj != holder) {
      if (cur_obj != nullptr) {
        auto &rc = field_at<std::int32_t>(cur_obj, 4);
        if (--rc == 0) {
          using DtorFn = void(__thiscall *)(void *, std::uint32_t);
          reinterpret_cast<DtorFn>((*reinterpret_cast<void **const *>(cur_obj))[0])(cur_obj, 1);
        }
      }
      field_at<void *>(node, 0) = holder;
      if (holder != nullptr)
        ++field_at<std::int32_t>(holder, 4);
    }
    network::release_session_object_holder_004ed160(&holder, 0);
    network::release_session_object_holder_004ed160(reinterpret_cast<void **>(node), 0);
    network::recycle_scene_effect_005ae3f0(node, 0x68);
    node = next;
  }
  cell_at<void *>(0x00e7d0bc) = nullptr;
}
} // namespace

// Main 00752374: 111-entry background task update callback dispatch table (111/111 recovered).
using TaskUpdateCallback = void(__cdecl *)(std::uint32_t);
extern TaskUpdateCallback const game_task_update_callbacks_00752374[111] = {
    cb_005bb590,                // 000 (005BB590 -> 00500EA0)
    cb_005bb5c0,                // 001 (005BB5C0 -> 00500BE0)
    cb_005bb5e0,                // 002 (005BB5E0 -> 00501410)
    cb_005bb5f0,                // 003 (005BB5F0 -> change_recording_playback_005024a0)
    cb_005bb610,                // 004 (005BB610 -> slow_replay_005029a0)
    cb_005bb620,                // 005 (005BB620 -> set_recording_mode_00502b50)
    cb_005bb630,                // 006 (005BB630 -> accelerate_replay_forward_00502a50)
    cb_005bb640,                // 007 (005BB640 -> accelerate_replay_reverse_00502ad0)
    cb_005bb650,                // 008 (005BB650 -> step_replay_forward_00502870)
    cb_005bb660,                // 009 (005BB660 -> step_replay_reverse_00502900)
    cb_005bb670,                // 010 (005BB670 -> 00502C20)
    cb_005bb680,                // 011 (005BB680 -> 00502C80)
    cb_005bb690,                // 012 (005BB690 -> seek_next_replay_lap_00502d00)
    cb_005bb6a0,                // 013 (005BB6A0 -> seek_previous_replay_lap_00502d50)
    cb_005bb6b0,                // 014 (005BB6B0 -> 00503090)
    cb_005bb6c0,                // 015 (005BB6C0 -> 005031C0)
    cb_005bb6d0,                // 016 (005BB6D0 -> seek_replay_incident_forward_00504f40)
    cb_005bb6e0,                // 017 (005BB6E0 -> seek_replay_incident_backward_00504f60)
    cb_005bb6f0,                // 018 (005BB6F0 -> seek_next_replay_checkpoint_00502dc0)
    cb_005bb700,                // 019 (005BB700 -> seek_previous_replay_checkpoint_00502ec0)
    cb_005bb710,                // 020 (005BB710 -> seek_replay_checkpoint_at_00502fb0)
    cb_005bb730,                // 021 (005BB730 -> 00501DD0)
    cb_005bb740,                // 022 (005BB740 -> 00501E00)
    cb_005bb750,                // 023 (005BB750 -> 00505750)
    cb_005bb760,                // 024 (005BB760 -> 00505A70)
    cb_005bb770,                // 025 (005BB770 -> 00505BC0)
    cb_005bb780,                // 026 (005BB780 -> 00502720)
    cb_005bb7a0,                // 027 (005BB7A0 -> 00500B20)
    cb_005bb7b0,                // 028 (005BB7B0 -> 00506640)
    cb_005bb7e0,                // 029 (005BB7E0 -> 00506A70)
    cb_005bb800,                // 030 (005BB800 -> 00506B70)
    cb_005bb840,                // 031 (005BB840 -> 00506CA0)
    cb_005bb860,                // 032 (005BB860 -> 00506DB0)
    cb_005bb880,                // 033 (005BB880 -> 00506E80)
    cb_005bb8a0,                // 034 (005BB8A0 -> 00506F50)
    cb_005bb8c0,                // 035 (005BB8C0 -> 00507020)
    cb_005bb8d0,                // 036 (005BB8D0 -> 005070B0)
    cb_005bb8f0,                // 037 (005BB8F0 -> 00507170)
    cb_005bb910,                // 038 (005BB910 -> 005072C0)
    cb_005bb920,                // 039 (005BB920 -> 005074D0)
    cb_005bb950,                // 040 (005BB950 -> 00507550)
    cb_005bb970,                // 041 (005BB970 -> 005075B0)
    cb_005bb9c0,                // 042 (005BB9C0 -> 00507610)
    cb_005bb9e0,                // 043 (005BB9E0 -> 00507660)
    cb_005bba00,                // 044 (005BBA00 -> 00507690)
    cb_005bba20,                // 045 (005BBA20 -> 005076C0)
    cb_005bba40,                // 046 (005BBA40 -> 00507710)
    cb_005bba60,                // 047 (005BBA60 -> 00507740)
    cb_005bba80,                // 048 (005BBA80 -> 00503300)
    cb_005bbaa0,                // 049 (005BBAA0 -> 005033D0)
    cb_005bbac0,                // 050 (005BBAC0 -> set_linked_00568d10)
    cb_005bbb10,                // 051 (005BBB10 -> 00411570 + set_linked_00568d10)
    cb_005bbb70,                // 052 (005BBB70 -> 00411630 + set_linked_00568d10)
    cb_005bbbd0,                // 053 (005BBBD0 -> recorded_model_at_005aa360 + set_00568e20)
    cb_005bbc50,                // 054 (005BBC50 -> next replay car)
    cb_005bbe40,                // 055 (005BBE40 -> prev replay car)
    cb_005badb0,                // 056 (005BADB0 -> activate_client_session_005badb0)
    cb_005bae70,                // 057 (005BAE70 -> submit_client_activation_005bae70)
    cb_005bae90,                // 058 (005BAE90 -> close_client_activation_005bae90)
    cb_005baea0,                // 059 (005BAEA0 -> activate_discovery_adapters_005baea0)
    cb_005baf20,                // 060 (005BAF20 -> stop_activation_discovery_005baf20)
    cb_005baf40,                // 061 (005BAF40 -> reset_input_profile_bindings_0057a500)
    cb_005baf50,                // 062 (005BAF50 -> begin_input_binding_capture_0057a870)
    cb_005baf70,                // 063 (005BAF70 -> clear_invalid_input_axis_bindings_0057a740)
    cb_005baf80,                // 064 (005BAF80 -> clear_input_profile_filters_0057ab90 + 0057AB00)
    cb_005bafb0,                // 065 (005BAFB0 -> 0057C5D0 + 0057A7E0 + 0057A740)
    apply_chassis_force_feedback_005bb010, // 066 (005BB010)
    cb_005bb020,                // 067 (005BB020 -> 00550290)
    cb_005bb030,                // 068 (005BB030 -> 005502D0)
    cb_005bb040,                // 069 (005BB040 -> 005502B0)
    cb_005bb050,                // 070 (005BB050 -> 00550340)
    cb_005bb060,                // 071 (005BB060 -> 00550380)
    cb_005bb070,                // 072 (005BB070 -> 005502F0)
    cb_005bb080,                // 073 (005BB080 -> 005500C0(0))
    cb_005bb0a0,                // 074 (005BB0A0 -> 005500C0(1))
    cb_005bb0c0,                // 075 (005BB0C0 -> 005500C0(2))
    cb_005bb0e0,                // 076 (005BB0E0 -> 00550110)
    cb_005bb0f0,                // 077 (005BB0F0 -> 0057A520)
    apply_braking_assist_005bb100,   // 078 (005BB100)
    apply_traction_assist_005bb110,  // 079 (005BB110)
    apply_stability_assist_005bb120, // 080 (005BB120)
    apply_steering_assist_005bb130,  // 081 (005BB130)
    cb_005bb150,                // 082 (005BB150 -> 00559840)
    cb_005bb170,                // 083 (005BB170 -> 005507E0)
    cb_005bb180,                // 084 (005BB180 -> bg_iface->vtable[0x38])
    cb_005bb190,                // 085 (005BB190 -> bg_iface->vtable[0x3C])
    cb_005bb1a0,                // 086 (005BB1A0 -> 00525B30)
    cb_005bb1b0,                // 087 (005BB1B0 -> 00451550)
    cb_005bb1c0,                // 088 (005BB1C0 -> submit_client_report_005bb1c0)
    cb_005bb1e0,                // 089 (005BB1E0 -> submit_client_external_005bb1e0)
    cb_005bb220,                // 090 (005BB220 -> submit_client_phase_step_005bb220)
    cb_005bb240,                // 091 (005BB240 -> submit_client_phase_select_005bb240)
    cb_005bb260,                // 092 (005BB260 -> submit_client_close_request_005bb260)
    cb_005bc030,                // 093 (005BC030 -> submit transfer 7)
    cb_005bc050,                // 094 (005BC050 -> submit transfer 8)
    cb_005bc070,                // 095 (005BC070 -> submit transfer 9)
    cb_005bc0b0,                // 096 (005BC0B0 -> submit transfer 10)
    cb_005bc0d0,                // 097 (005BC0D0 -> 0059C3A0 / 0059C620 -> 0059C3B0)
    cb_005bc0f0,                // 098 (005BC0F0 -> prepare_background_transfer_005bc0f0)
    cb_005bb380,                // 099 (005BB380 -> submit_client_kind_0d_005bb380)
    cb_005bb3a0,                // 100 (005BB3A0 -> submit_client_kind_02_005bb3a0)
    cb_005bb3c0,                // 101 (005BB3C0 -> submit_client_kind_05_005bb3c0)
    cb_005bb3e0,                // 102 (005BB3E0 -> game_background_bind_queue_0074daf8(1))
    cb_005bb400,                // 103 (005BB400 -> game_background_bind_queue_0074daf8(3))
    cb_005bb420,                // 104 (005BB420 -> submit_client_timed_text_005bb420)
    cb_005bb530,                // 105 (005BB530 -> submit_client_local_text_005bb530)
    cb_005bb280,                // 106 (005BB280 -> 00550930 + 004503A0)
    cb_005bb2f0,                // 107 (005BB2F0 -> deactivate_recording_session_005bb2f0)
    cb_005bb340,                // 108 (005BB340 -> bg_iface->vtable[0x34])
    cb_005bb350,                // 109 (005BB350 -> 005B5940)
    cb_005bb370,                // 110 (005BB370 -> 005AE400)
};

// Main 00894E26: session readiness flag byte (matches menus/session_ready.h).
volatile std::uint8_t session_ready_00894e26[1] = {0};
} // namespace nr2003::core

namespace nr2003::menus {
std::uint32_t __fastcall handle_screenshot_event_005fb300(void *, void *, const void *);
void __fastcall push_application_view_005fafa0(void *, void *);
void __fastcall pop_application_view_005fb000(void *, void *);
void __cdecl clear_application_view_005fb020();
void __fastcall replace_application_view_005fafd0(void *, void *);
std::uint32_t __fastcall prepare_application_profile_005faec0(void *, void *);
std::uint32_t __fastcall finish_application_profile_005faf20(void *, void *);
std::uint32_t __fastcall run_application_profile_005faf50(void *, void *);

namespace {
// Main 005FB2C0: returns 1.
std::uint32_t __fastcall application_profile_true_005fb2c0(void *, void *) { return 1u; }
// Main 005FB2D0 / 0045AFF0..0045B030 / 005FB730..005FB740: empty virtual hooks.
void __fastcall application_profile_noop_005fb2d0(void *, void *) {}
// Main 0045B0C0: returns null profile cache pointer.
void *__fastcall application_profile_null_cache_0045b0c0(void *, void *) { return nullptr; }
// Main 0045B0D0: returns default profile descriptor at 00F727B8.
void *__fastcall application_profile_default_0045b0d0(void *, void *) {
  return core::main_zero_state_00761000 + (0x00f727b8u - 0x00761000u);
}
} // namespace

// Main 0045B040..0045B081: returns active view .win dimensions (or 800x600 default) and -1 depth.
void __fastcall application_profile_bounds_0045b040(
    void *self, void *, std::uint32_t *out_w1, std::uint32_t *out_h1,
    std::uint32_t *out_w2, std::uint32_t *out_h2, std::int32_t *out_depth) {
  auto *const view_obj = *reinterpret_cast<std::uint8_t *const *>(
      static_cast<const std::uint8_t *>(self) + 0x20);
  if (view_obj != nullptr) {
    if (const auto *const child =
            *reinterpret_cast<const std::uint8_t *const *>(view_obj + 4)) {
      // Main 006137F0: [ecx+4] + 8 points to int32 rect {left, top, right, bottom}.
      const auto *const rect = reinterpret_cast<const std::int32_t *>(child + 8);
      const auto w = static_cast<std::uint32_t>(rect[2] - rect[0] + 1);
      const auto h = static_cast<std::uint32_t>(rect[3] - rect[1] + 1);
      *out_w2 = w;
      *out_h2 = h;
      *out_w1 = w;
      *out_h1 = h;
      *out_depth = -1;
      return;
    }
  }
  *out_w2 = 800u;
  *out_h2 = 600u;
  *out_w1 = 800u;
  *out_h1 = 600u;
  *out_depth = -1;
}

// Main 0047C650..0047C6C8 (driving.win / fullrpy.win / driving_school.win):
// logical dimensions come from the .win view rect (or 800x600 fallback), while
// requested display mode comes from 0043E980 (game_configuration_0072c310).
void __fastcall driving_profile_bounds_0047c650(
    void *self, void *, std::uint32_t *out_w1, std::uint32_t *out_h1,
    std::uint32_t *out_w2, std::uint32_t *out_h2, std::int32_t *out_depth) {
  application_profile_bounds_0045b040(self, nullptr, out_w1, out_h1, out_w2,
                                      out_h2, out_depth);
  *out_w2 = static_cast<std::uint32_t>(
      core::game_configuration_0072c310.width_0072c31c);
  *out_h2 = static_cast<std::uint32_t>(
      core::game_configuration_0072c310.height_0072c320);
  *out_depth = core::game_configuration_0072c310.value_0072c324;
}

// Main 006F8DB8..006F8E33: full 31-slot ApplicationProfile vtable (0x00..0x78).
extern void *const application_profile_table_006f8db8[31] = {
    reinterpret_cast<void *>(dialog_noop_005fae40),                    // [ 0] +0x00 (005FAE40)
    reinterpret_cast<void *>(dialog_noop_005fb700),                    // [ 1] +0x04 (005FB700)
    reinterpret_cast<void *>(dialog_noop_005fb710),                    // [ 2] +0x08 (005FB710)
    reinterpret_cast<void *>(dialog_noop_00436e40),                    // [ 3] +0x0C (00436E40)
    reinterpret_cast<void *>(dialog_noop_00436e50),                    // [ 4] +0x10 (00436E50)
    reinterpret_cast<void *>(dialog_false_005fb720),                   // [ 5] +0x14 (005FB720)
    reinterpret_cast<void *>(dialog_false_00436e60),                   // [ 6] +0x18 (00436E60)
    reinterpret_cast<void *>(destroy_application_profile_005fb750),    // [ 7] +0x1C (005FB750)
    reinterpret_cast<void *>(application_profile_true_005fb2c0),       // [ 8] +0x20 (005FB2C0)
    reinterpret_cast<void *>(application_profile_noop_005fb2d0),       // [ 9] +0x24 (005FB2D0)
    reinterpret_cast<void *>(application_profile_noop_005fb2d0),       // [10] +0x28 (0045AFF0)
    reinterpret_cast<void *>(application_profile_noop_005fb2d0),       // [11] +0x2C (0045B000)
    reinterpret_cast<void *>(application_profile_noop_005fb2d0),       // [12] +0x30 (0045B010)
    reinterpret_cast<void *>(application_profile_noop_005fb2d0),       // [13] +0x34 (005FB730)
    reinterpret_cast<void *>(application_profile_noop_005fb2d0),       // [14] +0x38 (005FB740)
    reinterpret_cast<void *>(application_profile_noop_005fb2d0),       // [15] +0x3C (0045B020)
    reinterpret_cast<void *>(handle_screenshot_event_005fb300),        // [16] +0x40 (005FB300)
    reinterpret_cast<void *>(application_profile_noop_005fb2d0),       // [17] +0x44 (0045B030)
    reinterpret_cast<void *>(push_application_view_005fafa0),          // [18] +0x48 (005FAFA0)
    reinterpret_cast<void *>(pop_application_view_005fb000),           // [19] +0x4C (005FB000)
    reinterpret_cast<void *>(clear_application_view_005fb020),         // [20] +0x50 (005FB020)
    reinterpret_cast<void *>(replace_application_view_005fafd0),       // [21] +0x54 (005FAFD0)
    reinterpret_cast<void *>(prepare_application_profile_005faec0),    // [22] +0x58 (005FAEC0)
    reinterpret_cast<void *>(finish_application_profile_005faf20),     // [23] +0x5C (005FAF20)
    reinterpret_cast<void *>(run_application_profile_005faf50),        // [24] +0x60 (005FAF50)
    reinterpret_cast<void *>(application_profile_bounds_0045b040),     // [25] +0x64 (0045B040)
    reinterpret_cast<void *>(application_profile_null_cache_0045b0c0), // [26] +0x68 (0045B0C0)
    reinterpret_cast<void *>(application_profile_default_0045b0d0),    // [27] +0x6C (0045B0D0)
    reinterpret_cast<void *>(application_profile_true_005fb2c0),       // [28] +0x70 (005FB580)
    reinterpret_cast<void *>(application_profile_noop_005fb2d0),       // [29] +0x74 (005FB590)
    reinterpret_cast<void *>(application_profile_noop_005fb2d0),       // [30] +0x78 (005FB2F0)
};

// Main 00F727BC / 00755E50: screenshot index counter and filename format string.
alignas(4) std::uint8_t screenshot_index_00f727bc[4] = {};
char screenshot_format_00755e50[16] = "%sss%03d.tga";
} // namespace nr2003::menus

namespace nr2003::network {
// Main 006F7958..006F7963: 10-byte zero IPX adapter address (12 zero bytes in .rdata).
extern const std::uint8_t empty_adapter_ipx_006f7958[12] = {};

// Main 00EBBDC8: staging buffer for submit_client_external_005bb1e0.
std::uint8_t client_external_packet_00ebbdc8[0x4000] = {};
} // namespace nr2003::network
