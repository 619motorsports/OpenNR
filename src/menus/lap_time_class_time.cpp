#include "../platform/ptr32.h"
#include "lap_time_class.h"

#include <windows.h>

namespace nr2003::network {
namespace {
std::uint32_t cached_daylight_00f9f1d8;
SYSTEMTIME cached_system_time_00f9f1e0;
}

// Main 006C5825. The daylight result is cached by UTC minute.
std::uint32_t __cdecl worker_clock_006c5825(std::int32_t* output) {
    SYSTEMTIME local_time;
    GetLocalTime(&local_time);
    SYSTEMTIME utc;
    GetSystemTime(&utc);
    const auto& cached = cached_system_time_00f9f1e0;
    auto daylight = cached_daylight_00f9f1d8;
    if (utc.wMinute != cached.wMinute || utc.wHour != cached.wHour || utc.wDay != cached.wDay ||
        utc.wMonth != cached.wMonth || utc.wYear != cached.wYear) {
        TIME_ZONE_INFORMATION zone;
        const auto state = GetTimeZoneInformation(&zone);
        daylight = state == TIME_ZONE_ID_INVALID ? ~0u :
            state == TIME_ZONE_ID_DAYLIGHT && zone.DaylightDate.wMonth != 0 && zone.DaylightBias != 0;
        cached_system_time_00f9f1e0 = utc;
        cached_daylight_00f9f1d8 = daylight;
    }

    const auto seconds = menus::lap_crt_calendar_to_epoch_006cef83(local_time.wYear,
        local_time.wMonth, local_time.wDay, local_time.wHour, local_time.wMinute,
        local_time.wSecond, daylight);
    if (output) {
        *output = static_cast<std::int32_t>(seconds);
    }
    return seconds;
}
}

namespace nr2003::menus {
namespace {
using Signed = std::int32_t;
using Word = std::uint32_t;

Signed subtract_offset(Signed value, Signed offset) {
    return static_cast<Signed>(static_cast<Word>(value) - static_cast<Word>(offset));
}

Signed carry_into_next_unit(Signed& value, Signed base) {
    auto remainder = value % base;
    if (remainder < 0) {
        remainder += base;
        value = subtract_offset(value, base);
    }
    const auto carry = value / base;
    value = remainder;
    return carry;
}
}

// Main 006C56C5.
CrtCalendar* __cdecl lap_class_crt_localtime_wrapper_006c56c5(const Signed* seconds) {
    if (*seconds < 0) {
        return nullptr;
    }
    lap_crt_initialize_timezone_006ce9ab();
    constexpr Signed three_days = 3 * 86400;
    const auto time = *seconds;
    if (time > three_days && time < 0x7fffffff - three_days) {
        auto shifted = subtract_offset(time, timezone_bias_0075d1ac);
        auto* result = lap_crt_utc_calendar_006cae46(&shifted);
        if (daylight_enabled_0075d1b0 != 0 && lap_crt_is_daylight_time_locked_006cec76(result)) {
            shifted = subtract_offset(shifted, daylight_bias_0075d1b4);
            result = lap_crt_utc_calendar_006cae46(&shifted);
            result->daylight = 1;
        }
        return result;
    }

    auto* result = lap_crt_utc_calendar_006cae46(seconds);
    auto second = result->second;
    if (lap_crt_is_daylight_time_locked_006cec76(result)) {
        second = subtract_offset(second, daylight_bias_0075d1b4);
    }
    result->second = subtract_offset(second, timezone_bias_0075d1ac);
    result->minute += carry_into_next_unit(result->second, 60);
    result->hour += carry_into_next_unit(result->minute, 60);
    const Signed days = carry_into_next_unit(result->hour, 24);
    if (days != 0) {
        result->weekday = (result->weekday + days + (days < 0 ? 7 : 0)) % 7;
        result->day += days;
        if (days < 0 && result->day <= 0) {
            result->day += 31;
            --result->year;
            result->year_day = 364;
            result->month = 11;
        } else {
            result->year_day += days;
        }
    }
    return result;
}
// Main 006C59FF, 153 bytes.
std::uint32_t __cdecl lap_class_crt_wide_time_formatter_wrapper_006c59ff(
    std::uint32_t out_addr, std::uint32_t max_chars,
    std::uint32_t fmt_addr, std::uint32_t calendar_addr) {
    using AllocFn = void*(__cdecl*)(std::uint32_t);
    using FreeFn = void(__cdecl*)(void*);
    auto crt_alloc = reinterpret_cast<AllocFn>(&lap_class_provider_006c683a);
    auto crt_free = reinterpret_cast<FreeFn>(&lap_class_provider_006c6751);

    std::uint32_t result = 0;
    const std::uint32_t fmt_chars = lap_crt_wide_length_006c5c1a(fmt_addr) + 1u;
    const std::uint32_t out_bytes = max_chars * 2u;
    void* narrow_out = crt_alloc(out_bytes);
    if (!narrow_out) return 0;

    const std::uint32_t fmt_bytes = fmt_chars * 2u;
    void* narrow_fmt = crt_alloc(fmt_bytes);
    if (narrow_fmt) {
        if (lap_crt_wide_to_bytes_locked_006cf839(
                nr::platform::ptr_to_u32(narrow_fmt), fmt_addr, fmt_bytes) != UINT32_MAX &&
            lap_crt_strftime_006c9d14(
                nr::platform::ptr_to_u32(narrow_out), out_bytes,
                nr::platform::ptr_to_u32(narrow_fmt), calendar_addr) != 0) {
            result = lap_crt_bytes_to_wide_locked_006c638e(
                out_addr, nr::platform::ptr_to_u32(narrow_out), max_chars);
            if (result == UINT32_MAX) result = 0;
        }
    }
    crt_free(narrow_out);
    crt_free(narrow_fmt);
    return result;
}
}
