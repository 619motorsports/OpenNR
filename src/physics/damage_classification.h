#pragma once

namespace nr::physics {

extern float& suspension_problem_slip_angle_adj;
extern float& tire_problem_slip_angle_adj;

float __cdecl damage_slip_grip_0051f8d0(void* car);
unsigned __cdecl damage_flag_00548420(const void* damage);
void __fastcall classify_damage_0052fad0(void* car);
void check_damage_classification();

}
