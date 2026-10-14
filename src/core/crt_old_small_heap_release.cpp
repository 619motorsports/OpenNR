#include "crt_old_small_heap.h"

namespace nr2003::core {

__declspec(naked) void __cdecl release_old_small_region_006d2366(CrtOldSmallHeader*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        push 0x8000
        push 0x0
        push dword ptr [esi + 0x10]
        call dword ptr [VirtualFree]
        cmp dword ptr [crt_old_small_cursor_0075fb38], esi
        jne short loc_6d238b
        mov eax, dword ptr [esi + 0x4]
        mov dword ptr [crt_old_small_cursor_0075fb38], eax
    loc_6d238b:
        cmp esi, offset crt_old_small_header_0075db18
        je short loc_6d23b3
        mov eax, dword ptr [esi + 0x4]
        mov ecx, dword ptr [esi]
        push esi
        push 0x0
        mov dword ptr [eax], ecx
        mov eax, dword ptr [esi]
        mov ecx, dword ptr [esi + 0x4]
        mov dword ptr [eax + 0x4], ecx
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapFree]
        pop esi
        ret
    loc_6d23b3:
        or dword ptr [crt_old_small_header_0075db18 + 0x10], -0x1
        pop esi
        ret
    }
}

}

