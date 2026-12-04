#pragma once

#include <cstdint>

namespace nr2003::core {

// Stock NR2003.exe SPCC (Spotter / Crew Chief) system
// Object: 0x0086BE08, vtable: gameplay_vtable_006ecec8 (16 slots).
//   [2]  +0x08 -> 0041AE70 -> 004502A0 (SPCC init)
//   [3]  +0x0C -> 0041AEA0 -> 00450330 (SPCC shutdown)
//   [8]  +0x20 -> 0041AEB0 -> 004504D0 + 00453170 + 0044C6C0 (SPCC tick)
//   [11] +0x2C -> 0041AEE0 -> 0044E6E0 (SPCC flag diff callouts)

void __fastcall spcc_vtable_init_0041ae70(void *self, void *);
void __fastcall spcc_vtable_shutdown_0041aea0(void *self, void *);
void __fastcall spcc_vtable_tick_0041aeb0(void *self, void *);
void __fastcall spcc_vtable_flag_diff_0041aee0(void *self, void *,
                                               const void *old_flags,
                                               const void *new_flags);

// Stock NR2003.exe 004502A0: initialize SPCC manager, sub-modules, and cue queue.
void __cdecl spcc_manager_init_004502a0();

// Stock NR2003.exe 00450330: shutdown SPCC manager and release active radio state.
void __cdecl spcc_manager_shutdown_00450330();

// Stock NR2003.exe 00450370: reset SPCC sub-modules on car/session reset.
void __cdecl spcc_reset_on_car_reset_00450370();

// Stock NR2003.exe 004503A0: notify SERVICING sub-module of pit service events.
void __cdecl spcc_notify_pit_service_004503a0(std::int32_t event_code);

// Stock NR2003.exe 004504D0: per-tick SPCC logic evaluation across sub-modules.
void __cdecl spcc_logic_tick_004504d0();

// Stock NR2003.exe 00453170 -> 004546D0: per-tick WAV playback & radio text timer.
void __cdecl spcc_audio_tick_00453170();

// Stock NR2003.exe 0044C6C0: per-tick cue queue dispatcher + radio click/static.
void __cdecl spcc_cue_dispatch_0044c6c0();

// Stock NR2003.exe 0044E6E0: flag state transition callouts.
void __cdecl spcc_flag_diff_0044e6e0(const void *old_flags,
                                     const void *new_flags);

// Stock NR2003.exe 00450EC0: enqueue up to 6 clip IDs on a cue channel (1..14).
void __cdecl spcc_enqueue_cue_00450ec0(std::int32_t channel,
                                       std::int32_t clip0,
                                       std::int32_t clip1 = -1,
                                       std::int32_t clip2 = -1,
                                       std::int32_t clip3 = -1,
                                       std::int32_t clip4 = -1,
                                       std::int32_t clip5 = -1);

} // namespace nr2003::core
