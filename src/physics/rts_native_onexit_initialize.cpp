#include "rts_native_multibyte.h"

namespace nr::physics {

// RTS 100167CB: 47 bytes. Preserve original public homes and pending call words.
__declspec(naked) void __cdecl rts_initialize_onexit_100167cb() {
    __asm {
        push 80h
        call rts_profile_crt_malloc_100191be
        test eax, eax
        pop ecx
        mov dword ptr [rts_onexit_begin_1005a390], eax
        jne branch_67ec
        push 18h
        call rts_profile_crt_fatal_10017da5
        mov eax, dword ptr [rts_onexit_begin_1005a390]
        pop ecx
    branch_67ec:
        and dword ptr [eax], 0h
        mov eax, dword ptr [rts_onexit_begin_1005a390]
        mov dword ptr [rts_onexit_end_1005a38c], eax
        ret
    }
}

}
