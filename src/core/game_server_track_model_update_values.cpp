#include "game_server_track_model_update.h"
#include "game_server_track_frame.h"
#include "game_server_track_notify_gates.h"
#include "game_server_track_reactions.h"
#include "game_server_track_updates.h"
#include "../physics/track_frame.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[];

// NR2003.exe 00533820, 15 bytes.
void __cdecl clear_track_response_00533820(void* model) {
    server_packet_field<std::uint32_t>(static_cast<std::uint8_t*>(model), 0x1B8D) = 0;
}

// NR2003.exe 00534640, 7 bytes. Declared void in header; binary ABI returns float in x87 ST(0).
void __cdecl track_response_limit_00534640() {
    // ABI: callers read the floating-point return value from x87 ST(0).
    __asm fld dword ptr [track_response_limit_00bdaf5c]
}

// NR2003.exe 00534650, 7 bytes. Declared void in header; binary ABI returns float in x87 ST(0).
void __cdecl track_response_value_00534650() {
    // ABI: callers read the floating-point return value from x87 ST(0).
    __asm fld dword ptr [track_response_value_00bdaf58]
}

// NR2003.exe 00534660, 25 bytes.
void __cdecl track_response_pair_00534660(void* first, void* second) {
    *static_cast<float*>(first) = *reinterpret_cast<const float*>(track_response_first_00bdaa4c);
    *static_cast<float*>(second) = *reinterpret_cast<const float*>(track_response_second_00bdaa40);
}

namespace {
template <class T>
volatile T& tc_field(void* base, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(base) + offset);
}

float tc_pair_wrap(float a, float b) {
    if (!std::isfinite(a) || !std::isfinite(b))
        return 0.0f;
    using PairWrapFn = double (__cdecl*)(float, float);
    return static_cast<float>(reinterpret_cast<PairWrapFn>(&track_pair_wrap_00516d3a)(a, b));
}

// Main 0052A650: checks if longitudinal distance (or *override_dist) > 6.0f.
bool tc_dist_gt_six_0052a650(void* a, void* b, const float* override_dist) {
    const float d = override_dist != nullptr
        ? *override_dist
        : tc_pair_wrap(tc_field<float>(b, 0x186a), tc_field<float>(a, 0x186a));
    return d > 6.0f;
}

// Main 0052A6A0: checks if longitudinal wrap delta (b -> a) > 0.0f.
bool tc_ahead_0052a6a0(void* a, void* b) {
    return tc_pair_wrap(tc_field<float>(b, 0x186a), tc_field<float>(a, 0x186a)) > 0.0f;
}

// Main 005316E0: transitions SessionTrackFinishChild state/substate/neighbor.
void tc_set_state_005316e0(void* child, std::uint32_t state, std::uint32_t substate,
                           void* neighbor, std::uint32_t mode) {
    if (state == 6 &&
        (tc_field<std::uint32_t>(child, 0x10) != 6 || tc_field<void*>(child, 0x1c) != neighbor)) {
        tc_field<std::uint32_t>(child, 0x18) = 0;
    }
    tc_field<std::uint32_t>(child, 0x10) = state;
    tc_field<std::uint32_t>(child, 0x0c) = mode;
    tc_field<std::uint32_t>(child, 0x14) = substate;
    tc_field<std::uint8_t>(child, 0x48) &= 0xefu;
    tc_field<void*>(child, 0x1c) = neighbor;
}

// Main 00531820: returns base + (model.lat > other.lat ? 1 : 0).
std::uint32_t tc_side_offset_00531820(std::uint32_t base, void* model, void* other) {
    return base + (tc_field<float>(model, 0x1886) > tc_field<float>(other, 0x1886) ? 1u : 0u);
}

void* tc_get_path_004c(void* model) {
    auto* const path_obj = tc_field<void*>(model, 0x13b3);
    if (path_obj == nullptr)
        return nullptr;
    using PathFn = void*(__thiscall*)(void*, void*);
    auto* const vt = *reinterpret_cast<void** const*>(path_obj);
    return reinterpret_cast<PathFn>(vt[0x4c / 4])(path_obj, model);
}

bool tc_call_check_0038(void* model, void* other, void* child, std::uint8_t* flag) {
    auto* const ai = tc_field<void*>(model, 0x13a7);
    if (ai == nullptr)
        return false;
    using CheckFn = std::uint8_t(__thiscall*)(void*, void*, void*, void*, std::uint8_t*);
    auto* const vt = *reinterpret_cast<void** const*>(ai);
    return reinterpret_cast<CheckFn>(vt[0x38 / 4])(ai, model, other, child, flag) != 0;
}

bool tc_call_check_003c(void* model, void* other, void* child) {
    auto* const ai = tc_field<void*>(model, 0x13a7);
    if (ai == nullptr)
        return false;
    using CheckFn = std::uint8_t(__thiscall*)(void*, void*, void*, void*);
    auto* const vt = *reinterpret_cast<void** const*>(ai);
    return reinterpret_cast<CheckFn>(vt[0x3c / 4])(ai, model, other, child) != 0;
}

// Main 00531860: computes interpolated path-relative lateral delta; returns 0 if
// within 1.33245m, else base + (delta > 0 ? 1 : 0).
// Stock 00531860 queries model's path (vtable+0x4c on model->0x13b3) for BOTH model and other.
std::uint32_t tc_path_side_00531860(std::uint32_t base, void* model, void* other) {
    const auto max_row = *reinterpret_cast<const std::int32_t*>(track_frame_row_00b8faa0);
    const float inv_step = *reinterpret_cast<const float*>(
        main_zero_state_00761000 + (0x00bdaf68u - 0x00761000u));
    auto rel_lat = [&](void* car) -> float {
        auto* const path = tc_get_path_004c(model);
        if (path == nullptr)
            return tc_field<float>(car, 0x1886);
        auto* const rows = tc_field<std::uint8_t*>(path, 0x0c);
        const std::int32_t idx0 = tc_field<std::int32_t>(car, 0x186e);
        const std::int32_t idx1 = (idx0 + 1 <= max_row) ? (idx0 + 1) : 0;
        const float y0 = tc_field<float>(rows, static_cast<std::uint32_t>(idx0 * 28 + 0x14));
        const float y1 = tc_field<float>(rows, static_cast<std::uint32_t>(idx1 * 28 + 0x14));
        const float frac = (tc_field<float>(car, 0x186a) - static_cast<float>(idx0) * 3.0f) * inv_step;
        return tc_field<float>(car, 0x1886) - (y0 + (y1 - y0) * frac);
    };
    const float diff = rel_lat(model) - rel_lat(other);
    if (std::fabs(static_cast<double>(diff)) < 1.3324499773085117)
        return 0;
    return base + (diff > 0.0f ? 1u : 0u);
}

// Main 005319C0: compares path-frame lateral clearances of model vs other.
std::uint32_t tc_bounds_side_005319c0(std::uint32_t base, void* model, void* other) {
    auto refresh = [&](void* target) {
        auto* const path = tc_get_path_004c(model);
        if (path != tc_field<void*>(target, 0x1bce))
            reinterpret_cast<SessionTrackModel*>(target)->refresh_primary_0052bf80(model);
    };
    refresh(other);
    const float other_span = tc_field<float>(other, 0x1bd6) - tc_field<float>(other, 0x1bd2);
    refresh(model);
    const float model_span = tc_field<float>(model, 0x1bd6) - tc_field<float>(model, 0x1bd2);
    return base + (model_span > other_span ? 1u : 0u);
}

// Main 00531720: chooses lane substate based on path-relative lateral position vs child bounds.
void tc_select_lane_00531720(void* child, std::uint32_t state, std::uint32_t substate,
                             void* model, std::uint8_t allow_fallback) {
    auto* const path = tc_get_path_004c(model);
    if (path != nullptr) {
        auto* const rows = tc_field<std::uint8_t*>(path, 0x0c);
        const std::int32_t idx = tc_field<std::int32_t>(model, 0x186e);
        const float rel = tc_field<float>(model, 0x1886) -
                          tc_field<float>(rows, static_cast<std::uint32_t>(idx * 28 + 0x14));
        const float val = *reinterpret_cast<const float*>(track_response_value_00bdaf58);
        const float lo = tc_field<float>(child, 0);
        const float hi = tc_field<float>(child, 4);
        if (val > hi && rel >= lo) {
            tc_set_state_005316e0(child, state, substate + 1u, tc_field<void*>(child, 0x1c), 0);
            return;
        }
        if (val < lo && rel <= hi) {
            tc_set_state_005316e0(child, state, substate, tc_field<void*>(child, 0x1c), 0);
            return;
        }
        if (allow_fallback != 0) {
            tc_set_state_005316e0(child, state, 1u, tc_field<void*>(child, 0x1c), 0);
            tc_field<std::uint32_t>(child, 0x51) = 0;
            return;
        }
    }
    tc_set_state_005316e0(child, state, 0u, tc_field<void*>(child, 0x1c), 0);
}

// Main 00531AA0: clears all 10 state dwords (0x00..0x24) and clears bit 4 of flags (+0x48).
void __fastcall tc_clear_00531aa0(void* child, void*, void*) {
    for (std::uint32_t off = 0; off <= 0x24u; off += 4u)
        tc_field<std::uint32_t>(child, off) = 0;
    tc_field<std::uint8_t>(child, 0x48) &= 0xefu;
}

// Main 00531AD0: row 1 col 0.
void __fastcall tc_r1c0_00531ad0(void* child, void*, void* model) {
    const float neg_dist = -tc_field<float>(child, 0x30);
    void* const other = tc_field<void*>(child, 0x1c);
    if ((track_pair_speed_far_0052a3a0(model, other) & 0xffu) != 0) {
        tc_clear_00531aa0(child, nullptr, model);
        return;
    }
    if (!tc_dist_gt_six_0052a650(model, other, &neg_dist)) {
        tc_set_state_005316e0(child, 1, tc_path_side_00531860(5, model, other), other, 0);
    }
}

// Main 00531B60: row 1 cols 5, 6.
void __fastcall tc_r1c5_00531b60(void* child, void*, void* model) {
    const float neg_dist = -tc_field<float>(child, 0x30);
    void* const other = tc_field<void*>(child, 0x1c);
    if (tc_dist_gt_six_0052a650(model, other, &neg_dist)) {
        tc_set_state_005316e0(child, 1, 0, other, 0);
        return;
    }
    if (tc_ahead_0052a6a0(other, model)) {
        tc_set_state_005316e0(child, 4, tc_side_offset_00531820(7, model, other), other, 0);
        return;
    }
    tc_set_state_005316e0(child, 1, tc_path_side_00531860(5, model, other), other, 0);
    std::uint8_t blocked = 0;
    if (!tc_call_check_0038(model, tc_field<void*>(child, 0x1c), child, &blocked) && blocked != 0)
        tc_field<std::uint8_t>(child, 0x48) |= 0x10u;
}

// Main 00531C20: row 2 col 0.
void __fastcall tc_r2c0_00531c20(void* child, void*, void* model) {
    const float neg_dist = -tc_field<float>(child, 0x30);
    void* const other = tc_field<void*>(child, 0x1c);
    if (!tc_dist_gt_six_0052a650(model, other, &neg_dist)) {
        tc_set_state_005316e0(child, 2, tc_side_offset_00531820(5, model, other), other, 0);
        return;
    }
    if (track_pair_notify_gate_0052a860(other, model) == 0) {
        tc_set_state_005316e0(child, 1, 0, other, 0);
        return;
    }
    if (tc_field<float>(child, 0x20) <= 126.0f) {
        tc_set_state_005316e0(child, 2, tc_bounds_side_005319c0(3, model, other), other, 0);
    }
}

// Main 00531CD0: row 2 cols 3, 4.
void __fastcall tc_r2c3_00531cd0(void* child, void*, void* model) {
    const float neg_dist = -tc_field<float>(child, 0x30);
    void* const other = tc_field<void*>(child, 0x1c);
    if (!tc_dist_gt_six_0052a650(model, other, &neg_dist)) {
        tc_set_state_005316e0(child, 2, tc_side_offset_00531820(5, model, other), other, 0);
        return;
    }
    if (track_pair_notify_gate_0052a860(other, model) == 0) {
        tc_set_state_005316e0(child, 1, 0, other, 0);
        return;
    }
    if (tc_field<float>(child, 0x20) > 135.0f) {
        tc_set_state_005316e0(child, 2, 0, other, 0);
        return;
    }
    tc_set_state_005316e0(child, 2, tc_bounds_side_005319c0(3, model, other), other, 0);
}

// Main 00531D90: row 2 cols 5, 6.
void __fastcall tc_r2c5_00531d90(void* child, void*, void* model) {
    void* const other = tc_field<void*>(child, 0x1c);
    if (tc_ahead_0052a6a0(other, model)) {
        tc_set_state_005316e0(child, 2, tc_side_offset_00531820(7, model, other), other, 0);
        return;
    }
    if (track_pair_notify_gate_0052a860(other, model) != 0) {
        tc_set_state_005316e0(child, 2, tc_side_offset_00531820(5, model, other), other, 0);
        return;
    }
    tc_set_state_005316e0(child, 1, tc_path_side_00531860(5, model, other), other, 0);
}

// Main 00531E00: row 2 cols 7, 8.
void __fastcall tc_r2c7_00531e00(void* child, void*, void* model) {
    void* const other = tc_field<void*>(child, 0x1c);
    const float dist = tc_field<float>(child, 0x30);
    if (tc_dist_gt_six_0052a650(other, model, &dist)) {
        tc_set_state_005316e0(child, 3, 0, other, 0);
        return;
    }
    if (track_pair_notify_gate_0052a860(other, model) == 0) {
        tc_set_state_005316e0(child, 3, tc_side_offset_00531820(7, model, other), other, 0);
    }
}

// Main 00531E80: row 6 cols 7, 8.
void __fastcall tc_r6c7_00531e80(void* child, void*, void* model) {
    void* const other = tc_field<void*>(child, 0x1c);
    if (tc_ahead_0052a6a0(model, other)) {
        tc_set_state_005316e0(child, 1, tc_side_offset_00531820(5, model, other), other, 0);
        return;
    }
    if (tc_call_check_003c(model, other, child)) {
        tc_set_state_005316e0(child, 3, tc_side_offset_00531820(7, model, other), other, 0);
        return;
    }
    const float dist = tc_field<float>(child, 0x30);
    if (tc_dist_gt_six_0052a650(other, model, &dist)) {
        tc_set_state_005316e0(child, 6, tc_side_offset_00531820(9, model, other), other, 0);
        return;
    }
    if (track_pair_notify_gate_0052a860(model, other) == 0) {
        tc_set_state_005316e0(child, 4, tc_side_offset_00531820(7, model, other), other, 0);
        return;
    }
    tc_set_state_005316e0(child, 6, tc_side_offset_00531820(7, model, other), other, 0);
    tc_field<std::uint32_t>(child, 0x18) = tc_field<std::uint32_t>(child, 0x14);
}

// Main 00531F70 (and 00531E70 tail-jump): row 6 cols 0, 9, 10.
void __fastcall tc_r6c9_00531f70(void* child, void*, void* model) {
    void* const other = tc_field<void*>(child, 0x1c);
    const float dist = tc_field<float>(child, 0x30);
    if (!tc_dist_gt_six_0052a650(other, model, &dist)) {
        tc_set_state_005316e0(child, 6, tc_path_side_00531860(7, model, other), other, 0);
        tc_field<std::uint32_t>(child, 0x18) = tc_field<std::uint32_t>(child, 0x14);
        return;
    }
    if (tc_call_check_003c(model, other, child)) {
        tc_set_state_005316e0(child, 3, 0, other, 0);
        return;
    }
    if (!tc_call_check_0038(model, other, child, nullptr)) {
        tc_set_state_005316e0(child, 5, 0, other, 0);
        return;
    }
    if (track_pair_notify_gate_0052a860(model, other) == 0) {
        tc_select_lane_00531720(child, 4, 9, model, 0);
        return;
    }
    tc_select_lane_00531720(child, 6, 9, model, 0);
    const auto sub = tc_field<std::uint32_t>(child, 0x14);
    if (sub != 0)
        tc_field<std::uint32_t>(child, 0x18) = sub;
}

// Main 00532050 (and 00532100 tail-jump): row 3 cols 0, 2.
void __fastcall tc_r3c0_00532050(void* child, void*, void* model) {
    void* const other = tc_field<void*>(child, 0x1c);
    if ((track_pair_speed_far_0052a3a0(other, model) & 0xffu) != 0) {
        tc_clear_00531aa0(child, nullptr, model);
        return;
    }
    const float dist = tc_field<float>(child, 0x30);
    if (!tc_dist_gt_six_0052a650(other, model, &dist)) {
        tc_set_state_005316e0(child, 3, tc_side_offset_00531820(7, model, other), other, 0);
        return;
    }
    if (tc_call_check_0038(model, other, child, nullptr)) {
        tc_select_lane_00531720(child, 4, 9, other, 0);
    }
}

// Main 00532110: row 3 cols 7, 8.
void __fastcall tc_r3c7_00532110(void* child, void*, void* model) {
    void* const other = tc_field<void*>(child, 0x1c);
    if (tc_ahead_0052a6a0(model, other)) {
        tc_set_state_005316e0(child, 1, tc_side_offset_00531820(5, model, other), other, 0);
        return;
    }
    const float dist = tc_field<float>(child, 0x30);
    if (tc_dist_gt_six_0052a650(other, model, &dist)) {
        tc_set_state_005316e0(child, 3, 0, other, 0);
        return;
    }
    if (tc_call_check_0038(model, other, child, nullptr)) {
        tc_set_state_005316e0(child, 4, tc_side_offset_00531820(7, model, other), other, 0);
        return;
    }
    tc_set_state_005316e0(child, 3, tc_side_offset_00531820(7, model, other), other, 0);
}

// Main 005321E0: row 4 cols 7, 8.
void __fastcall tc_r4c7_005321e0(void* child, void*, void* model) {
    void* const other = tc_field<void*>(child, 0x1c);
    const float dist = tc_field<float>(child, 0x30);
    if (tc_dist_gt_six_0052a650(other, model, &dist)) {
        tc_set_state_005316e0(child, 4, tc_side_offset_00531820(9, model, other), other, 0);
        return;
    }
    if (tc_ahead_0052a6a0(model, other)) {
        tc_set_state_005316e0(child, 1, tc_side_offset_00531820(5, model, other), other, 0);
        return;
    }
    if (tc_call_check_0038(model, other, child, nullptr)) {
        tc_set_state_005316e0(child, 4, tc_side_offset_00531820(7, model, other), other, 0);
        return;
    }
    tc_set_state_005316e0(child, 5, tc_side_offset_00531820(7, model, other), other, 0);
}

// Main 0052A450: neighbor closing/curvature distance gate with optional gap-ratio output.
bool tc_dist_gate_0052a450(void* neighbor, void* car, const float* dist_override, float* out_value) {
    const float gap = dist_override != nullptr
        ? *dist_override
        : tc_pair_wrap(tc_field<float>(car, 0x186a), tc_field<float>(neighbor, 0x186a));
    const float adjusted = gap - 5.276501655578613f;
    const std::uint32_t neighbor_seg = tc_field<std::uint32_t>(neighbor, 0x186e);
    const std::uint32_t car_seg = tc_field<std::uint32_t>(car, 0x186e);
    void* path = nullptr;
    float reference = 0.0f;
    if (tc_field<std::uint8_t>(car, 0x59b) != 0) {
        auto* const ctrl = tc_field<void*>(car, 0x13b3);
        auto* const vt = *reinterpret_cast<void** const*>(ctrl);
        using LimitFn = double (__thiscall*)(void*, void*, std::uint32_t);
        using RatioFn = double (__thiscall*)(void*, void*);
        using PathFn = void* (__thiscall*)(void*, void*);
        const float limit = static_cast<float>(reinterpret_cast<LimitFn>(vt[0x20 / 4])(ctrl, car, neighbor_seg));
        reference = static_cast<float>(reinterpret_cast<RatioFn>(vt[0x34 / 4])(ctrl, car) * static_cast<double>(limit));
        path = reinterpret_cast<PathFn>(vt[0x4c / 4])(ctrl, car);
    } else {
        path = main_zero_state_00761000 + (0x00bd7954u - 0x00761000u);
        auto* const rows = tc_field<std::uint8_t*>(path, 0x0c);
        const float limit = tc_field<float>(rows, neighbor_seg * 28u + 0x18u);
        const double scale = static_cast<double>(tc_field<float>(car, 0x1872)) /
                             static_cast<double>(tc_field<float>(rows, car_seg * 28u + 0x18u));
        reference = static_cast<float>(scale * static_cast<double>(limit));
    }
    const float car_speed = tc_field<float>(car, 0x1872);
    auto* const rows = tc_field<std::uint8_t*>(path, 0x0c);
    const float curvature = tc_field<float>(rows, car_seg * 28u + 0x10u);
    const float curved_speed_sq = curvature * car_speed * car_speed;
    double weight = 0.0;
    if (adjusted >= 5.025239944458008f) {
        const double beyond = static_cast<double>(adjusted) - 5.025239944458008;
        if (car_speed < 0.9305999875068665f) {
            weight = beyond * 0.4298302233219147;
        } else {
            weight = (0.4000000059604645 / static_cast<double>(car_speed)) * beyond;
        }
        if (weight > 1.0)
            weight = 1.0;
    }
    const double target = (1.0 - weight) * static_cast<double>(car_speed) +
                          weight * static_cast<double>(reference);
    const float delta = static_cast<float>(target - static_cast<double>(tc_field<float>(neighbor, 0x1872)));
    const float abs_curved = std::fabs(curved_speed_sq);
    const double first_power = std::pow(2.0, static_cast<double>(delta) * -2.4177949709864603);
    const double second_power = std::pow(4.0, static_cast<double>(delta) * 80.5931625366211);
    const double curv_weight = static_cast<double>(abs_curved) * 26.448030471801758 + 1.0;
    const double denom = (first_power * second_power) * curv_weight * 0.25;
    const double result = (static_cast<double>(adjusted) / denom) * 0.5969864130020142;
    if (out_value != nullptr)
        *out_value = static_cast<float>(result);
    return delta < 0.0f || result > 1.0;
}

float tc_forward_wrap(float a, float b) {
    if (!std::isfinite(a) || !std::isfinite(b) || !(nr::physics::track_length_00516e1a() > 0.0f))
        return 0.0f;
    using WrapFn = double (__cdecl*)(std::uint32_t, std::uint32_t);
    std::uint32_t abits = 0, bbits = 0;
    std::memcpy(&abits, &a, sizeof(abits));
    std::memcpy(&bbits, &b, sizeof(bbits));
    return static_cast<float>(reinterpret_cast<WrapFn>(&track_pair_forward_wrap_00516daa)(abits, bbits));
}

float tc_position_wrap(float pos) {
    if (!std::isfinite(pos) || !(nr::physics::track_length_00516e1a() > 0.0f))
        return 0.0f;
    using WrapFn = double (__cdecl*)(std::uint32_t);
    std::uint32_t bits = 0;
    std::memcpy(&bits, &pos, sizeof(bits));
    return static_cast<float>(reinterpret_cast<WrapFn>(&track_position_wrap_0051700a)(bits));
}

// Main 00532290 (and 005321C0 / 005321D0 tail-jumps): row 4 cols 0, 1, 2, 9, 10.
void __fastcall tc_r4c9_00532290(void* child, void*, void* model) {
    tc_field<std::uint8_t>(child, 0x48) &= 0xf3u;
    tc_field<std::uint32_t>(child, 0x3c) = 0xffffffffu;
    tc_field<std::uint32_t>(child, 0x40) = 0;
    tc_field<std::uint32_t>(child, 0x44) = 0;
    void* const other = tc_field<void*>(child, 0x1c);
    if ((track_pair_speed_far_0052a3a0(other, model) & 0xffu) != 0) {
        tc_clear_00531aa0(child, nullptr, model);
        return;
    }
    const float dist = tc_field<float>(child, 0x30);
    if (dist < 5.025239944458008f) {
        tc_set_state_005316e0(child, 4, tc_path_side_00531860(7, model, other), other, 0);
        return;
    }
    if (!tc_call_check_0038(model, other, child, nullptr)) {
        tc_set_state_005316e0(child, 5, 0, other, 0);
        return;
    }
    if (track_pair_notify_gate_0052a860(model, other) != 0) {
        tc_select_lane_00531720(child, 6, 9, model, 0);
        tc_field<std::uint32_t>(child, 0x18) = tc_field<std::uint32_t>(child, 0x14);
        return;
    }

    const std::uint32_t prev_substate = tc_field<std::uint32_t>(child, 0x14);
    tc_field<float>(child, 0x51) = 1.0f;
    std::uint8_t flag_bit4 = 0;
    float prev_side = -1.0f;
    if (prev_substate == 9)
        prev_side = 0.0f;
    else if (prev_substate == 10)
        prev_side = 1.0f;

    auto* const path_obj = tc_field<void*>(model, 0x13b3);
    auto* const path_vt = *reinterpret_cast<void** const*>(path_obj);
    using PathFn = void* (__thiscall*)(void*, void*);
    auto* const path_other = reinterpret_cast<PathFn>(path_vt[0x4c / 4])(path_obj, model);
    auto* const rows_other = tc_field<std::uint8_t*>(path_other, 0x0c);
    const float other_rel =
        tc_field<float>(other, 0x1886) -
        tc_field<float>(rows_other, static_cast<std::uint32_t>(tc_field<std::int32_t>(other, 0x186e) * 28 + 0x14));
    auto* const path_self = reinterpret_cast<PathFn>(path_vt[0x4c / 4])(path_obj, model);
    auto* const rows_self = tc_field<std::uint8_t*>(path_self, 0x0c);
    const float self_rel =
        tc_field<float>(model, 0x1886) -
        tc_field<float>(rows_self, static_cast<std::uint32_t>(tc_field<std::int32_t>(model, 0x186e) * 28 + 0x14));
    const float delta = self_rel - other_rel;
    tc_field<float>(child, 0x34) = delta;
    const float slope = delta / dist;
    if (slope > 0.4000000059604645f) {
        tc_set_state_005316e0(child, 4, 10, other, 0);
        return;
    }
    if (slope < -0.4000000059604645f) {
        tc_set_state_005316e0(child, 4, 9, other, 0);
        return;
    }

    float margin = tc_field<float>(model, 0x16f6) * 0.5f;
    std::uint8_t allow_fallback = 1;
    auto* const ai = tc_field<void*>(model, 0x13a7);
    auto* const ai_vt = *reinterpret_cast<void** const*>(ai);
    using AiBoolFn = std::uint8_t (__thiscall*)(void*);
    if (reinterpret_cast<AiBoolFn>(ai_vt[0x40 / 4])(ai) != 0) {
        margin = margin * 0.75f - 0.25f;
        allow_fallback = 0;
    }
    tc_field<std::uint8_t>(child, 0x48) &= 0xfcu;

    const std::uint32_t other_seg = tc_field<std::uint32_t>(other, 0x186e);
    using WidthScaleFn = double (__thiscall*)(void*, void*, std::uint32_t);
    using WallBoundsFn = void (__thiscall*)(void*, void*, std::uint32_t, float*, float*);
    const float width_scale =
        static_cast<float>(reinterpret_cast<WidthScaleFn>(path_vt[0x40 / 4])(path_obj, model, other_seg));
    float wall_hi = 0.0f;
    float wall_lo = 0.0f;
    reinterpret_cast<WallBoundsFn>(path_vt[0x48 / 4])(path_obj, model, other_seg, &wall_hi, &wall_lo);
    wall_hi *= width_scale;
    wall_lo *= width_scale;

    std::int32_t self_pit_side = -1;
    if ((tc_field<std::uint32_t>(model, 0x139f) & 0x200u) != 0) {
        self_pit_side =
            reinterpret_cast<TrackPitSelection*>(tc_field<void*>(model, 0x21e8))->flag_004fffa0() != 0 ? 1 : 0;
    }
    std::int32_t other_pit_side = -1;
    if ((tc_field<std::uint32_t>(other, 0x139f) & 0x200u) != 0) {
        other_pit_side =
            reinterpret_cast<TrackPitSelection*>(tc_field<void*>(other, 0x21e8))->flag_004fffa0() != 0 ? 1 : 0;
    }

    const float clear_thresh = (prev_side >= 0.0f)
        ? (3.4035000801086426f - margin * 1.25f)
        : (3.9035000801086426f - margin * 1.5f);
    const float clear_thresh_wide = 5.403500080108643f - margin * 2.25f;

    // Evaluate HIGH/OUTSIDE passing clearance (child->0x40, bit 0 of child->0x48).
    const bool hi_pit_ok = (self_pit_side == other_pit_side) ||
                           (self_pit_side == 0 && other_pit_side == -1) ||
                           (self_pit_side == -1 && other_pit_side == 1);
    if (!hi_pit_ok || !(other_rel + clear_thresh < wall_hi)) {
        tc_field<std::uint32_t>(child, 0x40) = 1;
    } else if ((tc_field<std::uint8_t>(model, 0x1bcd) & 2u) != 0 &&
               other_rel + clear_thresh_wide >= tc_field<float>(model, 0x1bc1)) {
        tc_field<std::uint32_t>(child, 0x40) = 2;
    } else {
        tc_field<std::uint8_t>(child, 0x48) |= 1u;
        tc_field<std::uint32_t>(child, 0x40) = 0;
        for (int i = 0; i < 8; ++i) {
            auto* const slot = static_cast<std::uint8_t*>(model) + 0x13c3 + i * 0x5d;
            if (slot == child || tc_field<std::uint32_t>(slot, 0x10) == 0)
                continue;
            void* const slot_other = tc_field<void*>(slot, 0x1c);
            const float fwd = tc_forward_wrap(tc_field<float>(model, 0x186a), tc_field<float>(slot_other, 0x186a));
            if (!(nr::physics::track_length_00516e1a() * 0.5f > fwd))
                continue;
            if (!(tc_field<float>(child, 0x20) < 126.0f))
                continue;
            if (!(tc_field<float>(slot, 0x20) < 126.0f))
                continue;
            if (!(tc_field<float>(child, 0x20) + 18.0f > tc_field<float>(slot, 0x20)))
                continue;
            if (!(clear_thresh_wide + tc_field<float>(child, 0x04) - 1.903499960899353f > tc_field<float>(slot, 0x00)))
                continue;
            if (tc_field<float>(slot, 0x04) > tc_field<float>(child, 0x00)) {
                tc_field<std::uint32_t>(child, 0x40) = 2;
                tc_field<std::uint8_t>(child, 0x48) &= 0xfeu;
                break;
            }
        }
    }

    // Evaluate LOW/INSIDE passing clearance (child->0x44, bit 1 of child->0x48).
    const bool lo_pit_ok = (self_pit_side == other_pit_side) ||
                           (self_pit_side == 1 && other_pit_side == -1) ||
                           (self_pit_side == -1 && other_pit_side == 0);
    if (!lo_pit_ok || !(other_rel - clear_thresh > wall_lo)) {
        tc_field<std::uint32_t>(child, 0x44) = 1;
    } else if ((tc_field<std::uint8_t>(model, 0x1bcd) & 1u) != 0 &&
               !(other_rel - clear_thresh_wide > tc_field<float>(model, 0x1bb5))) {
        tc_field<std::uint32_t>(child, 0x44) = 2;
    } else {
        tc_field<std::uint8_t>(child, 0x48) |= 2u;
        tc_field<std::uint32_t>(child, 0x44) = 0;
        for (int i = 0; i < 8; ++i) {
            auto* const slot = static_cast<std::uint8_t*>(model) + 0x13c3 + i * 0x5d;
            if (slot == child || tc_field<std::uint32_t>(slot, 0x10) == 0)
                continue;
            void* const slot_other = tc_field<void*>(slot, 0x1c);
            const float fwd = tc_forward_wrap(tc_field<float>(model, 0x186a), tc_field<float>(slot_other, 0x186a));
            if (!(nr::physics::track_length_00516e1a() * 0.5f > fwd))
                continue;
            if (!(tc_field<float>(child, 0x20) < 126.0f))
                continue;
            if (!(tc_field<float>(slot, 0x20) < 126.0f))
                continue;
            if (!(static_cast<double>(tc_field<float>(child, 0x20)) + 18.0 >
                  static_cast<double>(tc_field<float>(slot, 0x20))))
                continue;
            if (!(tc_field<float>(child, 0x00) - clear_thresh_wide + 1.903499960899353f < tc_field<float>(slot, 0x04)))
                continue;
            if (tc_field<float>(slot, 0x00) < tc_field<float>(child, 0x04)) {
                tc_field<std::uint32_t>(child, 0x44) = 2;
                tc_field<std::uint8_t>(child, 0x48) &= 0xfdu;
                break;
            }
        }
    }

    // Distance to upcoming corner/lane-change zones and closing speed / TTC.
    using SegQueryFn = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    const std::uint32_t self_seg = tc_field<std::uint32_t>(model, 0x186e);
    const std::uint32_t seg_hi = reinterpret_cast<SegQueryFn>(path_vt[0x5c / 4])(path_obj, self_seg);
    const std::uint32_t seg_lo = reinterpret_cast<SegQueryFn>(path_vt[0x60 / 4])(path_obj, self_seg);
    auto* const notify_holder = *reinterpret_cast<std::uint8_t* const*>(track_notify_rows_00749378);
    auto* const notify_rows = *reinterpret_cast<std::uint8_t* const*>(notify_holder);
    const std::int32_t max_row = *reinterpret_cast<const std::int32_t*>(track_frame_row_00b8faa0);
    const float s_cur = tc_field<float>(notify_rows, (self_seg + 1u) * 28u);
    const float track_end = tc_field<float>(notify_rows, static_cast<std::uint32_t>(max_row) * 28u);
    float dist_hi = tc_field<float>(notify_rows, (seg_hi + 1u) * 28u) - s_cur;
    float dist_lo = tc_field<float>(notify_rows, (seg_lo + 1u) * 28u) - s_cur;
    if (dist_hi < 0.0f) dist_hi += track_end;
    if (dist_lo < 0.0f) dist_lo += track_end;

    using RatioFn = double (__thiscall*)(void*, void*);
    using LimitFn = double (__thiscall*)(void*, void*, std::uint32_t);
    const float ratio = static_cast<float>(reinterpret_cast<RatioFn>(path_vt[0x34 / 4])(path_obj, model));
    const float inv_ratio = 1.0f / ratio;
    dist_hi *= inv_ratio;
    dist_lo *= inv_ratio;
    const double ref_speed =
        reinterpret_cast<LimitFn>(path_vt[0x20 / 4])(path_obj, model, other_seg) * static_cast<double>(ratio);

    const float self_speed = tc_field<float>(model, 0x1872);
    double weight = 0.0;
    if (dist > 5.025239944458008f) {
        const double beyond = static_cast<double>(dist) - 5.025239944458008;
        if (self_speed < 0.9305999875068665f)
            weight = beyond * 0.4298302233219147;
        else
            weight = (0.4000000059604645 / static_cast<double>(self_speed)) * beyond;
        if (weight > 1.0)
            weight = 1.0;
    }
    float rel_speed = static_cast<float>(
        (1.0 - weight) * static_cast<double>(self_speed) +
        weight * ref_speed -
        static_cast<double>(tc_field<float>(other, 0x1872)));

    float speed_thresh =
        (1.0f - (36.0f / tc_field<float>(model, 0x185e)) * tc_field<float>(model, 0x1862)) * 0.3102000057697296f +
        0.06204000115394592f;
    if (speed_thresh > 0.2481600046157837f)
        speed_thresh = 0.2481600046157837f;
    else if (speed_thresh < 0.0496320016682148f)
        speed_thresh = 0.0496320016682148f;

    const bool fast_closing =
        (rel_speed > speed_thresh) || (self_pit_side == -1 && other_pit_side != -1);

    float ttc_margin = 0.0f;
    if (rel_speed < -0.013648800551891327f)
        ttc_margin = 720.0f;
    else if (rel_speed < -0.011167199350893497f)
        ttc_margin = (dist - 5.025239944458008f) * 805.931640625f;
    else
        ttc_margin = (dist - 5.025239944458008f) / (rel_speed + 0.0124080004170537f);

    double ttc_full = 720.0;
    if (!(rel_speed < -0.0012408000184223056f)) {
        if (rel_speed < 0.0012408000184223056f)
            rel_speed = 0.0012408000184223056f;
        ttc_full = static_cast<double>(dist) / static_cast<double>(rel_speed);
    }

    const float time_win_base = 1.5f - margin * 0.75f;
    const float time_win_hi = (prev_side == 1.0f) ? (time_win_base - 0.5f) : time_win_base;
    const float ttc_thresh = time_win_base * 36.0f;
    const bool hi_corner_blocked =
        (ttc_margin < ttc_thresh) && (dist_hi < time_win_hi * 36.0f) && (ttc_full >= static_cast<double>(dist_hi));
    if (hi_corner_blocked)
        tc_field<std::uint8_t>(child, 0x48) |= 0x04u;
    else
        tc_field<std::uint8_t>(child, 0x48) &= 0xfbu;

    const float time_win_lo = (prev_side == 0.0f) ? (time_win_base - 0.5f) : time_win_base;
    const bool lo_corner_blocked =
        (ttc_margin < ttc_thresh) && (dist_lo < time_win_lo * 36.0f) && (ttc_full >= static_cast<double>(dist_lo));
    if (lo_corner_blocked)
        tc_field<std::uint8_t>(child, 0x48) |= 0x08u;
    else
        tc_field<std::uint8_t>(child, 0x48) &= 0xf7u;

    if (-clear_thresh < other_rel && (tc_field<std::uint8_t>(child, 0x48) & 0x04u) != 0) {
        tc_field<std::uint8_t>(child, 0x48) &= 0xfeu;
        tc_field<std::uint32_t>(child, 0x40) = 1;
    }
    if (other_rel < clear_thresh && (tc_field<std::uint8_t>(child, 0x48) & 0x08u) != 0) {
        tc_field<std::uint8_t>(child, 0x48) &= 0xfdu;
        tc_field<std::uint32_t>(child, 0x44) = 1;
    }

    // AI passing-side preference callback (vtable+0x34).
    std::uint8_t pref_hi = 1;
    std::uint8_t pref_lo = 1;
    using PrefFn = void (__thiscall*)(void*, void*, void*, std::uint8_t*, std::uint8_t*);
    reinterpret_cast<PrefFn>(ai_vt[0x34 / 4])(ai, model, other, &pref_hi, &pref_lo);
    std::uint32_t pref_mask = 0;
    if (pref_hi == 0) {
        if ((tc_field<std::uint8_t>(child, 0x48) & 1u) != 0) {
            tc_field<std::uint8_t>(child, 0x48) &= 0xfeu;
            tc_field<std::uint32_t>(child, 0x40) = 2;
        }
        if (pref_lo != 0)
            pref_mask = 2;
    }
    if (pref_lo == 0) {
        if ((tc_field<std::uint8_t>(child, 0x48) & 2u) != 0) {
            tc_field<std::uint8_t>(child, 0x48) &= 0xfdu;
            tc_field<std::uint32_t>(child, 0x44) = 2;
        }
        if (pref_hi != 0)
            pref_mask |= 1u;
    }

    using NoPassFn = std::uint8_t (__thiscall*)(void*, std::uint32_t);
    if (reinterpret_cast<NoPassFn>(path_vt[0x58 / 4])(path_obj, self_seg) != 0) {
        if (prev_side != 1.0f) {
            tc_field<std::uint32_t>(child, 0x40) = 3;
            tc_field<std::uint8_t>(child, 0x48) &= 0xfeu;
        }
        if (prev_side != 0.0f) {
            tc_field<std::uint32_t>(child, 0x44) = 3;
            tc_field<std::uint8_t>(child, 0x48) &= 0xfdu;
        }
        allow_fallback = 0;
    }

    const std::uint32_t pass_mask = reinterpret_cast<SegQueryFn>(path_vt[0x54 / 4])(path_obj, self_seg) | pref_mask;
    float time_scale = ttc_margin * 0.02777777798473835f;
    if (time_scale < 0.009999999776482582f)
        time_scale = 0.009999999776482582f;
    const float score_base = margin * 2.5f + 0.5f;
    float score_hi = score_base - (1.903499960899353f - delta) / time_scale;
    float score_lo = score_base - (delta + 1.903499960899353f) / time_scale;
    if (prev_side == 1.0f)
        score_hi += 0.5f;
    else if (prev_side == 0.0f)
        score_lo += 0.5f;

    const std::uint8_t flags = tc_field<std::uint8_t>(child, 0x48);
    if ((flags & 1u) != 0 && (flags & 2u) != 0) {
        if ((pass_mask & 3u) == 3u) {
            tc_field<std::int32_t>(child, 0x3c) = (delta > 0.0f) ? 1 : 0;
        } else if ((pass_mask & 1u) != 0) {
            const float mult = fast_closing ? 1.75f : 3.0f;
            tc_field<std::int32_t>(child, 0x3c) = (score_hi * mult > score_lo) ? 1 : 0;
        } else if ((pass_mask & 2u) != 0) {
            const float mult = fast_closing ? 1.75f : 3.0f;
            tc_field<std::int32_t>(child, 0x3c) = (score_lo * mult > score_hi) ? 0 : 1;
        }
    } else if ((flags & 1u) != 0) {
        if (score_hi > 0.0f && ((pass_mask & 1u) != 0 || fast_closing))
            tc_field<std::int32_t>(child, 0x3c) = 1;
    } else if ((flags & 2u) != 0) {
        if (score_lo > 0.0f && ((pass_mask & 2u) != 0 || fast_closing))
            tc_field<std::int32_t>(child, 0x3c) = 0;
    }

    // Distance gate 0052A450, passing score (0x59), and throttle factor (0x51).
    float gap_ratio = 0.0f;
    tc_field<float>(child, 0x55) = 0.0f;
    const bool gate_blocked = !tc_dist_gate_0052a450(other, model, &dist, &gap_ratio);
    tc_field<float>(child, 0x55) = gap_ratio;

    std::uint32_t next_substate = 0;
    const std::int32_t chosen_side = tc_field<std::int32_t>(child, 0x3c);
    if (chosen_side >= 0) {
        auto* const curv_path = reinterpret_cast<PathFn>(path_vt[0x4c / 4])(path_obj, model);
        auto* const curv_rows = tc_field<std::uint8_t*>(curv_path, 0x0c);
        const float curv = tc_field<float>(curv_rows, self_seg * 28u + 0x10u);
        const float abs_lat_accel = std::fabs(curv * self_speed * self_speed);
        const float base_59 = (margin * 2.0f + 0.5f) - abs_lat_accel * 26.448030471801758f;
        double gate_thresh = 0.5;
        if (chosen_side == 1) {
            tc_field<float>(child, 0x59) = base_59 - (1.903499960899353f - delta) / (time_scale + 0.5f);
            if (delta > 0.0f)
                gate_thresh = 0.5 - static_cast<double>(delta) * 0.5253480672836304;
        } else {
            tc_field<float>(child, 0x59) = base_59 - (delta + 1.903499960899353f) / (time_scale + 0.5f);
            if (delta < 0.0f)
                gate_thresh = static_cast<double>(delta) * 0.5253480672836304 + 0.5;
        }
        const float score_59 = tc_field<float>(child, 0x59);
        if (!gate_blocked && score_59 >= 0.0f) {
            if (allow_fallback != 0) {
                next_substate = 1;
                tc_field<float>(child, 0x51) = 0.0f;
            }
        } else {
            next_substate = static_cast<std::uint32_t>(chosen_side + 9);
            if (!(gate_thresh < static_cast<double>(gap_ratio) && score_59 > -1.5f)) {
                const float a = 0.5f - (score_59 + 1.5f);
                const float b = 1.5f - gap_ratio * 4.0f;
                const float t = (b > a) ? b : a;
                tc_field<float>(child, 0x51) = std::clamp(t, 0.0f, 1.0f);
                flag_bit4 = 1;
            }
        }
    } else {
        tc_field<float>(child, 0x59) = 0.0f;
        const std::int32_t blk_hi = tc_field<std::int32_t>(child, 0x40);
        const std::int32_t blk_lo = tc_field<std::int32_t>(child, 0x44);
        if (allow_fallback != 0 && (blk_hi <= 1 || blk_lo <= 1) && gap_ratio > 0.0f) {
            const float t_clamped = (ttc_margin < 108.0f) ? ttc_margin : 108.0f;
            const float future_s = tc_position_wrap(t_clamped * self_speed + tc_field<float>(model, 0x186a));
            const float inv_step = *reinterpret_cast<const float*>(
                main_zero_state_00761000 + (0x00bdaf68u - 0x00761000u));
            const std::uint32_t future_seg = static_cast<std::uint32_t>(std::lrint(future_s * inv_step));
            const std::uint32_t future_mask =
                reinterpret_cast<SegQueryFn>(path_vt[0x54 / 4])(path_obj, future_seg);
            const std::uint32_t seg_clear_hi =
                reinterpret_cast<SegQueryFn>(path_vt[0x64 / 4])(path_obj, self_seg);
            const std::uint32_t seg_clear_lo =
                reinterpret_cast<SegQueryFn>(path_vt[0x68 / 4])(path_obj, self_seg);
            float d_clear_hi = tc_field<float>(notify_rows, (seg_clear_hi + 1u) * 28u) - s_cur;
            float d_clear_lo = tc_field<float>(notify_rows, (seg_clear_lo + 1u) * 28u) - s_cur;
            if (d_clear_hi < 0.0f) d_clear_hi += track_end;
            if (d_clear_lo < 0.0f) d_clear_lo += track_end;
            float t_clear_hi = d_clear_hi * inv_ratio;
            float t_clear_lo = d_clear_lo * inv_ratio;
            if (t_clear_hi < 0.009999999776482582f && dist_hi > 0.009999999776482582f &&
                (tc_field<std::uint8_t>(child, 0x48) & 0x04u) != 0) {
                t_clear_hi = 1800.0f;
            }
            if (t_clear_lo < 0.009999999776482582f && dist_lo > 0.009999999776482582f &&
                (tc_field<std::uint8_t>(child, 0x48) & 0x08u) != 0) {
                t_clear_lo = 1800.0f;
            }
            const float accel =
                (tc_field<float>(model, 0x1862) / tc_field<float>(model, 0x185e)) * 36.0f * 0.025484198704361916f;
            float ttc_accel = ttc_margin;
            if (accel > 0.009999999776482582f) {
                const double v = (static_cast<double>(rel_speed) + 0.0124080004170537) * 36.0;
                const double disc =
                    v * v + 2.0 * static_cast<double>(accel) * (static_cast<double>(dist) - 5.025239944458008);
                ttc_accel = static_cast<float>(((v - std::sqrt(disc)) * 36.0) / (-static_cast<double>(accel)));
            }
            const bool can_wait_hi =
                (blk_hi <= 1 || (blk_hi == 2 && tc_field<float>(child, 0x20) > 126.0f)) &&
                (future_mask & 1u) != 0 &&
                (ttc_accel > t_clear_hi);
            const bool can_wait_lo =
                (blk_lo <= 1 || (blk_lo == 2 && tc_field<float>(child, 0x20) > 126.0f)) &&
                (future_mask & 2u) != 0 &&
                (ttc_accel > t_clear_lo);
            if (can_wait_hi || can_wait_lo) {
                next_substate = 1;
                tc_field<float>(child, 0x51) = std::clamp(2.0f - gap_ratio * 2.0f, 0.0f, 1.0f);
            }
        }
    }

    tc_set_state_005316e0(child, 4, next_substate, other, 0);
    if (flag_bit4 != 0)
        tc_field<std::uint8_t>(child, 0x48) |= 0x10u;
}

// Main 005333C0: row 5 col 0.
void __fastcall tc_r5c0_005333c0(void* child, void*, void* model) {
    void* const other = tc_field<void*>(child, 0x1c);
    if ((track_pair_speed_far_0052a3a0(other, model) & 0xffu) != 0) {
        tc_clear_00531aa0(child, nullptr, model);
        return;
    }
    const float dist = tc_field<float>(child, 0x30);
    if (!tc_dist_gt_six_0052a650(other, model, &dist)) {
        tc_set_state_005316e0(child, 5, tc_path_side_00531860(7, model, other), other, 0);
        return;
    }
    if (tc_call_check_0038(model, other, child, nullptr)) {
        tc_select_lane_00531720(child, 4, 9, other, 0);
    }
}

// Main 00533470: row 5 cols 7, 8.
void __fastcall tc_r5c7_00533470(void* child, void*, void* model) {
    void* const other = tc_field<void*>(child, 0x1c);
    if (tc_ahead_0052a6a0(model, other)) {
        tc_set_state_005316e0(child, 1, tc_side_offset_00531820(5, model, other), other, 0);
        return;
    }
    const float dist = tc_field<float>(child, 0x30);
    if (tc_dist_gt_six_0052a650(other, model, &dist)) {
        tc_set_state_005316e0(child, 5, 0, other, 0);
        return;
    }
    std::uint8_t blocked = 0;
    if (tc_call_check_0038(model, other, child, &blocked)) {
        tc_set_state_005316e0(child, 4, tc_side_offset_00531820(7, model, other), other, 0);
        return;
    }
    tc_set_state_005316e0(child, 5, tc_side_offset_00531820(7, model, other), other, 0);
    if (blocked != 0)
        tc_field<std::uint8_t>(child, 0x48) |= 0x10u;
}
} // namespace

// NR2003.exe 0074BDEC..0074BF1F: exact 7x11 SessionTrackFinishChild dispatch
// table (row 0 unused since eax==0 exits early; rows 1..6 match 0074BE18..0074BF1C).
extern "C" void* const main_track_child_dispatch_table_0074bdec[77] = {
    // Row 0 (unused)
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    // Row 1 (0074BE18): 00531AD0, 00531AA0x4, 00531B60x2, 00531AA0x4
    reinterpret_cast<void*>(&tc_r1c0_00531ad0), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_r1c5_00531b60),
    reinterpret_cast<void*>(&tc_r1c5_00531b60), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0),
    // Row 2 (0074BE44): 00531C20, 00531AA0x2, 00531CD0x2, 00531D90x2, 00531E00x2, 00531AA0x2
    reinterpret_cast<void*>(&tc_r2c0_00531c20), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_r2c3_00531cd0),
    reinterpret_cast<void*>(&tc_r2c3_00531cd0), reinterpret_cast<void*>(&tc_r2c5_00531d90),
    reinterpret_cast<void*>(&tc_r2c5_00531d90), reinterpret_cast<void*>(&tc_r2c7_00531e00),
    reinterpret_cast<void*>(&tc_r2c7_00531e00), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0),
    // Row 3 (0074BE70): 00532050, 00531AA0, 00532100(->2050), 00531AA0x4, 00532110x2, 00531AA0x2
    reinterpret_cast<void*>(&tc_r3c0_00532050), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_r3c0_00532050), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_r3c7_00532110),
    reinterpret_cast<void*>(&tc_r3c7_00532110), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0),
    // Row 4 (0074BE9C): 005321C0(->2290)x2, 005321D0(->2290), 00531AA0x4, 005321E0x2, 00532290x2
    reinterpret_cast<void*>(&tc_r4c9_00532290), reinterpret_cast<void*>(&tc_r4c9_00532290),
    reinterpret_cast<void*>(&tc_r4c9_00532290), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_r4c7_005321e0),
    reinterpret_cast<void*>(&tc_r4c7_005321e0), reinterpret_cast<void*>(&tc_r4c9_00532290),
    reinterpret_cast<void*>(&tc_r4c9_00532290),
    // Row 5 (0074BEC8): 005333C0, 00531AA0x6, 00533470x2, 00531AA0x2
    reinterpret_cast<void*>(&tc_r5c0_005333c0), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_r5c7_00533470),
    reinterpret_cast<void*>(&tc_r5c7_00533470), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0),
    // Row 6 (0074BEF4): 00531E70(->1F70), 00531AA0x6, 00531E80x2, 00531F70x2
    reinterpret_cast<void*>(&tc_r6c9_00531f70), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_clear_00531aa0),
    reinterpret_cast<void*>(&tc_clear_00531aa0), reinterpret_cast<void*>(&tc_r6c7_00531e80),
    reinterpret_cast<void*>(&tc_r6c7_00531e80), reinterpret_cast<void*>(&tc_r6c9_00531f70),
    reinterpret_cast<void*>(&tc_r6c9_00531f70),
};
#pragma comment(linker, "/alternatename:?track_child_dispatch_0074bdec@core@nr2003@@3PAEA=_main_track_child_dispatch_table_0074bdec")

// NR2003.exe 00533540, 28 bytes.
void __thiscall SessionTrackFinishChild::dispatch_00533540(void* model) {
    auto* self = reinterpret_cast<std::uint8_t*>(this);
    const auto state = server_packet_field<std::uint32_t>(self, 0x10);
    if (state == 0) return;
    const auto substate = server_packet_field<std::uint32_t>(self, 0x14);
    const auto index = state * 11u + substate;
    using DispatchFn = void (__thiscall*)(void*, void*);
    auto* const table = reinterpret_cast<void* const*>(track_child_dispatch_0074bdec);
    reinterpret_cast<DispatchFn>(table[index])(this, model);
}
}
