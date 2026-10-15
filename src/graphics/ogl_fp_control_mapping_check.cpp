#include "ogl_fp_startup.h"
#include <cstdio>

namespace nr::graphics {

bool check_ogl_control_word_mapping() {
    const std::uint32_t decode_exceptions[6] = {0x10, 0x80000, 8, 4, 2, 1};
    const std::uint32_t decode_precision[4] = {0x20000, 0, 0x10000, 0};
    const std::uint32_t decode_rounding[4] = {0, 0x100, 0x200, 0x300};
    for (std::uint32_t word = 0; word != 65536; ++word) {
        auto expected = decode_precision[(word >> 8) & 3] | decode_rounding[(word >> 10) & 3];
        for (unsigned bit = 0; bit != 6; ++bit) {
            if (word & (1u << bit)) expected |= decode_exceptions[bit];
        }
        if (word & 0x1000) expected |= 0x40000;
        const auto actual = decode_ogl_control_word_1005f6ff(word);
        const auto ignored = decode_ogl_control_word_1005f6ff(word | 0xffff0000);
        if (actual != expected || ignored != expected) {
            std::fprintf(stderr, "FP decode %08x: %08x/%08x, expected %08x\n", word, actual, ignored, expected);
            return false;
        }
    }

    const std::uint32_t flag_bits[11] = {1, 2, 4, 8, 0x10, 0x80000, 0x100, 0x200, 0x10000, 0x20000, 0x40000};
    const std::uint32_t encode_exceptions[6] = {0x20, 0x10, 8, 4, 1, 2};
    const std::uint32_t encode_precision[4] = {0x300, 0x200, 0, 0};
    const std::uint32_t encode_rounding[4] = {0, 0x400, 0x800, 0xc00};
    for (unsigned pattern = 0; pattern != 2048; ++pattern) {
        std::uint32_t flags = 0;
        for (unsigned bit = 0; bit != 11; ++bit) {
            if (pattern & (1u << bit)) flags |= flag_bits[bit];
        }
        auto expected = encode_precision[(pattern >> 8) & 3] | encode_rounding[(pattern >> 6) & 3];
        for (unsigned bit = 0; bit != 6; ++bit) {
            if (pattern & (1u << bit)) expected |= encode_exceptions[bit];
        }
        if (pattern & 0x400) expected |= 0x1000;
        const auto actual = encode_ogl_control_word_1005f791(flags);
        const auto ignored = encode_ogl_control_word_1005f791(flags | 0xfff0fce0);
        if (actual != expected || ignored != expected) {
            std::fprintf(stderr, "FP encode %08x: %08x/%08x, expected %08x\n", flags, actual, ignored, expected);
            return false;
        }
    }
    return true;
}

}
