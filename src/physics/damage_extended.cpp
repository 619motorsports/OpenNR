#if !defined(NR2003_EXTENDED_X87)
#error This damage provider requires the extended x87 compiler rule.
#endif
#include "damage_classification.h"
#include "damage_update.h"
#include "mechanical_drag.h"
#include "model_damage_totals.h"
#include "coefficient_table.h"
#include "suspension_condition.h"
#include "tire_condition.h"
#include "core/server_material_state.h"
#include <intrin.h>
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384, "x87 extended format required");

#if defined(NR2003_BUILD_SERVER_DAMAGE)
namespace nr2003::server {
static void compute_mechanical_drag(void* car);
#else
namespace nr::physics {
#endif

namespace {
__forceinline bool above(float value, float threshold) {
    unsigned short status;
    __asm__ volatile("flds %1; fcomps %2; fnstsw %0" : "=a"(status) : "m"(value), "m"(threshold) : "st");
    return (status & 0x4100u) == 0;
}

__forceinline bool below(float value, float threshold) {
    unsigned short status;
    __asm__ volatile("flds %1; fcomps %2; fnstsw %0" : "=a"(status) : "m"(value), "m"(threshold) : "st");
    return (status & 0x0500u) == 0x0100u;
}
}


// Main 0052FAD0 / Server 0052F5E0. Narrow only at the three aggregate stores.
#if defined(NR2003_BUILD_SERVER_DAMAGE)
__declspec(noinline) void __fastcall classify_damage_0052f5e0(void* car) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(car);
    const auto* row = get_model_damage_00567120(*reinterpret_cast<const volatile int*>(self + 0x5b2u));
    const Word damage = reinterpret_cast<Word>(row);
#else
__declspec(noinline) void __fastcall classify_damage_0052fad0(void* car) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(car);
    const Word damage = reinterpret_cast<Word>(get_model_damage_00567610(
        *reinterpret_cast<const volatile int*>(self + 0x5b2u)));
#endif
    *reinterpret_cast<volatile Word*>(self + 0x1b33u) = 0;
    const Word field58 = *reinterpret_cast<const volatile Word*>(damage + 0x58u);
    const Word field60 = *reinterpret_cast<const volatile Word*>(damage + 0x60u);
    const Word field5c = *reinterpret_cast<const volatile Word*>(damage + 0x5cu);
    const Word field54 = *reinterpret_cast<const volatile Word*>(damage + 0x54u);
    const Word field4c = *reinterpret_cast<const volatile Word*>(damage + 0x4cu);
    const Word flags = *reinterpret_cast<const volatile Word*>(damage + 0x0cu);
    const Word field50 = *reinterpret_cast<const volatile Word*>(damage + 0x50u);
    const bool marked = (flags & 0x60000000u) != 0;

    volatile long double first = 1.0L - *reinterpret_cast<const volatile float*>(damage + 0x48u);
    volatile long double second = 1.0L - *reinterpret_cast<const volatile float*>(damage + 0x44u);
    const Word suspension = *reinterpret_cast<const volatile std::uint16_t*>(damage);
    volatile long double combined = first * second;
    volatile long double third = 1.0L - *reinterpret_cast<const volatile float*>(damage + 0x40u);
    combined = combined * third;
    volatile long double fourth = 1.0L - *reinterpret_cast<const volatile float*>(damage + 0x3cu);
    combined = combined * fourth;
    volatile float body = static_cast<float>(1.0L - combined);

    volatile long double state3 = static_cast<long double>((suspension >> 12u) & 3u) * 0.33f;
    state3 = 1.0L - state3;
    volatile long double state2 = static_cast<long double>((suspension >> 10u) & 3u) * 0.33f;
    state2 = 1.0L - state2;
    volatile long double state_product = state3 * state2;
    volatile long double state1 = static_cast<long double>((suspension >> 8u) & 3u) * 0.33f;
    state1 = 1.0L - state1;
    state_product = state_product * state1;
    volatile long double state0 = static_cast<long double>((suspension >> 6u) & 3u);
    const Word tires = *reinterpret_cast<const volatile std::uint16_t*>(damage + 2u);
    state0 = state0 * 0.33f;
    state0 = 1.0L - state0;
    state_product = state_product * state0;
    volatile float suspension_total = static_cast<float>(1.0L - state_product);

    volatile long double tire3 = static_cast<long double>((tires >> 6u) & 3u) * 0.33f;
    tire3 = 1.0L - tire3;
    volatile long double tire2 = static_cast<long double>((tires >> 4u) & 3u) * 0.33f;
    tire2 = 1.0L - tire2;
    volatile long double tire_product = tire3 * tire2;
    volatile long double tire1 = static_cast<long double>((tires >> 2u) & 3u) * 0.33f;
    tire1 = 1.0L - tire1;
    tire_product = tire_product * tire1;
    volatile long double tire0 = static_cast<long double>(tires & 3u) * 0.33f;
    tire0 = 1.0L - tire0;
    tire_product = tire_product * tire0;
    volatile float tire_total = static_cast<float>(1.0L - tire_product);

#if defined(NR2003_BUILD_SERVER_DAMAGE)
    damage_slip_grip_0051f3e0(car);
#else
    damage_slip_grip_0051f8d0(car);
#endif
    compute_mechanical_drag(car);
    if (above(__builtin_bit_cast(float, field58), 0.7f) || above(tire_total, 0.7f) ||
        above(suspension_total, 0.7f) || above(body, 0.6f) ||
        above(__builtin_bit_cast(float, field60), 0.9f) || above(__builtin_bit_cast(float, field5c), 0.9f) ||
        above(__builtin_bit_cast(float, field54), 0.9f) || above(__builtin_bit_cast(float, field4c), 0.9f) ||
        above(__builtin_bit_cast(float, field50), 0.9f) ||
        below(*reinterpret_cast<const volatile float*>(self + 0x1d56u), 0.75f) ||
        above(*reinterpret_cast<const volatile float*>(self + 0x1d52u), 0.0022686f)) {
        *reinterpret_cast<volatile Word*>(self + 0x1b33u) = 2;
    }
    if (*reinterpret_cast<const volatile std::int32_t*>(self + 0x1b33u) >= 1) return;
    if (above(__builtin_bit_cast(float, field58), 0.15f) || above(tire_total, 0.3f) ||
        above(suspension_total, 0.3f) || above(body, 0.3f) || marked ||
        above(__builtin_bit_cast(float, field60), 0.3f) || above(__builtin_bit_cast(float, field5c), 0.6f) ||
        below(*reinterpret_cast<const volatile float*>(self + 0x1d56u), 0.9f) ||
        above(*reinterpret_cast<const volatile float*>(self + 0x1d52u), 0.0007562f) ||
        (*reinterpret_cast<const volatile Word*>(damage + 0xcu) & 0x10000000u) != 0) {
        *reinterpret_cast<volatile Word*>(self + 0x1b33u) = 1;
    }
}

}

#if defined(NR2003_BUILD_SERVER_DAMAGE)
#pragma STDC FENV_ACCESS ON
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace damage_totals_detail {
const float minimum_scale = 0.5f;
const float complete_value = 2.0f;

__attribute__((always_inline)) inline std::uint16_t ordered_status(
    long double value, const volatile float* limit) {
    std::uint16_t status;
    __asm__ volatile("fcomps %1; fnstsw %%ax" : "=a"(status) : "m"(*limit), "t"(value) : "st", "memory");
    return status;
}
}

namespace {
constexpr float base_surface_drag = 7.56199952e-5f;
constexpr float surface_drag_limit = 0.7f;

template<class T>
struct [[gnu::packed, gnu::may_alias]] DamageField { T value; };

template<class T>
volatile T& damage_field(void* object, unsigned offset) {
    return reinterpret_cast<volatile DamageField<T>*>(static_cast<unsigned char*>(object) + offset)->value;
}

// A separate FLD can raise the denormal flag before the arithmetic sees a NaN.
template<class Word>
__forceinline long double multiply_memory(long double value, const volatile Word& operand) {
    static_assert(sizeof(Word) == sizeof(float));
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(operand) : "memory");
    return value;
}

__forceinline long double add_memory(long double value, const volatile float& operand) {
    __asm__ volatile("fadds %1" : "+t"(value) : "m"(operand) : "memory");
    return value;
}

__forceinline long double divide_memory(long double value, const volatile float& operand) {
    __asm__ volatile("fdivs %1" : "+t"(value) : "m"(operand) : "memory");
    return value;
}

__forceinline void store_float(volatile float& output, long double value) {
    __asm__ volatile("fsts %0" : "=m"(output) : "t"(value) : "memory");
}
}

// Main 0051F8D0 / Server 0051F3E0. The slip and each wheel update round to float.
#pragma STDC FENV_ACCESS ON
#if defined(NR2003_BUILD_SERVER_DAMAGE)
long double __cdecl damage_slip_grip_0051f3e0(void* car) {
    const auto* const coefficients = static_cast<const volatile nr::physics::CoefficientRecord*>(coefficient_records_00749ad8);
#else
long double __cdecl damage_slip_grip_0051f8d0(void* car) {
    const auto* const coefficients = static_cast<const volatile CoefficientRecord*>(coefficient_records_0074aa70);
#endif
    constexpr double angle_scale = 1.2732395447359333; // Main 006F49E8 / Server 006F39E8.
    const auto angle = static_cast<long double>(damage_field<float>(car, 0x197e)) * angle_scale;
    const auto first = damage_field<std::uint32_t>(car, 0x1d1a);
    auto& grip = damage_field<float>(car, 0x1d56);
    grip = 1.0f;
    const volatile float slip = static_cast<float>(angle);
    const auto base = static_cast<long double>(damage_field<float>(car, 0x1cfa)) * damage_field<float>(car, 0x1a86);
    constexpr std::uint32_t one = 0x3f800000;
    if (first != one)
        grip = static_cast<float>(static_cast<long double>(coefficients[27].value) * slip + damage_field<float>(car, 0x1d1a));
    if (damage_field<std::uint32_t>(car, 0x1d1e) != one) {
        const auto correction = static_cast<long double>(coefficients[27].value) * slip;
        grip = static_cast<float>((damage_field<float>(car, 0x1d1e) - correction) * grip);
    }
    if (damage_field<std::uint32_t>(car, 0x1cfe) != one) {
        const auto correction = static_cast<long double>(coefficients[31].value) * slip;
        grip = static_cast<float>((correction + damage_field<float>(car, 0x1cfe)) * grip);
    }
    if (damage_field<std::uint32_t>(car, 0x1d02) != one) {
        const auto correction = static_cast<long double>(coefficients[31].value) * slip;
        grip = static_cast<float>((damage_field<float>(car, 0x1d02) - correction) * grip);
    }
    const auto value = base * grip;
    return value < 0.25L ? 0.25L : value;
}

// Main 0052F0A0 / Server 0052EBB0. Round each wheel sum, then cap the full surface term.
#pragma STDC FENV_ACCESS ON
#if defined(NR2003_BUILD_SERVER_DAMAGE)
static void compute_mechanical_drag(void* car) {
    const auto* const coefficients = static_cast<const volatile nr::physics::CoefficientRecord*>(coefficient_records_00749ad8);
#else
void __fastcall compute_mechanical_drag(void* car) {
    const auto* const coefficients = static_cast<const volatile CoefficientRecord*>(coefficient_records_0074aa70);
#endif
    auto& drag = damage_field<float>(car, 0x1d4e);
    drag = 0.0f;
    for (unsigned offset = 0; offset != 16; offset += 4) {
        if (damage_field<std::uint32_t>(car, 0x1cea + offset) == 4u) {
            const long double delta = static_cast<long double>(damage_field<float>(car, 0x1d62 + offset)) - 1.0L;
            store_float(drag, add_memory(multiply_memory(delta + 1.0L, coefficients[33].value), drag));
        }
        if (damage_field<std::uint32_t>(car, 0x1d0a + offset)) {
            const long double delta = static_cast<long double>(damage_field<float>(car, 0x1d72 + offset)) - 1.0L;
            store_float(drag, add_memory(multiply_memory(delta + 1.0L, coefficients[32].value), drag));
        }
    }
    damage_field<std::uint32_t>(car, 0x1d52) = damage_field<std::uint32_t>(car, 0x1d4e);

    std::uint32_t speed_bits = 0;
    std::uint32_t surface = 1;
    if (auto* sample = damage_field<void*>(car, 0x5ae)) {
        surface = damage_field<std::uint32_t>(sample, 0x4c);
        speed_bits = damage_field<std::uint32_t>(sample, 0x44);
    }
    const auto lookup = [surface](const float* table) {
        return *reinterpret_cast<const float*>(reinterpret_cast<std::uintptr_t>(table) + surface * 4u);
    };
    const long double surface_speed = lookup(nr::physics::surface_speed_drag);
    float speed_term;
    store_float(speed_term, multiply_memory(multiply_memory(surface_speed, speed_bits), speed_bits));
    long double total = add_memory(lookup(nr::physics::surface_drag), speed_term);
    total = divide_memory(total, damage_field<float>(car, 0x1af6));
    total = multiply_memory(total, damage_field<float>(car, 0x1ad2));
    total = add_memory(total, drag);
    total += base_surface_drag;
    store_float(drag, total);
    float limit;
    store_float(limit, static_cast<long double>(damage_field<float>(car, 0x1972)) * surface_drag_limit);
    if ((damage_totals_detail::ordered_status(total, &limit) & 0x4100u) == 0)
        damage_field<std::uint32_t>(car, 0x1d4e) = __builtin_bit_cast(std::uint32_t, limit);
}
#if !defined(NR2003_BUILD_SERVER_DAMAGE)
#pragma STDC FENV_ACCESS OFF
#endif

#if defined(NR2003_BUILD_SERVER_DAMAGE)
extern unsigned char server_zero_state_00760000[0x84f000];
extern std::uint8_t rule_model_records_00acbaa0[];
long double __cdecl crt_power_006c5750(long double base, long double exponent);

// Server 00567120. The returned bytes belong to the live model, not a copy.
unsigned char* __cdecl get_model_damage_00567120(int index) {
    const auto base = reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0);
    return reinterpret_cast<unsigned char*>(base + static_cast<std::uint32_t>(index) * 0x2214u + 0x1327u);
}

// 005479D0 loads the live Server damage scale into ST0.
__declspec(noinline) long double __cdecl get_damage_scale_005479d0() {
    long double scale;
    __asm__ volatile("flds %1" : "=t"(scale) :
        "m"(damage_field<float>(server_zero_state_00760000, 0x00bee770 - 0x00760000)));
    return scale;
}

namespace {

constexpr float zero_wear = 0.0f;

// 0052EAA0 / 0054EA20. Clamp the full average, then pass the rounded value to power.
void compute_tire_condition(void* car) {
    long double wear = damage_field<float>(car, 0x1cba);
    wear += damage_field<float>(car, 0x1cb6);
    wear += damage_field<float>(car, 0x1cb2);
    wear += damage_field<float>(car, 0x1cae);
    wear *= 0.25L;
    volatile float mean = static_cast<float>(wear);
    if ((damage_totals_detail::ordered_status(wear, &zero_wear) & 0x0500u) == 0x0100u)
        mean = 0.0f;
    const long double base = mean;
    const long double exponent = track_tire_wear_exponent_0074aa4c;
    const volatile float loss = static_cast<float>(crt_power_006c5750(base, exponent));
    const long double factor = track_tire_wear_loss_0074aa48;
    damage_field<float>(car, 0x1cfa) = static_cast<float>(1.0L - factor * loss);

    const auto product = [car](unsigned first, unsigned second) {
        const long double value = damage_field<float>(car, first);
        return value * damage_field<float>(car, second);
    };
    damage_field<float>(car, 0x1cfe) = static_cast<float>(product(0x1d62, 0x1d6a));
    damage_field<float>(car, 0x1d02) = static_cast<float>(product(0x1d66, 0x1d6e));
    damage_field<float>(car, 0x1d06) = static_cast<float>(product(0x1d6e, 0x1d6a));
}

// 0052EB30 uses the full front and roll products for the two suspension offsets.
void compute_suspension_condition(void* car) {
    const auto product = [car](unsigned first, unsigned second) {
        const long double value = damage_field<float>(car, first);
        return value * damage_field<float>(car, second);
    };
    const long double front = product(0x1d72, 0x1d7a);
    damage_field<float>(car, 0x1d1a) = static_cast<float>(front);
    damage_field<float>(car, 0x1d1e) = static_cast<float>(product(0x1d76, 0x1d7e));
    damage_field<float>(car, 0x1d26) = static_cast<float>(product(0x1d7e, 0x1d7a));
    const long double roll = product(0x1d76, 0x1d72);
    damage_field<float>(car, 0x1d22) = static_cast<float>(roll);
    const auto* const coefficients = static_cast<const volatile nr::physics::CoefficientRecord*>(coefficient_records_00749ad8);
    damage_field<float>(car, 0x18e6) = static_cast<float>((1.0L - roll) * coefficients[28].value);
    damage_field<float>(car, 0x18ea) = static_cast<float>((1.0L - front) * coefficients[29].value);
}
} // namespace

// Server 0052E9B0..0052EA90.
__declspec(noinline) void __thiscall reevaluate_model_damage_0052e9b0(void* car) {
#else

// Main 0052EEA0..0052EF80, 225 bytes. Keep the native multiply order and float stores.
__declspec(noinline) void __fastcall update_damage(void* car) {
#endif
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(car);
    compute_tire_condition(car);
    compute_suspension_condition(car);
    compute_mechanical_drag(car);
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 0x1d9au) != 0) {
        *reinterpret_cast<volatile float*>(self + 0x1d36u) = 0.0f;
    } else {
        volatile long double suspension = 1.0L - *reinterpret_cast<const volatile float*>(self + 0x1d86u);
        volatile long double tires = 1.0L - *reinterpret_cast<const volatile float*>(self + 0x1d82u);
        *reinterpret_cast<volatile float*>(self + 0x1d36u) = static_cast<float>(suspension * tires);
    }
    volatile long double deceleration = 1.0L - *reinterpret_cast<const volatile float*>(self + 0x1d96u);
    volatile long double condition = 1.0L - *reinterpret_cast<const volatile float*>(self + 0x1d82u);
    condition = condition * *reinterpret_cast<const volatile float*>(self + 0x1d1eu);
    condition = condition * *reinterpret_cast<const volatile float*>(self + 0x1d1au);
    condition = condition * *reinterpret_cast<const volatile float*>(self + 0x1d02u);
    condition = condition * *reinterpret_cast<const volatile float*>(self + 0x1cfeu);
    condition = condition * deceleration;
    *reinterpret_cast<volatile float*>(self + 0x1d4au) = static_cast<float>(1.0L - condition);

    volatile long double suspension = *reinterpret_cast<const volatile float*>(self + 0x1d02u);
    suspension = suspension * *reinterpret_cast<const volatile float*>(self + 0x1cfeu);
    suspension = suspension - 1.0L;
#if defined(NR2003_BUILD_SERVER_DAMAGE)
    const Word coefficients = reinterpret_cast<Word>(coefficient_records_00749ad8);
#else
    const Word coefficients = reinterpret_cast<Word>(coefficient_records_0074aa70);
#endif
    suspension = suspension * *reinterpret_cast<const volatile float*>(coefficients + 0x370u);
    suspension = suspension + 1.0L;
    volatile long double tires = *reinterpret_cast<const volatile float*>(self + 0x1d22u);
    tires = tires - 1.0L;
    tires = tires * *reinterpret_cast<const volatile float*>(coefficients + 0x388u);
    tires = tires + 1.0L;
    volatile long double combined = suspension * tires;
    combined = combined * deceleration;
    *reinterpret_cast<volatile float*>(self + 0x1d3eu) = static_cast<float>(combined);
    using Totals = void (__cdecl*)(void*, float*, float*);
    Totals const volatile totals = model_damage_totals_004101c0;
    totals(car, reinterpret_cast<float*>(self + 0x1d5au), reinterpret_cast<float*>(self + 0x1d5eu));
}

// 004101C0 uses the original argument homes for the scale and loop counter.
__declspec(noinline) void __cdecl model_damage_totals_004101c0(void*, float*, float*) {
    using Word = std::uint32_t;
    auto* const home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word first = home[1];
    const Word second = home[2];
    *reinterpret_cast<volatile Word*>(first) = 0;
    *reinterpret_cast<volatile Word*>(second) = 0;
#if defined(NR2003_BUILD_SERVER_DAMAGE)
    volatile long double scale = get_damage_scale_005479d0();
#else
    volatile long double scale = get_damage_scale_00547ec0();
#endif
    *reinterpret_cast<volatile float*>(home + 1) = static_cast<float>(scale);
    const auto scale_status = damage_totals_detail::ordered_status(scale, &damage_totals_detail::minimum_scale);
    if ((scale_status & 0x500u) == 0x100u) home[1] = 0x3f000000u;
    const Word car = home[0];
#if defined(NR2003_BUILD_SERVER_DAMAGE)
    Word value = reinterpret_cast<Word>(get_model_damage_00567120(
        *reinterpret_cast<const volatile int*>(car + 0x5b2u))) + 0x10u;
#else
    Word value = reinterpret_cast<Word>(get_model_damage_00567610(
        *reinterpret_cast<const volatile int*>(car + 0x5b2u))) + 0x10u;
#endif
    const Word configuration = *reinterpret_cast<const volatile Word*>(car + 0x58au);
    home[2] = 11;
    Word left = *reinterpret_cast<const volatile Word*>(configuration + 0x138u);
    Word right = *reinterpret_cast<const volatile Word*>(configuration + 0x13cu);
    for (;;) {
        volatile long double weight = *reinterpret_cast<const volatile float*>(value);
        const auto status = damage_totals_detail::ordered_status(weight, &damage_totals_detail::complete_value);
        volatile long double first_value;
        volatile long double second_value;
        if ((status & 0x4500u) == 0x4000u) {
            first_value = *reinterpret_cast<const volatile float*>(left + 4u);
            first_value = first_value + *reinterpret_cast<const volatile float*>(first);
            *reinterpret_cast<volatile float*>(first) = static_cast<float>(first_value);
            second_value = *reinterpret_cast<const volatile float*>(right + 4u);
        } else {
            first_value = weight * *reinterpret_cast<const volatile float*>(left);
            first_value = first_value + *reinterpret_cast<const volatile float*>(first);
            *reinterpret_cast<volatile float*>(first) = static_cast<float>(first_value);
            second_value = weight * *reinterpret_cast<const volatile float*>(right);
        }
        second_value = second_value + *reinterpret_cast<const volatile float*>(second);
        const Word remaining = home[2] - 1u;
        value += 4u;
        left += 8u;
        right += 8u;
        *reinterpret_cast<volatile float*>(second) = static_cast<float>(second_value);
        home[2] = remaining;
        if (remaining == 0) break;
    }
    volatile long double first_scale = *reinterpret_cast<const volatile float*>(home + 1);
    first_scale = first_scale * *reinterpret_cast<const volatile float*>(first);
    *reinterpret_cast<volatile float*>(first) = static_cast<float>(first_scale);
    volatile long double second_scale = *reinterpret_cast<const volatile float*>(home + 1);
    second_scale = second_scale * *reinterpret_cast<const volatile float*>(second);
    *reinterpret_cast<volatile float*>(second) = static_cast<float>(second_scale);
}
}
