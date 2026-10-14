#include "crt_descriptor_state.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) void __cdecl crt_lock_stream_006c7c8c(CrtStream*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov ecx, offset crt_static_streams_0075cc90
        cmp eax, ecx
        jb crtio_6c7cb0
        cmp eax, offset crt_static_streams_0075cc90 + 0x260
        ja crtio_6c7cb0
        sub eax, ecx
        sar eax, 0x5
        add eax, 0x1c
        push eax
        call crt_lock_006d0236
        pop ecx
        ret
    crtio_6c7cb0:
        add eax, 0x20
        push eax
        call dword ptr [EnterCriticalSection]
        ret
    }
}

__declspec(naked) void __cdecl crt_unlock_stream_006c7cde(CrtStream*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov ecx, offset crt_static_streams_0075cc90
        cmp eax, ecx
        jb crtio_6c7d02
        cmp eax, offset crt_static_streams_0075cc90 + 0x260
        ja crtio_6c7d02
        sub eax, ecx
        sar eax, 0x5
        add eax, 0x1c
        push eax
        call crt_unlock_006d0297
        pop ecx
        ret
    crtio_6c7d02:
        add eax, 0x20
        push eax
        call dword ptr [LeaveCriticalSection]
        ret
    }
}

}

