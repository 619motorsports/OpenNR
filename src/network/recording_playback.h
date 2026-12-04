#pragma once
#include "recording_events.h"
#include "session_transition.h"

namespace nr2003::network {
extern std::uint8_t recording_speed_00b8e5aa[];
extern std::uint8_t recording_reciprocal_00b8e5ae[];
extern std::uint8_t recording_transition_00b8e5bd[];
extern std::uint8_t recording_handlers_00e6fac0[];
extern std::uint8_t recording_tick_00e56d20[];
extern std::uint8_t recording_deadline_00e6fa74[];

using RecordedEventHandler = void (__cdecl*)(std::uint32_t, std::uint32_t, void*, std::uint32_t);
SessionTransition* __cdecl recording_transition_00503470();
bool __cdecl has_recorded_handler_005ab230(std::uint32_t);
RecordedEventHandler __cdecl recorded_handler_005ab350(std::uint32_t);
void __cdecl begin_recorded_step_005ab450(std::uint32_t);
void __cdecl end_recorded_step_005ab480(std::uint32_t);
void __cdecl set_recorded_tick_005aa680(std::uint32_t);
void __cdecl reset_recorded_state_005020e0(std::int32_t);
void __cdecl update_recorded_models_00503700(std::int32_t);
void __cdecl update_recording_deadline_005036a0();
std::uint64_t __cdecl recorded_deadline_005aa900();
std::uint64_t __cdecl cycles_per_game_tick_005f7bd0();
float __cdecl recorded_rate_adjust_005f7b20();

std::uint32_t __cdecl scan_replay_records_00504d60(
    volatile std::uint32_t& result_record, volatile std::uint32_t& result_index,
    std::uint32_t& result_event, std::uint32_t record, std::uint32_t index,
    std::int32_t direction,
    bool (__cdecl* accept)(std::uint32_t, std::uint32_t, std::int32_t, void*),
    void* context, std::int32_t limit);

void __cdecl set_recording_position_00501f70(std::uint32_t, std::uint32_t, std::uint32_t);
void __cdecl seek_recording_backward_00502690(std::uint32_t, std::uint32_t, float);
void __cdecl clear_recorded_seek_effects_00507890();

void __cdecl initialize_replay_lap_observer_00500390();
void __fastcall start_replay_lap_search_00505390(
    void*, void*, std::int32_t, std::int32_t, std::uint32_t);

void __cdecl begin_recorded_records_005ab3c0();
void __cdecl end_recorded_records_005ab3f0();
}

namespace nr2003::server {
std::uint64_t __cdecl recorded_deadline_005aa410();
}
