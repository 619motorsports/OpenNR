#if !defined(NR2003_EXTENDED_X87)
#error This damage provider requires the extended x87 compiler rule.
#endif
#include "damage_classification.h"
#include "mechanical_drag.h"
#include "model_damage_totals.h"
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384, "x87 extended format required");

namespace nr::physics {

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


// Main 0052FAD0..0052FE39, 874 bytes. Narrow only at the original three aggregate stores.
__declspec(noinline) void __fastcall classify_damage_0052fad0(void* car) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(car);
    const Word damage = reinterpret_cast<Word>(get_model_damage_00567610(
        *reinterpret_cast<const volatile int*>(self + 0x5b2u)));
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

    damage_slip_grip_0051f8d0(car);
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
        static_cast<std::uint8_t>(damage_flag_00548420(reinterpret_cast<void*>(damage))) != 0) {
        *reinterpret_cast<volatile Word*>(self + 0x1b33u) = 1;
    }
}

}
