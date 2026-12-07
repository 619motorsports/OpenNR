#include "../platform/msvc_alias.h"
#include "graphics/pixels.h"
#include "graphics/server_startup_image.h"
#include "network/server_context_lifecycle.h"
#include "runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <intrin.h>

struct piffChunk;
__declspec(dllimport) success __cdecl fileOpenRead(PapyFile **, const char *);
__declspec(dllimport) success __cdecl fileCreate(PapyFile **, const char *);
__declspec(dllimport) success __cdecl fileDelete(const char *);
__declspec(dllimport) success __cdecl fileSeekFromStart(PapyFile *, long);
__declspec(dllimport) success __cdecl fileWriteInt32(PapyFile *, long);
__declspec(dllimport) success __cdecl piffStartChunk(PapyFile *, piffChunk *, unsigned long, unsigned long);
__declspec(dllimport) success __cdecl piffEndChunk(PapyFile *, piffChunk *);
__declspec(dllimport) success __cdecl piffWriteChunk(PapyFile *, unsigned long, unsigned long, long, void *);
__declspec(dllimport) success __cdecl piffWriteChunkHeader(PapyFile *, unsigned long, unsigned long, long);

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern float track_length_00bac988;

struct StartupModel;
struct StartupLapRecords;

std::uint32_t __cdecl mode_0056ddc0();
bool __cdecl background_running_005f77a0();
std::int32_t __cdecl task_get_rate_005f7760();
std::int32_t __cdecl game_background_phase_0055a0b0();
bool __cdecl recording_playing_00501f70();
std::uint32_t __cdecl selected_model_index_0055a610();
void *__cdecl model_render_record_00562a80(std::uint32_t);
std::uint8_t *__cdecl background_recorder_00538630();
void __fastcall phase_four_provider_00540b90(void *);
void __cdecl stage_provider_00562b90(void *, std::uint32_t);
std::uint8_t *__cdecl initialize_selected_double_00550770();
void __cdecl suspend_recording_force_feedback_0054fb80(std::uint8_t);
void __cdecl set_control_pair_override_0054fbc0(std::uint8_t);
void __fastcall start_garage_auxiliary_005216d0(std::uint8_t *);
void __cdecl phase_four_provider_00538ea0();
void __cdecl apply_chassis_force_feedback_005bab20(std::uint32_t);
StartupModel *__cdecl model_interface_005385c0();
std::int32_t __cdecl server_session_laps_00509510();
void __cdecl initialize_session_packets_00551310();
void *__fastcall reset_model_aux_0059f5a0(void *);

// Additional Server-side command targets already recovered in nr2003::server.
void __cdecl change_recording_playback_00501fb0(float, int, int);
void __cdecl set_recording_mode_00502660(int);
void __cdecl stop_recording_00501640();
void __cdecl replay_slow_005024b0();
void __cdecl replay_accelerate_forward_00502560();
void __cdecl replay_accelerate_reverse_005025e0();
void __cdecl replay_step_forward_00502380();
void __cdecl replay_step_reverse_00502410();
void __cdecl replay_seek_start_00502730();
void __cdecl replay_seek_end_00502790();
void __cdecl replay_seek_next_lap_00502810();
void __cdecl replay_seek_prev_lap_00502860();
void __cdecl replay_seek_next_event_00504a50();
void __cdecl replay_seek_prev_event_00504a70();
void __cdecl close_primary_context_005c2420(void *);
bool __cdecl is_socket_context_005c2800(const void *);
std::uint8_t __cdecl discovery_enabled_005cc2c0();
std::int32_t __cdecl discovery_socket_count_005cc2f0();
void __cdecl close_discovery_sockets_005cc410();
int __cdecl add_discovery_ipv4_005cc300(const std::uint32_t *);
int __cdecl add_discovery_ipx_005cc380(const std::uint8_t *);
void __cdecl reset_input_profile_bindings_0057a010();
void __cdecl clear_invalid_input_axis_bindings_0057a250();
void __cdecl clear_input_profile_filters_0057a6a0(std::uint32_t);
void __cdecl begin_input_binding_capture_0057a380(int, int);
void __cdecl deactivate_recording_session_005bae00();
void __cdecl stage_provider_005b5410();
void *__cdecl active_model_transition_0055a120();
void *__cdecl replay_model_transition_00502f80();
std::uint32_t __fastcall set_recording_transition_00568820(void *, void *,
                                                           std::uint32_t,
                                                           std::uint32_t,
                                                           float);
struct RecordingTransition {
  std::uint32_t __thiscall set_00568930(std::uint32_t, std::uint32_t, float,
                                        std::uint32_t);
};
std::uint32_t __cdecl recording_model_at_005a9e70(std::uint32_t);
void __cdecl reset_recorded_banks_00550de0();
void __cdecl prepare_phase_four_setup_00550750();
void __fastcall initialize_context_record_005c2120(std::uint8_t *);
void __cdecl set_context_state_005c2f90(std::uint8_t *, std::uint32_t);
void __cdecl attach_context_socket_005c2560(std::uint8_t *, float, float,
                                            void *);
void __cdecl reset_task_rate_adjust_005f75f0();
void __cdecl report_context_status_005c2c00(void *, int, const char *);
void __cdecl initialize_background_driver_rows_00573b10();
void __cdecl set_game_background_phase_0055a000(int);
int __cdecl context_mode_005c2830(void *);
void __cdecl release_client_transport_005c3060(void *);
int __cdecl create_loopback_client_005cea70(void *);
std::uint32_t __cdecl interrupt_count_005f77e0();
std::uint8_t *__cdecl race_configuration_00544700();
const std::uint8_t *__cdecl background_configuration_0055a190();
void __cdecl refresh_background_driver_00573b30(const void *);
std::uint32_t __cdecl prepare_named_background_file_0059c2e0(const char *);
std::uint32_t __cdecl prepare_named_background_replay_0059c330(const char *);
std::uint32_t __cdecl local_background_header_0059c8e0(void **,
                                                       std::uint32_t *);
std::uint32_t __cdecl local_background_file_data_0059c950(void **,
                                                          std::uint32_t *);
void __cdecl build_background_file_names_0059c4a0(char *, char *, int, int,
                                                  const char *);
void __cdecl build_background_replay_names_0059c5a0(char *, char *, int, int,
                                                    const char *);
void __cdecl request_foreground_action_005f74b0(void(__cdecl *)(void *, void *),
                                                void *, void *);
int __cdecl format_006c4a91(char *, const char *, ...);
void **__fastcall clear_replay_voice_holder_004ecbd0(void **);
void __fastcall release_replay_voice_holder_004ecc70(void **);

// Extra nr2003::server externs for recording/replay/effect command thunks (00500630..00508110).
std::uint32_t __cdecl replay_driving_view_00411520();
void __cdecl load_foreground_driver_objects_00428a20(std::uint8_t *, std::uint8_t *, std::uint8_t *, std::uint8_t *, std::uint8_t *, std::uint8_t *);
void **__fastcall construct_replay_voice_004ecbe0(void **, void *, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void *__cdecl create_sound_sample_resource_004ece30(const char *, float, std::uint8_t);
void *__cdecl create_sound_sample_from_file_004ece80(PapyFile *, float, int, int);
std::uint32_t __cdecl initialize_recording_004fffe0(std::uint32_t, std::uint32_t);
void __cdecl shutdown_recording_00500240();
bool __cdecl recording_ready_00500310();
std::uint8_t __cdecl recording_active_00500f90();
void __cdecl begin_controller_event_00501380(std::uint16_t);
void *__cdecl reserve_controller_event_00501530(int);
void __cdecl commit_controller_event_00501550();
int __cdecl controller_event_space_00501800();
std::uint32_t __cdecl next_controller_record_005019b0(std::uint32_t);
std::uint32_t __cdecl previous_controller_record_005019f0(std::uint32_t);
std::uint32_t __cdecl last_controller_record_00501a30();
void __cdecl reset_recorded_state_00501bf0(int);
bool __cdecl advance_controller_playback_00502f90(int);
void __fastcall start_replay_lap_search_00504ea0(void *, void *, int, int, std::uint32_t);
long double __cdecl replay_effect_duration_00507280(std::uint32_t, const void *);
std::uint8_t __cdecl next_replay_effect_00507b60(std::uint32_t *);
std::uint8_t __cdecl find_replay_effect_resource_00508110(std::uint32_t *, std::uint32_t);
std::uint32_t __cdecl load_track_configuration_00538070(std::uint32_t, std::uint32_t);
int __cdecl set_game_background_index_0055a640(int);
char *__cdecl series_directory_0056bbd0(int);
void __cdecl copy_weekend_configuration_0056e1c0(std::uint8_t *, const std::uint8_t *);
std::uint32_t __cdecl read_weekend_configuration_0056e210(void *, PapyFile *);
void __cdecl phase_four_provider_00572520(void *, void *);
std::uint32_t __cdecl load_current_track_005726a0(const std::uint8_t *);
void __cdecl release_session_runtime_005737e0();
void __cdecl reset_replay_ambient_gain_00593000();
int __cdecl recorded_session_index_005aa310();
double __cdecl recorded_result_cutoff_005aa350();
int __cdecl controller_event_alignment_005ad140(std::uint32_t);
void __cdecl clear_context_received_005c2ac0(std::uint8_t *);
std::uint32_t __cdecl load_startup_image_path_005d3590(const char *, StartupImage *volatile *);
void __cdecl background_sleep_005f7aa0();
bool __cdecl in_background_005f8380();
void __cdecl suspend_foreground_requests_005f8550();
void __cdecl resume_foreground_requests_005f85d0();
void __cdecl format_socket_status_00619150(char *, int, int, const char *);
wchar_t *__cdecl crt_wide_copy_006c55d2(wchar_t *, const wchar_t *);


extern "C" std::int32_t __fastcall
server_remaining_lap_count(const StartupLapRecords *, void *, std::int32_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_remaining_lap_count@12=?lap_count_00543ed0@server@nr2003@@YEHPBUStartupLapRecords@12@H@Z")

struct StageLapRecorder {
  void __thiscall record_car_00541540(std::uint8_t *car);
};

namespace {

#pragma pack(push, 1)
template <class T> struct Packed {
  volatile T value;
};
#pragma pack(pop)

std::uint8_t *cell(std::uint32_t address) {
  return server_zero_state_00760000 + (address - 0x00760000u);
}

template <class T> volatile T &at(void *address) {
  return reinterpret_cast<Packed<T> *>(address)->value;
}

template <class T> volatile T &image(std::uint32_t address) {
  return at<T>(cell(address));
}

template <class T> T payload_at(std::uint32_t payload, std::uint32_t offset = 0) {
  return *reinterpret_cast<const T *>(reinterpret_cast<std::uintptr_t>(
      reinterpret_cast<const std::uint8_t *>(payload) + offset));
}

std::uint8_t *background_context() {
  return image<std::uint8_t *>(0x00c07204);
}

// server.exe 00551390: check whether background phase-four control state is armed.
bool phase_four_controls_ready_00551390() {
  return image<std::uint8_t>(0x00bf5e74) != 0;
}

// server.exe 00540B50: read recorder transition mode at +0x438.
std::int32_t recorder_mode_00540b50(const std::uint8_t *recorder) {
  return at<std::int32_t>(const_cast<std::uint8_t *>(recorder) + 0x438);
}

// server.exe 00540B70: check whether recorder position triple at +0x42C is valid (x != -500.0f).
bool recorder_position_valid_00540b70(const std::uint8_t *recorder) {
  return at<std::uint32_t>(const_cast<std::uint8_t *>(recorder) + 0x42c) != 0xc3fa0000u;
}

// server.exe 00550E00: apply recorder spawn position and reset session packet state.
void apply_recorder_spawn_00550e00(std::uint32_t, std::uint32_t, std::uint32_t) {
  initialize_session_packets_00551310();
  const auto selected = selected_model_index_0055a610();
  if (selected < 48u)
    reset_model_aux_0059f5a0(cell(0x00b31e90u + selected * 0x32cu));
}

// server.exe 00603540..00603860 / 00602D30: modal dialog objects with deleting dtor at vtable[7].
struct ServerWindowDialog {
  void *const *vtable;
  std::uint32_t flags;
  std::uint32_t kind;
};

ServerWindowDialog *__fastcall destroy_server_dialog_00602990(
    ServerWindowDialog *self, void *, std::uint32_t delete_flag) {
  if (delete_flag & 1u)
    ::_memFree(self);
  return self;
}

void *const server_dialog_vtable[8] = {
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    reinterpret_cast<void *>(&destroy_server_dialog_00602990),
};

ServerWindowDialog *create_server_dialog(std::uint32_t kind) {
  void *mem = nullptr;
  if (!::_memAlloc(&mem, sizeof(ServerWindowDialog)) || !mem)
    return nullptr;
  auto *const dlg = static_cast<ServerWindowDialog *>(mem);
  dlg->vtable = server_dialog_vtable;
  dlg->flags = 0;
  dlg->kind = kind;
  return dlg;
}

void release_server_dialog(std::uint32_t slot_address) {
  auto *const dlg = image<ServerWindowDialog *>(slot_address);
  if (dlg) {
    using Destroy = void(__thiscall *)(void *, std::uint32_t);
    reinterpret_cast<Destroy>(dlg->vtable[7])(dlg, 1u);
    image<ServerWindowDialog *>(slot_address) = nullptr;
  }
}

// Local accessors for Server 0055A0D0 / 0055A0C0 (dword_00C05844).
std::int32_t game_background_subphase_0055a0d0() {
  return image<std::int32_t>(0x00c05844);
}
void set_game_background_request_0055a0c0(std::int32_t request) {
  image<std::int32_t>(0x00c05844) = request;
}

// --- Statically recovered command thunks for game_task_update_callbacks_007513dc ---

// --- Local helpers (statically recovered from server.exe 0x004ecbb0..0x005d3440) ---

struct RecLockGuard {
  RecLockGuard() {
    image<std::uint8_t>(0x00b70e58) = 0;
    while (image<std::uint8_t>(0x00b70e59) != 0)
      background_sleep_005f7aa0();
  }
  void release() { image<std::uint8_t>(0x00b70e58) = 1; }
};

messageQueue *rec_message_queue_0055c310() {
  return reinterpret_cast<messageQueue *>(cell(0x00c0585c));
}

bool rec_has_active_overlay_0059ade0() {
  return image<std::uint8_t>(0x00da28b0) != 0;
}

void rec_notify_observer_00504a40() {
  void *const observer = image<void *>(0x00b8d98d);
  if (observer) {
    using NotifyFn = void(__thiscall *)(void *);
    void *const *vtable = *reinterpret_cast<void *const *const *>(observer);
    reinterpret_cast<NotifyFn>(vtable[2])(observer);
  }
}

void rec_copy_weekend_config_0055a170(const std::uint8_t *src) {
  copy_weekend_configuration_0056e1c0(cell(0x00c0599a), src);
}

// server.exe 00505E20: return stamp/sound base directory (standard vs custom).
const char *rec_effect_base_dir_00505e20(std::uint8_t is_standard) {
  return reinterpret_cast<const char *>(cell(is_standard ? 0x00b70e5au : 0x00b7125eu));
}

bool rec_has_pending_event_00505e40() {
  return image<std::uint8_t>(0x00b70e40) != 0;
}

bool rec_selection_is_clip_00501940() {
  return image<std::uint8_t>(0x00b8d624) != 0;
}

// server.exe 00506530: returns true if event type requires timeline state recompute (0x505f10).
bool rec_event_needs_recompute_00506530(std::uint16_t type) {
  switch (type) {
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x1a:
    return false;
  default:
    return true;
  }
}

// server.exe 00507330: event duration field for fade/stamp/overlay/volume events.
float rec_event_float_duration_00507330(std::uint16_t type, const void *payload) {
  switch (type) {
  case 0x13:
  case 0x15:
  case 0x16:
  case 0x1c:
    return at<float>(const_cast<void *>(payload));
  default:
    return 0.0f;
  }
}

// server.exe 004ECBB0: voice sample duration in seconds (samples / 22050.0f).
double rec_voice_time_004ecbb0(void *voice) {
  using SampleCountFn = std::int32_t(__thiscall *)(void *);
  void *const *vtable = *reinterpret_cast<void *const *const *>(voice);
  const auto samples = reinterpret_cast<SampleCountFn>(vtable[2])(voice);
  return static_cast<double>(samples) * static_cast<double>(1.0f / 22050.0f);
}

// server.exe 00507B30: enumerate all 32 effect slots at 0x00B84172..0x00B84372.
bool rec_next_effect_slot_00507b30(std::uint32_t *cursor) {
  std::uint32_t p = *cursor;
  if (p == 0) {
    *cursor = reinterpret_cast<std::uint32_t>(cell(0x00b84172));
    return true;
  }
  p += 0x10u;
  *cursor = p;
  if (p < reinterpret_cast<std::uint32_t>(cell(0x00b84372)))
    return true;
  *cursor = 0;
  return false;
}

// server.exe 005081C0: enumerate active resource nodes in linked list rooted at 0x00B71662.
bool rec_next_resource_node_005081c0(std::uint32_t *cursor) {
  const std::uint32_t cur = *cursor;
  if (cur == 0) {
    const std::uint32_t head = image<std::uint32_t>(0x00b71662);
    *cursor = head;
    return head != 0;
  }
  const std::uint32_t next = at<std::uint32_t>(reinterpret_cast<void *>(cur + 0x10u));
  *cursor = next;
  return next != 0;
}

// server.exe 005075A0: voice completion callback clearing slot+0xC voice ref.
void __cdecl rec_voice_done_cb_005075a0(void *slot_ptr) {
  void *empty_holder = nullptr;
  clear_replay_voice_holder_004ecbd0(&empty_holder);
  auto *slot = static_cast<std::uint8_t *>(slot_ptr);
  void *cur = at<void *>(slot + 0x0c);
  if (cur != empty_holder) {
    if (cur) {
      auto &rc = at<std::int32_t>(static_cast<std::uint8_t *>(cur) + 4);
      rc = rc - 1;
      if (rc == 0) {
        using DtorFn = void(__thiscall *)(void *, std::uint32_t);
        void *const *vt = *reinterpret_cast<void *const *const *>(cur);
        reinterpret_cast<DtorFn>(vt[0])(cur, 1u);
      }
    }
    at<void *>(slot + 0x0c) = empty_holder;
    if (empty_holder)
      at<std::int32_t>(static_cast<std::uint8_t *>(empty_holder) + 4) =
          at<std::int32_t>(static_cast<std::uint8_t *>(empty_holder) + 4) + 1;
  }
  release_replay_voice_holder_004ecc70(&empty_holder);
}

// server.exe 00507650: retire one replay effect slot.
void rec_retire_effect_00507650(void *slot_ptr) {
  auto *slot = static_cast<std::uint8_t *>(slot_ptr);
  at<std::uint32_t>(slot + 0x00) = 0;
  at<std::uint32_t>(slot + 0x04) = 0;
  rec_voice_done_cb_005075a0(slot_ptr);
}

// server.exe 005073A0: clear all 32 replay effect slots.
void rec_clear_effects_005073a0() {
  for (std::uint32_t off = 0; off < 0x200u; off += 0x10u) {
    std::uint8_t *slot = cell(0x00b84172u + off);
    at<std::uint32_t>(slot + 0x00) = 0;
    at<std::uint32_t>(slot + 0x04) = 0;
    at<std::uint32_t>(slot + 0x08) = 0;
    rec_voice_done_cb_005075a0(slot);
  }
}

// server.exe 005076A0: find next active replay effect of requested kind.
bool rec_find_effect_005076a0(std::uint32_t *cursor, std::uint16_t kind) {
  while (next_replay_effect_00507b60(cursor)) {
    const std::uint32_t ev = at<std::uint32_t>(reinterpret_cast<void *>(*cursor + 4u));
    if (at<std::uint16_t>(reinterpret_cast<void *>(ev)) == kind)
      return true;
  }
  return false;
}

// server.exe 00507410: schedule a replay effect into the 32-slot active table.
std::uint32_t rec_schedule_effect_00507410(std::uint32_t record, std::uint32_t ev,
                                           std::uint32_t elapsed_bits) {
  std::uint32_t cursor = 0;
  std::uint32_t free_slot = 0;
  while (rec_next_effect_slot_00507b30(&cursor)) {
    const std::uint32_t cur_ev = at<std::uint32_t>(reinterpret_cast<void *>(cursor + 4u));
    if (cur_ev == 0) {
      if (free_slot == 0)
        free_slot = cursor;
    } else if (cur_ev == ev) {
      return 1;
    }
  }
  if (free_slot == 0)
    return 0;

  auto *slot = reinterpret_cast<std::uint8_t *>(free_slot);
  at<std::uint32_t>(slot + 0x00) = record;
  at<std::uint32_t>(slot + 0x04) = ev;
  at<std::uint32_t>(slot + 0x08) = elapsed_bits;

  if (at<std::uint16_t>(reinterpret_cast<void *>(ev)) == 0x14 &&
      image<std::uint8_t>(0x00b8d623) == 0) {
    std::uint32_t res_node = 0;
    if (find_replay_effect_resource_00508110(&res_node, ev)) {
      const std::uint32_t sound_obj =
          at<std::uint32_t>(reinterpret_cast<void *>(res_node + 8u));
      void *holder = nullptr;
      construct_replay_voice_004ecbe0(
          &holder, nullptr, sound_obj, 0u, 3u, 0u, 0x3f800000u, 0u, 0u,
          reinterpret_cast<std::uint32_t>(&rec_voice_done_cb_005075a0),
          free_slot, 0u);
      void *cur = at<void *>(slot + 0x0c);
      if (cur != holder) {
        if (cur) {
          auto &rc = at<std::int32_t>(static_cast<std::uint8_t *>(cur) + 4);
          rc = rc - 1;
          if (rc == 0) {
            using DtorFn = void(__thiscall *)(void *, std::uint32_t);
            void *const *vt = *reinterpret_cast<void *const *const *>(cur);
            reinterpret_cast<DtorFn>(vt[0])(cur, 1u);
          }
        }
        at<void *>(slot + 0x0c) = holder;
        if (holder)
          at<std::int32_t>(static_cast<std::uint8_t *>(holder) + 4) =
              at<std::int32_t>(static_cast<std::uint8_t *>(holder) + 4) + 1;
      }
      release_replay_voice_holder_004ecc70(&holder);
      void *voice = at<void *>(slot + 0x0c);
      if (voice)
        at<std::uint32_t>(static_cast<std::uint8_t *>(voice) + 0x38) =
            image<std::uint32_t>(0x00c00574);

      const float dur = static_cast<float>(
          rec_voice_time_004ecbb0(reinterpret_cast<void *>(sound_obj)));
      float elapsed = 0.0f;
      std::memcpy(&elapsed, &elapsed_bits, sizeof(elapsed));
      if (elapsed > 0.0f && dur > 0.0f) {
        const float ratio = elapsed / dur;
        void *v = at<void *>(slot + 0x0c);
        if (v) {
          void *iface = at<void *>(static_cast<std::uint8_t *>(v) + 8);
          using SeekFn = void(__thiscall *)(void *, float);
          void *const *vt = *reinterpret_cast<void *const *const *>(iface);
          reinterpret_cast<SeekFn>(vt[6])(iface, ratio);
        }
      }
    }
  }
  return 1;
}

// server.exe 005075F0: retire all active effects whose event lies in [begin, end).
void rec_remove_effects_in_range_005075f0(std::uint32_t begin, std::uint32_t end) {
  std::uint32_t cursor = 0;
  while (next_replay_effect_00507b60(&cursor)) {
    const std::uint32_t ev = at<std::uint32_t>(reinterpret_cast<void *>(cursor + 4u));
    if (ev >= begin && ev < end)
      rec_retire_effect_00507650(reinterpret_cast<void *>(cursor));
  }
}

// server.exe 00507AC0: relocate active effect record/event pointers in [begin, end) by delta.
void rec_relocate_effects_00507ac0(std::uint32_t begin, std::uint32_t end,
                                   std::int32_t delta) {
  std::uint32_t cursor = 0;
  while (next_replay_effect_00507b60(&cursor)) {
    auto *slot = reinterpret_cast<std::uint8_t *>(cursor);
    std::uint32_t rec = at<std::uint32_t>(slot + 0);
    if (rec >= begin && rec < end)
      at<std::uint32_t>(slot + 0) = static_cast<std::uint32_t>(rec + delta);
    std::uint32_t ev = at<std::uint32_t>(slot + 4);
    if (ev >= begin && ev < end)
      at<std::uint32_t>(slot + 4) = static_cast<std::uint32_t>(ev + delta);
  }
}

// server.exe 00508150: relocate resource node record/event pointers in [begin, end) by delta.
void rec_relocate_resources_00508150(std::uint32_t begin, std::uint32_t end,
                                     std::int32_t delta) {
  std::uint32_t cursor = 0;
  while (rec_next_resource_node_005081c0(&cursor)) {
    auto *node = reinterpret_cast<std::uint8_t *>(cursor);
    std::uint32_t rec = at<std::uint32_t>(node + 0);
    if (rec >= begin && rec < end)
      at<std::uint32_t>(node + 0) = static_cast<std::uint32_t>(rec + delta);
    std::uint32_t ev = at<std::uint32_t>(node + 4);
    if (ev >= begin && ev < end)
      at<std::uint32_t>(node + 4) = static_cast<std::uint32_t>(ev + delta);
  }
}

// server.exe 00508100: foreground release callback for stamp texture object.
void __cdecl rec_release_stamp_fg_00508100(void *, void *obj) {
  using ReleaseFn = void(__thiscall *)(void *);
  void *const *vt = *reinterpret_cast<void *const *const *>(obj);
  reinterpret_cast<ReleaseFn>(vt[1])(obj);
}

// server.exe 005080E0: schedule foreground release of stamp texture object.
std::uint32_t rec_release_stamp_005080e0(void *obj) {
  request_foreground_action_005f74b0(&rec_release_stamp_fg_00508100, nullptr, obj);
  return 1;
}

// server.exe 00508000: remove resource nodes whose event lies in [begin, end).
void rec_remove_resources_00508000(std::uint32_t begin, std::uint32_t end) {
  std::uint32_t cursor = 0;
  std::uint32_t prev = 0;
  while (rec_next_resource_node_005081c0(&cursor)) {
    auto *node = reinterpret_cast<std::uint8_t *>(cursor);
    const std::uint32_t ev = at<std::uint32_t>(node + 4);
    if (ev >= begin && ev < end) {
      const std::uint16_t type = at<std::uint16_t>(reinterpret_cast<void *>(ev));
      if (type == 0x13) {
        void *res = at<void *>(node + 8);
        if (res)
          rec_release_stamp_005080e0(res);
        at<void *>(node + 8) = nullptr;
      } else if (type == 0x14) {
        void *res = at<void *>(node + 8);
        if (res) {
          if (at<std::uint32_t>(node + 0x0c) == 0) {
            using DtorFn = void(__thiscall *)(void *, std::uint32_t);
            void *const *vt = *reinterpret_cast<void *const *const *>(res);
            reinterpret_cast<DtorFn>(vt[0])(res, 1u);
          }
          at<void *>(node + 8) = nullptr;
        }
      }
      at<std::uint32_t>(node + 0) = 0;
      at<std::uint32_t>(node + 4) = 0;
      const std::uint32_t next = at<std::uint32_t>(node + 0x10);
      if (prev != 0)
        at<std::uint32_t>(reinterpret_cast<void *>(prev + 0x10u)) = next;
      else
        image<std::uint32_t>(0x00b71662) = next;
      at<std::uint32_t>(node + 0x10) = image<std::uint32_t>(0x00b71666);
      image<std::uint32_t>(0x00b71666) = cursor;
      cursor = prev;
    }
    prev = cursor;
  }
}

// server.exe 00508210: find embedded replay resource entry by filename (case-insensitive).
std::uint8_t *rec_find_embedded_resource_00508210(const char *name) {
  const std::int32_t count = image<std::int32_t>(0x00b8416e);
  for (std::int32_t i = 0; i < count; ++i) {
    std::uint8_t *entry = cell(0x00b72e6eu + static_cast<std::uint32_t>(i) * 0x113u);
    if (::_stricmp(name, reinterpret_cast<const char *>(entry)) == 0)
      return entry;
  }
  return nullptr;
}

// server.exe 00504590 / 005045D0: check ".bmp" / ".tga" filename suffix.
bool rec_has_ext_00504590(const char *name, const char *ext) {
  if (!name)
    return false;
  const std::size_t len = std::strlen(name);
  if (len <= 4)
    return false;
  return ::_stricmp(name + len - 4, ext) == 0;
}

// server.exe 005D3440: upload StartupImage to renderer surface (vtable[0x110/4]) and release image.
std::uint32_t rec_create_renderer_stamp_005d3440(void *img, void **out_handle) {
  void *renderer = image<void *>(0x00f5d8e4);
  if (!renderer)
    return 0;
  using UploadFn = std::uint32_t(__thiscall *)(void *, void **, void *);
  void *const *rvt = *reinterpret_cast<void *const *const *>(renderer);
  const std::uint32_t ok = reinterpret_cast<UploadFn>(rvt[0x110 / 4])(renderer, out_handle, img);
  auto &rc = at<std::int32_t>(static_cast<std::uint8_t *>(img) + 4);
  rc = rc - 1;
  if (rc <= 0) {
    using DtorFn = void(__thiscall *)(void *, std::uint32_t);
    void *const *ivt = *reinterpret_cast<void *const *const *>(img);
    reinterpret_cast<DtorFn>(ivt[0])(img, 1u);
  }
  return ok == 1 ? 1u : 0u;
}

struct RecStampLoadArgs {
  const char *name;
  std::uint8_t is_standard;
};

struct RecStampLoadResult {
  void *handle;
  std::uint32_t ok;
};

// server.exe 005EA520: allocate a PixelSurface for format 6 (RGB24) or 7 (BGRA32).
bool create_server_surface_005ea520(nr::graphics::PixelSurface **out,
                                    std::uint32_t format, std::int32_t width,
                                    std::int32_t height) {
  *out = nullptr;
  if (width <= 0 || height <= 0 || (format != 6u && format != 7u))
    return false;
  void *raw = nullptr;
  if (!::_memAlloc(&raw, sizeof(nr::graphics::PixelSurface)) || !raw)
    return false;
  auto *surface = static_cast<nr::graphics::PixelSurface *>(raw);
  std::memset(surface, 0, sizeof(*surface));
  const std::uint32_t stride =
      format == 6u ? ((static_cast<std::uint32_t>(width) * 3u + 3u) & ~3u)
                   : (static_cast<std::uint32_t>(width) * 4u);
  const std::uint32_t alloc_size = stride * static_cast<std::uint32_t>(height);
  void *pixels = nullptr;
  if (!::_memAlloc(&pixels, alloc_size) || !pixels) {
    ::_memFree(surface);
    return false;
  }
  std::memset(pixels, 0, alloc_size);
  surface->format = format;
  surface->width = width;
  surface->height = height;
  surface->stride = stride;
  surface->pixels = static_cast<std::uint8_t *>(pixels);
  surface->allocation_size = alloc_size;
  startup_surface_bytes_00f6d8f4 += alloc_size;
  *out = surface;
  return true;
}

StartupImage *__fastcall destroy_server_stamp_image_004e88f0(
    StartupImage *image, void *, std::uint32_t flags);
const DestroyStartupImage server_stamp_image_vtable_006f280c[] = {
    &destroy_server_stamp_image_004e88f0};

StartupImage *__fastcall destroy_server_stamp_image_004e88f0(
    StartupImage *image, void *, std::uint32_t flags) {
  image->methods = server_stamp_image_vtable_006f280c;
  if (image->frames)
    ::_memFree(image->frames);
  image->frames = nullptr;
  if (image->surface)
    release_startup_surface_005eb550(image->surface);
  image->surface = nullptr;
  if (image->name)
    ::_memFree(image->name);
  image->name = nullptr;
  image->frame_count = 0;
  if ((flags & 1u) != 0)
    ::_memFree(image);
  return image;
}

// server.exe 005D78B0: attach decoded surface and frame descriptor to StartupImage.
bool adopt_server_stamp_surface_005d78b0(StartupImage *image,
                                         nr::graphics::PixelSurface *surface,
                                         void *descriptor) {
  if (!image || !surface || image->surface || image->frame_count > 0)
    return false;
  image->surface = surface;
  image->frame_count = 1;
  void *name_buf = nullptr;
  if (!::_memAlloc(&name_buf, 16) || !name_buf)
    return false;
  image->name = static_cast<char *>(name_buf);
  static std::uint32_t stamp_id_counter = 0;
  const std::uint32_t seq = stamp_id_counter++ & 0xffffu;
  std::snprintf(image->name, 16, "%08x_%u",
                static_cast<std::uint32_t>(__rdtsc()), seq);
  image->frames = descriptor;
  return true;
}

std::uint32_t wrap_surface_as_stamp_image(nr::graphics::PixelSurface *surface,
                                          StartupImage *volatile *out) {
  void *img_raw = nullptr;
  void *desc_raw = nullptr;
  StartupImage *image = nullptr;
  if (::_memAlloc(&img_raw, sizeof(StartupImage)) && img_raw) {
    image = static_cast<StartupImage *>(img_raw);
    *image = {server_stamp_image_vtable_006f280c, 1, nullptr, nullptr, nullptr,
              0};
  }
  auto *desc = (::_memAlloc(&desc_raw, 12) && desc_raw)
                   ? static_cast<std::uint16_t *>(desc_raw)
                   : nullptr;
  if (image) {
    if (desc) {
      desc[0] = 0;
      desc[1] = 0;
      desc[2] = static_cast<std::uint16_t>(surface->width);
      desc[3] = static_cast<std::uint16_t>(surface->height);
      desc[4] = 0;
      desc[5] = 0;
      if (adopt_server_stamp_surface_005d78b0(image, surface, desc)) {
        *out = image;
        return 1;
      }
    }
    if (--image->references < 1)
      image->methods[0](image, nullptr, 1);
  }
  if (desc)
    ::_memFree(desc);
  release_startup_surface_005eb550(surface);
  return 0;
}

inline void write_rgb24_pixel(nr::graphics::PixelSurface *surface,
                              std::int32_t x, std::int32_t y,
                              std::uint8_t r, std::uint8_t g, std::uint8_t b) {
  if (x < 0 || x >= surface->width || y < 0 || y >= surface->height)
    return;
  std::uint8_t *dst =
      surface->pixels + static_cast<std::size_t>(y) * surface->stride +
      static_cast<std::size_t>(x) * 3u;
  dst[0] = r;
  dst[1] = g;
  dst[2] = b;
}

inline void write_bgra32_pixel(nr::graphics::PixelSurface *surface,
                               std::int32_t x, std::int32_t y,
                               const std::uint8_t bgra[4]) {
  if (x < 0 || x >= surface->width || y < 0 || y >= surface->height)
    return;
  std::uint8_t *dst =
      surface->pixels + static_cast<std::size_t>(y) * surface->stride +
      static_cast<std::size_t>(x) * 4u;
  std::memcpy(dst, bgra, 4);
}

// server.exe 005D53F0: decode BMP (1/4/8/24-bit, RGB/RLE4/RLE8) into format 6.
bool read_bmp_surface_005d53f0(PapyFile *file,
                               nr::graphics::PixelSurface **out) {
  *out = nullptr;
  const unsigned long start_pos = ::fileGetCurrentPosition(file);
  std::uint8_t file_hdr[14]{};
  if (!::_fileReadExact(file, file_hdr, sizeof(file_hdr)))
    return false;
  const std::uint16_t signature =
      static_cast<std::uint16_t>(file_hdr[0] | (file_hdr[1] << 8));
  if (signature != 0x4d42u)
    return false;
  std::uint32_t pixel_offset = 0;
  std::memcpy(&pixel_offset, file_hdr + 10, 4);

  std::uint32_t info_size = 0;
  if (!::_fileReadExact(file, &info_size, 4))
    return false;
  std::int32_t width = 0, height = 0;
  std::uint16_t planes = 0, bits = 0;
  std::uint32_t compression = 0;
  if (info_size == 12u) {
    std::uint16_t w16 = 0, h16 = 0;
    if (!::_fileReadExact(file, &w16, 2) || !::_fileReadExact(file, &h16, 2) ||
        !::_fileReadExact(file, &planes, 2) ||
        !::_fileReadExact(file, &bits, 2))
      return false;
    width = w16;
    height = h16;
  } else if (info_size >= 40u) {
    std::uint8_t rest[36]{};
    if (!::_fileReadExact(file, rest, sizeof(rest)))
      return false;
    std::memcpy(&width, rest + 0, 4);
    std::memcpy(&height, rest + 4, 4);
    std::memcpy(&planes, rest + 8, 2);
    std::memcpy(&bits, rest + 10, 2);
    std::memcpy(&compression, rest + 12, 4);
    if (info_size > 40u &&
        !::fileSeekFromCurrent(file, static_cast<long>(info_size - 40u)))
      return false;
  } else {
    return false;
  }
  if (compression != 0u && compression != 1u && compression != 2u)
    return false;
  if (bits != 1u && bits != 4u && bits != 8u && bits != 24u)
    return false;

  std::uint8_t palette[256][3]{};
  if (bits <= 8u) {
    const std::uint32_t count = 1u << bits;
    const std::uint32_t entry_bytes = info_size < 13u ? 3u : 4u;
    for (std::uint32_t i = 0; i < count; ++i) {
      std::uint8_t entry[4]{};
      if (!::_fileReadExact(file, entry, entry_bytes))
        return false;
      palette[i][0] = entry[2]; // R
      palette[i][1] = entry[1]; // G
      palette[i][2] = entry[0]; // B
    }
  }

  const bool bottom_up = height >= 0;
  if (height < 0)
    height = -height;
  nr::graphics::PixelSurface *surface = nullptr;
  if (!create_server_surface_005ea520(&surface, 6u, width, height))
    return false;

  bool decoded = false;
  if (::fileSeekFromStart(file, static_cast<long>(start_pos + pixel_offset))) {
    if (compression == 0u) {
      const std::uint32_t row_bytes =
          ((static_cast<std::uint32_t>(width) * bits + 31u) / 32u) * 4u;
      void *row_raw = nullptr;
      if (::_memAlloc(&row_raw, row_bytes) && row_raw) {
        auto *row = static_cast<std::uint8_t *>(row_raw);
        decoded = true;
        for (std::int32_t r = 0; r < height && decoded; ++r) {
          if (!::_fileReadExact(file, row, row_bytes)) {
            decoded = false;
            break;
          }
          const std::int32_t y = bottom_up ? (height - 1 - r) : r;
          for (std::int32_t x = 0; x < width; ++x) {
            if (bits == 24u) {
              const std::uint8_t *p = row + static_cast<std::size_t>(x) * 3u;
              write_rgb24_pixel(surface, x, y, p[2], p[1], p[0]);
            } else {
              std::uint8_t idx = 0;
              if (bits == 8u) {
                idx = row[x];
              } else if (bits == 4u) {
                idx = (x & 1) ? (row[x >> 1] & 0x0fu)
                              : ((row[x >> 1] >> 4) & 0x0fu);
              } else {
                idx = (row[x >> 3] >> (7 - (x & 7))) & 1u;
              }
              write_rgb24_pixel(surface, x, y, palette[idx][0],
                                palette[idx][1], palette[idx][2]);
            }
          }
        }
        ::_memFree(row_raw);
      }
    } else if (compression == 1u && bits == 8u) {
      std::int32_t x = 0, r = 0;
      decoded = true;
      while (decoded) {
        std::uint8_t pair[2]{};
        if (!::_fileReadExact(file, pair, 2)) {
          decoded = false;
          break;
        }
        if (pair[0] > 0) {
          const std::int32_t y = bottom_up ? (height - 1 - r) : r;
          for (std::uint32_t k = 0; k < pair[0]; ++k, ++x)
            write_rgb24_pixel(surface, x, y, palette[pair[1]][0],
                              palette[pair[1]][1], palette[pair[1]][2]);
        } else if (pair[1] == 0) {
          x = 0;
          ++r;
        } else if (pair[1] == 1) {
          break;
        } else if (pair[1] == 2) {
          std::uint8_t delta[2]{};
          if (!::_fileReadExact(file, delta, 2)) {
            decoded = false;
            break;
          }
          x += delta[0];
          r += delta[1];
        } else {
          const std::uint32_t run = pair[1];
          const std::int32_t y = bottom_up ? (height - 1 - r) : r;
          for (std::uint32_t k = 0; k < run; ++k, ++x) {
            std::uint8_t idx = 0;
            if (!::_fileReadExact(file, &idx, 1)) {
              decoded = false;
              break;
            }
            write_rgb24_pixel(surface, x, y, palette[idx][0], palette[idx][1],
                              palette[idx][2]);
          }
          if (decoded && (run & 1u) != 0) {
            std::uint8_t pad = 0;
            decoded = ::_fileReadExact(file, &pad, 1) != 0;
          }
        }
      }
    } else if (compression == 2u && bits == 4u) {
      std::int32_t x = 0, r = 0;
      decoded = true;
      while (decoded) {
        std::uint8_t pair[2]{};
        if (!::_fileReadExact(file, pair, 2)) {
          decoded = false;
          break;
        }
        if (pair[0] > 0) {
          const std::int32_t y = bottom_up ? (height - 1 - r) : r;
          for (std::uint32_t k = 0; k < pair[0]; ++k, ++x) {
            const std::uint8_t idx =
                (k & 1u) ? (pair[1] & 0x0fu) : ((pair[1] >> 4) & 0x0fu);
            write_rgb24_pixel(surface, x, y, palette[idx][0], palette[idx][1],
                              palette[idx][2]);
          }
        } else if (pair[1] == 0) {
          x = 0;
          ++r;
        } else if (pair[1] == 1) {
          break;
        } else if (pair[1] == 2) {
          std::uint8_t delta[2]{};
          if (!::_fileReadExact(file, delta, 2)) {
            decoded = false;
            break;
          }
          x += delta[0];
          r += delta[1];
        } else {
          const std::uint32_t run = pair[1];
          const std::uint32_t byte_count = (run + 1u) >> 1;
          const std::int32_t y = bottom_up ? (height - 1 - r) : r;
          std::uint8_t b = 0;
          for (std::uint32_t k = 0; k < run; ++k, ++x) {
            if ((k & 1u) == 0 && !::_fileReadExact(file, &b, 1)) {
              decoded = false;
              break;
            }
            const std::uint8_t idx = (k & 1u) ? (b & 0x0fu) : ((b >> 4) & 0x0fu);
            write_rgb24_pixel(surface, x, y, palette[idx][0], palette[idx][1],
                              palette[idx][2]);
          }
          if (decoded && (byte_count & 1u) != 0) {
            std::uint8_t pad = 0;
            decoded = ::_fileReadExact(file, &pad, 1) != 0;
          }
        }
      }
    }
  }
  if (decoded) {
    *out = surface;
    return true;
  }
  release_startup_surface_005eb550(surface);
  return false;
}

// server.exe 005D5180: decode BMP from open PapyFile stream into StartupImage.
std::uint32_t load_bmp_stream_005d5180(PapyFile *file,
                                       StartupImage *volatile *out) {
  *out = nullptr;
  nr::graphics::PixelSurface *surface = nullptr;
  if (!read_bmp_surface_005d53f0(file, &surface))
    return 0;
  return wrap_surface_as_stamp_image(surface, out);
}

// server.exe 005D5130: open BMP path and decode into StartupImage.
std::uint32_t load_bmp_path_005d5130(const char *path,
                                     StartupImage *volatile *out) {
  *out = nullptr;
  PapyFile *file = nullptr;
  if (::fileOpenRead(&file, path) != 1)
    return 0;
  const std::uint32_t ok = load_bmp_stream_005d5180(file, out);
  ::fileClose(file);
  return ok;
}

// server.exe 005ECB50: read one 15/16/24/32-bit TGA pixel as BGRA32.
bool read_tga_pixel_005ecb50(std::uint8_t out_bgra[4], PapyFile *file,
                             std::uint8_t bpp) {
  if (bpp == 15u || bpp == 16u) {
    std::uint16_t raw = 0;
    if (!::_fileReadExact(file, &raw, 2))
      return false;
    out_bgra[0] = static_cast<std::uint8_t>((raw & 0x1fu) << 3);
    out_bgra[1] = static_cast<std::uint8_t>((raw >> 2) & 0xf8u);
    out_bgra[2] = static_cast<std::uint8_t>((raw >> 7) & 0xf8u);
    out_bgra[3] = 0xffu;
    return true;
  }
  if (bpp == 24u) {
    if (!::_fileReadExact(file, out_bgra, 3))
      return false;
    out_bgra[3] = 0xffu;
    return true;
  }
  if (bpp == 32u)
    return ::_fileReadExact(file, out_bgra, 4) != 0;
  return false;
}

// server.exe 005EC130: decode TGA (15/16/24/32-bit, raw or RLE) into format 7.
bool read_tga_surface_005ec130(nr::graphics::PixelSurface **out, PapyFile *file,
                               std::uint32_t format) {
  *out = nullptr;
  std::uint8_t hdr[18]{};
  if (!::_fileReadExact(file, hdr, sizeof(hdr)))
    return false;
  const std::uint8_t id_len = hdr[0];
  const std::uint8_t cmap_type = hdr[1];
  const std::uint8_t img_type = hdr[2];
  const std::uint16_t cmap_len =
      static_cast<std::uint16_t>(hdr[5] | (hdr[6] << 8));
  const std::uint8_t cmap_bits = hdr[7];
  const std::int32_t width =
      static_cast<std::int32_t>(hdr[12] | (hdr[13] << 8));
  const std::int32_t height =
      static_cast<std::int32_t>(hdr[14] | (hdr[15] << 8));
  const std::uint8_t bpp = hdr[16];
  const std::uint8_t desc = hdr[17];
  if (bpp != 15u && bpp != 16u && bpp != 24u && bpp != 32u)
    return false;
  nr::graphics::PixelSurface *surface = nullptr;
  if (!create_server_surface_005ea520(&surface, format, width, height))
    return false;
  const long skip = static_cast<long>(id_len) +
                    (cmap_type ? static_cast<long>(cmap_len) * cmap_bits / 8 : 0);
  if (skip != 0 && !::fileSeekFromCurrent(file, skip)) {
    release_startup_surface_005eb550(surface);
    return false;
  }
  const bool left_to_right = ((desc >> 4) & 1u) == 0;
  const bool top_to_bottom = ((desc >> 5) & 1u) != 0;
  const bool is_rle = ((img_type >> 3) & 1u) != 0;
  const std::int32_t total = width * height;
  bool ok = true;
  auto emit_pixel = [&](std::int32_t index, const std::uint8_t bgra[4]) {
    const std::int32_t row = index / width;
    const std::int32_t col = index % width;
    const std::int32_t x = left_to_right ? col : (width - 1 - col);
    const std::int32_t y = top_to_bottom ? row : (height - 1 - row);
    write_bgra32_pixel(surface, x, y, bgra);
  };
  if (is_rle) {
    std::int32_t written = 0;
    while (written < total && ok) {
      std::uint8_t packet = 0;
      if (!::_fileReadExact(file, &packet, 1)) {
        ok = false;
        break;
      }
      const std::int32_t count = (packet & 0x7fu) + 1;
      if ((packet & 0x80u) != 0) {
        std::uint8_t bgra[4]{};
        if (!read_tga_pixel_005ecb50(bgra, file, bpp)) {
          ok = false;
          break;
        }
        for (std::int32_t k = 0; k < count && written < total; ++k, ++written)
          emit_pixel(written, bgra);
      } else {
        for (std::int32_t k = 0; k < count && written < total; ++k, ++written) {
          std::uint8_t bgra[4]{};
          if (!read_tga_pixel_005ecb50(bgra, file, bpp)) {
            ok = false;
            break;
          }
          emit_pixel(written, bgra);
        }
      }
    }
  } else {
    for (std::int32_t i = 0; i < total && ok; ++i) {
      std::uint8_t bgra[4]{};
      if (!read_tga_pixel_005ecb50(bgra, file, bpp)) {
        ok = false;
        break;
      }
      emit_pixel(i, bgra);
    }
  }
  if (ok) {
    *out = surface;
    return true;
  }
  release_startup_surface_005eb550(surface);
  return false;
}

// server.exe 005D52E0: decode TGA from open PapyFile stream into StartupImage.
std::uint32_t load_tga_stream_005d52e0(PapyFile *file,
                                       StartupImage *volatile *out) {
  *out = nullptr;
  nr::graphics::PixelSurface *surface = nullptr;
  if (!read_tga_surface_005ec130(&surface, file, 7u))
    return 0;
  return wrap_surface_as_stamp_image(surface, out);
}

// server.exe 005D5290: open TGA path and decode into StartupImage.
std::uint32_t load_tga_path_005d5290(const char *path,
                                     StartupImage *volatile *out) {
  *out = nullptr;
  PapyFile *file = nullptr;
  if (::fileOpenRead(&file, path) != 1)
    return 0;
  const std::uint32_t ok = load_tga_stream_005d52e0(file, out);
  ::fileClose(file);
  return ok;
}

// server.exe 00507D80: foreground action to load a stamp image into renderer.
void __cdecl rec_load_stamp_fg_00507d80(void *out_ptr, void *in_ptr) {
  auto *res = static_cast<RecStampLoadResult *>(out_ptr);
  auto *args = static_cast<RecStampLoadArgs *>(in_ptr);
  StartupImage *volatile img = nullptr;
  if (::fileChDir(rec_effect_base_dir_00505e20(args->is_standard))) {
    std::uint32_t loaded = 0;
    if (args->is_standard != 0) {
      loaded = load_startup_image_path_005d3590(args->name, &img);
    } else if (rec_has_ext_00504590(args->name, ".bmp")) {
      loaded = load_bmp_path_005d5130(args->name, &img);
    } else if (rec_has_ext_00504590(args->name, ".tga")) {
      loaded = load_tga_path_005d5290(args->name, &img);
    }
    if (loaded && img && rec_create_renderer_stamp_005d3440(img, &res->handle)) {
      res->ok = 1;
      return;
    }
  }
  res->handle = nullptr;
  res->ok = 0;
}

// server.exe 00507D30: request foreground stamp load.
std::uint32_t rec_load_stamp_00507d30(const char *name, std::uint8_t is_standard,
                                      void **out_handle) {
  RecStampLoadArgs args{name, is_standard};
  RecStampLoadResult res{nullptr, 0};
  request_foreground_action_005f74b0(&rec_load_stamp_fg_00507d80, &res, &args);
  *out_handle = res.handle;
  return res.ok;
}

// server.exe 00507E80: foreground action to retain/addref a stamp texture.
void __cdecl rec_retain_stamp_fg_00507e80(void *out_ok, void *obj) {
  using AddRefFn = void(__thiscall *)(void *);
  void *const *vt = *reinterpret_cast<void *const *const *>(obj);
  reinterpret_cast<AddRefFn>(vt[0])(obj);
  *static_cast<std::uint32_t *>(out_ok) = 1;
}

// server.exe 00507E30: retain an existing stamp texture handle.
std::uint32_t rec_retain_stamp_00507e30(void **out_handle, void *src_handle) {
  std::uint32_t ok = 0;
  request_foreground_action_005f74b0(&rec_retain_stamp_fg_00507e80, &ok, src_handle);
  if (ok == 1) {
    *out_handle = src_handle;
    return 1;
  }
  *out_handle = nullptr;
  return 0;
}

// server.exe 00507BF0: attach a resource node for a stamp (0x13) or sound (0x14) event.
std::uint32_t rec_add_resource_00507bf0(std::uint32_t record, std::uint32_t ev,
                                        std::uint32_t is_embedded) {
  const std::uint16_t type = at<std::uint16_t>(reinterpret_cast<void *>(ev));
  if (type != 0x14 && type != 0x13)
    return 1;
  const std::uint32_t node_addr = image<std::uint32_t>(0x00b71666);
  if (node_addr == 0)
    return 0;
  auto *node = reinterpret_cast<std::uint8_t *>(node_addr);
  auto *ev_bytes = reinterpret_cast<std::uint8_t *>(ev);

  if (is_embedded == 0) {
    if (type == 0x14) {
      if (!::fileChDir(rec_effect_base_dir_00505e20(ev_bytes[4] & 1u)))
        return 0;
      void *snd = create_sound_sample_resource_004ece30(
          reinterpret_cast<const char *>(ev_bytes + 5), 1.0f, 0);
      at<void *>(node + 8) = snd;
      if (!snd)
        return 0;
      at<std::uint32_t>(static_cast<std::uint8_t *>(snd) + 4) = 0;
    } else if (type == 0x13) {
      void *handle = nullptr;
      if (!rec_load_stamp_00507d30(reinterpret_cast<const char *>(ev_bytes + 0x11),
                                   ev_bytes[0x10] & 1u, &handle))
        return 0;
      at<void *>(node + 8) = handle;
    }
  } else if (is_embedded == 1) {
    if (type == 0x14) {
      std::uint8_t *emb = rec_find_embedded_resource_00508210(
          reinterpret_cast<const char *>(ev_bytes + 5));
      if (!emb)
        return 0;
      at<void *>(node + 8) = at<void *>(emb + 0x10a);
      at<std::uint32_t>(emb + 0x10e) = at<std::uint32_t>(emb + 0x10e) + 1;
    } else if (type == 0x13) {
      std::uint8_t *emb = rec_find_embedded_resource_00508210(
          reinterpret_cast<const char *>(ev_bytes + 0x11));
      if (!emb)
        return 0;
      void *handle = nullptr;
      if (rec_retain_stamp_00507e30(&handle, at<void *>(emb + 0x10a)) != 1)
        return 0;
      at<void *>(node + 8) = handle;
      at<std::uint32_t>(emb + 0x10e) = at<std::uint32_t>(emb + 0x10e) + 1;
    }
  } else {
    return 0;
  }

  const std::uint32_t next_free = at<std::uint32_t>(node + 0x10);
  at<std::uint32_t>(node + 0x00) = record;
  at<std::uint32_t>(node + 0x04) = ev;
  at<std::uint32_t>(node + 0x0c) = is_embedded;
  image<std::uint32_t>(0x00b71666) = next_free;
  at<std::uint32_t>(node + 0x10) = image<std::uint32_t>(0x00b71662);
  image<std::uint32_t>(0x00b71662) = node_addr;
  return 1;
}

// server.exe 00507F20: clone one resource node with address offset delta.
std::uint32_t rec_clone_resource_00507f20(std::uint32_t src_addr, std::int32_t delta) {
  const std::uint32_t dst_addr = image<std::uint32_t>(0x00b71666);
  if (dst_addr == 0)
    return 0;
  auto *src = reinterpret_cast<std::uint8_t *>(src_addr);
  auto *dst = reinterpret_cast<std::uint8_t *>(dst_addr);
  auto *ev = at<std::uint8_t *>(src + 4);
  const std::uint16_t type = at<std::uint16_t>(ev);

  if (type == 0x13) {
    void *handle = nullptr;
    if (rec_retain_stamp_00507e30(&handle, at<void *>(src + 8)) != 1)
      return 0;
    at<void *>(dst + 8) = handle;
  } else if (type == 0x14) {
    if (at<std::uint32_t>(src + 0x0c) == 0) {
      if (!::fileChDir(rec_effect_base_dir_00505e20(ev[4] & 1u)))
        return 0;
      void *snd = create_sound_sample_resource_004ece30(
          reinterpret_cast<const char *>(ev + 5), 1.0f, 0);
      at<void *>(dst + 8) = snd;
      if (!snd)
        return 0;
      at<std::uint32_t>(static_cast<std::uint8_t *>(snd) + 4) = 0;
    } else {
      void *snd = at<void *>(src + 8);
      at<void *>(dst + 8) = snd;
      if (!snd)
        return 0;
    }
  } else {
    return 0;
  }

  const std::uint32_t next_free = at<std::uint32_t>(dst + 0x10);
  at<std::uint32_t>(dst + 0x00) = static_cast<std::uint32_t>(at<std::uint32_t>(src + 0) + delta);
  at<std::uint32_t>(dst + 0x04) = static_cast<std::uint32_t>(at<std::uint32_t>(src + 4) + delta);
  at<std::uint32_t>(dst + 0x0c) = at<std::uint32_t>(src + 0x0c);
  image<std::uint32_t>(0x00b71666) = next_free;
  at<std::uint32_t>(dst + 0x10) = image<std::uint32_t>(0x00b71662);
  image<std::uint32_t>(0x00b71662) = dst_addr;
  return 1;
}

// server.exe 00507EA0: clone all resource nodes in [begin, end) with address offset delta.
std::uint32_t rec_clone_resources_in_range_00507ea0(std::uint32_t begin, std::uint32_t end,
                                                    std::int32_t delta) {
  std::uint32_t cursor = 0;
  while (rec_next_resource_node_005081c0(&cursor)) {
    const std::uint32_t ev = at<std::uint32_t>(reinterpret_cast<void *>(cursor + 4u));
    if (ev >= begin && ev < end) {
      if (!rec_clone_resource_00507f20(cursor, delta)) {
        rec_remove_resources_00508000(static_cast<std::uint32_t>(begin + delta),
                                      static_cast<std::uint32_t>(end + delta));
        return 0;
      }
    }
  }
  return 1;
}

// server.exe 00507990: evaluate active fade (0x16) or volume fade (0x1C) effect.
void rec_eval_fade_effect_00507990(void *slot_ptr) {
  auto *slot = static_cast<std::uint8_t *>(slot_ptr);
  auto *ev = at<std::uint8_t *>(slot + 4);
  const std::uint16_t type = at<std::uint16_t>(ev);
  if (type == 0x16) {
    const float dur = rec_event_float_duration_00507330(type, ev + 4);
    if (dur <= 0.0f) {
      image<float>(0x00b8d992) = 1.0f;
      return;
    }
    float v = at<float>(slot + 8) / dur;
    if (ev[8] & 1u)
      v = 1.0f - v;
    if (v < 0.0f)
      v = 0.0f;
    else if (v > 1.0f)
      v = 1.0f;
    image<float>(0x00b8d992) = v;
  } else if (type == 0x1c) {
    const float dur = rec_event_float_duration_00507330(type, ev + 4);
    float v = 0.0f;
    if (dur <= 0.0f) {
      v = at<float>(ev + 8);
    } else {
      const float start_v = at<float>(ev + 12);
      const float end_v = at<float>(ev + 8);
      v = start_v + (end_v - start_v) * (at<float>(slot + 8) / dur);
    }
    if (v < 0.0f)
      v = 0.0f;
    else if (v > 1.0f)
      v = 1.0f;
    image<float>(0x00b8d996) = v;
  }
}

// server.exe 005077A0: advance all active replay effects by dt seconds.
void rec_advance_effects_005077a0(float dt, std::uint8_t skip_pause_resume) {
  std::uint32_t cursor = 0;
  while (next_replay_effect_00507b60(&cursor)) {
    auto *slot = reinterpret_cast<std::uint8_t *>(cursor);
    auto *ev = at<std::uint8_t *>(slot + 4);
    const std::uint16_t type = at<std::uint16_t>(ev);
    const bool is_pause = (type == 0x19 && (ev[8] & 0xfe) == 0);
    const float next_t = at<float>(slot + 8) + dt;
    at<float>(slot + 8) = next_t;

    const float dur = static_cast<float>(replay_effect_duration_00507280(type, ev + 4));
    if ((!is_pause || !skip_pause_resume) && next_t >= 0.0f && next_t <= dur) {
      rec_eval_fade_effect_00507990(slot);
      continue;
    }

    if (is_pause && !skip_pause_resume) {
      if (image<std::uint32_t>(0x00b8d61a) == 0 &&
          image<std::uint8_t>(0x00b8d61e) == 0 &&
          image<std::uint32_t>(0x00b8d60a) == 1) {
        change_recording_playback_00501fb0(0.0f, 1, 1);
        image<std::uint32_t>(0x00b8d9a2) = 1;
        image<std::uint8_t>(0x00b8d9a6) = 0;
      }
    } else if (type == 0x16) {
      const bool forward = (dt > 0.0f);
      const bool fade_out = (ev[8] & 1u) != 0;
      image<float>(0x00b8d992) = (forward != fade_out) ? 1.0f : 0.0f;
    } else if (type == 0x1c) {
      image<std::uint32_t>(0x00b8d996) =
          (dt > 0.0f) ? at<std::uint32_t>(ev + 8) : at<std::uint32_t>(ev + 12);
    } else if (type == 0x14) {
      rec_voice_done_cb_005075a0(slot);
    }
    at<std::uint32_t>(slot + 0) = 0;
    at<std::uint32_t>(slot + 4) = 0;
  }
}

// server.exe 005051C0: count records inclusively from begin to end.
std::uint32_t rec_count_records_005051c0(std::uint32_t begin, std::uint32_t end) {
  if (!begin || !end)
    return 0;
  std::uint32_t count = 1;
  std::uint32_t cur = begin;
  while (cur != end) {
    ++count;
    cur = next_controller_record_005019b0(cur);
    if (!cur)
      break;
  }
  return count;
}

// server.exe 00505210: release clipboard buffer at 0x00B70E41..0x00B70E51.
void rec_release_clipboard_00505210() {
  const std::uint32_t buf = image<std::uint32_t>(0x00b70e41);
  if (buf) {
    rec_remove_resources_00508000(buf, buf + image<std::uint32_t>(0x00b70e49));
    ::_memFree(reinterpret_cast<void *>(buf));
  }
  image<std::uint32_t>(0x00b70e41) = 0;
  image<std::uint32_t>(0x00b70e45) = 0;
  image<std::uint32_t>(0x00b70e49) = 0;
  image<std::uint32_t>(0x00b70e4d) = 0;
  image<std::uint32_t>(0x00b70e51) = 0;
}

// server.exe 00505910: grow replay tape buffer if needed to fit `needed` additional bytes.
std::uint32_t rec_ensure_tape_space_00505910(std::int32_t needed) {
  if (controller_event_space_00501800() >= needed)
    return 1;
  std::uint32_t grow = 0x100000u;
  if (needed + 3 > static_cast<std::int32_t>(grow))
    grow = ((((static_cast<std::uint32_t>(needed + 3) - 0x100001u) >> 20) + 2u) << 20);
  const std::uint32_t new_size = image<std::uint32_t>(0x00b6fe1c) + grow;
  void *new_alloc = nullptr;
  if (!::_memAlloc(&new_alloc, new_size)) {
    rec_message_queue_0055c310()->write(2, "Could not increase replay tape size.");
    return 0;
  }
  const std::uint32_t new_alloc_addr = reinterpret_cast<std::uint32_t>(new_alloc);
  const std::int32_t align = controller_event_alignment_005ad140(new_alloc_addr);
  const std::uint32_t new_begin = new_alloc_addr + static_cast<std::uint32_t>(align);
  const std::uint32_t old_begin = image<std::uint32_t>(0x00b6fe20);
  const std::uint32_t old_end = image<std::uint32_t>(0x00b6fe28);
  std::memcpy(reinterpret_cast<void *>(new_begin),
              reinterpret_cast<const void *>(old_begin), old_end - old_begin);
  ::_memFree(image<void *>(0x00b6fe18));

  image<std::uint32_t>(0x00b6fe18) = new_alloc_addr;
  image<std::uint32_t>(0x00b6fe1c) = new_size;
  image<std::uint32_t>(0x00b6fe24) = new_size - static_cast<std::uint32_t>(align);

  const std::int32_t delta = static_cast<std::int32_t>(new_begin - old_begin);
  rec_relocate_resources_00508150(old_begin, old_end, delta);
  rec_relocate_effects_00507ac0(old_begin, old_end, delta);

  auto shift_global = [&](std::uint32_t gaddr) {
    const std::uint32_t v = image<std::uint32_t>(gaddr);
    if (v >= old_begin && v <= old_end)
      image<std::uint32_t>(gaddr) = static_cast<std::uint32_t>(v + delta);
  };
  shift_global(0x00b6fe20);
  shift_global(0x00b6fe28);
  shift_global(0x00b6fe2c);
  shift_global(0x00b8d5fe);
  shift_global(0x00b8d602);
  shift_global(0x00b8d606);
  shift_global(0x00b8d60e);
  shift_global(0x00b8d625);
  return 1;
}

// server.exe 00505F10: recompute reverse-transition state across all replay timeline events.
void rec_recompute_timeline_00505f10() {
  float fade_val = 1.0f;
  float vol_val = 1.0f;
  std::uint32_t cur_cam = 0x13u;
  std::int32_t cur_car = static_cast<std::int32_t>(selected_model_index_0055a610());
  std::int32_t cur_rate = 1;
  std::uint8_t cur_slow = 0;
  std::uint8_t cur_toggles[3] = {0, 1, 0};

  const std::uint32_t oldest = image<std::uint32_t>(0x00b6fe2c);
  for (std::uint32_t rec = oldest; rec != 0; rec = next_controller_record_005019b0(rec)) {
    std::int32_t rem = static_cast<std::int32_t>(at<std::uint16_t>(reinterpret_cast<void *>(rec))) - 8;
    std::uint32_t ev = rec + 8u;
    while (rem > 0) {
      if (ev == image<std::uint32_t>(0x00b6fe28))
        ev = image<std::uint32_t>(0x00b6fe20);
      auto *eb = reinterpret_cast<std::uint8_t *>(ev);
      const std::uint16_t type = at<std::uint16_t>(eb);
      switch (type) {
      case 0x16: {
        if (rec == oldest) {
          const std::uint8_t b = eb[8];
          eb[8] = static_cast<std::uint8_t>((b & ~2u) | (((~b) << 1) & 2u));
        } else {
          const std::uint8_t was_zero = (fade_val == 0.0f) ? 1u : 0u;
          eb[8] = static_cast<std::uint8_t>((eb[8] & ~2u) | ((was_zero << 1) & 2u));
        }
        fade_val = (eb[8] & 1u) ? 0.0f : 1.0f;
        break;
      }
      case 0x17: {
        if (rec == oldest) {
          eb[5] = eb[4];
          cur_cam = eb[4];
        } else {
          eb[5] = static_cast<std::uint8_t>(cur_cam);
          cur_cam = eb[4];
        }
        break;
      }
      case 0x18: {
        if (rec == oldest) {
          eb[5] = eb[4];
          cur_car = static_cast<std::int8_t>(eb[4]);
        } else {
          eb[5] = static_cast<std::uint8_t>(cur_car);
          cur_car = static_cast<std::int8_t>(eb[4]);
        }
        break;
      }
      case 0x19: {
        eb[9] = static_cast<std::uint8_t>((static_cast<std::uint8_t>(cur_rate) << 1) |
                                          (cur_slow & 1u));
        cur_rate = static_cast<std::int32_t>(eb[8] >> 1);
        cur_slow = eb[8] & 1u;
        break;
      }
      case 0x1b: {
        if (rec == oldest)
          eb[6] = eb[5];
        else
          eb[6] = cur_toggles[eb[4]];
        cur_toggles[eb[4]] = eb[5] ? 1u : 0u;
        break;
      }
      case 0x1c: {
        if (rec == oldest)
          at<float>(eb + 12) = at<float>(eb + 8);
        else
          at<float>(eb + 12) = vol_val;
        vol_val = at<float>(eb + 8);
        break;
      }
      default:
        break;
      }
      const std::uint16_t ev_len = at<std::uint16_t>(eb + 2);
      const std::int32_t pad = controller_event_alignment_005ad140(ev + ev_len);
      const std::int32_t step = static_cast<std::int32_t>(ev_len) + pad;
      rem -= step;
      ev += static_cast<std::uint32_t>(step);
    }
  }
  image<std::uint8_t>(0x00b70e56) = 1;
}

// server.exe 005062A0: insert staged event (from 0x00B70640) into `record`.
std::uint32_t rec_insert_staged_event_005062a0(std::uint32_t at_end, std::uint32_t record,
                                               std::uint32_t is_embedded) {
  if (!record)
    record = image<std::uint32_t>(0x00b8d60e);
  const std::uint32_t staging_base = reinterpret_cast<std::uint32_t>(cell(0x00b70640));
  const std::int32_t align = controller_event_alignment_005ad140(staging_base);
  const std::uint32_t ev_src = staging_base + 8u + static_cast<std::uint32_t>(align);
  const std::uint16_t raw_len = at<std::uint16_t>(reinterpret_cast<void *>(ev_src + 2u));
  const std::uint16_t step_u16 = static_cast<std::uint16_t>(
      raw_len + controller_event_alignment_005ad140(raw_len));
  const std::uint32_t step = step_u16;

  const char *err = "Programming error";
  if (record && image<std::uint8_t>(0x00b70e40) != 0 && step_u16 > 0)
    err = "Could not expand tape";
  if (rec_ensure_tape_space_00505910(static_cast<std::int32_t>(step)))
    err = "Frame would be too large";

  const std::uint32_t cur_rec_len = at<std::uint16_t>(reinterpret_cast<void *>(record));
  if (cur_rec_len + step >= 0xffffu) {
    rec_message_queue_0055c310()->write(2, err);
    return 0;
  }

  const std::uint32_t next_rec = next_controller_record_005019b0(record);
  if (next_rec)
    at<std::uint16_t>(reinterpret_cast<void *>(next_rec + 2u)) =
        static_cast<std::uint16_t>(cur_rec_len + step_u16);
  at<std::uint16_t>(reinterpret_cast<void *>(record)) =
      static_cast<std::uint16_t>(cur_rec_len + step_u16);

  const std::uint32_t insert_pos =
      at_end ? (record + at<std::uint16_t>(reinterpret_cast<void *>(record)))
             : (record + 8u);
  const std::uint32_t old_end = image<std::uint32_t>(0x00b6fe28);
  const std::uint32_t tail_bytes = old_end - insert_pos;
  std::memmove(reinterpret_cast<void *>(insert_pos + step),
               reinterpret_cast<const void *>(insert_pos), tail_bytes);
  std::memcpy(reinterpret_cast<void *>(insert_pos),
              reinterpret_cast<const void *>(ev_src), step);

  rec_relocate_effects_00507ac0(insert_pos, old_end, static_cast<std::int32_t>(step));
  rec_relocate_resources_00508150(insert_pos, old_end, static_cast<std::int32_t>(step));

  bool ok = rec_schedule_effect_00507410(record, insert_pos, 0u) != 0;
  if (!ok) {
    err = "Could not add item to active table.  Table too small?";
  } else {
    ok = rec_add_resource_00507bf0(record, insert_pos, is_embedded) != 0;
    if (!ok) {
      err = "Could not add item to resource table.  Table too small?";
      rec_remove_effects_in_range_005075f0(insert_pos, insert_pos + step);
    }
  }

  if (!ok) {
    rec_relocate_effects_00507ac0(insert_pos + step, old_end + step,
                                  -static_cast<std::int32_t>(step));
    rec_relocate_resources_00508150(insert_pos + step, old_end + step,
                                    -static_cast<std::int32_t>(step));
    std::memmove(reinterpret_cast<void *>(insert_pos),
                 reinterpret_cast<const void *>(insert_pos + step), tail_bytes);
    std::memset(reinterpret_cast<void *>(insert_pos + tail_bytes), 0, step);
    if (next_rec)
      at<std::uint16_t>(reinterpret_cast<void *>(next_rec + 2u)) =
          static_cast<std::uint16_t>(at<std::uint16_t>(reinterpret_cast<void *>(record)) - step_u16);
    at<std::uint16_t>(reinterpret_cast<void *>(record)) =
        static_cast<std::uint16_t>(at<std::uint16_t>(reinterpret_cast<void *>(record)) - step_u16);
    rec_message_queue_0055c310()->write(2, err);
    return 0;
  }

  auto shift_global = [&](std::uint32_t gaddr) {
    const std::uint32_t v = image<std::uint32_t>(gaddr);
    if (v >= insert_pos && v <= old_end)
      image<std::uint32_t>(gaddr) = v + step;
  };
  shift_global(0x00b8d60e);
  shift_global(0x00b6fe28);
  shift_global(0x00b8d5fe);
  shift_global(0x00b8d606);
  shift_global(0x00b8d625);

  const std::uint16_t ev_type = at<std::uint16_t>(reinterpret_cast<void *>(ev_src));
  if (rec_event_needs_recompute_00506530(ev_type)) {
    if (image<std::uint8_t>(0x00b70e57) != 0)
      rec_recompute_timeline_00505f10();
    else
      image<std::uint8_t>(0x00b70e56) = 0;
  }
  image<std::uint8_t>(0x00b70e55) = 1;
  return 1;
}

// server.exe 005AA130 / 005AA160: iterate active replay models at 0x00E0B2A8 (stride 0x15B8).
bool rec_next_model_005aa130(std::uint32_t *cursor) {
  const std::uint32_t base = reinterpret_cast<std::uint32_t>(cell(0x00e0b2a8));
  const std::uint32_t end = reinterpret_cast<std::uint32_t>(cell(0x00e4c528));
  if (*cursor == 0) {
    *cursor = base;
    return true;
  }
  const std::uint32_t next = *cursor + 0x15b8u;
  *cursor = next;
  if (next < end)
    return true;
  *cursor = 0;
  return false;
}

bool rec_next_active_model_005aa160(std::uint32_t *cursor) {
  while (rec_next_model_005aa130(cursor)) {
    if (at<std::uint8_t>(reinterpret_cast<void *>(*cursor + 0x59au)) != 0)
      return true;
  }
  return false;
}

// server.exe 00501D20: find 0-based index of `record` in the recording ring.
std::uint32_t rec_record_index_00501d20(std::uint32_t record) {
  if (!record)
    return 0;
  std::uint32_t back = record;
  std::uint32_t fwd = record;
  std::uint32_t steps = 0;
  while (fwd != 0 && back != 0) {
    ++steps;
    back = previous_controller_record_005019f0(back);
    fwd = next_controller_record_005019b0(fwd);
  }
  if (!back)
    return steps - 1u;
  return image<std::uint32_t>(0x00b8d5f6) - steps;
}

// server.exe 00501D70: scrub playback state around (record, index) to settle interpolated state.
void rec_seek_playback_00501d70(std::int32_t span, std::uint32_t record,
                                std::uint32_t index, std::uint8_t ignore_cut) {
  image<std::uint8_t>(0x00b8d991) = 0;
  image<std::uint8_t>(0x00b8d623) = 1;
  rec_clear_effects_005073a0();

  const std::int32_t total = image<std::int32_t>(0x00b8d5f6);
  std::int32_t dir = 1;
  if (span + static_cast<std::int32_t>(index) > total &&
      span - total + static_cast<std::int32_t>(index) < static_cast<std::int32_t>(index)) {
    dir = -1;
  }

  image<std::uint32_t>(0x00b8d60a) = 1;
  image<std::int32_t>(0x00b8d61a) = dir;
  image<std::uint8_t>(0x00b8d61e) = 0;
  image<std::uint32_t>(0x00b8d60e) = record;
  image<std::uint32_t>(0x00b8d612) = index;
  image<std::int32_t>(0x00b8d616) = -1;

  if (record && !advance_controller_playback_00502f90(0))
    image<std::int32_t>(0x00b8d61a) = 0;

  std::int32_t steps_taken = 0;
  std::int32_t rem = span;
  std::uint32_t cur = image<std::uint32_t>(0x00b8d60e);
  while (image<std::int32_t>(0x00b8d61a) != 0 && rem > 0 && cur != 0) {
    rec_advance_effects_005077a0(static_cast<float>(dir) * image<float>(0x00b70630), 1);
    if (!advance_controller_playback_00502f90(dir)) {
      image<std::int32_t>(0x00b8d61a) = 0;
      break;
    }
    if (!ignore_cut && (at<std::uint8_t>(reinterpret_cast<void *>(cur + 6u)) & 1u) != 0) {
      rem = span;
      steps_taken = 0;
    } else {
      ++steps_taken;
    }
    --rem;
    cur = image<std::uint32_t>(0x00b8d60e);
  }

  rec_clear_effects_005073a0();
  const std::int32_t rev = -dir;
  image<std::uint32_t>(0x00b8d60a) = 1;
  image<std::int32_t>(0x00b8d61a) = rev;
  image<std::uint8_t>(0x00b8d61e) = 0;
  image<std::int32_t>(0x00b8d616) = -1;

  if (image<std::uint32_t>(0x00b8d60e) != 0) {
    rec_advance_effects_005077a0(static_cast<float>(rev) * image<float>(0x00b70630), 1);
    if (!advance_controller_playback_00502f90(0))
      image<std::int32_t>(0x00b8d61a) = 0;
  }

  while (steps_taken != 0 && image<std::int32_t>(0x00b8d61a) != 0 &&
         image<std::uint32_t>(0x00b8d60e) != 0) {
    --steps_taken;
    rec_advance_effects_005077a0(static_cast<float>(rev) * image<float>(0x00b70630), 1);
    if (!advance_controller_playback_00502f90(rev)) {
      image<std::int32_t>(0x00b8d61a) = 0;
      break;
    }
  }

  rec_clear_effects_005073a0();
  image<std::uint8_t>(0x00b8d623) = 0;
  image<std::uint32_t>(0x00b8d60a) = 1;
  image<std::int32_t>(0x00b8d61a) = 1;
  image<std::uint8_t>(0x00b8d61e) = 0;
  image<std::int32_t>(0x00b8d616) = -1;
  if (image<std::uint32_t>(0x00b8d60e) != 0 && !advance_controller_playback_00502f90(0))
    image<std::int32_t>(0x00b8d61a) = 0;
}

// server.exe 00501A80: start replay playback at (record, index).
void rec_start_replay_at_00501a80(std::uint32_t record, std::int32_t index,
                                  std::uint8_t ignore_cut) {
  reset_recorded_state_00501bf0(0);
  if (!record)
    return;

  if (game_background_phase_0055a0b0() != 1) {
    auto *active = static_cast<std::uint8_t *>(active_model_transition_0055a120());
    const std::int32_t sub = game_background_subphase_0055a0d0();
    bool save_cam = false;
    if (sub != 3 && at<std::uint32_t>(active + 4) != 0) {
      save_cam = true;
    } else if (sub == 3 && at<std::uint32_t>(active + 4) != 0) {
      const std::uint32_t view = at<std::uint32_t>(active + 4);
      if (view != replay_driving_view_00411520()) {
        save_cam = true;
      } else {
        auto *car = at<std::uint8_t *>(active + 0x0c);
        const std::uint32_t car_idx = car ? at<std::uint32_t>(car + 0x5b2) : 0xffffffffu;
        if (car_idx != selected_model_index_0055a610())
          save_cam = true;
      }
    }
    if (save_cam) {
      image<std::uint32_t>(0x00b8d985) = at<std::uint32_t>(active + 4);
      auto *car = at<std::uint8_t *>(active + 0x0c);
      image<std::int32_t>(0x00b8d989) = car ? at<std::int32_t>(car + 0x5b2) : -1;
    }
    set_recording_transition_00568820(active, nullptr, 0, 0, 0.0f);
  }

  const std::int32_t saved_car = image<std::int32_t>(0x00b8d989);
  const std::uint32_t car_ptr =
      (saved_car < 0) ? 0u : recording_model_at_005a9e70(static_cast<std::uint32_t>(saved_car));
  std::uint32_t cam = image<std::uint32_t>(0x00b8d985);
  if (cam == 0)
    cam = 0x13u;
  reinterpret_cast<RecordingTransition *>(replay_model_transition_00502f80())
      ->set_00568930(cam, 0u, 0.0f, car_ptr);

  if (index < 0)
    index = static_cast<std::int32_t>(rec_record_index_00501d20(record));

  std::uint32_t model = 0;
  while (rec_next_active_model_005aa160(&model))
    stage_provider_00562b90(reinterpret_cast<void *>(model), 1u);

  rec_seek_playback_00501d70(0x24, record, static_cast<std::uint32_t>(index), ignore_cut);
}

// server.exe 00504870: scan replay records forward/backward until predicate returns true.
using RecScanPred = bool(__cdecl *)(std::uint32_t record, std::uint32_t ev,
                                    std::int32_t dir, void *ctx);

std::uint32_t rec_scan_records_00504870(std::uint32_t *out_rec, std::int32_t *out_idx,
                                        std::uint32_t *out_ev, std::uint32_t start_rec,
                                        std::int32_t start_idx, std::int32_t dir,
                                        RecScanPred pred, void *ctx, std::int32_t max_steps) {
  std::uint32_t rec = start_rec;
  std::int32_t idx = start_idx;
  while (rec != 0) {
    std::int32_t rem =
        static_cast<std::int32_t>(at<std::uint16_t>(reinterpret_cast<void *>(rec))) - 8;
    std::uint32_t ev = rec + 8u;
    while (rem > 0) {
      if (ev == image<std::uint32_t>(0x00b6fe28))
        ev = image<std::uint32_t>(0x00b6fe20);
      if (pred(rec, ev, dir, ctx)) {
        *out_rec = rec;
        *out_idx = idx;
        *out_ev = ev;
        return 1;
      }
      const std::uint16_t len = at<std::uint16_t>(reinterpret_cast<void *>(ev + 2u));
      const std::int32_t step =
          static_cast<std::int32_t>(len) + controller_event_alignment_005ad140(ev + len);
      rem -= step;
      ev += static_cast<std::uint32_t>(step);
    }
    if (max_steps > 0 && --max_steps == 0) {
      *out_rec = rec;
      *out_idx = idx;
      *out_ev = 0;
      return 0;
    }
    if (idx >= 0)
      idx += (dir >= 0) ? 1 : -1;
    rec = (dir < 0) ? previous_controller_record_005019f0(rec)
                    : next_controller_record_005019b0(rec);
  }
  *out_rec = 0;
  *out_idx = -1;
  *out_ev = 0;
  return 0;
}

// --- Local StartupLapRecords helpers (server.exe 00542F20..005442A0) ---
// Layout: +0x00 rows, +0x04 cols, +0x08 row_shift, +0x0C cells*, +0x10 row_cache*,
//         +0x14 col_leaders*, +0x18 active_rows, +0x1C max_row, +0x20 max_lap,
//         +0x24 max_lap_row, +0x28 best_lap, +0x2C best_row, +0x30 best_time (double),
//         +0x38 lead_changes, +0x3C leader_row, +0x40 leader_lap.

double rec_grid_cell_time_00543390(const void *grid, std::int32_t row, std::int32_t col) {
  auto *g = static_cast<const std::uint8_t *>(grid);
  const std::uint32_t shift = at<std::uint32_t>(const_cast<std::uint8_t *>(g) + 8);
  const auto *cells = at<const std::uint32_t *>(const_cast<std::uint8_t *>(g) + 0x0c);
  const std::uint32_t ticks = cells[(static_cast<std::uint32_t>(row) << shift) + col] & 0x0fffffffu;
  return static_cast<double>(ticks) * 0.001;
}

std::uint32_t rec_grid_flag28_005433d0(const void *grid, std::int32_t row, std::int32_t col) {
  auto *g = static_cast<const std::uint8_t *>(grid);
  const std::uint32_t shift = at<std::uint32_t>(const_cast<std::uint8_t *>(g) + 8);
  const auto *cells = at<const std::uint32_t *>(const_cast<std::uint8_t *>(g) + 0x0c);
  return (cells[(static_cast<std::uint32_t>(row) << shift) + col] >> 28) & 1u;
}

std::uint32_t rec_grid_flag31_00543430(const void *grid, std::int32_t row, std::int32_t col) {
  auto *g = static_cast<const std::uint8_t *>(grid);
  const std::uint32_t shift = at<std::uint32_t>(const_cast<std::uint8_t *>(g) + 8);
  const auto *cells = at<const std::uint32_t *>(const_cast<std::uint8_t *>(g) + 0x0c);
  return cells[(static_cast<std::uint32_t>(row) << shift) + col] >> 31;
}

std::int32_t rec_grid_lap_at_time_00543a20(const void *grid, double cutoff, std::int32_t row) {
  auto *g = static_cast<const std::uint8_t *>(grid);
  const std::uint32_t target = static_cast<std::uint32_t>(static_cast<std::int64_t>(cutoff * 1000.0 + 0.5));
  const std::uint32_t shift = at<std::uint32_t>(const_cast<std::uint8_t *>(g) + 8);
  const auto *cells = at<const std::uint32_t *>(const_cast<std::uint8_t *>(g) + 0x0c);
  const std::uint32_t base = static_cast<std::uint32_t>(row) << shift;
  const std::uint32_t first = cells[base];
  if ((first & 0x1fffffffu) == 0 || (first & 0x0fffffffu) > target)
    return -1;
  std::int32_t lo = 0;
  std::int32_t hi = at<std::int32_t>(const_cast<std::uint8_t *>(g) + 4);
  while (lo + 1 < hi) {
    const std::int32_t mid = (lo + hi) / 2;
    const std::uint32_t v = cells[base + mid];
    if ((v & 0x1fffffffu) != 0 && (v & 0x0fffffffu) <= target)
      lo = mid;
    else
      hi = mid;
  }
  while (lo > -1) {
    const std::uint32_t t = cells[base + lo] & 0x0fffffffu;
    if (t > 0 && t <= target)
      break;
    --lo;
  }
  return lo;
}

std::int32_t rec_grid_last_lap_00543880(const void *grid, std::int32_t row) {
  return rec_grid_lap_at_time_00543a20(grid, 268435.455, row);
}

bool rec_grid_row_active_00543910(const void *grid, double cutoff, std::int32_t row) {
  auto *g = static_cast<const std::uint8_t *>(grid);
  const std::uint32_t shift = at<std::uint32_t>(const_cast<std::uint8_t *>(g) + 8);
  const auto *cells = at<const std::uint32_t *>(const_cast<std::uint8_t *>(g) + 0x0c);
  if ((cells[static_cast<std::uint32_t>(row) << shift] & 0x1fffffffu) == 0)
    return false;
  std::int32_t col = 0;
  double t = rec_grid_cell_time_00543390(grid, row, col);
  while (t <= 0.0) {
    ++col;
    t = rec_grid_cell_time_00543390(grid, row, col);
  }
  return t <= cutoff;
}

std::int32_t rec_grid_max_active_row_00543990(const void *grid, double cutoff) {
  const std::int32_t rows = at<std::int32_t>(const_cast<void *>(grid));
  for (std::int32_t r = rows - 1; r >= 0; --r) {
    if (rec_grid_row_active_00543910(grid, cutoff, r))
      return r;
  }
  return -1;
}

std::int32_t rec_grid_count_active_005439d0(const void *grid, double cutoff) {
  const std::int32_t rows = at<std::int32_t>(const_cast<void *>(grid));
  std::int32_t n = 0;
  for (std::int32_t r = 0; r < rows; ++r) {
    if (rec_grid_row_active_00543910(grid, cutoff, r))
      ++n;
  }
  return n;
}

std::int32_t rec_grid_max_lap_00543ae0(const void *grid, double cutoff, std::int32_t *out_row) {
  *out_row = -1;
  std::int32_t best = -1;
  const std::int32_t max_r = rec_grid_max_active_row_00543990(grid, 268435.455);
  for (std::int32_t r = 0; r <= max_r; ++r) {
    const std::int32_t lap = rec_grid_lap_at_time_00543a20(grid, cutoff, r);
    if (lap > best) {
      best = lap;
      *out_row = r;
    }
  }
  return best;
}

double rec_grid_best_lap_for_row_00543b40(const void *grid, double cutoff, std::int32_t row,
                                          std::int32_t *out_lap, bool exclude_flagged) {
  *out_lap = -1;
  const std::int32_t last = rec_grid_lap_at_time_00543a20(grid, cutoff, row);
  if (last < 1)
    return -1.0;
  auto *g = static_cast<const std::uint8_t *>(grid);
  const std::uint32_t shift = at<std::uint32_t>(const_cast<std::uint8_t *>(g) + 8);
  const auto *cells = at<const std::uint32_t *>(const_cast<std::uint8_t *>(g) + 0x0c);
  const std::uint32_t base = static_cast<std::uint32_t>(row) << shift;
  std::uint32_t best_dt = 0x0fffffffu;
  std::uint32_t prev = cells[base] & 0x0fffffffu;
  for (std::int32_t lap = 1; lap <= last; ++lap) {
    const std::uint32_t cur = cells[base + lap] & 0x0fffffffu;
    if (cur > 0 && prev > 0) {
      const std::uint32_t dt = cur - prev;
      if (dt < best_dt && !rec_grid_flag28_005433d0(grid, row, lap) &&
          (!exclude_flagged || !rec_grid_flag31_00543430(grid, row, lap))) {
        best_dt = dt;
        *out_lap = lap;
      }
    }
    prev = cur;
  }
  if (*out_lap == -1)
    return -1.0;
  return static_cast<double>(best_dt) * 0.001;
}

double rec_grid_best_lap_00543c60(const void *grid, double cutoff,
                                  std::int32_t *out_row, std::int32_t *out_lap) {
  *out_row = -1;
  *out_lap = -1;
  const std::int32_t max_r = rec_grid_max_active_row_00543990(grid, cutoff);
  if (max_r < 0)
    return -1.0;
  double best = 268435.455;
  for (std::int32_t r = 0; r <= max_r; ++r) {
    std::int32_t lap = -1;
    const double t = rec_grid_best_lap_for_row_00543b40(grid, cutoff, r, &lap, true);
    if (t > 0.0 && t < best) {
      best = t;
      *out_row = r;
      *out_lap = lap;
    }
  }
  return (*out_row == -1) ? -1.0 : best;
}

void rec_grid_col_leader_005437d0(const void *grid, std::int32_t *out_row, std::int32_t col) {
  *out_row = -1;
  const std::int32_t max_r = rec_grid_max_active_row_00543990(grid, 268435.455);
  auto *g = static_cast<const std::uint8_t *>(grid);
  const std::uint32_t shift = at<std::uint32_t>(const_cast<std::uint8_t *>(g) + 8);
  const auto *cells = at<const std::uint32_t *>(const_cast<std::uint8_t *>(g) + 0x0c);
  std::uint32_t best = 0x0fffffffu;
  for (std::int32_t r = 0; r <= max_r; ++r) {
    const std::uint32_t t = cells[(static_cast<std::uint32_t>(r) << shift) + col] & 0x0fffffffu;
    if (t > 0 && t < best && !rec_grid_flag28_005433d0(grid, r, col) &&
        !rec_grid_flag31_00543430(grid, r, col)) {
      best = t;
      *out_row = r;
    }
  }
}

void rec_grid_reset_cache_00543d50(void *grid) {
  auto *g = static_cast<std::uint8_t *>(grid);
  const std::int32_t rows = at<std::int32_t>(g + 0);
  const std::int32_t cols = at<std::int32_t>(g + 4);
  at<std::int32_t>(g + 0x18) = 0;
  at<std::int32_t>(g + 0x1c) = -1;
  at<std::int32_t>(g + 0x20) = -1;
  at<std::int32_t>(g + 0x24) = -1;
  at<std::int32_t>(g + 0x28) = -1;
  at<std::int32_t>(g + 0x2c) = -1;
  at<double>(g + 0x30) = -1.0;
  auto *row_cache = at<std::uint8_t *>(g + 0x10);
  for (std::int32_t r = 0; r < rows; ++r) {
    at<std::int32_t>(row_cache + r * 0x10 + 0) = -1;
    at<std::int32_t>(row_cache + r * 0x10 + 4) = -1;
    at<double>(row_cache + r * 0x10 + 8) = -1.0;
  }
  auto *col_leaders = at<std::int32_t *>(g + 0x14);
  for (std::int32_t c = 0; c < cols; ++c)
    col_leaders[c] = -1;
  at<std::int32_t>(g + 0x38) = -1;
  at<std::int32_t>(g + 0x3c) = -1;
  at<std::int32_t>(g + 0x40) = -1;
}

void rec_grid_recompute_cache_00543dd0(void *grid) {
  auto *g = static_cast<std::uint8_t *>(grid);
  at<std::int32_t>(g + 0x18) = rec_grid_count_active_005439d0(grid, 268435.455);
  at<std::int32_t>(g + 0x1c) = rec_grid_max_active_row_00543990(grid, 268435.455);
  std::int32_t max_lap_row = -1;
  const std::int32_t max_lap = rec_grid_max_lap_00543ae0(grid, 268435.455, &max_lap_row);
  at<std::int32_t>(g + 0x20) = max_lap;
  at<std::int32_t>(g + 0x24) = max_lap_row;
  std::int32_t best_row = -1;
  std::int32_t best_lap = -1;
  at<double>(g + 0x30) = rec_grid_best_lap_00543c60(grid, 268435.455, &best_row, &best_lap);
  at<std::int32_t>(g + 0x2c) = best_row;
  at<std::int32_t>(g + 0x28) = best_lap;

  const std::int32_t rows = at<std::int32_t>(g + 0);
  auto *row_cache = at<std::uint8_t *>(g + 0x10);
  for (std::int32_t r = 0; r < rows; ++r) {
    at<std::int32_t>(row_cache + r * 0x10 + 0) = rec_grid_last_lap_00543880(grid, r);
    std::int32_t rl = -1;
    const double rt = rec_grid_best_lap_for_row_00543b40(grid, 268435.455, r, &rl, true);
    at<std::int32_t>(row_cache + r * 0x10 + 4) = rl;
    at<double>(row_cache + r * 0x10 + 8) = rt;
  }

  auto *col_leaders = at<std::int32_t *>(g + 0x14);
  std::int32_t c = max_lap;
  while (c > -1 && col_leaders[c] == -1)
    --c;
  for (std::int32_t i = c + 1; i <= max_lap; ++i) {
    std::int32_t leader = -1;
    rec_grid_col_leader_005437d0(grid, &leader, i);
    col_leaders[i] = leader;
    if (leader != -1 && leader != at<std::int32_t>(g + 0x3c) && i > 0) {
      at<std::int32_t>(g + 0x40) = i;
      at<std::int32_t>(g + 0x3c) = leader;
      at<std::int32_t>(g + 0x38) = at<std::int32_t>(g + 0x38) + 1;
    }
  }
}

void rec_grid_clear_00542f20(void *grid) {
  auto *g = static_cast<std::uint8_t *>(grid);
  const std::int32_t rows = at<std::int32_t>(g + 0);
  const std::int32_t cols = at<std::int32_t>(g + 4);
  std::memset(at<void *>(g + 0x0c), 0, static_cast<std::size_t>(rows * cols) * 4u);
  rec_grid_reset_cache_00543d50(grid);
  rec_grid_recompute_cache_00543dd0(grid);
}

// server.exe 005442A0 -> 00544200: PIFF LPRO chunk reader callback.
int __cdecl rec_grid_read_lpro_005442a0(void *grid, unsigned long, unsigned long, long,
                                        PapyFile *file) {
  unsigned long tag = 0;
  unsigned long ver = 0;
  long size = 0;
  if (!::piffReadChunkHeader(&tag, &ver, &size, file))
    return 0;
  long row = 0;
  if (!::_fileReadInt32(file, &row))
    return 0;
  auto *g = static_cast<std::uint8_t *>(grid);
  const std::int32_t rows = at<std::int32_t>(g + 0);
  const std::int32_t cols = at<std::int32_t>(g + 4);
  const long data_bytes = size - 4;
  if (row >= rows)
    return 0;
  const long max_bytes = cols * 4;
  const long read_bytes = (data_bytes < max_bytes) ? data_bytes : max_bytes;
  auto *cells = at<std::uint32_t *>(g + 0x0c);
  if (!::_fileReadExact(file, cells + row * cols, static_cast<unsigned long>(read_bytes)))
    return 0;
  if (data_bytes > max_bytes && !::fileSeekFromCurrent(file, data_bytes - max_bytes))
    return 0;
  return 1;
}

// server.exe 00543F70: write StartupLapRecords as PIFF LPTB/LPRO chunks.
void rec_grid_write_00543f70(void *grid, std::uint32_t *out_ok, PapyFile **file_ptr) {
  PapyFile *file = *file_ptr;
  std::uint32_t lptb_chunk[4] = {};
  if (!::piffStartChunk(file, reinterpret_cast<piffChunk *>(lptb_chunk), 0x4c505442u, 0)) {
    *out_ok = 0;
    return;
  }
  const std::int32_t max_row = rec_grid_max_active_row_00543990(grid, 268435.455);
  std::int32_t r = 0;
  for (; r <= max_row; ++r) {
    const std::int32_t last = rec_grid_last_lap_00543880(grid, r);
    if (last <= -1)
      continue;
    std::uint32_t lpro_chunk[4] = {};
    if (!::piffStartChunk(file, reinterpret_cast<piffChunk *>(lpro_chunk), 0x4c50524fu, 0))
      break;
    if (!::fileWriteInt32(file, r))
      break;
    auto *g = static_cast<std::uint8_t *>(grid);
    const std::int32_t cols = at<std::int32_t>(g + 4);
    auto *cells = at<std::uint32_t *>(g + 0x0c);
    if (!::fileWrite(file, cells + r * cols, static_cast<unsigned long>((last + 1) * 4)))
      break;
    if (!::piffEndChunk(file, reinterpret_cast<piffChunk *>(lpro_chunk)))
      break;
  }
  if (!::piffEndChunk(file, reinterpret_cast<piffChunk *>(lptb_chunk)) || r != max_row + 1) {
    *out_ok = 0;
    return;
  }
  *out_ok = 1;
}

// server.exe 005440F0: read StartupLapRecords from PIFF LPTB container.
void rec_grid_read_005440f0(void *grid, std::uint32_t *out_ok, PapyFile **file_ptr) {
  rec_grid_reset_cache_00543d50(grid);
  PapyFile *file = *file_ptr;
  unsigned long tag = 0;
  unsigned long ver = 0;
  long size = 0;
  if (!::piffPeekChunkHeader(&tag, &ver, &size, file) || tag != 0x4c505442u) {
    *out_ok = 0;
    return;
  }
  rec_grid_clear_00542f20(grid);
  piffParseList list[1] = {{0x4c50524fu, &rec_grid_read_lpro_005442a0}};
  if (!::piffParseContainer(grid, list, 1, file)) {
    *out_ok = 0;
    return;
  }
  rec_grid_recompute_cache_00543dd0(grid);
  *out_ok = 1;
}

// --- Replay file I/O & driver row helpers (server.exe 00500750..00574AC0) ---

bool rec_is_replay_mode_00574270() {
  return game_background_phase_0055a0b0() == 1 || recording_playing_00501f70();
}

std::uint8_t *rec_driver_row_00573e80(std::int32_t idx) {
  std::uint8_t *row = cell(0x00c717a0u + static_cast<std::uint32_t>(idx) * 0xceu);
  if (row[0] != 0 || row[1] != 0)
    return row + 7;
  return nullptr;
}

void rec_load_driver_objects_00574400(std::int32_t idx) {
  std::uint8_t *row = cell(0x00c717a0u + static_cast<std::uint32_t>(idx) * 0xceu);
  std::uint8_t *model = rec_is_replay_mode_00574270()
      ? reinterpret_cast<std::uint8_t *>(recording_model_at_005a9e70(static_cast<std::uint32_t>(idx)))
      : static_cast<std::uint8_t *>(model_render_record_00562a80(static_cast<std::uint32_t>(idx)));
  load_foreground_driver_objects_00428a20(row + 0xb6, row + 0xba, row + 0xbe,
                                          row + 0xc6, row + 7, model + 0x58e);
}

void rec_release_driver_objects_00574470(std::int32_t idx) {
  std::uint8_t *row = cell(0x00c717a0u + static_cast<std::uint32_t>(idx) * 0xceu);
  if (rec_has_active_overlay_0059ade0()) {
    const std::uint32_t count = image<std::uint32_t>(0x00c73e78);
    std::uint8_t *dst = cell(0x00c71260u + count * 0x1cu);
    image<std::uint32_t>(0x00c73e78) = count + 1;
    for (std::uint32_t k = 0; k < 6; ++k)
      at<std::uint32_t>(dst + k * 4u) = at<std::uint32_t>(row + 0xb6u + k * 4u);
    at<std::int32_t>(dst + 0x18) = idx;
  } else {
    for (std::uint32_t k = 0; k < 6; ++k) {
      void *obj = at<void *>(row + 0xb6u + k * 4u);
      if (obj) {
        using ReleaseFn = void(__thiscall *)(void *);
        void *const *vt = *reinterpret_cast<void *const *const *>(obj);
        reinterpret_cast<ReleaseFn>(vt[1])(obj);
      }
    }
    std::uint8_t *info = rec_driver_row_00573e80(idx);
    row[3] = (info && at<std::uint32_t>(info + 0x94) != 0) ? 1u : 0u;
    row[2] = 1;
    row[4] = 0;
    row[5] = 0;
  }
  for (std::uint32_t k = 0; k < 6; ++k)
    at<std::uint32_t>(row + 0xb6u + k * 4u) = 0;
}

// server.exe 00574770: reload all active driver render objects for replay view.
void rec_reload_driver_objects_00574770() {
  for (std::int32_t i = 0; i < 48; ++i) {
    std::uint8_t *row = cell(0x00c717a0u + static_cast<std::uint32_t>(i) * 0xceu);
    if (row[3] != 0 && row[0] != 0) {
      if (at<std::uint32_t>(row + 0xb6) != 0)
        rec_release_driver_objects_00574470(i);
      rec_load_driver_objects_00574400(i);
      row[2] = 0;
      row[3] = 0;
      row[4] = 0;
      row[5] = 0;
    }
  }
}

struct RecWriteDriversArgs {
  PapyFile *file;
  std::uint8_t sanitize;
};

// server.exe 00574900: write DRLS/DRNT driver list chunks.
void __cdecl rec_write_drivers_fg_00574900(void *out_ok, void *in_args) {
  auto *args = static_cast<RecWriteDriversArgs *>(in_args);
  std::uint32_t drls_chunk[4] = {};
  if (!::piffStartChunk(args->file, reinterpret_cast<piffChunk *>(drls_chunk), 0x44524c53u, 0)) {
    *static_cast<std::uint32_t *>(out_ok) = 0;
    return;
  }
  std::int32_t idx = 0;
  for (; idx < 48; ++idx) {
    std::uint8_t *row = cell(0x00c717a0u + static_cast<std::uint32_t>(idx) * 0xceu);
    if (row[0] == 0 && row[1] == 0)
      continue;
    std::uint8_t copy[0xaf];
    void *src = row + 7;
    if (args->sanitize != 0) {
      std::memcpy(copy, row + 7, 0xaf);
      at<std::uint32_t>(copy + 0x68) = 0;
      at<std::uint32_t>(copy + 0x6c) = 0;
      src = copy;
    }
    if (!::piffWriteChunk(args->file, 0x44524e54u, 0, 0xaf, src))
      break;
  }
  if (!::piffEndChunk(args->file, reinterpret_cast<piffChunk *>(drls_chunk)) || idx != 48) {
    *static_cast<std::uint32_t *>(out_ok) = 0;
    return;
  }
  *static_cast<std::uint32_t *>(out_ok) = 1;
}

std::uint32_t rec_write_drivers_005748a0(PapyFile *file, std::uint8_t sanitize) {
  RecWriteDriversArgs args{file, sanitize};
  std::uint32_t ok = 0;
  if (in_background_005f8380())
    request_foreground_action_005f74b0(&rec_write_drivers_fg_00574900, &ok, &args);
  else
    rec_write_drivers_fg_00574900(&ok, &args);
  return ok;
}

// server.exe 00574AC0: PIFF DRNT chunk reader callback.
int __cdecl rec_read_drnt_00574ac0(void *, unsigned long, unsigned long, long, PapyFile *file) {
  unsigned long tag = 0;
  unsigned long ver = 0;
  long size = 0;
  if (!::piffReadChunkHeader(&tag, &ver, &size, file))
    return 0;
  if (tag != 0x44524e54u || size != 0xaf)
    return 0;
  std::uint8_t entry[0xaf];
  if (!::_fileReadExact(file, entry, 0xaf))
    return 0;
  const std::int32_t idx = at<std::int32_t>(entry + 0xa8);
  if (idx < 0 || idx >= 48)
    return 0;
  refresh_background_driver_00573b30(entry);
  return 1;
}

// server.exe 00574A50: read DRLS/DRNT driver list chunks.
void __cdecl rec_read_drivers_fg_00574a50(void *out_ok, void *in_file) {
  PapyFile *file = *static_cast<PapyFile **>(in_file);
  unsigned long tag = 0;
  unsigned long ver = 0;
  long size = 0;
  if (!::piffPeekChunkHeader(&tag, &ver, &size, file) || tag != 0x44524c53u) {
    *static_cast<std::uint32_t *>(out_ok) = 0;
    return;
  }
  piffParseList list[1] = {{0x44524e54u, &rec_read_drnt_00574ac0}};
  *static_cast<std::uint32_t *>(out_ok) = ::piffParseContainer(nullptr, list, 1, file) ? 1u : 0u;
}

std::uint32_t rec_read_drivers_00574a00(PapyFile *file) {
  initialize_background_driver_rows_00573b10();
  std::uint32_t ok = 0;
  if (in_background_005f8380())
    request_foreground_action_005f74b0(&rec_read_drivers_fg_00574a50, &ok, &file);
  else
    rec_read_drivers_fg_00574a50(&ok, &file);
  return ok;
}

// server.exe 005A9E50: initialize replay model table slots.
void rec_init_replay_models_005a9e50() {
  for (std::uint32_t i = 0; i < 48u; ++i) {
    std::uint8_t *slot = cell(0x00e0b856u + i * 0x15b8u);
    *(slot - 0x14) = 0;
    at<std::uint32_t>(slot + 0) = 0;
    at<std::uint32_t>(slot + 4) = i;
  }
}

// server.exe 00503870: check if `a` precedes `b` in the circular recording buffer.
bool rec_ring_before_00503870(std::uint32_t a, std::uint32_t b) {
  const std::uint32_t oldest = image<std::uint32_t>(0x00b6fe2c);
  if (b > a)
    return (a < oldest) ? (b < oldest) : (b > oldest);
  if (b < a)
    return (a < oldest) ? (b >= oldest) : (b < oldest);
  return false;
}

// server.exe 005039D0: byte distance from `begin` to `end` in the circular buffer.
std::uint32_t rec_ring_span_005039d0(std::uint32_t begin, std::uint32_t end) {
  if (begin <= end)
    return end - begin;
  return (image<std::uint32_t>(0x00b6fe28) - image<std::uint32_t>(0x00b6fe20)) - begin + end;
}

// server.exe 005038C0: compute [begin, end], frame count, and byte count for saving.
void rec_compute_save_range_005038c0(std::uint32_t *out_frames, std::uint32_t *out_bytes,
                                     std::uint32_t *out_begin, std::uint32_t *out_end,
                                     std::uint8_t selection_only) {
  if (selection_only && image<std::uint32_t>(0x00b8d625) != 0 &&
      image<std::uint32_t>(0x00b8d60e) != 0) {
    const std::uint32_t mark = image<std::uint32_t>(0x00b8d625);
    const std::uint32_t cur = image<std::uint32_t>(0x00b8d60e);
    std::uint32_t p = rec_ring_before_00503870(mark, cur) ? mark : cur;
    std::uint32_t first = 0;
    for (int i = 0; i < 10 && p != 0; ++i) {
      first = p;
      p = previous_controller_record_005019f0(p);
    }
    *out_begin = first;

    p = rec_ring_before_00503870(mark, cur) ? cur : mark;
    std::uint32_t last = 0;
    for (int i = 0; i < 10 && p != 0; ++i) {
      last = p;
      p = next_controller_record_005019b0(p);
    }
    *out_end = last;
    *out_frames = rec_count_records_005051c0(*out_begin, *out_end);
    *out_bytes = rec_ring_span_005039d0(*out_begin, *out_end) +
                 at<std::uint16_t>(reinterpret_cast<void *>(*out_end));
  } else {
    *out_begin = image<std::uint32_t>(0x00b6fe2c);
    *out_end = last_controller_record_00501a30();
    *out_frames = image<std::uint32_t>(0x00b8d5f6);
    *out_bytes = rec_ring_span_005039d0(*out_begin, *out_end) +
                 at<std::uint16_t>(reinterpret_cast<void *>(*out_end));
  }
}

bool __cdecl rec_is_session_event_00503b70(std::uint32_t, std::uint32_t ev, std::int32_t, void *) {
  return at<std::uint16_t>(reinterpret_cast<void *>(ev)) == 4;
}

// server.exe 00503A50: fill 0x83C-byte RPHD replay header struct.
void rec_fill_header_00503a50(std::uint8_t *hdr, std::uint8_t selection_only) {
  std::uint32_t frames = 0, bytes = 0, begin = 0, end = 0;
  rec_compute_save_range_005038c0(&frames, &bytes, &begin, &end, selection_only);
  const std::uint8_t *cfg = background_configuration_0055a190();
  at<std::uint32_t>(hdr + 0x00) = frames;
  at<std::uint32_t>(hdr + 0x04) = bytes;
  at<std::uint32_t>(hdr + 0x08) = at<std::uint16_t>(reinterpret_cast<void *>(end));
  const std::uint32_t sel = selected_model_index_0055a610();
  at<std::uint32_t>(hdr + 0x0c) = sel;
  std::uint8_t *drv = rec_driver_row_00573e80(static_cast<std::int32_t>(sel));
  if (drv)
    std::memcpy(hdr + 0x10, drv, 36);
  crt_wide_copy_006c55d2(reinterpret_cast<wchar_t *>(hdr + 0x3c),
                         reinterpret_cast<const wchar_t *>(cell(0x00b6fe30)));

  std::uint32_t found_rec = 0, found_ev = 0;
  std::int32_t found_idx = -1;
  if (rec_scan_records_00504870(&found_rec, &found_idx, &found_ev, begin, -1, 1,
                                &rec_is_session_event_00503b70, nullptr, -1)) {
    const std::int16_t w = at<std::int16_t>(reinterpret_cast<void *>(found_ev + 6u));
    at<std::int32_t>(hdr + 0x34) = static_cast<std::int32_t>(static_cast<std::int16_t>(w << 4)) >> 8;
    if (rec_scan_records_00504870(&found_rec, &found_idx, &found_ev, end, -1, -1,
                                  &rec_is_session_event_00503b70, nullptr, -1)) {
      const std::int16_t w2 = at<std::int16_t>(reinterpret_cast<void *>(found_ev + 6u));
      at<std::int32_t>(hdr + 0x38) =
          static_cast<std::int32_t>(static_cast<std::int16_t>(w2 << 4)) >> 8;
    }
  } else {
    at<std::int32_t>(hdr + 0x34) = 0;
    at<std::int32_t>(hdr + 0x38) = at<std::int32_t>(const_cast<std::uint8_t *>(cfg) + 0x67);
  }
}

// server.exe 00503B80: write RPHD chunk.
std::uint32_t rec_write_header_00503b80(PapyFile *file, std::uint8_t *hdr) {
  auto *desc = reinterpret_cast<const wchar_t *>(hdr + 0x3c);
  const std::size_t wlen = std::wcslen(desc);
  const long sz = static_cast<long>(0x3cu + wlen * 2u + (desc[0] ? 2u : 0u));
  return ::piffWriteChunk(file, 0x52504844u, 1, sz, hdr) ? 1u : 0u;
}

// server.exe 005AD160: read RPHD chunk.
std::uint32_t rec_read_header_005ad160(std::uint8_t *hdr, PapyFile *file) {
  unsigned long tag = 0, ver = 0;
  long size = 0;
  if (!::piffPeekChunkHeader(&tag, &ver, &size, file))
    return 0;
  if (tag != 0x52504844u || ver > 1)
    return 0;
  if (size == 0x3c) {
    if (!::piffReadChunk(hdr, 0x52504844u, ver, size, file))
      return 0;
    at<std::uint16_t>(hdr + 0x3c) = 0;
    return 1;
  }
  if (static_cast<std::uint32_t>(size) >= 0x83cu)
    return 0;
  return ::piffReadChunk(hdr, 0x52504844u, 1, size, file) ? 1u : 0u;
}

// server.exe 0056E1E0: write WKNF weekend configuration chunk.
std::uint32_t rec_write_weekend_0056e1e0(PapyFile *file, const void *cfg) {
  return ::piffWriteChunk(file, 0x574b4e46u, 0, 0xad, const_cast<void *>(cfg)) ? 1u : 0u;
}

// server.exe 00503BC0 / 00503C10: save/load session lap records [first_sess..last_sess].
std::uint32_t rec_save_lap_records_00503bc0(PapyFile *file, std::int32_t first_s,
                                            std::int32_t last_s) {
  std::uint32_t ok = 1;
  for (std::int32_t s = first_s; s <= last_s && ok; ++s) {
    void *recs = image<void *>(0x00bdfea8);
    using GetSessionFn = void *(__thiscall *)(void *, std::int32_t);
    void *const *vt = *reinterpret_cast<void *const *const *>(recs);
    void *grid = reinterpret_cast<GetSessionFn>(vt[0x2c / 4])(recs, s);
    if (grid)
      rec_grid_write_00543f70(grid, &ok, &file);
  }
  return ok;
}

std::uint32_t rec_load_lap_records_00503c10(PapyFile *file, std::int32_t first_s,
                                            std::int32_t last_s) {
  std::uint32_t ok = 1;
  for (std::int32_t s = first_s; s <= last_s && ok; ++s) {
    void *recs = image<void *>(0x00bdfea8);
    using GetSessionFn = void *(__thiscall *)(void *, std::int32_t);
    void *const *vt = *reinterpret_cast<void *const *const *>(recs);
    void *grid = reinterpret_cast<GetSessionFn>(vt[0x2c / 4])(recs, s);
    if (grid)
      rec_grid_read_005440f0(grid, &ok, &file);
  }
  return ok;
}

// server.exe 00503D10: chunked fileWrite in <= 512KB pieces.
std::uint32_t rec_write_large_00503d10(PapyFile *file, const void *buf, std::int32_t len) {
  const auto *p = static_cast<const std::uint8_t *>(buf);
  while (len > 0x80000) {
    if (!::fileWrite(file, p, 0x80000))
      return 0;
    len -= 0x80000;
    p += 0x80000;
  }
  return ::fileWrite(file, p, static_cast<unsigned long>(len)) ? 1u : 0u;
}

// server.exe 00503C60: write RPTP replay tape chunk.
std::uint32_t rec_write_tape_00503c60(PapyFile *file, std::uint8_t selection_only) {
  std::uint32_t frames = 0, bytes = 0, begin = 0, end = 0;
  rec_compute_save_range_005038c0(&frames, &bytes, &begin, &end, selection_only);
  std::uint32_t end_after = end + at<std::uint16_t>(reinterpret_cast<void *>(end));
  const std::uint32_t buf_end = image<std::uint32_t>(0x00b6fe28);
  if (end_after > buf_end)
    end_after += image<std::uint32_t>(0x00b6fe20) - buf_end;
  if (!::piffWriteChunkHeader(file, 0x52505450u, 0, static_cast<long>(bytes)))
    return 0;
  if (begin < end_after) {
    return rec_write_large_00503d10(file, reinterpret_cast<const void *>(begin),
                                    static_cast<std::int32_t>(bytes));
  }
  const std::uint32_t first_part = buf_end - begin;
  if (!rec_write_large_00503d10(file, reinterpret_cast<const void *>(begin),
                                static_cast<std::int32_t>(first_part)))
    return 0;
  const std::uint32_t buf_begin = image<std::uint32_t>(0x00b6fe20);
  return rec_write_large_00503d10(file, reinterpret_cast<const void *>(buf_begin),
                                  static_cast<std::int32_t>(end_after - buf_begin));
}

// server.exe 00503D70: read RPTP replay tape chunk.
std::uint32_t rec_read_tape_00503d70(PapyFile *file, std::uint32_t bytes,
                                     std::uint32_t frames, std::uint32_t last_rec_len) {
  const std::uint32_t buf_begin = image<std::uint32_t>(0x00b6fe20);
  if (!::piffReadChunk(reinterpret_cast<void *>(buf_begin), 0x52505450u, 0,
                       static_cast<long>(bytes), file))
    return 0;
  image<std::uint32_t>(0x00b6fe2c) = buf_begin;
  const std::uint32_t buf_end = buf_begin + bytes;
  image<std::uint32_t>(0x00b6fe28) = buf_end;
  at<std::uint16_t>(reinterpret_cast<void *>(buf_begin + 2u)) = 0;
  image<std::uint32_t>(0x00b8d5f6) = frames;
  image<std::uint32_t>(0x00b8d606) = buf_end;
  image<std::uint32_t>(0x00b8d602) = 0;
  image<std::uint32_t>(0x00b8d5fe) = buf_end - last_rec_len;
  return 1;
}

// server.exe 00503E80 / 00504230 / 00504260 / 005042A0 / 00503EC0 / 00503DF0: RPRS resource writing.
void rec_reset_saved_resources_00503e80() {
  const std::int32_t count = image<std::int32_t>(0x00b8416e);
  for (std::int32_t i = 0; i < count; ++i)
    *cell(0x00b72f80u + static_cast<std::uint32_t>(i) * 0x113u) = 0;
  image<std::uint32_t>(0x00b72a6a) = 0;
  std::memset(cell(0x00b72a6e), 0, 0x400);
}

void rec_record_saved_name_00504230(const char *name) {
  const std::uint32_t n = image<std::uint32_t>(0x00b72a6a);
  if (n < 0x100u) {
    at<const char *>(cell(0x00b72a6eu + n * 4u)) = name;
    image<std::uint32_t>(0x00b72a6a) = n + 1;
  }
}

bool rec_already_saved_name_00504260(const char *name) {
  const std::int32_t n = image<std::int32_t>(0x00b72a6a);
  for (std::int32_t i = 0; i < n; ++i) {
    const char *prev = at<const char *>(cell(0x00b72a6eu + static_cast<std::uint32_t>(i) * 4u));
    if (::_stricmp(name, prev) == 0)
      return true;
  }
  return false;
}

std::uint32_t rec_write_embedded_entry_005042a0(PapyFile *file, std::uint8_t *emb,
                                                unsigned long tag, unsigned long ver) {
  if (emb[0x112] != 0)
    return 1;
  emb[0x112] = 1;
  const std::uint32_t data_len = at<std::uint32_t>(emb + 0x100);
  const std::int16_t name_len = static_cast<std::int16_t>(
      std::strlen(reinterpret_cast<const char *>(emb)) + 1);
  std::uint32_t chunk[4] = {};
  if (!::piffStartChunk(file, reinterpret_cast<piffChunk *>(chunk), tag, ver))
    return 0;
  bool ok = ::fileWrite(file, &data_len, 4) && ::fileWrite(file, &name_len, 2) &&
            ::fileWrite(file, emb, static_cast<unsigned long>(name_len)) &&
            ::fileWrite(file, at<const void *>(emb + 0x106), data_len);
  if (!::piffEndChunk(file, reinterpret_cast<piffChunk *>(chunk)))
    return 0;
  return ok ? 1u : 0u;
}

std::uint32_t rec_write_resource_node_00503ec0(PapyFile *file, std::uint32_t node_addr) {
  auto *node = reinterpret_cast<std::uint8_t *>(node_addr);
  auto *ev = at<std::uint8_t *>(node + 4);
  const std::uint16_t type = at<std::uint16_t>(ev);
  unsigned long chunk_tag = 0;
  const char *name = nullptr;
  if (type == 0x14) {
    if (ev[4] & 1u)
      return 1;
    chunk_tag = 0x52505344u;
    name = reinterpret_cast<const char *>(ev + 5);
  } else if (type == 0x13) {
    if (ev[0x10] & 1u)
      return 1;
    chunk_tag = 0x52505354u;
    name = reinterpret_cast<const char *>(ev + 0x11);
  } else {
    return 0;
  }

  if (at<std::uint32_t>(node + 0x0c) != 0) {
    std::uint8_t *emb = rec_find_embedded_resource_00508210(name);
    if (!emb)
      return 0;
    return rec_write_embedded_entry_005042a0(file, emb, chunk_tag, 0);
  }
  if (rec_already_saved_name_00504260(name))
    return 1;
  if (!::fileChDir(rec_effect_base_dir_00505e20(0)))
    return 0;
  PapyFile *src = nullptr;
  if (!::fileOpenRead(&src, name))
    return 0;
  const unsigned long fsz = ::fileSize(src);
  std::uint32_t ok = 0;
  if (fsz > 0) {
    void *buf = nullptr;
    if (::_memAlloc(&buf, fsz) && buf) {
      if (::_fileReadExact(src, buf, fsz)) {
        const std::int16_t name_len = static_cast<std::int16_t>(std::strlen(name) + 1);
        std::uint32_t chunk[4] = {};
        if (::piffStartChunk(file, reinterpret_cast<piffChunk *>(chunk), chunk_tag, 0) &&
            ::fileWrite(file, &fsz, 4) && ::fileWrite(file, &name_len, 2) &&
            ::fileWrite(file, name, static_cast<unsigned long>(name_len)) &&
            ::fileWrite(file, buf, fsz) &&
            ::piffEndChunk(file, reinterpret_cast<piffChunk *>(chunk))) {
          rec_record_saved_name_00504230(name);
          ok = 1;
        }
      }
      ::_memFree(buf);
    }
  }
  ::fileClose(src);
  return ok;
}

std::uint32_t rec_write_resources_00503df0(PapyFile *file) {
  std::uint32_t chunk[4] = {};
  if (!::piffStartChunk(file, reinterpret_cast<piffChunk *>(chunk), 0x52505253u, 0))
    return 0;
  std::uint32_t ok = 1;
  if (image<std::uint32_t>(0x00b70634) == 2) {
    rec_reset_saved_resources_00503e80();
    std::uint32_t cursor = 0;
    while (rec_next_resource_node_005081c0(&cursor)) {
      ok = rec_write_resource_node_00503ec0(file, cursor);
      if (ok != 1)
        break;
    }
  }
  if (!::piffEndChunk(file, reinterpret_cast<piffChunk *>(chunk)))
    return 0;
  return ok;
}

// server.exe 00504380 / 00504610 / 005047F0: RPRS/RPST/RPSD resource reading.
int __cdecl rec_read_rpst_00504380(void *, unsigned long, unsigned long, long, PapyFile *file) {
  const std::uint32_t count = image<std::uint32_t>(0x00b8416e);
  if (count >= 0x100u)
    return 0;
  std::uint8_t *entry = cell(0x00b72e6eu + count * 0x113u);
  unsigned long tag = 0, ver = 0;
  long chunk_len = 0;
  if (!::piffReadChunkHeader(&tag, &ver, &chunk_len, file))
    return 0;
  const unsigned long start_pos = ::fileGetCurrentPosition(file);
  unsigned long data_len = 0;
  std::int16_t name_len = 0;
  bool ok = (tag == 0x52505354u) && ::_fileReadExact(file, &data_len, 4) &&
            ::_fileReadExact(file, &name_len, 2) &&
            ::_fileReadExact(file, entry, static_cast<unsigned long>(name_len)) && data_len > 0;
  void *buf = nullptr;
  if (ok && ::_memAlloc(&buf, data_len) && buf) {
    at<void *>(entry + 0x106) = buf;
    if (::_fileReadExact(file, buf, data_len) &&
        ::fileSeekFromCurrent(file, -static_cast<long>(data_len))) {
      StartupImage *volatile img = nullptr;
      std::uint32_t loaded = 0;
      const char *name = reinterpret_cast<const char *>(entry);
      if (rec_has_ext_00504590(name, ".bmp")) {
        loaded = load_bmp_stream_005d5180(file, &img);
      } else if (rec_has_ext_00504590(name, ".tga")) {
        loaded = load_tga_stream_005d52e0(file, &img);
      }
      void *stamp_handle = nullptr;
      if (loaded && img &&
          rec_create_renderer_stamp_005d3440(img, &stamp_handle)) {
        at<void *>(entry + 0x10a) = stamp_handle;
        entry[0x112] = 0;
        at<std::uint32_t>(entry + 0x10e) = 0;
        at<std::uint32_t>(entry + 0x100) = data_len;
        at<std::uint16_t>(entry + 0x104) = 0x13u;
        ++image<std::uint32_t>(0x00b8416e);
      } else {
        ok = false;
      }
    } else {
      ok = false;
    }
  } else {
    ok = false;
  }
  if (!ok) {
    if (at<void *>(entry + 0x106))
      ::_memFree(at<void *>(entry + 0x106));
    std::memset(entry, 0, 0x100);
    at<void *>(entry + 0x106) = nullptr;
    entry[0x112] = 0;
    at<std::uint32_t>(entry + 0x10e) = 0;
    at<std::uint32_t>(entry + 0x100) = 0;
    at<std::uint16_t>(entry + 0x104) = 0;
    return 0;
  }
  const unsigned long cur_pos = ::fileGetCurrentPosition(file);
  const long skip = static_cast<long>(start_pos + static_cast<unsigned long>(chunk_len) - cur_pos);
  if (skip != 0)
    ::fileSeekFromCurrent(file, skip);
  return 1;
}

int __cdecl rec_read_rpsd_00504610(void *, unsigned long, unsigned long, long, PapyFile *file) {
  const std::uint32_t count = image<std::uint32_t>(0x00b8416e);
  if (count >= 0x100u)
    return 0;
  std::uint8_t *entry = cell(0x00b72e6eu + count * 0x113u);
  unsigned long tag = 0, ver = 0;
  long chunk_len = 0;
  if (!::piffReadChunkHeader(&tag, &ver, &chunk_len, file))
    return 0;
  const unsigned long start_pos = ::fileGetCurrentPosition(file);
  unsigned long data_len = 0;
  std::int16_t name_len = 0;
  void *buf = nullptr;
  if (tag == 0x52505344u && ::_fileReadExact(file, &data_len, 4) &&
      ::_fileReadExact(file, &name_len, 2) &&
      ::_fileReadExact(file, entry, static_cast<unsigned long>(name_len)) && data_len > 0 &&
      ::_memAlloc(&buf, data_len) && buf) {
    at<void *>(entry + 0x106) = buf;
    if (::_fileReadExact(file, buf, data_len) &&
        ::fileSeekFromCurrent(file, -static_cast<long>(data_len))) {
      void *snd = create_sound_sample_from_file_004ece80(file, 1.0f, 0, static_cast<int>(data_len));
      at<void *>(entry + 0x10a) = snd;
      if (snd) {
        at<std::uint32_t>(static_cast<std::uint8_t *>(snd) + 4) = 0;
        entry[0x112] = 0;
        at<std::uint32_t>(entry + 0x10e) = 0;
        at<std::uint32_t>(entry + 0x100) = data_len;
        at<std::uint16_t>(entry + 0x104) = 0x14;
        image<std::uint32_t>(0x00b8416e) = count + 1;
        const unsigned long cur_pos = ::fileGetCurrentPosition(file);
        const long skip =
            static_cast<long>(start_pos + static_cast<unsigned long>(chunk_len) - cur_pos);
        if (skip != 0)
          ::fileSeekFromCurrent(file, skip);
        return 1;
      }
    }
  }
  if (at<void *>(entry + 0x106))
    ::_memFree(at<void *>(entry + 0x106));
  std::memset(entry, 0, 0x100);
  at<void *>(entry + 0x106) = nullptr;
  entry[0x112] = 0;
  at<std::uint32_t>(entry + 0x10e) = 0;
  at<std::uint32_t>(entry + 0x100) = 0;
  at<std::uint16_t>(entry + 0x104) = 0;
  return 0;
}

std::uint32_t rec_read_resources_005047f0(PapyFile *file) {
  const unsigned long fsz = ::fileSize(file);
  if (::fileGetCurrentPosition(file) >= fsz)
    return 1;
  unsigned long tag = 0, ver = 0;
  long size = 0;
  if (!::piffPeekChunkHeader(&tag, &ver, &size, file) || tag != 0x52505253u || ver != 0)
    return 0;
  piffParseList list[2] = {
      {0x52505354u, &rec_read_rpst_00504380},
      {0x52505344u, &rec_read_rpsd_00504610},
  };
  return ::piffParseContainer(nullptr, list, 2, file) ? 1u : 0u;
}

// server.exe 00505AB0: post-load tape pass (attach resources, build bookmark table).
std::uint32_t rec_post_load_tape_00505ab0() {
  const std::uint32_t oldest = image<std::uint32_t>(0x00b6fe2c);
  const std::uint32_t mode = image<std::uint32_t>(0x00b70634);
  const bool has_fx = (at<std::uint8_t>(reinterpret_cast<void *>(oldest + 6u)) & 4u) != 0;
  const bool build_bookmarks = has_fx && (mode == 1);
  const bool mark_fx = (mode == 2);
  if (!has_fx && !build_bookmarks && !mark_fx)
    return 1;
  if (build_bookmarks)
    image<std::uint8_t>(0x00b8d623) = 1;

  std::uint32_t ok = 1;
  std::uint32_t frame_idx = 0;
  for (std::uint32_t rec = oldest; rec != 0 && ok == 1;
       rec = next_controller_record_005019b0(rec), ++frame_idx) {
    if (mark_fx)
      at<std::uint8_t>(reinterpret_cast<void *>(rec + 6u)) =
          static_cast<std::uint8_t>(at<std::uint8_t>(reinterpret_cast<void *>(rec + 6u)) | 4u);
    if (build_bookmarks) {
      float dt = image<float>(0x00b70630);
      if (image<std::uint8_t>(0x00b8d9a6) != 0)
        dt *= static_cast<float>(image<std::int32_t>(0x00b8d9a2) + 1);
      rec_advance_effects_005077a0(dt, 1);
    }
    if (!has_fx && !build_bookmarks)
      continue;

    bool has_bookmark = false;
    std::int32_t rem =
        static_cast<std::int32_t>(at<std::uint16_t>(reinterpret_cast<void *>(rec))) - 8;
    std::uint32_t ev = rec + 8u;
    while (rem > 0 && ok == 1) {
      auto *eb = reinterpret_cast<std::uint8_t *>(ev);
      const std::uint16_t type = at<std::uint16_t>(eb);
      if (has_fx) {
        if (type == 0x14) {
          if (!rec_add_resource_00507bf0(rec, ev, (~eb[4]) & 1u))
            return 0;
        } else if (type == 0x13) {
          if (!rec_add_resource_00507bf0(rec, ev, (~eb[0x10]) & 1u))
            ok = 0;
        }
      }
      if (build_bookmarks) {
        switch (type) {
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x1c:
          rec_schedule_effect_00507410(rec, ev, 0u);
          break;
        case 0x17:
          image<std::uint32_t>(0x00b8d99a) = eb[4];
          break;
        case 0x18:
          image<std::int32_t>(0x00b8d99e) = static_cast<std::int8_t>(eb[4]);
          break;
        case 0x19:
          if (eb[8] == 0) {
            rec_advance_effects_005077a0(at<float>(eb + 4), 1);
            image<std::uint32_t>(0x00b8d9a2) = 1;
            image<std::uint8_t>(0x00b8d9a6) = 0;
          } else {
            image<std::uint32_t>(0x00b8d9a2) = static_cast<std::uint32_t>(eb[8] >> 1);
            image<std::uint8_t>(0x00b8d9a6) = eb[8] & 1u;
          }
          break;
        case 0x1a:
          has_bookmark = true;
          break;
        case 0x1b:
          *cell(0x00b8d9a7u + eb[4]) = eb[5] ? 1u : 0u;
          break;
        default:
          break;
        }
      }
      if (!ok)
        break;
      const std::uint16_t len = at<std::uint16_t>(eb + 2);
      const std::int32_t step =
          static_cast<std::int32_t>(len) + controller_event_alignment_005ad140(ev + len);
      rem -= step;
      ev += static_cast<std::uint32_t>(step);
    }

    if (has_bookmark && ok == 1) {
      const std::uint32_t bcount = image<std::uint32_t>(0x00b84372);
      if (bcount >= 0x80u) {
        ok = 0;
      } else {
        std::uint8_t *bm = cell(0x00b84376u + bcount * 0x125u);
        image<std::uint32_t>(0x00b84372) = bcount + 1;
        at<std::uint32_t>(bm + 0) = frame_idx;
        at<std::uint32_t>(bm + 4) = rec;
        std::memcpy(bm + 0x10c, cell(0x00b8d991), 25);
        at<std::uint32_t>(bm + 8) = 0;
        std::memset(bm + 0x0c, 0, 0x100);
        std::uint32_t ec = 0;
        while (at<std::uint32_t>(bm + 8) < 0x20u && next_replay_effect_00507b60(&ec)) {
          const std::uint32_t n = at<std::uint32_t>(bm + 8);
          at<std::uint32_t>(bm + 0x0cu + n * 8u) =
              at<std::uint32_t>(reinterpret_cast<void *>(ec + 4u));
          at<std::uint32_t>(bm + 0x10u + n * 8u) =
              at<std::uint32_t>(reinterpret_cast<void *>(ec + 8u));
          at<std::uint32_t>(bm + 8) = n + 1;
        }
        if (ec != 0)
          ok = 0;
      }
    }
  }
  if (build_bookmarks)
    image<std::uint8_t>(0x00b8d623) = 0;
  return ok;
}

// server.exe 005AA380 / 005AA3D0: start / stop replay track runtime.
std::uint32_t rec_start_track_runtime_005aa380(const std::uint8_t *cfg) {
  if (!load_current_track_005726a0(cfg))
    return 0;
  image<std::uint8_t>(0x00e6eb1c) = 1;
  const std::uint32_t flag = (at<std::uint32_t>(const_cast<std::uint8_t *>(cfg) + 0x58) != 0) ? 2u : 0u;
  std::uint32_t dummy = 0;
  request_foreground_action_005f74b0(&phase_four_provider_00572520, &dummy,
                                     reinterpret_cast<void *>(flag));
  return 1;
}

void rec_stop_track_runtime_005aa3d0() {
  while (rec_has_active_overlay_0059ade0()) {
    clear_context_received_005c2ac0(image<std::uint8_t *>(0x00c07204));
    background_sleep_005f7aa0();
  }
  if (image<std::uint8_t>(0x00e6eb1c) != 0) {
    release_session_runtime_005737e0();
    image<std::uint8_t>(0x00e6eb1c) = 0;
  }
}

// server.exe 00500910: report replay save result message ID.
void rec_report_save_status_00500910(std::uint32_t ok, std::uint8_t selection_only) {
  std::uint32_t msg_id = 0x7dbu;
  if (ok) {
    if (selection_only && image<std::uint32_t>(0x00b8d625) != 0 &&
        image<std::uint32_t>(0x00b8d60e) != 0) {
      msg_id = rec_selection_is_clip_00501940() ? 0x7d8u : 0x7d9u;
    } else {
      msg_id = 0x7dau;
    }
  }
  rec_message_queue_0055c310()->write(2, msg_id);
}

struct RecSaveArgs {
  const char *filename;
  std::uint8_t selection_only;
};

// server.exe 00500750: foreground action to save replay file.
void __cdecl rec_save_fg_00500750(void *out_ok, void *in_args) {
  auto *ok = static_cast<std::uint32_t *>(out_ok);
  auto *args = static_cast<RecSaveArgs *>(in_args);
  *ok = 0;
  const std::uint8_t *cfg = background_configuration_0055a190();
  std::uint32_t frames = 0, bytes = 0, begin = 0, end = 0;
  rec_compute_save_range_005038c0(&frames, &bytes, &begin, &end, args->selection_only);
  if (static_cast<std::int32_t>(frames) > 0 &&
      ::fileChDir(::fileGetHomeDir()) && ::fileChDir("replay")) {
    PapyFile *file = nullptr;
    if (::fileCreate(&file, args->filename)) {
      std::uint32_t rply_chunk[4] = {};
      if (::piffStartChunk(file, reinterpret_cast<piffChunk *>(rply_chunk), 0x52504c59u, 5)) {
        std::uint8_t hdr[0x83c] = {};
        rec_fill_header_00503a50(hdr, args->selection_only);
        if (rec_write_header_00503b80(file, hdr) &&
            rec_write_weekend_0056e1e0(file, cfg) &&
            rec_write_drivers_005748a0(file, 1) &&
            rec_save_lap_records_00503bc0(file, at<std::int32_t>(hdr + 0x34),
                                          at<std::int32_t>(hdr + 0x38)) &&
            rec_write_tape_00503c60(file, args->selection_only) &&
            rec_write_resources_00503df0(file)) {
          *ok = 1;
        }
        if (!::piffEndChunk(file, reinterpret_cast<piffChunk *>(rply_chunk)))
          *ok = 0;
      }
      if (!::fileClose(file))
        *ok = 0;
    }
    if (*ok == 0)
      ::fileDelete(args->filename);
  }
  rec_report_save_status_00500910(*ok, args->selection_only);
  image<std::uint32_t>(0x00b8d625) = 0;
  image<std::uint8_t>(0x00b8d624) = 0;
}

struct RecLoadArgs {
  const char *filename;
  const char *dir;
  const char *track_or_file;
  std::uint32_t mode;
};

// server.exe 00500AE0: foreground action phase 1 (validate replay + load track config).
void __cdecl rec_load_phase1_fg_00500ae0(void *out_ok, void *in_args) {
  auto *ok = static_cast<std::uint32_t *>(out_ok);
  auto *args = static_cast<RecLoadArgs *>(in_args);
  *ok = 0;
  bool chdir_ok = false;
  if (args->dir)
    chdir_ok = ::fileChDir(args->dir) != 0;
  else
    chdir_ok = (::fileChDir(::fileGetHomeDir()) != 0) && (::fileChDir("replay") != 0);

  PapyFile *file = nullptr;
  if (chdir_ok && ::fileExists(args->track_or_file) &&
      ::fileOpenRead(&file, args->track_or_file)) {
    unsigned long tag = 0, ver = 0;
    long size = 0;
    std::uint8_t hdr[0x83c] = {};
    std::uint8_t wknd[0xad] = {};
    if (::piffReadChunkHeader(&tag, &ver, &size, file) && tag == 0x52504c59u && ver == 5 &&
        rec_read_header_005ad160(hdr, file)) {
      set_game_background_index_0055a640(at<std::int32_t>(hdr + 0x0c));
      if (read_weekend_configuration_0056e210(wknd, file) &&
          ::fileChDir(::fileGetHomeDir()) && ::fileChDir("tracks") &&
          ::fileChDir(reinterpret_cast<const char *>(wknd)) &&
          load_track_configuration_00538070((~(at<std::uint32_t>(wknd + 0x4c)) >> 24) & 1u, 0)) {
        rec_copy_weekend_config_0055a170(wknd);
        if (::fileClose(file)) {
          *ok = 1;
          return;
        }
      }
    }
    ::fileClose(file);
  }
  rec_message_queue_0055c310()->write(4, 0x7dcu);
}

// server.exe 00500CB0: foreground action phase 2 (read drivers, lap records, tape, resources).
void __cdecl rec_load_phase2_fg_00500cb0(void *out_ok, void *in_args) {
  auto *ok = static_cast<std::uint32_t *>(out_ok);
  auto *args = static_cast<RecLoadArgs *>(in_args);
  *ok = 0;
  bool chdir_ok = false;
  if (args->dir)
    chdir_ok = ::fileChDir(args->dir) != 0;
  else
    chdir_ok = (::fileChDir(::fileGetHomeDir()) != 0) && (::fileChDir("replay") != 0);

  PapyFile *file = nullptr;
  if (chdir_ok && ::fileExists(args->track_or_file) &&
      ::fileOpenRead(&file, args->track_or_file)) {
    unsigned long tag = 0, ver = 0;
    long size = 0;
    std::uint8_t hdr[0x83c] = {};
    std::uint8_t wknd[0xad] = {};
    if (::piffReadChunkHeader(&tag, &ver, &size, file) && tag == 0x52504c59u && ver == 5 &&
        rec_read_header_005ad160(hdr, file)) {
      set_game_background_index_0055a640(at<std::int32_t>(hdr + 0x0c));
      if (read_weekend_configuration_0056e210(wknd, file) &&
          ::_stricmp(series_directory_0056bbd0(-1), reinterpret_cast<const char *>(wknd + 0x20)) == 0) {
        rec_copy_weekend_config_0055a170(wknd);
        rec_init_replay_models_005a9e50();
        reset_replay_ambient_gain_00593000();
        if (rec_read_drivers_00574a00(file)) {
          rec_reload_driver_objects_00574770();
          if (rec_load_lap_records_00503c10(file, at<std::int32_t>(hdr + 0x34),
                                            at<std::int32_t>(hdr + 0x38))) {
            const std::uint32_t extra = (args->mode == 2) ? 0x400000u : 0u;
            if (initialize_recording_004fffe0(at<std::uint32_t>(hdr + 4) + extra + 4u, 0)) {
              crt_wide_copy_006c55d2(reinterpret_cast<wchar_t *>(cell(0x00b6fe30)),
                                     reinterpret_cast<const wchar_t *>(hdr + 0x3c));
              if (rec_read_tape_00503d70(file, at<std::uint32_t>(hdr + 4),
                                         at<std::uint32_t>(hdr + 0), at<std::uint32_t>(hdr + 8))) {
                image<std::uint32_t>(0x00b70634) = args->mode;
                if (rec_read_resources_005047f0(file) && ::fileClose(file) &&
                    rec_post_load_tape_00505ab0()) {
                  *ok = 1;
                  return;
                }
              }
              shutdown_recording_00500240();
            }
          }
        }
      }
    }
    ::fileClose(file);
  }
  rec_message_queue_0055c310()->write(4, 0x7dcu);
}

// server.exe 00500F70: foreground action to stop playback and shut down recording.
void __cdecl rec_close_fg_00500f70(void *, void *) {
  if (recording_playing_00501f70())
    set_recording_mode_00502660(1);
  shutdown_recording_00500240();
}

// server.exe 00502330: step from (start_rec, start_idx) to target_idx.
std::uint32_t rec_step_to_index_00502330(std::int32_t target_idx, std::uint32_t start_rec,
                                         std::int32_t start_idx) {
  std::uint32_t rec = start_rec;
  std::int32_t cur = start_idx;
  if (!rec) {
    rec = image<std::uint32_t>(0x00b6fe2c);
    cur = 0;
  }
  while (cur > target_idx) {
    rec = previous_controller_record_005019f0(rec);
    --cur;
  }
  while (cur < target_idx) {
    rec = next_controller_record_005019b0(rec);
    ++cur;
  }
  return rec;
}

struct RecEventSearchCtx {
  std::uint32_t skip_rec;
  std::int16_t type;
};

// server.exe 00502EB0: predicate matching event type on any record other than skip_rec.
bool __cdecl rec_match_event_type_00502eb0(std::uint32_t rec, std::uint32_t ev,
                                           std::int32_t, void *ctx_ptr) {
  auto *ctx = static_cast<RecEventSearchCtx *>(ctx_ptr);
  if (rec == ctx->skip_rec)
    return false;
  return static_cast<std::int32_t>(at<std::uint16_t>(reinterpret_cast<void *>(ev))) ==
         static_cast<std::int32_t>(ctx->type);
}

// server.exe 00506D80: locate the replay record containing event pointer `ev`.
std::uint32_t rec_find_record_for_event_00506d80(std::uint32_t ev) {
  std::uint32_t rec = image<std::uint32_t>(0x00b8d60e);
  if (!rec)
    rec = image<std::uint32_t>(0x00b6fe2c);
  while (rec != 0 && ev < rec)
    rec = previous_controller_record_005019f0(rec);
  while (rec != 0 && rec + at<std::uint16_t>(reinterpret_cast<void *>(rec)) < ev)
    rec = next_controller_record_005019b0(rec);
  return rec;
}

// server.exe 00506190: insert stamp event (0x13) into `record`.
std::uint32_t rec_insert_stamp_00506190(std::uint32_t at_end, std::uint32_t record,
                                        const char *name, std::uint8_t is_standard,
                                        std::uint16_t x, std::uint16_t y,
                                        std::uint32_t dur, std::uint32_t fade_in,
                                        std::uint32_t flags, std::uint32_t is_embedded) {
  rec_notify_observer_00504a40();
  RecLockGuard lock;
  begin_controller_event_00501380(0x13);
  const std::size_t nlen = std::strlen(name);
  void *buf = reserve_controller_event_00501530(static_cast<int>(nlen + 0x0eu));
  if (buf) {
    auto *b = static_cast<std::uint8_t *>(buf);
    std::memset(b, 0, 0x0e);
    at<std::uint32_t>(b + 0) = dur;
    at<std::uint32_t>(b + 4) = fade_in;
    at<std::uint16_t>(b + 8) = x;
    at<std::uint16_t>(b + 0x0a) = y;
    b[0x0c] = static_cast<std::uint8_t>(((flags & 0x7fu) << 1) | (is_standard & 1u));
    std::memcpy(b + 0x0d, name, nlen + 1);
    commit_controller_event_00501550();
    if (rec_has_pending_event_00505e40() &&
        rec_insert_staged_event_005062a0(at_end, record, is_embedded)) {
      lock.release();
      return 1;
    }
  } else {
    commit_controller_event_00501550();
  }
  rec_message_queue_0055c310()->write(2, "Could not insert stamp item.");
  lock.release();
  return 0;
}

// server.exe 005065B0: insert sound sample event (0x14) into `record`.
std::uint32_t rec_insert_sound_005065b0(std::uint32_t at_end, std::uint32_t record,
                                        const char *name, std::uint8_t is_standard,
                                        std::uint32_t is_embedded) {
  rec_notify_observer_00504a40();
  RecLockGuard lock;
  begin_controller_event_00501380(0x14);
  const std::size_t nlen = std::strlen(name);
  void *buf = reserve_controller_event_00501530(static_cast<int>(nlen + 2u));
  if (buf) {
    auto *b = static_cast<std::uint8_t *>(buf);
    at<std::uint16_t>(b) = 0;
    b[0] = is_standard & 1u;
    std::memcpy(b + 1, name, nlen + 1);
    commit_controller_event_00501550();
    if (rec_has_pending_event_00505e40() &&
        rec_insert_staged_event_005062a0(at_end, record, is_embedded)) {
      lock.release();
      return 1;
    }
  } else {
    commit_controller_event_00501550();
  }
  rec_message_queue_0055c310()->write(2, "Could not insert sound sample item.");
  lock.release();
  return 0;
}

// server.exe 005066C0: insert text overlay event (0x15) into `record`.
std::uint32_t rec_insert_text_005066c0(std::uint32_t at_end, std::uint32_t record,
                                       const wchar_t *text, std::uint16_t x, std::uint16_t y,
                                       std::uint16_t w, std::uint8_t style,
                                       std::uint32_t dur, std::uint32_t color) {
  rec_notify_observer_00504a40();
  RecLockGuard lock;
  begin_controller_event_00501380(0x15);
  const std::size_t wlen = std::wcslen(text);
  void *buf = reserve_controller_event_00501530(static_cast<int>(wlen * 2u + 0x11u));
  if (buf) {
    auto *b = static_cast<std::uint8_t *>(buf);
    std::memset(b, 0, 0x11);
    at<std::uint32_t>(b + 0) = dur;
    at<std::uint32_t>(b + 4) = color;
    at<std::uint16_t>(b + 8) = x;
    at<std::uint16_t>(b + 0x0a) = y;
    at<std::uint16_t>(b + 0x0c) = w;
    b[0x0e] = style;
    crt_wide_copy_006c55d2(reinterpret_cast<wchar_t *>(b + 0x0f), text);
    commit_controller_event_00501550();
    if (rec_has_pending_event_00505e40() && rec_insert_staged_event_005062a0(at_end, record, 0)) {
      lock.release();
      return 1;
    }
  } else {
    commit_controller_event_00501550();
  }
  rec_message_queue_0055c310()->write(2, "Could not insert stamp item.");
  lock.release();
  return 0;
}

// server.exe 005067E0: insert fade event (0x16) into `record`.
std::uint32_t rec_insert_fade_005067e0(std::uint32_t at_end, std::uint32_t record,
                                       std::uint32_t dur, std::uint32_t fade_in) {
  rec_notify_observer_00504a40();
  RecLockGuard lock;
  std::uint32_t cursor = 0;
  if (rec_find_effect_005076a0(&cursor, 0x16)) {
    rec_message_queue_0055c310()->write(2, "Can not have overlapping fade items.");
    lock.release();
    return 0;
  }
  begin_controller_event_00501380(0x16);
  void *buf = reserve_controller_event_00501530(5);
  if (buf) {
    auto *b = static_cast<std::uint8_t *>(buf);
    at<std::uint32_t>(b + 0) = dur;
    b[4] = (fade_in == 0) ? 1u : 0u;
    commit_controller_event_00501550();
    if (rec_has_pending_event_00505e40() && rec_insert_staged_event_005062a0(at_end, record, 0)) {
      lock.release();
      return 1;
    }
  } else {
    commit_controller_event_00501550();
  }
  rec_message_queue_0055c310()->write(2, "Could not insert fade item");
  lock.release();
  return 0;
}

// server.exe 00506CB0: insert volume fade event (0x1C) into `record`.
std::uint32_t rec_insert_vol_fade_00506cb0(std::uint32_t at_end, std::uint32_t record,
                                           std::uint32_t target_vol, std::uint32_t dur) {
  rec_notify_observer_00504a40();
  RecLockGuard lock;
  std::uint32_t cursor = 0;
  if (rec_find_effect_005076a0(&cursor, 0x1c)) {
    rec_message_queue_0055c310()->write(2, "Can not have overlapping volume fade items.");
    lock.release();
    return 0;
  }
  begin_controller_event_00501380(0x1c);
  void *buf = reserve_controller_event_00501530(0x0c);
  if (buf) {
    auto *b = static_cast<std::uint8_t *>(buf);
    std::memset(b, 0, 0x0c);
    at<std::uint32_t>(b + 0) = dur;
    at<std::uint32_t>(b + 4) = target_vol;
    commit_controller_event_00501550();
    if (rec_has_pending_event_00505e40() && rec_insert_staged_event_005062a0(at_end, record, 0)) {
      lock.release();
      return 1;
    }
  } else {
    commit_controller_event_00501550();
  }
  rec_message_queue_0055c310()->write(2, "Could not insert volume fade item");
  lock.release();
  return 0;
}

// server.exe 00506DD0: delete replay event `ev_addr` from its owning record.
std::uint32_t rec_delete_event_00506dd0(std::uint32_t ev_addr) {
  const std::uint32_t rec = rec_find_record_for_event_00506d80(ev_addr);
  if (!rec || image<std::uint32_t>(0x00b8d629) != 0)
    return 0;

  std::int32_t rem =
      static_cast<std::int32_t>(at<std::uint16_t>(reinterpret_cast<void *>(rec))) - 8;
  std::uint32_t cur = rec + 8u;
  bool found = false;
  while (rem > 0) {
    if (cur == ev_addr) {
      found = true;
      break;
    }
    const std::uint16_t len = at<std::uint16_t>(reinterpret_cast<void *>(cur + 2u));
    const std::int32_t step =
        static_cast<std::int32_t>(len) + controller_event_alignment_005ad140(cur + len);
    rem -= step;
    cur += static_cast<std::uint32_t>(step);
  }
  if (!found) {
    rec_message_queue_0055c310()->write(2, "Programing error? - could not find item to delete");
    return 0;
  }

  const std::uint16_t ev_type = at<std::uint16_t>(reinterpret_cast<void *>(cur));
  rec_notify_observer_00504a40();
  RecLockGuard lock;

  const std::uint16_t raw_len = at<std::uint16_t>(reinterpret_cast<void *>(cur + 2u));
  const std::uint32_t step =
      raw_len + static_cast<std::uint32_t>(controller_event_alignment_005ad140(raw_len));
  const std::uint32_t after = cur + step;

  rec_remove_resources_00508000(cur, after);
  rec_remove_effects_in_range_005075f0(cur, after);

  const std::uint32_t next_rec = next_controller_record_005019b0(rec);
  if (next_rec)
    at<std::uint16_t>(reinterpret_cast<void *>(next_rec + 2u)) =
        static_cast<std::uint16_t>(at<std::uint16_t>(reinterpret_cast<void *>(next_rec + 2u)) -
                                   static_cast<std::uint16_t>(step));
  at<std::uint16_t>(reinterpret_cast<void *>(rec)) =
      static_cast<std::uint16_t>(at<std::uint16_t>(reinterpret_cast<void *>(rec)) -
                                 static_cast<std::uint16_t>(step));

  const std::uint32_t old_end = image<std::uint32_t>(0x00b6fe28);
  if (old_end != after)
    std::memmove(reinterpret_cast<void *>(cur), reinterpret_cast<const void *>(after),
                 old_end - after);

  const std::int32_t neg_step = -static_cast<std::int32_t>(step);
  rec_relocate_effects_00507ac0(after, old_end, neg_step);
  rec_relocate_resources_00508150(after, old_end, neg_step);

  if (old_end >= cur)
    image<std::uint32_t>(0x00b6fe28) = static_cast<std::uint32_t>(old_end + neg_step);
  auto shift_global = [&](std::uint32_t gaddr) {
    const std::uint32_t v = image<std::uint32_t>(gaddr);
    if (v >= cur && v <= old_end)
      image<std::uint32_t>(gaddr) = static_cast<std::uint32_t>(v + neg_step);
  };
  shift_global(0x00b6fe2c);
  shift_global(0x00b8d5fe);
  shift_global(0x00b8d602);
  shift_global(0x00b8d606);
  shift_global(0x00b8d60e);
  shift_global(0x00b8d625);

  lock.release();
  if (ev_type == 0x16)
    image<float>(0x00b8d992) = 1.0f;
  else if (ev_type == 0x1c)
    image<float>(0x00b8d996) = 1.0f;

  if (rec_event_needs_recompute_00506530(ev_type)) {
    if (image<std::uint8_t>(0x00b70e57) != 0)
      rec_recompute_timeline_00505f10();
    else
      image<std::uint8_t>(0x00b70e56) = 0;
  }
  image<std::uint8_t>(0x00b70e55) = 1;
  return 1;
}

// Shared bookmark jump helper for CMD 014 (00502BA0) and CMD 015 (00502CD0).
void rec_jump_to_bookmark(std::int32_t bm_idx) {
  rec_clear_effects_005073a0();
  std::uint8_t *bm = cell(0x00b84376u + static_cast<std::uint32_t>(bm_idx) * 0x125u);
  if (recording_playing_00501f70())
    set_recording_mode_00502660(1);
  rec_start_replay_at_00501a80(at<std::uint32_t>(bm + 4), at<std::int32_t>(bm + 0), 1);
  std::memcpy(cell(0x00b8d991), bm + 0x10c, 25);

  const std::int32_t car_idx = image<std::int32_t>(0x00b8d99e);
  image<std::uint32_t>(0x00b8d61a) = image<std::uint32_t>(0x00b8d9a2);
  image<std::uint8_t>(0x00b8d61e) = image<std::uint8_t>(0x00b8d9a6);
  const std::uint32_t car_ptr =
      (car_idx == -1) ? 0u : recording_model_at_005a9e70(at<std::uint32_t>(bm + 0x119));
  reinterpret_cast<RecordingTransition *>(cell(0x00b8d62d))
      ->set_00568930(image<std::uint32_t>(0x00b8d99a), 0u, 0.0f, car_ptr);

  rec_clear_effects_005073a0();
  const std::int32_t fx_count = at<std::int32_t>(bm + 8);
  for (std::int32_t i = 0; i < fx_count; ++i) {
    rec_schedule_effect_00507410(at<std::uint32_t>(bm + 4),
                                 at<std::uint32_t>(bm + 0x0cu + i * 8u),
                                 at<std::uint32_t>(bm + 0x10u + i * 8u));
  }
}

// ============================================================================
// 35 Statically Recovered Recording/Replay/Effect Task Update Command Thunks
// ============================================================================

// cmd 0 (005BB0A0 -> 005009B0): load replay file and start playback.
void __cdecl cmd_000_005bb0a0(std::uint32_t p) {
  const char *filename = reinterpret_cast<const char *>(p + 0x100u);
  const char *dir = payload_at<std::uint8_t>(p, 0x200)
                        ? reinterpret_cast<const char *>(p + 0x200u)
                        : nullptr;
  const char *track_or_file = reinterpret_cast<const char *>(p);
  const std::uint32_t mode = payload_at<std::uint32_t>(p, 0x604);

  rec_notify_observer_00504a40();
  RecLockGuard lock;
  RecLoadArgs args{filename, dir, track_or_file, mode};
  suspend_foreground_requests_005f8550();
  std::uint32_t ok = 0;
  request_foreground_action_005f74b0(&rec_load_phase1_fg_00500ae0, &ok, &args);
  if (ok == 1) {
    set_game_background_phase_0055a000(1);
    if (rec_start_track_runtime_005aa380(background_configuration_0055a190())) {
      ok = 0;
      request_foreground_action_005f74b0(&rec_load_phase2_fg_00500cb0, &ok, &args);
      if (ok != 0) {
        rec_start_replay_at_00501a80(image<std::uint32_t>(0x00b6fe2c), 0, 0);
        std::uint32_t cursor = 0;
        if (!rec_find_effect_005076a0(&cursor, 0x19))
          change_recording_playback_00501fb0(0.0f, 1, 1);
        resume_foreground_requests_005f85d0();
        lock.release();
        return;
      }
      rec_stop_track_runtime_005aa3d0();
    } else {
      rec_message_queue_0055c310()->write(4, 0x7d5u);
    }
    set_game_background_phase_0055a000(0);
  }
  resume_foreground_requests_005f85d0();
  lock.release();
}

// cmd 1 (005BB0D0 -> 005006F0): save replay file (full or selection).
void __cdecl cmd_001_005bb0d0(std::uint32_t p) {
  const char *filename = reinterpret_cast<const char *>(p);
  const std::uint8_t selection_only = payload_at<std::uint8_t>(p, 0x100);
  if (recording_active_00500f90())
    stop_recording_00501640();
  RecSaveArgs args{filename, selection_only};
  std::uint32_t ok = 0;
  request_foreground_action_005f74b0(&rec_save_fg_00500750, &ok, &args);
  if (ok == 1 && selection_only == 0)
    image<std::uint8_t>(0x00b70e55) = 0;
}

// cmd 2 (005BB0F0 -> 00500F20): close/exit replay session.
void __cdecl cmd_002_005bb0f0(std::uint32_t) {
  RecLockGuard lock;
  request_foreground_action_005f74b0(&rec_close_fg_00500f70, nullptr, nullptr);
  rec_stop_track_runtime_005aa3d0();
  set_game_background_index_0055a640(-1);
  set_game_background_phase_0055a000(0);
}

// cmd 14 (005BB1C0 -> 00502BA0): jump to next replay bookmark.
void __cdecl cmd_014_005bb1c0(std::uint32_t) {
  RecLockGuard lock;
  const std::int32_t count = image<std::int32_t>(0x00b84372);
  const std::uint32_t cur = image<std::uint32_t>(0x00b8d60e);
  for (std::int32_t i = 0; i < count; ++i) {
    if (at<std::uint32_t>(cell(0x00b8437au + static_cast<std::uint32_t>(i) * 0x125u)) > cur) {
      rec_jump_to_bookmark(i);
      break;
    }
  }
  lock.release();
}

// cmd 15 (005BB1D0 -> 00502CD0): jump to previous replay bookmark.
void __cdecl cmd_015_005bb1d0(std::uint32_t) {
  RecLockGuard lock;
  const std::int32_t count = image<std::int32_t>(0x00b84372);
  const std::int32_t cur_frame = image<std::int32_t>(0x00b8d612);
  for (std::int32_t i = count - 1; i >= 0; --i) {
    const std::int32_t bm_frame =
        at<std::int32_t>(cell(0x00b84376u + static_cast<std::uint32_t>(i) * 0x125u));
    if ((i == 0 && bm_frame < cur_frame) ||
        (bm_frame + task_get_rate_005f7760() < cur_frame)) {
      rec_jump_to_bookmark(i);
      break;
    }
  }
  lock.release();
}

// cmd 18 (005BB200 -> 005028D0): seek replay to next lap of focused car.
void __cdecl cmd_018_005bb200(std::uint32_t) {
  rec_notify_observer_00504a40();
  if (!recording_playing_00501f70())
    return;
  auto *trans = static_cast<std::uint8_t *>(replay_model_transition_00502f80());
  auto *car = at<std::uint8_t *>(trans + 0x0c);
  const std::int32_t car_idx = car ? at<std::int32_t>(car + 0x5b2) : -1;
  if (car_idx < 0)
    return;
  void *grid = cell(0x00e55d98);
  const double now = recorded_result_cutoff_005aa350();
  if (now < 0.0)
    return;
  const std::int32_t last_lap = rec_grid_last_lap_00543880(grid, car_idx);
  const std::int32_t cur_lap = rec_grid_lap_at_time_00543a20(grid, now, car_idx);
  if (cur_lap >= last_lap)
    return;
  std::int32_t target_lap = cur_lap + 1;
  double target_t = rec_grid_cell_time_00543390(grid, car_idx, target_lap);
  if (target_t <= 0.0)
    return;
  if (target_t - now <= 0.5 && target_lap < last_lap)
    target_t = rec_grid_cell_time_00543390(grid, car_idx, cur_lap + 2);
  float target_f = static_cast<float>(target_t);
  std::uint32_t target_bits = 0;
  std::memcpy(&target_bits, &target_f, sizeof(target_bits));
  start_replay_lap_search_00504ea0(cell(0x00b6eb40), nullptr, 1,
                                   recorded_session_index_005aa310(), target_bits);
}

// cmd 19 (005BB210 -> 005029D0): seek replay to previous lap of focused car.
void __cdecl cmd_019_005bb210(std::uint32_t) {
  rec_notify_observer_00504a40();
  if (!recording_playing_00501f70())
    change_recording_playback_00501fb0(0.0f, 0, 1);
  auto *trans = static_cast<std::uint8_t *>(replay_model_transition_00502f80());
  auto *car = at<std::uint8_t *>(trans + 0x0c);
  const std::int32_t car_idx = car ? at<std::int32_t>(car + 0x5b2) : -1;
  if (car_idx < 0)
    return;
  void *grid = cell(0x00e55d98);
  const double now = recorded_result_cutoff_005aa350();
  if (now < 0.0)
    return;
  const std::int32_t cur_lap = rec_grid_lap_at_time_00543a20(grid, now, car_idx);
  if (cur_lap < 0)
    return;
  double target_t = rec_grid_cell_time_00543390(grid, car_idx, cur_lap);
  if (target_t <= 0.0)
    return;
  if (now - target_t <= 0.5 && cur_lap - 1 >= 0)
    target_t = rec_grid_cell_time_00543390(grid, car_idx, cur_lap - 1);
  float target_f = static_cast<float>(target_t);
  std::uint32_t target_bits = 0;
  std::memcpy(&target_bits, &target_f, sizeof(target_bits));
  start_replay_lap_search_00504ea0(cell(0x00b6eb40), nullptr, -1,
                                   recorded_session_index_005aa310(), target_bits);
}

// cmd 20 (005BB220 -> 00502AC0): seek replay to specific lap number `p[0]`.
void __cdecl cmd_020_005bb220(std::uint32_t p) {
  if (!recording_playing_00501f70())
    change_recording_playback_00501fb0(0.0f, 0, 1);
  if (!recording_playing_00501f70())
    return;
  auto *trans = static_cast<std::uint8_t *>(replay_model_transition_00502f80());
  auto *car = at<std::uint8_t *>(trans + 0x0c);
  const std::int32_t car_idx = car ? at<std::int32_t>(car + 0x5b2) : -1;
  if (car_idx < 0)
    return;
  void *grid = cell(0x00e55d98);
  const double now = recorded_result_cutoff_005aa350();
  if (now < 0.0)
    return;
  const std::int32_t last_lap = rec_grid_last_lap_00543880(grid, car_idx);
  std::int32_t req_lap = payload_at<std::int32_t>(p, 0);
  if (req_lap > last_lap)
    req_lap = last_lap;
  if (req_lap < 0)
    req_lap = 0;
  const double target_t = rec_grid_cell_time_00543390(grid, car_idx, req_lap);
  if (target_t <= 0.0)
    return;
  const std::int32_t dir = (target_t > now) ? 1 : -1;
  float target_f = static_cast<float>(target_t);
  std::uint32_t target_bits = 0;
  std::memcpy(&target_bits, &target_f, sizeof(target_bits));
  start_replay_lap_search_00504ea0(cell(0x00b6eb40), nullptr, dir,
                                   recorded_session_index_005aa310(), target_bits);
}

// cmd 23 (005BB260 -> 00505260): cut or delete selected replay range.
void __cdecl cmd_023_005bb260(std::uint32_t p) {
  const std::uint8_t copy_to_clip = payload_at<std::uint8_t>(p, 0);
  if (image<std::uint32_t>(0x00b8d625) == 0 || image<std::uint32_t>(0x00b8d60e) == 0)
    return;

  RecLockGuard lock;
  const std::uint32_t cur = image<std::uint32_t>(0x00b8d60e);
  const std::uint32_t mark = image<std::uint32_t>(0x00b8d625);
  const std::uint32_t lo = (cur > mark) ? mark : cur;
  const std::uint32_t hi = (cur > mark) ? cur : mark;

  const std::uint32_t before_lo = previous_controller_record_005019f0(lo);
  const std::uint32_t after_hi = next_controller_record_005019b0(hi);
  if (!before_lo && !after_hi) {
    rec_message_queue_0055c310()->write(2, 0x86eu);
    lock.release();
    return;
  }

  const std::uint32_t byte_len =
      at<std::uint16_t>(reinterpret_cast<void *>(hi)) + hi - lo;
  rec_remove_effects_in_range_005075f0(lo, lo + byte_len);
  const std::uint32_t frame_count = rec_count_records_005051c0(lo, hi);
  std::int32_t status_id = 0x86f;

  if (copy_to_clip != 0) {
    rec_release_clipboard_00505210();
    void *clip = nullptr;
    if (::_memAlloc(&clip, byte_len) && clip) {
      image<void *>(0x00b70e41) = clip;
      std::memcpy(clip, reinterpret_cast<const void *>(lo), byte_len);
      const std::uint32_t clip_addr = reinterpret_cast<std::uint32_t>(clip);
      at<std::uint16_t>(reinterpret_cast<void *>(clip_addr + 2u)) = 0;
      const std::uint16_t hi_len = at<std::uint16_t>(reinterpret_cast<void *>(hi));
      image<std::uint32_t>(0x00b70e49) = byte_len;
      image<std::uint32_t>(0x00b70e45) = clip_addr + byte_len - hi_len;
      const std::uint32_t adj = (lo == image<std::uint32_t>(0x00b8d60e)) ? 0u : (frame_count - 1u);
      image<std::uint32_t>(0x00b70e4d) = image<std::uint32_t>(0x00b8d612) - adj;
      image<std::uint32_t>(0x00b70e51) = frame_count;
      status_id = 0x870;
      rec_relocate_resources_00508150(lo, lo + byte_len,
                                      static_cast<std::int32_t>(clip_addr - lo));
    } else {
      rec_remove_resources_00508000(lo, lo + byte_len);
      status_id = 0x871;
    }
  } else {
    rec_remove_resources_00508000(lo, lo + byte_len);
  }

  if (before_lo)
    at<std::uint8_t>(reinterpret_cast<void *>(before_lo + 6u)) =
        static_cast<std::uint8_t>(at<std::uint8_t>(reinterpret_cast<void *>(before_lo + 6u)) | 1u);

  if (after_hi) {
    at<std::uint16_t>(reinterpret_cast<void *>(after_hi + 2u)) =
        before_lo ? at<std::uint16_t>(reinterpret_cast<void *>(before_lo)) : 0u;
    const std::uint32_t old_end = image<std::uint32_t>(0x00b6fe28);
    rec_relocate_resources_00508150(after_hi, old_end, -static_cast<std::int32_t>(byte_len));
    std::memmove(reinterpret_cast<void *>(lo), reinterpret_cast<const void *>(after_hi),
                 old_end - after_hi);
  }

  image<std::uint32_t>(0x00b6fe28) = image<std::uint32_t>(0x00b6fe28) - byte_len;
  if (image<std::uint32_t>(0x00b8d5fe) == hi) {
    image<std::uint32_t>(0x00b8d5fe) = before_lo;
    image<std::uint32_t>(0x00b8d606) =
        before_lo + at<std::uint16_t>(reinterpret_cast<void *>(before_lo));
  } else {
    image<std::uint32_t>(0x00b8d5fe) = image<std::uint32_t>(0x00b8d5fe) - byte_len;
    image<std::uint32_t>(0x00b8d606) = image<std::uint32_t>(0x00b8d606) - byte_len;
  }

  if (image<std::uint32_t>(0x00b8d60e) == lo) {
    if (!after_hi) {
      image<std::uint32_t>(0x00b8d60e) = before_lo;
      image<std::uint32_t>(0x00b8d612) = image<std::uint32_t>(0x00b8d612) - 1;
      image<std::uint32_t>(0x00b8d625) = before_lo;
    } else {
      image<std::uint32_t>(0x00b8d625) = lo;
    }
  } else {
    image<std::uint32_t>(0x00b8d60e) = after_hi ? lo : before_lo;
    image<std::int32_t>(0x00b8d612) =
        image<std::int32_t>(0x00b8d612) + (after_hi ? 1 : 0) - static_cast<std::int32_t>(frame_count);
    image<std::uint32_t>(0x00b8d625) = after_hi ? lo : before_lo;
  }

  image<std::uint32_t>(0x00b8d5f6) = image<std::uint32_t>(0x00b8d5f6) - frame_count;
  char num_buf[32] = {};
  char msg_buf[64] = {};
  format_006c4a91(num_buf, "%d", frame_count);
  format_socket_status_00619150(msg_buf, 0x40, status_id, num_buf);
  rec_message_queue_0055c310()->write(2, msg_buf);

  if (image<std::uint8_t>(0x00b70e57) != 0)
    rec_recompute_timeline_00505f10();
  else
    image<std::uint8_t>(0x00b70e56) = 0;
  image<std::uint8_t>(0x00b70e55) = 1;
  lock.release();
}

// cmd 24 (005BB270 -> 00505580): copy selected replay range to clipboard.
void __cdecl cmd_024_005bb270(std::uint32_t) {
  if (image<std::uint32_t>(0x00b8d625) == 0 || image<std::uint32_t>(0x00b8d60e) == 0)
    return;

  RecLockGuard lock;
  const std::uint32_t cur = image<std::uint32_t>(0x00b8d60e);
  const std::uint32_t mark = image<std::uint32_t>(0x00b8d625);
  const std::uint32_t lo = (cur > mark) ? mark : cur;
  const std::uint32_t hi = (cur > mark) ? cur : mark;
  const std::uint32_t byte_len =
      at<std::uint16_t>(reinterpret_cast<void *>(hi)) + hi - lo;
  const std::uint32_t frame_count = rec_count_records_005051c0(lo, hi);

  rec_release_clipboard_00505210();
  void *clip = nullptr;
  if (::_memAlloc(&clip, byte_len) && clip) {
    image<void *>(0x00b70e41) = clip;
    const std::uint32_t clip_addr = reinterpret_cast<std::uint32_t>(clip);
    rec_clone_resources_in_range_00507ea0(lo, lo + byte_len,
                                          static_cast<std::int32_t>(clip_addr - lo));
    std::memcpy(clip, reinterpret_cast<const void *>(lo), byte_len);
    at<std::uint16_t>(reinterpret_cast<void *>(clip_addr + 2u)) = 0;
    const std::uint16_t hi_len = at<std::uint16_t>(reinterpret_cast<void *>(hi));
    image<std::uint32_t>(0x00b70e49) = byte_len;
    image<std::uint32_t>(0x00b70e45) = clip_addr + byte_len - hi_len;
    const std::uint32_t adj = (lo == image<std::uint32_t>(0x00b8d60e)) ? 0u : (frame_count - 1u);
    image<std::uint32_t>(0x00b70e4d) = image<std::uint32_t>(0x00b8d612) - adj;
    image<std::uint32_t>(0x00b70e51) = frame_count;
    char msg[128] = {};
    format_006c4a91(msg, "Copied %d frames to the clipboard", frame_count);
    rec_message_queue_0055c310()->write(2, msg);
  }
  lock.release();
}

// cmd 25 (005BB280 -> 005056D0): paste clipboard after current replay cursor.
void __cdecl cmd_025_005bb280(std::uint32_t) {
  RecLockGuard lock;
  const std::uint32_t cur = image<std::uint32_t>(0x00b8d60e);
  const std::uint32_t clip = image<std::uint32_t>(0x00b70e41);
  const std::uint32_t clip_bytes = image<std::uint32_t>(0x00b70e49);
  if (!cur || !clip || !rec_ensure_tape_space_00505910(static_cast<std::int32_t>(clip_bytes))) {
    rec_message_queue_0055c310()->write(2, "No tape on clipboard, or could not paste");
    lock.release();
    return;
  }

  const std::uint32_t cur_now = image<std::uint32_t>(0x00b8d60e);
  at<std::uint16_t>(reinterpret_cast<void *>(cur_now + 6u)) =
      static_cast<std::uint16_t>(at<std::uint16_t>(reinterpret_cast<void *>(cur_now + 6u)) | 1u);
  const std::uint32_t next_rec = next_controller_record_005019b0(cur_now);
  if (next_rec) {
    const std::uint32_t clip_last = image<std::uint32_t>(0x00b70e45);
    at<std::uint16_t>(reinterpret_cast<void *>(next_rec + 2u)) =
        at<std::uint16_t>(reinterpret_cast<void *>(clip_last));
  }

  const std::uint32_t insert_pos = cur_now + at<std::uint16_t>(reinterpret_cast<void *>(cur_now));
  const std::uint32_t old_end = image<std::uint32_t>(0x00b6fe28);
  const std::int32_t tail = static_cast<std::int32_t>(old_end - insert_pos);
  if (tail > 0) {
    std::memmove(reinterpret_cast<void *>(insert_pos + clip_bytes),
                 reinterpret_cast<const void *>(insert_pos), static_cast<std::size_t>(tail));
    rec_relocate_resources_00508150(insert_pos, old_end, static_cast<std::int32_t>(clip_bytes));
    rec_relocate_effects_00507ac0(insert_pos, old_end, static_cast<std::int32_t>(clip_bytes));
  }

  std::memcpy(reinterpret_cast<void *>(insert_pos), reinterpret_cast<const void *>(clip), clip_bytes);
  rec_clone_resources_in_range_00507ea0(clip, clip + clip_bytes,
                                        static_cast<std::int32_t>(insert_pos - clip));

  const std::uint16_t last_len =
      at<std::uint16_t>(reinterpret_cast<void *>(image<std::uint32_t>(0x00b70e45)));
  at<std::uint16_t>(reinterpret_cast<void *>(insert_pos + 2u)) =
      at<std::uint16_t>(reinterpret_cast<void *>(cur_now));
  const std::uint32_t pasted_last = insert_pos + clip_bytes - last_len;
  at<std::uint16_t>(reinterpret_cast<void *>(pasted_last + 6u)) =
      static_cast<std::uint16_t>(at<std::uint16_t>(reinterpret_cast<void *>(pasted_last + 6u)) | 1u);

  const std::uint32_t clip_frames = image<std::uint32_t>(0x00b70e51);
  image<std::uint32_t>(0x00b8d5f6) = image<std::uint32_t>(0x00b8d5f6) + clip_frames;

  if (old_end >= insert_pos)
    image<std::uint32_t>(0x00b6fe28) = old_end + clip_bytes;
  auto shift_global = [&](std::uint32_t gaddr) {
    const std::uint32_t v = image<std::uint32_t>(gaddr);
    if (v >= insert_pos && v <= old_end)
      image<std::uint32_t>(gaddr) = v + clip_bytes;
  };
  shift_global(0x00b8d5fe);
  shift_global(0x00b8d602);
  shift_global(0x00b8d606);

  if (image<std::uint32_t>(0x00b8d5fe) == image<std::uint32_t>(0x00b8d60e))
    image<std::uint32_t>(0x00b8d5fe) = image<std::uint32_t>(0x00b6fe28) - last_len;

  char msg[128] = {};
  format_006c4a91(msg, "Pasted %d frames.", clip_frames);
  rec_message_queue_0055c310()->write(2, msg);

  if (image<std::uint8_t>(0x00b70e57) != 0)
    rec_recompute_timeline_00505f10();
  else
    image<std::uint8_t>(0x00b70e56) = 0;
  image<std::uint8_t>(0x00b70e55) = 1;
  lock.release();
}

// cmd 26 (005BB290 -> 00502230): seek replay to normalized fraction `p[0]` in [0.0f, 1.0f].
void __cdecl cmd_026_005bb290(std::uint32_t p) {
  const float frac = payload_at<float>(p, 0);
  rec_notify_observer_00504a40();
  const std::uint32_t mode = image<std::uint32_t>(0x00b8d60a);
  std::uint32_t saved_rec = 0;
  std::int32_t saved_idx = 0;
  if (mode == 1) {
    saved_rec = image<std::uint32_t>(0x00b8d60e);
    saved_idx = image<std::int32_t>(0x00b8d612);
    const std::uint32_t saved_mark_flag = image<std::uint32_t>(0x00b8d624);
    const std::uint8_t saved_b28 = image<std::uint8_t>(0x00b8d628);
    set_recording_mode_00502660(1);
    image<std::uint32_t>(0x00b8d624) = saved_mark_flag;
    image<std::uint8_t>(0x00b8d628) = saved_b28;
  } else if (mode != 0) {
    return;
  }

  const std::int32_t total = image<std::int32_t>(0x00b8d5f6);
  const std::int32_t last_idx = total - 1;
  std::int32_t target_idx = static_cast<std::int32_t>(static_cast<float>(last_idx) * frac);
  if (target_idx >= total - 5)
    target_idx = total - 5;
  if (target_idx < 0)
    target_idx = 0;

  std::uint32_t anchor_rec = 0;
  std::int32_t anchor_idx = 0;
  if (frac > 0.5f) {
    anchor_rec = last_controller_record_00501a30();
    anchor_idx = last_idx;
  } else {
    anchor_rec = image<std::uint32_t>(0x00b6fe2c);
    anchor_idx = 0;
  }
  if (!anchor_rec)
    return;

  if (saved_rec) {
    const std::int32_t d_anchor = (target_idx >= anchor_idx) ? (target_idx - anchor_idx)
                                                             : (anchor_idx - target_idx);
    const std::int32_t d_saved = (target_idx >= saved_idx) ? (target_idx - saved_idx)
                                                           : (saved_idx - target_idx);
    if (d_saved < d_anchor) {
      anchor_rec = saved_rec;
      anchor_idx = saved_idx;
    }
  }

  const std::uint32_t target_rec = rec_step_to_index_00502330(target_idx, anchor_rec, anchor_idx);
  rec_start_replay_at_00501a80(target_rec, target_idx, 0);
  image<std::uint32_t>(0x00b8d61a) = 0;
}

// cmd 27 (005BB2B0 -> 00500630): set replay description wide string at 0x00B6FE30.
void __cdecl cmd_027_005bb2b0(std::uint32_t p) {
  if (!recording_ready_00500310())
    return;
  RecLockGuard lock;
  const auto *desc = reinterpret_cast<const wchar_t *>(p);
  if (desc && desc[0] != L'\0') {
    if (std::wcslen(desc) < 0x400u)
      crt_wide_copy_006c55d2(reinterpret_cast<wchar_t *>(cell(0x00b6fe30)), desc);
  } else {
    image<std::uint16_t>(0x00b6fe30) = 0;
  }
  image<std::uint8_t>(0x00b70e55) = 1;
  lock.release();
}

// cmd 28 (005BB2C0 -> 00506150 -> 00506190): insert stamp event (0x13) at current frame.
void __cdecl cmd_028_005bb2c0(std::uint32_t p) {
  const std::uint32_t rec = image<std::uint32_t>(0x00b8d60e);
  if (!rec)
    return;
  rec_insert_stamp_00506190(0, rec, reinterpret_cast<const char *>(p),
                            payload_at<std::uint8_t>(p, 0x20),
                            payload_at<std::uint16_t>(p, 0x21),
                            payload_at<std::uint16_t>(p, 0x23),
                            payload_at<std::uint32_t>(p, 0x25),
                            payload_at<std::uint32_t>(p, 0x29),
                            payload_at<std::uint32_t>(p, 0x2d), 0);
}

// cmd 29 (005BB2F0 -> 00506580 -> 005065B0): insert sound sample event (0x14) at current frame.
void __cdecl cmd_029_005bb2f0(std::uint32_t p) {
  const std::uint32_t rec = image<std::uint32_t>(0x00b8d60e);
  if (!rec)
    return;
  rec_insert_sound_005065b0(0, rec, reinterpret_cast<const char *>(p),
                            payload_at<std::uint8_t>(p, 0x20), 0);
}

// cmd 30 (005BB310 -> 00506680 -> 005066C0): insert text overlay event (0x15) at current frame.
void __cdecl cmd_030_005bb310(std::uint32_t p) {
  const std::uint32_t rec = image<std::uint32_t>(0x00b8d60e);
  if (!rec)
    return;
  rec_insert_text_005066c0(0, rec, reinterpret_cast<const wchar_t *>(p),
                           payload_at<std::uint16_t>(p, 0x1000),
                           payload_at<std::uint16_t>(p, 0x1002),
                           payload_at<std::uint16_t>(p, 0x1004),
                           payload_at<std::uint8_t>(p, 0x1006),
                           payload_at<std::uint32_t>(p, 0x1007),
                           payload_at<std::uint32_t>(p, 0x100b));
}

// cmd 31 (005BB350 -> 005067B0 -> 005067E0): insert fade event (0x16) at current frame.
void __cdecl cmd_031_005bb350(std::uint32_t p) {
  const std::uint32_t rec = image<std::uint32_t>(0x00b8d60e);
  if (!rec)
    return;
  rec_insert_fade_005067e0(0, rec, payload_at<std::uint32_t>(p, 0),
                           payload_at<std::uint32_t>(p, 4));
}

// cmd 32 (005BB370 -> 005068C0): insert camera select event (0x17) at current frame.
void __cdecl cmd_032_005bb370(std::uint32_t p) {
  if (!image<std::uint32_t>(0x00b8d60e))
    return;
  rec_notify_observer_00504a40();
  RecLockGuard lock;
  std::uint32_t cursor = 0;
  if (rec_find_effect_005076a0(&cursor, 0x17)) {
    rec_message_queue_0055c310()->write(2, "Can not have two camera select items in the same frame.");
    lock.release();
    return;
  }
  begin_controller_event_00501380(0x17);
  void *buf = reserve_controller_event_00501530(2);
  if (buf) {
    at<std::uint16_t>(buf) = 0;
    at<std::uint8_t>(buf) = payload_at<std::uint8_t>(p, 0);
    commit_controller_event_00501550();
    if (rec_has_pending_event_00505e40() &&
        rec_insert_staged_event_005062a0(0, image<std::uint32_t>(0x00b8d60e), 0)) {
      lock.release();
      return;
    }
  } else {
    commit_controller_event_00501550();
  }
  rec_message_queue_0055c310()->write(2, "Could not insert camera select item.");
  lock.release();
}

// cmd 33 (005BB390 -> 00506990): insert focus car select event (0x18) at current frame.
void __cdecl cmd_033_005bb390(std::uint32_t p) {
  if (!image<std::uint32_t>(0x00b8d60e))
    return;
  rec_notify_observer_00504a40();
  RecLockGuard lock;
  std::uint32_t cursor = 0;
  if (rec_find_effect_005076a0(&cursor, 0x18)) {
    rec_message_queue_0055c310()->write(2, "Can not have two focus car select items in the same frame.");
    lock.release();
    return;
  }
  begin_controller_event_00501380(0x18);
  void *buf = reserve_controller_event_00501530(2);
  if (buf) {
    at<std::uint16_t>(buf) = 0;
    at<std::uint8_t>(buf) = payload_at<std::uint8_t>(p, 0);
    commit_controller_event_00501550();
    if (rec_has_pending_event_00505e40() &&
        rec_insert_staged_event_005062a0(0, image<std::uint32_t>(0x00b8d60e), 0)) {
      lock.release();
      return;
    }
  } else {
    commit_controller_event_00501550();
  }
  rec_message_queue_0055c310()->write(2, "Could not insert focus car select item.");
  lock.release();
}

// cmd 34 (005BB3B0 -> 00506A60): insert playback rate event (0x19) at current frame.
void __cdecl cmd_034_005bb3b0(std::uint32_t p) {
  if (!image<std::uint32_t>(0x00b8d60e))
    return;
  rec_notify_observer_00504a40();
  RecLockGuard lock;
  begin_controller_event_00501380(0x19);
  void *buf = reserve_controller_event_00501530(6);
  if (buf) {
    auto *b = static_cast<std::uint8_t *>(buf);
    at<std::uint32_t>(b + 0) = payload_at<std::uint32_t>(p, 5);
    at<std::uint16_t>(b + 4) = 0;
    const std::uint8_t rate = payload_at<std::uint8_t>(p, 0);
    const std::uint8_t slow = payload_at<std::uint8_t>(p, 4) ? 1u : 0u;
    b[4] = static_cast<std::uint8_t>((rate << 1) | slow);
    commit_controller_event_00501550();
    if (rec_has_pending_event_00505e40() &&
        rec_insert_staged_event_005062a0(0, image<std::uint32_t>(0x00b8d60e), 0)) {
      lock.release();
      return;
    }
  } else {
    commit_controller_event_00501550();
  }
  rec_message_queue_0055c310()->write(2, "Could not insert playback rate item.");
  lock.release();
}

// cmd 35 (005BB3D0 -> 00506B30): insert bookmark event (0x1A) at current frame.
void __cdecl cmd_035_005bb3d0(std::uint32_t) {
  if (!image<std::uint32_t>(0x00b8d60e))
    return;
  rec_notify_observer_00504a40();
  RecLockGuard lock;
  begin_controller_event_00501380(0x1a);
  commit_controller_event_00501550();
  if (rec_has_pending_event_00505e40() &&
      rec_insert_staged_event_005062a0(0, image<std::uint32_t>(0x00b8d60e), 0)) {
    lock.release();
    return;
  }
  rec_message_queue_0055c310()->write(2, "Could not insert playback rate item.");
  lock.release();
}

// cmd 36 (005BB3E0 -> 00506BC0): insert toggle event (0x1B) at current frame.
void __cdecl cmd_036_005bb3e0(std::uint32_t p) {
  if (!image<std::uint32_t>(0x00b8d60e))
    return;
  rec_notify_observer_00504a40();
  RecLockGuard lock;
  begin_controller_event_00501380(0x1b);
  void *buf = reserve_controller_event_00501530(3);
  if (buf) {
    auto *b = static_cast<std::uint8_t *>(buf);
    b[0] = payload_at<std::uint8_t>(p, 1);
    b[1] = payload_at<std::uint8_t>(p, 0) ? 1u : 0u;
    b[2] = 0;
    commit_controller_event_00501550();
    if (rec_has_pending_event_00505e40() &&
        rec_insert_staged_event_005062a0(0, image<std::uint32_t>(0x00b8d60e), 0)) {
      lock.release();
      return;
    }
  } else {
    commit_controller_event_00501550();
  }
  rec_message_queue_0055c310()->write(2, "Could not insert toggle  item.");
  lock.release();
}

// cmd 37 (005BB400 -> 00506C80 -> 00506CB0): insert volume fade event (0x1C) at current frame.
void __cdecl cmd_037_005bb400(std::uint32_t p) {
  const std::uint32_t rec = image<std::uint32_t>(0x00b8d60e);
  if (!rec)
    return;
  rec_insert_vol_fade_00506cb0(0, rec, payload_at<std::uint32_t>(p, 0),
                               payload_at<std::uint32_t>(p, 4));
}

// cmd 38 (005BB420 -> 00506DD0): delete replay event at `p[0]`.
void __cdecl cmd_038_005bb420(std::uint32_t p) {
  rec_delete_event_00506dd0(payload_at<std::uint32_t>(p, 0));
}

// cmd 39 (005BB430 -> 00506FE0): replace stamp event (0x13) at `p[0x31]`.
void __cdecl cmd_039_005bb430(std::uint32_t p) {
  const std::uint32_t old_ev = payload_at<std::uint32_t>(p, 0x31);
  const std::uint32_t rec = rec_find_record_for_event_00506d80(old_ev);
  std::uint32_t res_node = 0;
  std::uint32_t is_embedded = 0;
  if (find_replay_effect_resource_00508110(&res_node, old_ev))
    is_embedded = at<std::uint32_t>(reinterpret_cast<void *>(res_node + 0x0cu));
  if (rec && rec_delete_event_00506dd0(old_ev)) {
    rec_insert_stamp_00506190(0, rec, reinterpret_cast<const char *>(p),
                              payload_at<std::uint8_t>(p, 0x20),
                              payload_at<std::uint16_t>(p, 0x21),
                              payload_at<std::uint16_t>(p, 0x23),
                              payload_at<std::uint32_t>(p, 0x25),
                              payload_at<std::uint32_t>(p, 0x29),
                              payload_at<std::uint32_t>(p, 0x2d), is_embedded);
  }
}

// cmd 40 (005BB460 -> 00507060): replace sound sample event (0x14) at `p[0x21]`.
void __cdecl cmd_040_005bb460(std::uint32_t p) {
  const std::uint32_t old_ev = payload_at<std::uint32_t>(p, 0x21);
  const std::uint32_t rec = rec_find_record_for_event_00506d80(old_ev);
  std::uint32_t res_node = 0;
  std::uint32_t is_embedded = 0;
  if (find_replay_effect_resource_00508110(&res_node, old_ev))
    is_embedded = at<std::uint32_t>(reinterpret_cast<void *>(res_node + 0x0cu));
  if (rec && rec_delete_event_00506dd0(old_ev)) {
    rec_insert_sound_005065b0(0, rec, reinterpret_cast<const char *>(p),
                              payload_at<std::uint8_t>(p, 0x20), is_embedded);
  }
}

// cmd 41 (005BB480 -> 005070C0): replace text overlay event (0x15) at `p[0x100F]`.
void __cdecl cmd_041_005bb480(std::uint32_t p) {
  const std::uint32_t old_ev = payload_at<std::uint32_t>(p, 0x100f);
  const std::uint32_t rec = rec_find_record_for_event_00506d80(old_ev);
  if (rec && rec_delete_event_00506dd0(old_ev)) {
    rec_insert_text_005066c0(0, rec, reinterpret_cast<const wchar_t *>(p),
                             payload_at<std::uint16_t>(p, 0x1000),
                             payload_at<std::uint16_t>(p, 0x1002),
                             payload_at<std::uint16_t>(p, 0x1004),
                             payload_at<std::uint8_t>(p, 0x1006),
                             payload_at<std::uint32_t>(p, 0x1007),
                             payload_at<std::uint32_t>(p, 0x100b));
  }
}

// cmd 42 (005BB4D0 -> 00507120): edit fade event (0x16) in place.
void __cdecl cmd_042_005bb4d0(std::uint32_t p) {
  auto *ev = reinterpret_cast<std::uint8_t *>(payload_at<std::uint32_t>(p, 8));
  at<std::uint32_t>(ev + 4) = payload_at<std::uint32_t>(p, 0);
  const std::uint8_t bit = (payload_at<std::uint32_t>(p, 4) == 0) ? 1u : 0u;
  ev[8] = static_cast<std::uint8_t>((ev[8] & ~1u) | bit);
  if (rec_event_needs_recompute_00506530(0x16))
    rec_recompute_timeline_00505f10();
  image<std::uint8_t>(0x00b70e55) = 1;
}

// cmd 43 (005BB4F0 -> 00507170): edit camera select event (0x17) in place.
void __cdecl cmd_043_005bb4f0(std::uint32_t p) {
  auto *ev = reinterpret_cast<std::uint8_t *>(payload_at<std::uint32_t>(p, 4));
  ev[4] = payload_at<std::uint8_t>(p, 0);
  if (rec_event_needs_recompute_00506530(0x17))
    rec_recompute_timeline_00505f10();
  image<std::uint8_t>(0x00b70e55) = 1;
}

// cmd 44 (005BB510 -> 005071A0): edit focus car select event (0x18) in place.
void __cdecl cmd_044_005bb510(std::uint32_t p) {
  auto *ev = reinterpret_cast<std::uint8_t *>(payload_at<std::uint32_t>(p, 4));
  ev[4] = payload_at<std::uint8_t>(p, 0);
  if (rec_event_needs_recompute_00506530(0x18))
    rec_recompute_timeline_00505f10();
  image<std::uint8_t>(0x00b70e55) = 1;
}

// cmd 45 (005BB530 -> 005071D0): edit playback rate event (0x19) in place.
void __cdecl cmd_045_005bb530(std::uint32_t p) {
  auto *ev = reinterpret_cast<std::uint8_t *>(payload_at<std::uint32_t>(p, 9));
  const std::uint8_t rate = payload_at<std::uint8_t>(p, 0);
  const std::uint8_t slow = payload_at<std::uint8_t>(p, 4) & 1u;
  ev[8] = static_cast<std::uint8_t>((rate << 1) | slow);
  at<std::uint32_t>(ev + 4) = payload_at<std::uint32_t>(p, 5);
  if (rec_event_needs_recompute_00506530(0x19))
    rec_recompute_timeline_00505f10();
  image<std::uint8_t>(0x00b70e55) = 1;
}

// cmd 46 (005BB550 -> 00507220): edit toggle event (0x1B) in place.
void __cdecl cmd_046_005bb550(std::uint32_t p) {
  auto *ev = reinterpret_cast<std::uint8_t *>(payload_at<std::uint32_t>(p, 5));
  ev[4] = payload_at<std::uint8_t>(p, 1);
  ev[5] = payload_at<std::uint8_t>(p, 0);
  if (rec_event_needs_recompute_00506530(0x1b))
    rec_recompute_timeline_00505f10();
  image<std::uint8_t>(0x00b70e55) = 1;
}

// cmd 47 (005BB570 -> 00507250): edit volume fade event (0x1C) in place.
void __cdecl cmd_047_005bb570(std::uint32_t p) {
  auto *ev = reinterpret_cast<std::uint8_t *>(payload_at<std::uint32_t>(p, 8));
  at<std::uint32_t>(ev + 4) = payload_at<std::uint32_t>(p, 4);
  at<std::uint32_t>(ev + 8) = payload_at<std::uint32_t>(p, 0);
  if (rec_event_needs_recompute_00506530(0x1c))
    rec_recompute_timeline_00505f10();
  image<std::uint8_t>(0x00b70e55) = 1;
}

// cmd 48 (005BB590 -> 00502E10): seek forward to next event of type `p[0]`.
void __cdecl cmd_048_005bb590(std::uint32_t p) {
  const std::uint32_t next_rec = next_controller_record_005019b0(image<std::uint32_t>(0x00b8d60e));
  const std::int32_t next_idx = image<std::int32_t>(0x00b8d612) + 1;
  if (!next_rec)
    return;
  RecEventSearchCtx ctx{next_rec, payload_at<std::int16_t>(p, 0)};
  std::uint32_t found_rec = 0, found_ev = 0;
  std::int32_t found_idx = -1;
  if (rec_scan_records_00504870(&found_rec, &found_idx, &found_ev, next_rec, next_idx, 1,
                                &rec_match_event_type_00502eb0, &ctx, -1)) {
    const bool was_paused = (image<std::uint32_t>(0x00b8d61a) == 0);
    set_recording_mode_00502660(1);
    rec_start_replay_at_00501a80(found_rec, found_idx, 1);
    if (was_paused)
      change_recording_playback_00501fb0(0.0f, 0, 1);
  }
}

// cmd 49 (005BB5B0 -> 00502EE0): seek backward to previous event of type `p[0]`.
void __cdecl cmd_049_005bb5b0(std::uint32_t p) {
  const std::uint32_t prev_rec =
      previous_controller_record_005019f0(image<std::uint32_t>(0x00b8d60e));
  const std::int32_t prev_idx = image<std::int32_t>(0x00b8d612) - 1;
  if (!prev_rec)
    return;
  RecEventSearchCtx ctx{prev_rec, payload_at<std::int16_t>(p, 0)};
  std::uint32_t found_rec = 0, found_ev = 0;
  std::int32_t found_idx = -1;
  if (rec_scan_records_00504870(&found_rec, &found_idx, &found_ev, prev_rec, prev_idx, -1,
                                &rec_match_event_type_00502eb0, &ctx, -1)) {
    const bool was_paused = (image<std::uint32_t>(0x00b8d61a) == 0);
    set_recording_mode_00502660(1);
    rec_start_replay_at_00501a80(found_rec, found_idx, 1);
    if (was_paused)
      change_recording_playback_00501fb0(0.0f, 0, 1);
  }
}

// cmd 3 (005BB100): change_recording_playback_00501fb0(p[0], p[4], 0)
void __cdecl cmd_003_005bb100(std::uint32_t p) {
  change_recording_playback_00501fb0(
      payload_at<float>(p, 0),
      static_cast<int>(payload_at<std::uint8_t>(p, 4)), 0);
}

// cmd 4 (005BB120): replay_slow_005024b0()
void __cdecl cmd_004_005bb120(std::uint32_t) { replay_slow_005024b0(); }

// cmd 5 (005BB130): set_recording_mode_00502660(0)
void __cdecl cmd_005_005bb130(std::uint32_t) { set_recording_mode_00502660(0); }

// cmds 6..13, 16..17 (005BB140..005BB1F0): Server replay playback controls.
void __cdecl cmd_006_005bb140(std::uint32_t) { replay_accelerate_forward_00502560(); }
void __cdecl cmd_007_005bb150(std::uint32_t) { replay_accelerate_reverse_005025e0(); }
void __cdecl cmd_008_005bb160(std::uint32_t) { replay_step_forward_00502380(); }
void __cdecl cmd_009_005bb170(std::uint32_t) { replay_step_reverse_00502410(); }
void __cdecl cmd_010_005bb180(std::uint32_t) { replay_seek_start_00502730(); }
void __cdecl cmd_011_005bb190(std::uint32_t) { replay_seek_end_00502790(); }
void __cdecl cmd_012_005bb1a0(std::uint32_t) { replay_seek_next_lap_00502810(); }
void __cdecl cmd_013_005bb1b0(std::uint32_t) { replay_seek_prev_lap_00502860(); }
void __cdecl cmd_016_005bb1e0(std::uint32_t) { replay_seek_next_event_00504a50(); }
void __cdecl cmd_017_005bb1f0(std::uint32_t) { replay_seek_prev_event_00504a70(); }

// cmd 21 (005BB240 -> 005018E0): set replay bookmark from active replay cursor.
void __cdecl cmd_021_005bb240(std::uint32_t) {
  if (image<std::uint32_t>(0x00b8d606) != 0 && recording_playing_00501f70()) {
    const auto cursor = image<std::uint32_t>(0x00b8d60e);
    image<std::uint8_t>(0x00b8d624) = 0;
    image<std::uint32_t>(0x00b8d625) = cursor;
  }
}

// cmd 22 (005BB250 -> 00501910): clear replay bookmark.
void __cdecl cmd_022_005bb250(std::uint32_t) {
  image<std::uint32_t>(0x00b8d625) = 0;
  image<std::uint8_t>(0x00b8d624) = 0;
}

// cmd 57 (005BA980): submit transfer kind 4 (0xAF bytes).
void __cdecl cmd_057_005ba980(std::uint32_t p) {
  submit_context_transfer_005c33c0(background_context(), 4, 0xaf,
                                   reinterpret_cast<const void *>(p));
}

// cmd 58 (005BA9A0): close primary background network context.
void __cdecl cmd_058_005ba9a0(std::uint32_t) {
  close_primary_context_005c2420(background_context());
}

// cmd 60 (005BAA30): close discovery sockets if enabled and open.
void __cdecl cmd_060_005baa30(std::uint32_t) {
  if (discovery_enabled_005cc2c0() && discovery_socket_count_005cc2f0() > 0)
    close_discovery_sockets_005cc410();
}

// cmd 61 (005BAA50): reset input profile bindings.
void __cdecl cmd_061_005baa50(std::uint32_t) {
  reset_input_profile_bindings_0057a010();
}

// cmd 63 (005BAA80): clear invalid input axis bindings.
void __cdecl cmd_063_005baa80(std::uint32_t) {
  clear_invalid_input_axis_bindings_0057a250();
}

// cmd 64 (005BAA90): clear input profile filters by mask difference.
void __cdecl cmd_064_005baa90(std::uint32_t p) {
  const auto a = payload_at<std::uint32_t>(p, 0);
  const auto b = payload_at<std::uint32_t>(p, 4);
  if (const auto diff = (~b) & a)
    clear_input_profile_filters_0057a6a0(diff);
}

// cmd 67 (005BAB30 -> 0054FDA0): store force feedback gain word [0x0074BA0C].
void __cdecl cmd_067_005bab30(std::uint32_t p) {
  image<std::uint32_t>(0x0074ba0c) = payload_at<std::uint32_t>(p);
}

// cmd 68 (005BAB40 -> 0054FDE0): store damping scalar [0x00BF5F94].
void __cdecl cmd_068_005bab40(std::uint32_t p) {
  image<std::uint32_t>(0x00bf5f94) = payload_at<std::uint32_t>(p);
}

// cmd 69 (005BAB50 -> 0054FDC0): store latency scalar [0x00BF5F90].
void __cdecl cmd_069_005bab50(std::uint32_t p) {
  image<std::uint32_t>(0x00bf5f90) = payload_at<std::uint32_t>(p);
}

// cmd 70 (005BAB60 -> 0054FE50): set steering mode [0x0074B9DC] and default threshold.
void __cdecl cmd_070_005bab60(std::uint32_t p) {
  const auto v = payload_at<std::uint32_t>(p);
  if (v == 0)
    image<std::uint32_t>(0x0074b9e8) = 0x3df5c28fu;
  image<std::uint32_t>(0x0074b9dc) = v;
}

// cmd 71 (005BAB70 -> 0054FE90): set control assist mode [0x00BF5F7C] (0..2).
void __cdecl cmd_071_005bab70(std::uint32_t p) {
  const auto v = payload_at<std::uint32_t>(p);
  if (v <= 2u)
    image<std::uint32_t>(0x00bf5f7c) = v;
  if (image<std::uint32_t>(0x0074b9dc) == 0)
    image<std::uint32_t>(0x0074b9e8) = 0x3df5c28fu;
}

// cmd 72 (005BAB80 -> 0054FE00): clamp steering linearity float to [0.0f, 1.0f] -> [0x00BF5F70].
void __cdecl cmd_072_005bab80(std::uint32_t p) {
  float v = payload_at<float>(p);
  if (v <= 0.0f)
    v = 0.0f;
  else if (v > 1.0f)
    v = 1.0f;
  image<float>(0x00bf5f70) = v;
}

// cmds 73..75 (005BAB90/B0/D0 -> 0054FBD0): scale axis deadzone pct * 0.01f (<=0 -> 1.0f).
template <std::uint32_t Axis>
void __cdecl cmd_axis_scale(std::uint32_t p) {
  float v = payload_at<float>(p) * 0.01f;
  if (v <= 0.0f)
    v = 1.0f;
  image<float>(0x0074b9f8u + Axis * 4u) = v;
}

// cmd 76 (005BABF0 -> 0054FC20): store byte [0x0074BA08].
void __cdecl cmd_076_005babf0(std::uint32_t p) {
  image<std::uint8_t>(0x0074ba08) = payload_at<std::uint8_t>(p);
}

// cmd 77 (005BAC00 -> 0057A030): store byte [0x00D3A09C].
void __cdecl cmd_077_005bac00(std::uint32_t p) {
  image<std::uint8_t>(0x00d3a09c) = payload_at<std::uint8_t>(p);
}

// cmd 78 (005BAC10 -> 0054FC30): store byte [0x00BF5F74].
void __cdecl cmd_078_005bac10(std::uint32_t p) {
  image<std::uint8_t>(0x00bf5f74) = payload_at<std::uint8_t>(p);
}

// cmd 79 (005BAC20 -> 0054FC80): store byte [0x00BF5F75].
void __cdecl cmd_079_005bac20(std::uint32_t p) {
  image<std::uint8_t>(0x00bf5f75) = payload_at<std::uint8_t>(p);
}

// cmd 80 (005BAC30 -> 0054FCD0): store byte [0x00BF5F76].
void __cdecl cmd_080_005bac30(std::uint32_t p) {
  image<std::uint8_t>(0x00bf5f76) = payload_at<std::uint8_t>(p);
}

// cmd 81 (005BAC40 -> 0054FD20): store byte * 0.01f -> float [0x00BF5F78].
void __cdecl cmd_081_005bac40(std::uint32_t p) {
  image<float>(0x00bf5f78) =
      static_cast<float>(payload_at<std::uint8_t>(p)) * 0.01f;
}

// cmds 84/85/108 (005BAC90/A0/E50): invoke background_recorder_00538630() vtable slot 14/15/13.
template <unsigned Slot>
void __cdecl cmd_recorder_vslot(std::uint32_t) {
  auto *const rec = background_recorder_00538630();
  using Method = void(__thiscall *)(void *);
  (*reinterpret_cast<const Method *volatile *>(rec))[Slot](rec);
}

// cmd 88 (005BACD0): submit transfer kind 0x42 (0xAD bytes).
void __cdecl cmd_088_005bacd0(std::uint32_t p) {
  submit_context_transfer_005c33c0(background_context(), 0x42, 0xad,
                                   reinterpret_cast<const void *>(p));
}

// cmd 90 (005BAD30): submit transfer kind 6 (4 bytes).
void __cdecl cmd_090_005bad30(std::uint32_t p) {
  submit_context_transfer_005c33c0(background_context(), 6, 4,
                                   reinterpret_cast<const void *>(p));
}

// cmd 91 (005BAD50): submit transfer kind 0x0E (4 bytes).
void __cdecl cmd_091_005bad50(std::uint32_t p) {
  submit_context_transfer_005c33c0(background_context(), 0x0e, 4,
                                   reinterpret_cast<const void *>(p));
}

// cmds 92/93/94/96 (005BAD70/BBB40/BBB60/BBBC0): submit empty transfer kind 1/7/8/0xA.
template <std::uint8_t Kind>
void __cdecl cmd_empty_transfer(std::uint32_t) {
  submit_context_transfer_005c33c0(background_context(), Kind, 0, nullptr);
}

// cmd 95 (005BBB80): submit empty transfer kind 9 and deactivate recording if in subphase 3.
void __cdecl cmd_095_005bbb80(std::uint32_t) {
  if (game_background_subphase_0055a0d0() == 1)
    return;
  if (submit_context_transfer_005c33c0(background_context(), 9, 0, nullptr) &&
      game_background_subphase_0055a0d0() == 3) {
    deactivate_recording_session_005bae00();
  }
}

// cmd 99 (005BAE90): submit transfer kind 0x0D (0x60 bytes).
void __cdecl cmd_099_005bae90(std::uint32_t p) {
  submit_context_transfer_005c33c0(background_context(), 0x0d, 0x60,
                                   reinterpret_cast<const void *>(p));
}

// cmd 100 (005BAEB0): submit transfer kind 2 (0x4D bytes).
void __cdecl cmd_100_005baeb0(std::uint32_t p) {
  submit_context_transfer_005c33c0(background_context(), 2, 0x4d,
                                   reinterpret_cast<const void *>(p));
}

// cmd 101 (005BAED0): submit transfer kind 5 (0x9C bytes).
void __cdecl cmd_101_005baed0(std::uint32_t p) {
  submit_context_transfer_005c33c0(background_context(), 5, 0x9c,
                                   reinterpret_cast<const void *>(p));
}

// cmds 102/103 (005BAEF0/005BAF10): invoke telemetry dispatch [0x0074CB60] with kind 1 or 3.
template <std::uint32_t Kind>
void __cdecl cmd_telemetry_dispatch(std::uint32_t p) {
  using Dispatch = void(__cdecl *)(std::uint32_t, std::uint32_t);
  if (auto fn = image<Dispatch>(0x0074cb60))
    fn(Kind, p);
}

// cmd 105 (005BB040): submit chat/vote transfer kind 0x41 if socket context is active.
void __cdecl cmd_105_005bb040(std::uint32_t p) {
  auto *const ctx = background_context();
  if (!is_socket_context_005c2800(ctx))
    return;
  const auto *const text = reinterpret_cast<const char *>(p + 4u);
  const auto size = static_cast<std::uint32_t>(std::strlen(text)) + 5u;
  submit_context_transfer_005c33c0(ctx, 0x41, size,
                                   reinterpret_cast<const void *>(p));
}

// cmd 106 (005BAD90): transition to subphase 3 and stop recording when subphase == 0.
void __cdecl cmd_106_005bad90(std::uint32_t) {
  if (game_background_subphase_0055a0d0() != 0)
    return;
  set_game_background_request_0055a0c0(3);
  set_recording_mode_00502660(1);
  stop_recording_00501640();
}

// cmd 107 (005BAE00): deactivate active recording session.
void __cdecl cmd_107_005bae00(std::uint32_t) {
  deactivate_recording_session_005bae00();
}

// cmd 109 (005BAE60 -> 005B5450): toggle flag [0x00751320] and clear if zero.
void __cdecl cmd_109_005bae60(std::uint32_t p) {
  const std::uint8_t flag =
      p ? static_cast<std::uint8_t>((payload_at<std::uint32_t>(p) >> 8) & 1u)
        : 0u;
  image<std::uint8_t>(0x00751320) = flag;
  if (flag == 0)
    stage_provider_005b5410();
}

// --- Statically recovered non-recording command thunks (cmds 50..110) ---

// server.exe 00411570 / 00411630: cycle camera mode forward/backward.
std::uint32_t next_camera_mode_00411570(std::uint32_t current) {
  static constexpr std::uint32_t kNext[21] = {
      6, 19, 19, 19, 19, 7, 8, 13, 19, 11, 15, 19, 10, 16, 14, 19, 18, 1, 20, 21, 17};
  const std::uint32_t idx = current - 1u;
  return idx <= 20u ? kNext[idx] : 19u;
}
std::uint32_t prev_camera_mode_00411630(std::uint32_t current) {
  static constexpr std::uint32_t kPrev[21] = {
      18, 19, 19, 19, 19, 1, 6, 7, 19, 13, 10, 19, 8, 15, 11, 14, 21, 17, 16, 19, 20};
  const std::uint32_t idx = current - 1u;
  return idx <= 20u ? kPrev[idx] : 19u;
}

// cmd 50 (005BB5D0): set active or replay camera mode.
void __cdecl cmd_050_005bb5d0(std::uint32_t p) {
  (void)game_background_phase_0055a0b0();
  const auto mode = payload_at<std::uint32_t>(p, 0);
  if (recording_playing_00501f70()) {
    set_recording_transition_00568820(replay_model_transition_00502f80(),
                                      nullptr, mode, 0u, 0.2f);
  } else {
    set_recording_transition_00568820(active_model_transition_0055a120(),
                                      nullptr, mode, 0u, 0.0f);
  }
}

// cmd 51 (005BB620): advance to next camera mode.
void __cdecl cmd_051_005bb620(std::uint32_t) {
  (void)game_background_phase_0055a0b0();
  if (recording_playing_00501f70()) {
    auto *const tr = replay_model_transition_00502f80();
    const auto cur = at<std::uint32_t>(static_cast<std::uint8_t *>(tr) + 4);
    set_recording_transition_00568820(tr, nullptr, next_camera_mode_00411570(cur),
                                      0u, 0.2f);
  } else {
    auto *const tr = active_model_transition_0055a120();
    const auto cur = at<std::uint32_t>(static_cast<std::uint8_t *>(tr) + 4);
    set_recording_transition_00568820(tr, nullptr, next_camera_mode_00411570(cur),
                                      0u, 0.0f);
  }
}

// cmd 52 (005BB680): step to previous camera mode.
void __cdecl cmd_052_005bb680(std::uint32_t) {
  (void)game_background_phase_0055a0b0();
  if (recording_playing_00501f70()) {
    auto *const tr = replay_model_transition_00502f80();
    const auto cur = at<std::uint32_t>(static_cast<std::uint8_t *>(tr) + 4);
    set_recording_transition_00568820(tr, nullptr, prev_camera_mode_00411630(cur),
                                      0u, 0.2f);
  } else {
    auto *const tr = active_model_transition_0055a120();
    const auto cur = at<std::uint32_t>(static_cast<std::uint8_t *>(tr) + 4);
    set_recording_transition_00568820(tr, nullptr, prev_camera_mode_00411630(cur),
                                      0u, 0.0f);
  }
}

// cmd 53 (005BB6E0): focus camera on specific car index (-1 clears focus).
void __cdecl cmd_053_005bb6e0(std::uint32_t p) {
  (void)game_background_phase_0055a0b0();
  const auto car_idx = payload_at<std::int32_t>(p, 0);
  if (recording_playing_00501f70()) {
    const std::uint32_t target =
        (car_idx == -1) ? 0u : recording_model_at_005a9e70(static_cast<std::uint32_t>(car_idx));
    auto *const tr = static_cast<RecordingTransition *>(replay_model_transition_00502f80());
    const auto mode = at<std::uint32_t>(reinterpret_cast<std::uint8_t *>(tr) + 4);
    tr->set_00568930(mode, 0u, 0.0f, target);
  } else {
    const std::uint32_t target =
        (car_idx == -1)
            ? 0u
            : static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                  model_render_record_00562a80(static_cast<std::uint32_t>(car_idx))));
    auto *const tr = static_cast<RecordingTransition *>(active_model_transition_0055a120());
    const auto mode = at<std::uint32_t>(reinterpret_cast<std::uint8_t *>(tr) + 4);
    tr->set_00568930(mode, 0u, 0.0f, target);
  }
}

// server.exe 00566500 / 00566530 / 005AA130 / 005AA160: active BGCar/SVCar iterators.
bool next_active_car_slot(std::uint8_t *&cursor, std::uint32_t base_va,
                          std::uint32_t end_va) {
  for (;;) {
    if (!cursor) {
      cursor = cell(base_va);
    } else {
      cursor += 0x15b8u;
      if (cursor >= cell(end_va)) {
        cursor = nullptr;
        return false;
      }
    }
    if (at<std::uint8_t>(cursor + 0x59a) != 0)
      return true;
  }
}

// cmds 54/55 (005BB760/005BB950): cycle focused camera car forward (+4) or backward (+8).
template <std::uint32_t LinkOffset>
void __cdecl cmd_cycle_camera_target(std::uint32_t) {
  (void)game_background_phase_0055a0b0();
  const bool in_replay = recording_playing_00501f70();
  auto *const tr = static_cast<RecordingTransition *>(
      in_replay ? replay_model_transition_00502f80()
                : active_model_transition_0055a120());
  auto *const tr_bytes = reinterpret_cast<std::uint8_t *>(tr);
  auto *const cur_car = at<std::uint8_t *>(tr_bytes + 0x0c);
  if (cur_car && at<std::uint8_t *>(cur_car + 4) != nullptr) {
    auto *const link = at<std::uint8_t *>(cur_car + LinkOffset);
    const std::uint32_t next_target =
        link ? static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(link - 4))
             : 0u;
    const auto mode = at<std::uint32_t>(tr_bytes + 4);
    tr->set_00568930(mode, 0u, 0.0f, next_target);
    return;
  }
  std::uint32_t idx = selected_model_index_0055a610();
  auto *const sel = in_replay
                        ? reinterpret_cast<std::uint8_t *>(
                              static_cast<std::uintptr_t>(recording_model_at_005a9e70(idx)))
                        : static_cast<std::uint8_t *>(model_render_record_00562a80(idx));
  if (!sel || at<std::uint8_t *>(sel + 4) == nullptr) {
    std::uint8_t *it = nullptr;
    const std::uint32_t base_va = in_replay ? 0x00e0b2a8u : 0x00c110a0u;
    const std::uint32_t end_va = in_replay ? 0x00e4c528u : 0x00c52320u;
    while (next_active_car_slot(it, base_va, end_va)) {
      if (at<std::uint8_t *>(it + 4) != nullptr) {
        idx = at<std::uint32_t>(it + 0x5b2);
        break;
      }
    }
  }
  const std::uint32_t target =
      in_replay ? recording_model_at_005a9e70(idx)
                : static_cast<std::uint32_t>(
                      reinterpret_cast<std::uintptr_t>(model_render_record_00562a80(idx)));
  const auto mode = at<std::uint32_t>(tr_bytes + 4);
  tr->set_00568930(mode, 0u, 0.0f, target);
}

// server.exe 005C3270: enqueue extended context transfer (with explicit kind & flags).
std::uint32_t submit_context_transfer_ex_005c3270(std::uint8_t *context,
                                                  std::uint8_t kind,
                                                  std::uint32_t size,
                                                  const void *data,
                                                  std::uint32_t flags) {
  auto *const ring = context + 0xb6;
  if (::ringbufAvail(ring) <= 0)
    return 0;
  auto *const slot = static_cast<std::uint8_t *>(::ringbufHead(ring));
  if (!slot)
    return 0;
  at<std::uint32_t>(slot + 0x00) = size;
  at<std::uint32_t>(slot + 0x04) = 0;
  at<std::uint32_t>(slot + 0x08) = 0;
  at<std::uint32_t>(slot + 0x0c) = 0;
  at<std::uint32_t>(slot + 0x10) = 0;
  at<const void *>(slot + 0x14) = data;
  at<std::uint32_t>(slot + 0x18) = flags;
  at<std::uint32_t>(slot + 0x1c) = interrupt_count_005f77e0();
  at<std::uint8_t>(slot + 0x20) = 0;
  at<std::uint8_t>(slot + 0x21) = kind;
  const std::uint8_t seq = static_cast<std::uint8_t>(at<std::uint8_t>(context + 0x5de) + 1u);
  at<std::uint8_t>(context + 0x5de) = seq;
  at<std::uint8_t>(slot + 0x22) = seq;
  at<std::uint8_t>(slot + 0x23) = 0;
  if (at<std::int32_t>(context + 0x2a) <= 0)
    at<std::int32_t>(context + 0x2a) = 1;
  ::ringbufAdvanceHead(ring, 1);
  return 1;
}

// server.exe 00562C10 + 005A9E50 + 0055A740: reset background/replay car arrays and session state.
void reset_background_session_arrays_00562c10() {
  for (std::uint32_t i = 0; i < 48u; ++i) {
    auto *const car = cell(0x00c1164eu + i * 0x15b8u);
    at<std::uint8_t>(car - 0x14) = 0;
    at<std::uint32_t>(car) = 0;
    at<std::uint32_t>(car + 4) = i;
    std::memset(car + 0xc4d, 0, 0x20);
    for (std::uint32_t w = 0; w < 4u; ++w) {
      at<std::uint32_t>(car + 0xc6d + w * 4u) = 0x3f800000u;
      at<std::uint32_t>(car + 0xc7d + w * 4u) = 0u;
    }
  }
  const float rate = static_cast<float>(task_get_rate_005f7760());
  image<float>(0x00c07814) = rate;
  image<float>(0x00c07810) = (rate != 0.0f) ? (1.0f / rate) : 0.0f;
  for (std::uint32_t i = 0; i < 48u; ++i) {
    auto *const slot = cell(0x00c07a88u + i * 0x32cu);
    reset_model_aux_0059f5a0(slot - 0x270);
    at<std::uint32_t>(slot) = i;
    at<std::uint32_t>(slot + 0xb8) = 0x1388u;
  }
  // 005A9E50: reset replay car slots.
  for (std::uint32_t i = 0; i < 48u; ++i) {
    auto *const rcar = cell(0x00e0b856u + i * 0x15b8u);
    at<std::uint8_t>(rcar - 0x14) = 0;
    at<std::uint32_t>(rcar) = 0;
    at<std::uint32_t>(rcar + 4) = i;
  }
  // 0055A740: zero 0x6D dwords at 0x00C05DAE.
  std::memset(cell(0x00c05dae), 0, 0x6du * 4u);
}

// cmd 56 (005BA8C0): connect background network client context.
void __cdecl cmd_056_005ba8c0(std::uint32_t p) {
  const auto *const req = reinterpret_cast<const std::uint8_t *>(p);
  // 0055A5E0: copy 0xE6 bytes (0x39 dwords + 1 word) from req + 0x98 to 0x00C058B0.
  std::memcpy(cell(0x00c058b0), req + 0x98, 0xe6);
  void *transport = nullptr;
  const auto kind = at<std::uint32_t>(const_cast<std::uint8_t *>(req));
  int ok = 0;
  if (kind == 1u)
    ok = create_loopback_client_005cea70(&transport);
  if (!ok || !transport)
    return;
  // 005C2370: allocate primary client context slot 0x00F0C708 if unused.
  if (image<std::uint8_t>(0x00f0c708) != 0) {
    release_client_transport_005c3060(transport);
    return;
  }
  auto *const ctx = cell(0x00f0c708);
  initialize_context_record_005c2120(ctx);
  image<std::uint8_t>(0x00f0c708) = 1;
  set_context_state_005c2f90(ctx, 0u);
  image<std::uint8_t *>(0x00c07204) = ctx;
  ::ringbufInit(cell(0x00f0c78e), 0x200, 1, cell(0x00f3f748));

  initialize_background_driver_rows_00573b10();
  reset_background_session_arrays_00562c10();

  using RateFn = float(__cdecl *)(void *);
  auto *const vt = at<void *const *>(static_cast<std::uint8_t *>(transport) + 4);
  const float r0 = vt && vt[0] ? reinterpret_cast<RateFn>(vt[0])(transport) : 0.0f;
  const float r1 = vt && vt[1] ? reinterpret_cast<RateFn>(vt[1])(transport) : 0.0f;
  // 005C23E0: attach socket, reset task rate adjust, report status 0x401.
  attach_context_socket_005c2560(ctx, r0, r1, transport);
  reset_task_rate_adjust_005f75f0();
  report_context_status_005c2c00(ctx, 0x401, nullptr);
  set_game_background_phase_0055a000(2);

  // 0061EF30 / 00625DE0: WON/Sierra lobby notification or background subphase 2.
  const bool won_ready = (image<std::int32_t>(0x00f9bde4) == 2);
  if (won_ready && context_mode_005c2830(ctx) != 1) {
    const auto seq = image<std::int32_t>(0x00f77688) + 1;
    image<std::int32_t>(0x00f77688) = seq;
    image<std::int32_t>(0x00f771e0) = seq;
  } else {
    set_game_background_request_0055a0c0(2);
  }
}

// cmd 59 (005BA9B0): refresh discovery sockets across all IPv4 and IPX adapters.
void __cdecl cmd_059_005ba9b0(std::uint32_t) {
  if (!discovery_enabled_005cc2c0())
    return;
  close_discovery_sockets_005cc410();
  const auto ipv4_count =
      (image<std::uint8_t>(0x00f5333c) && image<std::uint8_t>(0x00f5333d))
          ? image<std::int32_t>(0x00f53340)
          : 0;
  for (std::int32_t i = 0; i < ipv4_count; ++i) {
    const std::uint32_t addr = image<std::uint32_t>(0x00f47500u + static_cast<std::uint32_t>(i) * 281u);
    add_discovery_ipv4_005cc300(&addr);
  }
  const auto ipx_count =
      (image<std::uint8_t>(0x00f5333c) && image<std::uint8_t>(0x00f53344))
          ? image<std::int32_t>(0x00f53348)
          : 0;
  for (std::int32_t i = 0; i < ipx_count; ++i) {
    std::uint8_t ipx[10];
    std::memcpy(ipx, cell(0x00f47c08u + static_cast<std::uint32_t>(i) * 299u), 10);
    add_discovery_ipx_005cc380(ipx);
  }
}

// cmd 62 (005BAA60): begin input binding capture.
void __cdecl cmd_062_005baa60(std::uint32_t p) {
  begin_input_binding_capture_0057a380(payload_at<int>(p, 0),
                                       payload_at<int>(p, 4));
}

// server.exe 005CFC50: publish active keyboard scan-code filter list at 0x00F5B9F8.
void publish_input_key_filters_005cfc50(std::int32_t count, const std::uint32_t *keys) {
  if (count > 0 && keys)
    std::memcpy(cell(0x00f5b9f8), keys, static_cast<std::size_t>(count) * 4u);
  image<std::uint32_t>(0x00f5b9f8u + static_cast<std::uint32_t>(count) * 4u) = 0u;
}

// server.exe 0057C2A0: rebuild active keyboard binding filter table.
void rebuild_input_key_filters_0057c2a0() {
  std::uint32_t keys[215];
  std::int32_t count = 0;
  const std::uint32_t mask = image<std::uint32_t>(0x00d3a098);
  for (std::int32_t i = 0; i < 0xd7; ++i) {
    auto *const row = cell(0x00d36d28u + static_cast<std::uint32_t>(i) * 0x1du);
    if (at<std::uint32_t>(row + 0x10) != 4u)
      continue;
    if ((at<std::uint32_t>(row + 0x08) & mask) == 0u)
      continue;
    const std::uint32_t key = at<std::uint32_t>(row + 0x14);
    bool dup = false;
    for (std::int32_t j = 0; j < count; ++j) {
      if (keys[j] == key) {
        dup = true;
        break;
      }
    }
    if (!dup && count < 215)
      keys[count++] = key;
  }
  publish_input_key_filters_005cfc50(count, keys);
}

// server.exe 0057BF20: find conflicting input binding row starting at index `start`.
bool find_conflicting_binding_0057bf20(std::int32_t *out_idx, std::int32_t start,
                                       const std::uint8_t *target) {
  for (std::int32_t i = start; i < 0xd7; ++i) {
    auto *const row = cell(0x00d36d28u + static_cast<std::uint32_t>(i) * 0x1du);
    if (row == target)
      continue;
    if ((at<std::uint32_t>(row + 0x08) & at<std::uint32_t>(const_cast<std::uint8_t *>(target) + 0x08)) == 0u)
      continue;
    const auto kind = at<std::uint32_t>(row + 0x10);
    if (kind != at<std::uint32_t>(const_cast<std::uint8_t *>(target) + 0x10))
      continue;
    if (kind == 1u &&
        at<std::uint32_t>(row + 0x14) == at<std::uint32_t>(const_cast<std::uint8_t *>(target) + 0x14) &&
        at<std::uint8_t>(row + 0x1c) == at<std::uint8_t>(const_cast<std::uint8_t *>(target) + 0x1c)) {
      *out_idx = i;
      return true;
    }
    if ((kind == 2u || kind == 4u) &&
        at<std::uint32_t>(row + 0x14) == at<std::uint32_t>(const_cast<std::uint8_t *>(target) + 0x14) &&
        at<std::uint32_t>(row + 0x18) == at<std::uint32_t>(const_cast<std::uint8_t *>(target) + 0x18)) {
      *out_idx = i;
      return true;
    }
  }
  return false;
}

// cmd 65 (005BAAC0): apply batch input binding mask updates (0057C0E0 + 0057A2F0 + 0057A250).
void __cdecl cmd_065_005baac0(std::uint32_t p) {
  const auto count = payload_at<std::int32_t>(p, 0);
  for (std::int32_t i = 0; i < count; ++i) {
    const auto idx = payload_at<std::uint32_t>(p, 4u + static_cast<std::uint32_t>(i) * 8u);
    const auto mask = payload_at<std::uint32_t>(p, 8u + static_cast<std::uint32_t>(i) * 8u);
    image<std::uint8_t>(0x00d3a095) = 1;
    image<std::uint32_t>(0x00d36d30u + idx * 0x1du) = mask;
    rebuild_input_key_filters_0057c2a0();
  }
  for (std::int32_t i = 0; i < count; ++i) {
    const auto idx = payload_at<std::uint32_t>(p, 4u + static_cast<std::uint32_t>(i) * 8u);
    const auto mask = payload_at<std::uint32_t>(p, 8u + static_cast<std::uint32_t>(i) * 8u);
    if (mask == 0u)
      continue;
    auto *const target = cell(0x00d36d28u + idx * 0x1du);
    std::int32_t cur = 0;
    while (cur < 0xd7 && find_conflicting_binding_0057bf20(&cur, cur, target)) {
      auto *const other = cell(0x00d36d28u + static_cast<std::uint32_t>(cur) * 0x1du);
      if (at<std::uint32_t>(other + 0x0c) != 0u) {
        image<std::uint8_t>(0x00d3a095) = 1;
        at<std::uint32_t>(other + 0x10) = 0u;
        rebuild_input_key_filters_0057c2a0();
      } else if (at<std::uint32_t>(target + 0x0c) != 0u) {
        image<std::uint8_t>(0x00d3a095) = 1;
        at<std::uint32_t>(target + 0x10) = 0u;
        rebuild_input_key_filters_0057c2a0();
        break;
      } else {
        ++cur;
      }
    }
  }
  clear_invalid_input_axis_bindings_0057a250();
}

// cmd 82 (005BAC60 -> 00559350): copy active car setup (0xEFD bytes) to 0x00C04630.
void __cdecl cmd_082_005bac60(std::uint32_t p) {
  auto *const src = reinterpret_cast<std::uint8_t *>(p);
  if (at<std::uint8_t>(src + 0xefd) == 0)
    return;
  auto *const dst = cell(0x00c04630);
  if (src != dst)
    std::memcpy(dst, src, 0xefdu);
  if (phase_four_controls_ready_00551390())
    initialize_session_packets_00551310();
  initialize_selected_double_00550770();
}

// server.exe 00550220: compute lateral track offset for spawn at longitudinal position `s`.
float track_spawn_lateral_offset_00550220(float s) {
  auto *const table = image<std::uint8_t **>(0x007483e0);
  if (!table || !table[0] || !table[1] || !table[2])
    return 0.0f;
  const auto idx = static_cast<std::int32_t>(s * image<float>(0x00bf5e68));
  const float left_d = at<float>(table[1] + idx * 28 + 0x14);
  const float right_d = at<float>(table[2] + idx * 28 + 0x14);
  const float center_d = at<float>(table[0] + idx * 28 + 0x14);
  constexpr float kMargin = 3.0f;
  return (right_d - center_d > center_d - left_d) ? (right_d - kMargin)
                                                  : (left_d + kMargin);
}

// cmd 83 (005BAC80 -> 005502F0): reset player car to track in subphase 3.
void __cdecl cmd_083_005bac80(std::uint32_t) {
  if (game_background_subphase_0055a0d0() != 3)
    return;
  const auto sel = selected_model_index_0055a610();
  auto *const car = static_cast<std::uint8_t *>(model_render_record_00562a80(sel));
  if (!car || at<std::uint32_t>(car + 4) == 0u)
    return;
  stop_recording_00501640();
  stage_provider_00562b90(car, 1u);
  initialize_selected_double_00550770();
  prepare_phase_four_setup_00550750();
  reset_recorded_banks_00550de0();
  auto *const pos = at<std::uint8_t *>(car + 0x5ae);
  const float s = pos ? at<float>(pos + 0x3c) : 0.0f;
  const float d = track_spawn_lateral_offset_00550220(s);
  std::uint32_t s_bits = 0, d_bits = 0;
  std::memcpy(&s_bits, &s, 4);
  std::memcpy(&d_bits, &d, 4);
  apply_recorder_spawn_00550e00(s_bits, d_bits, 0u);
  using Hook = void(__cdecl *)();
  if (auto fn = image<Hook>(0x00bf5434))
    fn();
}

// server.exe 00557890..00557950: setup parameter bounds & quantized value on 0x00C04630.
float setup_param_min_f_00557890(std::uint32_t idx) {
  auto *const desc = image<std::uint8_t *>(0x00c041c2u + idx * 6u);
  return desc ? at<float>(desc + 2) : 0.0f;
}
std::int32_t setup_param_min_i_005578b0(std::uint32_t idx) {
  auto *const desc = image<std::uint8_t *>(0x00c041c2u + idx * 6u);
  return desc ? at<std::int32_t>(desc + 2) : 0;
}
float setup_param_max_f_005578d0(std::uint32_t idx) {
  auto *const desc = image<std::uint8_t *>(0x00c041c2u + idx * 6u);
  return desc ? at<float>(desc + 6) : 0.0f;
}
std::int32_t setup_param_max_i_005578f0(std::uint32_t idx) {
  auto *const desc = image<std::uint8_t *>(0x00c041c2u + idx * 6u);
  return desc ? at<std::int32_t>(desc + 6) : 0;
}
float setup_param_val_f_00557950(std::uint32_t idx) {
  return image<float>(0x00c04630u + idx * 4u);
}

// server.exe 00522FC0 / 00523030: toggle left/right tire change request on pit state.
void pit_set_left_tires_00522fc0(std::uint8_t *pit, bool enable, bool force) {
  if (at<std::uint8_t>(pit + 0xfc) == 0 && !force)
    return;
  const std::uint8_t v = enable ? 1u : 0u;
  at<std::uint8_t>(pit + 0xd2) = v;
  at<std::uint8_t>(pit + (at<std::uint8_t>(pit + 0xfe) ? 0xd4 : 0xd5)) = v;
  if (at<std::uint8_t>(pit + 0x8d) != 0 && !enable) {
    at<float>(pit + 0xda) = setup_param_val_f_00557950(0);
    at<float>(pit + 0xe2) = setup_param_val_f_00557950(2);
  }
}
void pit_set_right_tires_00523030(std::uint8_t *pit, bool enable, bool force) {
  if (at<std::uint8_t>(pit + 0xfc) == 0 && !force)
    return;
  const std::uint8_t v = enable ? 1u : 0u;
  at<std::uint8_t>(pit + 0xd3) = v;
  at<std::uint8_t>(pit + (at<std::uint8_t>(pit + 0xfe) ? 0xd5 : 0xd4)) = v;
  if (at<std::uint8_t>(pit + 0x8d) != 0 && !enable) {
    at<float>(pit + 0xde) = setup_param_val_f_00557950(1);
    at<float>(pit + 0xe6) = setup_param_val_f_00557950(3);
  }
}

// cmd 86 (005BACB0 -> 00525640 -> 005232E0): apply pit-stop adjustment command on 0x00BD01A0.
void __cdecl cmd_086_005bacb0(std::uint32_t p) {
  auto *const pit = cell(0x00bd01a0);
  const auto *const cfg = at<std::uint8_t>(pit + 0x8d)
                              ? background_configuration_0055a190()
                              : race_configuration_00544700();
  const auto op = payload_at<std::int32_t>(p, 0);
  if ((cfg[0x64] & 1u) != 0 && op >= 2 && op <= 5)
    return;
  switch (op) {
  case 0:
    pit_set_left_tires_00522fc0(pit, payload_at<std::uint32_t>(p, 4) != 0, false);
    pit_set_right_tires_00523030(pit, payload_at<std::uint32_t>(p, 8) != 0, false);
    break;
  case 1:
    if (at<std::uint8_t>(pit + 0xfc) != 0)
      at<std::uint32_t>(pit + 0xd6) = payload_at<std::uint32_t>(p, 4);
    break;
  case 2:
    if (at<std::uint8_t>(pit + 0xfc) != 0) {
      const auto wheel = payload_at<std::uint32_t>(p, 4);
      float psi = payload_at<float>(p, 8);
      const float lo = setup_param_min_f_00557890(0);
      const float hi = setup_param_max_f_005578d0(0);
      if (psi < lo) psi = lo;
      if (psi > hi) psi = hi;
      at<float>(pit + 0xda + wheel * 4u) = psi;
      if (psi != setup_param_val_f_00557950(wheel)) {
        if (wheel == 0u || wheel == 2u)
          pit_set_left_tires_00522fc0(pit, true, false);
        else
          pit_set_right_tires_00523030(pit, true, false);
      }
    }
    break;
  case 3:
    if (at<std::uint8_t>(pit + 0xfd) != 0) {
      auto v = payload_at<std::int32_t>(p, 4);
      const auto lo = setup_param_min_i_005578b0(0x40);
      const auto hi = setup_param_max_i_005578f0(0x40);
      if (v < lo) v = lo;
      if (v > hi) v = hi;
      at<std::int32_t>(pit + 0xea) = v;
    }
    break;
  case 4:
    if (at<std::uint8_t>(pit + 0xfd) != 0) {
      float v = payload_at<float>(p, 4);
      const float lo = setup_param_min_f_00557890(0x2e);
      const float hi = setup_param_max_f_005578d0(0x2e);
      if (v < lo) v = lo;
      if (v > hi) v = hi;
      auto *const car = at<std::uint8_t *>(pit + 0x89);
      if (car) {
        const auto kind = at<std::int32_t>(car + 0x58e);
        if (kind == 1 || kind == 5) {
          const float floor_v = setup_param_val_f_00557950(0x2d);
          if (v < floor_v) v = floor_v;
        }
      }
      at<float>(pit + 0xee) = v;
    }
    break;
  case 5:
    if (at<std::uint8_t>(pit + 0xfd) != 0) {
      auto v = payload_at<std::int32_t>(p, 4);
      const auto lo = setup_param_min_i_005578b0(0x3b);
      const auto hi = setup_param_max_i_005578f0(0x3b);
      if (v < lo) v = lo;
      if (v > hi) v = hi;
      at<std::int32_t>(pit + 0xf2) = v;
    }
    break;
  case 6:
    if (payload_at<std::uint32_t>(p, 4) != 0)
      at<std::uint8_t>(pit + 0x114 + 0x0a) = 1;
    break;
  default:
    break;
  }
}

// cmd 87 (005BACC0 -> 00451550 -> 00447A30): enqueue event ID onto sound/UI queue at 0x0089C0D8.
void __cdecl cmd_087_005bacc0(std::uint32_t p) {
  auto *const q = cell(0x0089c0d8);
  const auto count = at<std::uint32_t>(q + 0xe5);
  if (count == 0x10u)
    return;
  auto *const free_node = at<std::uint8_t *>(q + 0xd9);
  if (!free_node)
    return;
  auto *const head = at<std::uint8_t *>(q + 0xdd);
  auto *const next_free = at<std::uint8_t *>(free_node + 4);
  at<std::uint8_t *>(q + 0xd9) = next_free;
  if (!head) {
    at<std::uint8_t *>(q + 0xdd) = free_node;
    at<std::uint8_t *>(free_node + 4) = nullptr;
    at<std::uint8_t *>(free_node + 8) = nullptr;
  } else {
    auto *const tail = at<std::uint8_t *>(q + 0xe1);
    at<std::uint8_t *>(tail + 4) = free_node;
    at<std::uint8_t *>(free_node + 8) = tail;
    at<std::uint8_t *>(free_node + 4) = nullptr;
  }
  at<std::uint8_t *>(q + 0xe1) = free_node;
  at<std::uint32_t>(free_node) = payload_at<std::uint32_t>(p, 0);
  at<std::uint32_t>(q + 0xe5) = count + 1u;
}

// cmd 89 (005BACF0): copy payload + 8-byte header to 0x00EBAE38 and submit transfer kind 0.
void __cdecl cmd_089_005bacf0(std::uint32_t p) {
  const auto *const src = reinterpret_cast<const std::uint8_t *>(p);
  const auto total = payload_at<std::uint32_t>(p, 4) + 8u;
  auto *const dst = cell(0x00ebae38);
  std::memcpy(dst, src, total);
  submit_context_transfer_ex_005c3270(background_context(), 0u, total, dst, 0u);
}

// server.exe 0059C990: refresh all loaded background driver rows from 0x00DA8C05.
void refresh_loaded_background_drivers_0059c990() {
  const auto count = image<std::int32_t>(0x00da8b54);
  for (std::int32_t i = 0; i < count; ++i)
    refresh_background_driver_00573b30(cell(0x00da8c05u + static_cast<std::uint32_t>(i) * 0xafu));
}

// server.exe 00573E80: lookup background driver record at 0x00C717A0 + idx * 0xCE.
std::uint8_t *background_driver_record_00573e80(std::uint32_t idx) {
  auto *const row = cell(0x00c717a0u + idx * 0xceu);
  if (at<std::uint8_t>(row) == 0 && at<std::uint8_t>(row + 1) == 0)
    return nullptr;
  return row + 7;
}

// cmd 97 (005BBBE0 -> 0059BEB0 / 0059C130): build save-game filenames for background save.
void __cdecl cmd_097_005bbbe0(std::uint32_t p) {
  const auto *const name = reinterpret_cast<const char *>(p);
  char primary[64] = {};
  char secondary[64] = {};
  if (!name || name[0] == '\0') {
    build_background_file_names_0059c4a0(
        primary, secondary, 0x40, 0x40,
        reinterpret_cast<const char *>(background_configuration_0055a190()));
  } else {
    build_background_replay_names_0059c5a0(primary, secondary, 0x40, 0x40, name);
  }
}

// cmd 98 (005BBC00): load named background file or replay and submit transfer kind 0xB / 0xC.
void __cdecl cmd_098_005bbc00(std::uint32_t p) {
  const auto *const req = reinterpret_cast<const std::uint8_t *>(p);
  const auto *const name = reinterpret_cast<const char *>(req);
  const auto loaded = (at<std::uint8_t>(const_cast<std::uint8_t *>(req) + 0x100) != 0)
                          ? prepare_named_background_file_0059c2e0(name)
                          : prepare_named_background_replay_0059c330(name);
  refresh_loaded_background_drivers_0059c990();
  if (loaded != 1u)
    return;
  auto *const ctx = background_context();
  void *buf = nullptr;
  std::uint32_t size = 0;
  if (context_mode_005c2830(ctx) == 1) {
    local_background_header_0059c8e0(&buf, &size);
    submit_context_transfer_ex_005c3270(ctx, 0x0bu, size, buf, 0u);
  } else {
    local_background_file_data_0059c950(&buf, &size);
    submit_context_transfer_ex_005c3270(ctx, 0x0cu, size, buf, 0u);
  }
}

// cmd 104 (005BAF30): format player car-number prefix + chat line and submit transfer kind 0x40.
void __cdecl cmd_104_005baf30(std::uint32_t p) {
  char car_tag[8] = {};
  const auto *const driver = background_driver_record_00573e80(selected_model_index_0055a610());
  const std::int32_t raw_num =
      driver ? at<std::int32_t>(const_cast<std::uint8_t *>(driver) + 0x9c) : 0;
  const std::int32_t digits = raw_num / 1000;
  const std::int32_t num = raw_num % 1000;
  static const char *const kCarNumFormats[4] = {"%3d", "  %01d", " %02d", "%03d"};
  if (digits >= 0 && digits <= 3 && num >= 0 && num <= 999)
    format_006c4a91(car_tag, kCarNumFormats[digits], num);

  const auto target = payload_at<std::uint32_t>(p, 0);
  const auto *text = reinterpret_cast<const char *>(p + 4u);
  while (*text == ' ')
    ++text;
  char fmt[32] = {};
  char msg[256] = {};
  format_006c4a91(fmt, "%%02x(#%%s) %%.%ds", 256 - 15);
  format_006c4a91(msg, fmt, target & 0xffu, car_tag, text);
  const auto len = static_cast<std::uint32_t>(std::strlen(msg)) + 1u;
  submit_context_transfer_005c33c0(background_context(), 0x40, len, msg);
}

// cmd 110 (005BAE80 -> 005ADF10): release all queued replay voice nodes at 0x00E7C12C.
void __cdecl cmd_110_005bae80(std::uint32_t) {
  auto *node = image<std::uint8_t *>(0x00e7c12c);
  while (node) {
    auto *const next = at<std::uint8_t *>(node + 0x64);
    void *empty_holder = nullptr;
    clear_replay_voice_holder_004ecbd0(&empty_holder);
    auto *cur = at<std::uint8_t *>(node);
    if (cur != empty_holder) {
      if (cur) {
        const auto refs = at<std::int32_t>(cur + 4) - 1;
        at<std::int32_t>(cur + 4) = refs;
        if (refs == 0) {
          using DeletingDtor = void(__thiscall *)(void *, std::uint32_t);
          auto *const vt = at<DeletingDtor const *>(cur);
          if (vt && vt[0])
            vt[0](cur, 1u);
        }
      }
      at<void *>(node) = empty_holder;
      if (empty_holder)
        at<std::int32_t>(static_cast<std::uint8_t *>(empty_holder) + 4) += 1;
    }
    release_replay_voice_holder_004ecc70(&empty_holder);
    release_replay_voice_holder_004ecc70(reinterpret_cast<void **>(node));
    // 005ADF00: push node back onto free list head [0x00E7C120].
    if (auto *const pool = image<void **>(0x00e7c120)) {
      at<void *>(node) = *pool;
      *pool = node;
    }
    node = next;
  }
  image<std::uint8_t *>(0x00e7c12c) = nullptr;
}

} // namespace

// server.exe 00550560: finish live mode-2 player entry transition and reset recorder position.
void __cdecl phase_four_provider_00550560() {
  auto *const recorder = background_recorder_00538630();
  if (phase_four_controls_ready_00551390() &&
      recorder_mode_00540b50(recorder) == 2 &&
      recorder_position_valid_00540b70(recorder)) {
    const auto selected = selected_model_index_0055a610();
    stage_provider_00562b90(model_render_record_00562a80(selected), 1u);
    initialize_selected_double_00550770();
    using TransitionHook = void(__cdecl *)();
    if (auto hook = image<TransitionHook>(0x00bf5434))
      hook();
    const auto x = at<std::uint32_t>(recorder + 0x42c);
    const auto y = at<std::uint32_t>(recorder + 0x430);
    const auto z = at<std::uint32_t>(recorder + 0x434);
    apply_recorder_spawn_00550e00(x, y, z);
    auto *const model = static_cast<std::uint8_t *>(
        model_render_record_00562a80(selected_model_index_0055a610()));
    at<std::uint32_t>(model + 0x1518) = 0;
    suspend_recording_force_feedback_0054fb80(0);
    start_garage_auxiliary_005216d0(cell(0x00bd01a0));
    set_control_pair_override_0054fbc0(0);
  }
  phase_four_provider_00540b90(recorder);
}

// server.exe 00550640: finish live mode-3 player entry transition and reset recorder position.
void __cdecl phase_four_provider_00550640() {
  auto *const recorder = background_recorder_00538630();
  if (phase_four_controls_ready_00551390() &&
      recorder_mode_00540b50(recorder) == 3 &&
      recorder_position_valid_00540b70(recorder)) {
    using TransitionHook = void(__cdecl *)();
    if (auto hook = image<TransitionHook>(0x00bf5434))
      hook();
    const auto x = at<std::uint32_t>(recorder + 0x42c);
    const auto y = at<std::uint32_t>(recorder + 0x430);
    const auto z = at<std::uint32_t>(recorder + 0x434);
    apply_recorder_spawn_00550e00(x, y, z);
    suspend_recording_force_feedback_0054fb80(0);
    set_control_pair_override_0054fbc0(0);
  }
  phase_four_provider_00540b90(recorder);
}

// server.exe 0055BAE0: advance live view clock [0x00C05854] by 1/rate and step background interfaces.
void __cdecl phase_four_provider_0055bae0() {
  const auto rate = task_get_rate_005f7760();
  if (rate > 0) {
    double view_clock = 0.0;
    std::memcpy(&view_clock, cell(0x00c05854), sizeof(view_clock));
    view_clock += 1.0 / static_cast<double>(rate);
    std::memcpy(cell(0x00c05854), &view_clock, sizeof(view_clock));
  }
  phase_four_provider_00538ea0();
}

// server.exe 00599590: sample current view state into the registered state output vector.
void __cdecl read_current_view_00599590(void **, std::uint32_t) {
  const auto phase = game_background_phase_0055a0b0();
  if (static_cast<std::uint8_t>(mode_0056ddc0()) != 0)
    return;
  if (!background_running_005f77a0())
    return;
  if (phase != 1 && phase != 5 && !recording_playing_00501f70()) {
    const auto subphase = image<std::int32_t>(0x00c0584c);
    if (phase != 4 || (subphase >= 1 && subphase <= 2))
      return;
  }
}

// server.exe 00541540: record per-car lap progress and remaining laps into StageLapRecorder.
void __thiscall StageLapRecorder::record_car_00541540(std::uint8_t *car) {
  const auto cooldown = at<std::int32_t>(car + 0x1fba);
  at<std::int32_t>(car + 0x1fba) = cooldown - 1;
  if (cooldown > 0)
    return;

  const float track_dist = at<float>(car + 0x186a);
  if (track_dist < 0.0f || at<std::uint8_t>(car + 0x1fb8) != 0) {
    at<std::int32_t>(car + 0x1fba) = 1;
    return;
  }

  auto *const self = reinterpret_cast<std::uint8_t *>(this);
  const auto car_index = at<std::int32_t>(car + 0x5b2);
  auto *const iface = model_interface_005385c0();
  using GetLapRecords = StartupLapRecords *(__thiscall *)(void *);
  auto *const get_lap_records = reinterpret_cast<GetLapRecords>(
      (*reinterpret_cast<void *const *volatile *>(iface))[0x30 / 4]);
  auto *const lap_records = get_lap_records(iface);

  const double length = static_cast<double>(track_length_00bac988);
  const double frac = (length != 0.0) ? (static_cast<double>(track_dist) / length) : 0.0;

  double total_laps = 0.0;
  if (lap_records) {
    const auto completed = server_remaining_lap_count(lap_records, nullptr, car_index);
    total_laps = static_cast<double>(completed) + frac;
  }
  if (total_laps < 0.0)
    total_laps = 0.0;
  at<double>(self + 0x00) = total_laps;

  std::int32_t leader_laps = 0;
  if (lap_records)
    leader_laps = at<std::int32_t>(reinterpret_cast<std::uint8_t *>(lap_records) + 0x20);
  const auto session_laps = server_session_laps_00509510();
  at<double>(self + 0x08) = static_cast<double>(session_laps - leader_laps) - frac;
}

// server.exe 00603900: create the 6 modal UI dialogs with reverse-order cleanup on failure.
std::uint8_t __cdecl begin_window_dialogs_00603900() {
  auto *dlg = create_server_dialog(0);
  image<ServerWindowDialog *>(0x00f7183c) = dlg;
  if (!dlg)
    goto failed;
  dlg = create_server_dialog(1);
  image<ServerWindowDialog *>(0x00f71840) = dlg;
  if (!dlg)
    goto failed;
  dlg = create_server_dialog(2);
  image<ServerWindowDialog *>(0x00f71844) = dlg;
  if (!dlg)
    goto failed;
  dlg = create_server_dialog(3);
  image<ServerWindowDialog *>(0x00f71848) = dlg;
  if (!dlg)
    goto failed;
  dlg = create_server_dialog(4);
  image<ServerWindowDialog *>(0x00f7184c) = dlg;
  if (!dlg)
    goto release_remaining;
  dlg = create_server_dialog(5);
  image<ServerWindowDialog *>(0x00f71834) = dlg;
  if (dlg)
    return 1;
failed:
  release_server_dialog(0x00f7184c);
release_remaining:
  release_server_dialog(0x00f71844);
  release_server_dialog(0x00f71848);
  release_server_dialog(0x00f71840);
  release_server_dialog(0x00f7183c);
  return 0;
}

// server.exe 007513DC: 111-entry background task update callback table.
using TaskHandler = void(__cdecl *)(std::uint32_t);
extern TaskHandler const game_task_update_callbacks_007513dc[111] = {
    &cmd_000_005bb0a0, // 000 (005BB0A0)
    &cmd_001_005bb0d0, // 001 (005BB0D0)
    &cmd_002_005bb0f0, // 002 (005BB0F0)
    &cmd_003_005bb100,                       // 003 (005BB100)
    &cmd_004_005bb120,                       // 004 (005BB120)
    &cmd_005_005bb130,                       // 005 (005BB130)
    &cmd_006_005bb140,                       // 006 (005BB140)
    &cmd_007_005bb150,                       // 007 (005BB150)
    &cmd_008_005bb160,                       // 008 (005BB160)
    &cmd_009_005bb170,                       // 009 (005BB170)
    &cmd_010_005bb180,                       // 010 (005BB180)
    &cmd_011_005bb190,                       // 011 (005BB190)
    &cmd_012_005bb1a0,                       // 012 (005BB1A0)
    &cmd_013_005bb1b0,                       // 013 (005BB1B0)
    &cmd_014_005bb1c0, // 014 (005BB1C0)
    &cmd_015_005bb1d0, // 015 (005BB1D0)
    &cmd_016_005bb1e0,                       // 016 (005BB1E0)
    &cmd_017_005bb1f0,                       // 017 (005BB1F0)
    &cmd_018_005bb200, // 018 (005BB200)
    &cmd_019_005bb210, // 019 (005BB210)
    &cmd_020_005bb220, // 020 (005BB220)
    &cmd_021_005bb240,                       // 021 (005BB240)
    &cmd_022_005bb250,                       // 022 (005BB250)
    &cmd_023_005bb260, // 023 (005BB260)
    &cmd_024_005bb270, // 024 (005BB270)
    &cmd_025_005bb280, // 025 (005BB280)
    &cmd_026_005bb290, // 026 (005BB290)
    &cmd_027_005bb2b0, // 027 (005BB2B0)
    &cmd_028_005bb2c0, // 028 (005BB2C0)
    &cmd_029_005bb2f0, // 029 (005BB2F0)
    &cmd_030_005bb310, // 030 (005BB310)
    &cmd_031_005bb350, // 031 (005BB350)
    &cmd_032_005bb370, // 032 (005BB370)
    &cmd_033_005bb390, // 033 (005BB390)
    &cmd_034_005bb3b0, // 034 (005BB3B0)
    &cmd_035_005bb3d0, // 035 (005BB3D0)
    &cmd_036_005bb3e0, // 036 (005BB3E0)
    &cmd_037_005bb400, // 037 (005BB400)
    &cmd_038_005bb420, // 038 (005BB420)
    &cmd_039_005bb430, // 039 (005BB430)
    &cmd_040_005bb460, // 040 (005BB460)
    &cmd_041_005bb480, // 041 (005BB480)
    &cmd_042_005bb4d0, // 042 (005BB4D0)
    &cmd_043_005bb4f0, // 043 (005BB4F0)
    &cmd_044_005bb510, // 044 (005BB510)
    &cmd_045_005bb530, // 045 (005BB530)
    &cmd_046_005bb550, // 046 (005BB550)
    &cmd_047_005bb570, // 047 (005BB570)
    &cmd_048_005bb590, // 048 (005BB590)
    &cmd_049_005bb5b0, // 049 (005BB5B0)
    &cmd_050_005bb5d0,                       // 050 (005BB5D0)
    &cmd_051_005bb620,                       // 051 (005BB620)
    &cmd_052_005bb680,                       // 052 (005BB680)
    &cmd_053_005bb6e0,                       // 053 (005BB6E0)
    &cmd_cycle_camera_target<4>,             // 054 (005BB760)
    &cmd_cycle_camera_target<8>,             // 055 (005BB950)
    &cmd_056_005ba8c0,                       // 056 (005BA8C0)
    &cmd_057_005ba980,                       // 057 (005BA980)
    &cmd_058_005ba9a0,                       // 058 (005BA9A0)
    &cmd_059_005ba9b0,                       // 059 (005BA9B0)
    &cmd_060_005baa30,                       // 060 (005BAA30)
    &cmd_061_005baa50,                       // 061 (005BAA50)
    &cmd_062_005baa60,                       // 062 (005BAA60)
    &cmd_063_005baa80,                       // 063 (005BAA80)
    &cmd_064_005baa90,                       // 064 (005BAA90)
    &cmd_065_005baac0,                       // 065 (005BAAC0)
    &apply_chassis_force_feedback_005bab20,  // 066 (005BAB20)
    &cmd_067_005bab30,                       // 067 (005BAB30)
    &cmd_068_005bab40,                       // 068 (005BAB40)
    &cmd_069_005bab50,                       // 069 (005BAB50)
    &cmd_070_005bab60,                       // 070 (005BAB60)
    &cmd_071_005bab70,                       // 071 (005BAB70)
    &cmd_072_005bab80,                       // 072 (005BAB80)
    &cmd_axis_scale<0>,                      // 073 (005BAB90)
    &cmd_axis_scale<1>,                      // 074 (005BABB0)
    &cmd_axis_scale<2>,                      // 075 (005BABD0)
    &cmd_076_005babf0,                       // 076 (005BABF0)
    &cmd_077_005bac00,                       // 077 (005BAC00)
    &cmd_078_005bac10,                       // 078 (005BAC10)
    &cmd_079_005bac20,                       // 079 (005BAC20)
    &cmd_080_005bac30,                       // 080 (005BAC30)
    &cmd_081_005bac40,                       // 081 (005BAC40)
    &cmd_082_005bac60,                       // 082 (005BAC60)
    &cmd_083_005bac80,                       // 083 (005BAC80)
    &cmd_recorder_vslot<14>,                 // 084 (005BAC90)
    &cmd_recorder_vslot<15>,                 // 085 (005BACA0)
    &cmd_086_005bacb0,                       // 086 (005BACB0)
    &cmd_087_005bacc0,                       // 087 (005BACC0)
    &cmd_088_005bacd0,                       // 088 (005BACD0)
    &cmd_089_005bacf0,                       // 089 (005BACF0)
    &cmd_090_005bad30,                       // 090 (005BAD30)
    &cmd_091_005bad50,                       // 091 (005BAD50)
    &cmd_empty_transfer<1>,                  // 092 (005BAD70)
    &cmd_empty_transfer<7>,                  // 093 (005BBB40)
    &cmd_empty_transfer<8>,                  // 094 (005BBB60)
    &cmd_095_005bbb80,                       // 095 (005BBB80)
    &cmd_empty_transfer<0x0a>,               // 096 (005BBBC0)
    &cmd_097_005bbbe0,                       // 097 (005BBBE0)
    &cmd_098_005bbc00,                       // 098 (005BBC00)
    &cmd_099_005bae90,                       // 099 (005BAE90)
    &cmd_100_005baeb0,                       // 100 (005BAEB0)
    &cmd_101_005baed0,                       // 101 (005BAED0)
    &cmd_telemetry_dispatch<1>,              // 102 (005BAEF0)
    &cmd_telemetry_dispatch<3>,              // 103 (005BAF10)
    &cmd_104_005baf30,                       // 104 (005BAF30)
    &cmd_105_005bb040,                       // 105 (005BB040)
    &cmd_106_005bad90,                       // 106 (005BAD90)
    &cmd_107_005bae00,                       // 107 (005BAE00)
    &cmd_recorder_vslot<13>,                 // 108 (005BAE50)
    &cmd_109_005bae60,                       // 109 (005BAE60)
    &cmd_110_005bae80,                       // 110 (005BAE80)
};
NR_ASSERT_LAYOUT_32((sizeof(game_task_update_callbacks_007513dc) /
                  sizeof(*game_task_update_callbacks_007513dc) ==
              111), "");

} // namespace nr2003::server
