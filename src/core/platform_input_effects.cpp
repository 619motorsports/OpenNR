#include "../platform/msvc_alias.h"
#include "platform_input.h"

#define DIRECTINPUT_VERSION 0x0700
#include <dinput.h>

#if defined(NR2003_SERVER_FOREGROUND)
#define EFFECT_SYMBOL(name, main, server) name##_##server
namespace nr2003::server {

struct PlatformInputContext;
extern PlatformInputContext input_context_00f5c578;
extern volatile std::uint8_t input_direct_mode_00f5d8b4;
extern volatile std::uint8_t platform_active_00f5c560;
extern std::uint8_t server_zero_state_00760000[0x84f000];
#else
#define EFFECT_SYMBOL(name, main, server) name##_##main
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
#endif

namespace {
volatile std::uint32_t& word(std::uintptr_t base, unsigned offset) { return *reinterpret_cast<volatile std::uint32_t*>(base + offset); }

NR_ASSERT_LAYOUT_32((sizeof(DIEFFECT) == 0x38), "");
NR_ASSERT_LAYOUT_32((sizeof(DICONDITION) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(DICONSTANTFORCE) == 4), "");

// Main 006F5214 and Server 006F4214 each hold this scale.
const float effect_scale = 10000.0f;

LONG scale_effect_value(float value) {
    // The native conversion keeps the low word of the truncated 64-bit result.
    const double scaled = static_cast<double>(value) * effect_scale;
    constexpr double limit = 0x1p63;
    if (!(scaled >= -limit && scaled < limit)) return 0;
    return static_cast<LONG>(static_cast<std::uint32_t>(static_cast<std::int64_t>(scaled)));
}

// Main 005D2370 / Server 005D1E80. The axis indexes the concatenated device
// axis counts, not the per-device masked input bit numbers.
std::uintptr_t find_effect_device(std::int32_t& axis) {
    if (!EFFECT_SYMBOL(input_direct_mode, 00f5e844, 00f5d8b4) || axis < 0) return 0;
    const auto context = reinterpret_cast<std::uintptr_t>(&EFFECT_SYMBOL(input_context, 00f5d508, 00f5c578));
    const auto count = static_cast<std::int32_t>(word(context, 0x1314));
    auto device = context + 4;
    std::uint32_t first_axis = 0;
    for (std::int32_t index = 0; index < count; ++index, device += sizeof(core::PlatformInputDevice)) {
        const auto next_axis = first_axis + word(device, 0xae);
        if (axis < static_cast<std::int32_t>(next_axis)) {
            axis = static_cast<std::int32_t>(static_cast<std::uint32_t>(axis) - first_axis);
            return device;
        }
        first_axis = next_axis;
    }
    return 0;
}

IDirectInputEffect* axis_effect(std::uintptr_t device, std::int32_t axis, unsigned bank_offset) {
    return reinterpret_cast<IDirectInputEffect*>(word(device, bank_offset + static_cast<std::uint32_t>(axis) * 4));
}

// Main 005D2FE0 / Server 005D2AF0 accept only these five SetParameters results.
bool condition_update_accepted(HRESULT status) {
    return status == 0 || status == 4 || status == 3 || status == 8 || status == 12;
}
}

// Main 005D2210 -> 005D2EE0 / Server 005D1D20 -> 005D29F0.
void __cdecl EFFECT_SYMBOL(set_direct_input_condition, 005d2210, 005d1d20)(
        std::int32_t axis, float offset, float primary_coefficient, float secondary_coefficient) {
    const auto device = find_effect_device(axis);
    if (!device || axis >= static_cast<std::int32_t>(word(device, 0xae))) return;
    auto* const primary = axis_effect(device, axis, 0x162);
    if (!primary) return;
    auto* const secondary = axis_effect(device, axis, 0x1a2);
    if (!secondary) return;

    DICONDITION condition{};
    DIEFFECT parameters{};
    parameters.dwSize = sizeof(parameters);
    parameters.dwFlags = DIEFF_OBJECTOFFSETS;
    parameters.dwGain = DI_FFNOMINALMAX;
    parameters.cbTypeSpecificParams = sizeof(condition);
    parameters.lpvTypeSpecificParams = &condition;
    condition.lOffset = scale_effect_value(offset);
    condition.lPositiveCoefficient = condition.lNegativeCoefficient = scale_effect_value(primary_coefficient);

    constexpr DWORD update_flags = DIEP_START | DIEP_TYPESPECIFICPARAMS;
    if (condition_update_accepted(primary->SetParameters(&parameters, update_flags | DIEP_GAIN))) {
        condition.lOffset = 0;
        condition.lPositiveCoefficient = condition.lNegativeCoefficient = scale_effect_value(secondary_coefficient);
        secondary->SetParameters(&parameters, update_flags);
    }
}

// Main 005D2260 -> 005D3010 / Server 005D1D70 -> 005D2B20.
void __cdecl EFFECT_SYMBOL(set_direct_input_constant_force, 005d2260, 005d1d70)(std::int32_t axis, float magnitude) {
    const auto device = find_effect_device(axis);
    if (!device || axis >= static_cast<std::int32_t>(word(device, 0xae))) return;
    auto* const effect = axis_effect(device, axis, 0x1e2);
    if (!effect) return;

    DICONSTANTFORCE force{scale_effect_value(magnitude)};
    DIEFFECT parameters{};
    parameters.dwSize = sizeof(parameters);
    parameters.dwFlags = DIEFF_OBJECTOFFSETS;
    parameters.cbTypeSpecificParams = sizeof(force);
    parameters.lpvTypeSpecificParams = &force;
    const HRESULT hr = effect->SetParameters(&parameters, DIEP_START | DIEP_TYPESPECIFICPARAMS);
    if (static_cast<std::uint32_t>(hr) == 0x8007001eu ||
        static_cast<std::uint32_t>(hr) == 0x8007000cu) {
        if (auto* const di_dev = reinterpret_cast<IDirectInputDevice2A*>(word(device, 4))) {
            const HRESULT acq = di_dev->Acquire();
            if (acq == S_OK || acq == S_FALSE) {
                effect->SetParameters(&parameters, DIEP_START | DIEP_TYPESPECIFICPARAMS);
            }
        }
    }
}

namespace {
__forceinline void stop_axis_effect(std::uintptr_t axis_base, unsigned bank_offset) {
    auto* const effect = reinterpret_cast<void*>(word(axis_base, bank_offset));
    if (!effect) return;
    auto* const table = *reinterpret_cast<void** volatile*>(effect);
    using Stop = HRESULT (__stdcall*)(void*);
    reinterpret_cast<Stop>(table[8])(effect);
}

// Main 005D2E10 / Server 005D2920. Snapshot the signed axis count, then reload each effect pointer before its call.
void stop_device_effects(std::uintptr_t base) {
    const auto count = static_cast<std::int32_t>(word(base, 0xae));
    for (std::int32_t index = 0; index < count; ++index) {
        const auto axis_base = base + static_cast<unsigned>(index) * 4;
        stop_axis_effect(axis_base, 0x162);
        stop_axis_effect(axis_base, 0x1a2);
        stop_axis_effect(axis_base, 0x1e2);
        stop_axis_effect(axis_base, 0x222);
    }
}

// Main 005D23F0 / Server 005D1F00. Reload the unsigned count after each device.
void stop_context_effects(std::uintptr_t base) {
    auto device = base + 4;
    for (std::uint32_t index = 0; index < word(base, 0x1314); ++index, device += 0x262)
        stop_device_effects(device);
}

// Main 005D2E70 / Server 005D2980.
void play_device_effects(std::uintptr_t base) {
    const auto count = static_cast<std::int32_t>(word(base, 0xae));
    const unsigned offsets[] = {0x162, 0x1a2, 0x1e2, 0x222};
    for (std::int32_t index = 0; index < count; ++index) {
        for (unsigned offset : offsets) {
            if (auto* const effect = axis_effect(base, index, offset)) effect->Start(1, 0);
        }
    }
}

// Main 005D2420 / Server 005D1F30. Reload the count after each device.
void play_context_effects(std::uintptr_t base) {
    auto device = base + 4;
    for (std::uint32_t index = 0; index < word(base, 0x1314); ++index, device += 0x262)
        play_device_effects(device);
}
} // namespace

#if !defined(NR2003_SERVER_FOREGROUND)

void __thiscall PlatformInputDevice::stop_effects_005d2e10() {
    stop_device_effects(reinterpret_cast<std::uintptr_t>(this));
}

void __thiscall PlatformInputDevice::play_effects_005d2e70() {
    play_device_effects(reinterpret_cast<std::uintptr_t>(this));
}

void __thiscall PlatformInputContext::stop_effects_005d23f0() {
    stop_context_effects(reinterpret_cast<std::uintptr_t>(this));
}

void __thiscall PlatformInputContext::play_effects_005d2420() {
    play_context_effects(reinterpret_cast<std::uintptr_t>(this));
}

// NR2003.exe 005D22E0 and 005D2300, twenty bytes each.
void __cdecl input_stop_effects_005d22e0() { if (input_direct_mode_00f5e844 != 0) input_context_00f5d508.stop_effects_005d23f0(); }
void __cdecl input_play_effects_005d2300() { if (input_direct_mode_00f5e844 != 0) input_context_00f5d508.play_effects_005d2420(); }

// Main 005D08A0..005D08CF: condition effect update guarded by platform_active & effects_active.
void __cdecl set_focused_input_condition_005d08a0(
        std::int32_t axis, float offset, float primary_coefficient, float secondary_coefficient) {
    if (static_cast<const volatile std::uint8_t&>(platform_active_00f5d4f0) &&
        static_cast<const volatile std::uint8_t&>(main_zero_state_00761000[0x00f5d414 - 0x00761000]))
        set_direct_input_condition_005d2210(axis, offset, primary_coefficient, secondary_coefficient);
}

// Main 005D08D0..005D08EF: constant-force update guarded by platform_active & effects_active.
void __cdecl set_focused_input_constant_force_005d08d0(std::int32_t axis, float magnitude) {
    if (static_cast<const volatile std::uint8_t&>(platform_active_00f5d4f0) &&
        static_cast<const volatile std::uint8_t&>(main_zero_state_00761000[0x00f5d414 - 0x00761000]))
        set_direct_input_constant_force_005d2260(axis, magnitude);
}

// Main 005D0910..005D0927, the stop counterpart to 005D0930.
void __cdecl stop_focused_input_effects_005d0910() {
    if (static_cast<const volatile std::uint8_t&>(platform_active_00f5d4f0) &&
        static_cast<const volatile std::uint8_t&>(main_zero_state_00761000[0x00f5d414 - 0x00761000]))
        input_stop_effects_005d22e0();
}
#else

// Server 005D0420 -> 005D1DF0.
void __cdecl stop_focused_input_effects_005d0420() {
    if (platform_active_00f5c560 &&
        static_cast<const volatile std::uint8_t&>(server_zero_state_00760000[0x00f5c484 - 0x00760000]) &&
        input_direct_mode_00f5d8b4)
        stop_context_effects(reinterpret_cast<std::uintptr_t>(&input_context_00f5c578));
}

// Server 005D1E10.
void __cdecl input_play_effects_005d1e10() {
    if (input_direct_mode_00f5d8b4) play_context_effects(reinterpret_cast<std::uintptr_t>(&input_context_00f5c578));
}
#endif

// Main 005D0930 / Server 005D0440.
void __cdecl EFFECT_SYMBOL(play_focused_input_effects, 005d0930, 005d0440)() {
#if defined(NR2003_SERVER_FOREGROUND)
    if (platform_active_00f5c560 && static_cast<const volatile std::uint8_t&>(
            server_zero_state_00760000[0x00f5c484 - 0x00760000]))
        input_play_effects_005d1e10();
#else
    if (static_cast<const volatile std::uint8_t&>(platform_active_00f5d4f0) &&
        static_cast<const volatile std::uint8_t&>(main_zero_state_00761000[0x00f5d414 - 0x00761000]))
        input_play_effects_005d2300();
#endif
}

}

#undef EFFECT_SYMBOL
