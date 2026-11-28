#include "crt_formatted_output.h"

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr2003::core {

// Main 006D7144. Use the locale lock only when a writer is active.
std::int32_t __cdecl crt_wide_character_006d7144(char* output, std::uint16_t unit) {
    InterlockedIncrement(&locale_readers_00faec90);
    const bool locked = locale_writers_00faec8c != 0;
    if (locked) {
        InterlockedDecrement(&locale_readers_00faec90);
        crt_lock_006d0236(19);
    }
    const auto written = crt_wide_character_native_006d719d(output, unit);
    if (locked) crt_unlock_006d0297(19);
    else InterlockedDecrement(&locale_readers_00faec90);
    return written;
}

}
