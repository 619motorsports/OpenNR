#include "crt_x87.h"

#include <cassert>

namespace nr2003::core {

void check_crt_x87_classifier() {
    struct Input {
        std::uint32_t low;
        std::uint32_t high;
        std::uint32_t result;
        std::uint8_t special;
    };
    const Input inputs[] = {
        {0, 0x00000000U, 0, 0},
        {0, 0x80000000U, 0, 0},
        {0, 0x3FF00000U, 0x3FF00000U, 0},
        {0, 0xBFF00000U, 0x3FF00000U, 0},
        {1, 0x00000000U, 0, 0},
        {0xFFFFFFFFU, 0x7FEFFFFFU, 0x7FE00000U, 0},
        {0, 0x7FF00000U, 0x7FF00000U, 1},
        {0, 0xFFF00000U, 0xFFF00000U, 1},
        {0x12345678U, 0x7FF81234U, 0x7FF81234U, 1},
        {0x12345678U, 0x7FF01234U, 0x7FF01234U, 1},
        {0x12345678U, 0xFFF81234U, 0xFFF81234U, 1},
    };

    std::uint16_t control_before{};
    std::uint16_t control_after{};
    float live_value{};
    __asm {
        FNSTCW control_before
        FLD1
    }
    for (const auto& input : inputs) {
        std::uint32_t input_low_word = input.low;
        std::uint32_t input_high_word = input.high;
        std::uint32_t result{};
        std::uint8_t special{};
        __asm {
            PUSH input_high_word
            PUSH input_low_word
            CALL crt_x87_classify_006cff08
            SETZ special
            MOV result,EAX
            ADD ESP,8
        }
        assert(result == input.result && special == input.special);
    }
    __asm {
        FSTP live_value
        FNSTCW control_after
    }
    assert(live_value == 1.0F && control_after == control_before);
}

}

