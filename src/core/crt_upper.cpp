#include "crt_locale.h"

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr2003::core {

// Main 006C6C02..006C6C70. A waiting writer moves readers to CRT lock 19.
std::int32_t __cdecl upper_char_006c6c02(std::int32_t value) {
    if (!locale_identifier_00f9f3a8) return value >= 'a' && value <= 'z' ? value - 0x20 : value;

    InterlockedIncrement(&locale_readers_00faec90);
    const bool locked = locale_writers_00faec8c != 0;
    if (locked) {
        InterlockedDecrement(&locale_readers_00faec90);
        crt_lock_006d0236(19);
    }

    const auto upper = locale_upper_006c6c71(value);
    if (locked) crt_unlock_006d0297(19);
    else InterlockedDecrement(&locale_readers_00faec90);
    return upper;
}

}
