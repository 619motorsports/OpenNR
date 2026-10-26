#include "rts_profile_locale.h"
#include <intrin.h>

namespace nr::physics {
// RTS 100180E0: locale results remain packed characters, including their high byte.
std::int32_t __cdecl rts_compare_profile_names_100180e0(const char*, const char*) {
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
}
}
