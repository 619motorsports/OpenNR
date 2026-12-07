#include "../platform/ptr32.h"
#include "crt_float_backends.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6B3E..006D6B93, 86 bytes. Propagate the genuine word helper's carry toward lower addresses.
__declspec(noinline) std::uint32_t __cdecl crt_increment_mantissa_006d6b3e(
    std::uint32_t* volatile value_home, std::int32_t volatile bit_home) {
    const auto quotient = bit_home / 32;
    const auto base = nr::platform::ptr_to_u32(value_home);
    const auto remainder = bit_home % 32;
    auto cursor = base + static_cast<std::uint32_t>(quotient) * 4u;
    const auto mask = 1u << (static_cast<std::uint32_t>(31 - remainder) & 31u);
    const auto first = *reinterpret_cast<const volatile std::uint32_t*>(cursor);
    auto carry = crt_add_mantissa_word_006d8546(first, mask, reinterpret_cast<std::uint32_t*>(cursor));
    for (auto index = quotient - 1; index >= 0 && carry != 0; --index) {
        cursor = base + static_cast<std::uint32_t>(index) * 4u;
        const auto word = *reinterpret_cast<const volatile std::uint32_t*>(cursor);
        carry = crt_add_mantissa_word_006d8546(word, 1, reinterpret_cast<std::uint32_t*>(cursor));
    }
    return carry;
}
#pragma optimize("", on)

}
