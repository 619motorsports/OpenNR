#include "crt_descriptor_startup.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl assign_crt_descriptor_handle_006d7b44(std::int32_t, HANDLE) {
    __asm {
        mov ecx, dword ptr [esp + 0x4]
        push esi
        cmp ecx, dword ptr [crt_descriptor_count_00faec80]
        push edi
        jae crtinit_6d7ba7
        mov eax, ecx
        sar eax, 0x5
        lea edi, [4*eax + crt_descriptor_blocks_00faeb80]
        mov eax, ecx
        and eax, 0x1f
        lea esi, [eax + 8*eax]
        mov eax, dword ptr [edi]
        shl esi, 0x2
        cmp dword ptr [eax + esi], -0x1
        jne crtinit_6d7ba7
        cmp dword ptr [crt_application_type_0075cc24], 0x1
        push ebx
        mov ebx, dword ptr [esp + 0x14]
        jne crtinit_6d7b9d
        sub ecx, 0x0
        je crtinit_6d7b94
        dec ecx
        je crtinit_6d7b8f
        dec ecx
        jne crtinit_6d7b9d
        push ebx
        push -0xc
        jmp crtinit_6d7b97
    crtinit_6d7b8f:
        push ebx
        push -0xb
        jmp crtinit_6d7b97
    crtinit_6d7b94:
        push ebx
        push -0xa
    crtinit_6d7b97:
        call dword ptr [SetStdHandle]
    crtinit_6d7b9d:
        mov eax, dword ptr [edi]
        mov dword ptr [eax + esi], ebx
        xor eax, eax
        pop ebx
        jmp crtinit_6d7bbd
    crtinit_6d7ba7:
        call thread_errno_006d0586
        mov dword ptr [eax], 0x9
        call thread_dos_errno_006d058f
        and dword ptr [eax], 0x0
        or eax, -0x1
    crtinit_6d7bbd:
        pop edi
        pop esi
        ret
    }
}

}

