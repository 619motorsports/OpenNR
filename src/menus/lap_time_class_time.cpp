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
// Main 006C59FF, 153 bytes. Keep native published words and raw results.
__declspec(naked) std::uint32_t __cdecl lap_class_crt_wide_time_formatter_wrapper_006c59ff(std::uint32_t , std::uint32_t , std::uint32_t , std::uint32_t ) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ecx
        and dword ptr [ebp - 04h], 00h
        push ebx
        push esi
        push edi
        push dword ptr [ebp + 010h]
        call lap_crt_wide_length_006c5c1a
        mov ebx, dword ptr [ebp + 0ch]
        mov esi, eax
        inc esi
        lea edi, [ebx + ebx]
        push edi
        call lap_class_provider_006c683a
        pop ecx
        mov dword ptr [ebp + 0ch], eax
        test eax, eax
        pop ecx
        je lap_label_006c5a93
        add esi, esi
        push esi
        call lap_class_provider_006c683a
        test eax, eax
        pop ecx
        mov dword ptr [ebp - 08h], eax
        je lap_label_006c5a7e
        push esi
        push dword ptr [ebp + 010h]
        push eax
        call lap_crt_wide_to_bytes_locked_006cf839
        add esp, 0ch
        cmp eax, -01h
        je lap_label_006c5a7e
        push dword ptr [ebp + 014h]
        push dword ptr [ebp - 08h]
        push edi
        push dword ptr [ebp + 0ch]
        call lap_crt_strftime_006c9d14
        add esp, 010h
        test eax, eax
        je lap_label_006c5a7e
        push ebx
        push dword ptr [ebp + 0ch]
        push dword ptr [ebp + 08h]
        call lap_crt_bytes_to_wide_locked_006c638e
        add esp, 0ch
        cmp eax, -01h
        mov dword ptr [ebp - 04h], eax
        jne lap_label_006c5a7e
        and dword ptr [ebp - 04h], 00h
    lap_label_006c5a7e:
        push dword ptr [ebp + 0ch]
        call lap_class_provider_006c6751
        push dword ptr [ebp - 08h]
        call lap_class_provider_006c6751
        mov eax, dword ptr [ebp - 04h]
        pop ecx
        pop ecx
    lap_label_006c5a93:
        pop edi
        pop esi
        pop ebx
        leave
        _emit 0xc3
    }
}
}
