#include "../platform/ptr32.h"
#include "crt_float_backends.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6B94..006D6C1F, 140 bytes. The second argument home becomes the live selected-word pointer.
__declspec(noinline) std::uint32_t __cdecl crt_round_mantissa_006d6b94(
    std::uint32_t* volatile value_home, std::int32_t volatile bit_home) {
    using U = std::uint32_t;
    const U original = static_cast<U>(bit_home);
    const auto quotient = static_cast<std::int32_t>(original) / 32;
    const auto remainder = static_cast<std::int32_t>(original) % 32;
    const auto shift = static_cast<U>(31 - remainder) & 31u;
    const U base = nr::platform::ptr_to_u32(value_home);
    U selected = base + static_cast<U>(quotient) * 4u;
    bit_home = static_cast<std::int32_t>(selected);
    U carry = 0;
    if ((*reinterpret_cast<const volatile U*>(selected) & (1u << shift)) != 0) {
        auto* current = value_home;
        if (crt_mantissa_tail_zero_006d6af5(current, static_cast<std::int32_t>(original + 1u)) == 0) {
            current = value_home;
            carry = crt_increment_mantissa_006d6b3e(current, static_cast<std::int32_t>(original - 1u));
        }
        selected = static_cast<U>(bit_home);
    }
    auto* word = reinterpret_cast<volatile U*>(selected);
    *word = *word & (0xFFFFFFFFu << shift);
    if (quotient + 1 < 3) {
        U cursor = nr::platform::ptr_to_u32(value_home) + static_cast<U>(quotient + 1) * 4u;
        for (auto index = quotient + 1; index < 3; ++index) {
            *reinterpret_cast<volatile U*>(cursor) = 0;
            cursor += 4u;
        }
    }
    return carry;
}
#pragma optimize("", on)

}
