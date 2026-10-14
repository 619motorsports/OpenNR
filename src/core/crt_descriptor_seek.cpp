#include "crt_descriptor_state.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) DWORD __cdecl crt_seek_descriptor_locked_006d475f(std::int32_t, LONG, DWORD) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        push edi
        push esi
        call crt_descriptor_handle_006d7c3f
        cmp eax, -0x1
        pop ecx
        jne crtio_6d477e
        call thread_errno_006d0586
        mov dword ptr [eax], 0x9
        jmp crtio_6d47ab
    crtio_6d477e:
        push dword ptr [esp + 0x14]
        push 0x0
        push dword ptr [esp + 0x18]
        push eax
        call dword ptr [SetFilePointer]
        mov edi, eax
        cmp edi, -0x1
        jne crtio_6d479e
        call dword ptr [GetLastError]
        jmp crtio_6d47a0
    crtio_6d479e:
        xor eax, eax
    crtio_6d47a0:
        test eax, eax
        je crtio_6d47b0
        push eax
        call map_thread_error_006d0513
        pop ecx
    crtio_6d47ab:
        or eax, -0x1
        jmp crtio_6d47cf
    crtio_6d47b0:
        mov ecx, esi
        and esi, 0x1f
        sar ecx, 0x5
        mov eax, esi
        mov ecx, dword ptr [4*ecx + crt_descriptor_blocks_00faeb80]
        lea eax, [eax + 8*eax]
        and byte ptr [ecx + 4*eax + 0x4], -0x3
        lea eax, [ecx + 4*eax + 0x4]
        mov eax, edi
    crtio_6d47cf:
        pop edi
        pop esi
        ret
    }
}

}

