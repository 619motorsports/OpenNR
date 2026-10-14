#include "context_protected_values.h"
#include "core/game_main.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr2003::core::rdtsc_005cfcfc;

__declspec(naked) double __fastcall store_protected_float_0051c3f0(void*, void*, const float*) {
    __asm {
        sub esp, 0x8
        push ebx
        push ebp
        push esi
        mov esi, ecx
        push edi
        lea eax, [esi + 0xc]
        push eax
        mov dword ptr [esp + 0x18], eax
        call lock_protected_005f5890
        mov eax, dword ptr [esi + 0x4]
        mov edi, dword ptr [protected_mask_00f72118]
        mov ecx, dword ptr [esi]
        lea edx, [esp + 0x14]
        mov eax, dword ptr [eax]
        add esp, 0x4
        xor eax, edi
        mov dword ptr [esp + 0x10], eax
        mov eax, dword ptr [edx]
        cmp eax, dword ptr [ecx]
        je protected_51c434
    protected_51c426:
        call rdtsc_005cfcfc
        test eax, eax
        mov dword ptr [protected_fault_00f7212c], eax
        je protected_51c426
    protected_51c434:
        call rdtsc_005cfcfc
        and eax, 0x3f
        xor edx, edx
        or eax, edx
        jne protected_51c44c
        mov edi, dword ptr [esi + 0x8]
        call rdtsc_005cfcfc
        mov dword ptr [edi], eax
    protected_51c44c:
        mov eax, dword ptr [esi + 0x8]
        mov ebp, dword ptr [esp + 0x1c]
        mov ecx, dword ptr [esi]
        mov edx, dword ptr [eax]
        mov edi, dword ptr [ebp]
        xor edx, edi
        mov dword ptr [ecx], edx
        mov eax, dword ptr [esi]
        mov edx, dword ptr [protected_mask_00f72118]
        mov ecx, dword ptr [esi + 0x4]
        mov eax, dword ptr [eax]
        xor eax, edx
        mov dword ptr [ecx], eax
        call rdtsc_005cfcfc
        and eax, 0x3ff
        xor edx, edx
        or eax, edx
        jne protected_51c4dc
        mov al, byte ptr [protected_pool_ready_00f7212a]
        mov ebx, dword ptr [esi + 0x8]
        test al, al
        jne protected_51c4b6
        push 0x5
        push 0x1800
        push offset protected_pool_storage_00f70918
        mov ecx, offset protected_pool_00f6eafc
        call initialize_protected_pool_004f6a80
        push 0x4
        push offset protected_mask_00f72118
        mov ecx, esi
        mov byte ptr [protected_pool_ready_00f7212a], 0x1
        call refill_key_004f68c0
    protected_51c4b6:
        mov ecx, dword ptr [ebx]
        mov dword ptr [esp + 0x1c], ecx
        mov ecx, offset protected_pool_00f6eafc
        call allocate_protected_cell_004f6900
        push ebx
        mov ecx, offset protected_pool_00f6eafc
        mov edi, eax
        call free_protected_cell_004f69a0
        mov edx, dword ptr [esp + 0x1c]
        mov dword ptr [edi], edx
        mov dword ptr [esi + 0x8], edi
    protected_51c4dc:
        call rdtsc_005cfcfc
        and eax, 0x1ff
        xor edx, edx
        or eax, edx
        jne protected_51c547
        mov al, byte ptr [protected_pool_ready_00f7212a]
        mov ebx, dword ptr [esi]
        test al, al
        jne protected_51c522
        push 0x5
        push 0x1800
        push offset protected_pool_storage_00f70918
        mov ecx, offset protected_pool_00f6eafc
        call initialize_protected_pool_004f6a80
        push 0x4
        push offset protected_mask_00f72118
        mov ecx, esi
        mov byte ptr [protected_pool_ready_00f7212a], 0x1
        call refill_key_004f68c0
    protected_51c522:
        mov eax, dword ptr [ebx]
        mov ecx, offset protected_pool_00f6eafc
        mov dword ptr [esp + 0x1c], eax
        call allocate_protected_cell_004f6900
        push ebx
        mov ecx, offset protected_pool_00f6eafc
        mov edi, eax
        call free_protected_cell_004f69a0
        mov ecx, dword ptr [esp + 0x1c]
        mov dword ptr [edi], ecx
        mov dword ptr [esi], edi
    protected_51c547:
        call rdtsc_005cfcfc
        and eax, 0x7ff
        xor edx, edx
        or eax, edx
        jne protected_51c5b2
        mov al, byte ptr [protected_pool_ready_00f7212a]
        mov edi, dword ptr [esi + 0x4]
        test al, al
        jne protected_51c58a
        push 0x5
        push 0x1800
        push offset protected_pool_storage_00f70918
        mov ecx, offset protected_pool_00f6eafc
        call initialize_protected_pool_004f6a80
        mov byte ptr [protected_pool_ready_00f7212a], 0x1
        call rdtsc_005cfcfc
        mov dword ptr [protected_mask_00f72118], eax
    protected_51c58a:
        mov edx, dword ptr [edi]
        mov ecx, offset protected_pool_00f6eafc
        mov dword ptr [esp + 0x1c], edx
        mov ebx, edi
        call allocate_protected_cell_004f6900
        push ebx
        mov ecx, offset protected_pool_00f6eafc
        mov edi, eax
        call free_protected_cell_004f69a0
        mov eax, dword ptr [esp + 0x1c]
        mov dword ptr [edi], eax
        mov dword ptr [esi + 0x4], edi
    protected_51c5b2:
        mov ecx, dword ptr [esp + 0x14]
        push ecx
        call unlock_protected_005f58a0
        fld dword ptr [ebp]
        add esp, 0x4
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0x8
        ret 0x4
    }
}

}

