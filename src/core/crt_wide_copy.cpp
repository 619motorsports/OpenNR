#include "crt_wide_copy.h"

// Main 006C5AC2..006C5AE6 / Server 006C55D2..006C55F6: the same
// 37-byte wide copy through the terminator, returning the original destination.
#if defined(NR2003_SERVER_FOREGROUND)
wchar_t* __cdecl nr2003::server::crt_wide_copy_006c55d2(wchar_t* output, const wchar_t* input) {
#else
wchar_t* __cdecl nr2003::core::crt_wide_copy_006c5ac2(wchar_t* output, const wchar_t* input) {
#endif
    auto* next = output;
    wchar_t character;
    do {
        character = *static_cast<const volatile wchar_t*>(input++);
        *static_cast<volatile wchar_t*>(next++) = character;
    } while (character != 0);
    return output;
}
