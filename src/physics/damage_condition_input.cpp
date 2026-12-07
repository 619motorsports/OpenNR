#include "../platform/msvc_alias.h"
#include "damage_condition_input.h"
#include "damage_update.h"

#include <cstddef>

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

#if defined(NR2003_BUILD_SERVER_DAMAGE)
namespace nr2003::server {
float tire_damage_condition_0074ac84[4] = {1.0f, 0.95f, 0.87f, 0.7f};
std::uint32_t tire_damage_state_0074ac94[4] = {0, 2, 4, 4};
float suspension_damage_condition_0074aca4[4] = {1.0f, 0.98f, 0.93f, 0.85f};
std::uint32_t suspension_damage_state_0074acb4[4] = {0, 2, 2, 4};
void __thiscall reevaluate_model_damage_0052e9b0(void*);
#else
namespace nr::physics {

float tire_damage_condition_0074bc1c[4] = {1.0f, 0.95f, 0.87f, 0.7f};
std::uint32_t tire_damage_state_0074bc2c[4] = {0, 2, 4, 4};
float suspension_damage_condition_0074bc3c[4] = {1.0f, 0.98f, 0.93f, 0.85f};
std::uint32_t suspension_damage_state_0074bc4c[4] = {0, 2, 2, 4};
#endif

namespace {

template<class T>
struct [[gnu::packed, gnu::may_alias]] DamageField { T value; };

template<class T>
T load(const void* object, unsigned offset) {
    return reinterpret_cast<const volatile DamageField<T>*>(static_cast<const std::byte*>(object) + offset)->value;
}

template<class T>
void store(void* object, unsigned offset, T value) {
    reinterpret_cast<volatile DamageField<T>*>(static_cast<std::byte*>(object) + offset)->value = value;
}

#if defined(NR2003_BUILD_SERVER_DAMAGE)
constexpr auto& tire_states = tire_damage_state_0074ac94;
constexpr auto& tire_conditions = tire_damage_condition_0074ac84;
constexpr auto& suspension_states = suspension_damage_state_0074acb4;
constexpr auto& suspension_conditions = suspension_damage_condition_0074aca4;
constexpr auto recalculate_damage = reevaluate_model_damage_0052e9b0;
#else
constexpr auto& tire_states = tire_damage_state_0074bc2c;
constexpr auto& tire_conditions = tire_damage_condition_0074bc1c;
constexpr auto& suspension_states = suspension_damage_state_0074bc4c;
constexpr auto& suspension_conditions = suspension_damage_condition_0074bc3c;
constexpr auto recalculate_damage = update_damage;
#endif

std::uint32_t copy_damage(void* model, unsigned target, long double value, std::uint32_t low, std::uint32_t high) {
    const bool empty = value == 0.0L;
    store(model, target, static_cast<float>(value));
    return empty ? 0u : value < 0.5L ? low : high;
}

void copy_wheel_damage(void* model, const void* damage, bool suspension) {
    const auto* states = suspension ? suspension_states : tire_states;
    const auto* conditions = suspension ? suspension_conditions : tire_conditions;
    for (unsigned wheel = 0; wheel < 4; ++wheel) {
        const auto bits = load<std::uint16_t>(damage, suspension ? 0 : 2);
        const auto state = (bits >> (wheel * 2 + (suspension ? 6 : 0))) & 3u;
        store(model, (suspension ? 0x1d0a : 0x1cea) + wheel * 4, load<std::uint32_t>(states, state * 4));
        store(model, (suspension ? 0x1d72 : 0x1d62) + wheel * 4, load<std::uint32_t>(conditions, state * 4));
    }
}

} // namespace

// Main 0052E270 and Server 0052DD80 round each brake sum before adding the next wheel.
#if defined(NR2003_BUILD_SERVER_DAMAGE)
void __fastcall apply_damage_conditions_0052dd80(void* model, void*, std::uint32_t, const void* damage) {
#else
void __fastcall apply_damage_conditions_0052e270(void* model, void*, std::uint32_t, const void* damage) {
#endif
    store(model, 0x1d32, copy_damage(model, 0x1d82, load<float>(damage, 0x58), 2, 4));
    copy_wheel_damage(model, damage, false);
    copy_wheel_damage(model, damage, true);

    auto fuel = copy_damage(model, 0x1d86, load<float>(damage, 0x5c), 2, 4);
    store(model, 0x1d2a, fuel);
    fuel |= copy_damage(model, 0x1d8a, load<float>(damage, 0x54), 8, 12);
    store(model, 0x1d2a, fuel);
    const auto disabled = static_cast<std::uint8_t>((load<std::uint32_t>(damage, 0xc) >> 28) & 1);
    store(model, 0x1d9a, disabled);
    if (disabled) store(model, 0x1d2a, fuel | 4u);
    if ((load<std::uint8_t>(damage, 0xf) & 1) && load<float>(damage, 0x54) > 0.0f)
        store(model, 0x1d2a, load<std::uint32_t>(model, 0x1d2a) | 0x10u);
    fuel = load<std::uint32_t>(model, 0x1d2a);
    if (fuel & 4) store(model, 0x1d2a, fuel & ~2u);

    store(model, 0x1d42, copy_damage(model, 0x1d8e, load<float>(damage, 0x4c), 8, 12));
    store(model, 0x1d46, copy_damage(model, 0x1d92, load<float>(damage, 0x50), 8, 12));
    store(model, 0x1d96, 0.0f);
    for (unsigned wheel = 0; wheel < 4; ++wheel) {
        const long double part = load<float>(damage, 0x3c + wheel * 4);
        store(model, 0x1d96, static_cast<float>(part + load<float>(model, 0x1d96)));
    }
    store(model, 0x1d3a, copy_damage(model, 0x1d96,
        static_cast<long double>(load<float>(model, 0x1d96)) * 0.25L, 2, 4));
    recalculate_damage(model);
}

}
