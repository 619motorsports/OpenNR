#include "rts_ptr32_compat.h"
#include "../core/scope_exit.h"
#include "rts_profile_locale.h"
#include <cstdlib>
#include "rts_profile_locale_wrappers.h"
#include "rts_loading_head.h"
#include "rts_persistent_fields.h"
#include <intrin.h>
#ifdef _WIN32
#include <malloc.h>
#endif

namespace nr::physics {
// RTS 100180E0: locale results remain packed characters, including their high byte.
std::int32_t __cdecl rts_compare_profile_names_100180e0(const char* first_arg, const char* second_arg) {
#ifndef _WIN32
    const auto* first_cursor = reinterpret_cast<const std::uint8_t*>(first_arg);
    const auto* second_cursor = reinterpret_cast<const std::uint8_t*>(second_arg);
    for (;;) {
        std::uint32_t first = *first_cursor++;
        std::uint32_t second = *second_cursor++;
        if (first >= 'A' && first <= 'Z') first += 0x20u;
        if (second >= 'A' && second <= 'Z') second += 0x20u;
        if (first != second) return first < second ? -1 : 1;
        if (second == 0) return 0;
    }
#else
    (void)first_arg; (void)second_arg;
    using U = std::uint32_t;
    auto* const homes = static_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    U second_cursor = homes[1];
    U first_cursor = homes[0];
    const U locale = *reinterpret_cast<const volatile U*>(&rts_profile_locale_ids_10058c1c[2]);
    if (locale == 0) {
        U second = 0xffu;
        while (second != 0) {
            second = *reinterpret_cast<const volatile std::uint8_t*>(second_cursor);
            ++second_cursor;
            U first = *reinterpret_cast<const volatile std::uint8_t*>(first_cursor);
            ++first_cursor;
            if (first == second)
                continue;
            if (second >= 'A' && second <= 'Z')
                second += 0x20u;
            if (first >= 'A' && first <= 'Z')
                first += 0x20u;
            if (first != second)
                return first < second ? -1 : 1;
        }
        return 0;
    }
    auto* const readers = reinterpret_cast<volatile long*>(&rts_profile_locale_readers_10059254);
    _InterlockedIncrement(readers);
    const auto writers = *reinterpret_cast<const volatile std::int32_t*>(&rts_profile_locale_writers_10059250);
    const bool locked = writers > 0;
    if (locked) {
        _InterlockedDecrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    U second = 0xffu;
    U first = 0;
    std::int32_t result;
    while (true) {
        if ((second & 0xffu) == 0) {
            result = static_cast<std::int32_t>(second);
            break;
        }
        second = (second & 0xffffff00u) |
            *reinterpret_cast<const volatile std::uint8_t*>(second_cursor);
        ++second_cursor;
        first = (first & 0xffffff00u) |
            *reinterpret_cast<const volatile std::uint8_t*>(first_cursor);
        ++first_cursor;
        if ((first & 0xffu) == (second & 0xffu))
            continue;
        first = static_cast<U>(rts_profile_tolower_100179d7(static_cast<std::int32_t>(first)));
        second = static_cast<U>(rts_profile_tolower_100179d7(static_cast<std::int32_t>(second)));
        if ((first & 0xffu) != (second & 0xffu)) {
            result = (first & 0xffu) < (second & 0xffu) ? -1 : 1;
            break;
        }
    }
    if (locked)
        rts_profile_unlock_1001a84d(19);
    else
        _InterlockedDecrement(readers);
    return result;
#endif
}

// RTS 10024716..10024992, including both stack-allocation handlers.
__declspec(noinline) std::int32_t __cdecl rts_crtCompareStringA_10024716(
    std::uint32_t locale_arg, std::uint32_t flags_arg, const char* first_source_arg, std::int32_t first_count_arg,
    const char* second_source_arg, std::int32_t second_count_arg, std::uint32_t codepage_arg) {
#ifndef _WIN32
    (void)codepage_arg;
    if (first_count_arg > 0) first_count_arg = static_cast<std::int32_t>(rts_strncnt(first_source_arg, static_cast<std::uint32_t>(first_count_arg)));
    if (second_count_arg > 0) second_count_arg = static_cast<std::int32_t>(rts_strncnt(second_source_arg, static_cast<std::uint32_t>(second_count_arg)));
    return CompareStringA(locale_arg, flags_arg, first_source_arg, first_count_arg, second_source_arg, second_count_arg);
#else
    (void)locale_arg; (void)flags_arg; (void)first_source_arg; (void)first_count_arg;
    (void)second_source_arg; (void)second_count_arg; (void)codepage_arg;
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto& cache = persistent_detail::word(persistent_detail::add(
        rts_loading_abort_state_1002fd8c, 0x10058ec4u - 0x1002fd8cu));
    if (cache == 0) {
        if (CompareStringW(0, 0, rts_locale_probe_w, 1, rts_locale_probe_w, 1) != 0) {
            cache = 1;
        } else if (CompareStringA(0, 0, rts_locale_probe_a, 1, rts_locale_probe_a, 1) != 0) {
            cache = 2;
        } else {
            return 0;
        }
    }

    Word first_count = homes[3];
    if (static_cast<std::int32_t>(first_count) > 0) {
        const auto source = homes[2];
        first_count = rts_strncnt(reinterpret_cast<const char*>(source), first_count);
        homes[3] = first_count;
    }
    if (static_cast<std::int32_t>(homes[5]) > 0) {
        const auto count = homes[5];
        const auto source = homes[4];
        homes[5] = rts_strncnt(reinterpret_cast<const char*>(source), count);
    }
    const auto api = cache;
    if (api == 2) {
        const auto second_count = homes[5];
        const auto second_source = homes[4];
        const auto first_source = homes[2];
        const auto flags = homes[1];
        const auto locale = homes[0];
        return CompareStringA(locale, flags, reinterpret_cast<const char*>(first_source),
            static_cast<int>(first_count), reinterpret_cast<const char*>(second_source),
            static_cast<int>(second_count));
    }
    if (api != 1) return 0;
    if (homes[6] == 0) homes[6] = rts_locale_codepage;

    if (first_count == 0 || homes[5] == 0) {
        if (first_count == homes[5]) return 2;
        if (static_cast<std::int32_t>(homes[5]) > 1) return 1;
        if (static_cast<std::int32_t>(first_count) > 1) return 3;
        CPINFO info;
        const auto codepage = homes[6];
        if (GetCPInfo(codepage, &info) == 0) return 0;
        const bool first_positive = static_cast<std::int32_t>(first_count) > 0;
        if (first_positive || static_cast<std::int32_t>(homes[5]) > 0) {
            const Word source_index = first_positive ? 2u : 4u;
            const auto ordering = first_positive ? 3 : 1;
            if (info.MaxCharSize < 2) return ordering;
            auto lead = nr::physics::rts_ptr_to_u32(info.LeadByte);
            while (*reinterpret_cast<const volatile std::uint8_t*>(lead) != 0) {
                const auto last = *reinterpret_cast<const volatile std::uint8_t*>(lead + 1u);
                if (last == 0) break;
                const auto source = homes[source_index];
                const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(source);
                if (byte >= *reinterpret_cast<const volatile std::uint8_t*>(lead) && byte <= last)
                    return 2;
                lead += 2u;
            }
            return ordering;
        }
    }

    const auto first_source = homes[2];
    const auto first_codepage = homes[6];
    const auto first_wide_count = rts_locale_bytes_to_wide_import(first_codepage, 9,
        reinterpret_cast<const char*>(first_source), static_cast<int>(first_count), nullptr, 0);
    if (first_wide_count == 0) return 0;
    WCHAR* first_buffer = static_cast<WCHAR*>(
        std::malloc((static_cast<Word>(first_wide_count) * 2u + 3u) & 0xfffffffcu));
    auto _free_first_buffer = ::nr::make_scope_exit([&]() { std::free(first_buffer); });
    if (first_buffer == nullptr) return 0;

    const auto first_fill_source = homes[2];
    const auto first_fill_codepage = homes[6];
    const auto converter = rts_locale_bytes_to_wide_import;
    if (converter(first_fill_codepage, 1, reinterpret_cast<const char*>(first_fill_source),
        static_cast<int>(first_count), first_buffer, first_wide_count) == 0) return 0;
    const auto second_count = homes[5];
    const auto second_source = homes[4];
    const auto second_codepage = homes[6];
    const auto second_wide_count = converter(second_codepage, 9,
        reinterpret_cast<const char*>(second_source), static_cast<int>(second_count), nullptr, 0);
    if (second_wide_count == 0) return 0;
    WCHAR* second_buffer = static_cast<WCHAR*>(
        std::malloc((static_cast<Word>(second_wide_count) * 2u + 3u) & 0xfffffffcu));
    auto _free_second_buffer = ::nr::make_scope_exit([&]() { std::free(second_buffer); });
    if (second_buffer == nullptr) return 0;

    const auto second_fill_count = homes[5];
    const auto second_fill_source = homes[4];
    const auto second_fill_codepage = homes[6];
    if (rts_locale_bytes_to_wide_import(second_fill_codepage, 1,
        reinterpret_cast<const char*>(second_fill_source), static_cast<int>(second_fill_count),
        second_buffer, second_wide_count) == 0) return 0;
    const auto flags = homes[1];
    const auto locale = homes[0];
    return CompareStringW(locale, flags, first_buffer, first_wide_count,
        second_buffer, second_wide_count);
#endif
}

// RTS 10024669..100246A7. The seven-word callee owns its copied length homes.
__declspec(noinline) std::int32_t __cdecl rts_compare_locale_strings_10024669(
    const char* first_source_arg, const char* second_source_arg, std::uint32_t count_arg) {
#ifndef _WIN32
    if (count_arg == 0) return 0;
    const auto result = rts_crtCompareStringA_10024716(0, 1,
        first_source_arg, static_cast<std::int32_t>(count_arg),
        second_source_arg, static_cast<std::int32_t>(count_arg), 0);
    if (result == 0) return 0x7fffffff;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(result) - 2u);
#else
    (void)first_source_arg; (void)second_source_arg; (void)count_arg;
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (homes[2] == 0) return 0;
    const auto codepage = persistent_detail::word(persistent_detail::add(
        rts_loading_abort_state_1002fd8c, 0x10059000u - 0x1002fd8cu));
    const auto second_count = homes[2];
    const auto second_source = homes[1];
    const auto first_count = homes[2];
    const auto first_source = homes[0];
    const auto locale = persistent_detail::word(persistent_detail::add(
        rts_loading_abort_state_1002fd8c, 0x10059224u - 0x1002fd8cu));
    const auto result = rts_crtCompareStringA_10024716(locale, 1,
        reinterpret_cast<const char*>(first_source), static_cast<int>(first_count),
        reinterpret_cast<const char*>(second_source), static_cast<int>(second_count), codepage);
    if (result == 0) return 0x7fffffff;
    return static_cast<std::int32_t>(static_cast<Word>(result) - 2u);
#endif
}
}
