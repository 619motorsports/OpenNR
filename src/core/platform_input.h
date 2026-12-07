#pragma once
#include "../platform/msvc_alias.h"

#include "platform_lifecycle.h"
#include "platform_input_format.h"
#include "task_clock.h"

namespace nr2003::core {

extern volatile std::uint32_t input_count_00f5d208;
extern volatile std::uint32_t input_mask_00f5d20c;
extern volatile std::uint32_t input_minimum_00f5d210[16];
extern volatile std::uint32_t input_low_limit_00f5d250[16];
extern volatile std::uint32_t input_center_00f5d290[16];
extern volatile std::uint32_t input_maximum_00f5d2d0[16];
extern volatile std::uint32_t input_high_limit_00f5d310[16];
extern volatile std::uint32_t input_curve_mask_00f5d350;
extern volatile std::uint32_t input_quadratic_00f5d354[16];
extern volatile std::uint32_t input_linear_00f5d394[16];
extern volatile std::uint32_t input_constant_00f5d3d4[16];
extern volatile std::uint32_t input_samples_00f5d418[16];
extern volatile std::uint32_t input_sample_tick_00f5d458;
extern volatile std::uint32_t input_raw_centers_00f5d460[16];
extern volatile std::uint32_t input_previous_buttons_00f5d4a0;
extern volatile std::uint32_t input_start_tick_00f5d4a4;
extern volatile std::uint32_t input_axis_indices_00f5d4a8[16];
extern volatile std::uint32_t input_buttons_00f5d4e8;
extern volatile std::uint32_t input_button_changes_00f5d4ec;
extern TaskClockDevice input_device_00f5d500;
extern volatile std::uint8_t input_direct_mode_00f5e844;
extern volatile std::uint8_t input_initialized_00f5e845;
extern volatile std::uint8_t input_nt_driver_00f5e846;
extern void* volatile input_direct_interface_00f5e848;

struct PlatformInputContext {
    std::uint8_t storage[0x133c];
    PlatformInputContext* __thiscall initialize_005d2320();
    void __thiscall dispose_005d2350();
    void __thiscall prepare_005d24a0();
    void __thiscall release_005d2520();
    void __thiscall query_axes_005d2560(std::uint32_t*, std::uint32_t);
    void __thiscall refresh_005d2670(std::uint32_t);
    std::uint32_t __thiscall add_device_005d2450(void*);
    std::uint32_t __thiscall query_buttons_005d2600(std::uint32_t);
    void __thiscall stop_effects_005d23f0();
    void __thiscall play_effects_005d2420();
};
extern PlatformInputContext input_context_00f5d508;
struct PlatformInputDevice {
    std::uint8_t storage[0x262];
    void __thiscall calibrate_005d27b0(std::uint32_t*, std::uint32_t*);
    void __thiscall begin_poll_005d2920(std::uint32_t*);
    void __thiscall release_005d29e0();
    std::uint32_t __thiscall initialize_005d2710(void*);
    void __thiscall poll_005d2a20(std::uint32_t);
    void __thiscall read_axes_005d2a80(std::uint32_t*, std::uint32_t);
    std::uint32_t __thiscall read_buttons_005d2ae0(std::uint32_t);
    void __thiscall stop_effects_005d2e10();
    void __thiscall play_effects_005d2e70();
};
NR_ASSERT_LAYOUT_32((sizeof(PlatformInputDevice) == 0x262), "");
NR_ASSERT_LAYOUT_32((sizeof(PlatformInputContext) == 4 + 8 * sizeof(PlatformInputDevice) + 8 + 2 * 16), "");
NR_ASSERT_LAYOUT_32((sizeof(PlatformInputContext) == 0x133c), "");
extern void* const input_context_table_006f85c8[];
extern void* const input_device_table_006f85cc[];
PlatformInputContext* __fastcall delete_input_context_005d3140(PlatformInputContext*, void*, std::uint8_t);
PlatformInputDevice* __fastcall delete_input_device_005d3120(PlatformInputDevice*, void*, std::uint8_t);
PlatformInputContext* __cdecl initialize_input_context_005d1b70();
void __cdecl dispose_input_context_005d1b90();
std::int32_t __cdecl register_input_context_exit_005d1b80();
std::int32_t __cdecl start_input_context_005d1b60();
#if !defined(NR2003_SERVER_FOREGROUND)
void __cdecl set_focused_input_condition_005d08a0(std::int32_t, float, float, float);
void __cdecl set_focused_input_constant_force_005d08d0(std::int32_t, float);
void __cdecl stop_focused_input_effects_005d0910();
#endif
void __cdecl set_direct_input_condition_005d2210(std::int32_t, float, float, float);
void __cdecl set_direct_input_constant_force_005d2260(std::int32_t, float);
void __cdecl input_stop_effects_005d22e0();
void __cdecl input_play_effects_005d2300();
extern const GUID input_device_iid_006fb700;
std::uint32_t __cdecl configure_input_device_005d1db0(void*);
BOOL __stdcall input_enumeration_005d1cf0(const void*, void*);
BOOL __stdcall input_axis_enumeration_005d2870(const void*, void*);
void check_platform_input_devices();
void check_platform_input_buttons();
extern const std::uint32_t input_span_threshold_006e9824;
extern const double input_calibration_margin_006f85a0;
void __cdecl input_update_axis_005d04d0(std::int32_t);
bool check_platform_input_samples();
bool check_platform_input_calibration();
void __cdecl input_calibrate_axis_005d0a40(std::int32_t);
void __cdecl input_update_calibration_extrema_005d0cd0();
void __cdecl input_capture_centers_005d0d60();
float __cdecl input_axis_calibrated_005d0750(std::int32_t);
bool __cdecl input_axis_is_unipolar_005d0770(std::int32_t);
std::int32_t __cdecl input_axis_raw_005d07a0(std::int32_t);
std::int32_t __cdecl input_axis_min_005d07c0(std::int32_t);
std::int32_t __cdecl input_axis_max_005d07e0(std::int32_t);
std::int32_t __cdecl input_axis_center_005d0800(std::int32_t);
std::uint32_t __cdecl input_query_buttons_005d20a0();
void __cdecl input_query_axes_005d1ff0(std::uint32_t*, std::uint32_t);
void __cdecl input_reset_005d0690();

}
