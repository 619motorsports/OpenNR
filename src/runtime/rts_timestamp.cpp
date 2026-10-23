#include "rts_timestamp.h"

// rts.dll 10012F00, 27 bytes. Both timestamp words occupy the original locals.
extern "C" __declspec(naked) std::uint64_t __cdecl rts_timestamp_10012f00() {
    __asm {
        sub esp,8
        push edx
        rdtsc
        mov [esp+4],eax
        mov [esp+8],edx
        pop edx
        _emit 08bh
        _emit 044h
        _emit 024h
        _emit 000h
        mov edx,[esp+4]
        add esp,8
        ret
    }
}
