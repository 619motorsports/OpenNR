#include "crt_old_small_heap.h"

namespace nr2003::core {

__declspec(naked) CrtOldSmallHeader* __cdecl create_old_small_region_006d2222() {
    __asm {
        cmp dword ptr [crt_old_small_header_0075db18 + 0x10], -0x1
        push ebx
        push ebp
        push esi
        push edi
        jne short loc_6d2236
        mov esi, offset crt_old_small_header_0075db18
        jmp short loc_6d2253
    loc_6d2236:
        push 0x2020
        push 0x0
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapAlloc]
        mov esi, eax
        test esi, esi
        je loc_6d235f
    loc_6d2253:
        mov ebp, dword ptr [VirtualAlloc]
        push 0x4
        push 0x2000
        push 0x400000
        push 0x0
        call ebp
        mov edi, eax
        test edi, edi
        je loc_6d2348
        push 0x4
        mov ebx, 0x10000
        push 0x1000
        push ebx
        push edi
        call ebp
        test eax, eax
        je loc_6d233a
        mov eax, offset crt_old_small_header_0075db18
        cmp esi, eax
        jne short loc_6d22b2
        cmp dword ptr [crt_old_small_header_0075db18], 0x0
        jne short loc_6d22a2
        mov dword ptr [crt_old_small_header_0075db18], eax
    loc_6d22a2:
        cmp dword ptr [crt_old_small_header_0075db18 + 4], 0x0
        jne short loc_6d22c7
        mov dword ptr [crt_old_small_header_0075db18 + 4], eax
        jmp short loc_6d22c7
    loc_6d22b2:
        mov dword ptr [esi], eax
        mov eax, dword ptr [crt_old_small_header_0075db18 + 4]
        mov dword ptr [esi + 0x4], eax
        mov dword ptr [crt_old_small_header_0075db18 + 4], esi
        mov eax, dword ptr [esi + 0x4]
        mov dword ptr [eax], esi
    loc_6d22c7:
        lea eax, [edi + 0x400000]
        lea ecx, [esi + 0x98]
        mov dword ptr [esi + 0x14], eax
        lea eax, [esi + 0x18]
        mov dword ptr [esi + 0xc], ecx
        mov dword ptr [esi + 0x10], edi
        mov dword ptr [esi + 0x8], eax
        xor ebp, ebp
        mov ecx, 0xf1
    loc_6d22e9:
        xor edx, edx
        cmp ebp, 0x10
        setge dl
        dec edx
        and edx, ecx
        dec edx
        inc ebp
        mov dword ptr [eax], edx
        mov dword ptr [eax + 0x4], ecx
        add eax, 0x8
        cmp ebp, 0x400
        jl short loc_6d22e9
        push ebx
        push 0x0
        push edi
        call crt_fill_006d5d40
        add esp, 0xc
    loc_6d2312:
        mov eax, dword ptr [esi + 0x10]
        add eax, ebx
        cmp edi, eax
        jae short loc_6d2336
        or byte ptr [edi + 0xf8], -0x1
        lea eax, [edi + 0x8]
        mov dword ptr [edi], eax
        mov dword ptr [edi + 0x4], 0xf0
        add edi, 0x1000
        jmp short loc_6d2312
    loc_6d2336:
        mov eax, esi
        jmp short loc_6d2361
    loc_6d233a:
        push 0x8000
        push 0x0
        push edi
        call dword ptr [VirtualFree]
    loc_6d2348:
        cmp esi, offset crt_old_small_header_0075db18
        je short loc_6d235f
        push esi
        push 0x0
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapFree]
    loc_6d235f:
        xor eax, eax
    loc_6d2361:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    }
}

}

