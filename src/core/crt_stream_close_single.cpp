#include "crt_descriptor_state.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_close_stream_006c8c99(CrtStream*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        push edi
        or edi, -0x1
        test byte ptr [esi + 0xc], 0x40
        je crtio_6c8cae
        and dword ptr [esi + 0xc], 0x0
        jmp crtio_6c8cc5
    crtio_6c8cae:
        push esi
        call crt_lock_stream_006c7c8c
        push esi
        call crt_close_stream_locked_006c8cca
        push esi
        mov edi, eax
        call crt_unlock_stream_006c7cde
        add esp, 0xc
    crtio_6c8cc5:
        mov eax, edi
        pop edi
        pop esi
        ret
    }
}

__declspec(naked) std::int32_t __cdecl crt_close_stream_locked_006c8cca(CrtStream*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        push edi
        or edi, -0x1
        test byte ptr [esi + 0xc], -0x7d
        je crtio_6c8d0d
        push esi
        call crt_flush_buffer_006d2f4a
        push esi
        mov edi, eax
        call crt_free_stream_buffer_006d43b5
        push dword ptr [esi + 0x10]
        call crt_close_descriptor_006d42d5
        add esp, 0xc
        test eax, eax
        jge crtio_6c8cfb
        or edi, -0x1
        jmp crtio_6c8d0d
    crtio_6c8cfb:
        mov eax, dword ptr [esi + 0x1c]
        test eax, eax
        je crtio_6c8d0d
        push eax
        call crt_free_006c6751
        and dword ptr [esi + 0x1c], 0x0
        pop ecx
    crtio_6c8d0d:
        and dword ptr [esi + 0xc], 0x0
        mov eax, edi
        pop edi
        pop esi
        ret
    }
}

}

