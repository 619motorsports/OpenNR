#include "../platform/ptr32.h"
#include "crt_float_backends.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D705C..006D7111, 182 bytes. Preserve the late sign-home read after output stores.
__declspec(noinline) std::uint32_t __cdecl crt_double_to_extended_006d705c(
    void* volatile output_home, const double* volatile input_home) {
    using U = std::uint32_t;
    const U input = nr::platform::ptr_to_u32(input_home);
    const U top = *reinterpret_cast<const volatile std::uint16_t*>(input + 6u);
    const U source_exponent = (top >> 4u) & 0x7FFu;
    input_home = reinterpret_cast<const double*>(top & 0x8000u);
    const U fraction = *reinterpret_cast<const volatile U*>(input + 4u) & 0xFFFFFu;
    const U low = *reinterpret_cast<const volatile U*>(input);
    U exponent;
    U implicit = 0x80000000u;
    if (source_exponent == 0) {
        if (fraction == 0 && low == 0) {
            const U output = nr::platform::ptr_to_u32(output_home);
            *reinterpret_cast<volatile U*>(output + 4u) = 0;
            *reinterpret_cast<volatile U*>(output) = 0;
            *reinterpret_cast<volatile std::uint16_t*>(output + 8u) = 0;
            return output;
        }
        exponent = source_exponent + 0x3C01u;
        implicit = 0;
    } else {
        exponent = source_exponent == 0x7FFu ? 0x7FFFu : source_exponent + 0x3C00u;
    }
    U high = (low >> 21u) | (fraction << 11u) | implicit;
    const U output = nr::platform::ptr_to_u32(output_home);
    *reinterpret_cast<volatile U*>(output + 4u) = high;
    *reinterpret_cast<volatile U*>(output) = low << 11u;
    while ((high & 0x80000000u) == 0) {
        const U current_low = *reinterpret_cast<const volatile U*>(output);
        const U next_high = (high << 1u) | (current_low >> 31u);
        *reinterpret_cast<volatile U*>(output) = current_low << 1u;
        *reinterpret_cast<volatile U*>(output + 4u) = next_high;
        exponent += 0xFFFFu;
        high = next_high;
    }
    const U sign = nr::platform::ptr_to_u32(input_home);
    *reinterpret_cast<volatile std::uint16_t*>(output + 8u) = static_cast<std::uint16_t>(sign | exponent);
    return output;
}
#pragma optimize("", on)

}
