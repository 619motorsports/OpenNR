#include "ogl_numeric_backends.h"

namespace nr::graphics {

// rend_ogl.dll 0x1005fe13, 182 bytes. Preserve original negative-zero collapse and narrow accesses.
void __cdecl extend_ogl_double_1005fe13(OglExtended10* destination, const double* input) {
    auto* bytes = reinterpret_cast<const std::uint8_t*>(input);
    const auto sign_exponent = *reinterpret_cast<const volatile std::uint16_t*>(bytes + 6);
    const auto exponent = (sign_exponent >> 4) & 0x7ffu;
    const auto fraction_high = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 4) & 0xfffffu;
    const auto fraction_low = *reinterpret_cast<const volatile std::uint32_t*>(bytes);
    auto* output = reinterpret_cast<volatile OglExtended10*>(destination);
    std::uint32_t hidden = 0x80000000;
    std::uint32_t extended_exponent;
    if (exponent != 0) {
        extended_exponent = exponent == 0x7ff ? 0x7fff : exponent + 0x3c00;
    } else {
        if (fraction_high == 0 && fraction_low == 0) {
            output->high = 0;
            output->low = 0;
            output->exponent = 0;
            return;
        }
        extended_exponent = exponent + 0x3c01;
        hidden = 0;
    }
    auto high = (fraction_low >> 21) | (fraction_high << 11) | hidden;
    output->high = high;
    output->low = fraction_low << 11;
    while ((high & 0x80000000) == 0) {
        const auto low = output->low;
        high = (high + high) | (low >> 31);
        output->low = low + low;
        output->high = high;
        extended_exponent += 0xffffu;
    }
    output->exponent = static_cast<std::uint16_t>((sign_exponent & 0x8000) | extended_exponent);
}

// rend_ogl.dll 0x1005fb4e, 364 bytes. IEEE descriptors remain the actual canonical owners.
std::int32_t __cdecl pack_ogl_extended_1005fb4e(const OglExtended12* input, void* destination,
                                        const OglFloatDescriptor* descriptor) {
    const auto* bytes = input->bytes;
    const auto sign_exponent = *reinterpret_cast<const volatile std::uint16_t*>(bytes + 10);
    OglWord96 fraction;
    fraction.words[0] = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 6);
    fraction.words[1] = *reinterpret_cast<const volatile std::uint32_t*>(bytes + 2);
    fraction.words[2] = static_cast<std::uint32_t>(*reinterpret_cast<const volatile std::uint16_t*>(bytes)) << 16;
    const auto* fields = reinterpret_cast<const volatile std::int32_t*>(descriptor);
    const auto exponent_bits = sign_exponent & 0x7fffu;
    auto exponent = static_cast<std::int32_t>(exponent_bits) - 0x3fff;
    std::int32_t packed_exponent = 0;
    std::int32_t status;
    if (exponent == -0x3fff) {
        if (zero_ogl_words_1005faa6(&fraction) != 0) status = 0;
        else {
            clear_ogl_words_1005fa9a(&fraction);
            status = 2;
        }
    } else {
        OglWord96 saved;
        copy_ogl_words_1005fa7f(&saved, &fraction);
        if (round_ogl_words_1005f9f3(&fraction, fields[2]) != 0) exponent = ogl_float_add(exponent, 1);
        const auto minimum = fields[1];
        if (exponent < ogl_float_add(minimum, static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(fields[2])))) {
            clear_ogl_words_1005fa9a(&fraction);
            status = 2;
        } else if (exponent <= minimum) {
            copy_ogl_words_1005fa7f(&fraction, &saved);
            shift_ogl_words_1005fac1(&fraction, ogl_float_add(minimum, static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(exponent))));
            round_ogl_words_1005f9f3(&fraction, fields[2]);
            shift_ogl_words_1005fac1(&fraction, ogl_float_add(fields[3], 1));
            status = 2;
        } else if (exponent >= fields[0]) {
            clear_ogl_words_1005fa9a(&fraction);
            const auto shift_count = fields[3];
            reinterpret_cast<volatile std::uint8_t*>(&fraction.words[0])[3] |= 0x80;
            shift_ogl_words_1005fac1(&fraction, shift_count);
            const auto bias = fields[5];
            const auto maximum = fields[0];
            packed_exponent = ogl_float_add(bias, maximum);
            status = 1;
        } else {
            const auto shift_count = fields[3];
            packed_exponent = fields[5];
            reinterpret_cast<volatile std::uint8_t*>(&fraction.words[0])[3] &= 0x7f;
            packed_exponent = ogl_float_add(packed_exponent, exponent);
            shift_ogl_words_1005fac1(&fraction, shift_count);
            status = 0;
        }
    }
    const auto shift = (31u - static_cast<std::uint32_t>(fields[3])) & 31u;
    const auto width = fields[4];
    const auto high = (static_cast<std::uint32_t>(packed_exponent) << shift) |
        ((sign_exponent & 0x8000) != 0 ? 0x80000000u : 0u) | fraction.words[0];
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    if (width == 64) {
        const auto low = fraction.words[1];
        output[1] = high;
        output[0] = low;
    } else if (width == 32) output[0] = high;
    return status;
}

}
