#include "rts_native_float_conversion.h"

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr::physics {

// rts.dll 0x10017968, 111 bytes.
std::int32_t __cdecl rts_tolower_10017968(std::int32_t character) {
    if (rts_profile_locale_ids_10058c1c[2] == 0)
        return character >= 'A' && character <= 'Z' ? character + 32 : character;
    auto* readers = reinterpret_cast<volatile LONG*>(&rts_profile_locale_readers_10059254);
    InterlockedIncrement(readers);
    const bool locked = rts_profile_locale_writers_10059250 != 0;
    if (locked) {
        InterlockedDecrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    const auto result = rts_profile_tolower_100179d7(character);
    if (locked) rts_profile_unlock_1001a84d(19);
    else InterlockedDecrement(readers);
    return result;
}

}
