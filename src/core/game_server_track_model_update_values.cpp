#include "game_server_track_model_update.h"
#include "game_server_track_frame.h"
#include "game_server_track_reactions.h"
#include "game_server_track_updates.h"
#include "../physics/track_frame.h"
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
std::uint32_t tc_path_side_00531860(std::uint32_t base, void* model, void* other) {
    const auto max_row = *reinterpret_cast<const std::int32_t*>(track_frame_row_00b8faa0);
    const float inv_step = *reinterpret_cast<const float*>(
        main_zero_state_00761000 + (0x00bdaf68u - 0x00761000u));
    auto rel_lat = [&](void* car) -> float {
        auto* const path = tc_get_path_004c(car);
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
    tc_field<float>(child, 0x51) = 1.0f;
    auto* const path = tc_get_path_004c(model);
    if (path != nullptr) {
        auto* const rows = tc_field<std::uint8_t*>(path, 0x0c);
        const float other_rel = tc_field<float>(other, 0x1886) -
                                tc_field<float>(rows, static_cast<std::uint32_t>(tc_field<std::int32_t>(other, 0x186e) * 28 + 0x14));
        const float self_rel = tc_field<float>(model, 0x1886) -
                               tc_field<float>(rows, static_cast<std::uint32_t>(tc_field<std::int32_t>(model, 0x186e) * 28 + 0x14));
        const float delta = self_rel - other_rel;
        tc_field<float>(child, 0x34) = delta;
        const float slope = delta / dist;
        if (slope > 0.4f) {
            tc_set_state_005316e0(child, 4, 10, other, 0);
            return;
        }
        if (slope < -0.4f) {
            tc_set_state_005316e0(child, 4, 9, other, 0);
            return;
        }
    }
    tc_select_lane_00531720(child, 4, 9, model, 1);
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
