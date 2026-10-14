#include "session_queues.h"
#include "core/game_main.h"
#include "core/task_clock_math.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr2003::core::rdtsc_005cfcfc;
using nr2003::core::ftol_006c5018;

__declspec(naked) void __cdecl start_context_session_005c2a50(std::uint8_t*, float, float, SocketObject*) {
    __asm {
        push ecx
        push ebx
        push ebp
        push esi
        mov esi, dword ptr [esp + 0x14]
        push edi
        push esi
        call context_index_005c2e10
        mov dword ptr [esp + 0x14], eax
        mov eax, dword ptr [esp + 0x28]
        mov dword ptr [esi + 0x9], eax
        call task_rate_005f7c50
        mov dword ptr [esp + 0x1c], eax
        fild dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0x20]
        call ftol_006c5018
        mov dword ptr [esi + 0xd], eax
        call task_rate_005f7c50
        mov dword ptr [esp + 0x1c], eax
        fild dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0x24]
        call ftol_006c5018
        mov dword ptr [esi + 0x11], eax
        call task_rate_005f7c50
        mov dword ptr [esp + 0x1c], eax
        fild dword ptr [esp + 0x1c]
        fmul dword ptr [esp + 0x20]
        call ftol_006c5018
        lea edi, [esi + 0x5a]
        mov dword ptr [esi + 0x15], eax
        mov byte ptr [esi + 0x21], 0x0
        mov byte ptr [esi + 0x24], 0x0
        lea eax, [edi + 0xc]
        mov byte ptr [esi + 0x25], 0x0
        push eax
        mov dword ptr [esi + 0x26], 0x0
        mov dword ptr [esi + 0x56], 0x1
        mov byte ptr [esi + 0x23], 0x0
        mov dword ptr [esp + 0x20], 0x0
        mov dword ptr [esp + 0x2c], eax
        call lock_protected_005f5890
        mov eax, dword ptr [edi + 0x4]
        mov edx, dword ptr [protected_mask_00f72118]
        mov ebp, dword ptr [edi]
        add esp, 0x8
        mov ecx, dword ptr [eax]
        xor ecx, edx
        lea edx, [esp + 0x1c]
        mov dword ptr [esp + 0x1c], ecx
        mov ecx, dword ptr [ebp]
        mov eax, dword ptr [edx]
        cmp eax, ecx
        je session_5c2b1c
    session_5c2b0e:
        call rdtsc_005cfcfc
        test eax, eax
        mov dword ptr [protected_fault_00f7212c], eax
        je session_5c2b0e
    session_5c2b1c:
        call rdtsc_005cfcfc
        and eax, 0x3f
        xor edx, edx
        or eax, edx
        jne session_5c2b34
        mov ebx, dword ptr [edi + 0x8]
        call rdtsc_005cfcfc
        mov dword ptr [ebx], eax
    session_5c2b34:
        mov ebx, dword ptr [edi + 0x8]
        mov eax, dword ptr [esp + 0x18]
        mov ecx, dword ptr [ebx]
        xor ecx, eax
        mov eax, dword ptr [edi + 0x4]
        mov dword ptr [ebp], ecx
        mov ebp, dword ptr [protected_mask_00f72118]
        mov edx, ecx
        xor edx, ebp
        mov dword ptr [eax], edx
        call rdtsc_005cfcfc
        and eax, 0x3ff
        xor edx, edx
        or eax, edx
        jne session_5c2bbc
        mov al, byte ptr [protected_pool_ready_00f7212a]
        test al, al
        jne session_5c2b95
        push 0x5
        push 0x1800
        push offset protected_pool_storage_00f70918
        mov ecx, offset protected_pool_00f6eafc
        call initialize_protected_pool_004f6a80
        push 0x4
        push offset protected_mask_00f72118
        mov ecx, edi
        mov byte ptr [protected_pool_ready_00f7212a], 0x1
        call refill_key_004f68c0
    session_5c2b95:
        mov eax, dword ptr [ebx]
        mov ecx, offset protected_pool_00f6eafc
        mov dword ptr [esp + 0x1c], eax
        call allocate_protected_cell_004f6900
        push ebx
        mov ecx, offset protected_pool_00f6eafc
        mov ebp, eax
        call free_protected_cell_004f69a0
        mov ecx, dword ptr [esp + 0x1c]
        mov dword ptr [edi + 0x8], ebp
        mov dword ptr [ebp], ecx
    session_5c2bbc:
        call rdtsc_005cfcfc
        and eax, 0x1ff
        xor edx, edx
        or eax, edx
        jne session_5c2c28
        mov al, byte ptr [protected_pool_ready_00f7212a]
        mov ebp, dword ptr [edi]
        test al, al
        jne session_5c2c02
        push 0x5
        push 0x1800
        push offset protected_pool_storage_00f70918
        mov ecx, offset protected_pool_00f6eafc
        call initialize_protected_pool_004f6a80
        push 0x4
        push offset protected_mask_00f72118
        mov ecx, edi
        mov byte ptr [protected_pool_ready_00f7212a], 0x1
        call refill_key_004f68c0
    session_5c2c02:
        mov edx, dword ptr [ebp]
        mov ecx, offset protected_pool_00f6eafc
        mov dword ptr [esp + 0x1c], edx
        call allocate_protected_cell_004f6900
        push ebp
        mov ecx, offset protected_pool_00f6eafc
        mov ebx, eax
        call free_protected_cell_004f69a0
        mov eax, dword ptr [esp + 0x1c]
        mov dword ptr [edi], ebx
        mov dword ptr [ebx], eax
    session_5c2c28:
        call rdtsc_005cfcfc
        and eax, 0x7ff
        xor edx, edx
        or eax, edx
        jne session_5c2c69
        mov ebx, dword ptr [edi + 0x4]
        mov ecx, edi
        call initialize_protected_storage_004f67d0
        mov ecx, dword ptr [ebx]
        mov dword ptr [esp + 0x1c], ecx
        mov ecx, offset protected_pool_00f6eafc
        call allocate_protected_cell_004f6900
        push ebx
        mov ecx, offset protected_pool_00f6eafc
        mov ebp, eax
        call free_protected_cell_004f69a0
        mov edx, dword ptr [esp + 0x1c]
        mov dword ptr [edi + 0x4], ebp
        mov dword ptr [ebp], edx
    session_5c2c69:
        mov eax, dword ptr [esp + 0x24]
        push eax
        call unlock_protected_005f58a0
        mov edi, dword ptr [esp + 0x14]
        lea edx, [esi + 0xa2]
        mov ecx, edi
        mov dword ptr [esi + 0x1289], 0x0
        shl ecx, 0x6
        add ecx, edi
        shl ecx, 0x4
        add ecx, offset context_send_storage_00f023c8
        push ecx
        push 0x10
        push 0x41
        push edx
        call ring_init_005cff00
        lea eax, [edi + 2*edi]
        lea ecx, [esi + 0x11f9]
        shl eax, 0x6
        add eax, edi
        shl eax, 0x4
        add eax, offset context_receive_storage_00ee10b8
        push eax
        push 0x10
        push 0xc1
        push ecx
        call ring_init_005cff00
        push esi
        call initialize_context_transfers_005c40c0
        push 0x1
        push esi
        call set_context_state_005c3480
        add esp, 0x30
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret
    }
}

}

