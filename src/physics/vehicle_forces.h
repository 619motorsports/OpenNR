#pragma once

#include "multibody_math_vm.h"

#include <cstdint>

namespace nr::physics {

// ---------------------------------------------------------------------------
// Stock NR2003.exe 16-body vehicle force evaluators (Main 00560550..005622F0,
// 00565830) and aerodynamic / collision force helpers (00550880, 00410280..00410C41).
// ---------------------------------------------------------------------------

// Suspension position query & fuel body mass/inertia update (Main 00560550, 005605C0).
float __cdecl get_wheel_suspension_pos_00560550(std::uint32_t wheel_index);
void __cdecl update_fuel_body_mass_005605c0();

// Stock no-op / zero stubs (Main 00560650..00560670).
void __cdecl vehicle_forces_noop_00560650();
void __cdecl vehicle_forces_noop_00560660();
std::uint32_t __cdecl vehicle_forces_zero_00560670();

// Master vehicle force list called during multibody kernel compilation (Main 00560680).
void __cdecl eval_vehicle_forces_00560680();

// Gravity & external collision wrench (Main 00560710..005608CE).
void __cdecl apply_body_gravity_00560720(void* body);
void __cdecl eval_body_gravity_chassis_00560710();
void __cdecl eval_body_gravity_ballast_00560780();
void __cdecl eval_body_gravity_fuel_00560790();
void __cdecl eval_body_gravity_lf_005607a0();
void __cdecl eval_body_gravity_rf_005607b0();
void __cdecl eval_body_gravity_lr_005607c0();
void __cdecl eval_body_gravity_rr_005607d0();
void __cdecl eval_body_gravity_axle_005607e0();
void __cdecl eval_collision_force_005607f0();
void __cdecl read_collision_wrench_cb_00560870(void* args);

// Rear axle springs/shocks/rollbar, front springs/shocks, swaybar (Main 005608D0..00560D2A).
void __cdecl eval_rear_axle_springs_005608d0();
void __cdecl eval_lf_spring_shock_00560b20();
void __cdecl eval_front_spring_shock_00560b40(void* body, std::int32_t side);
void __cdecl eval_rf_spring_shock_00560bf0();
void __cdecl eval_front_swaybar_00560c10();
void __cdecl eval_swaybar_00560c30(void* left_body, void* right_body, std::int32_t bar_index);

// Engine torque, driveline viscous drag, clutch (Main 00560D30..0056108F).
void __cdecl eval_engine_torque_00560d30();
void __cdecl eval_engine_torque_cb_00560dd0(void* args);
void __cdecl eval_driveline_drag_00560e00();
void __cdecl eval_clutch_torque_00560e80();
void __cdecl clamp_friction_torque_cb_00561040(void* args);

// 4-wheel brakes & bearing/rolling drag (Main 00561090..00561280).
void __cdecl eval_lf_brake_00561090();
void __cdecl eval_wheel_brake_005610b0(void* wheel_body, std::int32_t wheel_index);
void __cdecl eval_rf_brake_00561230();
void __cdecl eval_lr_brake_00561250();
void __cdecl eval_rr_brake_00561270();

// Limited-slip differential (Main 00561290..005615B0).
void __cdecl eval_differential_00561290();
void __cdecl eval_diff_lock_torque_cb_005614b0(void* args);

// Driver head 3-DOF spring/damper & chassis bottoming (Main 005615C0..0056195A).
void __cdecl eval_driver_head_005615c0();
void __cdecl eval_chassis_bottoming_00561710();
void __cdecl eval_chassis_bottoming_cb_005618d0(void* args);

// Aerodynamics: wind projection, drag/downforce/draft/pitch/yaw & roof flaps (Main 00561960..00561D8B).
void __cdecl eval_aero_forces_00561960();
void __cdecl eval_wind_vector_cb_00561a80(void* args);
void __cdecl eval_aero_wrench_cb_00561b70(void* args);

// Stability control & off-track drag (Main 00561D90..00562241).
void __cdecl eval_stability_forces_00561d90();
void __cdecl eval_stability_cb_00561e50(void* args);

// Gear index mapping table lookup (Main 00565830).
std::int32_t __cdecl map_gear_index_00565830(std::int32_t gear_index);

// Recovered helpers called by vehicle force evaluators (Main 00550880, 00410280, 00410B50).
void __cdecl get_selected_car_collision_wrench_00550880(const float** out_force, const float** out_torque);
void __cdecl eval_aero_coeffs_00410280(
    float* out_cf, float* out_cm, const std::uint8_t* car_params,
    float pitch, float yaw, float dynamic_pressure, float front_ride_height,
    float draft_drag, float draft_front_df, float draft_rear_df);
void __cdecl update_roof_flaps_00410b50(
    const std::uint8_t* car_params, float pitch, float yaw, float dynamic_pressure, float dt);

} // namespace nr::physics
