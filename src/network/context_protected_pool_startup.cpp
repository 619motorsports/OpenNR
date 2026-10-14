#include "context_protected.h"
#include "core/game_main.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr2003::core::rdtsc_005cfcfc;

__declspec(naked) void __fastcall initialize_protected_storage_004f67d0(void*) {
    __asm {
        mov al, byte ptr [protected_pool_ready_00f7212a]
        push ebx
        xor ebx, ebx
        cmp al, bl
        jne pool_4f68b0
        push esi
        xor ecx, ecx
        mov dword ptr [protected_pool_00f6eafc], 0x4
        mov dword ptr [protected_pool_00f6eafc + 0x8], offset protected_pool_storage_00f70918
        mov dword ptr [protected_pool_00f6eafc + 0x4], 0x5
        mov esi, offset protected_pool_storage_00f70918 + 0x3C
        xor eax, eax
    pool_4f6808:
        mov edx, dword ptr [protected_pool_00f6eafc + 0x8]
        inc ecx
        mov dword ptr [eax + edx], 0xffffffff
        mov edx, dword ptr [protected_pool_00f6eafc + 0x8]
        mov dword ptr [eax + edx + 0x8], ebx
        mov edx, dword ptr [protected_pool_00f6eafc + 0x8]
        mov dword ptr [eax + edx + 0x4], ebx
        mov edx, dword ptr [protected_pool_00f6eafc + 0x4]
        add eax, 0xc
        cmp ecx, edx
        jl pool_4f6808
        mov ecx, dword ptr [protected_pool_00f6eafc]
        mov eax, 0x17c4
        cdq
        idiv ecx
        xor edx, edx
        imul eax, ecx
        add eax, offset protected_pool_storage_00f70918 + 0x3C
        cmp eax, offset protected_pool_storage_00f70918 + 0x3C
        jbe pool_4f689e
        push ebp
        push edi
    pool_4f6858:
        mov edi, dword ptr [protected_pool_00f6eafc + 0x8]
        lea ecx, [edx + 2*edx]
        shl ecx, 0x2
        mov edi, dword ptr [ecx + edi + 0x8]
        mov dword ptr [esi], edi
        mov edi, dword ptr [protected_pool_00f6eafc + 0x8]
        mov dword ptr [ecx + edi + 0x8], esi
        mov edi, dword ptr [protected_pool_00f6eafc + 0x8]
        mov ebp, dword ptr [ecx + edi + 0x4]
        inc ebp
        mov dword ptr [ecx + edi + 0x4], ebp
        mov ebp, dword ptr [protected_pool_00f6eafc]
        mov ecx, dword ptr [protected_pool_00f6eafc + 0x4]
        add esi, ebp
        inc edx
        cmp edx, ecx
        jne pool_4f6898
        xor edx, edx
    pool_4f6898:
        cmp esi, eax
        jb pool_4f6858
        pop edi
        pop ebp
    pool_4f689e:
        mov byte ptr [protected_pool_ready_00f7212a], 0x1
        call rdtsc_005cfcfc
        mov dword ptr [protected_mask_00f72118], eax
        pop esi
    pool_4f68b0:
        pop ebx
        ret
    }
}

}

