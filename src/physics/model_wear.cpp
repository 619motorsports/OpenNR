#include "../platform/msvc_alias.h"
#include "model_wear.h"
#include "coefficient_table.h"
#include "damage_classification.h"
#include "damage_condition_input.h"
#include "model_damage_input.h"
#include "model_damage_totals.h"
#include "damage_update.h"
#include "pit_lane_query.h"
#include "../core/crt_formatted_output.h"
#include "../core/game_server.h"
#include "../core/game_server_track_dependencies.h"
#include "../core/game_server_track_frame.h"
#include "../core/x87_integer.h"
#include "../network/crt_thread.h"

#include <cstddef>

namespace nr::physics {

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

namespace wear_abi {
long double __cdecl model_time() NR_MSVC_ALIAS("?model_time_00509a20@physics@nr@@YAXXZ");
long double __cdecl random_uniform(unsigned) NR_MSVC_ALIAS("?random_uniform_005f56b0@core@nr2003@@YAXI@Z");
long double __thiscall baseline_weight(void*, std::int32_t)
    NR_MSVC_ALIAS("?baseline_004f7690@ModelPreparationWeights@core@nr2003@@QAEMH@Z");
}

struct MechanicalFaultTarget {
    void __thiscall write_fault_0052e990(std::int32_t component, std::int32_t severity,
                                         std::int32_t side, float amount);
};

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

float mechanical_coefficient(unsigned index) {
    return static_cast<const volatile CoefficientRecord&>(coefficient_records_0074aa70[index]).value;
}

float increase_damage(const void* damage, unsigned offset, float amount) {
    const long double total = static_cast<long double>(load<float>(damage, offset)) + amount;
    return total > 1.0L ? 1.0f : static_cast<float>(total);
}

std::uint32_t damage_level(float amount, long double scale) {
    return static_cast<std::uint32_t>(nr2003::core::binding_truncate_integer(amount * scale));
}

template<unsigned BitsOffset, unsigned Shift, unsigned AmountOffset, bool AmountFirst>
void set_fluid_damage(void* damage, float amount) {
    constexpr auto mask = static_cast<std::uint16_t>(3u << Shift);
    std::uint16_t oldBits;
    if constexpr (!AmountFirst) oldBits = load<std::uint16_t>(damage, BitsOffset);
    const auto level = damage_level(amount, 3.0L);
    if constexpr (AmountFirst) {
        oldBits = load<std::uint16_t>(damage, BitsOffset);
        store(damage, AmountOffset, __builtin_bit_cast(std::uint32_t, amount));
    }
    store(damage, BitsOffset, static_cast<std::uint16_t>((oldBits & ~mask) | ((level << Shift) & mask)));
    if constexpr (!AmountFirst) store(damage, AmountOffset, __builtin_bit_cast(std::uint32_t, amount));
}

void set_engine_fault(void* damage, float amount) {
    const auto oldBits = load<std::uint32_t>(damage, 0xc);
    const auto level = damage_level(amount, 63.0L);
    const long double previous = load<float>(damage, 0x58);
    const bool almostFailed = amount > 0.99f;
    store(damage, 0xc, (oldBits & ~0x3fu) | (level & 0x3fu));
    store(damage, 0x58, __builtin_bit_cast(std::uint32_t, amount));
    if (almostFailed && static_cast<long double>(amount) - previous > 0.4f)
        nr2003::core::queue_controller_damage_00549be0(load<std::uint32_t>(damage, 4) & 0x7fu);
}

void set_brake_fault(void* damage, unsigned wheel, float amount) {
    const auto shift = wheel * 2;
    const auto oldBits = load<std::uint32_t>(damage, 4);
    const auto level = damage_level(amount, 3.0L);
    const auto bits = (oldBits & ~(3u << (shift + 7))) | (((level << shift) & 0xffu) << 7);
    store(damage, 4, bits);
    store(damage, 0x3c + wheel * 4, amount);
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

// Main 0052F1B0 applies the live car factors to the baseline weight.
long double __thiscall mechanical_fault_weight_0052f1b0(void* car, std::int32_t kind) {
    const auto row = static_cast<std::uint32_t>(kind) - 40;
    auto* const weights = static_cast<std::byte*>(car) + 0x16be;
    const auto baseline = wear_abi::baseline_weight(weights, static_cast<std::int32_t>(row));
    const volatile float storedBaseline = static_cast<float>(baseline);
    switch (kind) {
    case 40: case 45: case 46: {
        const long double response = load<float>(car, 0x188e);
        volatile float scaled = static_cast<float>(response * load<float>(car, 0x1876) * 2000.0L);
        return (static_cast<long double>(__builtin_fabsf(scaled)) + 1.0L) * storedBaseline;
    }
    case 43: case 48:
        return (static_cast<long double>(load<float>(car, 0x18fe)) + 0.5L) * baseline;
    case 44: case 49:
        if (load<float>(car, 0x1876) > 0.0f) return baseline * 0.05f;
        if (load<float>(car, 0x1972) > 0.0f) {
            const long double response = load<float>(car, 0x1876);
            return (1.0L - response / load<float>(car, 0x1972)) * baseline;
        }
        return baseline * 1.0L;
    default:
        return baseline;
    }
}

// Main 0052E990 changes the snapshot, applies it to the car, then publishes it.
void __thiscall MechanicalFaultTarget::write_fault_0052e990(
    std::int32_t component, std::int32_t severity, std::int32_t side, float amount) {
    using namespace nr2003::core;
    char report[0x50];
    report[0] = '\0';
    const auto index = load<std::int32_t>(this, 0x5b2);
    auto* const damage = snapshot_model_damage_00567630(index);
    const auto setNotice = [this](std::int32_t id) { store(this, 0x1ca6, id); };
    const auto logDamage = [this, &report](const char* format, float level) {
        if (mechanical_coefficient(142) > 0.0f)
            format_006c4f81(report, format, load<std::int32_t>(this, 0x1222), static_cast<double>(level));
    };
    switch (component) {
    case 1: case 2: {
        const auto wheel = static_cast<std::uint32_t>(side);
        const auto shift = (wheel * 2) & 31u;
        const auto packed = load<std::uint16_t>(damage, component == 1 ? 0 : 2);
        const auto old = ((component == 1 ? ((packed >> 6) & 0xffu) : (packed & 0xfffu)) >> shift) & 3u;
        const auto level = binding_truncate_integer((static_cast<long double>(old) * 0.33f + amount) * 3.0L);
        auto state = static_cast<std::int32_t>(level);
        if (state > 3) state = 3;
        if (component == 1) {
            set_damage_suspension_state_0054b9b0(damage, nullptr, wheel, state);
            setNotice(22);
        } else {
            const auto bits = load<std::uint16_t>(damage, 2);
            const auto clear = (3u << shift) & 0xfffu;
            const auto set = (static_cast<std::uint32_t>(state) << shift) & 0xfffu;
            store(damage, 2, static_cast<std::uint16_t>((bits & ~clear) | set));
            setNotice(24);
        }
        if (mechanical_coefficient(142) > 0.0f)
            format_006c4f81(report, component == 1 ? "AIMECHFAIL %d: Suspension, wheel %d, damage %d"
                                                  : "AIMECHFAIL %d: Tire, wheel %d, damage %d",
                            load<std::int32_t>(this, 0x1222), side, state);
        break;
    }
    case 3:
        if (severity == 8) {
            const auto updated = increase_damage(damage, 0x54, amount);
            set_fluid_damage<2, 14, 0x54, true>(damage, updated);
            setNotice(14);
            logDamage("AIMECHFAIL %d: Fuel leak, damage %.3f", updated);
        } else {
            const auto updated = increase_damage(damage, 0x5c, amount);
            const auto oldBits = load<std::uint32_t>(damage, 0xc);
            const auto level = damage_level(updated, 3.0L);
            store(damage, 0xc, (oldBits & ~0xc0u) | ((level << 6) & 0xc0u));
            store(damage, 0x5c, __builtin_bit_cast(std::uint32_t, updated));
            setNotice(15 + crt_random_006c5bf8() % 3);
            logDamage("AIMECHFAIL %d: Fuel system, damage %.3f", updated);
        }
        break;
    case 4: {
        const auto updated = increase_damage(damage, 0x58, amount);
        set_engine_fault(damage, updated);
        setNotice(4 + crt_random_006c5bf8() % 8);
        logDamage("AIMECHFAIL %d: Engine, damage %.3f", updated);
        break;
    }
    case 5:
        for (unsigned wheel = 0; wheel < 4; ++wheel)
            set_brake_fault(damage, wheel, increase_damage(damage, 0x3c + wheel * 4, amount));
        setNotice(1);
        if (mechanical_coefficient(142) > 0.0f)
            format_006c4f81(report, "AIMECHFAIL %d: Brakes", load<std::int32_t>(this, 0x1222));
        break;
    case 6:
        if (severity == 8) {
            const auto updated = increase_damage(damage, 0x50, amount);
            set_fluid_damage<2, 12, 0x50, false>(damage, updated);
            setNotice(2);
            logDamage("AIMECHFAIL %d: Coolant leak, damage %.3f", updated);
        } else {
            check_default_model_00502460();
        }
        break;
    case 7:
        if (severity == 8) {
            const auto updated = increase_damage(damage, 0x4c, amount);
            set_fluid_damage<0, 14, 0x4c, true>(damage, updated);
            setNotice(18);
            logDamage("AIMECHFAIL %d: Oil leak, damage %.3f", updated);
        } else {
            check_default_model_00502460();
        }
        break;
    default:
        check_default_model_00502460();
        break;
    }
    const auto live = reinterpret_cast<std::uintptr_t>(get_model_damage_00567610(index));
    apply_damage_conditions_0052e270(this, nullptr, live, damage);
    restore_model_damage_00567660(index);
    reinterpret_cast<TrackFrameModel*>(this)->activate_bank_0052e0a0(0x42900000u);
    if (mechanical_coefficient(142) > 0.0f && report[0]) write_game_server_report_004fabc0(1, report);
}

// Main 0052E8A0 picks the amount and wheel before it updates the fault state.
void __thiscall apply_mechanical_fault_0052e8a0(
    MechanicalFaultTarget* model, std::int32_t component, std::int32_t severity,
    std::int32_t side, std::uint8_t overrideAmount, float suppliedAmount) {
    volatile float amount = 0.0f;
    if (severity == 2) amount = static_cast<float>(wear_abi::random_uniform(0) * 0.4f + 0.1f);
    if (severity == 4) amount = static_cast<float>((wear_abi::random_uniform(0) + 1.0L) * 0.5L);
    switch (component) {
    case 1: case 2:
        if (side == -1) side = nr2003::core::crt_random_006c5bf8() % 4;
        break;
    case 3: case 6: case 7:
        if (severity == 8) amount = static_cast<float>(wear_abi::random_uniform(0) * 0.4f + 0.1f);
        break;
    case 4: case 5:
        break;
    default:
        check_default_model_00502460();
        break;
    }
    if (overrideAmount) amount = suppliedAmount;
    model->write_fault_0052e990(component, severity, side, amount);
}

}

namespace nr2003::core {

// Main 0052F330 updates the timer even if it does not select a fault.
void __cdecl choose_mechanical_problem_0052f330(void* timer) {
    using namespace nr::physics;
    const auto intervalBits = load<std::uint32_t>(&coefficient_records_0074aa70[38], offsetof(CoefficientRecord, value));
    const auto timerRoll = wear_abi::random_uniform(0);
    const long double interval = __builtin_bit_cast(float, intervalBits);
    store(timer, 0, static_cast<std::uint32_t>(binding_truncate_integer(timerRoll * interval + interval * 0.5L)));
    const auto chanceRoll = wear_abi::random_uniform(0) * 10000.0L;
    const auto frames = load<std::int32_t>(track_frame_count_00bdaa24, 0);
    if (!(chanceRoll <= static_cast<long double>(frames) * mechanical_coefficient(39))) return;

    const volatile float faultRoll = static_cast<float>(wear_abi::random_uniform(0) * 100.0L);
    constexpr struct Fault { std::int32_t component, severity; } faults[]{
        {1, 2}, {2, 2}, {3, 2}, {4, 2}, {5, 2},
        {1, 4}, {2, 4}, {3, 4}, {4, 4}, {5, 4},
        {3, 8}, {6, 8}, {7, 8},
    };
    long double threshold = 0.0L;
    for (unsigned i = 0; i < sizeof(faults) / sizeof(faults[0]); ++i) {
        threshold += mechanical_coefficient(40 + i);
        if (!(faultRoll <= threshold)) continue;
        auto* const car = choose_mechanical_model_0052f770();
        if (!car) return;
        const volatile float modelRoll = static_cast<float>(wear_abi::random_uniform(0));
        if (mechanical_fault_weight_0052f1b0(car, 40 + i) >= modelRoll) {
            const auto fault = faults[i];
            apply_mechanical_fault_0052e8a0(static_cast<MechanicalFaultTarget*>(car),
                                            fault.component, fault.severity, -1, 0, 0.0f);
        }
        return;
    }
}

} // namespace nr2003::core

