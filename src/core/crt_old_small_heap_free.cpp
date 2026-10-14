#include "crt_old_small_heap.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_old_small_heap_free_006d24d5(void*, void*, void*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov ecx, dword ptr [esp + 0x8]
        sub ecx, dword ptr [eax + 0x10]
        sar ecx, 0xc
        lea eax, [eax + 8*ecx + 0x18]
        mov ecx, dword ptr [esp + 0xc]
        movzx edx, byte ptr [ecx]
        add dword ptr [eax], edx
        and byte ptr [ecx], 0x0
        cmp dword ptr [eax], 0xf0
        mov dword ptr [eax + 0x4], 0xf1
        jne short loc_6d2519
        inc dword ptr [crt_old_small_empty_pages_00f9f4d0]
        cmp dword ptr [crt_old_small_empty_pages_00f9f4d0], 0x20
        jne short loc_6d2519
        push 0x10
        call trim_old_small_heap_006d23bc
        pop ecx
    loc_6d2519:
        ret
    }
}

}

