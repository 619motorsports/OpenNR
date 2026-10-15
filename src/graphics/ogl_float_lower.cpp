#include "ogl_float_conversion.h"

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr::graphics {

// rend_ogl.dll 0x1005f81a, 111 bytes.
std::int32_t __cdecl lower_ogl_float_character_1005f81a(std::int32_t character) {
    if (ogl_locale_lcid_1017ab9c == 0)
        return character >= 'A' && character <= 'Z' ? character + 32 : character;
    auto* readers = reinterpret_cast<volatile LONG*>(&ogl_locale_readers_1019419c);
    InterlockedIncrement(readers);
    const bool locked = ogl_locale_writers_10194198 != 0;
    if (locked) {
        InterlockedDecrement(readers);
        lock_ogl_locale_1005b7e6(19);
    }
    const auto result = lower_ogl_character_1005f889(character);
    if (locked) unlock_ogl_locale_1005b847(19);
    else InterlockedDecrement(readers);
    return result;
}

}
