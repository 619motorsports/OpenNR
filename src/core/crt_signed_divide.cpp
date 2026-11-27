#include "crt_integer_math.h"
#include <limits>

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

// NR2003.exe 0x006c6b50 (__alldiv).
// Evidence: ev_97991782986229630a6b4d1d0a89c5b71437b667ef5f0d8b1aaa04eaf5891cf1;
// ev_0a9b726361dfa2fa03d600df6c4f409d0a8d17c1fc4463952e49091aa5c77165.
std::int64_t __stdcall divide_signed64_006c6b50(std::int64_t dividend, std::int64_t divisor) {
    bool negative_result = false;
    auto dividend_magnitude = static_cast<std::uint64_t>(dividend);
    auto divisor_magnitude = static_cast<std::uint64_t>(divisor);
    if (dividend < 0) {
        dividend_magnitude = 0u - dividend_magnitude;
        negative_result = !negative_result;
    }
    if (divisor < 0) {
        divisor_magnitude = 0u - divisor_magnitude;
        negative_result = !negative_result;
    }

    const auto dividend_low = static_cast<std::uint32_t>(dividend_magnitude);
    const auto dividend_high = static_cast<std::uint32_t>(dividend_magnitude >> 32);
    const auto divisor_low = static_cast<std::uint32_t>(divisor_magnitude);
    const auto divisor_high = static_cast<std::uint32_t>(divisor_magnitude >> 32);
    std::uint64_t quotient_magnitude;

    if (divisor_high == 0) {
        const auto high_division = divide_words_with_remainder(0, dividend_high, divisor_low);
        const auto low_division = divide_words_with_remainder(
            static_cast<std::uint32_t>(high_division >> 32), dividend_low, divisor_low);
        quotient_magnitude =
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

        auto quotient = static_cast<std::uint32_t>(
            divide_words_with_remainder(normalized_dividend_high, normalized_dividend_low,
                                        normalized_divisor_low));
        const auto product_low = static_cast<std::uint64_t>(quotient) * divisor_low;
        const auto product_high_low = static_cast<std::uint32_t>(product_low >> 32);
        const auto product_high = product_high_low + quotient * divisor_high;
        if (product_high < product_high_low || product_high > dividend_high ||
            (product_high == dividend_high &&
             static_cast<std::uint32_t>(product_low) > dividend_low)) {
            --quotient;
        }
        quotient_magnitude = quotient;
    }

    if (quotient_magnitude == (std::uint64_t{1} << 63))
        return std::numeric_limits<std::int64_t>::min();
    const auto quotient = static_cast<std::int64_t>(quotient_magnitude);
    return negative_result ? -quotient : quotient;
}

}
