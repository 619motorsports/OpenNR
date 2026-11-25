#include "crt_float_backends.h"

namespace nr2003::core {

// Main 006D7000 formats the ten-byte value before publishing the digit record.
void* __cdecl crt_float_digits_006d7000(double value, void* record, char* digits) {
    struct Extended {
        std::uint32_t low, high;
        std::uint16_t exponent;
    };
    struct Formatted {
        std::int16_t position;
        std::int8_t sign;
        std::uint8_t count;
        char digits[24];
    };
    struct DigitRecord {
        std::int32_t sign, position;
        std::uint32_t status;
        char* digits;
    };
    static_assert(offsetof(Extended, exponent) == 8 && offsetof(Formatted, digits) == 4 &&
                  offsetof(DigitRecord, digits) == 12);

    Extended extended;
    crt_double_to_extended_006d705c(&extended, &value);
    Formatted formatted;
    auto* const output = static_cast<DigitRecord*>(record);
    output->status = crt_format_extended_006d8bf4(extended.low, extended.high, extended.exponent,
                                                  17, 0, &formatted);
    output->sign = formatted.sign;
    output->position = formatted.position;
    crt_strcpy_006d3a20(digits, formatted.digits);
    output->digits = digits;
    return output;
}

}
