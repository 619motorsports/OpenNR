#include "../platform/ptr32.h"
#include "crt_float_backends.h"

namespace nr2003::core {

#pragma runtime_checks("", off)
#pragma optimize("", off)
// NR2003.exe 006D6CEF..006D6E5A, 364 bytes. The original input home becomes the live sign word.
__declspec(noinline) std::uint32_t __cdecl crt_convert_extended_006d6cef(
    const void* volatile input_home, void* volatile output_home, const std::int32_t* volatile format_home) {
    using U = std::uint32_t;
    const U input = nr::platform::ptr_to_u32(input_home);
    const U exponent_word = *reinterpret_cast<const volatile std::uint16_t*>(input + 10u);
    input_home = reinterpret_cast<const void*>(exponent_word & 0x8000u);
    volatile U mantissa[3];
    volatile U saved[3];
    mantissa[0] = *reinterpret_cast<const volatile U*>(input + 6u);
    mantissa[1] = *reinterpret_cast<const volatile U*>(input + 2u);
    const U low = *reinterpret_cast<const volatile std::uint16_t*>(input);
    auto* format = static_cast<const volatile std::int32_t*>(format_home);
    U exponent = (exponent_word & 0x7FFFu) - 0x3FFFu;
    mantissa[2] = low << 16u;
    auto* words = const_cast<U*>(mantissa);
    auto* original_words = const_cast<U*>(saved);
    U encoded_exponent = 0;
    U status;
    if (exponent == 0xFFFFC001u) {
        if (crt_mantissa_is_zero_006d6c47(words) != 0) status = 0;
        else {
            crt_zero_mantissa_006d6c3b(words);
            status = 2;
        }
    } else {
        crt_copy_mantissa_006d6c20(original_words, words);
        const auto precision = format[2];
        if (crt_round_mantissa_006d6b94(words, precision) != 0) exponent += 1u;
        const U minimum = static_cast<U>(format[1]);
        const U current_precision = static_cast<U>(format[2]);
        if (static_cast<std::int32_t>(exponent) < static_cast<std::int32_t>(minimum - current_precision)) {
            crt_zero_mantissa_006d6c3b(words);
            status = 2;
        } else if (static_cast<std::int32_t>(exponent) <= static_cast<std::int32_t>(minimum)) {
            const U distance = minimum - exponent;
            crt_copy_mantissa_006d6c20(words, original_words);
            crt_shift_mantissa_006d6c62(words, static_cast<std::int32_t>(distance));
            const auto current_bits = format[2];
            crt_round_mantissa_006d6b94(words, current_bits);
            const U shift = static_cast<U>(format[3]) + 1u;
            crt_shift_mantissa_006d6c62(words, static_cast<std::int32_t>(shift));
            status = 2;
        } else if (static_cast<std::int32_t>(exponent) >= format[0]) {
            crt_zero_mantissa_006d6c3b(words);
            const auto shift = format[3];
            auto* high_byte = reinterpret_cast<volatile std::uint8_t*>(words) + 3;
            *high_byte = *high_byte | 0x80u;
            crt_shift_mantissa_006d6c62(words, shift);
            const U bias = static_cast<U>(format[5]);
            encoded_exponent = bias + static_cast<U>(format[0]);
            status = 1;
        } else {
            const auto shift = format[3];
            const U bias = static_cast<U>(format[5]);
            auto* high_byte = reinterpret_cast<volatile std::uint8_t*>(words) + 3;
            *high_byte = *high_byte & 0x7Fu;
            encoded_exponent = bias + exponent;
            crt_shift_mantissa_006d6c62(words, shift);
            status = 0;
        }
    }
    const U shift = (31u - static_cast<U>(format[3])) & 31u;
    const auto width = format[4];
    encoded_exponent <<= shift;
    const U sign = nr::platform::ptr_to_u32(input_home) != 0 ? 0x80000000u : 0;
    const U high = encoded_exponent | sign | mantissa[0];
    if (width == 64) {
        const U output = nr::platform::ptr_to_u32(output_home);
        const U low_word = mantissa[1];
        *reinterpret_cast<volatile U*>(output + 4u) = high;
        *reinterpret_cast<volatile U*>(output) = low_word;
    } else if (width == 32) {
        const U output = nr::platform::ptr_to_u32(output_home);
        *reinterpret_cast<volatile U*>(output) = high;
    }
    return status;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
