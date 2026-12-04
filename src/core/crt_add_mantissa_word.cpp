#include "crt_float_backends.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D8546..006D8566, 33 bytes. Capture both values before the output home.
__declspec(noinline) std::uint32_t __cdecl crt_add_mantissa_word_006d8546(
    std::uint32_t volatile first_home, std::uint32_t volatile second_home, std::uint32_t* volatile output_home) {
    const auto first = first_home;
    const auto second = second_home;
    const auto sum = first + second;
    const std::uint32_t carry = sum < first || sum < second;
    auto* output = static_cast<volatile std::uint32_t*>(output_home);
    *output = sum;
    return carry;
}
#pragma optimize("", on)

}
