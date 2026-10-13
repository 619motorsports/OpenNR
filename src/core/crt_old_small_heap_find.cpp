#include "crt_old_small_heap.h"

namespace nr2003::core {

__declspec(naked) void* __cdecl crt_old_small_heap_find_006d247e(void*, void**, void**) {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov edx, offset crt_old_small_header_0075db18
        push esi
        mov ecx, edx
    next_header:
        cmp eax, dword ptr [ecx + 0x10]
        jbe short advance
        cmp eax, dword ptr [ecx + 0x14]
        jb short found_region
    advance:
        mov ecx, dword ptr [ecx]
        cmp ecx, edx
        je short not_found
        jmp short next_header
    found_region:
        test al, 0xF
        jne short not_found
        mov esi, eax
        mov edx, 0x100
        and esi, 0xFFF
        cmp esi, edx
        jb short not_found
        mov esi, dword ptr [esp + 0xC]
        mov dword ptr [esi], ecx
        mov esi, dword ptr [esp + 0x10]
        mov ecx, eax
        and cx, 0xF000
        sub eax, ecx
        mov dword ptr [esi], ecx
        sub eax, edx
        pop esi
        sar eax, 4
        lea eax, [eax + ecx + 8]
        ret
    not_found:
        xor eax, eax
        pop esi
        ret
    }
}

}
