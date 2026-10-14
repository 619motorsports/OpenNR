#include "crt_heap_resize.h"
#include "crt_memory.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_heap_size_006cc3be(void*) {
    __asm {
        push ebp
        mov ebp, esp
        push -0x1
        push offset crt_size_scopes_006ffdf8
        push offset crt_seh_handler_006ca5d0
        mov eax, dword ptr fs:[0x0]
        push eax
        mov dword ptr fs:[0x0], esp
        sub esp, 0x1c
        push ebx
        push esi
        push edi
        mov eax, dword ptr [crt_heap_mode_00faeb6c]
        cmp eax, 0x3
        jne short loc_6cc431
        push 0x9
        call crt_lock_006d0236
        pop ecx
        and dword ptr [ebp - 0x4], 0x0
        mov esi, dword ptr [ebp + 0x8]
        push esi
        call crt_small_heap_find_006d1301
        pop ecx
        mov dword ptr [ebp - 0x1c], eax
        test eax, eax
        je short loc_6cc413
        mov esi, dword ptr [esi - 0x4]
        sub esi, 0x9
        mov dword ptr [ebp - 0x20], esi
        jmp short loc_6cc416
    loc_6cc413:
        mov esi, dword ptr [ebp - 0x20]
    loc_6cc416:
        or dword ptr [ebp - 0x4], -0x1
        call loc_6cc428
        cmp dword ptr [ebp - 0x1c], 0x0
        jmp short loc_6cc47a
        mov esi, dword ptr [ebp - 0x20]
    loc_6cc428:
        push 0x9
        call crt_unlock_006d0297
        pop ecx
        ret
    loc_6cc431:
        cmp eax, 0x2
        jne short loc_6cc47c
        push 0x9
        call crt_lock_006d0236
        pop ecx
        mov dword ptr [ebp - 0x4], 0x1
        lea eax, [ebp - 0x24]
        push eax
        lea eax, [ebp - 0x2c]
        push eax
        push dword ptr [ebp + 0x8]
        call crt_old_small_heap_find_006d247e
        add esp, 0xc
        mov dword ptr [ebp - 0x28], eax
        test eax, eax
        je short loc_6cc46a
        movzx esi, byte ptr [eax]
        shl esi, 0x4
        mov dword ptr [ebp - 0x20], esi
        jmp short loc_6cc46d
    loc_6cc46a:
        mov esi, dword ptr [ebp - 0x20]
    loc_6cc46d:
        or dword ptr [ebp - 0x4], -0x1
        call loc_6cc4a3
        cmp dword ptr [ebp - 0x28], 0x0
    loc_6cc47a:
        jne short loc_6cc48f
    loc_6cc47c:
        push dword ptr [ebp + 0x8]
        push 0x0
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapSize]
        mov esi, eax
    loc_6cc48f:
        mov eax, esi
        mov ecx, dword ptr [ebp - 0x10]
        mov dword ptr fs:[0x0], ecx
        pop edi
        pop esi
        pop ebx
        leave
        ret
        mov esi, dword ptr [ebp - 0x20]
    loc_6cc4a3:
        push 0x9
        call crt_unlock_006d0297
        pop ecx
        ret
    }
}

}
