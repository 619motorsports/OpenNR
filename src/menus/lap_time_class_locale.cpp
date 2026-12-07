#include "../platform/ptr32.h"
#include "lap_time_class_crt.h"

namespace nr2003::menus {

extern "C" alignas(4) const std::uint8_t lap_crt_data_006ffd40[] = {'a', '/', 'p', '\0'};
extern "C" alignas(4) const std::uint8_t lap_crt_data_006ffd44[] = {'a', 'm', '/', 'p', 'm', '\0'};

namespace {

using InterlockedFn = std::int32_t(__stdcall*)(volatile std::int32_t*);
using CrtLockFn = void(__cdecl*)(int);
using CompareStringsFn = int(__cdecl*)(const char*, const char*);

inline InterlockedFn interlocked_increment() {
    return *reinterpret_cast<const volatile InterlockedFn*>(lap_crt_data_006e91f0);
}
inline InterlockedFn interlocked_decrement() {
    return *reinterpret_cast<const volatile InterlockedFn*>(lap_crt_data_006e91f4);
}
inline void crt_lock(int lock_id) {
    reinterpret_cast<CrtLockFn>(&lap_crt_provider_006d0236)(lock_id);
}
inline void crt_unlock(int lock_id) {
    reinterpret_cast<CrtLockFn>(&lap_crt_provider_006d0297)(lock_id);
}
inline bool is_lead_byte(std::uint8_t ch) {
    const auto* ctype = *reinterpret_cast<const std::uint8_t* const volatile*>(lap_crt_data_0075d250);
    return (ctype[2u * ch + 1u] & 0x80u) != 0;
}
inline volatile std::uint32_t& alternate_form_flag() {
    return *reinterpret_cast<volatile std::uint32_t*>(lap_crt_data_00faec84);
}
inline volatile std::uint32_t& no_lead_zeros_flag() {
    return *reinterpret_cast<volatile std::uint32_t*>(lap_crt_data_00faec88);
}

} // namespace

// Main 006C9D14, 27 bytes.
std::uint32_t __cdecl lap_crt_strftime_006c9d14(
    std::uint32_t output, std::uint32_t capacity, std::uint32_t format, std::uint32_t time) {
    return lap_crt_strftime_locale_006c9d2f(output, capacity, format, time, 0);
}

// Main 006C9D2F, 250 bytes.
std::uint32_t __cdecl lap_crt_strftime_locale_006c9d2f(
    std::uint32_t output_addr, std::uint32_t capacity,
    std::uint32_t format_addr, std::uint32_t time_addr, std::uint32_t lc_time_addr) {
    std::uint32_t remaining = capacity;
    auto* readers = reinterpret_cast<volatile std::int32_t*>(lap_crt_data_00faec90);
    interlocked_increment()(readers);
    auto dec = interlocked_decrement();

    bool use_crt_lock = false;
    if (*reinterpret_cast<const volatile std::int32_t*>(lap_crt_data_00faec8c) != 0) {
        dec(readers);
        crt_lock(0x13);
        use_crt_lock = true;
    }

    if (lc_time_addr == 0) {
        lc_time_addr = nr::platform::ptr_to_u32(lap_crt_data_0075d0f8);
    }

    char* out_ptr = reinterpret_cast<char*>(output_addr);
    const char* fmt = reinterpret_cast<const char*>(format_addr);

    while (remaining > 0 && *fmt != '\0') {
        const auto ch = static_cast<std::uint8_t>(*fmt);
        if (ch == '%') {
            alternate_form_flag() = 0;
            ++fmt;
            if (*fmt == '#') {
                alternate_form_flag() = 1;
                ++fmt;
            }
            lap_crt_format_time_field_006c9e29(
                static_cast<std::uint8_t>(*fmt), time_addr,
                nr::platform::ptr_to_u32(&out_ptr),
                nr::platform::ptr_to_u32(&remaining), lc_time_addr);
            ++fmt;
        } else {
            if (is_lead_byte(ch) && remaining > 1) {
                *out_ptr++ = static_cast<char>(ch);
                ++fmt;
                --remaining;
            }
            *out_ptr++ = *fmt++;
            --remaining;
        }
    }

    if (use_crt_lock) {
        crt_unlock(0x13);
    } else {
        dec(readers);
    }

    if (remaining > 0) {
        *out_ptr = '\0';
        return capacity - remaining;
    }
    return 0;
}

// Main 006C9E29, 1007 bytes.
std::uint32_t __cdecl lap_crt_format_time_field_006c9e29(
    std::uint32_t specifier_word, std::uint32_t time_addr,
    std::uint32_t out_ptr_addr, std::uint32_t remaining_addr, std::uint32_t lc_time_addr) {
    const auto specifier = static_cast<char>(specifier_word);
    const auto* tm = reinterpret_cast<const CrtCalendar*>(time_addr);
    const auto* lc = reinterpret_cast<const std::uint32_t*>(lc_time_addr);
    auto** out_ptr = reinterpret_cast<char**>(out_ptr_addr);
    auto* remaining = reinterpret_cast<std::uint32_t*>(remaining_addr);

    auto append_num = [&](std::int32_t value, std::uint32_t width) {
        no_lead_zeros_flag() = alternate_form_flag();
        lap_crt_append_time_number_006ca23f(
            static_cast<std::uint32_t>(value), width, out_ptr_addr, remaining_addr);
    };
    auto append_str = [&](std::uint32_t str_addr) {
        lap_crt_append_time_text_006ca218(str_addr, out_ptr_addr, remaining_addr);
    };

    switch (specifier) {
        case '%':
            *(*out_ptr)++ = '%';
            --(*remaining);
            break;
        case 'a':
            append_str(lc[tm->weekday]);
            break;
        case 'A':
            append_str(lc[tm->weekday + 7]);
            break;
        case 'b':
            append_str(lc[tm->month + 14]);
            break;
        case 'B':
            append_str(lc[tm->month + 26]);
            break;
        case 'c': {
            std::uint32_t pattern = lc[0xA0 / 4];
            if (alternate_form_flag() != 0) {
                alternate_form_flag() = 0;
                pattern = lc[0xA4 / 4];
            }
            lap_crt_format_time_pattern_006ca2f7(pattern, time_addr, out_ptr_addr, remaining_addr, lc_time_addr);
            if (*remaining != 0) {
                *(*out_ptr)++ = ' ';
                --(*remaining);
                lap_crt_format_time_pattern_006ca2f7(lc[0xA8 / 4], time_addr, out_ptr_addr, remaining_addr, lc_time_addr);
            }
            break;
        }
        case 'd':
            append_num(tm->day, 2u);
            break;
        case 'H':
            append_num(tm->hour, 2u);
            break;
        case 'I': {
            std::int32_t h12 = tm->hour % 12;
            if (h12 == 0) h12 = 12;
            append_num(h12, 2u);
            break;
        }
        case 'j':
            append_num(tm->year_day + 1, 3u);
            break;
        case 'm':
            append_num(tm->month + 1, 2u);
            break;
        case 'M':
            append_num(tm->minute, 2u);
            break;
        case 'p':
            append_str(tm->hour <= 11 ? lc[0x98 / 4] : lc[0x9C / 4]);
            break;
        case 'S':
            append_num(tm->second, 2u);
            break;
        case 'U':
        case 'W': {
            no_lead_zeros_flag() = alternate_form_flag();
            std::int32_t wday = tm->weekday;
            if (specifier == 'W') {
                wday = (wday == 0) ? 6 : (wday - 1);
            }
            std::int32_t week = 0;
            if (tm->year_day >= wday) {
                week = tm->year_day / 7;
                if ((tm->year_day % 7) >= wday) {
                    ++week;
                }
            }
            lap_crt_append_time_number_006ca23f(
                static_cast<std::uint32_t>(week), 2u, out_ptr_addr, remaining_addr);
            break;
        }
        case 'w':
            append_num(tm->weekday, 1u);
            break;
        case 'x': {
            std::uint32_t pattern = lc[0xA0 / 4];
            if (alternate_form_flag() != 0) {
                alternate_form_flag() = 0;
                pattern = lc[0xA4 / 4];
            }
            lap_crt_format_time_pattern_006ca2f7(pattern, time_addr, out_ptr_addr, remaining_addr, lc_time_addr);
            break;
        }
        case 'X':
            alternate_form_flag() = 0;
            lap_crt_format_time_pattern_006ca2f7(lc[0xA8 / 4], time_addr, out_ptr_addr, remaining_addr, lc_time_addr);
            break;
        case 'y':
            append_num(tm->year % 100, 2u);
            break;
        case 'Y':
            append_num(((tm->year / 100) + 19) * 100 + (tm->year % 100), 4u);
            break;
        case 'Z':
        case 'z':
            lap_crt_initialize_timezone_006ce9ab();
            append_str(nr::platform::ptr_to_u32(timezone_names_0075d238[tm->daylight != 0 ? 1 : 0]));
            break;
        default:
            break;
    }
    return 0;
}

// Main 006CA2F7, 719 bytes.
std::uint32_t __cdecl lap_crt_format_time_pattern_006ca2f7(
    std::uint32_t pattern_addr, std::uint32_t time_addr,
    std::uint32_t out_ptr_addr, std::uint32_t remaining_addr, std::uint32_t lc_time_addr) {
    const char* cursor = reinterpret_cast<const char*>(pattern_addr);
    auto** out_ptr = reinterpret_cast<char**>(out_ptr_addr);
    auto* remaining = reinterpret_cast<std::uint32_t*>(remaining_addr);
    auto cmp_str = reinterpret_cast<CompareStringsFn>(&lap_crt_provider_006c6530);

    while (*cursor != '\0' && *remaining != 0) {
        no_lead_zeros_flag() = 0;
        const char ch = *cursor;
        const char* next = cursor + 1;
        std::uint32_t run = 1;
        while (*next == ch) {
            ++run;
            ++next;
        }

        char mapped = '\0';
        bool handled = false;
        switch (ch) {
            case 'M':
                if (run == 1) { no_lead_zeros_flag() = 1; mapped = 'm'; handled = true; }
                else if (run == 2) { mapped = 'm'; handled = true; }
                else if (run == 3) { mapped = 'b'; handled = true; }
                else if (run == 4) { mapped = 'B'; handled = true; }
                break;
            case 'H':
                if (run == 1) { no_lead_zeros_flag() = 1; mapped = 'H'; handled = true; }
                else if (run == 2) { mapped = 'H'; handled = true; }
                break;
            case 'h':
                if (run == 1) { no_lead_zeros_flag() = 1; mapped = 'I'; handled = true; }
                else if (run == 2) { mapped = 'I'; handled = true; }
                break;
            case 'm':
                if (run == 1) { no_lead_zeros_flag() = 1; mapped = 'M'; handled = true; }
                else if (run == 2) { mapped = 'M'; handled = true; }
                break;
            case 's':
                if (run == 1) { no_lead_zeros_flag() = 1; mapped = 'S'; handled = true; }
                else if (run == 2) { mapped = 'S'; handled = true; }
                break;
            case 'd':
                if (run == 1) { no_lead_zeros_flag() = 1; mapped = 'd'; handled = true; }
                else if (run == 2) { mapped = 'd'; handled = true; }
                else if (run == 3) { mapped = 'a'; handled = true; }
                else if (run == 4) { mapped = 'A'; handled = true; }
                break;
            case 'y':
                if (run == 2) { mapped = 'y'; handled = true; }
                else if (run == 4) { mapped = 'Y'; handled = true; }
                break;
            case 'a':
            case 'A':
                if (cmp_str(cursor, reinterpret_cast<const char*>(lap_crt_data_006ffd44)) == 0) {
                    next = cursor + 5;
                } else if (cmp_str(cursor, reinterpret_cast<const char*>(lap_crt_data_006ffd40)) == 0) {
                    next = cursor + 3;
                }
                mapped = 'p';
                handled = true;
                break;
            case '\'':
                cursor += run;
                if ((run & 1u) != 0) {
                    while (*cursor != '\0' && *remaining != 0) {
                        if (*cursor == '\'') {
                            ++cursor;
                            break;
                        }
                        if (is_lead_byte(static_cast<std::uint8_t>(*cursor)) && *remaining > 1) {
                            *(*out_ptr)++ = *cursor++;
                            --(*remaining);
                        }
                        *(*out_ptr)++ = *cursor++;
                        --(*remaining);
                    }
                }
                continue;
            case 't': {
                const auto* tm = reinterpret_cast<const CrtCalendar*>(time_addr);
                const auto* lc = reinterpret_cast<const std::uint32_t*>(lc_time_addr);
                const char* ampm = reinterpret_cast<const char*>(tm->hour <= 11 ? lc[0x98 / 4] : lc[0x9C / 4]);
                for (std::int32_t i = static_cast<std::int32_t>(run); i > 0 && *remaining > 0; --i) {
                    if (is_lead_byte(static_cast<std::uint8_t>(*ampm)) && *remaining > 1) {
                        *(*out_ptr)++ = *ampm++;
                        --(*remaining);
                    }
                    *(*out_ptr)++ = *ampm++;
                    --(*remaining);
                }
                cursor = next;
                continue;
            }
            default:
                break;
        }

        if (handled) {
            lap_crt_format_time_field_006c9e29(
                static_cast<std::uint8_t>(mapped), time_addr, out_ptr_addr, remaining_addr, lc_time_addr);
            cursor = next;
        } else {
            if (is_lead_byte(static_cast<std::uint8_t>(ch))) {
                *(*out_ptr)++ = ch;
                ++cursor;
                --(*remaining);
            }
            *(*out_ptr)++ = *cursor++;
            --(*remaining);
        }
    }
    return 0;
}

// Main 006CA218, 39 bytes.
std::uint32_t __cdecl lap_crt_append_time_text_006ca218(
    std::uint32_t src_addr, std::uint32_t out_ptr_addr, std::uint32_t remaining_addr) {
    auto* remaining = reinterpret_cast<std::uint32_t*>(remaining_addr);
    if (*remaining == 0) return 0;

    auto** out_ptr = reinterpret_cast<char**>(out_ptr_addr);
    const char* src = reinterpret_cast<const char*>(src_addr);
    while (*remaining != 0 && *src != '\0') {
        *(*out_ptr)++ = *src++;
        --(*remaining);
    }
    return 0;
}

// Main 006CA23F, 111 bytes.
std::uint32_t __cdecl lap_crt_append_time_number_006ca23f(
    std::uint32_t value_word, std::uint32_t width,
    std::uint32_t out_ptr_addr, std::uint32_t remaining_addr) {
    if (no_lead_zeros_flag() != 0) {
        return lap_crt_append_time_digits_006ca2ae(value_word, out_ptr_addr, remaining_addr);
    }

    auto* remaining = reinterpret_cast<std::uint32_t*>(remaining_addr);
    if (width >= *remaining) {
        *remaining = 0;
        return 0;
    }

    auto** out_ptr = reinterpret_cast<char**>(out_ptr_addr);
    std::int32_t val = static_cast<std::int32_t>(value_word);
    std::uint32_t written = 0;
    for (std::int32_t pos = static_cast<std::int32_t>(width) - 1; pos >= 0; --pos) {
        (*out_ptr)[pos] = static_cast<char>((val % 10) + '0');
        val /= 10;
        ++written;
    }
    *out_ptr += written;
    *remaining -= written;
    return 0;
}

// Main 006CA2AE, 73 bytes.
std::uint32_t __cdecl lap_crt_append_time_digits_006ca2ae(
    std::uint32_t value_word, std::uint32_t out_ptr_addr, std::uint32_t remaining_addr) {
    auto* remaining = reinterpret_cast<std::uint32_t*>(remaining_addr);
    auto** out_ptr = reinterpret_cast<char**>(out_ptr_addr);
    char* start = *out_ptr;
    char* cursor = start;
    std::int32_t val = static_cast<std::int32_t>(value_word);

    while (*remaining > 1) {
        *cursor++ = static_cast<char>((val % 10) + '0');
        val /= 10;
        --(*remaining);
        if (val <= 0) break;
    }

    *out_ptr = cursor;
    char* left = start;
    char* right = cursor - 1;
    while (left < right) {
        const char tmp = *left;
        *left = *right;
        *right = tmp;
        ++left;
        --right;
    }
    return 0;
}

} // namespace nr2003::menus
