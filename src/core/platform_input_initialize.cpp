#include "platform_input.h"

namespace nr2003::core {

// NR2003.exe 005D0950, 227 bytes. Clear each source slot before compacting available axes.
void __cdecl platform_initialize_005d0950() {
    for (unsigned i = 0; i < 16; ++i) input_raw_centers_00f5d460[i] = 0xffffffffu;
    input_count_00f5d208 = 0;
    input_mask_00f5d20c = 0;
    std::uint32_t mask = 0;
    input_query_axes_005d1ff0(const_cast<std::uint32_t*>(input_raw_centers_00f5d460), 0xffff);
    std::uint32_t count = 0;
    for (unsigned index = 0; index < 16; ++index) {
        const auto center = input_raw_centers_00f5d460[index];
        input_minimum_00f5d210[index] = 0;
        input_low_limit_00f5d250[index] = 0;
        input_center_00f5d290[index] = 0;
        input_maximum_00f5d2d0[index] = 0;
        input_high_limit_00f5d310[index] = 0;
        input_quadratic_00f5d354[index] = 0;
        input_linear_00f5d394[index] = 0;
        input_constant_00f5d3d4[index] = 0;
        input_samples_00f5d418[index] = 0;
        if (center != 0xffffffffu) {
            input_center_00f5d290[count] = center;
            input_axis_indices_00f5d4a8[count] = index;
            mask |= 1u << index;
            input_minimum_00f5d210[count] = center - 1;
            input_maximum_00f5d2d0[count] = input_center_00f5d290[count] + 1;
            input_calibrate_axis_005d0a40(static_cast<std::int32_t>(count));
            ++count;
        }
    }
    input_count_00f5d208 = count;
    input_mask_00f5d20c = mask;
    input_curve_mask_00f5d350 = 0;
    input_reset_005d0690();
}

// NR2003.exe 005D0690, 48 bytes.
void __cdecl input_reset_005d0690() {
    if (platform_active_00f5d4f0 != 0) {
        input_sample_tick_00f5d458 = 0;
        input_start_tick_00f5d4a4 = input_query_buttons_005d20a0();
        input_buttons_00f5d4e8 = 0;
        input_button_changes_00f5d4ec = 0;
        input_previous_buttons_00f5d4a0 = 0;
    }
}

}
