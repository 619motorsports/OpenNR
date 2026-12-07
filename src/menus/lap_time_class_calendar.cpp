#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "lap_time_class_crt.h"

#include "../core/crt_error_text.h"
#include "../core/crt_locale.h"
#include "../core/crt_locks.h"
#include "../core/locale_native.h"
#include "../network/crt_thread.h"
#include <new>

namespace nr2003::menus {
namespace {
using namespace core;
using Word = std::uint32_t;
using Signed = std::int32_t;

constexpr Signed seconds_per_day = 86400;
constexpr Signed milliseconds_per_day = 86400000;
constexpr Signed days_per_year = 365;
constexpr Signed year_seconds = days_per_year * seconds_per_day;
constexpr Signed four_year_seconds = 4 * year_seconds + seconds_per_day;
constexpr int timezone_init_lock = 11;
constexpr int environment_lock = 12;
constexpr SYSTEMTIME first_sunday_of_april{0, 4, 0, 1, 2, 0, 0, 0};
constexpr SYSTEMTIME last_sunday_of_october{0, 10, 0, 5, 2, 0, 0, 0};

// Main 007603D4 and 00760408 include the word before January.
constexpr Signed month_end[2][14] = {
    {365, -1, 30, 58, 89, 119, 150, 180, 211, 242, 272, 303, 333, 364},
    {0, -1, 30, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365},
};

char standard_name_0075d1b8[64] = "PST";
char daylight_name_0075d1f8[64] = "PDT";
struct Transition {
    Signed year, day, milliseconds;
};
Transition daylight_start_0075d730{-1, 0, 0};
Transition daylight_end_0075d740{-1, 0, 0};
CrtCalendar calendar_fallback_00f9f250;
Signed windows_zone_valid_00f9f280;
TIME_ZONE_INFORMATION windows_zone_00f9f288;
char* previous_tz_00f9f334;
volatile LONG timezone_initialized_00f9f338;
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadData, allocation_40) == 0x40), "");

bool classified(Word byte, Word mask) {
    if (multibyte_width_0075d45c > 1) {
        return classify_character_006cbb7b(byte, mask) != 0;
    }
    return (ctype_table_0075d250[byte] & mask) != 0;
}

void encode_zone_name(char* output, const WCHAR* input) {
    BOOL substituted;
    if (WideCharToMultiByte(locale_codepage_00f9f3b8, 0x220, input, -1, output, 63,
                            nullptr, &substituted) && !substituted) {
        output[63] = '\0';
    } else {
        output[0] = '\0';
    }
}

bool decimal_digit(char byte) {
    return byte >= '0' && byte <= '9';
}

// Main 006CEE43.
void set_daylight_transition(Transition& transition, bool starts_daylight, Signed year,
                             const SYSTEMTIME& rule, Signed daylight_bias) {
    const auto& ends = month_end[(year & 3) == 0];
    Signed day = ends[rule.wMonth];
    if (rule.wYear != 0) {
        day += rule.wDay;
    } else {
        ++day;
        const Signed first_weekday = (year * days_per_year + ((year - 1) >> 2) + day - 25563) % 7;
        day += (rule.wDay - 1) * 7 + rule.wDayOfWeek - first_weekday;
        if (first_weekday > rule.wDayOfWeek) {
            day += 7;
        }
        if (rule.wDay == 5 && day > ends[rule.wMonth + 1]) {
            day -= 7;
        }
    }

    Word seconds = (Word(rule.wHour) * 60 + rule.wMinute) * 60 + rule.wSecond;
    if (!starts_daylight) {
        seconds += static_cast<Word>(daylight_bias);
    }
    auto milliseconds = static_cast<Signed>(seconds * 1000 + rule.wMilliseconds);
    if (!starts_daylight) {
        if (milliseconds < 0) {
            milliseconds += milliseconds_per_day;
            --day;
        } else if (milliseconds >= milliseconds_per_day) {
            milliseconds -= milliseconds_per_day;
            ++day;
        }
    }
    transition = {year, day, milliseconds};
}
}

extern "C" {
char* timezone_names_0075d238[2] = {standard_name_0075d1b8, daylight_name_0075d1f8};
Signed timezone_bias_0075d1ac = 28800;
Signed daylight_enabled_0075d1b0 = 1;
Signed daylight_bias_0075d1b4 = -3600;
}

// Main 006C5E5D.
Word __cdecl lap_crt_parse_decimal_006c5e5d(const char* text) {
    auto digit = static_cast<Word>(static_cast<unsigned char>(*text++));
    while (classified(digit, 8)) {
        digit = static_cast<unsigned char>(*text++);
    }
    const auto sign = digit;
    if (sign == '-' || sign == '+') {
        digit = static_cast<unsigned char>(*text++);
    }

    Word value = 0;
    while (classified(digit, 4)) {
        value = value * 10 + digit - '0';
        digit = static_cast<unsigned char>(*text++);
    }
    return sign == '-' ? 0u - value : value;
}

// Main 006CE9EF.
void __cdecl lap_crt_refresh_timezone_006ce9ef() {
    crt_lock_006d0236(environment_lock);
    daylight_start_0075d730.year = daylight_end_0075d740.year = -1;
    windows_zone_valid_00f9f280 = 0;
    auto* tz = reinterpret_cast<const char*>(lap_crt_find_environment_value_006d72fa(
        nr::platform::ptr_to_u32("TZ")));
    if (!tz) {
        crt_unlock_006d0297(environment_lock);
        auto& zone = windows_zone_00f9f288;
        if (GetTimeZoneInformation(&zone) == TIME_ZONE_ID_INVALID) {
            return;
        }
        windows_zone_valid_00f9f280 = 1;
        const Word standard_bias = static_cast<Word>(zone.StandardBias);
        timezone_bias_0075d1ac = static_cast<Signed>((static_cast<Word>(zone.Bias) +
            (zone.StandardDate.wMonth != 0 ? standard_bias : 0u)) * 60u);
        daylight_enabled_0075d1b0 = zone.DaylightDate.wMonth != 0 && zone.DaylightBias != 0;
        daylight_bias_0075d1b4 = daylight_enabled_0075d1b0 ?
            static_cast<Signed>((static_cast<Word>(zone.DaylightBias) - standard_bias) * 60u) : 0;
        encode_zone_name(timezone_names_0075d238[0], zone.StandardName);
        encode_zone_name(timezone_names_0075d238[1], zone.DaylightName);
        return;
    }

    if (!*tz || (previous_tz_00f9f334 && lap_crt_compare_environment_names_006d3990(
            nr::platform::ptr_to_u32(tz), nr::platform::ptr_to_u32(previous_tz_00f9f334)) == 0)) {
        crt_unlock_006d0297(environment_lock);
        return;
    }
    crt_free_006c6751(previous_tz_00f9f334);
    previous_tz_00f9f334 = static_cast<char*>(crt_allocate_006c683a(crt_strlen_006cbb00(tz) + 1));
    if (!previous_tz_00f9f334) {
        crt_unlock_006d0297(environment_lock);
        return;
    }
    crt_strcpy_006d3a20(previous_tz_00f9f334, tz);
    crt_unlock_006d0297(environment_lock);

    copy_n_006c4b00(timezone_names_0075d238[0], tz, 3);
    timezone_names_0075d238[0][3] = '\0';
    tz += 3;
    const bool negative = *tz == '-';
    if (negative) {
        ++tz;
    }
    Word bias = lap_crt_parse_decimal_006c5e5d(tz) * 3600u;
    timezone_bias_0075d1ac = static_cast<Signed>(bias);
    while (*tz == '+' || decimal_digit(*tz)) {
        ++tz;
    }
    if (*tz == ':') {
        bias += lap_crt_parse_decimal_006c5e5d(++tz) * 60u;
        timezone_bias_0075d1ac = static_cast<Signed>(bias);
        while (decimal_digit(*tz)) {
            ++tz;
        }
        if (*tz == ':') {
            bias += lap_crt_parse_decimal_006c5e5d(++tz);
            timezone_bias_0075d1ac = static_cast<Signed>(bias);
            while (decimal_digit(*tz)) {
                ++tz;
            }
        }
    }
    if (negative) {
        timezone_bias_0075d1ac = static_cast<Signed>(0u - bias);
    }
    daylight_enabled_0075d1b0 = static_cast<signed char>(*tz);
    if (*tz) {
        copy_n_006c4b00(timezone_names_0075d238[1], tz, 3);
        timezone_names_0075d238[1][3] = '\0';
    } else {
        timezone_names_0075d238[1][0] = '\0';
    }
}

// Main 006CE9AB.
void __cdecl lap_crt_initialize_timezone_006ce9ab() {
    if (timezone_initialized_00f9f338 == 0) {
        crt_lock_006d0236(timezone_init_lock);
        if (timezone_initialized_00f9f338 == 0) {
            lap_crt_refresh_timezone_006ce9ef();
            ++timezone_initialized_00f9f338;
        }
        crt_unlock_006d0297(timezone_init_lock);
    }
}

namespace {
// Main 006CEC97.
bool lap_crt_is_daylight_time_006cec97(const CrtCalendar& time) {
    if (daylight_enabled_0075d1b0 == 0) {
        return false;
    }
    auto& start = daylight_start_0075d730;
    auto& end = daylight_end_0075d740;
    if (start.year != time.year || end.year != time.year) {
        set_daylight_transition(start, true, time.year, windows_zone_valid_00f9f280 ?
            windows_zone_00f9f288.DaylightDate : first_sunday_of_april, daylight_bias_0075d1b4);
        set_daylight_transition(end, false, time.year, windows_zone_valid_00f9f280 ?
            windows_zone_00f9f288.StandardDate : last_sunday_of_october, daylight_bias_0075d1b4);
    }

    const auto day = time.year_day;
    if (start.day < end.day) {
        if (day < start.day || day > end.day) {
            return false;
        }
        if (day > start.day && day < end.day) {
            return true;
        }
    } else {
        if (day < end.day || day > start.day) {
            return true;
        }
        if (day > end.day && day < start.day) {
            return false;
        }
    }
    const auto milliseconds = static_cast<Signed>(
        ((static_cast<Word>(time.hour) * 60 + time.minute) * 60 + time.second) * 1000);
    return day == start.day ? milliseconds >= start.milliseconds : milliseconds < end.milliseconds;
}
}

// Main 006CEC76.
Word __cdecl lap_crt_is_daylight_time_locked_006cec76(const CrtCalendar* time) {
    crt_lock_006d0236(timezone_init_lock);
    const bool daylight = lap_crt_is_daylight_time_006cec97(*time);
    crt_unlock_006d0297(timezone_init_lock);
    return daylight;
}

// Main 006CAE46.
CrtCalendar* __cdecl lap_crt_utc_calendar_006cae46(const Signed* seconds) {
    Signed remaining = *seconds;
    auto* thread = get_thread_data_006cfaf9();
    if (remaining < 0) {
        return nullptr;
    }
    if (!thread->allocation_40) {
        if (auto* storage = crt_allocate_006c683a(sizeof(CrtCalendar))) {
            thread->allocation_40 = ::new (storage) CrtCalendar;
        }
    }
    auto* result = thread->allocation_40 ?
        static_cast<CrtCalendar*>(thread->allocation_40) : &calendar_fallback_00f9f250;

    const auto cycles = remaining / four_year_seconds;
    Signed year = 70 + 4 * cycles;
    remaining -= cycles * four_year_seconds;
    bool leap = false;
    if (remaining >= year_seconds) {
        remaining -= year_seconds;
        ++year;
        if (remaining >= year_seconds) {
            remaining -= year_seconds;
            ++year;
            leap = remaining < year_seconds + seconds_per_day;
            if (!leap) {
                remaining -= year_seconds + seconds_per_day;
                ++year;
            }
        }
    }
    result->year = year;
    const auto day = remaining / seconds_per_day;
    result->year_day = day;
    remaining -= day * seconds_per_day;

    const auto& ends = month_end[leap];
    Signed month = 0;
    while (day > ends[month + 2]) {
        ++month;
    }
    result->month = month;
    result->day = day - ends[month + 1];
    result->weekday = (*static_cast<const volatile Signed*>(seconds) / seconds_per_day + 4) % 7;
    result->hour = remaining / 3600;
    remaining %= 3600;
    result->minute = remaining / 60;
    result->daylight = 0;
    result->second = remaining % 60;
    return result;
}

// Main 006CEF83.
Word __cdecl lap_crt_calendar_to_epoch_006cef83(Word year, Word month, Word day,
                                               Word hour, Word minute, Word second, Word daylight) {
    const auto year_since_1900 = static_cast<Signed>(year - 1900);
    if (year_since_1900 < 70 || year_since_1900 > 138) {
        return ~0u;
    }
    const Word year_day = month_end[0][month] + day +
        ((year_since_1900 & 3) == 0 && static_cast<Signed>(month) > 2 ? 1u : 0u);
    lap_crt_initialize_timezone_006ce9ab();

    const Word days = year_since_1900 * days_per_year + ((year_since_1900 - 1) >> 2) + year_day;
    Word seconds = ((days * 24 + hour) * 60 + minute) * 60 + second +
        static_cast<Word>(timezone_bias_0075d1ac) + 0x7c558180u;
    if (daylight == 1) {
        seconds += static_cast<Word>(daylight_bias_0075d1b4);
    } else if (daylight == ~0u && daylight_enabled_0075d1b0 != 0) {
        CrtCalendar time;
        time.second = static_cast<Signed>(second);
        time.minute = static_cast<Signed>(minute);
        time.hour = static_cast<Signed>(hour);
        time.year = year_since_1900;
        time.year_day = static_cast<Signed>(year_day);
        if (lap_crt_is_daylight_time_locked_006cec76(&time)) {
            seconds += static_cast<Word>(daylight_bias_0075d1b4);
        }
    }
    return seconds;
}
}
