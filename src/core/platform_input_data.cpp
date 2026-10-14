#include "platform_input.h"

namespace nr2003::core {

// Original zero/BSS owners. The initializer proves sixteen DWORDs in each array.
volatile std::uint32_t input_count_00f5d208{};
volatile std::uint32_t input_mask_00f5d20c{};
volatile std::uint32_t input_minimum_00f5d210[16]{};
volatile std::uint32_t input_low_limit_00f5d250[16]{};
volatile std::uint32_t input_center_00f5d290[16]{};
volatile std::uint32_t input_maximum_00f5d2d0[16]{};
volatile std::uint32_t input_high_limit_00f5d310[16]{};
volatile std::uint32_t input_curve_mask_00f5d350{};
volatile std::uint32_t input_quadratic_00f5d354[16]{};
volatile std::uint32_t input_linear_00f5d394[16]{};
volatile std::uint32_t input_constant_00f5d3d4[16]{};
volatile std::uint32_t input_samples_00f5d418[16]{};
volatile std::uint32_t input_sample_tick_00f5d458{};
volatile std::uint32_t input_raw_centers_00f5d460[16]{};
volatile std::uint32_t input_previous_buttons_00f5d4a0{};
volatile std::uint32_t input_start_tick_00f5d4a4{};
volatile std::uint32_t input_axis_indices_00f5d4a8[16]{};
volatile std::uint32_t input_buttons_00f5d4e8{};
volatile std::uint32_t input_button_changes_00f5d4ec{};
TaskClockDevice input_device_00f5d500{};
volatile std::uint8_t input_direct_mode_00f5e844{};
volatile std::uint8_t input_initialized_00f5e845{};
volatile std::uint8_t input_nt_driver_00f5e846{};
void* volatile input_direct_interface_00f5e848{};

}
