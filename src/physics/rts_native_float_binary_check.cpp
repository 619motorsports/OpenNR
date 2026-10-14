#include "rts_native_float_binary.h"

namespace nr::physics {
namespace {
void word16(std::uint8_t* p, std::uint16_t value) {
    p[0] = static_cast<std::uint8_t>(value);
    p[1] = static_cast<std::uint8_t>(value >> 8);
}
void word32(std::uint8_t* p, std::uint32_t value) {
    for (std::uint32_t i = 0; i != 4; ++i) p[i] = static_cast<std::uint8_t>(value >> (i * 8));
}
}

bool check_rts_native_float_binary() {
    struct ExtendCase {
        std::uint32_t low, high, expected_low, expected_high;
        std::uint16_t exponent;
    };
    const ExtendCase extended_cases[] = {
        {0, 0, 0, 0, 0}, {0, 0x80000000, 0, 0, 0},
        {0, 0x3ff00000, 0, 0x80000000, 0x3fff},
        {0, 0xbff00000, 0, 0x80000000, 0xbfff},
        {0, 0x40000000, 0, 0x80000000, 0x4000},
        {0, 0x00100000, 0, 0x80000000, 0x3c01},
        {1, 0, 0, 0x80000000, 0x3bcd},
        {0xffffffff, 0x7fefffff, 0xfffff800, 0xffffffff, 0x43fe},
        {0, 0x7ff00000, 0, 0x80000000, 0x7fff},
        {0, 0xfff00000, 0, 0x80000000, 0xffff},
        {0, 0x7ff80000, 0, 0xc0000000, 0x7fff},
        {1, 0x7ff00000, 0x800, 0x80000000, 0x7fff}
    };
    for (const auto& test : extended_cases) {
        alignas(8) std::uint32_t input[2] = {test.low, test.high};
        struct { std::uint32_t before; RtsExtendedSlot slot; std::uint32_t after; } output;
        output.before = output.after = 0xa55aa55a;
        output.slot.value = {0xcccccccc, 0xcccccccc, 0xcccc};
        output.slot.untouched = 0x5aa5;
        rts_dtold_1001f2e3(&output.slot.value, reinterpret_cast<const double*>(input));
        if (input[0] != test.low || input[1] != test.high || output.before != 0xa55aa55a ||
            output.after != 0xa55aa55a || output.slot.untouched != 0x5aa5 ||
            output.slot.value.low != test.expected_low || output.slot.value.high != test.expected_high ||
            output.slot.value.exponent != test.exponent) return false;
    }

    struct PackCase {
        std::uint16_t exponent, extra;
        std::uint32_t low, high, double_low, double_high, single;
        std::int32_t double_status, single_status;
    };
    const PackCase pack_cases[] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0x8000, 0, 0, 0, 0, 0x80000000, 0x80000000, 0, 0},
        {0, 1, 0, 0, 0, 0, 0, 2, 2},
        {0x3fff, 0, 0, 0x80000000, 0, 0x3ff00000, 0x3f800000, 0, 0},
        {0xbfff, 0, 0, 0x80000000, 0, 0xbff00000, 0xbf800000, 0, 0},
        {0x3ffe, 0, 0, 0x80000000, 0, 0x3fe00000, 0x3f000000, 0, 0},
        {0x3c01, 0, 0, 0x80000000, 0, 0x00100000, 0, 0, 2},
        {0x3bcd, 0, 0, 0x80000000, 1, 0, 0, 2, 2},
        {0x3f81, 0, 0, 0x80000000, 0, 0x38100000, 0x00800000, 0, 0},
        {0x3f6a, 0, 0, 0x80000000, 0, 0x36a00000, 1, 0, 2},
        {0x7fff, 0, 0, 0x80000000, 0, 0x7ff00000, 0x7f800000, 1, 1},
        {0xffff, 0, 0, 0x80000000, 0, 0xfff00000, 0xff800000, 1, 1},
        {0x7fff, 0, 0, 0xc0000000, 0, 0x7ff00000, 0x7f800000, 1, 1},
        {0x3fff, 0, 0, 0x80000080, 0x10000000, 0x3ff00000, 0x3f800000, 0, 0},
        {0x3fff, 0, 1, 0x80000080, 0x10000000, 0x3ff00000, 0x3f800001, 0, 0},
        {0x3fff, 0, 0, 0x80000180, 0x30000000, 0x3ff00000, 0x3f800001, 0, 0},
        {0x3fff, 1, 0xffffffff, 0xffffffff, 0, 0x40000000, 0x40000000, 0, 0}
    };
    for (const auto& test : pack_cases) {
        struct { std::uint32_t before; RtsExtended12 value; std::uint32_t after; } input;
        input.before = input.after = 0xa55aa55a;
        word16(input.value.bytes, test.extra);
        word32(input.value.bytes + 2, test.low);
        word32(input.value.bytes + 6, test.high);
        word16(input.value.bytes + 10, test.exponent);
        const auto saved = input;
        for (std::uint32_t width = 0; width != 2; ++width) {
            struct { std::uint32_t before, value[2], after; } output =
                {0xa55aa55a, {0xcccccccc, 0xcccccccc}, 0xa55aa55a};
            const auto* descriptor = width == 0 ? &rts_double_descriptor_1002ef60 : &rts_single_descriptor_1002ef78;
            const auto status = rts_ld12cvt_1001ef76(&input.value, output.value, descriptor);
            if (status != (width == 0 ? test.double_status : test.single_status) ||
                output.value[0] != (width == 0 ? test.double_low : test.single) ||
                output.value[1] != (width == 0 ? test.double_high : 0xcccccccc) ||
                output.before != 0xa55aa55a || output.after != 0xa55aa55a) return false;
            const auto* current = reinterpret_cast<const std::uint8_t*>(&input);
            const auto* original = reinterpret_cast<const std::uint8_t*>(&saved);
            for (std::uint32_t i = 0; i != sizeof(input); ++i) if (current[i] != original[i]) return false;
        }
    }

    std::uint32_t sum = 0;
    if (rts_addcarry_100220a2(0xffffffff, 1, &sum) != 1 || sum != 0) return false;
    if (rts_addcarry_100220a2(4, 5, &sum) != 0 || sum != 9) return false;
    RtsWord96 value = {{0xffffffff, 0xffffffff, 0xffffffff}};
    if (rts_increment96_1001edc5(&value, 95) != 1 || rts_zero96_1001eece(&value) != 1) return false;
    value = {{0x12345678, 0x9abcdef0, 0x87654321}};
    rts_shr96_1001eee9(&value, 36);
    if (value.words[0] != 0 || value.words[1] != 0x01234567 || value.words[2] != 0x89abcdef) return false;
    value = {{0xffffffff, 0xffffffff, 1}};
    if (rts_round96_1001ee1b(&value, 53) != 1 || value.words[0] != 0 || value.words[1] != 0x400 || value.words[2] != 0) return false;
    std::uint32_t overlapping[4] = {1, 2, 3, 4};
    rts_copy96_1001eea7(reinterpret_cast<RtsWord96*>(overlapping + 1), reinterpret_cast<RtsWord96*>(overlapping));
    if (overlapping[0] != 1 || overlapping[1] != 1 || overlapping[2] != 1 || overlapping[3] != 1) return false;
    rts_clear96_1001eec2(&value);
    return rts_zero96_1001eece(&value) == 1;
}

}
