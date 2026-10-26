#include "crt_float_backends.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6C62..006D6CEE, 141 bytes. Keep the live carry home and late base reloads.
__declspec(noinline) std::uint32_t __cdecl crt_shift_mantissa_006d6c62(
    std::uint32_t* volatile value_home, std::int32_t volatile bit_home) {
    using U = std::uint32_t;
    const auto quotient = bit_home / 32;
    U cursor = reinterpret_cast<U>(value_home);
    const auto remainder = bit_home % 32;
    bit_home = bit_home & 0;
    const U shift = static_cast<U>(remainder) & 31u;
    const U carry_shift = static_cast<U>(32 - remainder) & 31u;
    const U low_mask = ~(0xFFFFFFFFu << shift);
    for (unsigned index = 0; index != 3; ++index) {
        const U word = *reinterpret_cast<const volatile U*>(cursor);
        const U low = word & low_mask;
        const U carry = static_cast<U>(bit_home);
        *reinterpret_cast<volatile U*>(cursor) = (word >> shift) | carry;
        cursor += 4u;
        bit_home = static_cast<std::int32_t>(low << carry_shift);
    }
    U result;
    for (std::int32_t index = 2; index >= 0; --index) {
        const U base = reinterpret_cast<U>(value_home);
        const U offset = static_cast<U>(index) * 4u;
        if (index >= quotient) {
            result = *reinterpret_cast<const volatile U*>(base + offset - static_cast<U>(quotient) * 4u);
            *reinterpret_cast<volatile U*>(base + offset) = result;
        } else {
            result = base;
            auto* output = reinterpret_cast<volatile U*>(base + offset);
            const U previous = *output;
            *output = previous & 0u;
        }
    }
    return result;
}
#pragma optimize("", on)

}
