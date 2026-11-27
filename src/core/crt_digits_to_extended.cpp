#include "crt_float_producer.h"

namespace nr2003::core {

// NR2003.exe 0x006d8620.
// Evidence: ev_680fddde227f25abcd503bd1273403d25597fd13268b4adec34f750a736185d6;
// ev_1e3f236f469f2f3dfaa81a581ae82e0bdb592301bcf30552e403c83db3efc5f9.
void __cdecl crt_digits_to_extended_006d8620(const std::uint8_t* digits,
                                              std::uint32_t count, void* result) {
    auto* const result_bytes = static_cast<std::uint8_t*>(result);
    auto* const words = reinterpret_cast<std::uint32_t*>(result_bytes);
    std::uint32_t exponent = 0x404e;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;

    for (std::uint32_t index = 0; index < count; ++index) {
        const std::uint32_t previous[3] = {words[0], words[1], words[2]};
        crt_shift_extended_left_006d85c5(words);
        crt_shift_extended_left_006d85c5(words);
        crt_add_extended_words_006d8567(words, previous);
        crt_shift_extended_left_006d85c5(words);

        const auto digit = static_cast<std::int32_t>(static_cast<std::int8_t>(digits[index]));
        const std::uint32_t digit_words[3] = {
            static_cast<std::uint32_t>(digit), 0, 0
        };
        crt_add_extended_words_006d8567(words, digit_words);
    }

    while (words[2] == 0) {
        const auto low = words[0];
        const auto middle = words[1];
        words[2] = middle >> 16;
        exponent -= 16;
        words[1] = (low >> 16) | (middle << 16);
        words[0] = low << 16;
    }

    while ((words[2] & 0x8000u) == 0) {
        crt_shift_extended_left_006d85c5(words);
        --exponent;
    }

    const auto stored_exponent = static_cast<std::uint16_t>(exponent);
    result_bytes[10] = static_cast<std::uint8_t>(stored_exponent);
    result_bytes[11] = static_cast<std::uint8_t>(stored_exponent >> 8);
}

}
