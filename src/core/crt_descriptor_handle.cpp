#include "crt_descriptor_state.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) HANDLE __cdecl crt_descriptor_handle_006d7c3f(std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        cmp eax, dword ptr [crt_descriptor_count_00faec80]
        jae crtio_6d7c6a
        mov ecx, eax
        and eax, 0x1f
        sar ecx, 0x5
        lea eax, [eax + 8*eax]
        mov ecx, dword ptr [4*ecx + crt_descriptor_blocks_00faeb80]
        test byte ptr [ecx + 4*eax + 0x4], 0x1
        lea eax, [ecx + 4*eax]
        je crtio_6d7c6a
        mov eax, dword ptr [eax]
        ret
    crtio_6d7c6a:
        call thread_errno_006d0586
        mov dword ptr [eax], 0x9
        call thread_dos_errno_006d058f
        and dword ptr [eax], 0x0
        or eax, -0x1
        ret
    }
}

__declspec(naked) std::int32_t __cdecl crt_clear_descriptor_handle_006d7bc0(std::int32_t) {
    __asm {
        mov ecx, dword ptr [esp + 0x4]
        push esi
        cmp ecx, dword ptr [crt_descriptor_count_00faec80]
        push edi
        jae crtio_6d7c26
        mov eax, ecx
        sar eax, 0x5
        lea edi, [4*eax + crt_descriptor_blocks_00faeb80]
        mov eax, ecx
        and eax, 0x1f
        lea esi, [eax + 8*eax]
        mov eax, dword ptr [edi]
        shl esi, 0x2
        add eax, esi
        test byte ptr [eax + 0x4], 0x1
        je crtio_6d7c26
        cmp dword ptr [eax], -0x1
        je crtio_6d7c26
        cmp dword ptr [crt_application_type_0075cc24], 0x1
        jne crtio_6d7c1c
        xor eax, eax
        sub ecx, eax
        je crtio_6d7c13
        dec ecx
        je crtio_6d7c0e
        dec ecx
        jne crtio_6d7c1c
        push eax
        push -0xc
        jmp crtio_6d7c16
    crtio_6d7c0e:
        push eax
        push -0xb
        jmp crtio_6d7c16
    crtio_6d7c13:
        push eax
        push -0xa
    crtio_6d7c16:
        call dword ptr [SetStdHandle]
    crtio_6d7c1c:
        mov eax, dword ptr [edi]
        or dword ptr [eax + esi], -0x1
        xor eax, eax
        jmp crtio_6d7c3c
    crtio_6d7c26:
        call thread_errno_006d0586
        mov dword ptr [eax], 0x9
        call thread_dos_errno_006d058f
        and dword ptr [eax], 0x0
        or eax, -0x1
    crtio_6d7c3c:
        pop edi
        pop esi
        ret
    }
}

}

