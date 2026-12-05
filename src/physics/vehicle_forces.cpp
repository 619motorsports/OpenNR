#include "vehicle_forces.h"
#include "multibody_solver.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

// ---------------------------------------------------------------------------
// External runtime symbols from nr2003::core / nr2003::network / nr::physics.
// ---------------------------------------------------------------------------
namespace nr2003::core {
extern std::uint32_t employ_roof_flaps_0071f904;

std::int32_t __cdecl selected_server_model_0055ab00();
std::uint8_t* __cdecl server_model_interface_00562f70(std::uint32_t index);
std::uint8_t __cdecl get_stability_assist_005501d0();
bool __cdecl in_background_005f8870();
float __cdecl session_packet_value_005486a0(void* packet, std::uint32_t index);

struct TrackFrameController {
    void __thiscall query_0051a870(void* output, std::uint32_t blend_bits, std::uint32_t input_bits);
};
} // namespace nr2003::core

namespace nr2003::network {
void __cdecl lock_protected_005f5890(void* lock);
void __cdecl unlock_protected_005f58a0(void* lock);
std::uint8_t* __cdecl selected_double_controller_0051a000();

struct ProtectedDoubleConfiguration {
    std::uint32_t* __thiscall field_00557d60(std::uint32_t index);
};
} // namespace nr2003::network

namespace nr::physics {

// Slice 3 (vehicle_tire_setup.h) shared callbacks & .data tables/handles.
void __cdecl export_vehicle_telemetry_00560300(void* args);
void __cdecl record_wheel_brake_0055e450(void* args);
void __cdecl record_wheel_brake_0055e460(void* args);
void __cdecl record_wheel_brake_0055e470(void* args);
void __cdecl record_wheel_brake_0055e480(void* args);

extern std::int32_t aero_roof_flap_countdown_0074e090;
extern float* sym_wind_vec_0074e094[3];
extern float* setup_swaybar_handles_0074e788[2];
extern LookupTable1D* spring_tables_0074e27c[4];
extern LookupTable1D* shock_tables_0074e72c[4];
extern float diff_speed_scale_0074e860;

// Existing physics module helpers.
std::uint8_t* __cdecl get_model_record_004f5970(std::int32_t index);
float __cdecl get_damage_scale_00547ec0();
void __cdecl normalize_track_vector_005f6a70(float* vector_arg);

namespace {

inline std::uint32_t float_to_bits(float v) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &v, sizeof(bits));
    return bits;
}

template <typename T>
inline T& ptr_field(void* base, std::size_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

template <typename T>
inline const T& ptr_cfield(const void* base, std::size_t offset) {
    return *reinterpret_cast<const T*>(static_cast<const std::uint8_t*>(base) + offset);
}

inline void* ptr_off(void* base, std::size_t offset) {
    return static_cast<std::uint8_t*>(base) + offset;
}

// ---------------------------------------------------------------------------
// Stock .rdata / .data constants & static 1D lookup tables.
// ---------------------------------------------------------------------------

// Gravity constant and 3-vector handle {0, 0, -9.80665} (Main 0074E73C, 0074E74C..0074E754).
float kGravityZVal_0074e73c = -9.806650162f;

inline float** gravity_vec_handle_0074e74c() {
    static float* vec[3] = { nullptr, nullptr, &kGravityZVal_0074e73c };
    if (vec[0] == nullptr) {
        vec[0] = sym_const_zero_0074fd80;
        vec[1] = sym_const_zero_0074fd80;
    }
    return vec;
}

// Static scalar constant handles (Main 0074E790..0074E880).
float kBrakeBaseDrag_0074e790 = 10.0f;
float kBrakeQuadDrag_0074e794 = 0.0001f;
float* kBrakeBaseDragHandle_0074e798 = &kBrakeBaseDrag_0074e790;
float* kBrakeQuadDragHandle_0074e79c = &kBrakeQuadDrag_0074e794;

float kDrivelineDrag_0074e848 = -0.03f;
float* kDrivelineDragHandle_0074e84c = &kDrivelineDrag_0074e848;

float kClutchMaxTorque_0074e850 = 1500.0f;
float* kClutchMaxTorqueHandle_0074e854 = &kClutchMaxTorque_0074e850;

float kBottomingHalf_0074e87c = 0.5f;
float* kBottomingHalfHandle_0074e880 = &kBottomingHalf_0074e87c;

// Dynamic BSS float handles (Main 0074E788->00C0843C, 0074E78C->00C08440,
// 0074E858->00C08718, 0074E85C->00C0871C, 0074E864->00C08344).
inline float** swaybar_k_handle_0074e788(std::int32_t bar_index) {
    if (setup_swaybar_handles_0074e788[0] == nullptr) {
        setup_swaybar_handles_0074e788[0] = &mb_field<float>(0x00c0843cu);
        setup_swaybar_handles_0074e788[1] = &mb_field<float>(0x00c08440u);
    }
    return &setup_swaybar_handles_0074e788[bar_index];
}

inline float** clutch_inv_inertia_handle_0074e858() {
    static float* h = nullptr;
    if (h == nullptr) h = &mb_field<float>(0x00c08718u);
    return &h;
}

inline float** diff_inv_inertia_handle_0074e85c() {
    static float* h = nullptr;
    if (h == nullptr) h = &mb_field<float>(0x00c0871cu);
    return &h;
}

inline float** rear_half_track_handle_0074e864() {
    static float* h = nullptr;
    if (h == nullptr) h = &mb_field<float>(0x00c08344u);
    return &h;
}

// Per-wheel brake telemetry callback table (Main 0074E86C..0074E878).
const SymCallbackFn kWheelBrakeCallbacks_0074e86c[4] = {
    &record_wheel_brake_0055e450,
    &record_wheel_brake_0055e460,
    &record_wheel_brake_0055e470,
    &record_wheel_brake_0055e480,
};

// Zero 3-vector fallback for collision wrench (Main 006F5990).
const float kZeroVec3_006f5990[3] = { 0.0f, 0.0f, 0.0f };

// Driver head spring/damper 1D lookup tables (Main 006F5BE0..006F5CBC).
struct HeadLookupTable {
    float x_min;
    float inv_step;
    std::int32_t max_index;
    float values[11];
};

const HeadLookupTable kHeadSpringXY_006f5be0 = {
    -0.2f, 25.0f, 9,
    { 900.0f, 500.0f, 300.0f, 140.0f, 70.0f, 0.0f, -70.0f, -140.0f, -300.0f, -500.0f, -900.0f }
};

const HeadLookupTable kHeadDamperXY_006f5c18 = {
    -0.2f, 25.0f, 9,
    { 40.0f, 20.0f, 10.0f, 5.0f, 2.5f, 0.0f, -2.5f, -5.0f, -10.0f, -20.0f, -40.0f }
};

const HeadLookupTable kHeadSpringZ_006f5c50 = {
    -0.2f, 25.0f, 9,
    { 1800.0f, 1000.0f, 600.0f, 280.0f, 140.0f, 0.0f, -140.0f, -280.0f, -600.0f, -1000.0f, -1800.0f }
};

const HeadLookupTable kHeadDamperZ_006f5c88 = {
    -0.2f, 25.0f, 9,
    { 85.0f, 43.0f, 21.0f, 10.6f, 5.3f, 0.0f, -5.3f, -10.6f, -21.0f, -43.0f, -85.0f }
};

// Gear index mapping table (Main 006F5D84..006F5DA0).
const std::int32_t kGearMap_006f5d84[8] = { 0, 4, 1, 1, 2, 2, 3, 3 };

// Stability control speed-blended constants (Main 0074DECC..0074DF0C).
constexpr float kStabMinSpeed_0074decc = 8.8888893f;
constexpr float kStabLowSpeed_0074ded0 = 20.0f;
constexpr float kStabHighSpeed_0074ded4 = 66.666664f;
constexpr float kStabDeadbandLow_0074ded8 = 0.10471976f;   // 6 deg
constexpr float kStabDeadbandHigh_0074dedc = 0.06981317f;  // 4 deg
constexpr float kStabYawGainLow_0074dee0 = 50000.0f;
constexpr float kStabYawGainHigh_0074dee4 = 30000.0f;
constexpr float kStabMaxYawLow_0074dee8 = 3200.0f;
constexpr float kStabMaxYawHigh_0074deec = 2000.0f;
constexpr float kStabDragAngleLow_0074def0 = 3.1415927f;
constexpr float kStabDragAngleHigh_0074def4 = 3.1415927f;
constexpr float kStabMinDragLow_0074def8 = -7500.0f;
constexpr float kStabMinDragHigh_0074defc = -5000.0f;
constexpr float kStabYawDragLow_0074df00 = -7.0f;
constexpr float kStabYawDragHigh_0074df04 = -6.0f;
constexpr float kStabDownforceLow_0074df08 = 0.2f;
constexpr float kStabDownforceHigh_0074df0c = 0.25f;

// ---------------------------------------------------------------------------
// Aerodynamics table evaluation helpers (Main 00410630..00410A88, 00410BA0).
// ---------------------------------------------------------------------------

// Main 00410630: drag vs yaw + roof flap contribution.
float aero_drag_yaw_00410630(const std::uint8_t* p, float yaw) {
    const float base = eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0xec), yaw);
    const float flap = eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0xf0), yaw);
    return base + flap * mb_field<float>(0x007636e4u);
}

// Main 00410670: side force vs yaw.
float aero_side_yaw_00410670(const std::uint8_t* p, float yaw) {
    return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0xf4), yaw);
}

// Main 00410690: lift vs yaw + roof flap contribution.
float aero_lift_yaw_00410690(const std::uint8_t* p, float yaw) {
    const float base = eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0xf8), yaw);
    const float flap = eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0xfc), yaw);
    return base + flap * mb_field<float>(0x007636e4u);
}

// Main 004106D0: roll moment vs yaw.
float aero_roll_m_yaw_004106d0(const std::uint8_t* p, float yaw) {
    return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x100), yaw);
}

// Main 004106F0: pitch moment vs yaw + roof flap contribution.
float aero_pitch_m_yaw_004106f0(const std::uint8_t* p, float yaw) {
    const float base = eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x104), yaw);
    const float flap = eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x108), yaw);
    return base + flap * mb_field<float>(0x007636e4u);
}

// Main 00410730: yaw moment vs yaw.
float aero_yaw_m_yaw_00410730(const std::uint8_t* p, float yaw) {
    return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x10c), yaw);
}

// Main 00410750: drag vs pitch (fine table within +/-10 deg, coarse outside).
float aero_drag_pitch_00410750(const std::uint8_t* p, float pitch) {
    if (pitch >= -0.17453299f && pitch <= 0.17453299f)
        return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x114), pitch);
    return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x110), pitch);
}

// Main 004107B0: lift vs pitch & yaw (forward fine/coarse vs backward).
float aero_lift_pitch_yaw_004107b0(const std::uint8_t* p, float pitch, float yaw) {
    if (yaw > -1.570797f && yaw < 1.570797f) {
        if (pitch >= -0.17453299f && pitch <= 0.17453299f)
            return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x120), pitch);
        return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x118), pitch);
    }
    return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x11c), pitch);
}

// Main 00410850: pitch moment vs pitch (fine table within +/-10 deg, coarse outside).
float aero_pitch_m_pitch_00410850(const std::uint8_t* p, float pitch) {
    if (pitch >= -0.17453299f && pitch <= 0.17453299f)
        return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x128), pitch);
    return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x124), pitch);
}

// Main 004108B0 / 004108D0 / 004108F0: ground-effect ride-height tables.
float aero_drag_rh_004108b0(const std::uint8_t* p, float rh_eff) {
    return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x12c), rh_eff);
}

float aero_lift_rh_004108d0(const std::uint8_t* p, float rh_eff) {
    return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x130), rh_eff);
}

float aero_pitch_m_rh_004108f0(const std::uint8_t* p, float rh_eff) {
    return eval_table_1d_005677d1(ptr_cfield<const void*>(p, 0x134), rh_eff);
}

// Main 00410910: accumulate aero penalties from 11 body damage regions.
void eval_aero_damage_00410910(
    const std::uint8_t* model, float* out_drag, float* out_lift,
    float* out_pitch, float* out_yaw) {
    *out_drag = 0.0f;
    *out_lift = 0.0f;
    *out_pitch = 0.0f;
    *out_yaw = 0.0f;

    float scale = get_damage_scale_00547ec0();
    if (scale <= 0.5f)
        scale = 0.5f;

    const auto* const params = ptr_cfield<const std::uint8_t*>(model, 0x58a);
    const auto* const tbl_drag = ptr_cfield<const float*>(params, 0x138);
    const auto* const tbl_lift = ptr_cfield<const float*>(params, 0x13c);
    const auto* const tbl_pitch = ptr_cfield<const float*>(params, 0x140);
    const auto* const tbl_yaw = ptr_cfield<const float*>(params, 0x144);
    const auto* const regions = reinterpret_cast<const float*>(model + 0x14a3);

    for (int i = 0; i < 11; ++i) {
        const float dmg = regions[i];
        const int idx = i * 2;
        if (dmg == 2.0f) {
            *out_drag += tbl_drag[idx + 1];
            *out_lift += tbl_lift[idx + 1];
            *out_pitch += tbl_pitch[idx + 1];
            *out_yaw += tbl_yaw[idx + 1];
        } else {
            *out_drag += dmg * tbl_drag[idx];
            *out_lift += dmg * tbl_lift[idx];
            *out_pitch += dmg * tbl_pitch[idx];
            *out_yaw += dmg * tbl_yaw[idx];
        }
    }

    *out_drag *= scale;
    *out_lift *= scale;
    *out_pitch *= scale;
    *out_yaw *= scale;
}

// Main 00410BA0: integrate roof flap deployment angle (007636E4) and velocity (007636E0).
void step_roof_flaps_00410ba0(
    const std::uint8_t* car_params, float /*pitch*/, float yaw, float dynamic_pressure, float dt) {
    const float lift_yaw = eval_table_1d_005677d1(ptr_cfield<const void*>(car_params, 0xf8), yaw);
    float& vel = mb_field<float>(0x007636e0u);
    float& pos = mb_field<float>(0x007636e4u);

    vel += (((lift_yaw - 1.5f) * dynamic_pressure * 0.01f) - 3.0f) * dt * 0.13333334f;
    pos += vel;
    if (pos > 1.0f) {
        pos = 1.0f;
        vel = 0.0f;
    } else if (pos <= 0.0f) {
        pos = 0.0f;
        vel = 0.0f;
    }
}

} // namespace

// ---------------------------------------------------------------------------
// Suspension position query & fuel body mass update (Main 00560550, 005605C0).
// ---------------------------------------------------------------------------

float __cdecl get_wheel_suspension_pos_00560550(std::uint32_t wheel_index) {
    switch (wheel_index) {
    case 0: {
        auto* const lf = mb_field<std::uint8_t*>(0x00c084c0u);
        return ptr_field<float>(lf, 0x4c);
    }
    case 1: {
        auto* const rf = mb_field<std::uint8_t*>(0x00c08310u);
        return ptr_field<float>(rf, 0x4c);
    }
    case 2: {
        auto* const lr = mb_field<std::uint8_t*>(0x00c084b4u);
        auto* const axle = mb_field<std::uint8_t*>(0x00c08254u);
        return ptr_field<float>(lr, 0x4c) + ptr_field<float>(axle, 0x4c) + mb_field<float>(0x00c0869cu);
    }
    case 3: {
        auto* const rr = mb_field<std::uint8_t*>(0x00c084b8u);
        auto* const axle = mb_field<std::uint8_t*>(0x00c08254u);
        return ptr_field<float>(rr, 0x4c) + ptr_field<float>(axle, 0x4c) - mb_field<float>(0x00c0869cu);
    }
    default:
        return 0.0f;
    }
}

void __cdecl update_fuel_body_mass_005605c0() {
    const auto sel = static_cast<std::uint32_t>(nr2003::core::selected_server_model_0055ab00());
    auto* const model = nr2003::core::server_model_interface_00562f70(sel);
    const auto* const car_params = ptr_cfield<const std::uint8_t*>(model, 0x58a);

    void* const lock = ptr_off(model, 0x524);
    nr2003::network::lock_protected_005f5890(lock);
    const auto* const key_words = ptr_cfield<const std::uint32_t*>(model, 0x520);
    const auto* const val_words = ptr_cfield<const std::uint32_t*>(model, 0x518);
    std::uint32_t decoded[2];
    decoded[0] = val_words[0] ^ key_words[0];
    decoded[1] = val_words[1] ^ key_words[1];
    nr2003::network::unlock_protected_005f58a0(lock);

    double fuel_double = 0.0;
    std::memcpy(&fuel_double, decoded, sizeof(fuel_double));
    const float fuel_mass = static_cast<float>(fuel_double);
    const float fuel_inertia = fuel_mass * ptr_cfield<float>(car_params, 0x28);
    multibody_set_body_inertia_005b4840(
        mb_field<void*>(0x00c08234u), fuel_mass, fuel_inertia, fuel_inertia, fuel_inertia);
}

void __cdecl vehicle_forces_noop_00560650() {}
void __cdecl vehicle_forces_noop_00560660() {}
std::uint32_t __cdecl vehicle_forces_zero_00560670() { return 0; }

// ---------------------------------------------------------------------------
// Master vehicle force list (Main 00560680).
// ---------------------------------------------------------------------------

void __cdecl eval_vehicle_forces_00560680() {
    eval_collision_force_005607f0();
    eval_body_gravity_chassis_00560710();
    eval_body_gravity_ballast_00560780();
    eval_body_gravity_fuel_00560790();
    eval_body_gravity_lf_005607a0();
    eval_body_gravity_rf_005607b0();
    eval_body_gravity_lr_005607c0();
    eval_body_gravity_rr_005607d0();
    eval_body_gravity_axle_005607e0();
    eval_aero_forces_00561960();
    eval_stability_forces_00561d90();
    eval_front_swaybar_00560c10();
    eval_lf_spring_shock_00560b20();
    eval_rf_spring_shock_00560bf0();
    eval_rear_axle_springs_005608d0();
    eval_engine_torque_00560d30();
    eval_driveline_drag_00560e00();
    eval_clutch_torque_00560e80();
    eval_lf_brake_00561090();
    eval_rf_brake_00561230();
    eval_lr_brake_00561250();
    eval_rr_brake_00561270();
    eval_differential_00561290();
    eval_driver_head_005615c0();
    eval_chassis_bottoming_00561710();
    sym_emit_call_0057cc10(&export_vehicle_telemetry_00560300);
}

// ---------------------------------------------------------------------------
// Body gravity & external collision wrench (Main 00560710..005608CE, 00550880).
// ---------------------------------------------------------------------------

void __cdecl apply_body_gravity_00560720(void* body) {
    void* const wrench = mb_cell(0x00c0825cu);
    sym_vec6_copy_005b7fe0(wrench, sym_vec6_zero_006f746c);
    sym_vec3_scale_005b7df0(wrench, ptr_off(body, 0x125), gravity_vec_handle_0074e74c());
    sym_mat3_transpose_mul_vec3_005b87c0(wrench, ptr_off(body, 0x309), wrench);
    void* const body_wrench = ptr_off(body, 0x39d);
    sym_vec6_add_005b8040(body_wrench, body_wrench, wrench);
}

void __cdecl eval_body_gravity_chassis_00560710() { apply_body_gravity_00560720(mb_field<void*>(0x00c08378u)); }
void __cdecl eval_body_gravity_ballast_00560780() { apply_body_gravity_00560720(mb_field<void*>(0x00c084bcu)); }
void __cdecl eval_body_gravity_fuel_00560790() { apply_body_gravity_00560720(mb_field<void*>(0x00c08234u)); }
void __cdecl eval_body_gravity_lf_005607a0() { apply_body_gravity_00560720(mb_field<void*>(0x00c084f0u)); }
void __cdecl eval_body_gravity_rf_005607b0() { apply_body_gravity_00560720(mb_field<void*>(0x00c082e0u)); }
void __cdecl eval_body_gravity_lr_005607c0() { apply_body_gravity_00560720(mb_field<void*>(0x00c084b4u)); }
void __cdecl eval_body_gravity_rr_005607d0() { apply_body_gravity_00560720(mb_field<void*>(0x00c084b8u)); }
void __cdecl eval_body_gravity_axle_005607e0() { apply_body_gravity_00560720(mb_field<void*>(0x00c08254u)); }

void __cdecl get_selected_car_collision_wrench_00550880(const float** out_force, const float** out_torque) {
    std::uint8_t* record = nullptr;
    if (nr2003::core::in_background_005f8870()) {
        const auto sel = static_cast<std::uint32_t>(nr2003::core::selected_server_model_0055ab00());
        auto* const model = nr2003::core::server_model_interface_00562f70(sel);
        if (model != nullptr && ptr_field<std::uint32_t>(model, 4) != 0) {
            const auto idx = static_cast<std::uint32_t>(nr2003::core::selected_server_model_0055ab00());
            record = mb_cell(0x00c08874u) + idx * 0x32cu;
        }
    }
    if (record == nullptr && !nr2003::core::in_background_005f8870()) {
        const auto sel = nr2003::core::selected_server_model_0055ab00();
        auto* const model = get_model_record_004f5970(sel);
        if (model != nullptr && ptr_field<std::uint32_t>(model, 4) != 0) {
            const auto idx = static_cast<std::uint32_t>(nr2003::core::selected_server_model_0055ab00());
            record = mb_cell(0x00b32eecu) + idx * 0x32cu;
        }
    }

    if (record != nullptr) {
        *out_force = reinterpret_cast<const float*>(record + 0x160);
        *out_torque = reinterpret_cast<const float*>(record + 0x16c);
    } else {
        *out_force = kZeroVec3_006f5990;
        *out_torque = kZeroVec3_006f5990;
    }
}

void __cdecl read_collision_wrench_cb_00560870(void* args) {
    const float* force = nullptr;
    const float* torque = nullptr;
    get_selected_car_collision_wrench_00550880(&force, &torque);

    auto** const out = static_cast<float**>(args);
    *out[0] = force[0];
    *out[1] = force[1];
    *out[2] = force[2];
    *out[3] = torque[0];
    *out[4] = torque[1];
    *out[5] = torque[2];
}

void __cdecl eval_collision_force_005607f0() {
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08320u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08324u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08328u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c0832cu));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08330u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08334u));
    sym_emit_call_0057cc10(&read_collision_wrench_cb_00560870);

    void* const chassis = mb_field<void*>(0x00c08378u);
    sym_mat3_transpose_mul_vec3_005b87c0(mb_cell(0x00c0832cu), ptr_off(chassis, 0x339), mb_cell(0x00c0832cu));
    void* const chassis_wrench = ptr_off(chassis, 0x39d);
    sym_vec6_add_005b8040(chassis_wrench, chassis_wrench, mb_cell(0x00c08320u));
}

// ---------------------------------------------------------------------------
// Rear axle springs/shocks/rollbar, front springs/shocks, swaybar
// (Main 005608D0..00560D2A).
// ---------------------------------------------------------------------------

void __cdecl eval_rear_axle_springs_005608d0() {
    void* const wrench = mb_cell(0x00c083ecu);
    sym_vec6_copy_005b7fe0(wrench, sym_vec6_zero_006f746c);

    void* const axle = mb_field<void*>(0x00c08254u);
    float** const half_track = rear_half_track_handle_0074e864();

    sym_mul(mb_cell(0x00c08570u), ptr_off(axle, 0x35d), half_track);
    sym_sub(mb_cell(0x00c08480u), ptr_off(axle, 0x35d), mb_cell(0x00c08280u));
    sym_mul(mb_cell(0x00c083f8u), swaybar_k_handle_0074e788(1), mb_cell(0x00c08480u));
    sym_mul(mb_cell(0x00c08314u), ptr_off(axle, 0x391), half_track);

    // Left rear spring + shock.
    sym_add(mb_cell(0x00c08480u), ptr_off(axle, 0x2d5), mb_cell(0x00c08570u));
    sym_table_lookup_0057cc40(mb_cell(0x00c083f4u), spring_tables_0074e27c[2], mb_cell(0x00c08480u));
    sym_add(mb_cell(0x00c08668u), ptr_off(axle, 0x38d), mb_cell(0x00c08314u));
    sym_table_lookup_0057cc40(mb_cell(0x00c08480u), shock_tables_0074e72c[2], mb_cell(0x00c08668u));
    sym_add(mb_cell(0x00c083f4u), mb_cell(0x00c083f4u), mb_cell(0x00c08480u));
    sym_mul(mb_cell(0x00c083f8u), mb_cell(0x00c083f4u), half_track);

    // Right rear spring + shock (with wedge offset at 00C08664).
    sym_sub(mb_cell(0x00c08480u), ptr_off(axle, 0x2d5), mb_cell(0x00c08570u));
    sym_sub(mb_cell(0x00c08480u), mb_cell(0x00c08480u), mb_cell(0x00c08664u));
    sym_table_lookup_0057cc40(mb_cell(0x00c0851cu), spring_tables_0074e27c[3], mb_cell(0x00c08480u));
    sym_sub(mb_cell(0x00c08668u), ptr_off(axle, 0x38d), mb_cell(0x00c08314u));
    sym_table_lookup_0057cc40(mb_cell(0x00c08480u), shock_tables_0074e72c[3], mb_cell(0x00c08668u));
    sym_add(mb_cell(0x00c0851cu), mb_cell(0x00c0851cu), mb_cell(0x00c08480u));

    // Combine LR + RR forces and roll torques, apply action/reaction to axle & chassis.
    sym_add(mb_cell(0x00c083f4u), mb_cell(0x00c083f4u), mb_cell(0x00c0851cu));
    sym_mul(mb_cell(0x00c08480u), mb_cell(0x00c0851cu), half_track);
    sym_sub(mb_cell(0x00c083f8u), mb_cell(0x00c083f8u), mb_cell(0x00c08480u));

    void* const axle_wrench = ptr_off(axle, 0x39d);
    sym_vec6_add_005b8040(axle_wrench, axle_wrench, wrench);
    sym_mat6_mul_vec6_005b8fd0(wrench, ptr_off(axle, 0x3e5), wrench);
    void* const chassis_wrench = ptr_off(mb_field<void*>(0x00c08378u), 0x39d);
    sym_vec6_sub_005b8080(chassis_wrench, chassis_wrench, wrench);
}

void __cdecl eval_front_spring_shock_00560b40(void* body, std::int32_t side) {
    void* const wrench = mb_cell(0x00c082bcu);
    sym_vec6_copy_005b7fe0(wrench, sym_vec6_zero_006f746c);
    sym_table_lookup_0057cc40(mb_cell(0x00c082c4u), spring_tables_0074e27c[side], ptr_off(body, 0x2d5));
    sym_table_lookup_0057cc40(mb_cell(0x00c08484u), shock_tables_0074e72c[side], ptr_off(body, 0x38d));
    sym_add(mb_cell(0x00c082c4u), mb_cell(0x00c082c4u), mb_cell(0x00c08484u));

    void* const body_wrench = ptr_off(body, 0x39d);
    sym_vec6_add_005b8040(body_wrench, body_wrench, wrench);
    sym_mat6_mul_vec6_005b8fd0(wrench, ptr_off(body, 0x3e5), wrench);
    void* const chassis_wrench = ptr_off(mb_field<void*>(0x00c08378u), 0x39d);
    sym_vec6_sub_005b8080(chassis_wrench, chassis_wrench, wrench);
}

void __cdecl eval_lf_spring_shock_00560b20() {
    eval_front_spring_shock_00560b40(mb_field<void*>(0x00c084c0u), 0);
}

void __cdecl eval_rf_spring_shock_00560bf0() {
    eval_front_spring_shock_00560b40(mb_field<void*>(0x00c08310u), 1);
}

void __cdecl eval_swaybar_00560c30(void* left_body, void* right_body, std::int32_t bar_index) {
    void* const wrench = mb_cell(0x00c08468u);
    void* const reaction = mb_cell(0x00c08424u);
    sym_vec6_copy_005b7fe0(wrench, sym_vec6_zero_006f746c);

    sym_sub(mb_cell(0x00c085c4u), ptr_off(left_body, 0x2d5), ptr_off(right_body, 0x2d5));
    sym_sub(mb_cell(0x00c085c4u), mb_cell(0x00c085c4u), mb_cell(0x00c0867cu));
    sym_mul(mb_cell(0x00c08470u), swaybar_k_handle_0074e788(bar_index), mb_cell(0x00c085c4u));

    void* const left_wrench = ptr_off(left_body, 0x39d);
    sym_vec6_add_005b8040(left_wrench, left_wrench, wrench);
    sym_mat6_mul_vec6_005b8fd0(reaction, ptr_off(left_body, 0x3e5), wrench);
    void* const chassis_wrench = ptr_off(mb_field<void*>(0x00c08378u), 0x39d);
    sym_vec6_sub_005b8080(chassis_wrench, chassis_wrench, reaction);

    void* const right_wrench = ptr_off(right_body, 0x39d);
    sym_vec6_sub_005b8080(right_wrench, right_wrench, wrench);
    sym_mat6_mul_vec6_005b8fd0(reaction, ptr_off(right_body, 0x3e5), wrench);
    sym_vec6_add_005b8040(chassis_wrench, chassis_wrench, reaction);
}

void __cdecl eval_front_swaybar_00560c10() {
    eval_swaybar_00560c30(mb_field<void*>(0x00c084c0u), mb_field<void*>(0x00c08310u), 0);
}

// ---------------------------------------------------------------------------
// Engine torque, driveline drag, clutch (Main 00560D30..0056108F).
// ---------------------------------------------------------------------------

void __cdecl eval_engine_torque_cb_00560dd0(void* args) {
    auto* const words = static_cast<std::uint32_t*>(args);
    void* const out_torque = reinterpret_cast<void*>(static_cast<std::uintptr_t>(words[0]));
    const std::uint32_t throttle_bits = words[1];
    float omega = 0.0f;
    std::memcpy(&omega, &words[2], sizeof(omega));
    const float rpm = omega * 9.549300193786621f; // 60 / (2*pi) (Main 006F5CE8)

    auto* const ctrl = reinterpret_cast<nr2003::core::TrackFrameController*>(
        nr2003::network::selected_double_controller_0051a000());
    ctrl->query_0051a870(out_torque, throttle_bits, float_to_bits(rpm));
}

void __cdecl eval_engine_torque_00560d30() {
    void* const wrench = mb_cell(0x00c083d4u);
    sym_vec6_copy_005b7fe0(wrench, sym_vec6_zero_006f746c);

    void* const engine = mb_field<void*>(0x00c08318u);
    sym_copy(mb_cell(0x00c083c0u), ptr_off(engine, 0x391));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c083e0u));
    sym_push_in_value_0057cba0(mb_cell(0x00e8447cu));
    sym_push_in_value_0057cba0(mb_cell(0x00c083c0u));
    sym_emit_call_0057cc10(&eval_engine_torque_cb_00560dd0);

    void* const eng_wrench = ptr_off(engine, 0x39d);
    sym_vec6_add_005b8040(eng_wrench, eng_wrench, wrench);
    sym_mat6_mul_vec6_005b8fd0(wrench, ptr_off(engine, 0x3e5), wrench);
    void* const chassis_wrench = ptr_off(mb_field<void*>(0x00c08378u), 0x39d);
    sym_vec6_sub_005b8080(chassis_wrench, chassis_wrench, wrench);
}

void __cdecl eval_driveline_drag_00560e00() {
    void* const wrench = mb_cell(0x00c085f0u);
    sym_vec6_copy_005b7fe0(wrench, sym_vec6_zero_006f746c);

    void* const outshaft = mb_field<void*>(0x00c08500u);
    sym_mul(mb_cell(0x00c085fcu), ptr_off(outshaft, 0x391), &kDrivelineDragHandle_0074e84c);

    void* const out_wrench = ptr_off(outshaft, 0x39d);
    sym_vec6_add_005b8040(out_wrench, out_wrench, wrench);
    sym_mat6_mul_vec6_005b8fd0(wrench, ptr_off(outshaft, 0x3e5), wrench);
    void* const chassis_wrench = ptr_off(mb_field<void*>(0x00c08378u), 0x39d);
    sym_vec6_sub_005b8080(chassis_wrench, chassis_wrench, wrench);
}

void __cdecl clamp_friction_torque_cb_00561040(void* args) {
    struct Args {
        float* out;
        float limit;
        float req;
    };
    const auto* const a = static_cast<const Args*>(args);
    if (a->req <= 0.0f) {
        const float neg_req = -a->req;
        *a->out = (neg_req <= a->limit) ? neg_req : a->limit;
    } else {
        *a->out = (a->req <= a->limit) ? -a->req : -a->limit;
    }
}

void __cdecl eval_clutch_torque_00560e80() {
    sym_mul(mb_cell(0x00c08508u), &kClutchMaxTorqueHandle_0074e854, mb_cell(0x00e84484u));

    void* const outshaft = mb_field<void*>(0x00c08500u);
    void* const engine = mb_field<void*>(0x00c08318u);

    sym_mul(mb_cell(0x00c08560u), ptr_off(outshaft, 0x179), ptr_off(outshaft, 0x391));
    sym_mul(mb_cell(0x00c0868cu), ptr_off(engine, 0x179), ptr_off(engine, 0x391));
    sym_add(mb_cell(0x00c085c8u), ptr_off(outshaft, 0x3a9), ptr_off(engine, 0x3a9));
    sym_mul(mb_cell(0x00c085c8u), mb_cell(0x00c085c8u), &sym_const_dt_0074fd9c);
    sym_add(mb_cell(0x00c0868cu), mb_cell(0x00c0868cu), mb_cell(0x00c085c8u));
    sym_add(mb_cell(0x00c0868cu), mb_cell(0x00c0868cu), mb_cell(0x00c08560u));
    sym_mul(mb_cell(0x00c0868cu), clutch_inv_inertia_handle_0074e858(), mb_cell(0x00c0868cu));
    sym_sub(mb_cell(0x00c0868cu), ptr_off(outshaft, 0x391), mb_cell(0x00c0868cu));
    sym_mul(mb_cell(0x00c08560u), ptr_off(outshaft, 0x179), mb_cell(0x00c0868cu));
    sym_mul(mb_cell(0x00c08560u), mb_cell(0x00c08560u), &sym_const_inv_dt_0074fda0);
    sym_add(mb_cell(0x00c08560u), mb_cell(0x00c08560u), ptr_off(outshaft, 0x3a9));

    void* const wrench = mb_cell(0x00c08574u);
    sym_vec6_copy_005b7fe0(wrench, sym_vec6_zero_006f746c);
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08580u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08508u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08560u));
    sym_emit_call_0057cc10(&clamp_friction_torque_cb_00561040);

    void* const out_wrench = ptr_off(outshaft, 0x39d);
    void* const eng_wrench = ptr_off(engine, 0x39d);
    sym_vec6_add_005b8040(out_wrench, out_wrench, wrench);
    sym_vec6_sub_005b8080(eng_wrench, eng_wrench, wrench);
}

// ---------------------------------------------------------------------------
// 4-wheel brakes & bearing/rolling resistance (Main 00561090..00561280).
// ---------------------------------------------------------------------------

void __cdecl eval_wheel_brake_005610b0(void* wheel_body, std::int32_t wheel_index) {
    sym_mul(mb_cell(0x00c08288u), mb_cell(0x00e84480u), mb_cell(0x00c0850cu + static_cast<std::uint32_t>(wheel_index) * 4u));
    sym_add(mb_cell(0x00c08288u), mb_cell(0x00c08288u), &kBrakeBaseDragHandle_0074e798);

    void* const omega_y = ptr_off(wheel_body, 0x395);
    sym_mul(mb_cell(0x00c08420u), omega_y, omega_y);
    sym_mul(mb_cell(0x00c08420u), mb_cell(0x00c08420u), &kBrakeQuadDragHandle_0074e79c);
    sym_add(mb_cell(0x00c08288u), mb_cell(0x00c08288u), mb_cell(0x00c08420u));
    sym_add(mb_cell(0x00c08288u), mb_cell(0x00c08288u), mb_cell(0x00c081f4u + static_cast<std::uint32_t>(wheel_index) * 4u));

    sym_mul(mb_cell(0x00c08498u), ptr_off(wheel_body, 0x195), omega_y);
    sym_mul(mb_cell(0x00c08498u), mb_cell(0x00c08498u), &sym_const_inv_dt_0074fda0);
    sym_add(mb_cell(0x00c08498u), mb_cell(0x00c08498u), ptr_off(wheel_body, 0x3ad));

    void* const wrench = mb_cell(0x00c0863cu);
    sym_vec6_copy_005b7fe0(wrench, sym_vec6_zero_006f746c);
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c0864cu));
    sym_push_in_value_0057cba0(mb_cell(0x00c08288u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08498u));
    sym_emit_call_0057cc10(&clamp_friction_torque_cb_00561040);

    void* const wheel_wrench = ptr_off(wheel_body, 0x39d);
    sym_vec6_add_005b8040(wheel_wrench, wheel_wrench, wrench);
    sym_mat6_mul_vec6_005b8fd0(wrench, ptr_off(wheel_body, 0x3e5), wrench);

    void* const parent = ptr_field<void*>(wheel_body, 0x6d);
    void* const parent_wrench = ptr_off(parent, 0x39d);
    sym_vec6_sub_005b8080(parent_wrench, parent_wrench, wrench);

    sym_push_in_value_0057cba0(mb_cell(0x00c0864cu));
    sym_emit_call_0057cc10(kWheelBrakeCallbacks_0074e86c[wheel_index]);
}

void __cdecl eval_lf_brake_00561090() { eval_wheel_brake_005610b0(mb_field<void*>(0x00c084acu), 0); }
void __cdecl eval_rf_brake_00561230() { eval_wheel_brake_005610b0(mb_field<void*>(0x00c084b0u), 1); }
void __cdecl eval_lr_brake_00561250() { eval_wheel_brake_005610b0(mb_field<void*>(0x00c084b4u), 2); }
void __cdecl eval_rr_brake_00561270() { eval_wheel_brake_005610b0(mb_field<void*>(0x00c084b8u), 3); }

// ---------------------------------------------------------------------------
// Limited-slip differential (Main 00561290..005615B0).
// ---------------------------------------------------------------------------

void __cdecl eval_diff_lock_torque_cb_005614b0(void* args) {
    struct Args {
        float* out;
        float tau_out;
        float tau_eng;
        float clutch;
        float gear_f;
        float lat_force_sum;
    };
    const auto* const a = static_cast<const Args*>(args);
    const float drive_tau = (a->clutch <= 0.89999998f) ? a->tau_out : (a->tau_eng + a->tau_out);
    const int gear = static_cast<int>(a->gear_f);

    auto* const cfg = reinterpret_cast<nr2003::network::ProtectedDoubleConfiguration*>(mb_cell(0x00c055c0u));
    float gear_ratio = 0.0f;
    if (mb_field<std::int32_t>(0x00c086e0u + static_cast<std::uint32_t>(gear) * 4u) != 0)
        gear_ratio = *reinterpret_cast<const float*>(cfg->field_00557d60(0x67));
    else
        gear_ratio = *reinterpret_cast<const float*>(cfg->field_00557d60(static_cast<std::uint32_t>(gear + 0x66)));

    const float final_drive = *reinterpret_cast<const float*>(cfg->field_00557d60(0x6e));
    const float axle_tau = drive_tau * gear_ratio * final_drive;

    float lock_tau = 0.0f;
    if (axle_tau <= 0.0f)
        lock_tau = -(axle_tau * *reinterpret_cast<const float*>(cfg->field_00557d60(0xa3)));
    else
        lock_tau = axle_tau * *reinterpret_cast<const float*>(cfg->field_00557d60(0xa4));

    const float scale = 1.0f - (std::fabs(a->lat_force_sum) * (1.0f / diff_speed_scale_0074e860));
    float result = lock_tau * scale;
    if (result <= 0.0f)
        result = 0.0f;
    *a->out = result;
}

void __cdecl eval_differential_00561290() {
    void* const lr = mb_field<void*>(0x00c084b4u);
    void* const rr = mb_field<void*>(0x00c084b8u);

    sym_add(mb_cell(0x00c0858cu), ptr_off(lr, 0x3a1), ptr_off(rr, 0x3a1));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08634u));
    sym_push_in_value_0057cba0(ptr_off(mb_field<void*>(0x00c08500u), 0x3a9));
    sym_push_in_value_0057cba0(ptr_off(mb_field<void*>(0x00c08318u), 0x3a9));
    sym_push_in_value_0057cba0(mb_cell(0x00e84484u));
    sym_push_in_value_0057cba0(mb_cell(0x00e84488u));
    sym_push_in_value_0057cba0(mb_cell(0x00c0858cu));
    sym_emit_call_0057cc10(&eval_diff_lock_torque_cb_005614b0);

    sym_mul(mb_cell(0x00c08384u), ptr_off(lr, 0x195), ptr_off(lr, 0x395));
    sym_mul(mb_cell(0x00c084c4u), ptr_off(rr, 0x195), ptr_off(rr, 0x395));
    sym_add(mb_cell(0x00c0858cu), ptr_off(lr, 0x3ad), ptr_off(rr, 0x3ad));
    sym_mul(mb_cell(0x00c0858cu), mb_cell(0x00c0858cu), &sym_const_dt_0074fd9c);
    sym_add(mb_cell(0x00c084c4u), mb_cell(0x00c084c4u), mb_cell(0x00c0858cu));
    sym_add(mb_cell(0x00c084c4u), mb_cell(0x00c084c4u), mb_cell(0x00c08384u));
    sym_mul(mb_cell(0x00c084c4u), diff_inv_inertia_handle_0074e85c(), mb_cell(0x00c084c4u));
    sym_sub(mb_cell(0x00c084c4u), ptr_off(lr, 0x395), mb_cell(0x00c084c4u));
    sym_mul(mb_cell(0x00c08384u), ptr_off(lr, 0x195), mb_cell(0x00c084c4u));
    sym_mul(mb_cell(0x00c08384u), mb_cell(0x00c08384u), &sym_const_inv_dt_0074fda0);
    sym_add(mb_cell(0x00c08384u), mb_cell(0x00c08384u), ptr_off(lr, 0x3ad));

    void* const wrench = mb_cell(0x00c0820cu);
    sym_vec6_copy_005b7fe0(wrench, sym_vec6_zero_006f746c);
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c0821cu));
    sym_push_in_value_0057cba0(mb_cell(0x00c08634u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08384u));
    sym_emit_call_0057cc10(&clamp_friction_torque_cb_00561040);

    void* const lr_wrench = ptr_off(lr, 0x39d);
    void* const rr_wrench = ptr_off(rr, 0x39d);
    sym_vec6_add_005b8040(lr_wrench, lr_wrench, wrench);
    sym_vec6_sub_005b8080(rr_wrench, rr_wrench, wrench);
}

// ---------------------------------------------------------------------------
// Driver head 3-DOF spring/damper & chassis bottoming (Main 005615C0..0056195A).
// ---------------------------------------------------------------------------

void __cdecl eval_driver_head_005615c0() {
    void* const wrench = mb_cell(0x00c08448u);
    sym_vec6_copy_005b7fe0(wrench, sym_vec6_zero_006f746c);

    void* const head = mb_field<void*>(0x00c0866cu);
    sym_table_lookup_0057cc40(mb_cell(0x00c08448u), &kHeadSpringXY_006f5be0, ptr_off(head, 0x2cd));
    sym_table_lookup_0057cc40(mb_cell(0x00c0844cu), &kHeadSpringXY_006f5be0, ptr_off(head, 0x2d1));
    sym_table_lookup_0057cc40(mb_cell(0x00c08450u), &kHeadSpringZ_006f5c50, ptr_off(head, 0x2d5));

    sym_table_lookup_0057cc40(mb_cell(0x00c082b0u), &kHeadDamperXY_006f5c18, ptr_off(head, 0x385));
    sym_add(mb_cell(0x00c08448u), mb_cell(0x00c08448u), mb_cell(0x00c082b0u));
    sym_table_lookup_0057cc40(mb_cell(0x00c082b0u), &kHeadDamperXY_006f5c18, ptr_off(head, 0x389));
    sym_add(mb_cell(0x00c0844cu), mb_cell(0x00c0844cu), mb_cell(0x00c082b0u));
    sym_table_lookup_0057cc40(mb_cell(0x00c082b0u), &kHeadDamperZ_006f5c88, ptr_off(head, 0x38d));
    sym_add(mb_cell(0x00c08450u), mb_cell(0x00c08450u), mb_cell(0x00c082b0u));

    void* const head_wrench = ptr_off(head, 0x39d);
    sym_vec6_add_005b8040(head_wrench, head_wrench, wrench);
    sym_mat6_mul_vec6_005b8fd0(wrench, ptr_off(head, 0x3e5), wrench);
    void* const chassis_wrench = ptr_off(mb_field<void*>(0x00c08378u), 0x39d);
    sym_vec6_sub_005b8080(chassis_wrench, chassis_wrench, wrench);
}

void __cdecl eval_chassis_bottoming_cb_005618d0(void* args) {
    struct Args {
        float* out_front;
        float* out_rear;
        float z_front;
        float z_rear;
        float vz_front;
        float vz_rear;
    };
    const auto* const a = static_cast<const Args*>(args);

    const float z_min_front = mb_field<float>(0x00c085a0u);
    if (a->z_front <= z_min_front)
        *a->out_front = (z_min_front - a->z_front) * 700000.0f - a->vz_front * 18000.0f;
    else
        *a->out_front = 0.0f;

    const float z_min_rear = mb_field<float>(0x00c081e8u);
    if (a->z_rear <= z_min_rear)
        *a->out_rear = (z_min_rear - a->z_rear) * 700000.0f - a->vz_rear * 18000.0f;
    else
        *a->out_rear = 0.0f;
}

void __cdecl eval_chassis_bottoming_00561710() {
    void* const wrench = mb_cell(0x00c082e8u);
    sym_vec6_copy_005b7fe0(wrench, sym_vec6_zero_006f746c);
    sym_vec3_copy_005b7d10(mb_cell(0x00c08548u), sym_vec6_zero_006f746c);
    sym_copy(mb_cell(0x00c0854cu), &sym_const_one_0074fd84);

    void* const chassis = mb_field<void*>(0x00c08378u);
    sym_mat3_mul_vec3_005b8370(mb_cell(0x00c08274u), ptr_off(chassis, 0x339), mb_cell(0x00c08548u));
    sym_add(mb_cell(0x00c085e8u), mb_cell(0x00c0827cu), ptr_off(chassis, 0x2d5));
    sym_sub(mb_cell(0x00c08398u), ptr_off(chassis, 0x2d5), mb_cell(0x00c0827cu));

    sym_vec3_cross_005b7e90(mb_cell(0x00c08274u), ptr_off(chassis, 0x391), mb_cell(0x00c08548u));
    sym_mat3_mul_vec3_005b8370(mb_cell(0x00c08274u), ptr_off(chassis, 0x339), mb_cell(0x00c08274u));
    sym_add(mb_cell(0x00c08660u), ptr_off(chassis, 0x38d), mb_cell(0x00c0827cu));
    sym_sub(mb_cell(0x00c0831cu), ptr_off(chassis, 0x38d), mb_cell(0x00c0827cu));

    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08504u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08380u));
    sym_push_in_value_0057cba0(mb_cell(0x00c085e8u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08398u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08660u));
    sym_push_in_value_0057cba0(mb_cell(0x00c0831cu));
    sym_emit_call_0057cc10(&eval_chassis_bottoming_cb_005618d0);

    sym_add(mb_cell(0x00c082f0u), mb_cell(0x00c08504u), mb_cell(0x00c08380u));
    sym_sub(mb_cell(0x00c082f4u), mb_cell(0x00c08504u), mb_cell(0x00c08380u));
    sym_abs(mb_cell(0x00c085bcu), mb_cell(0x00c082f4u));
    sym_mul(mb_cell(0x00c082f8u), &kBottomingHalfHandle_0074e880, mb_cell(0x00c085bcu));

    void* const chassis_wrench = ptr_off(chassis, 0x39d);
    sym_vec6_add_005b8040(chassis_wrench, chassis_wrench, wrench);
}

// ---------------------------------------------------------------------------
// Aerodynamics: wind projection, coefficients, roof flaps (Main 00561960..00561D8B,
// 00410280..00410C41).
// ---------------------------------------------------------------------------

void __cdecl update_roof_flaps_00410b50(
    const std::uint8_t* car_params, float pitch, float yaw, float dynamic_pressure, float dt) {
    if ((car_params[0x9c] & 2u) != 0 && nr2003::core::employ_roof_flaps_0071f904 != 0) {
        step_roof_flaps_00410ba0(car_params, pitch, yaw, dynamic_pressure, dt);
    } else {
        mb_field<float>(0x007636e0u) = 0.0f;
        mb_field<float>(0x007636e4u) = 0.0f;
    }
}

void __cdecl eval_aero_coeffs_00410280(
    float* out_cf, float* out_cm, const std::uint8_t* car_params,
    float pitch, float yaw, float /*dynamic_pressure*/, float front_ride_height,
    float draft_drag, float draft_front_df, float draft_rear_df) {
    const float cos_yaw = std::cos(yaw);
    const float sin_yaw = std::sin(yaw);
    const float abs_cos_yaw = std::fabs(cos_yaw);
    const float cos_pitch = std::cos(pitch);
    const float cos_yaw_cos_pitch = cos_yaw * cos_pitch;
    const float half_1p_cos_yaw = (cos_yaw + 1.0f) * 0.5f;

    const auto sel = static_cast<std::uint32_t>(nr2003::core::selected_server_model_0055ab00());
    auto* const model = nr2003::core::server_model_interface_00562f70(sel);

    float dmg_drag = 0.0f;
    float dmg_lift = 0.0f;
    float dmg_pitch = 0.0f;
    float dmg_yaw = 0.0f;
    eval_aero_damage_00410910(model, &dmg_drag, &dmg_lift, &dmg_pitch, &dmg_yaw);

    auto* const cfg = reinterpret_cast<nr2003::network::ProtectedDoubleConfiguration*>(mb_cell(0x00c055c0u));
    float tape = 0.0f;
    using GetDamageFn = void* (__thiscall*)(void*);
    void* const dmg_pkt = reinterpret_cast<GetDamageFn>((*reinterpret_cast<void** const*>(model))[1])(model);
    if (nr2003::core::session_packet_value_005486a0(dmg_pkt, 1) <= 1.0f)
        tape = *reinterpret_cast<const float*>(cfg->field_00557d60(0x3b));

    const float spoiler = *reinterpret_cast<const float*>(cfg->field_00557d60(0x3d));

    const float camber_drag_k = ptr_cfield<float>(car_params, 0xb4);
    if (camber_drag_k != 0.0f) {
        constexpr float kTwoDegRad = 2.0f * 0.0174533f;
        const float lf_camber = *reinterpret_cast<const float*>(cfg->field_00557d60(0x20));
        if (lf_camber > kTwoDegRad)
            dmg_drag += (lf_camber - kTwoDegRad) * camber_drag_k;
        const float rf_camber = *reinterpret_cast<const float*>(cfg->field_00557d60(0x21));
        if (rf_camber > kTwoDegRad)
            dmg_drag += (rf_camber - kTwoDegRad) * camber_drag_k;
    }

    const float rh_clamped = std::max(0.0f, front_ride_height);
    const float rh_eff = std::max(0.0f, 0.1778f - rh_clamped);

    // Aerodynamic force coefficients (Cx, Cy, Cz).
    const float drag_pitch = aero_drag_pitch_00410750(car_params, pitch);
    const float drag_rh = aero_drag_rh_004108b0(car_params, rh_eff);
    const float drag_extra = (drag_rh
        + tape * ptr_cfield<float>(car_params, 0xb8) * half_1p_cos_yaw
        + spoiler * ptr_cfield<float>(car_params, 0xc4) * draft_rear_df
        - ptr_cfield<float>(car_params, 0xa8)
        + dmg_drag) * cos_yaw_cos_pitch;

    out_cf[0] = (aero_drag_yaw_00410630(car_params, yaw) * cos_pitch + drag_extra + cos_yaw * drag_pitch) * draft_drag;
    out_cf[1] = aero_side_yaw_00410670(car_params, yaw) * cos_pitch + sin_yaw * drag_pitch;

    const float lift_rh = aero_lift_rh_004108d0(car_params, rh_eff);
    const float lift_extra = (lift_rh
        + (1.0f - draft_drag) * ptr_cfield<float>(car_params, 0xd8)
        + tape * ptr_cfield<float>(car_params, 0xbc) * half_1p_cos_yaw * draft_front_df
        + spoiler * ptr_cfield<float>(car_params, 0xc8) * draft_rear_df) * cos_yaw_cos_pitch;

    const float lift_mid = (aero_lift_yaw_00410690(car_params, yaw)
        + half_1p_cos_yaw * ptr_cfield<float>(car_params, 0xac)
        + dmg_lift) * cos_pitch + lift_extra;

    float cz = aero_lift_pitch_yaw_004107b0(car_params, pitch, yaw) * abs_cos_yaw + lift_mid;
    if (cz > 3.0f)
        cz = 3.0f;
    out_cf[2] = cz;

    // Aerodynamic moment coefficients (Cmx, Cmy, Cmz).
    const float pitch_m_pitch = aero_pitch_m_pitch_00410850(car_params, pitch);
    out_cm[0] = aero_roll_m_yaw_004106d0(car_params, yaw) * cos_pitch - sin_yaw * pitch_m_pitch * 0.34999999f;

    const float pitch_m_rh = aero_pitch_m_rh_004108f0(car_params, rh_eff);
    const float pitch_m_extra = (pitch_m_rh
        + (1.0f - draft_front_df) * ptr_cfield<float>(car_params, 0xdc)
        + (1.0f - draft_rear_df) * ptr_cfield<float>(car_params, 0xe0)
        + tape * ptr_cfield<float>(car_params, 0xc0) * half_1p_cos_yaw * draft_front_df
        + spoiler * ptr_cfield<float>(car_params, 0xcc) * draft_rear_df) * cos_yaw_cos_pitch;

    out_cm[1] = (aero_pitch_m_yaw_004106f0(car_params, yaw) + dmg_pitch) * cos_pitch
        + pitch_m_extra + cos_yaw * pitch_m_pitch;
    out_cm[2] = (aero_yaw_m_yaw_00410730(car_params, yaw) + dmg_yaw) * cos_pitch;
}

void __cdecl eval_wind_vector_cb_00561a80(void* /*args*/) {
    const auto sel = static_cast<std::uint32_t>(nr2003::core::selected_server_model_0055ab00());
    auto* const model = nr2003::core::server_model_interface_00562f70(sel);
    const auto* const surface = ptr_cfield<const std::uint8_t*>(model, 0x5ae);

    const float wx = mb_field<float>(0x00e0b840u);
    const float wy = mb_field<float>(0x00e0b844u);
    const float wz = mb_field<float>(0x00e0b848u);

    if (surface != nullptr) {
        const float nx = ptr_cfield<float>(surface, 0x24);
        const float ny = ptr_cfield<float>(surface, 0x28);
        const float nz = ptr_cfield<float>(surface, 0x2c);
        const float dot = wx * nx + wy * ny + wz * nz;
        *sym_wind_vec_0074e094[0] = (wx - dot * nx) * 0.5f;
        *sym_wind_vec_0074e094[1] = (wy - dot * ny) * 0.5f;
        *sym_wind_vec_0074e094[2] = (wz - dot * nz) * 0.5f;
    } else {
        *sym_wind_vec_0074e094[0] = wx * 0.5f;
        *sym_wind_vec_0074e094[1] = wy * 0.5f;
        *sym_wind_vec_0074e094[2] = wz * 0.5f;
    }
}

void __cdecl eval_aero_wrench_cb_00561b70(void* args) {
    struct Args {
        float* out_fx;
        float* out_fy;
        float* out_fz;
        float* out_tx;
        float* out_ty;
        float* out_tz;
        float vx;
        float vy;
        float vz;
        float wx;
        float wy;
        float wz;
    };
    const auto* const a = static_cast<const Args*>(args);

    const auto sel = static_cast<std::uint32_t>(nr2003::core::selected_server_model_0055ab00());
    auto* const model = nr2003::core::server_model_interface_00562f70(sel);
    const auto* const car_params = ptr_cfield<const std::uint8_t*>(model, 0x58a);

    const float vx2 = a->vx * a->vx;
    const float vy2 = a->vy * a->vy;
    const float vz2 = a->vz * a->vz;
    const float q = 0.5f * mb_field<float>(0x00e0b84cu) * (vx2 + vy2 + vz2);
    const float q_area = q * ptr_cfield<float>(car_params, 0xa0);

    const float yaw = std::atan2(a->vy, a->vx);
    const float pitch = std::atan2(-a->vz, std::sqrt(vx2 + vy2)) + mb_field<float>(0x00c083c4u);

    const auto* const lf_body = mb_field<const std::uint8_t*>(0x00c084c0u);
    const auto* const rf_body = mb_field<const std::uint8_t*>(0x00c08310u);
    const float lf_z = *ptr_cfield<const float*>(lf_body, 0x2d5);
    const float rf_z = *ptr_cfield<const float*>(rf_body, 0x2d5);
    const float front_rh = 0.5f * ((mb_field<float>(0x00c084ccu) - rf_z) + (mb_field<float>(0x00c084c8u) - lf_z));

    float cf[3] = { 0.0f, 0.0f, 0.0f };
    float cm[3] = { 0.0f, 0.0f, 0.0f };
    eval_aero_coeffs_00410280(
        cf, cm, car_params, pitch, yaw, q, front_rh,
        ptr_cfield<float>(model, 0x59e),
        ptr_cfield<float>(model, 0x5a2),
        ptr_cfield<float>(model, 0x5a6));

    if (--aero_roof_flap_countdown_0074e090 == 0) {
        update_roof_flaps_00410b50(car_params, pitch, yaw, q, sym_val_dt_0074fd74 * 8.0f);
        aero_roof_flap_countdown_0074e090 = 16;
    }

    const float w_mag = std::sqrt(a->wx * a->wx + a->wy * a->wy + a->wz * a->wz);
    const float inv_w = (w_mag > 0.1f) ? (1.0f / w_mag) : 10.0f;
    const float damp = inv_w * -0.039999999f; // Main 006F5CF8
    cm[0] += a->wx * damp;
    cm[1] += a->wy * damp;
    cm[2] += a->wz * damp;

    *a->out_fx = cf[0] * q_area;
    *a->out_fy = cf[1] * q_area;
    *a->out_fz = cf[2] * q_area;

    const float q_area_len = q_area * ptr_cfield<float>(car_params, 0xa4);
    *a->out_tx = cm[0] * q_area_len;
    *a->out_ty = cm[1] * q_area_len;
    *a->out_tz = cm[2] * q_area_len;
}

void __cdecl eval_aero_forces_00561960() {
    sym_emit_call_0057cc10(&eval_wind_vector_cb_00561a80);

    void* const chassis = mb_field<void*>(0x00c08378u);
    sym_vec3_sub_005b7db0(mb_cell(0x00c0836cu), ptr_off(chassis, 0x385), sym_wind_vec_0074e094);
    sym_mat3_transpose_mul_vec3_005b87c0(mb_cell(0x00c0836cu), ptr_off(chassis, 0x2d9), mb_cell(0x00c0836cu));

    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08404u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08408u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c0840cu));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08410u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08414u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08418u));
    sym_push_in_value_0057cba0(mb_cell(0x00c0836cu));
    sym_push_in_value_0057cba0(mb_cell(0x00c08370u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08374u));
    sym_push_in_value_0057cba0(ptr_off(chassis, 0x391));
    sym_push_in_value_0057cba0(ptr_off(chassis, 0x395));
    sym_push_in_value_0057cba0(ptr_off(chassis, 0x399));
    sym_emit_call_0057cc10(&eval_aero_wrench_cb_00561b70);

    sym_mat3_mul_vec3_005b8370(mb_cell(0x00c08404u), ptr_off(chassis, 0x2d9), mb_cell(0x00c08404u));
    void* const chassis_wrench = ptr_off(chassis, 0x39d);
    sym_vec6_add_005b8040(chassis_wrench, chassis_wrench, mb_cell(0x00c08404u));
}

// ---------------------------------------------------------------------------
// Stability control & off-track drag (Main 00561D90..00562241).
// ---------------------------------------------------------------------------

void __cdecl eval_stability_cb_00561e50(void* args) {
    struct Args {
        float* out_fx;
        float* out_fy;
        float* out_fz;
        float* out_tx;
        float* out_ty;
        float* out_tz;
        float vx;
        float vy;
        float vz;
    };
    const auto* const a = static_cast<const Args*>(args);

    *a->out_fx = 0.0f;
    *a->out_fy = 0.0f;
    *a->out_fz = 0.0f;
    *a->out_tx = 0.0f;
    *a->out_ty = 0.0f;
    *a->out_tz = 0.0f;
    mb_field<float>(0x00c086acu) = 0.0f;

    const float offtrack_factor = mb_field<float>(0x00bf6f2cu);
    const std::int32_t offtrack_ticks = mb_field<std::int32_t>(0x00bf6f28u);
    const bool has_offtrack_drag = (offtrack_factor > 1.0f && offtrack_ticks > 15);
    if (!has_offtrack_drag && nr2003::core::get_stability_assist_005501d0() == 0)
        return;

    float v_hat[3] = { a->vx, a->vy, a->vz };
    const float speed_sq = v_hat[0] * v_hat[0] + v_hat[1] * v_hat[1] + v_hat[2] * v_hat[2];
    normalize_track_vector_005f6a70(v_hat);

    if (mb_field<float>(0x00bf6f2cu) > 1.0f && mb_field<std::int32_t>(0x00bf6f28u) > 15) {
        const float drag_mag = static_cast<float>(mb_field<std::int32_t>(0x00bf6f28u) - 15)
            * (mb_field<float>(0x00bf6f2cu) - 1.0f) * -10000.0f;
        *a->out_fx += v_hat[0] * drag_mag;
        *a->out_fy += v_hat[1] * drag_mag;
        *a->out_fz += v_hat[2] * drag_mag;
    }

    if (nr2003::core::get_stability_assist_005501d0() == 0)
        return;
    if (speed_sq <= kStabMinSpeed_0074decc * kStabMinSpeed_0074decc)
        return;

    const float speed = std::sqrt(speed_sq);
    float t = 0.0f;
    if (speed > kStabHighSpeed_0074ded4)
        t = 1.0f;
    else if (speed > kStabLowSpeed_0074ded0)
        t = (speed - kStabLowSpeed_0074ded0) / (kStabHighSpeed_0074ded4 - kStabLowSpeed_0074ded0);

    const float inv_t = 1.0f - t;
    const float yaw_gain = kStabYawGainLow_0074dee0 * inv_t + kStabYawGainHigh_0074dee4 * t;
    const float max_yaw = kStabMaxYawLow_0074dee8 * inv_t + kStabMaxYawHigh_0074deec * t;
    const float deadband = kStabDeadbandLow_0074ded8 * inv_t + kStabDeadbandHigh_0074dedc * t;
    const float drag_gain = mb_field<float>(0x00c086a4u) * inv_t + mb_field<float>(0x00c086a8u) * t;
    const float min_drag = kStabMinDragLow_0074def8 * inv_t + kStabMinDragHigh_0074defc * t;
    const float drag_angle = kStabDragAngleLow_0074def0 * inv_t + kStabDragAngleHigh_0074def4 * t;
    const float yaw_drag_k = kStabYawDragLow_0074df00 * inv_t + kStabYawDragHigh_0074df04 * t;
    const float downforce_k = kStabDownforceLow_0074df08 * inv_t + kStabDownforceHigh_0074df0c * t;

    float slip = std::atan2(v_hat[1], v_hat[0]);
    if (slip <= -1.5707964f)
        slip = -3.1415927f - slip;
    if (slip > 1.5707964f)
        slip = 3.1415927f - slip;

    float yaw_torque = 0.0f;
    if (slip <= -deadband) {
        yaw_torque = (slip + deadband) * yaw_gain;
        if (yaw_torque <= -max_yaw)
            yaw_torque = -max_yaw;
    } else if (slip > deadband) {
        yaw_torque = (slip - deadband) * yaw_gain;
        if (yaw_torque > max_yaw)
            yaw_torque = max_yaw;
    }

    float& drag_force = mb_field<float>(0x00c086acu);
    if (slip <= -drag_angle)
        drag_force = -((slip + drag_angle) * drag_gain);
    else if (slip > drag_angle)
        drag_force = (slip - drag_angle) * drag_gain;

    drag_force += std::fabs(yaw_torque) * yaw_drag_k;
    if (drag_force <= min_drag)
        drag_force = min_drag;

    *a->out_fx += v_hat[0] * drag_force;
    *a->out_fy += v_hat[1] * drag_force;
    *a->out_fz += std::fabs(drag_force) * downforce_k + v_hat[2] * drag_force;
    *a->out_tz += yaw_torque;
}

void __cdecl eval_stability_forces_00561d90() {
    void* const chassis = mb_field<void*>(0x00c08378u);
    sym_mat3_transpose_mul_vec3_005b87c0(mb_cell(0x00c084d8u), ptr_off(chassis, 0x2d9), ptr_off(chassis, 0x385));

    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08354u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08358u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c0835cu));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08360u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08364u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08368u));
    sym_push_in_value_0057cba0(mb_cell(0x00c084d8u));
    sym_push_in_value_0057cba0(mb_cell(0x00c084dcu));
    sym_push_in_value_0057cba0(mb_cell(0x00c084e0u));
    sym_emit_call_0057cc10(&eval_stability_cb_00561e50);

    sym_mat3_mul_vec3_005b8370(mb_cell(0x00c08354u), ptr_off(chassis, 0x2d9), mb_cell(0x00c08354u));
    void* const chassis_wrench = ptr_off(chassis, 0x39d);
    sym_vec6_add_005b8040(chassis_wrench, chassis_wrench, mb_cell(0x00c08354u));
}

// ---------------------------------------------------------------------------
// Gear index mapping lookup (Main 00565830).
// ---------------------------------------------------------------------------

std::int32_t __cdecl map_gear_index_00565830(std::int32_t gear_index) {
    return kGearMap_006f5d84[gear_index];
}

} // namespace nr::physics
