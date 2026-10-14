#include "crt_heap_resize.h"
#include "crt_memory.h"

namespace nr2003::core {

__declspec(naked) void* __cdecl crt_reallocate_006cc08f(void*, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push -0x1
        push offset crt_resize_scopes_006ffde0
        push offset crt_seh_handler_006ca5d0
        mov eax, dword ptr fs:[0x0]
        push eax
        mov dword ptr fs:[0x0], esp
        sub esp, 0x28
        push ebx
        push esi
        push edi
        mov ebx, dword ptr [ebp + 0x8]
        xor edi, edi
        cmp ebx, edi
        jne short loc_6cc0c9
        push dword ptr [ebp + 0xc]
        call crt_allocate_006c683a
        pop ecx
        jmp loc_6cc3af
    loc_6cc0c9:
        mov esi, dword ptr [ebp + 0xc]
        cmp esi, edi
        jne short loc_6cc0dc
        push ebx
        call crt_free_006c6751
        pop ecx
        jmp loc_6cc3ad
    loc_6cc0dc:
        mov eax, dword ptr [crt_heap_mode_00faeb6c]
        cmp eax, 0x3
        jne loc_6cc223
    loc_6cc0ea:
        mov dword ptr [ebp - 0x24], edi
        cmp esi, -0x20
        ja loc_6cc1e7
        push 0x9
        call crt_lock_006d0236
        pop ecx
        mov dword ptr [ebp - 0x4], edi
        push ebx
        call crt_small_heap_find_006d1301
        pop ecx
        mov dword ptr [ebp - 0x28], eax
        cmp eax, edi
        je loc_6cc1b7
        cmp esi, dword ptr [crt_small_heap_threshold_00faeb64]
        ja short loc_6cc167
        push esi
        push ebx
        push eax
        call resize_small_block_006d1b0a
        add esp, 0xc
        test eax, eax
        je short loc_6cc12f
        mov dword ptr [ebp - 0x24], ebx
        jmp short loc_6cc167
    loc_6cc12f:
        push esi
        call crt_small_heap_allocate_006d1655
        pop ecx
        mov dword ptr [ebp - 0x24], eax
        cmp eax, edi
        je short loc_6cc167
        mov eax, dword ptr [ebx - 0x4]
        dec eax
        mov dword ptr [ebp - 0x20], eax
        cmp eax, esi
        jb short loc_6cc14a
        mov eax, esi
    loc_6cc14a:
        push eax
        push ebx
        push dword ptr [ebp - 0x24]
        call crt_move_006d3fa0
        push ebx
        call crt_small_heap_find_006d1301
        mov dword ptr [ebp - 0x28], eax
        push ebx
        push eax
        call crt_small_heap_free_006d132c
        add esp, 0x18
    loc_6cc167:
        cmp dword ptr [ebp - 0x24], edi
        jne short loc_6cc1b7
        cmp esi, edi
        jne short loc_6cc176
        push 0x1
        pop esi
        mov dword ptr [ebp + 0xc], esi
    loc_6cc176:
        add esi, 0xf
        and esi, -0x10
        mov dword ptr [ebp + 0xc], esi
        push esi
        push edi
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapAlloc]
        mov dword ptr [ebp - 0x24], eax
        cmp eax, edi
        je short loc_6cc1b7
        mov eax, dword ptr [ebx - 0x4]
        dec eax
        mov dword ptr [ebp - 0x20], eax
        cmp eax, esi
        jb short loc_6cc1a1
        mov eax, esi
    loc_6cc1a1:
        push eax
        push ebx
        push dword ptr [ebp - 0x24]
        call crt_move_006d3fa0
        push ebx
        push dword ptr [ebp - 0x28]
        call crt_small_heap_free_006d132c
        add esp, 0x14
    loc_6cc1b7:
        or dword ptr [ebp - 0x4], -0x1
        call loc_6cc21a
        cmp dword ptr [ebp - 0x28], edi
        jne short loc_6cc1e7
        cmp esi, edi
        jne short loc_6cc1cc
        push 0x1
        pop esi
    loc_6cc1cc:
        add esi, 0xf
        and esi, -0x10
        mov dword ptr [ebp + 0xc], esi
        push esi
        push ebx
        push edi
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapReAlloc]
        mov dword ptr [ebp - 0x24], eax
    loc_6cc1e7:
        mov eax, dword ptr [ebp - 0x24]
        cmp eax, edi
        jne loc_6cc3af
        cmp dword ptr [crt_new_handler_mode_00f9f4d4], edi
        je loc_6cc3af
        push esi
        call crt_call_new_handler_006d2a77
        pop ecx
        test eax, eax
        jne loc_6cc0ea
        jmp loc_6cc3ad
        mov esi, dword ptr [ebp + 0xc]
        mov ebx, dword ptr [ebp + 0x8]
        xor edi, edi
    loc_6cc21a:
        push 0x9
        call crt_unlock_006d0297
        pop ecx
        ret
    loc_6cc223:
        cmp eax, 0x2
        jne loc_6cc373
        cmp esi, -0x20
        ja short loc_6cc243
        cmp esi, edi
        jbe short loc_6cc23d
        add esi, 0xf
        and esi, -0x10
        jmp short loc_6cc240
    loc_6cc23d:
        push 0x10
        pop esi
    loc_6cc240:
        mov dword ptr [ebp + 0xc], esi
    loc_6cc243:
        mov dword ptr [ebp - 0x24], edi
        cmp esi, -0x20
        ja loc_6cc342
        push 0x9
        call crt_lock_006d0236
        pop ecx
        mov dword ptr [ebp - 0x4], 0x1
        lea eax, [ebp - 0x2c]
        push eax
        lea eax, [ebp - 0x38]
        push eax
        push ebx
        call crt_old_small_heap_find_006d247e
        add esp, 0xc
        mov edi, eax
        mov dword ptr [ebp - 0x30], edi
        test edi, edi
        je loc_6cc326
        cmp esi, dword ptr [crt_old_small_heap_threshold_0075fb3c]
        jae short loc_6cc2e0
        mov ebx, esi
        shr ebx, 0x4
        push ebx
        push edi
        push dword ptr [ebp - 0x2c]
        push dword ptr [ebp - 0x38]
        call resize_old_small_block_006d2846
        add esp, 0x10
        test eax, eax
        je short loc_6cc2a5
        mov eax, dword ptr [ebp + 0x8]
        mov dword ptr [ebp - 0x24], eax
        jmp short loc_6cc2dd
    loc_6cc2a5:
        push ebx
        call crt_old_small_heap_allocate_006d251a
        pop ecx
        mov dword ptr [ebp - 0x24], eax
        test eax, eax
        je short loc_6cc2dd
        movzx eax, byte ptr [edi]
        shl eax, 0x4
        mov dword ptr [ebp - 0x34], eax
        cmp eax, esi
        jb short loc_6cc2c2
        mov eax, esi
    loc_6cc2c2:
        push eax
        push dword ptr [ebp + 0x8]
        push dword ptr [ebp - 0x24]
        call crt_move_006d3fa0
        push edi
        push dword ptr [ebp - 0x2c]
        push dword ptr [ebp - 0x38]
        call crt_old_small_heap_free_006d24d5
        add esp, 0x18
    loc_6cc2dd:
        mov ebx, dword ptr [ebp + 0x8]
    loc_6cc2e0:
        cmp dword ptr [ebp - 0x24], 0x0
        jne short loc_6cc339
        push esi
        push 0x0
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapAlloc]
        mov dword ptr [ebp - 0x24], eax
        test eax, eax
        je short loc_6cc339
        movzx eax, byte ptr [edi]
        shl eax, 0x4
        mov dword ptr [ebp - 0x34], eax
        cmp eax, esi
        jb short loc_6cc30b
        mov eax, esi
    loc_6cc30b:
        push eax
        push ebx
        push dword ptr [ebp - 0x24]
        call crt_move_006d3fa0
        push edi
        push dword ptr [ebp - 0x2c]
        push dword ptr [ebp - 0x38]
        call crt_old_small_heap_free_006d24d5
        add esp, 0x18
        jmp short loc_6cc339
    loc_6cc326:
        push esi
        push ebx
        push 0x0
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapReAlloc]
        mov dword ptr [ebp - 0x24], eax
    loc_6cc339:
        or dword ptr [ebp - 0x4], -0x1
        call loc_6cc368
    loc_6cc342:
        mov eax, dword ptr [ebp - 0x24]
        cmp eax, edi
        jne short loc_6cc3af
        cmp dword ptr [crt_new_handler_mode_00f9f4d4], edi
        je short loc_6cc3af
        push esi
        call crt_call_new_handler_006d2a77
        pop ecx
        test eax, eax
        jne loc_6cc243
        jmp short loc_6cc3ad
        mov esi, dword ptr [ebp + 0xc]
        mov ebx, dword ptr [ebp + 0x8]
    loc_6cc368:
        push 0x9
        call crt_unlock_006d0297
        pop ecx
        xor edi, edi
        ret
    loc_6cc373:
        xor eax, eax
        cmp esi, -0x20
        ja short loc_6cc396
        cmp esi, edi
        jne short loc_6cc381
        push 0x1
        pop esi
    loc_6cc381:
        add esi, 0xf
        and esi, -0x10
        push esi
        push ebx
        push edi
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapReAlloc]
    loc_6cc396:
        cmp eax, edi
        jne short loc_6cc3af
        cmp dword ptr [crt_new_handler_mode_00f9f4d4], edi
        je short loc_6cc3af
        push esi
        call crt_call_new_handler_006d2a77
        pop ecx
        test eax, eax
        jne short loc_6cc373
    loc_6cc3ad:
        xor eax, eax
    loc_6cc3af:
        mov ecx, dword ptr [ebp - 0x10]
        mov dword ptr fs:[0x0], ecx
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}

}
