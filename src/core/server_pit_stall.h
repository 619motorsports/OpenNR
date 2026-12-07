#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::server {
using Byte = std::uint8_t;
using Word = std::uint32_t;

struct PitStallEnterMethods {
  Word callbacks[27];
  float lookahead;
};
NR_ASSERT_LAYOUT_32((offsetof(PitStallEnterMethods, lookahead) == 0x6c), "");
NR_ASSERT_LAYOUT_32((sizeof(PitStallEnterMethods) == 0x70), "");

extern const PitStallEnterMethods pit_stall_enter_methods_006f3b90;
extern Byte *volatile stop_paths_0074abc4[2];
extern const float pit_speed_step_006e962c;

Byte *__cdecl select_pit_path_00525f10(Byte *);
long double __cdecl pit_approach_acceleration_00527cb0(Byte *);
Byte __thiscall pit_lane_flag_004ffab0(Byte *);

long double __thiscall stall_segment_speed_00526390(Byte *, Byte *, Word);
long double __thiscall stall_speed_ratio_005263b0(Byte *, Byte *);
void __thiscall build_stall_cubic_00526480(Byte *, Byte *, Word, Word, Word,
                                           Word, Word, Word);
void __thiscall advance_stall_cubic_005264f0(Byte *, Byte *);
void __thiscall evaluate_stall_cubic_00526550(Byte *, Byte *, float *, float *,
                                              float *);
void __thiscall stall_cubic_direction_005265f0(Byte *, Byte *, float *,
                                               float *);
Byte *__thiscall stall_path_00526660(Byte *, Byte *);
Byte *__thiscall stall_path_00526670(Byte *, Byte *);
void __cdecl update_stall_distance_00527b50(Byte *);

void __thiscall begin_pit_stall_enter_005279d0(Byte *, Byte *);
void __thiscall step_pit_stall_enter_00527ac0(Byte *, Byte *);
void __thiscall steer_pit_stall_enter_00527bf0(Byte *, Byte *, float *, float *,
                                               float *);
void __thiscall speed_pit_stall_enter_00527f60(Byte *, Byte *, float *);
void __thiscall begin_pit_stall_exit_00527f80(Byte *, Byte *);
void __thiscall step_pit_stall_exit_00528080(Byte *, Byte *);
void __thiscall steer_pit_stall_exit_00528100(Byte *, Byte *, float *, float *,
                                              float *);
void __thiscall speed_pit_stall_exit_005283a0(Byte *, Byte *, float *);

void __thiscall begin_pit_enter_005283c0(Byte *, Byte *);
void __thiscall step_pit_enter_00528410(Byte *, Byte *);
void __thiscall steer_pit_enter_00528650(Byte *, Byte *, float *, float *,
                                         float *);
void __thiscall speed_pit_enter_005287b0(Byte *, Byte *, float *);
long double __thiscall pit_enter_segment_limit_005287d0(Byte *, Byte *, Word);
long double __thiscall pit_enter_speed_ratio_00528830(Byte *, Byte *);
Byte *__thiscall pit_enter_path_00528810(Byte *, Byte *);
Byte *__thiscall pit_enter_reference_00528820(Byte *, Byte *);
} // namespace nr2003::server
