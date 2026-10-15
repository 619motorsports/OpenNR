#include "platform_input.h"
#include <cstdio>

namespace nr2003::core {

bool check_platform_input_samples() {
    bool matches = true;
    volatile std::uint32_t* const arrays[] = {input_axis_indices_00f5d4a8, input_maximum_00f5d2d0,
        input_raw_centers_00f5d460, input_minimum_00f5d210, input_center_00f5d290,
        input_low_limit_00f5d250, input_high_limit_00f5d310, input_quadratic_00f5d354,
        input_linear_00f5d394, input_constant_00f5d3d4, input_samples_00f5d418};
    std::uint32_t saved[11][16];
    for (unsigned a = 0; a < 11; ++a)
        for (unsigned i = 0; i < 16; ++i) saved[a][i] = arrays[a][i];
    const auto saved_mask = input_curve_mask_00f5d350;
    alignas(16) std::uint32_t saved_fpu[27];
    __asm fnsave saved_fpu
    struct Case {
        std::uint32_t minimum, maximum, center, raw, low, high, quadratic, linear, constant, mode, expected;
    };
    const Case cases[] = {
        {0,8,4,1,0,8,0,0x3e800000,0,0,0x3e800000},
        {0,8,4,2,0,8,0,0x3e800000,0,0,0x3f000000},
        {0,8,4,5,0,8,0,0x3e800000,0,0,0x3f800000},
        {0,8,4,0,0,8,0,0,0xc0000000,0,0xbf800000},
        {0,8,4,0,0,8,0,0,0xc0000000,1,0},
        {0,8,4,0xffffffff,0,8,0,0,0x3f000000,0,0},
        {0,1,10,1,0,1,0,0,0x3f000000,0,0},
        {0,2,10,1,0,2,0,0,0x3f000000,0,0},
        {0,1,4,1,0,1,0,0,0x3f000000,0,0x3f000000},
        {0xffffffff,1,0,0,0xffffffff,1,0,0,0x3f000000,0,0},
        {0xffffff9c,100,0,0,0xffffff9c,100,0,0,0x3f000000,0,0x3f000000},
        {0xfffffff8,0xfffffffc,0xfffffffa,0xfffffffa,0xfffffff8,0xfffffffc,0,0x3e800000,0,0,0xbf800000},
        {0xffffffe0,0,0xfffffff0,0xfffffff0,0xffffffe0,0,0,0,0x3f000000,0,0x3f000000},
        {0x80000000,0x7fffffff,0,0,0x80000000,0x7fffffff,0,0,0x3f000000,0,0},
        {0,100,90,0,0,100,0,0,0x3e800000,1,0x3f400000},
        {0,100,10,0,0,100,0,0,0x3e800000,1,0x3e800000},
        {0,100,90,0,0,100,0,0,0x40000000,1,0},
        {0,100,90,0,0,100,0,0,0xbf800000,1,0x3f800000},
        {0,8,4,0,0,8,0,0,0x7fc00000,0,0x7fc00000},
        {0,8,4,0,0,8,0,0,0x7f800000,0,0x3f800000},
        {0,8,4,0,0,8,0,0,0xff800000,1,0},
        {0,8,4,1,0,8,0x3e800000,0x3e800000,0x3e800000,0,0x3f400000},
        {0,8,4,2,0,8,0x3e800000,0x3e800000,0x3e800000,0,0x3f800000},
        {0,8,4,0,2,8,0,0x3e800000,0,0,0x3f000000},
        {0,8,4,9,0,2,0,0x3e800000,0,0,0x3f000000}
    };
    const std::uint16_t controls[] = {0x007f, 0x027f, 0x037f};
    for (const auto control : controls) {
        __asm fldcw control
        for (unsigned axis = 0; axis < 16; ++axis) {
            for (const auto& test : cases) {
                for (unsigned a = 0; a < 11; ++a)
                    for (unsigned i = 0; i < 16; ++i) arrays[a][i] = 0xa5000000 + a * 16 + i;
                const auto mapped = (axis * 7) & 15;
                input_axis_indices_00f5d4a8[axis] = mapped;
                input_maximum_00f5d2d0[axis] = test.maximum;
                input_raw_centers_00f5d460[mapped] = test.raw;
                input_minimum_00f5d210[axis] = test.minimum;
                input_center_00f5d290[axis] = test.center;
                input_low_limit_00f5d250[axis] = test.low;
                input_high_limit_00f5d310[axis] = test.high;
                input_quadratic_00f5d354[axis] = test.quadratic;
                input_linear_00f5d394[axis] = test.linear;
                input_constant_00f5d3d4[axis] = test.constant;
                input_curve_mask_00f5d350 = test.mode << axis;
                const auto mask = input_curve_mask_00f5d350;
                std::uint32_t before[11][16];
                for (unsigned a = 0; a < 11; ++a)
                    for (unsigned i = 0; i < 16; ++i) before[a][i] = arrays[a][i];
                input_update_axis_005d04d0(axis);
                // PC24 rounds 2/10 to the stored threshold before the native comparison.
                const auto expected_sample = control == 0x007f && &test == cases + 7 ? 0x3f000000u : test.expected;
                for (unsigned a = 0; a < 11; ++a)
                    for (unsigned i = 0; i < 16; ++i) {
                        const auto expected = a == 10 && i == axis ? expected_sample : before[a][i];
                        if (arrays[a][i] != expected) {
                            if (matches) std::fprintf(stderr, "Axis case %u/%u/%u: array %u slot %u got %08x expected %08x\n",
                                static_cast<unsigned>(control), axis, static_cast<unsigned>(&test - cases), a, i, arrays[a][i], expected);
                            matches = false;
                        }
                    }
                if (input_curve_mask_00f5d350 != mask) matches = false;
            }
        }
    }
    for (unsigned a = 0; a < 11; ++a)
        for (unsigned i = 0; i < 16; ++i) arrays[a][i] = saved[a][i];
    input_curve_mask_00f5d350 = saved_mask;
    __asm frstor saved_fpu
    return matches;
}

}
