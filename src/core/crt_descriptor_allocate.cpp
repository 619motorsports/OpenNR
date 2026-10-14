#include "crt_descriptor_startup.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl allocate_crt_descriptor_006d7a21() {
    __asm {
        push ecx
        push ecx
        push ebx
        push ebp
        push esi
        push edi
        push 0x12
        or edi, -0x1
        call crt_lock_006d0236
        xor ebx, ebx
        pop ecx
        mov dword ptr [esp + 0x10], ebx
        mov dword ptr [esp + 0x14], ebx
        mov ebp, offset crt_descriptor_blocks_00faeb80
    crtinit_6d7a41:
        mov esi, dword ptr [ebp]
        test esi, esi
        je crtinit_6d7ae5
        lea eax, [esi + 0x480]
    crtinit_6d7a52:
        cmp esi, eax
        jae crtinit_6d7aca
        test byte ptr [esi + 0x4], 0x1
        jne crtinit_6d7aa0
        cmp dword ptr [esi + 0x8], 0x0
        jne crtinit_6d7a85
        push 0x11
        call crt_lock_006d0236
        cmp dword ptr [esi + 0x8], 0x0
        pop ecx
        jne crtinit_6d7a7d
        lea eax, [esi + 0xc]
        push eax
        call dword ptr [InitializeCriticalSection]
        inc dword ptr [esi + 0x8]
    crtinit_6d7a7d:
        push 0x11
        call crt_unlock_006d0297
        pop ecx
    crtinit_6d7a85:
        lea ebx, [esi + 0xc]
        push ebx
        call dword ptr [EnterCriticalSection]
        test byte ptr [esi + 0x4], 0x1
        je crtinit_6d7aad
        push ebx
        call dword ptr [LeaveCriticalSection]
        mov ebx, dword ptr [esp + 0x10]
    crtinit_6d7aa0:
        mov eax, dword ptr [ebp]
        add esi, 0x24
        add eax, 0x480
        jmp crtinit_6d7a52
    crtinit_6d7aad:
        or dword ptr [esi], -0x1
        mov eax, esi
        sub eax, dword ptr [ebp]
        push 0x24
        pop ecx
        cdq
        idiv ecx
        mov edi, eax
        add edi, dword ptr [esp + 0x14]
        cmp edi, -0x1
        jne crtinit_6d7b33
        mov ebx, dword ptr [esp + 0x10]
    crtinit_6d7aca:
        add dword ptr [esp + 0x14], 0x20
        add ebp, 0x4
        inc ebx
        cmp ebp, offset crt_descriptor_blocks_00faeb80 + 0x100
        mov dword ptr [esp + 0x10], ebx
        jl crtinit_6d7a41
        jmp crtinit_6d7b33
    crtinit_6d7ae5:
        mov esi, 0x480
        push esi
        call crt_allocate_006c683a
        test eax, eax
        pop ecx
        je crtinit_6d7b33
        add dword ptr [crt_descriptor_count_00faec80], 0x20
        lea ecx, [4*ebx + crt_descriptor_blocks_00faeb80]
        lea edx, [eax + 0x480]
        mov dword ptr [ecx], eax
    crtinit_6d7b0b:
        cmp eax, edx
        jae crtinit_6d7b27
        and byte ptr [eax + 0x4], 0x0
        or dword ptr [eax], -0x1
        and dword ptr [eax + 0x8], 0x0
        mov byte ptr [eax + 0x5], 0xa
        mov edx, dword ptr [ecx]
        add eax, 0x24
        add edx, esi
        jmp crtinit_6d7b0b
    crtinit_6d7b27:
        shl ebx, 0x5
        mov edi, ebx
        push edi
        call crt_lock_descriptor_006d7d28
        pop ecx
    crtinit_6d7b33:
        push 0x12
        call crt_unlock_006d0297
        pop ecx
        mov eax, edi
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        pop ecx
        ret
    }
}

}

