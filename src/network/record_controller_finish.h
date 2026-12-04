#pragma once
#include <cstdint>

namespace nr2003::network {
extern std::uint8_t recording_stage_00b8e58a[];
std::int32_t __cdecl controller_stage_thunk_005672e0();
void __fastcall finish_record_controller_phase_00541120(std::uint8_t*, void*);
void __fastcall request_record_controller_phase_one_005411d0(std::uint8_t*, void*);
void __fastcall adjust_record_controller_packet_0054b490(void*, void*, std::uint32_t);
void __cdecl publish_record_controller_model_00592dc0(std::uint8_t*, std::uint8_t);
bool __cdecl controller_recording_active_00501850();
std::uint8_t* __cdecl record_controller_receiver_00538b50();
void __cdecl queue_record_controller_event_005acdd0(const void*);

void __cdecl begin_controller_event_00501870(std::uint16_t);
void* __cdecl reserve_controller_event_00501a20(std::uint32_t);
void __cdecl commit_controller_event_00501a40();
}
