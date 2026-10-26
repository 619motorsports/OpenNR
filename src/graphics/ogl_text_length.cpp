#include "ogl_text_wrappers.h"

namespace nr::graphics {

// rend_ogl.dll 10063458..10063482, 43 bytes. The final BYTE read also occurs for a zero bound.
#pragma optimize("g",off)
__declspec(noinline) std::uint32_t __cdecl ogl_text_length_10063458(
    const char* volatile text_home, std::uint32_t volatile bound_home) {
    using U = std::uint32_t;
    const U bound = bound_home;
    U cursor = reinterpret_cast<U>(text_home);
    if (bound != 0) {
        U remaining = bound - 1;
        for (;;) {
            if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) == 0) break;
            ++cursor;
            const U previous = remaining;
            --remaining;
            if (previous == 0) break;
        }
    }
    if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0) return bound;
    return cursor - reinterpret_cast<U>(text_home);
}
#pragma optimize("",on)

}
