#include "model_wear.h"
#include "damage_update.h"

#include <cstddef>

namespace nr::physics {

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

namespace wear_abi {
long double __cdecl model_time() __asm__("?model_time_00509a20@physics@nr@@YAXXZ");
}

namespace {

template<class T>
struct [[gnu::packed, gnu::may_alias]] WearField { T value; };

template<class T>
T load(const void* object, unsigned offset) {
    const auto* address = static_cast<const std::byte*>(object) + offset;
    return reinterpret_cast<const volatile WearField<T>*>(address)->value;
}

template<class T>
void store(void* object, unsigned offset, T value) {
    auto* address = static_cast<std::byte*>(object) + offset;
    reinterpret_cast<volatile WearField<T>*>(address)->value = value;
}

template<class Result, unsigned Offset>
Result call_interface(void* receiver) {
    using Method = Result (__thiscall*)(void*);
    const auto table = *static_cast<void* const* const*>(receiver);
    return reinterpret_cast<Method>(table[Offset / 4])(receiver);
}

float tire_slip(void* car) {
    constexpr float speed_threshold = 0x1.fc3b5p-4f;
    if (!(load<float>(car, 0x1862) > speed_threshold)) return 0.0f;
    const long double speed = load<float>(car, 0x1972);
    if (!(speed > 0.0L)) return 0.0f;
    const long double left = load<float>(car, 0x1992);
    const long double right = load<float>(car, 0x199e);
    return static_cast<float>((right * right + left * left) / (speed * speed));
}

void update_lap_history(void* car) {
    const auto lapSlot = load<std::int32_t>(car, 0x5b2);
    auto* const records = call_interface<ModelLapRecords*, 0x30>(model_interface_00538ab0());
    const auto lap = records->lap_count_005443c0(lapSlot);
    if (lap <= load<std::int32_t>(car, 0x1ce2)) return;
    store(car, 0x1ce2, lap);
    const bool active = call_interface<std::uint32_t, 0x38>(race_interface_00538ae0()) == 0;
    const auto slot = load<std::int32_t>(car, 0x5b2);
    auto* const flags = call_interface<ModelLapFlags*, 0x30>(model_interface_00538ab0());
    const bool valid = static_cast<std::uint8_t>(flags->lap_flag_005438c0(slot, lap)) == 0;
    if (load<float>(car, 0x1cce) > 0.0f && active && valid) {
        const auto count = static_cast<std::int32_t>(load<std::uint32_t>(car, 0x1cde) + 1u);
        store(car, 0x1cde, count);
        if (count > 4) store(car, 0x1cde, std::int32_t{4});
    }

    constexpr long double step = static_cast<long double>(0.2f);
    const long double sampleWeight = 1.0L - load<std::int32_t>(car, 0x1cde) * step;
    const long double historyWeight = 1.0L - sampleWeight;
    for (unsigned offset = 0; offset != 16; offset += 4) {
        if (load<float>(car, 0x1cbe + offset) > 0.0f) {
            const auto previous = load<float>(car, 0x1cbe + offset);
            const auto current = load<float>(car, 0x1cae + offset);
            if (previous < current && active && valid) {
                const long double currentSample = load<float>(car, 0x1cae + offset);
                const long double priorSample = load<float>(car, 0x1cbe + offset);
                const long double sample = (currentSample - priorSample) * sampleWeight;
                const long double history = historyWeight * load<float>(car, 0x1cce + offset);
                store(car, 0x1cce + offset, static_cast<float>(sample + history));
            }
        }
        store(car, 0x1cbe + offset, load<std::uint32_t>(car, 0x1cae + offset));
    }
    const long double sample = load<float>(car, 0x180a) * sampleWeight;
    const long double history = load<float>(car, 0x1ce6) * historyWeight;
    store(car, 0x1ce6, static_cast<float>(sample + history));
}

} // namespace

// 0052F430 keeps the extended arithmetic between the original float stores.
void __cdecl update_model_wear_0052f430() {
    void* cursor = nullptr;
    while (next_enabled_model_004f5f70(&cursor)) {
        auto* const car = cursor;
        if (!load<std::uint8_t>(car, 0x59b)) continue;
        const auto now = wear_abi::model_time();
        volatile float elapsed = static_cast<float>(now - load<float>(car, 0x1caa));
        store(car, 0x1caa, static_cast<float>(now));
        const volatile float slip = tire_slip(car);

        long double rate = track_tire_wear_value_00510080();
        rate *= load<float>(car, 0x1872);
        rate *= base_tire_wear_0074af78;
        rate *= slip;
        rate *= elapsed;
        elapsed = static_cast<float>(rate);
        if (race_mode_005099b0() != 5) {
            const auto setting = load<std::uint32_t>(race_configuration_00544bf0(), 0x50);
            elapsed = static_cast<float>(static_cast<long double>((setting & 3) + 1) * elapsed);
        }

        long double wear = elapsed;
        if (load<std::uint32_t>(race_configuration_00544bf0(), 0x4c) & 0x02000000u) {
            wear = static_cast<long double>(ai_arcade_tire_wear_0074b1d0) * wear;
        }
        const volatile float side[]{static_cast<float>(ai_tire_wear_left_0074b158 * wear),
                                    static_cast<float>(wear * ai_tire_wear_right_0074b170)};
        for (unsigned wheel = 0; wheel != 4; ++wheel) {
            const auto offset = wheel * 4;
            if (load<std::uint32_t>(car, 0x1cea + offset) > 1) continue;
            const auto accumulated = static_cast<long double>(side[wheel & 1]) + load<float>(car, 0x1cae + offset);
            store(car, 0x1cae + offset, static_cast<float>(accumulated));
            if (load<float>(car, 0x1cae + offset) > 1.0f) store(car, 0x1cae + offset, 1.0f);
            store(car, 0x1cea + offset, std::uint32_t{1});
        }
        update_lap_history(car);
        update_damage(car);
    }
}

}

