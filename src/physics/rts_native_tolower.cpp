#include "rts_native_float_conversion.h"
#include <intrin.h>

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr::physics {
// RTS 10017968: publish the result before cleanup, then read the public slot again.
std::int32_t __cdecl rts_tolower_10017968(std::int32_t) {
    using U = std::uint32_t;
    auto* const home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U locale = *reinterpret_cast<const volatile U*>(&rts_profile_locale_ids_10058c1c[2]);
    if (locale == 0) {
        const auto input = static_cast<std::int32_t>(home[0]);
        return input >= 'A' && input <= 'Z' ? input + 32 : input;
    }
    auto* const readers = reinterpret_cast<volatile LONG*>(&rts_profile_locale_readers_10059254);
    InterlockedIncrement(readers);
    const auto writers = *reinterpret_cast<const volatile std::int32_t*>(&rts_profile_locale_writers_10059250);
    // Keep the genuine import target captured before either cleanup branch.
    LONG (WINAPI* volatile decrement)(volatile LONG*) = InterlockedDecrement;
    const bool locked = writers != 0;
    if (locked) {
        decrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    const auto input = static_cast<std::int32_t>(home[0]);
    home[0] = static_cast<U>(rts_profile_tolower_100179d7(input));
    if (locked)
        rts_profile_unlock_1001a84d(19);
    else
        decrement(readers);
    return static_cast<std::int32_t>(home[0]);
}
}
