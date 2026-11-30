#pragma once
#include "recording_playback_reset.h"

namespace nr2003::network {
extern std::uint8_t recording_allocation_00b70da8[4];
extern std::uint8_t recording_allocated_size_00b70dac[4];
extern std::uint8_t recording_first_length_00b70dc0[];
extern std::uint8_t recording_initial_step_00b715c0[];
extern std::uint8_t recording_worker_state_00b71dd0[];
extern std::uint8_t recording_worker_ready_00b71de7[];
extern char recording_lesson_directory_00b71dea[];
extern char recording_exchange_directory_00b721ee[];
extern std::uint8_t recording_pending_00b8e5b3[];
extern std::uint8_t recording_model_pending_00b8e915[];
extern std::uint8_t recording_selected_model_00b8e919[];
extern std::uint8_t recording_effects_00b85102[];
extern std::uint8_t recording_resource_head_00b725f2[];
extern std::uint8_t recording_copy_direction_0075012f[];
extern std::uint8_t recording_copy_length_00d7735c[];
extern std::uint8_t recording_copy_destination_00d68fd8[];
extern const char recording_lesson_name_00748f54[];
extern const char recording_lesson_format_00748f5c[];
extern const char recording_exchange_name_00748f64[];
extern const char recording_exchange_format_00748f74[];
extern const float recording_track_scale_006f7148;
extern const float recording_track_scale_006f7154;

extern std::uint8_t recording_history_bank_00e8d190[];
extern std::uint8_t recording_history_trim_tick_00eab1c8[4];
extern std::uint8_t recording_history_tick_007522b0[4];
extern std::uint8_t recording_history_tick_007522bc[4];

// Method-only receiver view. No complete bank layout or allocation size is
// claimed.
struct RecordingHistoryBankView {
  void __thiscall trim_recording_history_005b5150(std::uint32_t);
  void __thiscall append_recording_history_005b50f0(const void *);
};

std::uint32_t __cdecl initialize_recording_005004d0(std::uint32_t,
                                                    std::uint32_t);
void __cdecl shutdown_recording_00500730();
void __cdecl change_recording_playback_005024a0(float, std::uint32_t,
                                                std::uint32_t);
void __cdecl slow_replay_005029a0();
void __cdecl accelerate_replay_forward_00502a50();
void __cdecl accelerate_replay_reverse_00502ad0();
void __cdecl deactivate_recording_session_005bb2f0();
std::uint8_t __cdecl next_recorded_effect_00508050(std::uint32_t *);
std::uint8_t __cdecl next_recorded_effect_slot_00508020(std::uint32_t *);
std::uint8_t __cdecl next_recorded_resource_005086b0(std::uint32_t *);
std::uint8_t __cdecl find_recorded_effect_kind_00507b90(std::uint32_t *,
                                                        std::uint32_t);
std::uint8_t __cdecl find_recorded_resource_00508600(std::uint32_t *,
                                                     std::uint32_t);
long double __cdecl recorded_effect_duration_00507770(std::uint32_t,
                                                      const void *);
std::uint32_t __cdecl insert_recorded_effect_00507900(std::uint32_t, void *,
                                                      std::uint32_t);
void __cdecl complete_recorded_effect_reference_00507a90(void *);
void __cdecl release_recorded_effect_reference_00507b40(void *);
long double __fastcall recorded_voice_rate_004ed0a0(void *);

void __cdecl initialize_recording_ranges_00507880();
void __cdecl initialize_recording_effects_005080a0();
void __cdecl initialize_recording_events_005086e0();
void __cdecl initialize_recording_reset_005087e0();
void __cdecl initialize_recorded_handlers_005aaef0();
} // namespace nr2003::network

namespace nr2003::menus {
void __fastcall restart_voice_state_004ed210(void **);
}

namespace nr2003::core {
void __cdecl stop_recording_session_models_00550a10();
}
