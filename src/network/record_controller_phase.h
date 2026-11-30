#pragma once
#include <cstdint>

namespace nr2003::network {
extern std::int32_t record_controller_stage_00c067e0;
std::int32_t __cdecl record_controller_stage_0055a730();
void __fastcall apply_record_controller_track_0053fd40(std::uint8_t *, void *,
                                                       std::uint8_t *);
void __fastcall update_record_controller_phase_00540890(std::uint8_t *, void *);
void __fastcall update_record_controller_track_00540a80(std::uint8_t *, void *);
void __fastcall request_record_controller_phase_two_00541200(std::uint8_t *,
                                                             void *);
void __fastcall request_record_controller_phase_three_00541260(std::uint8_t *,
                                                               void *);
void __fastcall request_record_controller_phase_four_005412c0(std::uint8_t *,
                                                              void *,
                                                              std::uint8_t);
void __fastcall
accept_record_controller_position_005410a0(std::uint8_t *, void *,
                                           const std::uint32_t *);
} // namespace nr2003::network

namespace nr2003::server {
std::int32_t __cdecl record_controller_stage_0055a240();
void __fastcall apply_record_controller_track_0053f850(void*, void*, const void*);
void __fastcall
accept_record_controller_position_00540bb0(std::uint8_t *, void *,
                                           const std::uint32_t *);
}
