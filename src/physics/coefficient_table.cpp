#include "coefficient_table.h"

#if defined(NR2003_BUILD_SERVER_COEFFICIENTS)
namespace nr2003::server {
using nr::physics::CoefficientRecord;
#define COEFFICIENT_TABLE coefficient_records_00749ad8
#else
namespace nr::physics {
#define COEFFICIENT_TABLE coefficient_records_0074aa70
#endif

// Server uses the same defaults at addresses 0xF98 below Main.

static const char string_007496c4[] = "physics";
static const char string_007496cc[] = "yaw_accel_k1";
static const char string_007496dc[] = "physics";
static const char string_007496e4[] = "yaw_accel_k2";
static const char string_007496f4[] = "physics";
static const char string_007496fc[] = "yaw_accel_control_angle";
static const char string_00749714[] = "physics";
static const char string_0074971c[] = "yaw_accel_control_dropoff";
static const char string_00749738[] = "physics";
static const char string_00749740[] = "dlong_accel_to_sep_k1";
static const char string_00749758[] = "physics";
static const char string_00749760[] = "dlong_accel_to_sep_k2";
static const char string_00749778[] = "physics";
static const char string_00749780[] = "alt_accel_k1";
static const char string_00749790[] = "physics";
static const char string_00749798[] = "alt_accel_k2";
static const char string_007497a8[] = "physics";
static const char string_007497b0[] = "dlat_accel_k1";
static const char string_007497c0[] = "physics";
static const char string_007497c8[] = "dlat_accel_k2";
static const char string_007497d8[] = "physics";
static const char string_007497e0[] = "inertial_factor";
static const char string_007497f0[] = "physics";
static const char string_007497f8[] = "pitch_accel_coeff";
static const char string_0074980c[] = "physics";
static const char string_00749814[] = "roll_accel_coeff";
static const char string_00749828[] = "physics";
static const char string_00749830[] = "idle_scaled_power";
static const char string_00749844[] = "physics";
static const char string_0074984c[] = "minimum_rpm";
static const char string_00749858[] = "physics";
static const char string_00749860[] = "gear_shift_rpm_decrement";
static const char string_0074987c[] = "ai_track";
static const char string_00749888[] = "ai_inverse_slipcurve_k";
static const char string_007498a0[] = "physics";
static const char string_007498a8[] = "drive_train_friction_adj";
static const char string_007498c4[] = "physics";
static const char string_007498cc[] = "wheelspin_min_adj_coeff";
static const char string_007498e4[] = "physics";
static const char string_007498ec[] = "max_ws_interval";
static const char string_007498fc[] = "physics";
static const char string_00749904[] = "min_ws_interval";
static const char string_00749914[] = "physics";
static const char string_0074991c[] = "cold_tire_coeff";
static const char string_0074992c[] = "physics";
static const char string_00749934[] = "tire_temp_increment";
static const char string_00749948[] = "car";
static const char string_0074994c[] = "nominal_max_accel";
static const char string_00749960[] = "car";
static const char string_00749964[] = "braking_efficiency_coeff";
static const char string_00749980[] = "mechanical";
static const char string_0074998c[] = "base_suspension_problem_coeff";
static const char string_007499ac[] = "mechanical";
static const char string_007499b8[] = "base_suspension_failure_coeff";
static const char string_007499d8[] = "mechanical";
static const char string_007499e4[] = "suspension_problem_slip_angle_adj";
static const char string_00749a08[] = "mechanical";
static const char string_00749a14[] = "suspension_problem_pitch_adj_coeff";
static const char string_00749a38[] = "mechanical";
static const char string_00749a44[] = "suspension_problem_roll_adj_coeff";
static const char string_00749a68[] = "mechanical";
static const char string_00749a74[] = "base_tire_failure_coeff";
static const char string_00749a8c[] = "mechanical";
static const char string_00749a98[] = "tire_problem_slip_angle_adj";
static const char string_00749ab4[] = "mechanical";
static const char string_00749ac0[] = "suspension_mechanical_drag_coeff";
static const char string_00749ae4[] = "mechanical";
static const char string_00749af0[] = "tire_failure_mechanical_drag_coeff";
static const char string_00749b14[] = "mechanical";
static const char string_00749b20[] = "tire_cond_accel_scaling";
static const char string_00749b38[] = "mechanical";
static const char string_00749b44[] = "suspension_cond_accel_scaling";
static const char string_00749b64[] = "mechanical";
static const char string_00749b70[] = "tire_cond_decel_scaling";
static const char string_00749b88[] = "mechanical";
static const char string_00749b94[] = "suspension_cond_decel_scaling";
static const char string_00749bb4[] = "mechanical";
static const char string_00749bc0[] = "mechanical_failure_interval";
static const char string_00749bdc[] = "mechanical";
static const char string_00749be8[] = "mechanical_failure_chance";
static const char string_00749c04[] = "mechanical";
static const char string_00749c10[] = "suspension_problem_chance";
static const char string_00749c2c[] = "mechanical";
static const char string_00749c38[] = "tire_problem_chance";
static const char string_00749c4c[] = "mechanical";
static const char string_00749c58[] = "fuel_system_problem_chance";
static const char string_00749c74[] = "mechanical";
static const char string_00749c80[] = "engine_problem_chance";
static const char string_00749c98[] = "mechanical";
static const char string_00749ca4[] = "brake_problem_chance";
static const char string_00749cbc[] = "mechanical";
static const char string_00749cc8[] = "suspension_failure_chance";
static const char string_00749ce4[] = "mechanical";
static const char string_00749cf0[] = "tire_failure_chance";
static const char string_00749d04[] = "mechanical";
static const char string_00749d10[] = "fuel_system_failure_chance";
static const char string_00749d2c[] = "mechanical";
static const char string_00749d38[] = "engine_failure_chance";
static const char string_00749d50[] = "mechanical";
static const char string_00749d5c[] = "brake_failure_chance";
static const char string_00749d74[] = "mechanical";
static const char string_00749d80[] = "fuel_leak_chance";
static const char string_00749d94[] = "mechanical";
static const char string_00749da0[] = "coolant_leak_chance";
static const char string_00749db4[] = "mechanical";
static const char string_00749dc0[] = "oil_leak_chance";
static const char string_00749dd0[] = "mechanical";
static const char string_00749ddc[] = "base_tire_wear";
static const char string_00749dec[] = "mechanical";
static const char string_00749df8[] = "base_brake_wear";
static const char string_00749e08[] = "mechanical";
static const char string_00749e14[] = "driver_tire_break_wear_scaling";
static const char string_00749e34[] = "mechanical";
static const char string_00749e40[] = "driver_fuel_consumption_scaling";
static const char string_00749e60[] = "behavior";
static const char string_00749e6c[] = "base_gearshift_hiatus";
static const char string_00749e84[] = "behavior";
static const char string_00749e90[] = "crashing_recovery_slip_angle";
static const char string_00749eb0[] = "behavior";
static const char string_00749ebc[] = "crashing_recovery_yaw_velocity";
static const char string_00749edc[] = "behavior";
static const char string_00749ee8[] = "crashing_recovery_pitch_roll";
static const char string_00749f08[] = "behavior";
static const char string_00749f14[] = "crashing_recovery_alt";
static const char string_00749f2c[] = "ai_track";
static const char string_00749f38[] = "pace_merge_from_pit_line_dlong";
static const char string_00749f58[] = "ai_track";
static const char string_00749f64[] = "pace_merge_to_pit_line_dlong";
static const char string_00749f84[] = "ai_track";
static const char string_00749f90[] = "pace_speed_limit_MPH";
static const char string_00749fa8[] = "ai_track";
static const char string_00749fb4[] = "ai_accel_modifier";
static const char string_00749fc8[] = "ai_track";
static const char string_00749fd4[] = "ai_decel_modifier";
static const char string_00749fe8[] = "ai_track";
static const char string_00749ff4[] = "ai_fuel_use";
static const char string_0074a000[] = "ai_track";
static const char string_0074a00c[] = "ai_grip_modifier";
static const char string_0074a020[] = "ai_track";
static const char string_0074a02c[] = "ai_drag_modifier";
static const char string_0074a040[] = "ai_track";
static const char string_0074a04c[] = "ai_line_modifier";
static const char string_0074a060[] = "ai_track";
static const char string_0074a06c[] = "ai_qual_modifier";
static const char string_0074a080[] = "ai_track";
static const char string_0074a08c[] = "ai_wall_offset";
static const char string_0074a09c[] = "ai_track";
static const char string_0074a0a8[] = "ai_tire_wear_left";
static const char string_0074a0bc[] = "ai_track";
static const char string_0074a0c8[] = "ai_tire_wear_right";
static const char string_0074a0dc[] = "ai_track";
static const char string_0074a0e8[] = "ai_arcade_grip_modifier";
static const char string_0074a100[] = "ai_track";
static const char string_0074a10c[] = "ai_arcade_drag_modifier";
static const char string_0074a124[] = "ai_track";
static const char string_0074a130[] = "ai_arcade_qual_modifier";
static const char string_0074a148[] = "ai_track";
static const char string_0074a154[] = "ai_arcade_tire_wear";
static const char string_0074a168[] = "ai_track";
static const char string_0074a174[] = "ai_arcade_fuel_use";
static const char string_0074a188[] = "ai_track";
static const char string_0074a194[] = "strategy_percent_per_second";
static const char string_0074a1b0[] = "ai_track";
static const char string_0074a1bc[] = "strategy_lap_time_wear_loss";
static const char string_0074a1d8[] = "ai_track";
static const char string_0074a1e4[] = "strategy_lap_time_fuel_use_gain";
static const char string_0074a204[] = "ai_track";
static const char string_0074a210[] = "strategy_base_pitting_cost";
static const char string_0074a22c[] = "ai_track";
static const char string_0074a238[] = "ai_pacing_distance";
static const char string_0074a24c[] = "ai_track";
static const char string_0074a258[] = "ai_bunching_distance";
static const char string_0074a270[] = "ai_track";
static const char string_0074a27c[] = "ai_drafting_distance";
static const char string_0074a294[] = "ai_track";
static const char string_0074a2a0[] = "ai_panic_decel";
static const char string_0074a2b0[] = "ai_track";
static const char string_0074a2bc[] = "ai_dlongpad_scale";
static const char string_0074a2d0[] = "ai_track";
static const char string_0074a2dc[] = "ai_dlat_pad";
static const char string_0074a2e8[] = "ai_track";
static const char string_0074a2f4[] = "ai_squeeze_pcnt";
static const char string_0074a304[] = "ai_track";
static const char string_0074a310[] = "ai_offset_long_lookahead";
static const char string_0074a32c[] = "ai_track";
static const char string_0074a338[] = "ai_offset_lat_lookahead";
static const char string_0074a350[] = "driver";
static const char string_0074a358[] = "ai_strength_to_traction_circle";
static const char string_0074a378[] = "driver";
static const char string_0074a380[] = "ai_strength_to_aero_drag";
static const char string_0074a39c[] = "driver";
static const char string_0074a3a4[] = "ai_strength_to_engine_power";
static const char string_0074a3c0[] = "driver";
static const char string_0074a3c8[] = "ai_strength_to_traction_circle_spread";
static const char string_0074a3f0[] = "driver";
static const char string_0074a3f8[] = "ai_strength_to_engine_power_spread";
static const char string_0074a41c[] = "driver";
static const char string_0074a424[] = "ai_strength_to_aero_drag_spread";
static const char string_0074a444[] = "driver";
static const char string_0074a44c[] = "driver_qualifying_to_traction_circle";
static const char string_0074a474[] = "driver";
static const char string_0074a47c[] = "driver_qualifying_to_aero_drag";
static const char string_0074a49c[] = "driver";
static const char string_0074a4a4[] = "driver_qualifying_to_engine_power";
static const char string_0074a4c8[] = "driver";
static const char string_0074a4d0[] = "driver_roadcourse_to_traction_circle";
static const char string_0074a4f8[] = "driver";
static const char string_0074a500[] = "driver_shorttrack_to_traction_circle";
static const char string_0074a528[] = "driver";
static const char string_0074a530[] = "driver_speedway_to_traction_circle";
static const char string_0074a554[] = "driver";
static const char string_0074a55c[] = "driver_superspeedway_to_traction_circle";
static const char string_0074a584[] = "driver";
static const char string_0074a58c[] = "vehicle_aero_to_aero_drag";
static const char string_0074a5a8[] = "driver";
static const char string_0074a5b0[] = "vehicle_engine_to_engine_power";
static const char string_0074a5d0[] = "driver";
static const char string_0074a5d8[] = "vehicle_chassis_to_traction_circle";
static const char string_0074a5fc[] = "driver";
static const char string_0074a604[] = "ai_strength_to_driver_consistency_spread";
static const char string_0074a630[] = "driver";
static const char string_0074a638[] = "driver_consistency";
static const char string_0074a64c[] = "driver";
static const char string_0074a654[] = "driver_consistency_to_driver_commitment_dev";
static const char string_0074a680[] = "driver";
static const char string_0074a688[] = "driver_consistency_to_dlong_lookahead_dev";
static const char string_0074a6b4[] = "driver";
static const char string_0074a6bc[] = "driver_consistency_to_dlat_lookahead_dev";
static const char string_0074a6e8[] = "driver";
static const char string_0074a6f0[] = "driver_consistency_to_left_offset_dev";
static const char string_0074a718[] = "driver";
static const char string_0074a720[] = "pitcrew_speed_to_pitcrew_speed";
static const char string_0074a740[] = "driver";
static const char string_0074a748[] = "pitcrew_consistency_to_pitcrew_consistency";
static const char string_0074a774[] = "driver";
static const char string_0074a77c[] = "driver_finishing_to_driver_consistency";
static const char string_0074a7a4[] = "strategy";
static const char string_0074a7b0[] = "fuel_risk_factor";
static const char string_0074a7c4[] = "strategy";
static const char string_0074a7d0[] = "fuel_stupidity_factor";
static const char string_0074a7e8[] = "strategy";
static const char string_0074a7f4[] = "tire_wear_risk_factor";
static const char string_0074a80c[] = "strategy";
static const char string_0074a818[] = "tire_wear_stupidity_factor";
static const char string_0074a834[] = "strategy";
static const char string_0074a840[] = "lose_lap_to_caution_risk_factor";
static const char string_0074a860[] = "strategy";
static const char string_0074a86c[] = "caution_pitting_cost_base";
static const char string_0074a888[] = "strategy";
static const char string_0074a894[] = "caution_pitting_cost_increase_per_lap";
static const char string_0074a8bc[] = "strategy";
static const char string_0074a8c8[] = "caution_pitting_cost_per_extra_stop";
static const char string_0074a8ec[] = "ASC";
static const char string_0074a8f0[] = "update_interval";
static const char string_0074a900[] = "ASC";
static const char string_0074a904[] = "max_str_delta_neg";
static const char string_0074a918[] = "ASC";
static const char string_0074a91c[] = "max_str_delta_pos";
static const char string_0074a930[] = "ASC";
static const char string_0074a934[] = "kdt1";
static const char string_0074a93c[] = "ASC";
static const char string_0074a940[] = "kdt3_ahead";
static const char string_0074a94c[] = "ASC";
static const char string_0074a950[] = "kdt3_behind";
static const char string_0074a95c[] = "ASC";
static const char string_0074a960[] = "kddt1";
static const char string_0074a968[] = "ASC";
static const char string_0074a96c[] = "kddt3_fast";
static const char string_0074a978[] = "ASC";
static const char string_0074a97c[] = "kddt3_slow";
static const char string_0074a988[] = "ASC";
static const char string_0074a98c[] = "str_min";
static const char string_0074a994[] = "ASC";
static const char string_0074a998[] = "str_max";
static const char string_0074a9a0[] = "ASC";
static const char string_0074a9a4[] = "gain_rate";
static const char string_0074a9b0[] = "ASC";
static const char string_0074a9b4[] = "base_bias_low";
static const char string_0074a9c4[] = "ASC";
static const char string_0074a9c8[] = "base_bias_high";
static const char string_0074a9d8[] = "magic";
static const char string_0074a9e0[] = "display_lone_qualifying";
static const char string_0074a9f8[] = "magic";
static const char string_0074aa00[] = "disable_random_modifiers";
static const char string_0074aa1c[] = "debug";
static const char string_0074aa24[] = "tire_wear_calibration_enable";
static const char string_0074aa44[] = "magic";
static const char string_0074aa4c[] = "parameter_table_magic_number";

CoefficientRecord COEFFICIENT_TABLE[144] = {
    {66, string_007496c4, string_007496cc, nullptr, 0.02f, 0}, // 0x74AA70
    {66, string_007496dc, string_007496e4, nullptr, 0.2f, 0}, // 0x74AA88
    {66, string_007496f4, string_007496fc, nullptr, 2.6f, 0}, // 0x74AAA0
    {66, string_00749714, string_0074971c, nullptr, 5.0f, 0}, // 0x74AAB8
    {66, string_00749738, string_00749740, nullptr, 0.009f, 0}, // 0x74AAD0
    {66, string_00749758, string_00749760, nullptr, 0.01f, 0}, // 0x74AAE8
    {66, string_00749778, string_00749780, nullptr, 0.085f, 0}, // 0x74AB00
    {66, string_00749790, string_00749798, nullptr, 0.28f, 0}, // 0x74AB18
    {66, string_007497a8, string_007497b0, nullptr, 0.007f, 0}, // 0x74AB30
    {66, string_007497c0, string_007497c8, nullptr, 0.09f, 0}, // 0x74AB48
    {66, string_007497d8, string_007497e0, nullptr, 0.1f, 0}, // 0x74AB60
    {66, string_007497f0, string_007497f8, nullptr, 3.0f, 0}, // 0x74AB78
    {66, string_0074980c, string_00749814, nullptr, 4.0f, 0}, // 0x74AB90
    {66, string_00749828, string_00749830, nullptr, 0.016f, 0}, // 0x74ABA8
    {66, string_00749844, string_0074984c, nullptr, 1000.0f, 0}, // 0x74ABC0
    {66, string_00749858, string_00749860, nullptr, 19.0f, 0}, // 0x74ABD8
    {69, string_0074987c, string_00749888, nullptr, 0.32f, 0}, // 0x74ABF0
    {66, string_007498a0, string_007498a8, nullptr, 0.25f, 0}, // 0x74AC08
    {66, string_007498c4, string_007498cc, nullptr, 0.75f, 0}, // 0x74AC20
    {66, string_007498e4, string_007498ec, nullptr, 117.0f, 0}, // 0x74AC38
    {66, string_007498fc, string_00749904, nullptr, 27.0f, 0}, // 0x74AC50
    {66, string_00749914, string_0074991c, nullptr, 0.95f, 0}, // 0x74AC68
    {66, string_0074992c, string_00749934, nullptr, 0.0125f, 0}, // 0x74AC80
    {66, string_00749948, string_0074994c, nullptr, 0.0068058f, 0}, // 0x74AC98
    {66, string_00749960, string_00749964, nullptr, 0.9f, 0}, // 0x74ACB0
    {66, string_00749980, string_0074998c, nullptr, 0.8f, 0}, // 0x74ACC8
    {66, string_007499ac, string_007499b8, nullptr, 0.6f, 0}, // 0x74ACE0
    {66, string_007499d8, string_007499e4, nullptr, 0.15f, 0}, // 0x74ACF8
    {66, string_00749a08, string_00749a14, nullptr, 0.15f, 0}, // 0x74AD10
    {66, string_00749a38, string_00749a44, nullptr, 0.15f, 0}, // 0x74AD28
    {66, string_00749a68, string_00749a74, nullptr, 0.5f, 0}, // 0x74AD40
    {66, string_00749a8c, string_00749a98, nullptr, 0.15f, 0}, // 0x74AD58
    {66, string_00749ab4, string_00749ac0, nullptr, 0.12408f, 0}, // 0x74AD70
    {66, string_00749ae4, string_00749af0, nullptr, 0.12408f, 0}, // 0x74AD88
    {66, string_00749b14, string_00749b20, nullptr, 0.1f, 0}, // 0x74ADA0
    {66, string_00749b38, string_00749b44, nullptr, 0.1f, 0}, // 0x74ADB8
    {66, string_00749b64, string_00749b70, nullptr, 0.3f, 0}, // 0x74ADD0
    {66, string_00749b88, string_00749b94, nullptr, 0.5f, 0}, // 0x74ADE8
    {66, string_00749bb4, string_00749bc0, nullptr, 540.0f, 0}, // 0x74AE00
    {66, string_00749bdc, string_00749be8, nullptr, 6.0f, 0}, // 0x74AE18
    {66, string_00749c04, string_00749c10, nullptr, 2.0f, 0}, // 0x74AE30
    {66, string_00749c2c, string_00749c38, nullptr, 20.0f, 0}, // 0x74AE48
    {66, string_00749c4c, string_00749c58, nullptr, 7.0f, 0}, // 0x74AE60
    {66, string_00749c74, string_00749c80, nullptr, 9.0f, 0}, // 0x74AE78
    {66, string_00749c98, string_00749ca4, nullptr, 5.0f, 0}, // 0x74AE90
    {66, string_00749cbc, string_00749cc8, nullptr, 1.0f, 0}, // 0x74AEA8
    {66, string_00749ce4, string_00749cf0, nullptr, 10.0f, 0}, // 0x74AEC0
    {66, string_00749d04, string_00749d10, nullptr, 5.0f, 0}, // 0x74AED8
    {66, string_00749d2c, string_00749d38, nullptr, 25.0f, 0}, // 0x74AEF0
    {66, string_00749d50, string_00749d5c, nullptr, 2.0f, 0}, // 0x74AF08
    {66, string_00749d74, string_00749d80, nullptr, 2.0f, 0}, // 0x74AF20
    {66, string_00749d94, string_00749da0, nullptr, 2.0f, 0}, // 0x74AF38
    {66, string_00749db4, string_00749dc0, nullptr, 10.0f, 0}, // 0x74AF50
    {66, string_00749dd0, string_00749ddc, nullptr, 0.00053f, 0}, // 0x74AF68
    {66, string_00749dec, string_00749df8, nullptr, 0.0f, 0}, // 0x74AF80
    {66, string_00749e08, string_00749e14, nullptr, 0.0f, 0}, // 0x74AF98
    {66, string_00749e34, string_00749e40, nullptr, 0.0f, 0}, // 0x74AFB0
    {66, string_00749e60, string_00749e6c, nullptr, 7.20000029f, 0}, // 0x74AFC8
    {66, string_00749e84, string_00749e90, nullptr, 0.35f, 0}, // 0x74AFE0
    {66, string_00749eb0, string_00749ebc, nullptr, 0.05f, 0}, // 0x74AFF8
    {66, string_00749edc, string_00749ee8, nullptr, 0.96f, 0}, // 0x74B010
    {66, string_00749f08, string_00749f14, nullptr, 0.57105f, 0}, // 0x74B028
    {69, string_00749f2c, string_00749f38, nullptr, 0.0f, 0}, // 0x74B040
    {69, string_00749f58, string_00749f64, nullptr, 0.0f, 0}, // 0x74B058
    {69, string_00749f84, string_00749f90, nullptr, 60.0f, 0}, // 0x74B070
    {69, string_00749fa8, string_00749fb4, nullptr, 0.94f, 0}, // 0x74B088
    {69, string_00749fc8, string_00749fd4, nullptr, 0.94f, 0}, // 0x74B0A0
    {69, string_00749fe8, string_00749ff4, nullptr, 1.0f, 0}, // 0x74B0B8
    {69, string_0074a000, string_0074a00c, nullptr, 1.0f, 0}, // 0x74B0D0
    {69, string_0074a020, string_0074a02c, nullptr, 1.0f, 0}, // 0x74B0E8
    {69, string_0074a040, string_0074a04c, nullptr, 1.0f, 0}, // 0x74B100
    {69, string_0074a060, string_0074a06c, nullptr, 1.0f, 0}, // 0x74B118
    {69, string_0074a080, string_0074a08c, nullptr, 1.0f, 0}, // 0x74B130
    {69, string_0074a09c, string_0074a0a8, nullptr, 0.7f, 0}, // 0x74B148
    {69, string_0074a0bc, string_0074a0c8, nullptr, 0.7f, 0}, // 0x74B160
    {69, string_0074a0dc, string_0074a0e8, nullptr, 0.78f, 0}, // 0x74B178
    {69, string_0074a100, string_0074a10c, nullptr, 1.0f, 0}, // 0x74B190
    {69, string_0074a124, string_0074a130, nullptr, 1.0f, 0}, // 0x74B1A8
    {69, string_0074a148, string_0074a154, nullptr, 0.4f, 0}, // 0x74B1C0
    {69, string_0074a168, string_0074a174, nullptr, 1.0f, 0}, // 0x74B1D8
    {69, string_0074a188, string_0074a194, nullptr, 0.06f, 0}, // 0x74B1F0
    {69, string_0074a1b0, string_0074a1bc, nullptr, 4.0f, 0}, // 0x74B208
    {69, string_0074a1d8, string_0074a1e4, nullptr, 0.5f, 0}, // 0x74B220
    {69, string_0074a204, string_0074a210, nullptr, 25.0f, 0}, // 0x74B238
    {69, string_0074a22c, string_0074a238, nullptr, 2.0f, 0}, // 0x74B250
    {69, string_0074a24c, string_0074a258, nullptr, 1.7f, 0}, // 0x74B268
    {69, string_0074a270, string_0074a27c, nullptr, 1.4f, 0}, // 0x74B280
    {69, string_0074a294, string_0074a2a0, nullptr, 1.8f, 0}, // 0x74B298
    {69, string_0074a2b0, string_0074a2bc, nullptr, 1000.0f, 0}, // 0x74B2B0
    {69, string_0074a2d0, string_0074a2dc, nullptr, 2.0f, 0}, // 0x74B2C8
    {69, string_0074a2e8, string_0074a2f4, nullptr, 0.6f, 0}, // 0x74B2E0
    {69, string_0074a304, string_0074a310, nullptr, 10.8f, 0}, // 0x74B2F8
    {69, string_0074a32c, string_0074a338, nullptr, 10.8f, 0}, // 0x74B310
    {66, string_0074a350, string_0074a358, nullptr, 1.0f, 0}, // 0x74B328
    {66, string_0074a378, string_0074a380, nullptr, 0.3f, 0}, // 0x74B340
    {66, string_0074a39c, string_0074a3a4, nullptr, 0.2f, 0}, // 0x74B358
    {66, string_0074a3c0, string_0074a3c8, nullptr, 8.0f, 0}, // 0x74B370
    {66, string_0074a3f0, string_0074a3f8, nullptr, 4.0f, 0}, // 0x74B388
    {66, string_0074a41c, string_0074a424, nullptr, 4.0f, 0}, // 0x74B3A0
    {66, string_0074a444, string_0074a44c, nullptr, 0.02f, 0}, // 0x74B3B8
    {66, string_0074a474, string_0074a47c, nullptr, 0.03f, 0}, // 0x74B3D0
    {66, string_0074a49c, string_0074a4a4, nullptr, 0.015f, 0}, // 0x74B3E8
    {66, string_0074a4c8, string_0074a4d0, nullptr, 0.03f, 0}, // 0x74B400
    {66, string_0074a4f8, string_0074a500, nullptr, 0.03f, 0}, // 0x74B418
    {66, string_0074a528, string_0074a530, nullptr, 0.03f, 0}, // 0x74B430
    {66, string_0074a554, string_0074a55c, nullptr, 0.03f, 0}, // 0x74B448
    {66, string_0074a584, string_0074a58c, nullptr, 0.13f, 0}, // 0x74B460
    {66, string_0074a5a8, string_0074a5b0, nullptr, 0.07f, 0}, // 0x74B478
    {66, string_0074a5d0, string_0074a5d8, nullptr, 0.05f, 0}, // 0x74B490
    {66, string_0074a5fc, string_0074a604, nullptr, 3.0f, 0}, // 0x74B4A8
    {66, string_0074a630, string_0074a638, nullptr, 0.95f, 0}, // 0x74B4C0
    {66, string_0074a64c, string_0074a654, nullptr, 0.03f, 0}, // 0x74B4D8
    {66, string_0074a680, string_0074a688, nullptr, 0.4f, 0}, // 0x74B4F0
    {66, string_0074a6b4, string_0074a6bc, nullptr, 0.75f, 0}, // 0x74B508
    {66, string_0074a6e8, string_0074a6f0, nullptr, 0.08f, 0}, // 0x74B520
    {66, string_0074a718, string_0074a720, nullptr, 0.1f, 0}, // 0x74B538
    {66, string_0074a740, string_0074a748, nullptr, 0.9f, 0}, // 0x74B550
    {66, string_0074a774, string_0074a77c, nullptr, 0.4f, 0}, // 0x74B568
    {66, string_0074a7a4, string_0074a7b0, nullptr, 16.0f, 0}, // 0x74B580
    {66, string_0074a7c4, string_0074a7d0, nullptr, 8.0f, 0}, // 0x74B598
    {66, string_0074a7e8, string_0074a7f4, nullptr, 3.0f, 0}, // 0x74B5B0
    {66, string_0074a80c, string_0074a818, nullptr, 10.0f, 0}, // 0x74B5C8
    {66, string_0074a834, string_0074a840, nullptr, 30.0f, 0}, // 0x74B5E0
    {66, string_0074a860, string_0074a86c, nullptr, 5.0f, 0}, // 0x74B5F8
    {66, string_0074a888, string_0074a894, nullptr, 40.0f, 0}, // 0x74B610
    {66, string_0074a8bc, string_0074a8c8, nullptr, 80.0f, 0}, // 0x74B628
    {66, string_0074a8ec, string_0074a8f0, nullptr, 180.0f, 0}, // 0x74B640
    {66, string_0074a900, string_0074a904, nullptr, 0.04f, 0}, // 0x74B658
    {66, string_0074a918, string_0074a91c, nullptr, 0.08f, 0}, // 0x74B670
    {66, string_0074a930, string_0074a934, nullptr, 0.0013f, 0}, // 0x74B688
    {66, string_0074a93c, string_0074a940, nullptr, 3.5E-07f, 0}, // 0x74B6A0
    {66, string_0074a94c, string_0074a950, nullptr, 6E-07f, 0}, // 0x74B6B8
    {66, string_0074a95c, string_0074a960, nullptr, 1.0f, 0}, // 0x74B6D0
    {66, string_0074a968, string_0074a96c, nullptr, 200.0f, 0}, // 0x74B6E8
    {66, string_0074a978, string_0074a97c, nullptr, 200.0f, 0}, // 0x74B700
    {66, string_0074a988, string_0074a98c, nullptr, 0.5f, 0}, // 0x74B718
    {66, string_0074a994, string_0074a998, nullptr, 1.3f, 0}, // 0x74B730
    {66, string_0074a9a0, string_0074a9a4, nullptr, 0.00555555569f, 0}, // 0x74B748
    {66, string_0074a9b0, string_0074a9b4, nullptr, 0.05f, 0}, // 0x74B760
    {66, string_0074a9c4, string_0074a9c8, nullptr, 0.01f, 0}, // 0x74B778
    {66, string_0074a9d8, string_0074a9e0, nullptr, 0.0f, 0}, // 0x74B790
    {66, string_0074a9f8, string_0074aa00, nullptr, 0.0f, 0}, // 0x74B7A8
    {66, string_0074aa1c, string_0074aa24, nullptr, 0.0f, 0}, // 0x74B7C0
    {66, string_0074aa44, string_0074aa4c, nullptr, 1234.0f, 0}, // 0x74B7D8
};
#undef COEFFICIENT_TABLE

}

