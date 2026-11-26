#include "platform_input.h"

#define DIRECTINPUT_VERSION 0x0700
#include <dinput.h>

#if defined(NR2003_SERVER_FOREGROUND)
#define EFFECT_SYMBOL(name, main, server) name##_##server
namespace nr2003::server {

struct PlatformInputContext;
extern PlatformInputContext input_context_00f5c578;
extern volatile std::uint8_t input_direct_mode_00f5d8b4;
#else
#define EFFECT_SYMBOL(name, main, server) name##_##main
namespace nr2003::core {
#endif

namespace {
volatile std::uint32_t& word(std::uintptr_t base, unsigned offset) { return *reinterpret_cast<volatile std::uint32_t*>(base + offset); }

static_assert(sizeof(DIEFFECT) == 0x38);
static_assert(sizeof(DICONDITION) == 0x18);
static_assert(sizeof(DICONSTANTFORCE) == 4);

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
    if (!EFFECT_SYMBOL(input_direct_mode, 00f5e844, 00f5d8b4)) return 0;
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
    effect->SetParameters(&parameters, DIEP_START | DIEP_TYPESPECIFICPARAMS);
}

#if !defined(NR2003_SERVER_FOREGROUND)

// NR2003.exe 005D2E10, 83 bytes. Capture the signed axis count, then reload each real effect pointer before its native call.
void __thiscall PlatformInputDevice::stop_effects_005d2e10() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    const auto count = static_cast<std::int32_t>(word(base, 0xae));
    if (count <= 0) return;
    const unsigned offsets[] = {0x162, 0x1a2, 0x1e2, 0x222};
    for (std::int32_t index = 0; index < count; ++index) {
        for (unsigned offset : offsets) {
            auto* const effect = reinterpret_cast<void*>(word(base, offset + static_cast<unsigned>(index) * 4));
            if (effect) {
                auto* const table = *reinterpret_cast<void** volatile*>(effect);
                using Stop = HRESULT (__stdcall*)(void*);
                reinterpret_cast<Stop>(table[8])(effect);
            }
        }
    }
}

// NR2003.exe 005D2E70, 99 bytes. Native start uses one iteration and zero flags, without a substitute effect provider.
void __thiscall PlatformInputDevice::play_effects_005d2e70() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    const auto count = static_cast<std::int32_t>(word(base, 0xae));
    if (count <= 0) return;
    const unsigned offsets[] = {0x162, 0x1a2, 0x1e2, 0x222};
    for (std::int32_t index = 0; index < count; ++index) {
        for (unsigned offset : offsets) {
            auto* const effect = reinterpret_cast<void*>(word(base, offset + static_cast<unsigned>(index) * 4));
            if (effect) {
                auto* const table = *reinterpret_cast<void** volatile*>(effect);
                using Start = HRESULT (__stdcall*)(void*, DWORD, DWORD);
                reinterpret_cast<Start>(table[7])(effect, 1, 0);
            }
        }
    }
}

// NR2003.exe 005D23F0 and 005D2420, 48 bytes each. Native calls can change the unsigned context loop bound.
void __thiscall PlatformInputContext::stop_effects_005d23f0() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto count = word(base, 0x1314);
    std::uint32_t index = 0;
    auto device = base + 4;
    while (index < count) {
        reinterpret_cast<PlatformInputDevice*>(device)->stop_effects_005d2e10();
        count = word(base, 0x1314);
        ++index;
        device += 0x262;
    }
}
void __thiscall PlatformInputContext::play_effects_005d2420() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto count = word(base, 0x1314);
    std::uint32_t index = 0;
    auto device = base + 4;
    while (index < count) {
        reinterpret_cast<PlatformInputDevice*>(device)->play_effects_005d2e70();
        count = word(base, 0x1314);
        ++index;
        device += 0x262;
    }
}

// NR2003.exe 005D22E0 and 005D2300, twenty bytes each.
void __cdecl input_stop_effects_005d22e0() { if (input_direct_mode_00f5e844 != 0) input_context_00f5d508.stop_effects_005d23f0(); }
void __cdecl input_play_effects_005d2300() { if (input_direct_mode_00f5e844 != 0) input_context_00f5d508.play_effects_005d2420(); }
#endif

}

#undef EFFECT_SYMBOL
