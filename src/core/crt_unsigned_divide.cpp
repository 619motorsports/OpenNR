#include "crt_integer_math.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

namespace {

std::uint64_t divide_words_with_remainder(std::uint32_t high_word, std::uint32_t low_word,
                                          std::uint32_t divisor_word) {
    std::uint64_t result;
    __asm {
        mov eax, low_word
        mov edx, high_word
        div dword ptr divisor_word
        mov dword ptr result, eax
        mov dword ptr [result + 4], edx
    }
    return result;
}

}

// NR2003.exe 0x006c6980 (__aulldiv).
// Evidence: ev_2a60c2e5325beedc6d300c23f4840975e323ee38628eea15d30a934e75570499;
// ev_f6c65ebac001c54502f3d65af5c8b0300a2a24e2db8ea21e02f01dbeabe52453.
std::uint64_t __stdcall divide_unsigned64_006c6980(std::uint64_t dividend,
                                                   std::uint64_t divisor) {
    const auto dividend_low = static_cast<std::uint32_t>(dividend);
    const auto dividend_high = static_cast<std::uint32_t>(dividend >> 32);
    const auto divisor_low = static_cast<std::uint32_t>(divisor);
    const auto divisor_high = static_cast<std::uint32_t>(divisor >> 32);
    std::uint64_t quotient;

    if (divisor_high == 0) {
        const auto high_division = divide_words_with_remainder(0, dividend_high, divisor_low);
        const auto low_division = divide_words_with_remainder(
            static_cast<std::uint32_t>(high_division >> 32), dividend_low, divisor_low);
        quotient =
            (static_cast<std::uint64_t>(static_cast<std::uint32_t>(high_division)) << 32) |
            static_cast<std::uint32_t>(low_division);
    } else {
        auto normalized_divisor_low = divisor_low;
        auto normalized_divisor_high = divisor_high;
        auto normalized_dividend_low = dividend_low;
        auto normalized_dividend_high = dividend_high;
        do {
            normalized_divisor_low = (normalized_divisor_high << 31) |
                                     (normalized_divisor_low >> 1);
            normalized_divisor_high >>= 1;
            normalized_dividend_low = (normalized_dividend_high << 31) |
                                      (normalized_dividend_low >> 1);
            normalized_dividend_high >>= 1;
        } while (normalized_divisor_high != 0);

        auto quotient_low = static_cast<std::uint32_t>(divide_words_with_remainder(
            normalized_dividend_high, normalized_dividend_low, normalized_divisor_low));
        const auto product_low = multiply_unsigned64_006c69f0(quotient_low, divisor_low);
        const auto product_high_low = static_cast<std::uint32_t>(product_low >> 32);
        const auto product_high = product_high_low + quotient_low * divisor_high;
        if (product_high < product_high_low || product_high > dividend_high ||
            (product_high == dividend_high && static_cast<std::uint32_t>(product_low) > dividend_low)) {
            --quotient_low;
        }
        quotient = quotient_low;
    }

    return quotient;
}

}
