#include "rts_native_float_binary.h"

namespace nr::physics {

bool check_rts_native_move_closure() {
    bool passed = rts_profile_move_bytes_1001f3a0(nullptr, nullptr, 0) == nullptr;
    const std::uint32_t lengths[] = {0, 1, 2, 3, 4, 5, 7, 8, 15, 28, 31, 32, 33, 64, 127, 128};
    const std::int32_t displacements[] = {-64, -4, -1, 0, 1, 4, 64};
    for (std::uint32_t alignment = 0; alignment != 4; ++alignment) {
        for (auto displacement : displacements) {
            for (auto length : lengths) {
                std::uint8_t actual[320], expected[320], initial[320];
                for (unsigned i = 0; i != 320; ++i) actual[i] = expected[i] = initial[i] =
                    static_cast<std::uint8_t>(i * 13 + length);
                const auto source = 96 + alignment;
                const auto destination = static_cast<std::uint32_t>(source + displacement);
                for (unsigned i = 0; i != length; ++i) expected[destination + i] = initial[source + i];
                passed = rts_profile_move_bytes_1001f3a0(actual + destination, actual + source, length) ==
                    actual + destination && passed;
                for (unsigned i = 0; i != 320; ++i) passed = passed && actual[i] == expected[i];
                std::uint32_t flags;
                __asm {
                    pushfd
                    pop flags
                }
                passed = passed && (flags & 0x400) == 0;
            }
        }
    }
    struct ConvertCase { RtsWord96 input; RtsExtended10 expected; std::int32_t status; };
    const ConvertCase converts[] = {
        {{{0, 0, 0x3fff8000}}, {0, 0x80000000, 0x3fff}, 0},
        {{{0x7fff, 0, 0x3fff8000}}, {0, 0x80000000, 0x3fff}, 0},
        {{{0x8000, 0, 0x3fff8000}}, {0, 0x80000000, 0x3fff}, 0},
        {{{0x8001, 0, 0x3fff8000}}, {1, 0x80000000, 0x3fff}, 0},
        {{{0x18000, 0, 0x3fff8000}}, {1, 0x80000000, 0x3fff}, 0},
        {{{0xffff8001, 0xffffffff, 0x3fffffff}}, {0, 0x80000000, 0x4000}, 0},
        {{{0xffff8001, 0xffffffff, 0x7ffeffff}}, {0, 0x80000000, 0x7fff}, 1},
        {{{0, 0, 0x7fff8000}}, {0, 0x80000000, 0x7fff}, 1},
        {{{0x10000, 0, 0x7fffc000}}, {1, 0xc0000000, 0x7fff}, 1},
        {{{0, 0, 0xffff8000}}, {0, 0x80000000, 0xffff}, 1},
        {{{0xffff8001, 0xffffffff, 0xffffffff}}, {0, 0x80000000, 0x8000}, 0},
        {{{0x8001, 0, 0}}, {1, 0, 0}, 0},
        {{{0x8000, 0, 0}}, {0, 0, 0}, 0}
    };
    for (const auto& test : converts) {
        struct { std::uint32_t before; RtsExtendedSlot value; std::uint32_t after; } got{
            0xa55aa55a, {{0xcccccccc, 0xcccccccc, 0xcccc}, 0x5a5a}, 0x5aa55aa5};
        const auto source = test.input;
        const auto status = rts_ld12told_1001f10e(reinterpret_cast<const RtsExtended12*>(&source), &got.value.value);
        passed = passed && status == test.status && got.before == 0xa55aa55a && got.after == 0x5aa55aa5 &&
            got.value.untouched == 0x5a5a && got.value.value.low == test.expected.low &&
            got.value.value.high == test.expected.high && got.value.value.exponent == test.expected.exponent;
        for (unsigned i = 0; i != 3; ++i) passed = passed && source.words[i] == test.input.words[i];
    }
    struct ParseCase { const char* text; unsigned end; std::uint32_t status; RtsExtended10 expected; };
    const ParseCase parses[] = {
        {"1.5x", 3, 0, {0, 0xc0000000, 0x3fff}}, {"-0", 2, 0, {0, 0, 0x8000}},
        {"xyz", 0, 4, {0, 0, 0}}, {"1e5000", 6, 2, {0, 0x80000000, 0x7fff}},
        {"1e-5000", 7, 0, {0, 0, 0}}, {"1e99999", 7, 2, {0, 0x80000000, 0x7fff}},
        {"1e-99999", 8, 1, {0, 0, 0}}, {"-1e99999", 8, 2, {0, 0x80000000, 0xffff}},
        {"18446744073709551615", 20, 0, {0xffffffff, 0xffffffff, 0x403e}},
        {"18446744073709551616", 20, 0, {0, 0x80000000, 0x403f}}
    };
    const auto saved_point = rts_decimal_point_1002c840;
    const auto saved_width = rts_profile_multibyte_width_1002c83c;
    rts_decimal_point_1002c840 = '.';
    rts_profile_multibyte_width_1002c83c = 1;
    for (const auto& test : parses) {
        for (int keep = 0; keep != 2; ++keep) {
            struct { std::uint32_t before; RtsExtendedSlot value; std::uint32_t after; } got{
                0xa55aa55a, {{0xcccccccc, 0xcccccccc, 0xcccc}, 0x5a5a}, 0x5aa55aa5};
            const char* end;
            const auto status = rts_strgtold_10022714(&got.value.value, &end, test.text, keep);
            passed = passed && status == test.status && end == test.text + test.end && got.before == 0xa55aa55a &&
                got.after == 0x5aa55aa5 && got.value.untouched == 0x5a5a && got.value.value.low == test.expected.low &&
                got.value.value.high == test.expected.high && got.value.value.exponent == test.expected.exponent;
        }
    }
    struct FormatCase { std::uint64_t bits; char kind; int precision, capitals; const char* expected; };
    const FormatCase formats[] = {
        {0x4029000000000000, 'f', 2, 0, "12.50"}, {0xc029000000000000, 'f', 2, 0, "-12.50"},
        {0x3fc0000000000000, 'f', 3, 0, "0.125"}, {0, 'f', 2, 0, "0.00"},
        {0x3f60000000000000, 'f', 9, 0, "0.001953125"},
        {0x4029000000000000, 'e', 3, 0, "1.250e+001"}, {0x4029000000000000, 'e', 3, 1, "1.250E+001"},
        {0, 'e', 0, 0, "0e+000"}, {0x3fc0000000000000, 'e', 2, 0, "1.25e-001"},
        {0x4029000000000000, 'g', 6, 0, "12.5000"}, {0xc029000000000000, 'g', 6, 0, "-12.5000"},
        {0x4415af1d78b58c40, 'g', 6, 0, "1.00000e+020"}, {0, 'g', 6, 0, "0.000000"}
    };
    alignas(16) std::uint8_t saved_x87[108];
    __asm { fnsave saved_x87 }
    const std::uint16_t controls[] = {0x007f, 0x027f, 0x037f};
    for (auto control : controls) {
        __asm { fldcw control }
        for (const auto& test : formats) {
            struct { std::uint32_t before; char text[128]; std::uint32_t after; } got;
            got.before = 0xa55aa55a;
            got.after = 0x5aa55aa5;
            for (auto& byte : got.text) byte = static_cast<char>(0xa5);
            rts_cfltcvt_1001a2c9(reinterpret_cast<const double*>(&test.bits), got.text,
                                test.kind, test.precision, test.capitals);
            passed = passed && got.before == 0xa55aa55a && got.after == 0x5aa55aa5;
            unsigned i = 0;
            do { passed = passed && got.text[i] == test.expected[i]; } while (test.expected[i++] != 0);
            for (unsigned j = 32; j != 128; ++j) passed = passed && static_cast<std::uint8_t>(got.text[j]) == 0xa5;
        }
    }
    __asm { frstor saved_x87 }
    rts_decimal_point_1002c840 = saved_point;
    rts_profile_multibyte_width_1002c83c = saved_width;
    return passed;
}

}
