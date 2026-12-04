#include "lap_time_menu.h"
#include "layout_text_methods.h"
#include "audio_backend_dispatch.h"
#include "../core/crt_formatted_output.h"
#include "../core/game_server_session_advance.h"
#include "../physics/track_initialization.h"
#include <cstring>

namespace nr2003::menus {

namespace {

inline double read_double(const void* ptr) {
    return *reinterpret_cast<const double*>(ptr);
}

} // namespace

// Main 00434CF0..00434EC8.
std::uint32_t __cdecl format_lap_duration_00434cf0(
    std::uint16_t* output, std::int32_t capacity, double seconds, std::int32_t precision) {
    if (capacity < 12) {
        if (output != nullptr) *output = 0;
        return 0;
    }
    if (output == nullptr) return 0;

    std::uint16_t* cursor = output;
    if (seconds < read_double(nr::physics::track_constant_006ea4b0)) {
        *cursor++ = static_cast<std::uint16_t>('-');
        seconds = -seconds;
    }

    switch (precision) {
        case 0:
            break;
        case 1:
            seconds += read_double(lap_time_view_006ee6a0);
            break;
        case 2:
            seconds += read_double(lap_time_view_006ee6a8);
            break;
        default:
            seconds += read_double(lap_time_view_006ee6b0);
            break;
    }

    const std::int32_t hours = static_cast<std::int32_t>(seconds * core::session_advance_time_scale_006ee698);
    seconds -= static_cast<double>(hours * 3600);
    const std::int32_t minutes = static_cast<std::int32_t>(seconds * read_double(lap_time_view_006ee690));
    seconds -= static_cast<double>(minutes * 60);
    const std::int32_t whole_seconds = static_cast<std::int32_t>(seconds);
    double millis_scale = 0.0;
    std::memcpy(&millis_scale, &audio_volume_scale_006ee688, sizeof(millis_scale));
    const std::int32_t millis = static_cast<std::int32_t>(
        (seconds - static_cast<double>(whole_seconds)) * millis_scale);

    if (hours > 9 || hours < 0) {
        core::format_wide_006c5990(cursor, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725db8),
            minutes, whole_seconds);
    } else if (hours > 0) {
        core::format_wide_006c5990(cursor, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725d54),
            hours, minutes, whole_seconds);
    } else if (minutes > 9) {
        core::format_wide_006c5990(cursor, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725d74),
            minutes, whole_seconds);
    } else if (minutes > 0) {
        core::format_wide_006c5990(cursor, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725d88),
            minutes, whole_seconds);
    } else if (whole_seconds > 9) {
        core::format_wide_006c5990(cursor, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725d9c),
            whole_seconds);
    } else if (whole_seconds > 0) {
        core::format_wide_006c5990(cursor, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725da8),
            whole_seconds);
    } else {
        core::format_wide_006c5990(cursor, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725db4));
    }

    const std::uint32_t prefix_len = layout_text_length_005fa9d0(cursor);
    std::uint16_t* suffix = cursor + prefix_len;
    switch (precision) {
        case 0:
            break;
        case 1:
            return static_cast<std::uint32_t>(core::format_wide_006c5990(
                suffix, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725de8), millis / 100));
        case 2:
            return static_cast<std::uint32_t>(core::format_wide_006c5990(
                suffix, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725ddc), millis / 10));
        default:
            return static_cast<std::uint32_t>(core::format_wide_006c5990(
                suffix, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725dd0), millis));
    }
    return 0;
}

// Main 00435150..004352B6.
std::uint32_t __cdecl format_lap_speed_00435150(
    std::uint16_t* output, std::int32_t capacity, double speed,
    std::int32_t precision, std::int32_t include_unit, std::uint8_t already_converted) {
    if (capacity < 20) {
        if (output != nullptr) *output = 0;
        return 0;
    }
    if (output == nullptr) return 0;

    char formatted[10]{};
    formatted[0] = static_cast<char>(lap_time_view_008947c6[0]);

    if (lap_time_units_004430c0() != 0) {
        if (already_converted != 0) {
            core::format_006c4f81(formatted, reinterpret_cast<const char*>(lap_time_view_00725e64), precision, speed);
        } else {
            const double converted = speed * read_double(lap_time_view_006ee6c0);
            core::format_006c4f81(formatted, reinterpret_cast<const char*>(lap_time_view_00725e6c), precision, converted);
        }
        if (include_unit == 1) {
            return format_lap_localized_005f9900(layout_text_catalog_00f72794, 0x290Cu,
                output, static_cast<std::uint32_t>(capacity), formatted);
        }
        return static_cast<std::uint32_t>(core::format_wide_006c5990(
            output, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725e74), formatted));
    }

    if (already_converted != 0) {
        core::format_006c4f81(formatted, reinterpret_cast<const char*>(lap_time_view_00725e7c), precision, speed);
    } else {
        const double converted = speed * read_double(lap_time_view_006ed6d8);
        core::format_006c4f81(formatted, reinterpret_cast<const char*>(lap_time_view_00725e84), precision, converted);
    }
    if (include_unit == 1) {
        return format_lap_localized_005f9900(layout_text_catalog_00f72794, 0x290Bu,
            output, static_cast<std::uint32_t>(capacity), formatted);
    }
    return static_cast<std::uint32_t>(core::format_wide_006c5990(
        output, reinterpret_cast<const std::uint16_t*>(lap_time_view_00725e8c), formatted));
}

// Both getters normalize only invalid state values.
std::uint32_t __cdecl lap_time_display_mode_00443140() {
    const auto value = *reinterpret_cast<volatile std::int32_t*>(&lap_time_display_state_00895c84);
    if (value == 1) return 1;
    if (value != 0) *reinterpret_cast<volatile std::int32_t*>(&lap_time_display_state_00895c84) = 0;
    return 0;
}

std::uint32_t __cdecl lap_time_units_004430c0() {
    const auto value = *reinterpret_cast<volatile std::int32_t*>(&lap_time_units_state_00895c74);
    if (value == 1) return 1;
    if (value != 0) *reinterpret_cast<volatile std::int32_t*>(&lap_time_units_state_00895c74) = 0;
    return 0;
}

} // namespace nr2003::menus
