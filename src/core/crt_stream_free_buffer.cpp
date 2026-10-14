#include "crt_descriptor_state.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) void __cdecl crt_free_stream_buffer_006d43b5(CrtStream*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        mov eax, dword ptr [esi + 0xc]
        test al, -0x7d
        je crtio_6d43de
        test al, 0x8
        je crtio_6d43de
        push dword ptr [esi + 0x8]
        call crt_free_006c6751
        and word ptr [esi + 0xc], 0xfbf7
        xor eax, eax
        pop ecx
        mov dword ptr [esi], eax
        mov dword ptr [esi + 0x8], eax
        mov dword ptr [esi + 0x4], eax
    crtio_6d43de:
        pop esi
        ret
    }
}

}

