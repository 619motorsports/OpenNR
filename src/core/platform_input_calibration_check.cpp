#include "platform_input.h"
#include <cstdio>

namespace nr2003::core {

bool check_platform_input_calibration() {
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
        std::uint32_t minimum, maximum, center, raw, low, high, quadratic, linear, constant, mode, sample;
    };
    const Case cases[] = {
        {0,4,2,0,0,4,0,0x3f000000,0xbf800000,0,0xbf800000},
        {0,4,2,2,0,4,0,0x3f000000,0xbf800000,0,0},
        {0,4,2,4,0,4,0,0x3f000000,0xbf800000,0,0x3f800000},
        {0,0,0,0,0,0,0,0,0,0,0},
        {0,8,2,2,2,8,0,0x3e2aaaab,0xbeaaaaab,1,0},
        {0,8,6,0,0,6,0,0x3e2aaaab,0x80000000,1,0x3f800000},
        {4,0,2,2,4,0,0,0x41000000,0xc1800000,0,0},
        {0xfffffffc,0,0xfffffffe,0,0xfffffffd,0,0xbe2aaaab,0x3e2aaaab,0x3f800000,0,0x3f800000},
        {0,4,2,0xffffffff,0,4,0,0x3f000000,0xbf800000,0,0}
    };
    bool matches = true;
    const std::uint16_t controls[] = {0x007f,0x027f,0x037f};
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
                input_curve_mask_00f5d350 = 0xa5a5a5a5;
                std::uint32_t before[11][16];
                for (unsigned a = 0; a < 11; ++a)
                    for (unsigned i = 0; i < 16; ++i) before[a][i] = arrays[a][i];
                const std::uint32_t output[] = {test.low,test.high,test.quadratic,test.linear,test.constant,test.sample};
                input_calibrate_axis_005d0a40(axis);
                for (unsigned a = 0; a < 11; ++a) {
                    for (unsigned i = 0; i < 16; ++i) {
                        const auto expected = a >= 5 && i == axis ? output[a - 5] : before[a][i];
                        if (arrays[a][i] != expected) {
                            if (matches) std::fprintf(stderr, "Calibration %u/%u/%u array %u slot %u got %08x expected %08x\n",
                                static_cast<unsigned>(control),axis,static_cast<unsigned>(&test - cases),a,i,arrays[a][i],expected);
                            matches = false;
                        }
                    }
                }
                const auto bit = 1u << axis;
                const auto expected_mask = test.mode ? 0xa5a5a5a5 | bit : 0xa5a5a5a5 & ~bit;
                if (input_curve_mask_00f5d350 != expected_mask) matches = false;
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
