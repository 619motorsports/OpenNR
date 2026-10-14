#include "rts_native_float_binary.h"

namespace nr::physics {

bool check_rts_native_decimal_words() {
    struct Guarded { std::uint32_t before; RtsWord96 value; std::uint32_t after; };
    const auto matches = [](const Guarded& value, std::uint32_t low, std::uint32_t middle,
                            std::uint32_t high) {
        return value.before == 0xa55aa55a && value.after == 0x5aa55aa5 &&
            value.value.words[0] == low && value.value.words[1] == middle && value.value.words[2] == high;
    };
    struct ShiftCase { RtsWord96 input, left, right; };
    const ShiftCase shifts[] = {
        {{{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}},
        {{{1, 0, 0}}, {{2, 0, 0}}, {{0, 0, 0}}},
        {{{0x80000000, 0x80000000, 0x80000000}}, {{0, 1, 1}}, {{0x40000000, 0x40000000, 0x40000000}}},
        {{{0xffffffff, 0xffffffff, 0xffffffff}}, {{0xfffffffe, 0xffffffff, 0xffffffff}},
          {{0xffffffff, 0xffffffff, 0x7fffffff}}},
        {{{0, 1, 1}}, {{0, 2, 2}}, {{0x80000000, 0x80000000, 0}}}
    };
    for (const auto& test : shifts) {
        Guarded left{0xa55aa55a, test.input, 0x5aa55aa5};
        Guarded right = left;
        rts_shl12_10022121(&left.value);
        rts_shr12_1002214f(&right.value);
        if (!matches(left, test.left.words[0], test.left.words[1], test.left.words[2]) ||
            !matches(right, test.right.words[0], test.right.words[1], test.right.words[2])) return false;
    }
    Guarded added{0xa55aa55a, {{0xffffffff, 0xffffffff, 0xffffffff}}, 0x5aa55aa5};
    const RtsWord96 one{{1, 0, 0}};
    rts_add12_100220c3(&added.value, &one);
    if (!matches(added, 0, 0, 0) || one.words[0] != 1 || one.words[1] != 0 || one.words[2] != 0) return false;
    added.value = {{0xffffffff, 0xffffffff, 0xffffffff}};
    rts_add12_100220c3(&added.value, &added.value);
    if (!matches(added, 0xfffffffe, 0, 0)) return false;
    std::uint32_t overlap[] = {0xa55aa55a, 1, 2, 3, 4, 0x5aa55aa5};
    rts_add12_100220c3(reinterpret_cast<RtsWord96*>(overlap + 2), reinterpret_cast<RtsWord96*>(overlap + 1));
    if (overlap[0] != 0xa55aa55a || overlap[1] != 1 || overlap[2] != 3 || overlap[3] != 6 ||
        overlap[4] != 10 || overlap[5] != 0x5aa55aa5) return false;

    struct DigitsCase { std::int8_t digits[6]; std::uint32_t count, high, middle, low; };
    const DigitsCase digits[] = {
        {{1}, 1, 0x3fff8000, 0, 0}, {{2}, 1, 0x40008000, 0, 0},
        {{3}, 1, 0x4000c000, 0, 0}, {{9}, 1, 0x40029000, 0, 0},
        {{1, 0}, 2, 0x4002a000, 0, 0}, {{1, 2, 3}, 3, 0x4005f600, 0, 0},
        {{1, 2, 3, 4}, 4, 0x40099a40, 0, 0}, {{0, 0, 1}, 3, 0x3fff8000, 0, 0},
        {{-1}, 1, 0x401effff, 0xffff0000, 0}
    };
    for (const auto& test : digits) {
        std::int8_t source[8] = {0x55};
        source[7] = 0x66;
        for (std::uint32_t i = 0; i != 6; ++i) source[i + 1] = test.digits[i];
        Guarded value{0xa55aa55a, {{0xcccccccc, 0xcccccccc, 0xcccccccc}}, 0x5aa55aa5};
        rts_digits12_1002217c(source + 1, test.count, &value.value);
        if (!matches(value, test.low, test.middle, test.high) || source[0] != 0x55 || source[7] != 0x66) return false;
        for (std::uint32_t i = 0; i != 6; ++i) if (source[i + 1] != test.digits[i]) return false;
    }
    return true;
}

}
