#include "rts_profile_selector.h"

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr::physics {

// rts.dll 0x1001779e, CRT toupper.
std::int32_t __cdecl rts_toupper(std::int32_t character) {
    if (rts_profile_locale_ids_10058c1c[2] == 0) {
        return character >= 'a' && character <= 'z' ? character - 32 : character;
    }
    auto* readers = reinterpret_cast<volatile LONG*>(&rts_profile_locale_readers_10059254);
    InterlockedIncrement(readers);
    const bool locked = rts_profile_locale_writers_10059250 != 0;
    if (locked) {
        InterlockedDecrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    const auto result = rts_toupper_lk(character);
    if (locked) rts_profile_unlock_1001a84d(19);
    else InterlockedDecrement(readers);
    return result;
}

}
