#include "../platform/ptr32.h"
#include "lap_time_class.h"
#include "../core/game_server_session_advance.h"
#include <cstdarg>
#include <cstring>

namespace nr2003::menus {

namespace {

using UnitsFn = std::uint32_t(__cdecl*)();
using FormatFn = int(__cdecl*)(char*, const char*, ...);
using FormatLocalizedFn = std::uint32_t(__cdecl*)(void*, std::uint32_t, std::uint16_t*, std::uint32_t, ...);
using TranslateFn = std::uint32_t(__fastcall*)(void*, void*, std::uint32_t, std::uint16_t*, std::uint32_t);
using LoadLocalizedBytesFn = std::uint32_t(__fastcall*)(void*, void*, std::uint32_t, char*, std::int32_t);
using CopyNFn = char*(__cdecl*)(char*, const char*, std::uint32_t);
using FormatMessageAFn = std::uint32_t(__stdcall*)(std::uint32_t, const void*, std::uint32_t, std::uint32_t, char*, std::uint32_t, va_list*);
using LocalFreeFn = void*(__stdcall*)(void*);

inline double make_double(std::uint32_t low, std::uint32_t high) {
    const std::uint64_t bits = (static_cast<std::uint64_t>(high) << 32) | low;
    double value = 0.0;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

inline double read_double(const std::uint8_t* ptr) {
    return *reinterpret_cast<const double*>(ptr);
}

} // namespace

// Main 004354D0, 211 bytes.
std::uint32_t __cdecl lap_class_localized_duration_unit_formatting_004354d0(
    std::uint32_t out_addr, std::uint32_t out_cap,
    std::uint32_t value_lo, std::uint32_t value_hi, std::uint32_t precision) {
    auto* out = reinterpret_cast<std::uint16_t*>(out_addr);
    if (static_cast<std::int32_t>(out_cap) < 0x14) {
        if (out != nullptr) *out = 0;
        return out_addr;
    }
    if (out == nullptr) return 0;

    char formatted[10]{};
    formatted[0] = static_cast<char>(lap_class_data_008947ca[0]);
    auto format = reinterpret_cast<FormatFn>(&lap_class_provider_006c4f81);
    auto localize = reinterpret_cast<FormatLocalizedFn>(&lap_class_provider_005f9900);
    const double raw_value = make_double(value_lo, value_hi);

    if (reinterpret_cast<UnitsFn>(&lap_class_provider_004430c0)() != 0) {
        format(formatted, reinterpret_cast<const char*>(lap_class_data_00725ec4), precision, raw_value);
        return localize(lap_class_data_00f72794, 0x2914u, out, out_cap, formatted);
    }

    const double converted = raw_value * read_double(lap_class_data_006ee6e8) + read_double(lap_class_data_006ee6e0);
    format(formatted, reinterpret_cast<const char*>(lap_class_data_00725ecc), precision, converted);
    return localize(lap_class_data_00f72794, 0x2913u, out, out_cap, formatted);
}

// Main 004355B0, 478 bytes.
std::uint32_t __cdecl lap_class_localized_normalized_compass_direction_004355b0(
    std::uint32_t out_addr, std::uint32_t out_cap,
    std::uint32_t angle_lo, std::uint32_t angle_hi, std::uint32_t short_flag) {
    const double full_turn = read_double(lap_class_data_006ee728);
    const double zero_bound = read_double(lap_class_data_006ea4b0);
    const double half_turn = core::session_advance_cosine_scale_006ee720;
    const double quarter_turn = core::session_advance_sine_scale_006ee718;

    double angle = make_double(angle_lo, angle_hi) + read_double(lap_class_data_006ee730);
    while (!(angle < full_turn)) {
        angle -= full_turn;
    }
    while (angle < zero_bound) {
        angle += full_turn;
    }

    const std::uint32_t short_offset = (static_cast<std::uint8_t>(short_flag) != 0) ? 0x11u : 0u;
    std::uint32_t resource_id = 0;

    if (!(angle < zero_bound) && angle < half_turn) {
        if (!(angle < zero_bound) && angle < quarter_turn) {
            resource_id = (angle < read_double(lap_class_data_006ee710)) ? 0x2925u : 0x2926u;
        } else if (!(angle < quarter_turn) && angle < read_double(lap_class_data_006ee708)) {
            resource_id = 0x292Bu;
        } else {
            resource_id = 0x2929u;
        }
    } else {
        const double three_quarter = read_double(lap_class_data_006ee700);
        if (!(angle < half_turn) && angle < three_quarter) {
            resource_id = (angle < read_double(lap_class_data_006ee6f8)) ? 0x2928u : 0x292Au;
        } else if (!(angle < three_quarter) && angle < read_double(lap_class_data_006ee6f0)) {
            resource_id = 0x292Cu;
        } else {
            resource_id = 0x2927u;
        }
    }

    auto translate = reinterpret_cast<TranslateFn>(&lap_class_provider_005f9730);
    return translate(lap_class_data_00f72794, nullptr, resource_id + short_offset,
        reinterpret_cast<std::uint16_t*>(out_addr), out_cap);
}

// Main 005F99E0, 229 bytes.
std::uint32_t __cdecl lap_class_byte_localized_formatter_005f99e0(
    std::uint32_t catalog_addr, std::uint32_t resource_id,
    std::uint32_t out_addr, std::uint32_t out_cap, ...) {
    auto* out = reinterpret_cast<char*>(out_addr);
    if (out == nullptr) return 0;
    if (resource_id == 0) {
        *out = '\0';
        return 1;
    }

    char template_buf[0x1100];
    auto load_bytes = reinterpret_cast<LoadLocalizedBytesFn>(&lap_class_provider_005f9820);
    if (load_bytes(reinterpret_cast<void*>(catalog_addr), nullptr, resource_id,
            template_buf, static_cast<std::int32_t>(out_cap)) == 0) {
        return 0;
    }

    std::uint32_t ok = 0;
    char* formatted = nullptr;
    va_list args;
    va_start(args, out_cap);
    auto format_message = *reinterpret_cast<const volatile FormatMessageAFn*>(lap_class_data_006e91f8);
    const std::uint32_t count = format_message(0x500u, template_buf, resource_id, 0u,
        reinterpret_cast<char*>(&formatted), out_cap - 1u, &args);
    va_end(args);

    if (count > 0 && formatted != nullptr) {
        const std::uint32_t length = static_cast<std::uint32_t>(std::strlen(formatted));
        reinterpret_cast<CopyNFn>(&lap_class_provider_006c4b00)(out, formatted, length);
        out[std::strlen(formatted)] = '\0';
        ok = 1;
    }

    auto local_free = *reinterpret_cast<const volatile LocalFreeFn*>(lap_class_data_006e91fc);
    local_free(formatted);
    if (ok == 0) *out = '\0';
    return ok;
}

// Main 00434ED0, 101 bytes.
std::uint32_t __cdecl lap_class_localized_report_date_formatter_00434ed0(
    std::uint32_t out_addr, std::uint32_t out_cap, std::uint32_t epoch_time) {
    auto* out = reinterpret_cast<std::uint16_t*>(out_addr);
    if (static_cast<std::int32_t>(out_cap) < 10) {
        if (out != nullptr) *out = 0;
        return out_addr;
    }
    if (out == nullptr) return 0;

    const auto epoch = static_cast<std::int32_t>(epoch_time);
    CrtCalendar* calendar = lap_class_crt_localtime_wrapper_006c56c5(&epoch);
    const std::uint8_t* fmt = (lap_class_date_order_mode_getter_00443100() != 0)
        ? lap_class_data_00725df4
        : lap_class_data_00725e08;
    return lap_class_crt_wide_time_formatter_wrapper_006c59ff(
        out_addr, out_cap - 1u, nr::platform::ptr_to_u32(fmt),
        nr::platform::ptr_to_u32(calendar));
}

// Main 00443100.
std::uint32_t __cdecl lap_class_date_order_mode_getter_00443100() {
    auto* mode = reinterpret_cast<volatile std::uint32_t*>(lap_class_data_00895c78);
    const auto value = *mode;
    if (value == 0) return 0;
    if (value != 1) *mode = 1;
    return 1;
}

} // namespace nr2003::menus
