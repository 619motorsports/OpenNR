#include "crt_heap_startup.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_initialize_heap_006d0f25(std::int32_t) {
    __asm {
        xor eax, eax
        push 0x0
        cmp dword ptr [esp + 0x8], eax
        push 0x1000
        sete al
        push eax
        call dword ptr [HeapCreate]
        test eax, eax
        mov dword ptr [crt_heap_handle_00faeb68], eax
        je short loc_6d0f7b
        call crt_select_heap_006d0ddd
        cmp eax, 0x3
        mov dword ptr [crt_heap_mode_00faeb6c], eax
        jne short loc_6d0f61
        push 0x3f8
        call initialize_small_heap_006d12b9
        pop ecx
        jmp short loc_6d0f6b
    loc_6d0f61:
        cmp eax, 0x2
        jne short loc_6d0f7e
        call create_old_small_region_006d2222
    loc_6d0f6b:
        test eax, eax
        jne short loc_6d0f7e
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapDestroy]
    loc_6d0f7b:
        xor eax, eax
        ret
    loc_6d0f7e:
        push 0x1
        pop eax
        ret
    }
}

}
