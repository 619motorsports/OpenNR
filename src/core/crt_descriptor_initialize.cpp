#include "crt_descriptor_startup.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) void __cdecl initialize_crt_descriptors_006d0ba0() {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x48
        push ebx
        push esi
        push edi
        push 0x480
        call crt_allocate_006c683a
        mov esi, eax
        pop ecx
        test esi, esi
        jne crtinit_6d0bc2
        push 0x1b
        call crt_message_exit_006c6708
        pop ecx
    crtinit_6d0bc2:
        mov dword ptr [crt_descriptor_blocks_00faeb80], esi
        mov dword ptr [crt_descriptor_count_00faec80], 0x20
        lea eax, [esi + 0x480]
    crtinit_6d0bd8:
        cmp esi, eax
        jae crtinit_6d0bfa
        and byte ptr [esi + 0x4], 0x0
        or dword ptr [esi], -0x1
        and dword ptr [esi + 0x8], 0x0
        mov byte ptr [esi + 0x5], 0xa
        mov eax, dword ptr [crt_descriptor_blocks_00faeb80]
        add esi, 0x24
        add eax, 0x480
        jmp crtinit_6d0bd8
    crtinit_6d0bfa:
        lea eax, [ebp - 0x48]
        push eax
        call dword ptr [GetStartupInfoA]
        cmp word ptr [ebp - 0x16], 0x0
        je crtinit_6d0ce0
        mov eax, dword ptr [ebp - 0x14]
        test eax, eax
        je crtinit_6d0ce0
        mov edi, dword ptr [eax]
        lea ebx, [eax + 0x4]
        lea eax, [ebx + edi]
        mov dword ptr [ebp - 0x4], eax
        mov eax, 0x800
        cmp edi, eax
        jl crtinit_6d0c30
        mov edi, eax
    crtinit_6d0c30:
        cmp dword ptr [crt_descriptor_count_00faec80], edi
        jge crtinit_6d0c8e
        mov esi, offset crt_descriptor_blocks_00faeb80 + 4
    crtinit_6d0c3d:
        push 0x480
        call crt_allocate_006c683a
        test eax, eax
        pop ecx
        je crtinit_6d0c88
        add dword ptr [crt_descriptor_count_00faec80], 0x20
        mov dword ptr [esi], eax
        lea ecx, [eax + 0x480]
    crtinit_6d0c5b:
        cmp eax, ecx
        jae crtinit_6d0c7b
        and byte ptr [eax + 0x4], 0x0
        or dword ptr [eax], -0x1
        and dword ptr [eax + 0x8], 0x0
        mov byte ptr [eax + 0x5], 0xa
        mov ecx, dword ptr [esi]
        add eax, 0x24
        add ecx, 0x480
        jmp crtinit_6d0c5b
    crtinit_6d0c7b:
        add esi, 0x4
        cmp dword ptr [crt_descriptor_count_00faec80], edi
        jl crtinit_6d0c3d
        jmp crtinit_6d0c8e
    crtinit_6d0c88:
        mov edi, dword ptr [crt_descriptor_count_00faec80]
    crtinit_6d0c8e:
        xor esi, esi
        test edi, edi
        jle crtinit_6d0ce0
    crtinit_6d0c94:
        mov eax, dword ptr [ebp - 0x4]
        mov ecx, dword ptr [eax]
        cmp ecx, -0x1
        je crtinit_6d0cd6
        mov al, byte ptr [ebx]
        test al, 0x1
        je crtinit_6d0cd6
        test al, 0x8
        jne crtinit_6d0cb3
        push ecx
        call dword ptr [GetFileType]
        test eax, eax
        je crtinit_6d0cd6
    crtinit_6d0cb3:
        mov ecx, esi
        mov eax, esi
        sar ecx, 0x5
        and eax, 0x1f
        mov ecx, dword ptr [4*ecx + crt_descriptor_blocks_00faeb80]
        lea eax, [eax + 8*eax]
        lea eax, [ecx + 4*eax]
        mov ecx, dword ptr [ebp - 0x4]
        mov ecx, dword ptr [ecx]
        mov dword ptr [eax], ecx
        mov cl, byte ptr [ebx]
        mov byte ptr [eax + 0x4], cl
    crtinit_6d0cd6:
        add dword ptr [ebp - 0x4], 0x4
        inc esi
        inc ebx
        cmp esi, edi
        jl crtinit_6d0c94
    crtinit_6d0ce0:
        xor ebx, ebx
    crtinit_6d0ce2:
        mov ecx, dword ptr [crt_descriptor_blocks_00faeb80]
        lea eax, [ebx + 8*ebx]
        cmp dword ptr [ecx + 4*eax], -0x1
        lea esi, [ecx + 4*eax]
        jne crtinit_6d0d41
        test ebx, ebx
        mov byte ptr [esi + 0x4], -0x7f
        jne crtinit_6d0d01
        push -0xa
        pop eax
        jmp crtinit_6d0d0b
    crtinit_6d0d01:
        mov eax, ebx
        dec eax
        neg eax
        sbb eax, eax
        add eax, -0xb
    crtinit_6d0d0b:
        push eax
        call dword ptr [GetStdHandle]
        mov edi, eax
        cmp edi, -0x1
        je crtinit_6d0d30
        push edi
        call dword ptr [GetFileType]
        test eax, eax
        je crtinit_6d0d30
        and eax, 0xff
        mov dword ptr [esi], edi
        cmp eax, 0x2
        jne crtinit_6d0d36
    crtinit_6d0d30:
        or byte ptr [esi + 0x4], 0x40
        jmp crtinit_6d0d45
    crtinit_6d0d36:
        cmp eax, 0x3
        jne crtinit_6d0d45
        or byte ptr [esi + 0x4], 0x8
        jmp crtinit_6d0d45
    crtinit_6d0d41:
        or byte ptr [esi + 0x4], -0x80
    crtinit_6d0d45:
        inc ebx
        cmp ebx, 0x3
        jl crtinit_6d0ce2
        push dword ptr [crt_descriptor_count_00faec80]
        call dword ptr [SetHandleCount]
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}

}

