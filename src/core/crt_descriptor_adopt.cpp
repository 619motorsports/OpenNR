#include "crt_descriptor_startup.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl adopt_crt_descriptor_handle_006d7c81(HANDLE, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        xor bl, bl
        test byte ptr [ebp + 0xc], 0x8
        push esi
        je crtinit_6d7c91
        add bl, 0x20
    crtinit_6d7c91:
        test byte ptr [ebp + 0xd], 0x40
        je crtinit_6d7c9a
        or bl, -0x80
    crtinit_6d7c9a:
        test byte ptr [ebp + 0xc], -0x80
        je crtinit_6d7ca3
        or bl, 0x10
    crtinit_6d7ca3:
        push dword ptr [ebp + 0x8]
        call dword ptr [GetFileType]
        test eax, eax
        jne crtinit_6d7cbf
        call dword ptr [GetLastError]
        push eax
        call map_thread_error_006d0513
        pop ecx
        jmp crtinit_6d7cf0
    crtinit_6d7cbf:
        cmp eax, 0x2
        jne crtinit_6d7cc9
        or bl, 0x40
        jmp crtinit_6d7cd1
    crtinit_6d7cc9:
        cmp eax, 0x3
        jne crtinit_6d7cd1
        or bl, 0x8
    crtinit_6d7cd1:
        call allocate_crt_descriptor_006d7a21
        mov esi, eax
        cmp esi, -0x1
        jne crtinit_6d7cf5
        call thread_errno_006d0586
        mov dword ptr [eax], 0x18
        call thread_dos_errno_006d058f
        and dword ptr [eax], 0x0
    crtinit_6d7cf0:
        or eax, -0x1
        jmp crtinit_6d7d24
    crtinit_6d7cf5:
        push dword ptr [ebp + 0x8]
        push esi
        call assign_crt_descriptor_handle_006d7b44
        mov ecx, esi
        mov eax, esi
        sar ecx, 0x5
        and eax, 0x1f
        or bl, 0x1
        mov ecx, dword ptr [4*ecx + crt_descriptor_blocks_00faeb80]
        push esi
        lea eax, [eax + 8*eax]
        mov byte ptr [ecx + 4*eax + 0x4], bl
        call crt_unlock_descriptor_006d7d87
        add esp, 0xc
        mov eax, esi
    crtinit_6d7d24:
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

}

