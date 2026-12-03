#pragma once

#include "multibody_math_vm.h"

#include <cstdint>

namespace nr::physics {

// ---------------------------------------------------------------------------
// Stock NR2003.exe Vehicle Setup Binding, Lookup Tables, Wheel Contact / Tire
// Model, Drivetrain Coupling, and Telemetry Export (Main 0055D9C0..0056054F,
// plus per-wheel tire contact patch solver 0054CAB0 & wrappers 0055D880..0055D970).
// ---------------------------------------------------------------------------

// Shared .data globals (also referenced by Slice 4 vehicle_forces).
extern std::int32_t aero_roof_flap_countdown_0074e090;    // Main 0074E090 (init 1)
extern float* sym_wind_vec_0074e094[3];                   // Main 0074E094..0074E09C
extern LookupTable1D* camber_grip_tables_0074e080[4];     // Main 0074E080..0074E08C
extern LookupTable1D* spring_tables_0074e27c[4];          // Main 0074E27C..0074E288
extern LookupTable1D* shock_tables_0074e72c[4];           // Main 0074E72C..0074E738
extern float diff_speed_scale_0074e860;                   // Main 0074E860 (init 10000.0f)
extern SymCallbackFn wheel_brake_callbacks_0074e86c[4];   // Main 0074E86C..0074E878

// Per-wheel tire contact patch solver (Main 0054CAB0) & C-callback wrappers (0055D880..0055D970).
void __cdecl eval_tire_contact_patch_0054cab0(
    std::uint8_t* bank,
    float* out_static_fx, float* out_fx, float* out_fy, float* out_fz,
    float v_long, float v_lat, float v_norm, float v_spin,
    float tire_defl, float rim_defl, float camber_sin,
    float disp_x, float disp_y, float caster_steer);

// Per-wheel contact geometry & tire patch evaluator (Main 0055D9C0..0055E157 -> 00E84B90[0..3]).
void __cdecl eval_wheel_contact_0055d9c0(std::int32_t wheel_index);

// Zero wheel 6-vec force accumulators & rolling-resistance slots (Main 0055E3E0, 0055E410).
void __cdecl zero_wheel_rr_slots_0055e3e0(void* args);
void __cdecl zero_wheel_accumulators_0055e410();

// Reduce accumulated front-wheel FFB samples into 00BF6EC4/00BF6EC8/00BF6ED0 (Main 00554D30).
void __cdecl reduce_front_wheel_ffb_00554d30();

// Per-wheel brake heat/torque callbacks (Main 0055E450..0055E480).
void __cdecl record_wheel_brake_0055e450(void* args);
void __cdecl record_wheel_brake_0055e460(void* args);
void __cdecl record_wheel_brake_0055e470(void* args);
void __cdecl record_wheel_brake_0055e480(void* args);

// Suspension & tire lookup table builders (Main 0055E490..0055E9AB).
void __cdecl build_spring_table_0055e490(
    LookupTable1D* table, float spring_rate, float travel_max,
    float bumpstop_len, float bumpstop_rate);
void __cdecl build_shock_table_0055e510(
    LookupTable1D* table, float damper_scale, float rebound_scale,
    float bump_rate, float bump_scale, float rebound_rate);
void __cdecl update_wheel_brake_bias_0055e5e0(std::int32_t wheel_index);
void __cdecl update_wheel_camber_0055e620(std::int32_t wheel_index);
void __cdecl rebuild_spring_table_0055e680(std::int32_t wheel_index);
void __cdecl update_brake_balance_0055e6d0(std::int32_t axle_index);
void __cdecl rebuild_shock_table_0055e790(std::int32_t wheel_index);
void __cdecl set_gear_override_0055e7e0(std::int32_t gear_index);
void __cdecl clear_gear_override_0055e800(std::int32_t gear_index);
void __cdecl reset_all_gear_overrides_0055e820();
void __cdecl sync_gear_overrides_0055e840();
void __cdecl rebuild_all_suspension_tables_0055e880();
void __cdecl build_camber_grip_table_0055e8f0(
    LookupTable1D* table, float min_grip, float half_angle_deg);
void __cdecl rebuild_camber_grip_tables_0055e980();

// Bind 16 chassis bodies, setup fields (00557D60), and lookup tables (Main 0055E9B0).
void __cdecl bind_vehicle_setup_0055e9b0();

// Drivetrain inertia-coupling constraint solver (Main 0055F880, 0055F8E0 -> 0055F8F0, 0055FC50).
void __cdecl init_drivetrain_coupling_0055f880();
void __cdecl eval_tire_forces_0055f8e0();
void __cdecl eval_drivetrain_coupling_0055f8f0();
void __cdecl update_drivetrain_coupling_matrix_0055fc50(void* args);

// Runtime setup calibration refresh & telemetry export (Main 005601C0, 00560300).
void __cdecl refresh_rear_axle_setup_005601c0();
void __cdecl export_vehicle_telemetry_00560300(void* args);

} // namespace nr::physics
