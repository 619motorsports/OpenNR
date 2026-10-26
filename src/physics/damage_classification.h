#pragma once
#include <cstdint>

namespace nr::physics {

extern float& suspension_problem_slip_angle_adj;
extern float& tire_problem_slip_angle_adj;

float __cdecl damage_slip_grip_0051f8d0(void* car);
unsigned __cdecl damage_flag_00548420(const void* damage);
void* __fastcall set_damage_suspension_state_0054b9b0(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall set_damage_boolean_0054ba50(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall set_damage_component_enabled_0054b7d0(void*, void*, std::uint32_t);
std::uint32_t __cdecl read_damage_descriptor_vector_00548760(void*, std::uint32_t);
void __fastcall classify_damage_0052fad0(void* car);
void check_damage_classification();

}
