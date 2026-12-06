#pragma once

#include <cstdint>

namespace nr::physics {

// Returns the current roof-flap deployment position [0.0, 1.0] for an AI car
// slot (0..47). Returns 0.0f when player.ini [Aerodynamics] employRoofFlaps=0
// or when car_index is out of range.
float __cdecl get_ai_roof_flap_pos(std::uint32_t car_index);

// Resets roof-flap deployment state (position & velocity) for one AI car slot.
void __cdecl reset_ai_roof_flap(std::uint32_t car_index);

// Resets roof-flap deployment state for all 48 AI car slots.
void __cdecl reset_all_ai_roof_flaps();

// Evaluates full player-equivalent aerodynamic blowover forces & moments
// (drag, side, lift, roll/pitch/yaw moments, angular damping, damage aero
// penalties, and per-car roof-flap deployment gated by player.ini
// [Aerodynamics] employRoofFlaps) for an AI car rigid-body sample.
//
// Inputs:
//   model              - server car model record (car_params at +0x58a,
//                        drafting at +0x59e..+0x5a6, surface at +0x5ae,
//                        car index at +0x5b2, damage regions via get_model_damage(car_idx) + 0x10)
//   rot_mat            - 3x3 body->world rotation matrix (9 floats)
//   vel_world          - linear velocity in world frame (3 floats, m/s)
//   omega_body         - angular velocity in body frame (3 floats, rad/s)
//   out_force_world    - receives aerodynamic force in world frame (3 floats, N)
//   out_torque_world   - receives aerodynamic torque in world frame (3 floats, N*m)
//   step_flaps         - true to integrate this car's roof flaps (rate-limited
//                        to once per 36 Hz simulation tick)
//   flap_dt            - roof-flap integration timestep (seconds, e.g. 1/36s)
//   require_blowover_yaw - when true (non-crashing contact pass), returns false
//                        without writing forces unless the car is spinning/yawed
//                        at blowover speeds, keeping normal racing AI 100% intact.
bool __cdecl compute_ai_blowover_aero_wrench(
    std::uint8_t* model,
    const float* rot_mat,
    const float* vel_world,
    const float* omega_body,
    float* out_force_world,
    float* out_torque_world,
    bool step_flaps,
    float flap_dt,
    bool require_blowover_yaw);

// Server-edition counterparts (use server_zero_state_00760000 & employ_roof_flaps_0071e904).
float __cdecl server_get_ai_roof_flap_pos(std::uint32_t car_index);
void __cdecl server_reset_ai_roof_flap(std::uint32_t car_index);
void __cdecl server_reset_all_ai_roof_flaps();
bool __cdecl server_compute_ai_blowover_aero_wrench(
    std::uint8_t* model,
    const float* rot_mat,
    const float* vel_world,
    const float* omega_body,
    float* out_force_world,
    float* out_torque_world,
    bool step_flaps,
    float flap_dt,
    bool require_blowover_yaw);

} // namespace nr::physics
