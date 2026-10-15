#include "rts_native_float_binary.h"

namespace nr::physics {

// rts.dll 0x1001f10e, 122 bytes. Keep the original midpoint rule and high/WORD/low store order.
std::int32_t __cdecl rts_ld12told_1001f10e(const RtsExtended12* input, RtsExtended10* output) {
    const auto* bytes = reinterpret_cast<const volatile std::uint8_t*>(input);
    const auto sign_exponent = *reinterpret_cast<const volatile std::uint16_t*>(bytes + 10);
    const auto high = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 6);
    const auto low = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 2);
    const auto extra = *reinterpret_cast<const volatile std::uint16_t*>(bytes);
    RtsWord96 fraction{{high, low, std::uint32_t(extra) << 16}};
    auto exponent = sign_exponent & 0x7fff;
    std::uint32_t rounded_high;
    if (rts_round96_1001ee1b(&fraction, 64) != 0) {
        rounded_high = 0x80000000;
        ++exponent;
    } else rounded_high = fraction.words[0];
    const auto status = static_cast<std::uint16_t>(exponent) == 0x7fff ? 1 : 0;
    auto* stored = reinterpret_cast<volatile RtsExtended10*>(output);
    stored->high = rounded_high;
    stored->exponent = static_cast<std::uint16_t>((sign_exponent & 0x8000) | exponent);
    stored->low = fraction.words[1];
    return status;
}

// rts.dll 0x10022714, 60 bytes. Combine the parser status with the native extended-rounding status.
std::uint32_t __cdecl rts_strgtold_10022714(RtsExtended10* output, const char** end,
                                         const char* text, std::int32_t keep_extra) {
    RtsExtended12 value;
    auto status = static_cast<std::uint32_t>(rts_strgtold12_10022243(&value, end, text, keep_extra, 0, 0, 0));
    if (rts_ld12told_1001f10e(&value, output) == 1) status |= 2;
    return status;
}

}
