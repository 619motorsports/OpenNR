#include "../platform/msvc_alias.h"
#include "platform_input.h"
#include "application.h"
#include "profile_series.h"
#include "network/socket_startup.h"
#include <mmsystem.h>
#include "task_clock_math.h"
#include "physics/track_coordinates.h"
#include "physics/track_edges.h"
#include "physics/track_initialization.h"
#include "../menus/audio_backend_two.h"
#include <cstring>

#ifdef interface
#undef interface
#endif

// === src/core/platform_input_initialize.cpp ===
namespace nr2003::core {

// NR2003.exe 005D0950, 227 bytes. Clear each source slot before compacting available axes.
void __cdecl platform_initialize_005d0950() {
    for (unsigned i = 0; i < 16; ++i) input_raw_centers_00f5d460[i] = 0xffffffffu;
    input_count_00f5d208 = 0;
    input_mask_00f5d20c = 0;
    std::uint32_t mask = 0;
    if (input_direct_mode_00f5e844 != 0) {
        // Invalidate the per-tick DirectInput cache (+0x1318) so calibration always reads
        // fresh live hardware positions rather than a stale earlier-in-tick snapshot.
        *reinterpret_cast<volatile std::uint32_t*>(
            reinterpret_cast<std::uintptr_t>(&input_context_00f5d508) + 0x1318) = 0xffffffffu;
    }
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
            if (input_direct_mode_00f5e844 != 0 && center >= 0x3e8u && center <= 0x61a8u) {
                // DirectInput axes are configured to [0x3e8, 0x61a8] in 005D1DB0; seed that
                // hardware span so uncalibrated wheels/pedals produce live samples immediately
                // while still allowing controls.cfg or joystick.win calibration to refine it.
                input_minimum_00f5d210[count] = 0x3e8u;
                input_maximum_00f5d2d0[count] = 0x61a8u;
            } else {
                input_minimum_00f5d210[count] = center - 1;
                input_maximum_00f5d2d0[count] = input_center_00f5d290[count] + 1;
            }
            input_calibrate_axis_005d0a40(static_cast<std::int32_t>(count));
            ++count;
        }
    }
    input_count_00f5d208 = count;
    input_mask_00f5d20c = mask;
    // Stock 005D0A26: clear curve mask after the initialization loop.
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

// === src/core/platform_input_query.cpp ===
namespace nr2003::core {

// NR2003.exe 005D1FF0, 174 bytes. Preserve the partially initialized legacy driver request.
void __cdecl input_query_axes_005d1ff0(std::uint32_t* centers, std::uint32_t mask) {
    if (input_direct_mode_00f5e844 != 0) {
        input_context_00f5d508.query_axes_005d2560(centers, mask);
        return;
    }
    std::uint32_t bytes;
    if (input_nt_driver_00f5e846 != 0) {
        auto* output = centers;
        auto input = mask;
        input_device_00f5d500.ioctl_006c38d8(0x80002004, &input, 4, &output, 4, &bytes);
        return;
    }
    std::uint32_t request[27];
    request[4] = 1;
    request[5] = mask;
    request[7] = reinterpret_cast<std::uintptr_t>(centers);
    if (!input_device_00f5d500.ioctl_006c38d8(1, request, 0x6c, request, 0x6c, &bytes))
        input_device_00f5d500.close_006c38e4();
}

}

// === src/core/platform_input_option.cpp ===
extern "C" __declspec(dllimport) HRESULT __stdcall DirectInputCreateA(HINSTANCE, DWORD, void**, void*);

namespace nr2003::core {

// NR2003.exe 005D1BA0, 325 bytes. Retain the original partial requests and success-flag writes.
void __cdecl platform_option_005d1ba0(std::uint8_t direct) {
    input_direct_mode_00f5e844 = direct;
    if (direct == 0) {
        file_change_directory_005cfd14(file_home_directory_005cfd1a());
        if (windows_version_005cfeb2() == 1) {
            if (!input_device_00f5d500.open_006c38de("\\\\.\\vjoy.vxd")) {
                input_initialized_00f5e845 = 1;
                return;
            }
            input_nt_driver_00f5e846 = 0;
        } else {
            if (!input_device_00f5d500.open_006c38de("\\\\.\\PAPYJOY")) {
                input_initialized_00f5e845 = 1;
                return;
            }
            input_nt_driver_00f5e846 = 1;
        }
        std::uint32_t centers[16];
        input_query_axes_005d1ff0(centers, 1);
        if (centers[0] == 0xffffffffu) {
            std::uint32_t bytes;
            if (input_nt_driver_00f5e846 != 0) {
                std::uint32_t output;
                std::uint32_t input = 0x209;
                input_device_00f5d500.ioctl_006c38d8(0x8000200c, &input, 4, &output, 4, &bytes);
            } else {
                std::uint32_t request[27];
                request[4] = 3;
                request[5] = 0x209;
                input_device_00f5d500.ioctl_006c38d8(1, request, 0x6c, request, 0x6c, &bytes);
            }
        }
    } else {
        if (*reinterpret_cast<const volatile std::uint32_t*>(input_context_00f5d508.storage) == 0u) {
            input_context_00f5d508.initialize_005d2320();
        }
        if (DirectInputCreateA(application_instance_005f50c0(), 0x700,
                const_cast<void**>(&input_direct_interface_00f5e848), nullptr) != 0) {
            input_initialized_00f5e845 = 1;
            return;
        }
        auto* const interface = input_direct_interface_00f5e848;
        auto* const table = *static_cast<void***>(interface);
        using Enumerate = HRESULT (__stdcall*)(void*, DWORD, BOOL (__stdcall*)(const void*, void*), void*, DWORD);
        if (reinterpret_cast<Enumerate>(table[4])(interface, 4, input_enumeration_005d1cf0, nullptr, 1) == 0) {
            input_context_00f5d508.prepare_005d24a0();
            input_initialized_00f5e845 = 1;
            return;
        }
    }
    input_initialized_00f5e845 = 1;
}

// NR2003.exe 005D1FA0, 69 bytes.
void __cdecl platform_shutdown_005d1fa0() {
    if (input_direct_mode_00f5e844 == 0) input_device_00f5d500.close_006c38e4();
    else {
        input_context_00f5d508.release_005d2520();
        auto* const interface = input_direct_interface_00f5e848;
        if (interface) {
            auto* const table = *static_cast<void***>(interface);
            using Release = ULONG (__stdcall*)(void*);
            reinterpret_cast<Release>(table[2])(interface);
            input_direct_interface_00f5e848 = nullptr;
            input_initialized_00f5e845 = 0;
            return;
        }
    }
    input_initialized_00f5e845 = 0;
}

}

// === src/core/platform_input_context.cpp ===
namespace nr2003::core {

// NR2003.exe 005D24A0, 124 bytes. Each native device call can change the unsigned loop bound.
void __thiscall PlatformInputContext::prepare_005d24a0() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto* const count = reinterpret_cast<const volatile std::uint32_t*>(base + 0x1314);
    std::uint32_t first = 0, second = 0;
    std::uint32_t index = 0;
    auto device = base + 4;
    auto limit = *count;
    while (index < limit) {
        reinterpret_cast<PlatformInputDevice*>(device)->calibrate_005d27b0(&first, &second);
        limit = *count;
        ++index;
        device += 0x262;
    }
    limit = *count;
    index = 0;
    device = base + 4;
    while (index < limit) {
        reinterpret_cast<PlatformInputDevice*>(device)->begin_poll_005d2920(&second);
        limit = *count;
        ++index;
        device += 0x262;
    }
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x1318) = 0xffffffffu;
}

// NR2003.exe 005D2520, 58 bytes.
void __thiscall PlatformInputContext::release_005d2520() {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    auto* const count = reinterpret_cast<volatile std::uint32_t*>(base + 0x1314);
    std::uint32_t index = 0;
    auto device = base + 4;
    auto limit = *count;
    while (index < limit) {
        reinterpret_cast<PlatformInputDevice*>(device)->release_005d29e0();
        limit = *count;
        ++index;
        device += 0x262;
    }
    *count = 0;
}

}

// === src/core/platform_input_context_query.cpp ===
namespace nr2003::core {
namespace {
volatile std::uint32_t& word(std::uintptr_t base, unsigned offset) { return *reinterpret_cast<volatile std::uint32_t*>(base + offset); }
}

// NR2003.exe 005D2450, 73 bytes. The receiver count is read again after the device initializer.
std::uint32_t __thiscall PlatformInputContext::add_device_005d2450(void* interface) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    const auto count = word(base, 0x1314);
    if (count >= 8) return 0;
    auto* const device = reinterpret_cast<PlatformInputDevice*>(base + count * 0x262 + 4);
    if (device->initialize_005d2710(interface) != 1) return 0;
    word(base, 0x1314) = word(base, 0x1314) + 1;
    return 1;
}

// NR2003.exe 005D2670, 132 bytes. Failed legacy joystick queries do not change the tick-cache update.
void __thiscall PlatformInputContext::refresh_005d2670(std::uint32_t mask) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    const auto tick = static_cast<std::uint32_t>(nr2003::network::interrupt_count_005f7cd0());
    if (tick != 0 && tick == word(base, 0x1318)) return;
    auto count = word(base, 0x1314);
    std::uint32_t index = 0;
    auto device = base + 4;
    while (index < count) {
        reinterpret_cast<PlatformInputDevice*>(device)->poll_005d2a20(mask);
        count = word(base, 0x1314);
        ++index;
        device += 0x262;
    }
    if (count == 0 && windows_version_005cfeb2() >= 3) {
        joyGetPos(0, reinterpret_cast<JOYINFO*>(base + 0x131c));
        joyGetPos(1, reinterpret_cast<JOYINFO*>(base + 0x132c));
    }
    word(base, 0x1318) = tick;
}

// NR2003.exe 005D2560, 149 bytes. The legacy no-device fallback writes four outputs regardless of the requested mask.
void __thiscall PlatformInputContext::query_axes_005d2560(std::uint32_t* output, std::uint32_t mask) {
    const auto base = reinterpret_cast<std::uintptr_t>(this);
    refresh_005d2670(mask);
    for (unsigned index = 0; index < 32; ++index)
        if (mask & (1u << index)) *reinterpret_cast<volatile std::uint32_t*>(output + index) = 0xffffffffu;
    auto count = word(base, 0x1314);
    std::uint32_t index = 0;
    auto device = base + 4;
    while (index < count) {
        reinterpret_cast<PlatformInputDevice*>(device)->read_axes_005d2a80(output, mask);
        count = word(base, 0x1314);
        ++index;
        device += 0x262;
    }
    if (count == 0 && windows_version_005cfeb2() >= 3) {
        const auto first = word(base, 0x131c);
        const auto second = word(base, 0x1320);
        const auto third = word(base, 0x132c);
        *reinterpret_cast<volatile std::uint32_t*>(output) = first;
        const auto fourth = word(base, 0x1330);
        *reinterpret_cast<volatile std::uint32_t*>(output + 1) = second;
        *reinterpret_cast<volatile std::uint32_t*>(output + 2) = third;
        *reinterpret_cast<volatile std::uint32_t*>(output + 3) = fourth;
    }
}

}

// === src/core/platform_input_enumeration_data.cpp ===
namespace nr2003::core {
const GUID input_device_iid_006fb700 = {0x5944e682, 0xc92e, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0, 0}};
}

// === src/core/platform_input_sample_data.cpp ===
namespace nr2003::core {
const std::uint32_t input_span_threshold_006e9824 = 0x3e4ccccd;
}

// === src/core/platform_input_calibration.cpp ===
namespace nr2003::core {
using nr::physics::track_edge_constant_006ea668;
using nr::physics::track_one_006e97d8;
using nr::physics::track_constant_006ea4b0;
using nr::physics::track_zero_006ea454;

// NR2003.exe 005D0A40, 649 bytes. Fit quadratic calibration curve or fall back to linear.
void __cdecl input_calibrate_axis_005d0a40(std::int32_t axis) {
    auto load_f64 = [](const void* p) -> double {
        double v = 0.0;
        std::memcpy(&v, p, sizeof(v));
        return v;
    };
    auto store_f32_bits = [](float v) -> std::uint32_t {
        std::uint32_t bits = 0;
        std::memcpy(&bits, &v, sizeof(bits));
        return bits;
    };

    const double half_bias = load_f64(track_edge_constant_006ea668);
    const double min_slope = load_f64(track_constant_006ea4b0);
    const std::int32_t min_val = input_minimum_00f5d210[axis];
    const std::int32_t max_val = input_maximum_00f5d2d0[axis];
    const std::int32_t low = static_cast<std::int32_t>(
        static_cast<double>(max_val - min_val) * input_calibration_margin_006f85a0 +
        static_cast<double>(min_val) + half_bias);
    input_low_limit_00f5d250[axis] = low;

    double low_d = static_cast<double>(low);
    const std::int32_t center_val = input_center_00f5d290[axis];
    const double center_d = static_cast<double>(center_val);
    const std::int32_t max_val2 = input_maximum_00f5d2d0[axis];
    const std::int32_t min_val2 = input_minimum_00f5d210[axis];
    const std::int32_t high = static_cast<std::int32_t>(
        (static_cast<double>(max_val2) + half_bias) -
        static_cast<double>(max_val2 - min_val2) * input_calibration_margin_006f85a0);
    input_high_limit_00f5d310[axis] = high;

    float high_f = static_cast<float>(high);
    const float d_hc = static_cast<float>(center_d - static_cast<double>(high));
    const float d_cl = static_cast<float>(center_d - low_d);

    double denom = (low_d - static_cast<double>(high_f)) *
                   static_cast<double>(d_cl) *
                   static_cast<double>(d_hc);
    if (denom < static_cast<double>(track_one_006e97d8)) {
        denom = static_cast<double>(track_one_006e97d8);
    }
    const double inv_denom = static_cast<double>(track_one_006e97d8) / denom;

    const float quad = static_cast<float>(
        ((center_d + center_d) - low_d - static_cast<double>(high_f)) * inv_denom);
    input_quadratic_00f5d354[axis] = store_f32_bits(quad);

    const double high_sq = static_cast<double>(high_f) * static_cast<double>(high_f);
    const double low_sq = low_d * low_d;
    const double center_sq = center_d * center_d;
    const float lin = static_cast<float>(
        ((low_sq + high_sq) - (center_sq + center_sq)) * inv_denom);
    input_linear_00f5d394[axis] = store_f32_bits(lin);

    const float cnst = static_cast<float>(
        (((static_cast<double>(high_f) + low_d) * center_d) - low_sq - high_sq) *
        inv_denom * center_d);
    input_constant_00f5d3d4[axis] = store_f32_bits(cnst);

    const double deriv_low = 2.0 * static_cast<double>(quad) * low_d + static_cast<double>(lin);
    const double deriv_high = 2.0 * static_cast<double>(quad) * static_cast<double>(high_f) + static_cast<double>(lin);
    const std::uint32_t bit = 1u << (static_cast<std::uint32_t>(axis) & 31u);

    if (!(deriv_low < min_slope) && !(deriv_high < min_slope)) {
        input_curve_mask_00f5d350 &= ~bit;
        input_update_axis_005d04d0(axis);
        return;
    }

    input_curve_mask_00f5d350 |= bit;
    const std::int32_t cur_center = input_center_00f5d290[axis];
    if (static_cast<double>(d_hc) * static_cast<double>(d_hc) >
        static_cast<double>(d_cl) * static_cast<double>(d_cl)) {
        const std::int32_t new_low = static_cast<std::int32_t>(
            static_cast<double>(input_maximum_00f5d2d0[axis] - cur_center) *
                input_calibration_margin_006f85a0 +
            static_cast<double>(cur_center) + half_bias);
        input_low_limit_00f5d250[axis] = new_low;
        low_d = static_cast<double>(new_low);
    } else {
        const std::int32_t new_high = static_cast<std::int32_t>(
            (static_cast<double>(cur_center) + half_bias) -
            static_cast<double>(cur_center - input_minimum_00f5d210[axis]) *
                input_calibration_margin_006f85a0);
        input_high_limit_00f5d310[axis] = new_high;
        high_f = static_cast<float>(new_high);
    }

    const double slope =
        static_cast<double>(high_f) > low_d
            ? static_cast<double>(track_one_006e97d8) / (static_cast<double>(high_f) - low_d)
            : static_cast<double>(track_zero_006ea454);
    input_quadratic_00f5d354[axis] = 0u;
    input_linear_00f5d394[axis] = store_f32_bits(static_cast<float>(slope));
    input_constant_00f5d3d4[axis] = store_f32_bits(static_cast<float>(-(slope * low_d)));
    input_update_axis_005d04d0(axis);
}

// NR2003.exe 005D0CD0..005D0D50: expand live calibration min/max extrema for each axis.
void __cdecl input_update_calibration_extrema_005d0cd0() {
    if (!platform_active_00f5d4f0) return;
    for (std::int32_t axis = 0; axis < static_cast<std::int32_t>(input_count_00f5d208); ++axis) {
        const auto mapped = input_axis_indices_00f5d4a8[axis];
        const auto sample = static_cast<std::int32_t>(input_raw_centers_00f5d460[mapped]);
        if (sample == -1) {
            input_mask_00f5d20c &= ~(1u << (mapped & 31u));
        } else {
            if (sample < static_cast<std::int32_t>(input_minimum_00f5d210[axis])) {
                input_minimum_00f5d210[axis] = static_cast<std::uint32_t>(sample);
                input_calibrate_axis_005d0a40(axis);
            }
            if (sample > static_cast<std::int32_t>(input_maximum_00f5d2d0[axis])) {
                input_maximum_00f5d2d0[axis] = static_cast<std::uint32_t>(sample);
                input_calibrate_axis_005d0a40(axis);
            }
        }
    }
}

// NR2003.exe 005D0D60..005D0D9E: capture current raw axis positions as calibration centers.
void __cdecl input_capture_centers_005d0d60() {
    if (!platform_active_00f5d4f0) return;
    for (std::int32_t axis = 0; axis < static_cast<std::int32_t>(input_count_00f5d208) && axis < 16; ++axis) {
        const auto mapped = input_axis_indices_00f5d4a8[axis];
        if (mapped < 16u)
            input_center_00f5d290[axis] = input_raw_centers_00f5d460[mapped];
        input_calibrate_axis_005d0a40(axis);
    }
}

// NR2003.exe 005D0750..005D076B: read calibrated normalized float axis value from 00F5D418.
float __cdecl input_axis_calibrated_005d0750(std::int32_t axis) {
    if (!platform_active_00f5d4f0 || axis < 0 || axis >= 16) return 0.0f;
    const std::uint32_t bits = input_samples_00f5d418[axis];
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

// NR2003.exe 005D0770..005D0790: true if axis uses unipolar [0..1] curve (bit in 00F5D350).
bool __cdecl input_axis_is_unipolar_005d0770(std::int32_t axis) {
    if (!platform_active_00f5d4f0) return false;
    return (input_curve_mask_00f5d350 & (1u << (static_cast<std::uint32_t>(axis) & 31u))) != 0u;
}

// NR2003.exe 005D07A0..005D07BE: read raw integer axis sample via 00F5D4A8 -> 00F5D460.
std::int32_t __cdecl input_axis_raw_005d07a0(std::int32_t axis) {
    if (!platform_active_00f5d4f0 || axis < 0 || axis >= 16) return 0;
    const auto mapped = input_axis_indices_00f5d4a8[axis];
    if (mapped >= 16u) return 0;
    return static_cast<std::int32_t>(input_raw_centers_00f5d460[mapped]);
}

// NR2003.exe 005D07C0..005D07DA: read calibrated minimum raw value from 00F5D210.
std::int32_t __cdecl input_axis_min_005d07c0(std::int32_t axis) {
    if (!platform_active_00f5d4f0 || axis < 0 || axis >= 16) return 1;
    return static_cast<std::int32_t>(input_minimum_00f5d210[axis]);
}

// NR2003.exe 005D07E0..005D07FA: read calibrated maximum raw value from 00F5D2D0.
std::int32_t __cdecl input_axis_max_005d07e0(std::int32_t axis) {
    if (!platform_active_00f5d4f0 || axis < 0 || axis >= 16) return 3;
    return static_cast<std::int32_t>(input_maximum_00f5d2d0[axis]);
}

// NR2003.exe 005D0800..005D081A: read calibrated center raw value from 00F5D290.
std::int32_t __cdecl input_axis_center_005d0800(std::int32_t axis) {
    if (!platform_active_00f5d4f0 || axis < 0 || axis >= 16) return 2;
    return static_cast<std::int32_t>(input_center_00f5d290[axis]);
}

}

// === src/core/platform_input_calibration_data.cpp ===
namespace nr2003::core {
const double input_calibration_margin_006f85a0 = 0.02;
}

// === src/core/platform_input_delete.cpp ===
namespace nr2003::core {

// NR2003.exe 005D3120, 32 bytes. EDX is unused by the original thiscall entry.
PlatformInputDevice* __fastcall delete_input_device_005d3120(PlatformInputDevice* device, void*, std::uint8_t flags) {
    *reinterpret_cast<void* const* volatile*>(device->storage) = input_device_table_006f85cc;
    if (flags & 1) menus::delete_no_track_object_00401cf0(device);
    return device;
}

// NR2003.exe 005D3140, 30 bytes.
PlatformInputContext* __fastcall delete_input_context_005d3140(PlatformInputContext* context, void*, std::uint8_t flags) {
    context->dispose_005d2350();
    if (flags & 1) menus::delete_no_track_object_00401cf0(context);
    return context;
}

}

// === src/core/platform_input_tables.cpp ===
namespace nr2003::core {

void* const input_context_table_006f85c8[1] = {
    reinterpret_cast<void*>(delete_input_context_005d3140)
};
void* const input_device_table_006f85cc[1] = {
    reinterpret_cast<void*>(delete_input_device_005d3120)
};
NR_ASSERT_LAYOUT_32((sizeof(input_context_table_006f85c8) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(input_device_table_006f85cc) == 4), "");

}

// === src/core/platform_input_button_query.cpp ===
namespace nr2003::core {

// NR2003.exe 005D20A0, 140 bytes. Both drivers receive the original partially initialized request storage.
std::uint32_t __cdecl input_query_buttons_005d20a0() {
    if (input_direct_mode_00f5e844 != 0) return input_context_00f5d508.query_buttons_005d2600(0xffffffffu);
    std::uint32_t bytes;
    if (input_nt_driver_00f5e846 != 0) {
        std::uint32_t input, output;
        input_device_00f5d500.ioctl_006c38d8(0x80002008, &input, 4, &output, 4, &bytes);
        return output;
    }
    std::uint32_t request[27];
    request[4] = 2;
    if (!input_device_00f5d500.ioctl_006c38d8(1, request, 0x6c, request, 0x6c, &bytes))
        input_device_00f5d500.close_006c38e4();
    return request[7];
}

}
