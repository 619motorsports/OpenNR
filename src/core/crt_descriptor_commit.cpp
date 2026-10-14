#include "crt_descriptor_state.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_commit_descriptor_006d7641(std::int32_t) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 0x8]
        cmp ebx, dword ptr [crt_descriptor_count_00faec80]
        push esi
        push edi
        jae crtio_6d76c2
        mov eax, ebx
        sar eax, 0x5
        lea edi, [4*eax + crt_descriptor_blocks_00faeb80]
        mov eax, ebx
        and eax, 0x1f
        lea esi, [eax + 8*eax]
        mov eax, dword ptr [edi]
        shl esi, 0x2
        test byte ptr [eax + esi + 0x4], 0x1
        je crtio_6d76c2
        push ebx
        call crt_lock_descriptor_006d7d28
        mov eax, dword ptr [edi]
        pop ecx
        test byte ptr [eax + esi + 0x4], 0x1
        je crtio_6d76a9
        push ebx
        call crt_descriptor_handle_006d7c3f
        pop ecx
        push eax
        call dword ptr [FlushFileBuffers]
        test eax, eax
        jne crtio_6d769c
        call dword ptr [GetLastError]
        mov esi, eax
        jmp crtio_6d769e
    crtio_6d769c:
        xor esi, esi
    crtio_6d769e:
        test esi, esi
        je crtio_6d76b7
        call thread_dos_errno_006d058f
        mov dword ptr [eax], esi
    crtio_6d76a9:
        call thread_errno_006d0586
        mov dword ptr [eax], 0x9
        or esi, -0x1
    crtio_6d76b7:
        push ebx
        call crt_unlock_descriptor_006d7d87
        pop ecx
        mov eax, esi
        jmp crtio_6d76d0
    crtio_6d76c2:
        call thread_errno_006d0586
        mov dword ptr [eax], 0x9
        or eax, -0x1
    crtio_6d76d0:
        pop edi
        pop esi
        pop ebx
        ret
    }
}

}

