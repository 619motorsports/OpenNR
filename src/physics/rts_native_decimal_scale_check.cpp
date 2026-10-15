#include "rts_native_float_binary.h"

namespace nr::physics {

bool check_rts_native_decimal_scale() {
    struct Guarded { std::uint32_t before; RtsWord96 value; std::uint32_t after; };
    const auto matches = [](const Guarded& got, const RtsWord96& expected) {
        return got.before == 0xa55aa55a && got.after == 0x5aa55aa5 &&
            got.value.words[0] == expected.words[0] && got.value.words[1] == expected.words[1] &&
            got.value.words[2] == expected.words[2];
    };
    struct Case { RtsWord96 left, right, expected; };
    const Case cases[] = {
        {{{0, 0, 0x40008000}}, {{0, 0, 0x4000c000}}, {{0, 0, 0x4001c000}}},
        {{{0, 0, 0x3fffc000}}, {{0, 0, 0x3fffc000}}, {{0, 0, 0x40009000}}},
        {{{0, 0, 0xc0008000}}, {{0, 0, 0x4000c000}}, {{0, 0, 0xc001c000}}},
        {{{0, 0, 0xc0008000}}, {{0, 0, 0xc000c000}}, {{0, 0, 0x4001c000}}},
        {{{0, 0, 0x80000000}}, {{0, 0, 0x3fff8000}}, {{0, 0, 0}}},
        {{{0, 0, 0x3fff8000}}, {{0, 0, 0x80000000}}, {{0, 0, 0}}},
        {{{0, 0, 0x7fff8000}}, {{0, 0, 0xbfff8000}}, {{0, 0, 0xffff8000}}},
        {{{0, 0, 0x7fffc000}}, {{0, 0, 0x3fff8000}}, {{0, 0, 0x7fff8000}}},
        {{{0, 0, 0x7ffe8000}}, {{0, 0, 0x40008000}}, {{0, 0, 0x7fff8000}}},
        {{{0xffffffff, 0xffffffff, 0x7ffeffff}}, {{0, 0, 0x3fff8000}},
          {{0xffffffff, 0xffffffff, 0x7ffeffff}}},
        {{{1, 0, 0}}, {{0, 0, 0x40008000}}, {{2, 0, 0}}},
        {{{1, 0, 0}}, {{0, 0, 0x00018000}}, {{0, 0, 0}}},
        {{{0x76543210, 0xfedcba98, 0x3fff9234}}, {{0, 0, 0x3fff8000}},
          {{0x76543210, 0xfedcba98, 0x3fff9234}}}
    };
    for (const auto& test : cases) {
        Guarded got{0xa55aa55a, test.left, 0x5aa55aa5};
        rts_multiply12_10023a6c(reinterpret_cast<RtsExtended12*>(&got.value),
                              reinterpret_cast<const RtsExtended12*>(&test.right));
        if (!matches(got, test.expected)) return false;
    }
    Guarded alias{0xa55aa55a, {{0, 0, 0x3fffc000}}, 0x5aa55aa5};
    auto* aliased = reinterpret_cast<RtsExtended12*>(&alias.value);
    rts_multiply12_10023a6c(aliased, aliased);
    if (!matches(alias, {{0, 0, 0x40009000}})) return false;
    for (int negative = 0; negative != 2; ++negative) {
        const auto* table = negative ? rts_pow10_negative_1002fb90 : rts_pow10_positive_1002fa30;
        for (unsigned index = 0; index != 29; ++index) {
            const auto group = index / 7;
            const auto digit = index % 7 + 1;
            auto exponent = static_cast<std::int32_t>(digit << (group * 3));
            if (negative) exponent = -exponent;
            RtsWord96 expected = table[index];
            if ((expected.words[0] & 0xffff) >= 0x8000) {
                --*reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(&expected) + 2);
            }
            for (int keep = 0; keep != 2; ++keep) {
                Guarded got{0xa55aa55a, {{0, 0, 0x3fff8000}}, 0x5aa55aa5};
                rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&got.value), exponent, keep);
                if (!matches(got, expected)) return false;
            }
        }
    }
    Guarded unchanged{0xa55aa55a, {{0x12345678, 0x9abcdef0, 0x3fff8000}}, 0x5aa55aa5};
    rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&unchanged.value), 0, 0);
    if (!matches(unchanged, {{0x12345678, 0x9abcdef0, 0x3fff8000}})) return false;
    Guarded cleared{0xa55aa55a, {{0xffff, 0, 0x3fff8000}}, 0x5aa55aa5};
    rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&cleared.value), 1, 0);
    if (!matches(cleared, {{0, 0, 0x4002a000}})) return false;
    Guarded mixed{0xa55aa55a, {{0, 0, 0x3fff8000}}, 0x5aa55aa5};
    rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&mixed.value), 9, 1);
    if (!matches(mixed, {{0, 0x28000000, 0x401cee6b}})) return false;
    Guarded large{0xa55aa55a, {{0, 0, 0x3fff8000}}, 0x5aa55aa5};
    rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&large.value), 5200, 1);
    if (!matches(large, {{0, 0, 0x7fff8000}})) return false;
    large.value = {{0, 0, 0x3fff8000}};
    rts_scale10_10023c8c(reinterpret_cast<RtsExtended12*>(&large.value), -5200, 1);
    if (!matches(large, {{0, 0, 0}})) return false;
    return true;
}

}
