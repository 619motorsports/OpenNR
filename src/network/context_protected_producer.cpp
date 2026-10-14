#include "context_protected.h"
#include "core/game_main.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr2003::core::rdtsc_005cfcfc;

__declspec(naked) void __cdecl initialize_protected_contexts_005c2060() {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0xc
        push ebx
        push esi
        push edi
        mov esi, offset socket_context_storage_00f0d698 + 0x5A
        mov dword ptr [ebp - 0x4], 0x2c
        xor ebx, ebx
    producer_5c2077:
        cmp byte ptr [protected_pool_ready_00f7212a], bl
        jne producer_5c20aa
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
    producer_5c20aa:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        xor edx, edx
        cmp eax, ebx
        jle producer_5c2100
        xor ecx, ecx
    producer_5c20b7:
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        add eax, ecx
        mov dword ptr [ebp - 0x8], eax
        mov eax, dword ptr [ebp - 0x8]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je producer_5c20cf
        dec eax
    producer_5c20cf:
        mov dword ptr [ebp - 0xc], eax
        mov eax, dword ptr [ebp - 0xc]
        cmp eax, ebx
        mov eax, dword ptr [protected_pool_00f6eafc + 0x8]
        je producer_5c20e8
        cmp dword ptr [ecx + eax + 0x8], ebx
        jne producer_5c2172
    producer_5c20e8:
        add eax, ecx
        mov dword ptr [ebp - 0x8], eax
        mov eax, dword ptr [ebp - 0x8]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, dword ptr [protected_pool_00f6eafc + 0x4]
        inc edx
        add ecx, 0xc
        cmp edx, eax
        jl producer_5c20b7
    producer_5c2100:
        xor eax, eax
    producer_5c2102:
        mov ecx, offset protected_pool_00f6eafc
        mov dword ptr [esi + 0x8], eax
        call allocate_protected_cell_004f6900
        mov ecx, offset protected_pool_00f6eafc
        mov dword ptr [esi], eax
        call allocate_protected_cell_004f6900
        mov edi, dword ptr [esi + 0x8]
        mov dword ptr [esi + 0x4], eax
        call rdtsc_005cfcfc
        mov ecx, dword ptr [esi + 0x8]
        mov dword ptr [edi], eax
        mov eax, dword ptr [esi]
        push 0x4
        mov edx, dword ptr [ecx]
        push offset protected_mask_00f72118
        mov dword ptr [eax], edx
        push eax
        mov eax, dword ptr [esi + 0x4]
        mov ecx, esi
        push eax
        call xor_bytes_00425e80
        lea ecx, [esi + 0xc]
        push 0x20
        push ecx
        call initialize_protected_lock_005f5870
        mov eax, dword ptr [ebp - 0x4]
        mov dword ptr [esi + 0x2c], ebx
        mov dword ptr [esi + 0x30], ebx
        add esp, 0x8
        add esi, 0x128d
        dec eax
        mov dword ptr [ebp - 0x4], eax
        jne producer_5c2077
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret
    producer_5c2172:
        lea ecx, [edx + 2*edx]
        lea eax, [eax + 4*ecx]
        mov dword ptr [ebp - 0x8], eax
        mov ecx, dword ptr [eax + 0x8]
        mov edx, dword ptr [eax + 0x8]
        mov edx, dword ptr [edx]
        mov dword ptr [eax + 0x8], edx
        mov edx, dword ptr [eax + 0x4]
        dec edx
        mov dword ptr [eax + 0x4], edx
        mov eax, dword ptr [ebp - 0x8]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, ecx
        jmp producer_5c2102
    }
}

}

