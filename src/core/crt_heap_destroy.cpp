#include "crt_heap_startup.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_destroy_heap_006d0f82() {
    __asm {
        mov eax, dword ptr [crt_heap_mode_00faeb6c]
        push esi
        cmp eax, 0x3
        push edi
        jne short loc_6d0ff4
        push ebx
        xor ebx, ebx
        cmp dword ptr [crt_small_count_00faeb5c], ebx
        push ebp
        mov ebp, dword ptr [HeapFree]
        jle short loc_6d0fe0
        mov eax, dword ptr [crt_small_headers_00faeb60]
        mov edi, dword ptr [VirtualFree]
        lea esi, [eax + 0xc]
    loc_6d0fae:
        push 0x4000
        push 0x100000
        push dword ptr [esi]
        call edi
        push 0x8000
        push 0x0
        push dword ptr [esi]
        call edi
        push dword ptr [esi + 0x4]
        push 0x0
        push dword ptr [crt_heap_handle_00faeb68]
        call ebp
        add esi, 0x14
        inc ebx
        cmp ebx, dword ptr [crt_small_count_00faeb5c]
        jl short loc_6d0fae
    loc_6d0fe0:
        push dword ptr [crt_small_headers_00faeb60]
        push 0x0
        push dword ptr [crt_heap_handle_00faeb68]
        call ebp
        pop ebp
        pop ebx
        jmp short loc_6d101b
    loc_6d0ff4:
        cmp eax, 0x2
        jne short loc_6d101b
        mov edi, offset crt_old_small_header_0075db18
        mov esi, edi
    loc_6d1000:
        mov eax, dword ptr [esi + 0x10]
        test eax, eax
        je short loc_6d1015
        push 0x8000
        push 0x0
        push eax
        call dword ptr [VirtualFree]
    loc_6d1015:
        mov esi, dword ptr [esi]
        cmp esi, edi
        jne short loc_6d1000
    loc_6d101b:
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapDestroy]
        pop edi
        pop esi
        ret
    }
}

}
