#include "crt_descriptor_state.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_write_descriptor_006d3dac(std::int32_t, const void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        cmp esi, dword ptr [crt_descriptor_count_00faec80]
        jae crtio_6d3df9
        mov ecx, esi
        mov eax, esi
        sar ecx, 0x5
        and eax, 0x1f
        mov ecx, dword ptr [4*ecx + crt_descriptor_blocks_00faeb80]
        lea eax, [eax + 8*eax]
        test byte ptr [ecx + 4*eax + 0x4], 0x1
        je crtio_6d3df9
        push edi
        push esi
        call crt_lock_descriptor_006d7d28
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        push esi
        call crt_write_descriptor_locked_006d3e11
        push esi
        mov edi, eax
        call crt_unlock_descriptor_006d7d87
        add esp, 0x14
        mov eax, edi
        pop edi
        pop esi
        ret
    crtio_6d3df9:
        call thread_errno_006d0586
        mov dword ptr [eax], 0x9
        call thread_dos_errno_006d058f
        and dword ptr [eax], 0x0
        or eax, -0x1
        pop esi
        ret
    }
}

__declspec(naked) std::int32_t __cdecl crt_write_descriptor_locked_006d3e11(std::int32_t, const void*, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x414
        push ebx
        push esi
        push edi
        xor edi, edi
        cmp dword ptr [ebp + 0x10], edi
        mov dword ptr [ebp - 0x8], edi
        mov dword ptr [ebp - 0x10], edi
        jne crtio_6d3e31
    crtio_6d3e2a:
        xor eax, eax
        jmp crtio_6d3f97
    crtio_6d3e31:
        mov eax, dword ptr [ebp + 0x8]
        sar eax, 0x5
        lea ebx, [4*eax + crt_descriptor_blocks_00faeb80]
        mov eax, dword ptr [ebp + 0x8]
        and eax, 0x1f
        lea esi, [eax + 8*eax]
        mov eax, dword ptr [ebx]
        shl esi, 0x2
        test byte ptr [eax + esi + 0x4], 0x20
        je crtio_6d3e61
        push 0x2
        push edi
        push dword ptr [ebp + 0x8]
        call crt_seek_descriptor_locked_006d475f
        add esp, 0xc
    crtio_6d3e61:
        mov eax, dword ptr [ebx]
        add eax, esi
        test byte ptr [eax + 0x4], -0x80
        je crtio_6d3f30
        mov eax, dword ptr [ebp + 0xc]
        cmp dword ptr [ebp + 0x10], edi
        mov dword ptr [ebp - 0x4], eax
        mov dword ptr [ebp + 0x8], edi
        jbe crtio_6d3f6b
    crtio_6d3e81:
        lea eax, [ebp - 0x414]
    crtio_6d3e87:
        mov ecx, dword ptr [ebp - 0x4]
        sub ecx, dword ptr [ebp + 0xc]
        cmp ecx, dword ptr [ebp + 0x10]
        jae crtio_6d3ebb
        mov ecx, dword ptr [ebp - 0x4]
        inc dword ptr [ebp - 0x4]
        mov cl, byte ptr [ecx]
        cmp cl, 0xa
        jne crtio_6d3ea6
        inc dword ptr [ebp - 0x10]
        mov byte ptr [eax], 0xd
        inc eax
    crtio_6d3ea6:
        mov byte ptr [eax], cl
        inc eax
        mov ecx, eax
        lea edx, [ebp - 0x414]
        sub ecx, edx
        cmp ecx, 0x400
        jl crtio_6d3e87
    crtio_6d3ebb:
        mov edi, eax
        lea eax, [ebp - 0x414]
        sub edi, eax
        lea eax, [ebp - 0xc]
        push 0x0
        push eax
        lea eax, [ebp - 0x414]
        push edi
        push eax
        mov eax, dword ptr [ebx]
        push dword ptr [eax + esi]
        call dword ptr [WriteFile]
        test eax, eax
        je crtio_6d3f25
        mov eax, dword ptr [ebp - 0xc]
        add dword ptr [ebp - 0x8], eax
        cmp eax, edi
        jl crtio_6d3ef7
        mov eax, dword ptr [ebp - 0x4]
        sub eax, dword ptr [ebp + 0xc]
        cmp eax, dword ptr [ebp + 0x10]
        jb crtio_6d3e81
    crtio_6d3ef7:
        xor edi, edi
    crtio_6d3ef9:
        mov eax, dword ptr [ebp - 0x8]
        cmp eax, edi
        jne crtio_6d3f94
        cmp dword ptr [ebp + 0x8], edi
        je crtio_6d3f6b
        push 0x5
        pop esi
        cmp dword ptr [ebp + 0x8], esi
        jne crtio_6d3f5d
        call thread_errno_006d0586
        mov dword ptr [eax], 0x9
        call thread_dos_errno_006d058f
        mov dword ptr [eax], esi
        jmp crtio_6d3f66
    crtio_6d3f25:
        call dword ptr [GetLastError]
        mov dword ptr [ebp + 0x8], eax
        jmp crtio_6d3ef7
    crtio_6d3f30:
        lea ecx, [ebp - 0xc]
        push edi
        push ecx
        push dword ptr [ebp + 0x10]
        push dword ptr [ebp + 0xc]
        push dword ptr [eax]
        call dword ptr [WriteFile]
        test eax, eax
        je crtio_6d3f52
        mov eax, dword ptr [ebp - 0xc]
        mov dword ptr [ebp + 0x8], edi
        mov dword ptr [ebp - 0x8], eax
        jmp crtio_6d3ef9
    crtio_6d3f52:
        call dword ptr [GetLastError]
        mov dword ptr [ebp + 0x8], eax
        jmp crtio_6d3ef9
    crtio_6d3f5d:
        push dword ptr [ebp + 0x8]
        call map_thread_error_006d0513
        pop ecx
    crtio_6d3f66:
        or eax, -0x1
        jmp crtio_6d3f97
    crtio_6d3f6b:
        mov eax, dword ptr [ebx]
        test byte ptr [eax + esi + 0x4], 0x40
        je crtio_6d3f80
        mov eax, dword ptr [ebp + 0xc]
        cmp byte ptr [eax], 0x1a
        je crtio_6d3e2a
    crtio_6d3f80:
        call thread_errno_006d0586
        mov dword ptr [eax], 0x1c
        call thread_dos_errno_006d058f
        mov dword ptr [eax], edi
        jmp crtio_6d3f66
    crtio_6d3f94:
        sub eax, dword ptr [ebp - 0x10]
    crtio_6d3f97:
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}

}

