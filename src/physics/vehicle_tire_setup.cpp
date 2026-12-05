#include "vehicle_tire_setup.h"
#include "ai_blowover_aero.h"
#include "multibody_solver.h"

#include <cmath>
#include <cstddef>
#include <cstring>

namespace nr2003::core {
std::int32_t __cdecl selected_server_model_0055ab00();
std::uint8_t* __cdecl server_model_interface_00562f70(std::uint32_t);
std::uint8_t* __fastcall finish_session_setup_calibration_00558770(std::uint8_t* setup);
float __cdecl model_frame_channel_00579e80(std::uint32_t channel, std::uint32_t kind);
float __cdecl model_frame_channel_00579ea0(std::uint32_t channel, std::uint32_t kind);
void __cdecl random_uniform_005f56b0(std::uint32_t);

struct TrackResetChannels {
    std::uint32_t __thiscall read_0051bde0(void*, void*);
};
} // namespace nr2003::core

namespace nr2003::network {
std::uint8_t* __cdecl selected_double_controller_0051a000();
void __cdecl lock_protected_005f5890(void*);
void __cdecl unlock_protected_005f58a0(void*);
void* __fastcall xor_bytes_00425e80(
    void*, void*, void*, const void*, const void*, std::uint32_t);
} // namespace nr2003::network

namespace nr2003::graphics {
void* __cdecl model_draw_state_0051c2d0();
std::uint32_t __cdecl model_draw_feature_00548a00(std::uint32_t);
} // namespace nr2003::graphics

namespace nr::physics {

void* __cdecl find_chassis_entry_005b2b20(const char* name);

namespace {

// ---------------------------------------------------------------------------
// Helpers & stock constants
// ---------------------------------------------------------------------------
constexpr std::uint32_t kSetupBaseVa = 0x00c055c0u;
constexpr std::uint32_t kTireBankBaseVa = 0x00bf3a20u;
constexpr std::uint32_t kTireBankStride = 0x00000a39u;

constexpr float kRadToDeg = 57.295776f;       // Main 006F5CDC
constexpr float kRadToDegPrec = 57.29578f;    // Main 006F5B30
constexpr float kDegToRad = 0.0174533f;       // Main 006F5CD4
constexpr float kRadPerSecToRpm = 9.5493002f; // Main 006F5CE8
constexpr float kPsiToKpa = 6.8947568f;       // Main 006F5CEC
constexpr float kKelvinOffset = 273.14999f;   // Main 006EE350
constexpr float kDriverMassKg = 90.0f;        // Main 006F5B38
constexpr float kBallastMassKg = 136.08f;     // Main 006EE380
constexpr float kBallastPosScale = 0.0073486185f; // Main 006F5CE0 (1/136.08)

constexpr float kWheelSignA_006f5bc0[4] = {1.0f, -1.0f, 1.0f, -1.0f};
constexpr float kWheelSignB_006f5bd0[4] = {-1.0f, 1.0f, -1.0f, 1.0f};
constexpr float kShockBaseScale_006f5cc0[4] = {
    0.70999998f, 0.70999998f, 1.04999995f, 1.04999995f};

// Base shock curve lookup table in .rdata (Main 006F5B50, 25 entries).
struct BaseShockTableStorage {
    float x_min;
    float inv_step;
    std::int32_t max_index;
    float values[25];
};

const BaseShockTableStorage kBaseShockCurve_006f5b50 = {
    0.0f,
    100.0f,
    23,
    {0.0f,    600.0f,  970.0f,  1260.0f, 1470.0f,
     1610.0f, 1730.0f, 1820.0f, 1900.0f, 1970.0f,
     2030.0f, 2080.0f, 2130.0f, 2180.0f, 2230.0f,
     2280.0f, 2330.0f, 2390.0f, 2445.0f, 2500.0f,
     2560.0f, 2620.0f, 2690.0f, 2760.0f, 2840.0f},
};

template <std::size_t N>
struct FixedLookupTable {
    float x_min;
    float inv_step;
    std::int32_t max_index;
    float values[N];

    LookupTable1D* as_table() { return reinterpret_cast<LookupTable1D*>(this); }
};

// Camber grip tables (Main 0074DF20, 0074DFD0; 41 entries each, init 1.0f).
FixedLookupTable<41> g_camber_table_front_0074df20 = {
    -0.2f, 100.0f, 39,
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
     1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};
FixedLookupTable<41> g_camber_table_rear_0074dfd0 = {
    -0.2f, 100.0f, 39,
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
     1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};

// Per-wheel spring+bumpstop tables (Main 0074E100..0074E220; 20 entries each).
FixedLookupTable<20> g_spring_table_0074e100[4] = {
    {0.0f, 100.0f, 18, {}},
    {0.0f, 100.0f, 18, {}},
    {0.0f, 100.0f, 18, {}},
    {0.0f, 100.0f, 18, {}},
};

// Per-wheel shock damper tables (Main 0074E290..0074E608; 70 entries each).
FixedLookupTable<70> g_shock_table_0074e290[4] = {
    {-0.35f, 100.0f, 68, {}},
    {-0.35f, 100.0f, 68, {}},
    {-0.35f, 100.0f, 68, {}},
    {-0.35f, 100.0f, 68, {}},
};

// Suspension calibration parameters (Main 0074E0A0..0074E0FC).
float g_spring_rate_0074e0a0[4] = {-10500.0f, -10500.0f, -14000.0f, -14000.0f};
float g_spring_travel_0074e0b0[4] = {0.18f, 0.18f, 0.18f, 0.18f};
float g_bumpstop_len_0074e0c0[4] = {0.045f, 0.045f, 0.045f, 0.045f};
float g_bumpstop_rate_0074e0d0[4] = {-800.0f, -800.0f, -800.0f, -800.0f};
float g_shock_rebound_0074e0e0[4] = {0.4f, 0.4f, 0.4f, 0.4f};
float g_shock_bump_0074e0f0[4] = {0.4f, 0.4f, 0.4f, 0.4f};

// Default tire geometry constants (Main 0074E740..0074E748) & symbolic handles (0074E758..0074E78C).
float g_default_tire_rim_0074e740 = 0.202f;
float g_default_tire_width_0074e744 = 0.114f;
float g_default_tire_radius_0074e748 = 0.165f;

float* g_wheel_rim_handles_0074e758[4] = {
    &g_default_tire_rim_0074e740, &g_default_tire_rim_0074e740,
    &g_default_tire_rim_0074e740, &g_default_tire_rim_0074e740};
float* g_wheel_width_handles_0074e768[4] = {
    &g_default_tire_width_0074e744, &g_default_tire_width_0074e744,
    &g_default_tire_width_0074e744, &g_default_tire_width_0074e744};
float* g_wheel_radius_handles_0074e778[4] = {
    &g_default_tire_radius_0074e748, &g_default_tire_radius_0074e748,
    &g_default_tire_radius_0074e748, &g_default_tire_radius_0074e748};

// Drivetrain coupling symbolic 6-vec (0074E7A0..0074E7B4) & 6x6 matrix (0074E7B8..0074E844).
float* g_drivetrain_vel_0074e7a0[6] = {};
float* g_drivetrain_mat_0074e7b8[36] = {};

// Front-wheel FFB telemetry sample counter (Main 0074C964[2]) and total front load (Main 0074C960).
float g_front_ffb_load_0074c960 = 0.0f;
std::int32_t g_front_ffb_samples_0074c964[2] = {0, 0};

inline float& setup_field(std::uint32_t index) {
    return mb_field<float>(kSetupBaseVa + index * 4u);
}

inline std::uint8_t* tire_bank(std::int32_t wheel_index) {
    return mb_cell(kTireBankBaseVa + static_cast<std::uint32_t>(wheel_index) * kTireBankStride);
}

inline float& body_f32(std::uint8_t* body, std::uint32_t offset) {
    return *reinterpret_cast<float*>(body + offset);
}

inline std::uint32_t& body_u32(std::uint8_t* body, std::uint32_t offset) {
    return *reinterpret_cast<std::uint32_t*>(body + offset);
}

inline std::uint8_t* body_ptr(std::uint8_t* body, std::uint32_t offset) {
    return *reinterpret_cast<std::uint8_t**>(body + offset);
}

inline float* sym_slot_ptr(void* handle) {
    return *reinterpret_cast<float**>(handle);
}

inline float read_xor_f32(std::uint8_t* bank, std::uint32_t val_off,
                          std::uint32_t mask_off, std::uint32_t lock_off) {
    nr2003::network::lock_protected_005f5890(bank + lock_off);
    const auto* val_ptr = *reinterpret_cast<const std::uint32_t* const*>(bank + val_off);
    const auto* mask_ptr = *reinterpret_cast<const std::uint32_t* const*>(bank + mask_off);
    const std::uint32_t bits = (*val_ptr) ^ (*mask_ptr);
    nr2003::network::unlock_protected_005f58a0(bank + lock_off);
    float out = 0.0f;
    std::memcpy(&out, &bits, sizeof(out));
    return out;
}

inline double read_xor_f64(std::uint8_t* obj, std::uint32_t val_off,
                           std::uint32_t mask_off, std::uint32_t lock_off) {
    nr2003::network::lock_protected_005f5890(obj + lock_off);
    const auto* val_ptr = *reinterpret_cast<const std::uint32_t* const*>(obj + val_off);
    const auto* mask_ptr = *reinterpret_cast<const std::uint32_t* const*>(obj + mask_off);
    std::uint32_t words[2] = {val_ptr[0] ^ mask_ptr[0], val_ptr[1] ^ mask_ptr[1]};
    nr2003::network::unlock_protected_005f58a0(obj + lock_off);
    double out = 0.0;
    std::memcpy(&out, words, sizeof(out));
    return out;
}

inline float fast_rsqrt(float x) {
    if (x <= 0.0f) {
        return 0.0f;
    }
    std::uint32_t bits = 0;
    std::memcpy(&bits, &x, sizeof(bits));
    bits = (0xbe7ffffdu - bits) >> 1;
    float y = 0.0f;
    std::memcpy(&y, &bits, sizeof(y));
    const float half_x = 0.5f * x;
    y = y * (1.5f - half_x * y * y);
    y = y * (1.5f - half_x * y * y);
    return y;
}

// Main 0051C1E0: updates [current_abs, peak_abs] pair.
inline void track_peak_abs_0051c1e0(float* pair, float value) {
    const float mag = std::fabs(value);
    pair[0] = mag;
    if (mag > pair[1]) {
        pair[1] = mag;
    }
}

// Main 00554E70: accumulates front-wheel FFB/force samples.
void accum_front_wheel_ffb_00554e70(
    std::int32_t wheel_idx, float a, float b, float c, float d) {
    if (wheel_idx < 0 || wheel_idx >= 2) {
        return;
    }
    const std::uint32_t off = static_cast<std::uint32_t>(wheel_idx) * 4u;
    ++g_front_ffb_samples_0074c964[wheel_idx];
    mb_field<float>(0x00bf6ed4u + off) += a;
    mb_field<float>(0x00bf6edcu + off) += b;
    mb_field<float>(0x00bf6ee4u + off) += c;
    mb_field<float>(0x00bf6eecu + off) += d;
}

// Main 00577260: records high-impulse rim impact velocities.
void record_rim_impact_00577260(float v_long, float v_lat) {
    mb_field<std::uint8_t>(0x00cb72f8u) = 1u;
    mb_field<float>(0x00c7e78cu) = v_long;
    mb_field<float>(0x00c7e790u) = v_lat;
}

// Per-wheel C-callback wrappers for 0054CAB0 (Main 0055D880..0055D970 -> 0074DF10[0..3]).
void dispatch_wheel_tire_cb(std::int32_t wheel_index, void* args) {
    const auto* words = reinterpret_cast<const std::uint32_t*>(args);
    float* out_static_fx = reinterpret_cast<float*>(static_cast<std::uintptr_t>(words[0]));
    float* out_fx = reinterpret_cast<float*>(static_cast<std::uintptr_t>(words[1]));
    float* out_fy = reinterpret_cast<float*>(static_cast<std::uintptr_t>(words[2]));
    float* out_fz = reinterpret_cast<float*>(static_cast<std::uintptr_t>(words[3]));
    const auto* floats = reinterpret_cast<const float*>(args);
    eval_tire_contact_patch_0054cab0(
        tire_bank(wheel_index),
        out_static_fx, out_fx, out_fy, out_fz,
        floats[4], floats[5], floats[6], floats[7],
        floats[8], floats[9], floats[10],
        floats[11], floats[12], floats[13]);
}

void __cdecl wheel_tire_cb_0055d880(void* args) { dispatch_wheel_tire_cb(0, args); }
void __cdecl wheel_tire_cb_0055d8d0(void* args) { dispatch_wheel_tire_cb(1, args); }
void __cdecl wheel_tire_cb_0055d920(void* args) { dispatch_wheel_tire_cb(2, args); }
void __cdecl wheel_tire_cb_0055d970(void* args) { dispatch_wheel_tire_cb(3, args); }

const SymCallbackFn kWheelTireCallbacks_0074df10[4] = {
    &wheel_tire_cb_0055d880,
    &wheel_tire_cb_0055d8d0,
    &wheel_tire_cb_0055d920,
    &wheel_tire_cb_0055d970,
};

// Main 0055E160: copies 3 input floats to 3 output pointers.
void __cdecl copy_vec3_cb_0055e160(void* args) {
    auto** out_ptrs = reinterpret_cast<float**>(args);
    const auto* in_vals = reinterpret_cast<const float*>(args) + 3;
    *out_ptrs[0] = in_vals[0];
    *out_ptrs[1] = in_vals[1];
    *out_ptrs[2] = in_vals[2];
}

// Main 0055E180: logs front-wheel aligning torque & load telemetry.
void __cdecl log_front_wheel_ffb_cb_0055e180(void* args) {
    const auto* vals = reinterpret_cast<const float*>(args);
    const float lat_force = vals[0];
    const float abs_norm = std::fabs(vals[1]);
    const float torque = vals[2] * 0.1f + mb_field<float>(0x00c081ecu);
    accum_front_wheel_ffb_00554e70(
        mb_field<std::int32_t>(0x00c08250u),
        mb_field<float>(0x00c085dcu),
        abs_norm + 0.01f,
        lat_force,
        torque);
}

// Main 00560120..005601A0: record peak drivetrain reaction torques into model_draw_state.
void __cdecl record_engine_torque_00560120(void* args) {
    auto* state = static_cast<std::uint8_t*>(nr2003::graphics::model_draw_state_0051c2d0());
    track_peak_abs_0051c1e0(reinterpret_cast<float*>(state + 0x20), *reinterpret_cast<const float*>(args));
}

void __cdecl record_clutch_torque_00560140(void* args) {
    auto* state = static_cast<std::uint8_t*>(nr2003::graphics::model_draw_state_0051c2d0());
    track_peak_abs_0051c1e0(reinterpret_cast<float*>(state + 0x28), *reinterpret_cast<const float*>(args));
}

void __cdecl record_lrwheel_torque_00560160(void* args) {
    auto* state = static_cast<std::uint8_t*>(nr2003::graphics::model_draw_state_0051c2d0());
    track_peak_abs_0051c1e0(reinterpret_cast<float*>(state + 0x10), *reinterpret_cast<const float*>(args));
}

void __cdecl record_rrwheel_torque_00560180(void* args) {
    auto* state = static_cast<std::uint8_t*>(nr2003::graphics::model_draw_state_0051c2d0());
    track_peak_abs_0051c1e0(reinterpret_cast<float*>(state + 0x18), *reinterpret_cast<const float*>(args));
}

void __cdecl record_outshaft_torque_005601a0(void* args) {
    auto* state = static_cast<std::uint8_t*>(nr2003::graphics::model_draw_state_0051c2d0());
    track_peak_abs_0051c1e0(reinterpret_cast<float*>(state), *reinterpret_cast<const float*>(args));
}

} // namespace

// Main 00554D30..00554E6A: reduces accumulated front-wheel FFB samples into
// 00BF6EC4 (load-weighted steering slip), 00BF6EC8 (lateral force), and
// 00BF6ED0 (steering rack aligning torque), then clears the accumulators.
void __cdecl reduce_front_wheel_ffb_00554d30() {
    const std::int32_t n0 = g_front_ffb_samples_0074c964[0];
    const std::int32_t n1 = g_front_ffb_samples_0074c964[1];
    const float load0 = mb_field<float>(0x00bf6edcu);
    const float load1 = mb_field<float>(0x00bf6ee0u);
    const float load_sum = load1 + load0;

    float inv_n0 = 0.0f;
    float w0 = 0.0f;
    if (n0 > 0 && load_sum > 0.0f) {
        inv_n0 = 1.0f / static_cast<float>(n0);
        w0 = load0 / load_sum;
    }
    const float inv_n1 = (n1 > 0) ? (1.0f / static_cast<float>(n1)) : 0.0f;

    float total_load = load1 * inv_n1 + load0 * inv_n0;
    if (total_load > 1500.0f) {
        total_load = 1500.0f;
    }
    g_front_ffb_load_0074c960 = total_load;

    const float slip0 = mb_field<float>(0x00bf6ed4u);
    const float slip1 = mb_field<float>(0x00bf6ed8u);
    const float lat0 = mb_field<float>(0x00bf6ee4u);
    const float lat1 = mb_field<float>(0x00bf6ee8u);
    const float trq0 = mb_field<float>(0x00bf6eecu);
    const float trq1 = mb_field<float>(0x00bf6ef0u);

    g_front_ffb_samples_0074c964[0] = 0;
    g_front_ffb_samples_0074c964[1] = 0;
    mb_field<float>(0x00bf6ed4u) = 0.0f;
    mb_field<float>(0x00bf6ed8u) = 0.0f;
    mb_field<float>(0x00bf6edcu) = 0.0f;
    mb_field<float>(0x00bf6ee0u) = 0.0f;
    mb_field<float>(0x00bf6ee4u) = 0.0f;
    mb_field<float>(0x00bf6ee8u) = 0.0f;
    mb_field<float>(0x00bf6eecu) = 0.0f;
    mb_field<float>(0x00bf6ef0u) = 0.0f;

    mb_field<float>(0x00bf6ec4u) = (1.0f - w0) * slip1 * inv_n1 + slip0 * w0 * inv_n0;
    mb_field<float>(0x00bf6ec8u) = lat1 * inv_n1 + lat0 * inv_n0;
    mb_field<float>(0x00bf6ed0u) = trq1 * inv_n1 + trq0 * inv_n0;
}

// ---------------------------------------------------------------------------
// Exported shared .data globals (Main 0074E080..0074E878)
// ---------------------------------------------------------------------------
std::int32_t aero_roof_flap_countdown_0074e090 = 1;
float* sym_wind_vec_0074e094[3] = {};
float* setup_swaybar_handles_0074e788[2] = {};
LookupTable1D* camber_grip_tables_0074e080[4] = {
    g_camber_table_front_0074df20.as_table(),
    g_camber_table_front_0074df20.as_table(),
    g_camber_table_rear_0074dfd0.as_table(),
    g_camber_table_rear_0074dfd0.as_table(),
};
LookupTable1D* spring_tables_0074e27c[4] = {
    g_spring_table_0074e100[0].as_table(),
    g_spring_table_0074e100[1].as_table(),
    g_spring_table_0074e100[2].as_table(),
    g_spring_table_0074e100[3].as_table(),
};
LookupTable1D* shock_tables_0074e72c[4] = {
    g_shock_table_0074e290[0].as_table(),
    g_shock_table_0074e290[1].as_table(),
    g_shock_table_0074e290[2].as_table(),
    g_shock_table_0074e290[3].as_table(),
};
float diff_speed_scale_0074e860 = 10000.0f;
SymCallbackFn wheel_brake_callbacks_0074e86c[4] = {
    &record_wheel_brake_0055e450,
    &record_wheel_brake_0055e460,
    &record_wheel_brake_0055e470,
    &record_wheel_brake_0055e480,
};

// ---------------------------------------------------------------------------
// Main 0054CAB0..0054D3F3: Per-wheel tire contact patch force/slip/camber model
// ---------------------------------------------------------------------------
void __cdecl eval_tire_contact_patch_0054cab0(
    std::uint8_t* bank,
    float* out_static_fx, float* out_fx, float* out_fy, float* out_fz,
    float v_long, float v_lat, float v_norm, float v_spin,
    float tire_defl, float rim_defl, float camber_sin,
    float disp_x, float disp_y, float caster_steer) {
    const float slip_vx = v_spin - v_long;
    const float slip_vy = -v_lat;
    const float abs_v_spin = std::fabs(v_spin);
    const std::int32_t wheel_idx = *reinterpret_cast<const std::int32_t*>(bank + 0x6c);

    body_f32(bank, 0x2ec) = slip_vx;
    body_f32(bank, 0x2e8) = slip_vy;
    body_f32(bank, 0x2f0) = v_long;
    body_f32(bank, 0x2cc) = abs_v_spin;
    body_f32(bank, 0x2bc) = camber_sin;
    mb_field<std::int32_t>(0x00c08250u) = wheel_idx;

    if (std::fabs(camber_sin) > 0.86000001f &&
        *reinterpret_cast<const std::int32_t*>(bank + 0x2c0) < 17) {
        mb_field<std::int32_t>(0x00bf6f28u) = 18;
        const std::int32_t side = (wheel_idx & 1) * 2 - 1;
        mb_field<float>(0x00bf6f30u) = (side > 0) ? -1.0f : 1.0f;
    }

    const float stiffness = mb_field<float>(0x00c08444u);

    if (tire_defl >= 0.0f) {
        // Wheel airborne (Main 0054CB6D..0054CB7C jp -> 0054D2F3..0054D3CF).
        mb_field<std::int32_t>(0x00c08284u) = 2;
        *out_fz = 0.0f;
        *out_fy = 0.0f;
        *out_fx = 0.0f;
        *out_static_fx = 0.0f;
        mb_field<float>(0x00c08620u) = 0.0f;
        mb_field<float>(0x00c0828cu) = 0.0f;

        if (rim_defl < 0.0f) {
            const std::uint32_t mat = *reinterpret_cast<const std::uint32_t*>(bank + 0x2c0);
            const float rim_damp = nr2003::core::model_frame_channel_00579ea0(17u, mat);
            const float rim_stiff = nr2003::core::model_frame_channel_00579e80(17u, mat);
            const float rim_force =
                (rim_stiff * stiffness * rim_defl + rim_damp * v_norm) * stiffness;
            *out_fz = rim_force;
            if (rim_force > 500.0f) {
                record_rim_impact_00577260(v_long, v_lat);
            }
        }

        body_f32(bank, 0x2c8) = 0.0f;
        body_f32(bank, 0x2e4) = 0.0f;
        body_f32(bank, 0x2e8) = 0.0f;
        body_f32(bank, 0x2ec) = 0.0f;
        body_f32(bank, 0x2f0) = 0.0f;
        if (wheel_idx < 2) {
            mb_field<float>(0x00c085dcu) = 0.0f;
            mb_field<float>(0x00c081ecu) = 0.0f;
        }
    } else {
        // Wheel in contact (Main 0054CB82..0054D2F2).
        const float speed_sum = std::fabs(slip_vy) + std::fabs(slip_vx) + abs_v_spin;

        const float relax_lat = read_xor_f32(bank, 0xdc, 0xe4, 0xe8);
        const float state_vy = mb_field<float>(0x00c08620u);
        const float filt_vy = (slip_vy - state_vy * abs_v_spin) * relax_lat + state_vy;

        const float relax_long = read_xor_f32(bank, 0xdc, 0xe4, 0xe8);
        const float state_vx = mb_field<float>(0x00c0828cu);
        const float filt_vx = (slip_vx - state_vx * abs_v_spin) * relax_long + state_vx;

        if (mb_field<std::uint8_t>(0x00e843fcu) != 0u) {
            mb_field<float>(0x00c08620u) = filt_vy;
            mb_field<float>(0x00c0828cu) = filt_vx;
        }

        const float fz_tire = stiffness * body_f32(bank, 0x2a8) * stiffness * tire_defl;
        *out_fz = fz_tire;
        const float fz_scaled = fz_tire * 0.00025000001f;
        const float abs_camber = std::fabs(camber_sin);

        const float stiff_load =
            eval_table_1d_005677d1(bank + 0x8ec, fz_tire * body_f32(bank, 0x29c));
        const float stiff_speed = eval_table_1d_005677d1(bank + 0x7ec, abs_v_spin);
        const float lat_stiff =
            stiff_speed * stiff_load * (1.0f - abs_camber * 0.025f) * fz_tire;
        const float long_stiff =
            (1.0f / (fz_scaled * fz_scaled + 1.0f) + 1.0f) * lat_stiff;

        const auto* tire_spec = body_ptr(bank, 0x70);
        const float camber_stiff = -body_f32(const_cast<std::uint8_t*>(tire_spec), 0x20) * lat_stiff;

        const float grip_load = eval_table_1d_005677d1(bank + 0x96c, fz_tire);
        const float base_grip = body_f32(bank, 0xd0) * grip_load;
        float mu_x = body_f32(bank, 0x18) * base_grip;
        float mu_y = body_f32(bank, 0x1c) * base_grip;

        const float camber_eff = (19135.0f / (26789.0f - fz_tire)) * camber_sin;
        const float camber_grip = eval_table_1d_005677d1(
            camber_grip_tables_0074e080[wheel_idx], camber_eff);
        mu_x *= camber_grip;
        mu_y *= camber_grip;

        float rim_force = 0.0f;
        if (rim_defl < 0.0f) {
            const std::uint32_t mat = *reinterpret_cast<const std::uint32_t*>(bank + 0x2c0);
            const float rim_damp = nr2003::core::model_frame_channel_00579ea0(17u, mat);
            const float rim_stiff = nr2003::core::model_frame_channel_00579e80(17u, mat);
            rim_force = (rim_stiff * stiffness * rim_defl + rim_damp * v_norm) * stiffness;
            *out_fz += rim_force;
            mu_x *= 0.15000001f;
            mu_y *= 0.15000001f;
        }

        body_f32(bank, 0xd4) = mu_x;
        body_f32(bank, 0xd8) = mu_y;

        const float peak_fy = fz_tire * mu_y;
        const float peak_fx = fz_tire * mu_x;
        const float inv_peak_fy = (peak_fy > 1e-6f && std::isfinite(peak_fy)) ? (1.0f / peak_fy) : 0.0f;
        const float inv_peak_fx = (peak_fx > 1e-6f && std::isfinite(peak_fx)) ? (1.0f / peak_fx) : 0.0f;
        const float sy = lat_stiff * inv_peak_fy * filt_vy;
        const float sc = camber_stiff * camber_sin * inv_peak_fy;
        const float sx = (filt_vx * inv_peak_fx) * long_stiff;
        const float s_sq = sx * sx + sy * sy;
        const float s_mag = fast_rsqrt(s_sq) * s_sq;

        if (std::fabs(camber_sin) <= 0.89999998f) {
            body_f32(bank, 0x2ac) += sx;
            body_f32(bank, 0x2b0) += sy;
            body_f32(bank, 0x2b4) += s_mag;
            ++(*reinterpret_cast<std::int32_t*>(bank + 0x2b8));
        }

        const float fc = eval_table_1d_005677d1(bank + 0x2f4, sc);
        const float camber_thrust = (1.0f - fc) + fc * fc * sc;
        const float adhesion = eval_table_1d_005677d1(bank + 0x2f4, s_mag);
        const float slide_k = read_xor_f32(bank, 0x108, 0x110, 0x114);

        const float slide_frac = 1.0f - adhesion;
        body_f32(bank, 0x2e4) = slide_frac;

        const float inv_mu_y = (mu_y > 1e-6f && std::isfinite(mu_y)) ? (1.0f / mu_y) : 0.0f;
        const float scaled_vy =
            ((slide_k * adhesion + slide_frac) * inv_mu_y) * mu_x * slip_vy;
        const float slip_speed_sq = slip_vx * slip_vx + scaled_vy * scaled_vy;
        const float inv_slip_speed = fast_rsqrt(slip_speed_sq);
        const float s_mag_eff = adhesion * adhesion * s_mag;
        const float slide_mu =
            eval_table_1d_005677d1(bank + 0x86c, inv_slip_speed * slip_speed_sq) * slide_frac;

        const float k_total = (slide_mu + s_mag_eff) * inv_slip_speed;
        *out_fy = (k_total * scaled_vy + camber_thrust * adhesion) * peak_fy;
        *out_fx = (k_total * slip_vx) * peak_fx;
        *out_static_fx = 0.0f;

        const float rr_force = fz_tire * body_f32(bank, 0x2c4);
        body_f32(bank, 0x2c8) = rr_force;
        float* rr_slot = mb_field<float*>(0x00c081f4u + static_cast<std::uint32_t>(wheel_idx) * 4u);
        *rr_slot += rr_force * body_f32(const_cast<std::uint8_t*>(tire_spec), 0x0);

        if (rim_force > 500.0f) {
            record_rim_impact_00577260(v_long, v_lat);
        }

        if (wheel_idx < 2) {
            const float fy_slip = inv_slip_speed * scaled_vy * peak_fy;
            const float patch_arg = fz_tire * body_f32(bank, 0x2a4);
            const float patch_len = (patch_arg > 0.0f && std::isfinite(patch_arg)) ? std::sqrt(patch_arg) : 0.0f;
            const float inv_long_stiff = (long_stiff > 1e-6f && std::isfinite(long_stiff)) ? (1.0f / long_stiff) : 0.0f;
            const float inv_lat_stiff = (lat_stiff > 1e-6f && std::isfinite(lat_stiff)) ? (1.0f / lat_stiff) : 0.0f;
            const float trail_base =
                (*out_fx * inv_long_stiff) * 0.2f +
                mb_field<float>(0x00c082d4u + static_cast<std::uint32_t>(wheel_idx) * 4u) +
                patch_len * 0.5f + caster_steer;
            const float term_c = (0.2f * inv_lat_stiff) * (*out_fy);
            const float term_slide =
                (trail_base - 0.5f * (adhesion + 1.0f) * patch_len) * (slide_mu * fy_slip);
            const float term_adh =
                (trail_base - 0.80000001f * adhesion * patch_len) * (s_mag_eff * fy_slip);
            mb_field<float>(0x00c085dcu) = filt_vy;
            mb_field<float>(0x00c081ecu) = term_slide + term_adh + term_c * (*out_fx);
        }

        if (speed_sum < 1.3f) {
            const float disp_sq = disp_x * disp_x + disp_y * disp_y;
            const float brake_scale = *mb_field<float*>(0x00e84480u);
            if (disp_sq <= 0.0099999998f * 0.0099999998f) {
                mb_field<std::int32_t>(0x00c08284u) = 0;
                *out_static_fx +=
                    (stiffness * disp_x * -140000.0f - slip_vx * -2000.0f) *
                    stiffness * brake_scale;
                *out_fy += (v_lat * -2000.0f - stiffness * disp_y * 140000.0f) * stiffness;
            } else if (disp_sq <= 0.015f * 0.015f) {
                const float scale = 0.0099999998f / std::sqrt(disp_sq);
                mb_field<std::int32_t>(0x00c08284u) = 1;
                mb_field<float>(0x00c08624u) = scale;
                *out_static_fx +=
                    (scale * stiffness * disp_x * -140000.0f - slip_vx * -2000.0f) *
                    stiffness * brake_scale;
                *out_fy +=
                    (v_lat * -2000.0f - scale * stiffness * disp_y * 140000.0f) * stiffness;
            } else {
                mb_field<std::int32_t>(0x00c08284u) = 2;
            }
        } else {
            mb_field<std::int32_t>(0x00c08284u) = 2;
        }
    }

    body_f32(bank, 0x2e0) = *out_fz;
    body_f32(bank, 0x2dc) = *out_fy;
    body_f32(bank, 0x2d8) = *out_fx;
}

// ---------------------------------------------------------------------------
// Main 0055D9C0..0055E157: Per-wheel contact geometry & tire patch evaluator
// ---------------------------------------------------------------------------
void __cdecl eval_wheel_contact_0055d9c0(std::int32_t wheel_index) {
    const std::uint32_t w4 = static_cast<std::uint32_t>(wheel_index) * 4u;
    std::uint8_t* wheel = mb_field<std::uint8_t*>(0x00c084acu + w4);

    if (wheel_index < 2) {
        std::uint8_t* hub = body_ptr(wheel, 0x6d);
        std::uint8_t* susp = body_ptr(hub, 0x6d);
        sym_mul(mb_cell(0x00c08590u), mb_cell(0x00c08520u + w4), susp + 0x2d5);
        sym_mul(mb_cell(0x00c084fcu), mb_cell(0x00c08224u + w4), susp + 0x2d5);
        sym_add(mb_cell(0x00c084fcu), mb_cell(0x00c084fcu), mb_cell(0x00c0849cu + w4));
        sym_mul(mb_cell(0x00c082acu), mb_cell(0x00c085a4u + w4), hub + 0x35d);
    } else {
        sym_copy(mb_cell(0x00c084fcu), mb_cell(0x00c0849cu + w4));
        std::uint8_t* raxle = mb_field<std::uint8_t*>(0x00c08254u);
        sym_mul(mb_cell(0x00c08590u), mb_cell(0x00c08490u), raxle + 0x2d5);
        sym_mul(mb_cell(0x00c08340u), mb_cell(0x00c081f0u), raxle + 0x35d);
        sym_add(mb_cell(0x00c08590u), mb_cell(0x00c08590u), mb_cell(0x00c08340u));
        sym_add(mb_cell(0x00c08590u), mb_cell(0x00c08590u), mb_cell(0x00c08534u));
    }

    // Main 0055DAE0: wheel spindle axis & contact patch basis.
    sym_sin(mb_cell(0x00c08690u), mb_cell(0x00c08590u));
    sym_cos(mb_cell(0x00c08694u), mb_cell(0x00c08590u));
    sym_cos(mb_cell(0x00c084f4u), mb_cell(0x00c084fcu));
    sym_mul(mb_cell(0x00c08694u), mb_cell(0x00c08694u), mb_cell(0x00c084f4u));
    sym_sin(mb_cell(0x00c08698u), mb_cell(0x00c084fcu));

    std::uint8_t* wheel_rot = wheel + 0x309;
    sym_mat3_mul_vec3_005b8370(mb_cell(0x00c08654u), wheel_rot, mb_cell(0x00c08690u));
    sym_vec3_cross_005b7e90(mb_cell(0x00c085b0u), mb_cell(0x00c08654u), mb_cell(0x00c08628u));
    sym_vec3_normalize_005b7fa0(mb_cell(0x00c085b0u));
    sym_vec3_cross_005b7e90(mb_cell(0x00c083c8u), mb_cell(0x00c08628u), mb_cell(0x00c085b0u));
    sym_vec3_normalize_005b7fa0(mb_cell(0x00c083c8u));

    // Wheel center plane distance & camber sine.
    sym_vec3_dot_005b7e30(mb_cell(0x00c0833cu), wheel + 0x32d, mb_cell(0x00c08628u));
    sym_add(mb_cell(0x00c0833cu), mb_cell(0x00c0833cu), mb_cell(0x00c08568u));
    sym_vec3_dot_005b7e30(mb_cell(0x00c08258u), mb_cell(0x00c08654u), mb_cell(0x00c08628u));

    // Tire & rim deflection geometry.
    sym_mul(mb_cell(0x00c082b8u), mb_cell(0x00c08258u), &g_wheel_width_handles_0074e768[wheel_index]);
    sym_abs(mb_cell(0x00c082b8u), mb_cell(0x00c082b8u));
    sym_vec3_dot_005b7e30(mb_cell(0x00c084f4u), mb_cell(0x00c08654u), mb_cell(0x00c083c8u));
    sym_mul(mb_cell(0x00c08688u), mb_cell(0x00c084f4u), &g_wheel_rim_handles_0074e758[wheel_index]);
    sym_mul(mb_cell(0x00c08488u), mb_cell(0x00c084f4u), &g_wheel_radius_handles_0074e778[wheel_index]);
    sym_mul(mb_cell(0x00c08488u), mb_cell(0x00c084f4u), mb_cell(0x00c08488u));
    sym_add(mb_cell(0x00c085c0u), mb_cell(0x00c08688u), mb_cell(0x00c082b8u));

    sym_sub(mb_cell(0x00c08530u), mb_cell(0x00c0833cu), mb_cell(0x00c085c0u));
    sym_clamp_pos(mb_cell(0x00c08530u), mb_cell(0x00c08530u));
    sym_add(mb_cell(0x00c085c0u), mb_cell(0x00c085c0u), mb_cell(0x00c08488u));
    sym_sub(mb_cell(0x00c0833cu), mb_cell(0x00c0833cu), mb_cell(0x00c085c0u));
    sym_clamp_pos(mb_cell(0x00c0833cu), mb_cell(0x00c0833cu));
    sym_sub(mb_cell(0x00c0833cu), mb_cell(0x00c0833cu), mb_cell(0x00c08530u));

    // Loaded radius & contact patch world point.
    sym_add(mb_cell(0x00c083acu), mb_cell(0x00c0833cu), mb_cell(0x00c08488u));
    sym_add(mb_cell(0x00c083acu), mb_cell(0x00c083acu), mb_cell(0x00c082b8u));
    sym_mul(mb_cell(0x00c083acu), mb_cell(0x00c083acu), mb_cell(0x00c084f4u));
    sym_add(mb_cell(0x00c083acu), mb_cell(0x00c083acu), &g_wheel_rim_handles_0074e758[wheel_index]);

    sym_neg(mb_cell(0x00c0834cu), mb_cell(0x00c085c0u));
    sym_sub(mb_cell(0x00c0834cu), mb_cell(0x00c0834cu), mb_cell(0x00c0833cu));
    sym_vec3_scale_005b7df0(mb_cell(0x00c08670u), mb_cell(0x00c0834cu), mb_cell(0x00c08628u));
    sym_mul(mb_cell(0x00c0834cu), mb_cell(0x00c08258u), &g_wheel_rim_handles_0074e758[wheel_index]);
    sym_vec3_scale_005b7df0(mb_cell(0x00c08388u), mb_cell(0x00c0834cu), mb_cell(0x00c083c8u));
    sym_vec3_add_005b7d70(mb_cell(0x00c08554u), mb_cell(0x00c08670u), mb_cell(0x00c08388u));
    sym_mat3_transpose_mul_vec3_005b87c0(mb_cell(0x00c08670u), wheel_rot, mb_cell(0x00c08554u));
    sym_vec3_add_005b7d70(mb_cell(0x00c08554u), mb_cell(0x00c08554u), wheel + 0x32d);

    // Contact patch velocity relative to surface.
    std::uint8_t* parent_body = body_ptr(wheel, 0x6d);
    sym_vec3_cross_005b7e90(mb_cell(0x00c082a0u), parent_body + 0x3d9, mb_cell(0x00c08670u));
    sym_vec3_add_005b7d70(mb_cell(0x00c082a0u), mb_cell(0x00c082a0u), wheel + 0x3cd);
    sym_mat3_mul_vec3_005b8370(mb_cell(0x00c082a0u), wheel_rot, mb_cell(0x00c082a0u));
    sym_vec3_sub_005b7db0(mb_cell(0x00c082a0u), mb_cell(0x00c082a0u), mb_cell(0x00c08304u));

    sym_mul(mb_cell(0x00c083a0u), wheel + 0x395, mb_cell(0x00c08290u + w4));
    sym_vec3_dot_005b7e30(mb_cell(0x00c08350u), mb_cell(0x00c082a0u), mb_cell(0x00c085b0u));
    sym_vec3_dot_005b7e30(mb_cell(0x00c08300u), mb_cell(0x00c082a0u), mb_cell(0x00c083c8u));
    sym_vec3_dot_005b7e30(mb_cell(0x00c085d8u), mb_cell(0x00c082a0u), mb_cell(0x00c08628u));

    // Static contact displacement.
    sym_vec3_sub_005b7db0(mb_cell(0x00c08594u), mb_cell(0x00c08554u), mb_cell(0x00c08538u));
    sym_vec3_dot_005b7e30(mb_cell(0x00c08680u), mb_cell(0x00c08594u), mb_cell(0x00c085b0u));
    sym_mul(mb_cell(0x00c08638u), mb_cell(0x00c083a0u), &sym_const_dt_0074fd9c);
    sym_sub(mb_cell(0x00c08680u), mb_cell(0x00c08680u), mb_cell(0x00c08638u));
    sym_vec3_dot_005b7e30(mb_cell(0x00c084f8u), mb_cell(0x00c08594u), mb_cell(0x00c083c8u));

    // Invoke per-wheel tire model C callback (0055D880..0055D970 -> 0054CAB0).
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c081e4u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08684u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c083a4u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c082b4u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08350u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08300u));
    sym_push_in_value_0057cba0(mb_cell(0x00c085d8u));
    sym_push_in_value_0057cba0(mb_cell(0x00c083a0u));
    sym_push_in_value_0057cba0(mb_cell(0x00c0833cu));
    sym_push_in_value_0057cba0(mb_cell(0x00c08530u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08258u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08680u));
    sym_push_in_value_0057cba0(mb_cell(0x00c084f8u));
    sym_push_in_value_0057cba0(mb_cell(0x00c082acu));
    sym_emit_call_0057cc10(kWheelTireCallbacks_0074df10[wheel_index]);

    // Assemble world contact force & transform to wheel body frame.
    sym_vec3_scale_005b7df0(mb_cell(0x00c085ccu), mb_cell(0x00c08684u), mb_cell(0x00c085b0u));
    sym_vec3_scale_005b7df0(mb_cell(0x00c08388u), mb_cell(0x00c083a4u), mb_cell(0x00c083c8u));
    sym_vec3_add_005b7d70(mb_cell(0x00c085ccu), mb_cell(0x00c085ccu), mb_cell(0x00c08388u));
    sym_vec3_scale_005b7df0(mb_cell(0x00c08388u), mb_cell(0x00c082b4u), mb_cell(0x00c08628u));
    sym_vec3_add_005b7d70(mb_cell(0x00c085ccu), mb_cell(0x00c085ccu), mb_cell(0x00c08388u));
    sym_mat3_transpose_mul_vec3_005b87c0(mb_cell(0x00c084e4u), wheel_rot, mb_cell(0x00c085ccu));

    sym_vec3_scale_005b7df0(mb_cell(0x00c08388u), mb_cell(0x00c081e4u), mb_cell(0x00c085b0u));
    sym_mat3_transpose_mul_vec3_005b87c0(mb_cell(0x00c08388u), wheel_rot, mb_cell(0x00c08388u));
    sym_add(mb_cell(0x00c084e8u), mb_cell(0x00c084e8u), mb_cell(0x00c0838cu));
    sym_add(mb_cell(0x00c084ecu), mb_cell(0x00c084ecu), mb_cell(0x00c08390u));

    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08608u));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c0860cu));
    sym_push_out_ptr_0057cbd0(mb_cell(0x00c08610u));
    sym_push_in_value_0057cba0(mb_cell(0x00c084e4u));
    sym_push_in_value_0057cba0(mb_cell(0x00c084e8u));
    sym_push_in_value_0057cba0(mb_cell(0x00c084ecu));
    sym_emit_call_0057cc10(&copy_vec3_cb_0055e160);

    sym_vec3_cross_005b7e90(mb_cell(0x00c08614u), mb_cell(0x00c08670u), mb_cell(0x00c08608u));
    sym_add(mb_cell(0x00c08608u), mb_cell(0x00c08608u), mb_cell(0x00c08388u));
    sym_vec6_add_005b8040(wheel + 0x39d, wheel + 0x39d, mb_cell(0x00c08608u));

    if (wheel_index < 2) {
        sym_push_in_value_0057cba0(mb_cell(0x00c083a4u));
        sym_push_in_value_0057cba0(mb_cell(0x00c082b4u));
        sym_push_in_value_0057cba0(mb_cell(0x00c0861cu));
        sym_emit_call_0057cc10(&log_front_wheel_ffb_cb_0055e180);
    }

    sym_mat3_mul_vec3_005b8370(mb_cell(0x00c085ccu), wheel_rot, mb_cell(0x00c08608u));
}

// ---------------------------------------------------------------------------
// Main 0055E3E0, 0055E410: Zero wheel accumulators & rolling-resistance slots
// ---------------------------------------------------------------------------
void __cdecl zero_wheel_rr_slots_0055e3e0(void*) {
    for (std::uint32_t i = 0; i < 4u; ++i) {
        *mb_field<float*>(0x00c081f4u + i * 4u) = 0.0f;
    }
}

void __cdecl zero_wheel_accumulators_0055e410() {
    for (std::uint32_t i = 0; i < 4u; ++i) {
        std::uint8_t* wheel = mb_field<std::uint8_t*>(0x00c084acu + i * 4u);
        sym_vec6_copy_005b7fe0(wheel + 0x39d, mb_cell(0x00c08238u));
    }
    sym_emit_call_0057cc10(&zero_wheel_rr_slots_0055e3e0);
}

// ---------------------------------------------------------------------------
// Main 0055E450..0055E480: Per-wheel brake heat/torque callbacks
// ---------------------------------------------------------------------------
void __cdecl record_wheel_brake_0055e450(void* args) {
    mb_field<float>(0x00bf3c88u) = *reinterpret_cast<const float*>(args);
}

void __cdecl record_wheel_brake_0055e460(void* args) {
    mb_field<float>(0x00bf46c1u) = *reinterpret_cast<const float*>(args);
}

void __cdecl record_wheel_brake_0055e470(void* args) {
    mb_field<float>(0x00bf50fau) = *reinterpret_cast<const float*>(args);
}

void __cdecl record_wheel_brake_0055e480(void* args) {
    mb_field<float>(0x00bf5b33u) = *reinterpret_cast<const float*>(args);
}

// ---------------------------------------------------------------------------
// Main 0055E490..0055E9AB: Spring, shock, camber & setup lookup tables
// ---------------------------------------------------------------------------
void __cdecl build_spring_table_0055e490(
    LookupTable1D* table, float spring_rate, float travel_max,
    float bumpstop_len, float bumpstop_rate) {
    const float bump_start = travel_max - bumpstop_len;
    for (std::int32_t i = 0; i < 20; ++i) {
        const float x = static_cast<float>(i) * 0.0099999998f;
        float force = x * spring_rate;
        if (x > bump_start && bumpstop_len > 0.0f) {
            const float t = (x - bump_start) / bumpstop_len;
            force += t * t * t * bumpstop_rate;
        }
        table->values[i] = force;
    }
    // Rebound stop at index 0 (Main 0055E4F2..0055E50A).
    table->values[0] = 39.369999f * 4.448f * -1500.0f * -0.0099999998f;
}

void __cdecl build_shock_table_0055e510(
    LookupTable1D* table, float damper_scale, float rebound_scale,
    float /*unused_bump_rate*/, float bump_scale, float /*unused_rebound_rate*/) {
    // Stock Main 0055E510..0055E5C7: fmul [esp+0x20] before `add esp, 8` reads
    // arg2 (damper_scale = kShockBaseScale_006f5cc0[i]), NOT arg4/arg6 (which
    // are unused 00C086C0/00C086D0 integers = 0).
    float v = -0.35f;
    for (std::int32_t i = 0; i < 35; ++i) {
        const float base = eval_table_1d_005677d1(&kBaseShockCurve_006f5b50, -(v * damper_scale));
        table->values[i] = base * damper_scale * bump_scale;
        v += 0.0099999998f;
    }
    v += 0.0099999998f;
    table->values[35] = 0.0f;
    for (std::int32_t i = 36; i < 70; ++i) {
        const float base = eval_table_1d_005677d1(&kBaseShockCurve_006f5b50, v * damper_scale);
        table->values[i] = base * damper_scale * rebound_scale * -0.60000002f;
        v += 0.0099999998f;
    }
}

void __cdecl update_wheel_brake_bias_0055e5e0(std::int32_t wheel_index) {
    const float val = setup_field(wheel_index < 2 ? 0x29u : 0x2au);
    mb_field<float>(0x00c086b0u + static_cast<std::uint32_t>(wheel_index) * 4u) = val * 0.5f;
}

void __cdecl update_wheel_camber_0055e620(std::int32_t wheel_index) {
    float* slot = mb_field<float*>(0x00c0849cu + static_cast<std::uint32_t>(wheel_index) * 4u);
    if (!slot) {
        return;
    }
    if (wheel_index == 0 || wheel_index == 1) {
        *slot = 0.0f;
    } else {
        *slot = kWheelSignB_006f5bd0[wheel_index] *
                setup_field(static_cast<std::uint32_t>(wheel_index + 0x8d));
    }
}

void __cdecl rebuild_spring_table_0055e680(std::int32_t wheel_index) {
    build_spring_table_0055e490(
        spring_tables_0074e27c[wheel_index],
        g_spring_rate_0074e0a0[wheel_index],
        g_spring_travel_0074e0b0[wheel_index],
        g_bumpstop_len_0074e0c0[wheel_index],
        g_bumpstop_rate_0074e0d0[wheel_index]);
}

void __cdecl update_brake_balance_0055e6d0(std::int32_t axle_index) {
    const float bias = setup_field(0x28u);
    const auto model_idx = nr2003::core::selected_server_model_0055ab00();
    const auto* model = nr2003::core::server_model_interface_00562f70(
        static_cast<std::uint32_t>(model_idx));
    const float max_brake = *reinterpret_cast<const float*>(model + 0x582);

    if (axle_index == 0) {
        sym_write_var_0057c990(mb_cell(0x00c0850cu), max_brake * bias);
        sym_write_var_0057c990(mb_cell(0x00c08518u), (1.0f - bias) * max_brake);
    } else if (axle_index == 1) {
        sym_write_var_0057c990(mb_cell(0x00c08510u), max_brake * bias);
        sym_write_var_0057c990(mb_cell(0x00c08514u), (1.0f - bias) * max_brake);
    }
}

void __cdecl rebuild_shock_table_0055e790(std::int32_t wheel_index) {
    const std::uint32_t w4 = static_cast<std::uint32_t>(wheel_index) * 4u;
    build_shock_table_0055e510(
        shock_tables_0074e72c[wheel_index],
        kShockBaseScale_006f5cc0[wheel_index],
        g_shock_rebound_0074e0e0[wheel_index],
        mb_field<float>(0x00c086c0u + w4),
        g_shock_bump_0074e0f0[wheel_index],
        mb_field<float>(0x00c086d0u + w4));
}

void __cdecl set_gear_override_0055e7e0(std::int32_t gear_index) {
    mb_field<std::uint8_t>(0x00c08704u) = 1u;
    mb_field<std::int32_t>(0x00c086e0u + static_cast<std::uint32_t>(gear_index) * 4u) = 1;
}

void __cdecl clear_gear_override_0055e800(std::int32_t gear_index) {
    mb_field<std::uint8_t>(0x00c08704u) = 1u;
    mb_field<std::int32_t>(0x00c086e0u + static_cast<std::uint32_t>(gear_index) * 4u) = 0;
}

void __cdecl reset_all_gear_overrides_0055e820() {
    for (std::uint32_t i = 0; i < 9u; ++i) {
        mb_field<std::int32_t>(0x00c086e0u + i * 4u) = 0;
    }
    mb_field<std::uint8_t>(0x00c08704u) = 1u;
}

void __cdecl sync_gear_overrides_0055e840() {
    for (std::uint32_t i = 0; i < 9u; ++i) {
        const auto enabled = nr2003::graphics::model_draw_feature_00548a00(i) & 0xffu;
        mb_field<std::int32_t>(0x00c086e0u + i * 4u) = enabled ? 1 : 0;
    }
    mb_field<std::uint8_t>(0x00c08704u) = 1u;
}

void __cdecl rebuild_all_suspension_tables_0055e880() {
    for (std::int32_t i = 0; i < 4; ++i) {
        rebuild_spring_table_0055e680(i);
        rebuild_shock_table_0055e790(i);
    }
}

void __cdecl build_camber_grip_table_0055e8f0(
    LookupTable1D* table, float min_grip, float half_angle_deg) {
    const double half_rad = static_cast<double>(half_angle_deg * kDegToRad);
    const double k = -std::log(0.5) / (half_rad * half_rad);
    const double span = 1.0 - static_cast<double>(min_grip);
    float x = -0.2f;
    for (std::int32_t i = 0; i < 41; ++i) {
        const double g = span * std::exp(-k * static_cast<double>(x) * static_cast<double>(x)) +
                         static_cast<double>(min_grip);
        table->values[i] = static_cast<float>(g);
        x += 0.0099999998f;
    }
    table->values[0] = table->values[1];
    table->values[40] = table->values[39];
}

void __cdecl rebuild_camber_grip_tables_0055e980() {
    build_camber_grip_table_0055e8f0(g_camber_table_front_0074df20.as_table(), 0.7f, 10.0f);
    build_camber_grip_table_0055e8f0(g_camber_table_rear_0074dfd0.as_table(), 0.7f, 10.0f);
}

// ---------------------------------------------------------------------------
// Main 0055E9B0..0055F87B: Bind 16 chassis bodies, setup fields & tables
// ---------------------------------------------------------------------------
void __cdecl bind_vehicle_setup_0055e9b0() {
    const auto model_idx = nr2003::core::selected_server_model_0055ab00();
    std::uint8_t* model = nr2003::core::server_model_interface_00562f70(
        static_cast<std::uint32_t>(model_idx));
    const std::uint8_t* chassis_spec = *reinterpret_cast<const std::uint8_t* const*>(model + 0x58a);

    // Ensure runtime symbolic handles point to their stock 00C08xxx cells before writing.
    setup_swaybar_handles_0074e788[0] = &mb_field<float>(0x00c0843cu);
    setup_swaybar_handles_0074e788[1] = &mb_field<float>(0x00c08440u);
    for (std::uint32_t i = 0; i < 4u; ++i) {
        g_wheel_radius_handles_0074e778[i] = &mb_field<float>(0x00c08708u + i * 4u);
    }

    mb_field<float>(0x00c0843cu) = setup_field(0x63u);
    mb_field<float>(0x00c08440u) = setup_field(0x64u);
    sym_write_var_0057c990(&setup_swaybar_handles_0074e788[0], setup_field(0x63u));
    sym_write_var_0057c990(&setup_swaybar_handles_0074e788[1], setup_field(0x64u));
    sym_write_var_0057c990(mb_cell(0x00c08490u), setup_field(0x9cu));
    sym_write_var_0057c990(mb_cell(0x00c081f0u), setup_field(0x9bu));
    sym_write_var_0057c990(mb_cell(0x00c08534u), setup_field(0x9du));

    // Bind all 16 articulated chassis bodies (Main 0055EA5F..0055EB55).
    auto* chassis = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("chassis"));
    auto* ballast = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("ballast"));
    auto* fuel = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("fuel"));
    auto* lfsusp = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("lfsusp"));
    auto* rfsusp = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("rfsusp"));
    auto* lfhub = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("lfhub"));
    auto* rfhub = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("rfhub"));
    auto* lfwheel = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("lfwheel"));
    auto* rfwheel = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("rfwheel"));
    auto* raxle = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("raxle"));
    auto* lrwheel = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("lrwheel"));
    auto* rrwheel = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("rrwheel"));
    auto* engine = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("engine"));
    auto* clutch = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("clutch"));
    auto* outshaft = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("outshaft"));
    auto* head = static_cast<std::uint8_t*>(find_chassis_entry_005b2b20("head"));

    mb_field<std::uint8_t*>(0x00c08378u) = chassis;
    mb_field<std::uint8_t*>(0x00c084bcu) = ballast;
    mb_field<std::uint8_t*>(0x00c08234u) = fuel;
    mb_field<std::uint8_t*>(0x00c084c0u) = lfsusp;
    mb_field<std::uint8_t*>(0x00c08310u) = rfsusp;
    mb_field<std::uint8_t*>(0x00c084f0u) = lfhub;
    mb_field<std::uint8_t*>(0x00c082e0u) = rfhub;
    mb_field<std::uint8_t*>(0x00c084acu) = lfwheel;
    mb_field<std::uint8_t*>(0x00c084b0u) = rfwheel;
    mb_field<std::uint8_t*>(0x00c08254u) = raxle;
    mb_field<std::uint8_t*>(0x00c084b4u) = lrwheel;
    mb_field<std::uint8_t*>(0x00c084b8u) = rrwheel;
    mb_field<std::uint8_t*>(0x00c08318u) = engine;
    mb_field<std::uint8_t*>(0x00c08500u) = clutch;
    mb_field<std::uint8_t*>(0x00c08394u) = outshaft;
    mb_field<std::uint8_t*>(0x00c0866cu) = head;

    // Per-wheel setup fields, tire specs, and stagger (Main 0055EB55..0055ED5E).
    for (std::int32_t i = 0; i < 4; ++i) {
        const std::uint32_t w4 = static_cast<std::uint32_t>(i) * 4u;
        const std::uint32_t base_idx = static_cast<std::uint32_t>(i + 0x14);
        if (i == 0 || i == 1) {
            sym_write_var_0057c990(mb_cell(0x00c0849cu + w4), 0.0f);
        } else {
            sym_write_var_0057c990(
                mb_cell(0x00c0849cu + w4),
                kWheelSignB_006f5bd0[i] * setup_field(base_idx + 0x79u));
        }

        mb_field<float>(0x00c086b0u + w4) = setup_field(i < 2 ? 0x29u : 0x2au) * 0.5f;
        g_spring_rate_0074e0a0[i] = setup_field(base_idx);
        g_bumpstop_len_0074e0c0[i] = setup_field(base_idx + 0x8u);
        g_shock_rebound_0074e0e0[i] = setup_field(base_idx + 0x6du);
        g_shock_bump_0074e0f0[i] = setup_field(base_idx + 0x71u);
        mb_field<float>(0x00c086c0u + w4) = setup_field(base_idx - 0xcu);
        mb_field<float>(0x00c086d0u + w4) = setup_field(base_idx - 0x4u);

        std::uint8_t* bank = tire_bank(i);
        body_f32(bank, 0x0) = setup_field(static_cast<std::uint32_t>(i));
        g_bumpstop_rate_0074e0d0[i] = setup_field(base_idx + 0x75u);
        mb_field<float>(0x00c083b0u + w4) = setup_field(base_idx + 0x7du);
        mb_field<float>(0x00c084c8u + w4) = setup_field(base_idx + 0x99u);
        g_spring_travel_0074e0b0[i] =
            setup_field(base_idx + 0x81u) * 0.54000002f + mb_field<float>(0x00c083b0u + w4);

        auto* tire_spec = body_ptr(bank, 0x70);
        g_wheel_rim_handles_0074e758[i] = reinterpret_cast<float*>(tire_spec + 0x4);
        g_wheel_width_handles_0074e768[i] = reinterpret_cast<float*>(tire_spec + 0x8);
        sym_write_var_0057c990(&g_wheel_radius_handles_0074e778[i], body_f32(tire_spec, 0x1c));

        // Right-side tire stagger (Main 0055ED01..0055ED26).
        if ((i & 1) != 0) {
            const float stagger = setup_field(static_cast<std::uint32_t>((i >> 1) + 0x41));
            *g_wheel_radius_handles_0074e778[i] = *g_wheel_radius_handles_0074e778[i - 1] + stagger;
        }
        sym_set_constant_0057ca60(mb_cell(0x00c08290u + w4), body_f32(tire_spec, 0x0));
    }

    // Chassis mass, inertia, CG, wheelbase, track width & ballast placement (Main 0055ED5F..0055EFD5).
    mb_field<float>(0x00c083c4u) = setup_field(0xb1u);
    const auto spec_f32 = [&](std::uint32_t off) -> float {
        return *reinterpret_cast<const float*>(chassis_spec + off);
    };

    const float rear_axle_mass = spec_f32(0x20u);
    body_f32(raxle, 0x5d) = rear_axle_mass;

    auto* tire_spec0 = body_ptr(tire_bank(0), 0x70);
    auto* tire_spec1 = body_ptr(tire_bank(1), 0x70);
    auto* tire_spec2 = body_ptr(tire_bank(2), 0x70);
    auto* tire_spec3 = body_ptr(tire_bank(3), 0x70);

    const float total_mass = kDriverMassKg + spec_f32(0x08u);
    const float sprung_mass = total_mass - kBallastMassKg -
                              body_f32(tire_spec0, 0x10) - body_f32(tire_spec1, 0x10) -
                              body_f32(tire_spec2, 0x10) - body_f32(tire_spec3, 0x10) -
                              spec_f32(0x1cu) - rear_axle_mass;
    body_f32(chassis, 0x5d) = sprung_mass;
    body_f32(chassis, 0x61) = total_mass * spec_f32(0x10u);
    body_f32(chassis, 0x65) = total_mass * spec_f32(0x14u);
    body_f32(chassis, 0x69) = total_mass * spec_f32(0x18u);

    const float wheelbase = spec_f32(0x38u);
    const float front_dist =
        ((total_mass - kBallastMassKg) * spec_f32(0x48u) -
         body_f32(tire_spec2, 0x10) - body_f32(tire_spec3, 0x10) - rear_axle_mass) /
        sprung_mass * wheelbase;
    const float rear_dist = wheelbase - front_dist;

    body_f32(lfsusp, 0x44) = front_dist;
    body_f32(rfsusp, 0x44) = front_dist;
    mb_field<float>(0x00c08344u) = 0.455f; // 0x3ee8f5c3
    mb_field<float>(0x00c0839cu) = spec_f32(0x40u) * 0.5f;
    body_f32(raxle, 0x44) = -rear_dist;

    const float front_half_track = spec_f32(0x3cu) * 0.5f;
    const float rear_half_track = spec_f32(0x40u) * 0.5f;
    body_f32(lfsusp, 0x48) = front_half_track;
    body_f32(rfsusp, 0x48) = -front_half_track;
    body_f32(lrwheel, 0x48) = rear_half_track;
    body_f32(rrwheel, 0x48) = -rear_half_track;

    body_f32(ballast, 0x5d) = kBallastMassKg;
    const float fuel_mass_nom = spec_f32(0x24u);
    const float nom_front_frac =
        (((front_dist - spec_f32(0x2cu)) / wheelbase) * fuel_mass_nom +
         (total_mass - kBallastMassKg) * spec_f32(0x48u)) /
        (total_mass + fuel_mass_nom - kBallastMassKg);
    const float ballast_x_base = front_dist - nom_front_frac * wheelbase;

    const float ballast_x =
        ballast_x_base - (setup_field(0xa8u) + setup_field(0xa7u)) * kBallastPosScale * wheelbase;
    body_f32(ballast, 0x44) = ballast_x;

    const float half_track_at_cg =
        (body_f32(lrwheel, 0x48) - body_f32(lfsusp, 0x48)) * (front_dist / wheelbase) +
        body_f32(lfsusp, 0x48);
    const float ballast_y =
        2.0f * ((setup_field(0xa5u) + setup_field(0xa7u)) * kBallastPosScale * half_track_at_cg);
    body_f32(ballast, 0x48) = ballast_y;
    body_f32(ballast, 0x4c) = -0.125f; // 0xbe000000

    body_f32(lfsusp, 0x4c) = -mb_field<float>(0x00c083b0u);
    body_f32(rfsusp, 0x4c) = -mb_field<float>(0x00c083b4u);
    sym_write_var_0057c990(mb_cell(0x00c08664u), 0.0f);

    // Rear axle static height, roll & trackbar geometry (Main 0055EFDE..0055F142).
    const float f93 = setup_field(0x93u);
    const float f91 = setup_field(0x91u);
    const float f94 = setup_field(0x94u);
    const float f92 = setup_field(0x92u);
    mb_field<float>(0x00c083a8u) = (f92 + f93) - (f91 + f94);

    body_f32(raxle, 0x4c) =
        (mb_field<float>(0x00c083bcu) + mb_field<float>(0x00c083b8u)) * -0.5f;
    const float rear_roll =
        (mb_field<float>(0x00c083bcu) - mb_field<float>(0x00c083b8u)) / spec_f32(0x40u);
    body_f32(raxle, 0x59) = rear_roll * kRadToDeg;
    mb_field<float>(0x00c0869cu) = rear_roll * spec_f32(0x40u) * 0.5f;
    body_f32(lrwheel, 0x4c) = 0.0f;
    body_f32(rrwheel, 0x4c) = 0.0f;

    const float rear_tire_r = body_f32(tire_spec2, 0x0);
    const float trackbar_avg = (setup_field(0x2eu) + setup_field(0x2du)) * 0.5f;
    const float rear_axle_dz = rear_tire_r - trackbar_avg - spec_f32(0x6cu);
    mb_field<float>(0x00c085acu) = rear_axle_dz;
    body_f32(raxle, 0x4c) -= rear_axle_dz;
    body_f32(lrwheel, 0x4c) = rear_axle_dz;
    body_f32(rrwheel, 0x4c) = rear_axle_dz;

    sym_write_var_0057c990(mb_cell(0x00c0867cu), setup_field(0x99u));
    sym_write_var_0057c990(mb_cell(0x00c08280u), setup_field(0x9au));

    // Unsprung hub/wheel masses & protected fuel mass/inertia (Main 0055F143..0055F323).
    body_f32(lfhub, 0x5d) = body_f32(tire_spec0, 0x10);
    body_f32(rfhub, 0x5d) = body_f32(tire_spec1, 0x10);
    body_f32(lrwheel, 0x5d) = body_f32(tire_spec2, 0x10);
    body_f32(rrwheel, 0x5d) = body_f32(tire_spec3, 0x10);

    const float fuel_mass = static_cast<float>(read_xor_f64(model, 0x518, 0x520, 0x524));
    body_f32(fuel, 0x5d) = -fuel_mass - 0.001f;
    const float fuel_inertia_k = spec_f32(0x28u);
    body_f32(fuel, 0x61) = static_cast<float>(read_xor_f64(model, 0x518, 0x520, 0x524)) * fuel_inertia_k;
    body_f32(fuel, 0x65) = static_cast<float>(read_xor_f64(model, 0x518, 0x520, 0x524)) * fuel_inertia_k;
    body_f32(fuel, 0x69) = static_cast<float>(read_xor_f64(model, 0x518, 0x520, 0x524)) * fuel_inertia_k;
    body_f32(fuel, 0x44) = spec_f32(0x2cu);
    body_f32(fuel, 0x48) = spec_f32(0x30u);
    body_f32(fuel, 0x4c) = spec_f32(0x34u);

    diff_speed_scale_0074e860 = spec_f32(0x94u);

    // Brake bias symbolic variables (Main 0055F324..0055F3A2).
    const float brake_bias = setup_field(0x28u);
    const float max_brake = *reinterpret_cast<const float*>(model + 0x582);
    sym_write_var_0057c990(mb_cell(0x00c0850cu), max_brake * brake_bias);
    sym_write_var_0057c990(mb_cell(0x00c08510u), max_brake * brake_bias);
    sym_write_var_0057c990(mb_cell(0x00c08514u), max_brake * (1.0f - brake_bias));
    sym_write_var_0057c990(mb_cell(0x00c08518u), max_brake * (1.0f - brake_bias));

    // Suspension anti-dive, anti-squat, caster, KPI & camber angles (Main 0055F3A3..0055F540).
    body_f32(lrwheel, 0x51) = mb_field<float>(0x00c086b8u) * -kRadToDeg;
    body_f32(rrwheel, 0x51) = mb_field<float>(0x00c086bcu) * kRadToDeg;

    const float lf_caster = setup_field(0x43u);
    const float rf_caster = setup_field(0x44u);
    const float anti_dive_deg =
        std::atan2(spec_f32(0x70u) * spec_f32(0x5cu), front_dist) * kRadToDeg;
    body_f32(rfsusp, 0x55) = anti_dive_deg;
    body_f32(lfsusp, 0x55) = anti_dive_deg;
    body_f32(lfhub, 0x55) = -anti_dive_deg - kRadToDegPrec * lf_caster;
    body_f32(rfhub, 0x55) = -anti_dive_deg - kRadToDegPrec * rf_caster;
    body_f32(raxle, 0x55) =
        -std::atan2(spec_f32(0x74u) * spec_f32(0x5cu), rear_dist) * kRadToDegPrec;

    const float kpi_deg = kRadToDegPrec * spec_f32(0x78u);
    const float susp_roll_deg =
        std::atan2(spec_f32(0x68u), front_half_track) * kRadToDegPrec;
    body_f32(lfsusp, 0x59) = -susp_roll_deg;
    body_f32(lfhub, 0x59) = (kpi_deg - body_f32(lfsusp, 0x59)) - kRadToDegPrec * setup_field(0x8du);
    body_f32(lfwheel, 0x59) = -kpi_deg;

    body_f32(rfsusp, 0x59) = susp_roll_deg;
    body_f32(rfhub, 0x59) =
        kRadToDegPrec * setup_field(0x8eu) - (kpi_deg + body_f32(rfsusp, 0x59));
    body_f32(rfwheel, 0x59) = kpi_deg;

    // Rebuild spring, shock, and camber lookup tables (Main 0055F541..0055F54A).
    rebuild_all_suspension_tables_0055e880();
    rebuild_camber_grip_tables_0055e980();

    // Bump-steer, camber-gain, and caster-trail symbolic variables (Main 0055F54B..0055F6DE).
    sym_write_var_0057c990(mb_cell(0x00c08520u), kWheelSignA_006f5bc0[0] * spec_f32(0x88u));
    sym_write_var_0057c990(mb_cell(0x00c08524u), kWheelSignA_006f5bc0[1] * spec_f32(0x88u));
    sym_write_var_0057c990(mb_cell(0x00c08528u), kWheelSignA_006f5bc0[2] * spec_f32(0x8cu));
    sym_write_var_0057c990(mb_cell(0x00c0852cu), kWheelSignA_006f5bc0[3] * spec_f32(0x8cu));

    const float front_camber_gain_l = spec_f32(0x80u);
    const float front_camber_gain_r =
        (mb_field<std::int32_t>(0x00bddde0u) < 0) ? spec_f32(0x7cu) : spec_f32(0x80u);
    sym_write_var_0057c990(mb_cell(0x00c08224u), kWheelSignB_006f5bd0[0] * front_camber_gain_l);
    sym_write_var_0057c990(mb_cell(0x00c08228u), kWheelSignB_006f5bd0[1] * front_camber_gain_r);
    sym_write_var_0057c990(mb_cell(0x00c0822cu), kWheelSignB_006f5bd0[2] * spec_f32(0x84u));
    sym_write_var_0057c990(mb_cell(0x00c08230u), kWheelSignB_006f5bd0[3] * spec_f32(0x84u));

    const float caster_trail_gain = spec_f32(0x90u);
    sym_write_var_0057c990(mb_cell(0x00c085a4u), -caster_trail_gain);
    sym_write_var_0057c990(mb_cell(0x00c085a8u), caster_trail_gain);

    mb_field<float>(0x00c082d4u) = -(body_f32(tire_spec0, 0x0) * lf_caster);
    mb_field<float>(0x00c082d8u) = -(body_f32(tire_spec1, 0x0) * rf_caster);
    mb_field<float>(0x00c08718u) = 1.0f / (body_f32(clutch, 0x61) + body_f32(engine, 0x61));
    mb_field<float>(0x00c0871cu) = 1.0f / (body_f32(rrwheel, 0x65) + body_f32(lrwheel, 0x65));

    // Register contact I/O symbolic variables & reserved outputs (Main 0055F6DF..0055F826).
    for (std::uint32_t va = 0x00c08238u; va < 0x00c08250u; va += 4u) {
        sym_write_var_0057c990(mb_cell(va), 0.0f);
    }
    sym_write_var_0057c990(mb_cell(0x00c08628u), 0.0f);
    sym_write_var_0057c990(mb_cell(0x00c0862cu), 0.0f);
    sym_write_var_0057c990(mb_cell(0x00c08630u), 1.0f);
    sym_write_var_0057c990(mb_cell(0x00c08568u), 1000000.0f); // 0x49742400
    sym_write_var_0057c990(mb_cell(0x00c08304u), 0.0f);
    sym_write_var_0057c990(mb_cell(0x00c08308u), 0.0f);
    sym_write_var_0057c990(mb_cell(0x00c0830cu), 0.0f);
    sym_write_var_0057c990(mb_cell(0x00c08538u), 0.0f);
    sym_write_var_0057c990(mb_cell(0x00c0853cu), 0.0f);
    sym_write_var_0057c990(mb_cell(0x00c08540u), 0.0f);

    const std::uint32_t reserved_vas[] = {
        0x00c085ccu, 0x00c085d0u, 0x00c085d4u,
        0x00c08554u, 0x00c08558u, 0x00c0855cu,
        0x00c082a0u, 0x00c082a4u, 0x00c082a8u,
        0x00c08594u, 0x00c08598u, 0x00c0859cu,
    };
    for (std::uint32_t va : reserved_vas) {
        sym_write_reserved_0057ca10(mb_cell(va), 0.0f);
    }

    for (std::uint32_t va = 0x00c081f4u; va < 0x00c08204u; va += 4u) {
        sym_write_var_0057c990(mb_cell(va), 0.0f);
    }

    sync_gear_overrides_0055e840();
    init_drivetrain_coupling_0055f880();

    aero_roof_flap_countdown_0074e090 = 1;
    sym_write_var_0057c990(&sym_wind_vec_0074e094[0], mb_field<float>(0x00e0b840u));
    sym_write_var_0057c990(&sym_wind_vec_0074e094[1], mb_field<float>(0x00e0b844u));
    sym_write_var_0057c990(&sym_wind_vec_0074e094[2], mb_field<float>(0x00e0b848u));

    // Tail call 00410B30: zero aero/debug state words.
    mb_field<std::uint32_t>(0x007636e0u) = 0u;
    mb_field<std::uint32_t>(0x007636e4u) = 0u;
    reset_all_ai_roof_flaps();
}

// ---------------------------------------------------------------------------
// Main 0055F880, 0055F8E0 -> 0055F8F0, 0055FC50: Drivetrain inertia coupling
// ---------------------------------------------------------------------------
void __cdecl init_drivetrain_coupling_0055f880() {
    auto* draw_state = static_cast<std::uint8_t*>(nr2003::graphics::model_draw_state_0051c2d0());
    *reinterpret_cast<float*>(draw_state + 0x8) = -1.0f;
    *reinterpret_cast<std::int32_t*>(draw_state + 0xc) = 1;

    for (std::int32_t r = 0; r < 6; ++r) {
        for (std::int32_t c = 0; c < 6; ++c) {
            float** slot = &g_drivetrain_mat_0074e7b8[r * 6 + c];
            if (r < 5 && c < 5) {
                sym_write_var_0057c990(slot, 0.0f);
            } else {
                sym_set_constant_0057ca60(slot, 0.0f);
            }
        }
    }
    g_drivetrain_vel_0074e7a0[5] = sym_const_zero_0074fd80;
}

void __cdecl eval_tire_forces_0055f8e0() {
    eval_drivetrain_coupling_0055f8f0();
}

void __cdecl eval_drivetrain_coupling_0055f8f0() {
    sym_push_in_value_0057cba0(mb_cell(0x00e84484u));
    sym_push_in_value_0057cba0(mb_cell(0x00e84488u));
    sym_emit_call_0057cc10(&update_drivetrain_coupling_matrix_0055fc50);

    std::uint8_t* engine = mb_field<std::uint8_t*>(0x00c08318u);
    std::uint8_t* clutch = mb_field<std::uint8_t*>(0x00c08500u);
    std::uint8_t* outshaft = mb_field<std::uint8_t*>(0x00c08394u);
    std::uint8_t* lrwheel = mb_field<std::uint8_t*>(0x00c084b4u);
    std::uint8_t* rrwheel = mb_field<std::uint8_t*>(0x00c084b8u);
    std::uint8_t* chassis = mb_field<std::uint8_t*>(0x00c08378u);

    sym_copy(&g_drivetrain_vel_0074e7a0[0], engine + 0x391);
    sym_copy(&g_drivetrain_vel_0074e7a0[1], clutch + 0x391);
    sym_copy(&g_drivetrain_vel_0074e7a0[2], outshaft + 0x391);
    sym_copy(&g_drivetrain_vel_0074e7a0[3], lrwheel + 0x395);
    sym_copy(&g_drivetrain_vel_0074e7a0[4], rrwheel + 0x395);

    sym_mat6_mul_vec6_005b8fd0(
        g_drivetrain_vel_0074e7a0, g_drivetrain_mat_0074e7b8, g_drivetrain_vel_0074e7a0);

    // Apply impulse velocity deltas to joint rates and body spatial rates.
    sym_add(engine + 0x391, engine + 0x391, &g_drivetrain_vel_0074e7a0[0]);
    sym_add(clutch + 0x391, clutch + 0x391, &g_drivetrain_vel_0074e7a0[1]);
    sym_add(outshaft + 0x391, outshaft + 0x391, &g_drivetrain_vel_0074e7a0[2]);
    sym_add(lrwheel + 0x395, lrwheel + 0x395, &g_drivetrain_vel_0074e7a0[3]);
    sym_add(rrwheel + 0x395, rrwheel + 0x395, &g_drivetrain_vel_0074e7a0[4]);

    sym_add(engine + 0x3d9, engine + 0x3d9, &g_drivetrain_vel_0074e7a0[0]);
    sym_add(clutch + 0x3d9, clutch + 0x3d9, &g_drivetrain_vel_0074e7a0[1]);
    sym_add(outshaft + 0x3d9, outshaft + 0x3d9, &g_drivetrain_vel_0074e7a0[2]);
    sym_add(lrwheel + 0x3dd, lrwheel + 0x3dd, &g_drivetrain_vel_0074e7a0[3]);
    sym_add(rrwheel + 0x3dd, rrwheel + 0x3dd, &g_drivetrain_vel_0074e7a0[4]);

    // Convert velocity deltas to reaction torques on chassis and log peak torques.
    sym_vec6_scale_005b80c0(
        g_drivetrain_vel_0074e7a0, &sym_const_inv_dt_0074fda0, g_drivetrain_vel_0074e7a0);

    sym_mul(mb_cell(0x00c08338u), &g_drivetrain_vel_0074e7a0[0], engine + 0x179);
    sym_sub(chassis + 0x3a9, chassis + 0x3a9, mb_cell(0x00c08338u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08338u));
    sym_emit_call_0057cc10(&record_engine_torque_00560120);

    sym_mul(mb_cell(0x00c08338u), &g_drivetrain_vel_0074e7a0[1], clutch + 0x179);
    sym_sub(chassis + 0x3a9, chassis + 0x3a9, mb_cell(0x00c08338u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08338u));
    sym_emit_call_0057cc10(&record_clutch_torque_00560140);

    sym_mul(mb_cell(0x00c08338u), &g_drivetrain_vel_0074e7a0[2], outshaft + 0x179);
    sym_sub(chassis + 0x3a9, chassis + 0x3a9, mb_cell(0x00c08338u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08338u));
    sym_emit_call_0057cc10(&record_outshaft_torque_005601a0);

    sym_mul(mb_cell(0x00c08338u), &g_drivetrain_vel_0074e7a0[3], lrwheel + 0x195);
    sym_sub(chassis + 0x3ad, chassis + 0x3ad, mb_cell(0x00c08338u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08338u));
    sym_emit_call_0057cc10(&record_lrwheel_torque_00560160);

    sym_mul(mb_cell(0x00c08338u), &g_drivetrain_vel_0074e7a0[4], rrwheel + 0x195);
    sym_sub(chassis + 0x3ad, chassis + 0x3ad, mb_cell(0x00c08338u));
    sym_push_in_value_0057cba0(mb_cell(0x00c08338u));
    sym_emit_call_0057cc10(&record_rrwheel_torque_00560180);
}

void __cdecl update_drivetrain_coupling_matrix_0055fc50(void* args) {
    const auto* vals = reinterpret_cast<const float*>(args);
    const float clutch_val = vals[0];
    const std::int32_t gear = static_cast<std::int32_t>(vals[1]);

    auto* draw_state = static_cast<std::uint8_t*>(nr2003::graphics::model_draw_state_0051c2d0());
    const float prev_clutch = *reinterpret_cast<const float*>(draw_state + 0x8);
    const std::int32_t prev_gear = *reinterpret_cast<const std::int32_t*>(draw_state + 0xc);

    if (prev_clutch != clutch_val || prev_gear != gear ||
        mb_field<std::uint8_t>(0x00c08704u) != 0u) {
        const float d = setup_field(0x6eu);
        const float d2 = d * d;
        const std::int32_t override_flag =
            mb_field<std::int32_t>(0x00c086e0u + static_cast<std::uint32_t>(gear) * 4u);
        const float g = override_flag ? setup_field(0x67u)
                                      : setup_field(static_cast<std::uint32_t>(gear + 0x66));

        const float ie = *sym_slot_ptr(mb_field<std::uint8_t*>(0x00c08318u) + 0x179);
        const float ic = *sym_slot_ptr(mb_field<std::uint8_t*>(0x00c08500u) + 0x179);
        const float io = *sym_slot_ptr(mb_field<std::uint8_t*>(0x00c08394u) + 0x179);
        const float iw = *sym_slot_ptr(mb_field<std::uint8_t*>(0x00c084b4u) + 0x195);

        auto M = [&](std::int32_t r, std::int32_t c) -> float& {
            return *g_drivetrain_mat_0074e7b8[r * 6 + c];
        };

        if (g == 0.0f) {
            // Neutral (Main 0055FD36..0055FEB1).
            const float inv_ec = (clutch_val < 0.89999998f) ? 0.0f : (1.0f / (ic + ie));
            const float ic_inv = ic * inv_ec;
            const float ie_inv = ie * inv_ec;

            M(0, 0) = -ic_inv;
            M(1, 0) = ie_inv;
            M(2, 0) = 0.0f;
            M(3, 0) = 0.0f;
            M(4, 0) = 0.0f;

            M(0, 1) = ic_inv;
            M(1, 1) = -ie_inv;
            M(2, 1) = 0.0f;
            M(3, 1) = 0.0f;
            M(4, 1) = 0.0f;

            const float inv_ow = 1.0f / (io * d2 + 2.0f * iw);
            const float iw_inv = iw * inv_ow;
            const float io_inv = io * inv_ow;

            M(0, 2) = 0.0f;
            M(1, 2) = 0.0f;
            M(2, 2) = -2.0f * iw_inv;
            M(3, 2) = io_inv * d;
            M(4, 2) = io_inv * d;

            const float m23 = iw_inv * d;
            const float m33 = -0.5f * io_inv * d2;
            M(0, 3) = 0.0f;
            M(1, 3) = 0.0f;
            M(2, 3) = m23;
            M(3, 3) = m33;
            M(4, 3) = m33;

            M(0, 4) = 0.0f;
            M(1, 4) = 0.0f;
            M(2, 4) = m23;
            M(3, 4) = m33;
            M(4, 4) = m33;
        } else {
            // In-gear coupled 5-DOF inertia projection (Main 0055FEB6..005600F8).
            const float g2 = g * g;
            const bool engaged = (clutch_val >= 0.89999998f);
            const float clutch_k = engaged ? 1.0f : 0.0f;
            const float ie_eff = engaged ? ie : 0.0f;

            const float iec_g2 = (ic + ie_eff) * g2;
            const float ieco = iec_g2 + io;
            const float iw2 = 2.0f * iw;
            const float inv_tot = 1.0f / (ieco * d2 + iw2);

            M(0, 0) = -((g2 * ic + io) * d2 + iw2) * clutch_k * inv_tot;
            M(1, 0) = g2 * inv_tot * ie_eff * d2;
            M(2, 0) = inv_tot * ie_eff * g * d2;
            M(3, 0) = inv_tot * ie_eff * g * d;
            M(4, 0) = M(3, 0);

            M(0, 1) = clutch_k * g2 * inv_tot * ic * d2;
            M(1, 1) = -((g2 * ie_eff + io) * d2 + iw2) * inv_tot;
            M(2, 1) = inv_tot * ic * g * d2;
            M(3, 1) = inv_tot * ic * g * d;
            M(4, 1) = M(3, 1);

            M(0, 2) = clutch_k * inv_tot * io * g * d2;
            M(1, 2) = inv_tot * io * g * d2;
            M(2, 2) = -(iec_g2 * d2 + iw2) * inv_tot;
            M(3, 2) = inv_tot * io * d;
            M(4, 2) = M(3, 2);

            const float m03 = clutch_k * inv_tot * iw * g * d;
            const float m13 = inv_tot * iw * g * d;
            const float m23 = inv_tot * iw * d;
            const float m33 = -0.5f * ieco * inv_tot * d2;

            M(0, 3) = m03;
            M(1, 3) = m13;
            M(2, 3) = m23;
            M(3, 3) = m33;
            M(4, 3) = m33;

            M(0, 4) = m03;
            M(1, 4) = m13;
            M(2, 4) = m23;
            M(3, 4) = m33;
            M(4, 4) = m33;
        }
    }

    mb_field<std::uint8_t>(0x00c08704u) = 0u;
    *reinterpret_cast<float*>(draw_state + 0x8) = clutch_val;
    *reinterpret_cast<std::int32_t*>(draw_state + 0xc) = gear;
}

// ---------------------------------------------------------------------------
// Main 005601C0..005602F3: Runtime setup calibration & rear axle refresh
// ---------------------------------------------------------------------------
void __cdecl refresh_rear_axle_setup_005601c0() {
    nr2003::core::finish_session_setup_calibration_00558770(mb_cell(kSetupBaseVa));
    const auto model_idx = nr2003::core::selected_server_model_0055ab00();
    const auto* model = nr2003::core::server_model_interface_00562f70(
        static_cast<std::uint32_t>(model_idx));
    const auto* chassis_spec = *reinterpret_cast<const std::uint8_t* const*>(model + 0x58a);

    const auto* tire_spec2 = body_ptr(tire_bank(2), 0x70);
    const float rear_tire_r = body_f32(const_cast<std::uint8_t*>(tire_spec2), 0x0);
    const float trackbar_avg = (setup_field(0x2eu) + setup_field(0x2du)) * 0.5f;
    const float rear_axle_dz =
        rear_tire_r - trackbar_avg - *reinterpret_cast<const float*>(chassis_spec + 0x6c);

    std::uint8_t* raxle = mb_field<std::uint8_t*>(0x00c08254u);
    std::uint8_t* lrwheel = mb_field<std::uint8_t*>(0x00c084b4u);
    std::uint8_t* rrwheel = mb_field<std::uint8_t*>(0x00c084b8u);

    *sym_slot_ptr(raxle + 0x1bd) =
        (mb_field<float>(0x00c085acu) + body_f32(raxle, 0x4c)) - rear_axle_dz;
    *sym_slot_ptr(lrwheel + 0x1bd) = rear_axle_dz;
    *sym_slot_ptr(rrwheel + 0x1bd) = rear_axle_dz;

    *mb_field<float*>(0x00c08490u) = setup_field(0x9cu);
    *mb_field<float*>(0x00c081f0u) = setup_field(0x9bu);
    *mb_field<float*>(0x00c08534u) = setup_field(0x9du);

    const float f93 = setup_field(0x93u);
    const float f91 = setup_field(0x91u);
    const float f94 = setup_field(0x94u);
    const float f92 = setup_field(0x92u);
    *mb_field<float*>(0x00c08664u) =
        ((f92 + f93) - (f91 + f94)) - mb_field<float>(0x00c083a8u);
}

// ---------------------------------------------------------------------------
// Main 00560300..00560549: Telemetry & live vehicle state export
// ---------------------------------------------------------------------------
void __cdecl export_vehicle_telemetry_00560300(void*) {
    const std::uint32_t toggle = mb_field<std::uint32_t>(0x00c08720u) ^ 1u;
    mb_field<std::uint32_t>(0x00c08720u) = toggle;
    if (toggle == 0u || mb_field<std::uint8_t>(0x00bf63d8u) == 0u) {
        return;
    }

    // Export per-wheel tire pressures, I/M/O temps (Celsius), spin, camber & wear.
    for (std::int32_t w = 0; w < 4; ++w) {
        std::uint8_t* bank_mid = mb_cell(0x00bf3c10u + static_cast<std::uint32_t>(w) * kTireBankStride);
        const std::uint32_t dst_va = 0x00bf6482u + static_cast<std::uint32_t>(w) * 0x10u;

        mb_field<float>(dst_va + 0x0cu) = body_f32(bank_mid, 0xb0) * kPsiToKpa;

        const std::uint32_t temp_locks[3] = {0x00u, 0x2cu, 0x58u};
        const std::uint32_t temp_vals[3] = {0x00u, 0x20u, 0x4cu};
        for (std::uint32_t t = 0; t < 3u; ++t) {
            std::uint8_t* lock_ptr = bank_mid + temp_locks[t];
            std::uint8_t* rec_ptr = (t == 0u) ? (bank_mid - 0x0c) : (bank_mid + temp_vals[t]);
            nr2003::network::lock_protected_005f5890(lock_ptr);
            float temp_k = 0.0f;
            nr2003::network::xor_bytes_00425e80(
                rec_ptr, nullptr, &temp_k,
                *reinterpret_cast<const void* const*>(rec_ptr),
                *reinterpret_cast<const void* const*>(rec_ptr + 8),
                4u);
            nr2003::network::unlock_protected_005f58a0(lock_ptr);
            mb_field<float>(dst_va + t * 4u) = temp_k - kKelvinOffset;
        }

        std::uint8_t* wheel = mb_field<std::uint8_t*>(0x00c084acu + static_cast<std::uint32_t>(w) * 4u);
        mb_field<float>(dst_va - 0x40u) = *sym_slot_ptr(wheel + 0x395);
        mb_field<std::uint32_t>(dst_va - 0x34u) = body_u32(bank_mid, 0xf0);
        const float side_sign = ((w & 1) != 0) ? 1.0f : -1.0f;
        mb_field<float>(dst_va - 0x38u) = side_sign * body_f32(bank_mid, 0xcc);
    }

    // Export 4-corner shock/ride deflections (Main 00560432..005604F1).
    std::uint8_t* lfsusp = mb_field<std::uint8_t*>(0x00c084c0u);
    std::uint8_t* rfsusp = mb_field<std::uint8_t*>(0x00c08310u);
    std::uint8_t* raxle = mb_field<std::uint8_t*>(0x00c08254u);
    std::uint8_t* lrwheel = mb_field<std::uint8_t*>(0x00c084b4u);
    std::uint8_t* rrwheel = mb_field<std::uint8_t*>(0x00c084b8u);

    mb_field<float>(0x00bf6446u) = *sym_slot_ptr(lfsusp + 0x2d5) + setup_field(0xb2u);
    mb_field<float>(0x00bf6456u) = *sym_slot_ptr(rfsusp + 0x2d5) + setup_field(0xb3u);
    mb_field<float>(0x00bf6466u) =
        (*sym_slot_ptr(raxle + 0x35d)) * body_f32(lrwheel, 0x48) +
        (*sym_slot_ptr(raxle + 0x2d5)) + setup_field(0xb4u);
    mb_field<float>(0x00bf6476u) =
        (*sym_slot_ptr(raxle + 0x35d)) * body_f32(rrwheel, 0x48) +
        (*sym_slot_ptr(raxle + 0x2d5)) + setup_field(0xb5u);

    // Export engine RPM, engine net power/temp delta, and engine torque (Main 005604F2..00560546).
    float ch0 = 0.0f;
    float ch1 = 0.0f;
    auto* ctrl = reinterpret_cast<nr2003::core::TrackResetChannels*>(
        nr2003::network::selected_double_controller_0051a000());
    ctrl->read_0051bde0(&ch0, &ch1);

    std::uint8_t* engine = mb_field<std::uint8_t*>(0x00c08318u);
    mb_field<float>(0x00bf64c2u) = (*sym_slot_ptr(engine + 0x391)) * kRadPerSecToRpm;
    mb_field<float>(0x00bf64c6u) = ch0 - ch1;

    auto* draw_state = static_cast<const std::uint8_t*>(nr2003::graphics::model_draw_state_0051c2d0());
    mb_field<float>(0x00bf64cau) =
        *reinterpret_cast<const float*>(draw_state + 0x20) + (*sym_slot_ptr(engine + 0x3a9));
}

} // namespace nr::physics
