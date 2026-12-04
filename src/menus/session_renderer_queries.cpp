#include "session_renderer_queries.h"
#include "core/game_current_view_rate.h"
#if !defined(NR2003_SERVER_FOREGROUND)
#include "bff_input.h"
#include "core/vehicle_state_startup.h"
#endif

#include <cmath>
#include <cstdint>

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

#if defined(NR2003_SERVER_FOREGROUND)
#define SESSION_RENDERER_IMAGE(main, server) server
#else
#define SESSION_RENDERER_IMAGE(main, server) main
#endif

namespace nr2003::SESSION_RENDERER_IMAGE(core, server) {
extern const std::uint32_t SESSION_RENDERER_IMAGE(model_reset_curve_width_coefficient_006f5cd4,
                                                  model_reset_curve_width_coefficient_006f4cd4);
}

namespace nr2003::SESSION_RENDERER_IMAGE(menus, server) {
namespace {
const double SESSION_RENDERER_IMAGE(magnitude_limit_006ed030, magnitude_limit_006ec030) = 20.0;
const float SESSION_RENDERER_IMAGE(render_angle_offset_006f5e74, render_angle_offset_006f4e74) =
    0x1.921fa0p+0f;
#if defined(NR2003_SERVER_FOREGROUND)
const double magnitude_limit_006e9440 = 60.0;
#endif

template <typename T>
T read_field(const void* base, std::uintptr_t offset) {
    return *reinterpret_cast<const T*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}
}

// Main [00565B10, 00565B40) / Server [00565620, 00565650).
std::int32_t __cdecl
SESSION_RENDERER_IMAGE(classify_float_magnitude_00565b10, classify_float_magnitude_00565620)(float value) {
    const double magnitude = std::fabs(static_cast<double>(value));
    if (magnitude < SESSION_RENDERER_IMAGE(magnitude_limit_006ed030, magnitude_limit_006ec030))
        return 0;
    if (magnitude < SESSION_RENDERER_IMAGE(core::vehicle_garage_delay_006ea440, magnitude_limit_006e9440))
        return 1;
    return 2;
}

// Main [00566240, 005662C5) / Server [00565D50, 00565DD5).
std::uint32_t __cdecl
SESSION_RENDERER_IMAGE(dispatch_four_classified_floats_00566240,
                       dispatch_four_classified_floats_00565d50)(const void* target, const void* source) {
    using Callback = std::uint32_t (__thiscall*)(void*, float);
    const std::uintptr_t receiver_offsets[4] = {0x2b8, 0x2bc, 0x2c0, 0x2c4};
    const std::uintptr_t source_offsets[4] = {0x54, 0x58, 0x5c, 0x60};
    std::uint32_t result = 0;
    for (int i = 0; i < 4; ++i) {
        auto* receiver = read_field<void*>(target, receiver_offsets[i]);
        auto* table = *reinterpret_cast<const std::uintptr_t* const*>(receiver);
        const auto classified = SESSION_RENDERER_IMAGE(
            classify_float_magnitude_00565b10, classify_float_magnitude_00565620)(
                read_field<float>(source, source_offsets[i]));
        result = reinterpret_cast<Callback>(table[0])(receiver, static_cast<float>(classified));
    }
    return result;
}

// Main [00566050, 005660E5) / Server [00565B60, 00565BF5).
std::uint32_t __cdecl
SESSION_RENDERER_IMAGE(dispatch_optional_classified_floats_00566050,
                       dispatch_optional_classified_floats_00565b60)(const void* target, const void* source) {
    using Callback = std::uint32_t (__thiscall*)(void*, float);
    const std::uintptr_t receiver_offsets[4] = {0x2f8, 0x2fc, 0x300, 0x304};
    const std::uintptr_t source_offsets[4] = {0x54, 0x58, 0x5c, 0x60};
    std::uint32_t result = 0;
    for (int i = 0; i < 4; ++i) {
        auto* receiver = read_field<void*>(target, receiver_offsets[i]);
        if (!receiver)
            continue;
        auto* table = *reinterpret_cast<const std::uintptr_t* const*>(receiver);
        const auto classified = SESSION_RENDERER_IMAGE(
            classify_float_magnitude_00565b10, classify_float_magnitude_00565620)(
                read_field<float>(source, source_offsets[i]));
        result = reinterpret_cast<Callback>(table[0])(receiver, static_cast<float>(classified));
    }
    return result;
}

// Main [005660F0, 00566232) / Server [00565C00, 00565D42).
std::uint32_t __cdecl
SESSION_RENDERER_IMAGE(render_route_zero_005660f0, render_route_zero_00565c00)(const void* target, const void* owner) {
    using Slot0Call = void (__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t);
    using AngleCall = void (__thiscall*)(void*, float, std::uint32_t, std::uint32_t);
    auto* snapshot_owner = const_cast<SESSION_RENDERER_IMAGE(
        core::CurrentViewSnapshotOwner, CurrentViewSnapshotOwner)*>(
        static_cast<const SESSION_RENDERER_IMAGE(
            core::CurrentViewSnapshotOwner, CurrentViewSnapshotOwner)*>(owner));
    const void* row = snapshot_owner->SESSION_RENDERER_IMAGE(
        presented_row_direct_005ba130, presented_row_direct_005b9c40)();
    const float angle_offset = SESSION_RENDERER_IMAGE(
        render_angle_offset_006f5e74, render_angle_offset_006f4e74);

    auto call_slot0 = [&](std::uintptr_t receiver_offset, std::uintptr_t row_offset,
                          std::uintptr_t second_offset, std::uintptr_t first_offset) {
        auto* receiver = read_field<void*>(target, receiver_offset);
        auto* table = *reinterpret_cast<const std::uintptr_t* const*>(receiver);
        reinterpret_cast<Slot0Call>(table[0])(
            receiver,
            read_field<std::uint32_t>(target, first_offset),
            read_field<std::uint32_t>(target, second_offset),
            read_field<std::uint32_t>(row, row_offset));
    };
    auto call_angle = [&](std::uintptr_t receiver_offset, std::uintptr_t row_offset,
                          const void* angle_base, std::uintptr_t angle_offset_bytes,
                          std::uintptr_t second_offset) {
        auto* receiver = read_field<void*>(target, receiver_offset);
        auto* table = *reinterpret_cast<const std::uintptr_t* const*>(receiver);
        const float angle = read_field<float>(angle_base, angle_offset_bytes) + angle_offset;
        reinterpret_cast<AngleCall>(table[2])(
            receiver, angle,
            read_field<std::uint32_t>(target, second_offset),
            read_field<std::uint32_t>(row, row_offset));
    };

    call_slot0(0xf0, 0xd8, 0x230, 0x22c);
    call_slot0(0xf8, 0xdc, 0x23c, 0x238);
    call_angle(0xf0, 0xe8, row, 0xbc, 0x264);
    call_angle(0xf8, 0xec, row, 0xbc, 0x270);
    call_slot0(0x100, 0xe0, 0x248, 0x244);
    call_slot0(0x108, 0xe4, 0x254, 0x250);
    call_angle(0x100, 0xf0, target, 0x274, 0x27c);
    call_angle(0x108, 0xf4, target, 0x280, 0x288);
    return SESSION_RENDERER_IMAGE(dispatch_four_classified_floats_00566240,
                                  dispatch_four_classified_floats_00565d50)(target, owner);
}

#define GAUGE_ANGLE_CLAMP \
    SESSION_RENDERER_IMAGE(clamp_and_scale_gauge_angle_0056f040, \
                           clamp_and_scale_gauge_angle_0056eb50)

// Main [0056F040, 0056F085) / Server [0056EB50, 0056EB95).
float __cdecl GAUGE_ANGLE_CLAMP(const float* bounds, float value) {
    float clamped = value;
    if (clamped < bounds[0])
        clamped = bounds[0];
    else if (clamped > bounds[1])
        clamped = bounds[1];
    const float scale = *reinterpret_cast<const float*>(
        &SESSION_RENDERER_IMAGE(core::model_reset_curve_width_coefficient_006f5cd4,
                                server::model_reset_curve_width_coefficient_006f4cd4));
    const double normalized =
        (static_cast<double>(clamped) - static_cast<double>(bounds[0])) /
        (static_cast<double>(bounds[1]) - static_cast<double>(bounds[0]));
    const double mapped =
        normalized * (static_cast<double>(bounds[3]) - static_cast<double>(bounds[2])) +
        static_cast<double>(bounds[2]);
    return static_cast<float>(mapped * static_cast<double>(scale));
}

// Main [0056EDD0, 0056F03F) / Server [0056E8E0, 0056EB4F).
std::uint32_t __cdecl
SESSION_RENDERER_IMAGE(dispatch_gauge_angles_0056edd0, dispatch_gauge_angles_0056e8e0)(
    const void* target, const void* bounds_owner,
    float v0, float v1, float v2, float v3, float v4, float v5) {
    using GaugeCall = std::uint32_t (__thiscall*)(void*, std::uint32_t, std::uint32_t, float);
    const float values[6] = {v0, v1, v2, v3, v4, v5};
    const std::uintptr_t bounds_offsets[6] = {0x148, 0x168, 0x178, 0x188, 0x198, 0x1a8};
    const std::uintptr_t primary_receivers[6] = {0x124, 0x130, 0x134, 0x12c, 0x128, 0x138};
    const std::uintptr_t primary_middles[6] = {0x148, 0x16c, 0x178, 0x160, 0x154, 0x184};
    const std::uintptr_t secondary_receivers[6] = {0x74, 0x80, 0x84, 0x7c, 0x78, 0x88};
    std::uint32_t result = 0;

    for (int i = 0; i < 6; ++i) {
        auto* receiver = read_field<void*>(target, primary_receivers[i]);
        if (!receiver)
            continue;
        auto* table = *reinterpret_cast<const std::uintptr_t* const*>(receiver);
        const auto* bounds = reinterpret_cast<const float*>(
            reinterpret_cast<std::uintptr_t>(bounds_owner) + bounds_offsets[i]);
        const float angle = GAUGE_ANGLE_CLAMP(bounds, values[i]);
        result = reinterpret_cast<GaugeCall>(table[2])(
            receiver, 0u, read_field<std::uint32_t>(target, primary_middles[i]), angle);
    }
    if (read_field<void*>(target, 0x68)) {
        for (int i = 0; i < 6; ++i) {
            auto* receiver = read_field<void*>(target, secondary_receivers[i]);
            if (!receiver)
                continue;
            auto* table = *reinterpret_cast<const std::uintptr_t* const*>(receiver);
            const auto* bounds = reinterpret_cast<const float*>(
                reinterpret_cast<std::uintptr_t>(bounds_owner) + bounds_offsets[i]);
            const float angle = GAUGE_ANGLE_CLAMP(bounds, values[i]);
            result = reinterpret_cast<GaugeCall>(table[2])(receiver, 0u, 0u, angle);
        }
    }
    return result;
}
#undef GAUGE_ANGLE_CLAMP
}
#undef SESSION_RENDERER_IMAGE

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern void* renderer_00f5d8e4;

// Server 005D3020..005D302D.
std::int32_t __cdecl query_renderer_c8_005d3020() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xC8 / 4])(receiver);
}

// Server 005D3030..005D303D.
std::int32_t __cdecl query_renderer_cc_005d3030() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xCC / 4])(receiver);
}

// Server 005D3040..005D304D.
std::int32_t __cdecl query_renderer_d0_005d3040() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD0 / 4])(receiver);
}

// Server 005D3050..005D305D.
std::uint8_t __cdecl query_renderer_d4_005d3050() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD4 / 4])(receiver);
}

// Server 005D3060..005D306D.
std::uint8_t __cdecl query_renderer_d8_005d3060() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD8 / 4])(receiver);
}

// Server 005D3070..005D307D.
std::int32_t __cdecl query_renderer_dc_005d3070() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xDC / 4])(receiver);
}

// Server 005D49C0..005D49CD.
std::uint8_t __cdecl query_renderer_188_005d49c0() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0x188 / 4])(receiver);
}

// Server 005D49D0..005D49E3.
std::uint32_t __cdecl forward_renderer_158_005d49d0(std::uint32_t value) {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    const auto argument = static_cast<const std::uint32_t volatile&>(value);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    return reinterpret_cast<Call>(table[0x158 / 4])(receiver, argument);
}

// Server 005D4AB0..005D4ABD.
double __cdecl query_renderer_190_005d4ab0() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5d8e4);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = double (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0x190 / 4])(receiver);
}

}
#else
namespace nr2003::menus {
// Main 005D3510..005D351D.
std::int32_t __cdecl query_renderer_c8_005d3510() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xC8 / 4])(receiver);
}

// Main 005D3520..005D352D.
std::int32_t __cdecl query_renderer_cc_005d3520() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xCC / 4])(receiver);
}

// Main 005D3530..005D353D.
std::int32_t __cdecl query_renderer_d0_005d3530() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD0 / 4])(receiver);
}

// Main 005D3540..005D354D.
std::uint8_t __cdecl query_renderer_d4_005d3540() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD4 / 4])(receiver);
}

// Main 005D3550..005D355D.
std::uint8_t __cdecl query_renderer_d8_005d3550() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xD8 / 4])(receiver);
}

// Main 005D3560..005D356D.
std::int32_t __cdecl query_renderer_dc_005d3560() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::int32_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0xDC / 4])(receiver);
}

// Main 005D4EB0..005D4EBD.
std::uint8_t __cdecl query_renderer_188_005d4eb0() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint8_t (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0x188 / 4])(receiver);
}

// Main 005D4EC0..005D4ED3.
std::uint32_t __cdecl forward_renderer_158_005d4ec0(std::uint32_t value) {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    const auto argument = static_cast<const std::uint32_t volatile&>(value);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    return reinterpret_cast<Call>(table[0x158 / 4])(receiver, argument);
}

// Main 005D4FA0..005D4FAD.
double __cdecl query_renderer_190_005d4fa0() {
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const std::uintptr_t* volatile*>(receiver);
    using Call = double (__thiscall*)(void*);
    return reinterpret_cast<Call>(table[0x190 / 4])(receiver);
}

}
#endif
#pragma optimize("", on)
#pragma runtime_checks("", restore)
