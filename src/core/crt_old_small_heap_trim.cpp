#include "crt_old_small_heap.h"

namespace nr2003::core {

__declspec(naked) void __cdecl trim_old_small_heap_006d23bc(std::int32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ebx
        push esi
        mov esi, dword ptr [crt_old_small_header_0075db18 + 4]
        push edi
    loc_6d23c9:
        cmp dword ptr [esi + 0x10], -0x1
        je loc_6d2467
        and dword ptr [ebp - 0x4], 0x0
        lea edi, [esi + 0x2010]
        mov ebx, 0x3ff000
    loc_6d23e2:
        cmp dword ptr [edi], 0xf0
        jne short loc_6d2423
        mov eax, ebx
        push 0x4000
        add eax, dword ptr [esi + 0x10]
        push 0x1000
        push eax
        call dword ptr [VirtualFree]
        test eax, eax
        je short loc_6d2423
        or dword ptr [edi], -0x1
        dec dword ptr [crt_old_small_empty_pages_00f9f4d0]
        mov eax, dword ptr [esi + 0xc]
        test eax, eax
        je short loc_6d2418
        cmp eax, edi
        jbe short loc_6d241b
    loc_6d2418:
        mov dword ptr [esi + 0xc], edi
    loc_6d241b:
        inc dword ptr [ebp - 0x4]
        dec dword ptr [ebp + 0x8]
        je short loc_6d2430
    loc_6d2423:
        sub ebx, 0x1000
        sub edi, 0x8
        test ebx, ebx
        jge short loc_6d23e2
    loc_6d2430:
        cmp dword ptr [ebp - 0x4], 0x0
        mov ecx, esi
        mov esi, dword ptr [esi + 0x4]
        je short loc_6d2467
        cmp dword ptr [ecx + 0x18], -0x1
        jne short loc_6d2467
        push 0x1
        lea eax, [ecx + 0x20]
        pop edx
    loc_6d2447:
        cmp dword ptr [eax], -0x1
        jne short loc_6d2458
        inc edx
        add eax, 0x8
        cmp edx, 0x400
        jl short loc_6d2447
    loc_6d2458:
        cmp edx, 0x400
        jne short loc_6d2467
        push ecx
        call release_old_small_region_006d2366
        pop ecx
    loc_6d2467:
        cmp esi, dword ptr [crt_old_small_header_0075db18 + 4]
        je short loc_6d2479
        cmp dword ptr [ebp + 0x8], 0x0
        jg loc_6d23c9
    loc_6d2479:
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}

}

