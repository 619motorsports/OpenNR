#include "crt_small_heap.h"
#include "crt_memory.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_small_heap_free_006d132c(void*, void*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x10
        mov ecx, dword ptr [ebp + 0x8]
        push ebx
        push esi
        mov esi, dword ptr [ebp + 0xc]
        mov eax, dword ptr [ecx + 0x10]
        push edi
        mov edi, esi
        add esi, -0x4
        sub edi, dword ptr [ecx + 0xc]
        shr edi, 0xf
        mov ecx, edi
        imul ecx, ecx, 0x204
        lea ecx, [ecx + eax + 0x144]
        mov dword ptr [ebp - 0x10], ecx
        mov ecx, dword ptr [esi]
        dec ecx
        test cl, 0x1
        mov dword ptr [ebp - 0x4], ecx
        jne loc_6d1650
        mov edx, dword ptr [ecx + esi]
        lea ebx, [ecx + esi]
        mov dword ptr [ebp - 0xc], edx
        mov edx, dword ptr [esi - 0x4]
        mov dword ptr [ebp - 0x8], edx
        mov edx, dword ptr [ebp - 0xc]
        test dl, 0x1
        mov dword ptr [ebp + 0xc], ebx
        jne short loc_6d1402
        sar edx, 0x4
        dec edx
        cmp edx, 0x3f
        jbe short loc_6d1390
        push 0x3f
        pop edx
    loc_6d1390:
        mov ecx, dword ptr [ebx + 0x4]
        cmp ecx, dword ptr [ebx + 0x8]
        jne short loc_6d13e4
        cmp edx, 0x20
        jae short loc_6d13bb
        mov ebx, 0x80000000
        mov ecx, edx
        shr ebx, cl
        lea ecx, [edx + eax + 0x4]
        not ebx
        and dword ptr [eax + 4*edi + 0x44], ebx
        dec byte ptr [ecx]
        jne short loc_6d13dc
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx], ebx
        jmp short loc_6d13dc
    loc_6d13bb:
        lea ecx, [edx - 0x20]
        mov ebx, 0x80000000
        shr ebx, cl
        lea ecx, [edx + eax + 0x4]
        not ebx
        and dword ptr [eax + 4*edi + 0xc4], ebx
        dec byte ptr [ecx]
        jne short loc_6d13dc
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx + 0x4], ebx
    loc_6d13dc:
        mov ecx, dword ptr [ebp - 0x4]
        mov ebx, dword ptr [ebp + 0xc]
        jmp short loc_6d13e7
    loc_6d13e4:
        mov ecx, dword ptr [ebp - 0x4]
    loc_6d13e7:
        mov edx, dword ptr [ebx + 0x8]
        mov ebx, dword ptr [ebx + 0x4]
        add ecx, dword ptr [ebp - 0xc]
        mov dword ptr [edx + 0x4], ebx
        mov edx, dword ptr [ebp + 0xc]
        mov dword ptr [ebp - 0x4], ecx
        mov ebx, dword ptr [edx + 0x4]
        mov edx, dword ptr [edx + 0x8]
        mov dword ptr [ebx + 0x8], edx
    loc_6d1402:
        mov edx, ecx
        sar edx, 0x4
        dec edx
        cmp edx, 0x3f
        jbe short loc_6d1410
        push 0x3f
        pop edx
    loc_6d1410:
        mov ebx, dword ptr [ebp - 0x8]
        and ebx, 0x1
        mov dword ptr [ebp - 0xc], ebx
        jne loc_6d14b3
        sub esi, dword ptr [ebp - 0x8]
        mov ebx, dword ptr [ebp - 0x8]
        sar ebx, 0x4
        push 0x3f
        mov dword ptr [ebp + 0xc], esi
        dec ebx
        pop esi
        cmp ebx, esi
        jbe short loc_6d1435
        mov ebx, esi
    loc_6d1435:
        add ecx, dword ptr [ebp - 0x8]
        mov edx, ecx
        mov dword ptr [ebp - 0x4], ecx
        sar edx, 0x4
        dec edx
        cmp edx, esi
        jbe short loc_6d1447
        mov edx, esi
    loc_6d1447:
        cmp ebx, edx
        je short loc_6d14ae
        mov ecx, dword ptr [ebp + 0xc]
        mov esi, dword ptr [ecx + 0x4]
        cmp esi, dword ptr [ecx + 0x8]
        jne short loc_6d1496
        cmp ebx, 0x20
        jae short loc_6d1477
        mov esi, 0x80000000
        mov ecx, ebx
        shr esi, cl
        not esi
        and dword ptr [eax + 4*edi + 0x44], esi
        dec byte ptr [ebx + eax + 0x4]
        jne short loc_6d1496
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx], esi
        jmp short loc_6d1496
    loc_6d1477:
        lea ecx, [ebx - 0x20]
        mov esi, 0x80000000
        shr esi, cl
        not esi
        and dword ptr [eax + 4*edi + 0xc4], esi
        dec byte ptr [ebx + eax + 0x4]
        jne short loc_6d1496
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx + 0x4], esi
    loc_6d1496:
        mov ecx, dword ptr [ebp + 0xc]
        mov esi, dword ptr [ecx + 0x8]
        mov ecx, dword ptr [ecx + 0x4]
        mov dword ptr [esi + 0x4], ecx
        mov ecx, dword ptr [ebp + 0xc]
        mov esi, dword ptr [ecx + 0x4]
        mov ecx, dword ptr [ecx + 0x8]
        mov dword ptr [esi + 0x8], ecx
    loc_6d14ae:
        mov esi, dword ptr [ebp + 0xc]
        jmp short loc_6d14b6
    loc_6d14b3:
        mov ebx, dword ptr [ebp + 0x8]
    loc_6d14b6:
        cmp dword ptr [ebp - 0xc], 0x0
        jne short loc_6d14c4
        cmp ebx, edx
        je loc_6d1545
    loc_6d14c4:
        mov ecx, dword ptr [ebp - 0x10]
        mov ebx, dword ptr [ecx + 8*edx + 0x4]
        lea ecx, [ecx + 8*edx]
        mov dword ptr [esi + 0x4], ebx
        mov dword ptr [esi + 0x8], ecx
        mov dword ptr [ecx + 0x4], esi
        mov ecx, dword ptr [esi + 0x4]
        mov dword ptr [ecx + 0x8], esi
        mov ecx, dword ptr [esi + 0x4]
        cmp ecx, dword ptr [esi + 0x8]
        jne short loc_6d1545
        mov cl, byte ptr [edx + eax + 0x4]
        cmp edx, 0x20
        mov byte ptr [ebp + 0xf], cl
        inc cl
        mov byte ptr [edx + eax + 0x4], cl
        jae short loc_6d151c
        cmp byte ptr [ebp + 0xf], 0x0
        jne short loc_6d150b
        mov ebx, 0x80000000
        mov ecx, edx
        shr ebx, cl
        mov ecx, dword ptr [ebp + 0x8]
        or dword ptr [ecx], ebx
    loc_6d150b:
        mov ebx, 0x80000000
        mov ecx, edx
        shr ebx, cl
        lea eax, [eax + 4*edi + 0x44]
        or dword ptr [eax], ebx
        jmp short loc_6d1545
    loc_6d151c:
        cmp byte ptr [ebp + 0xf], 0x0
        jne short loc_6d1532
        lea ecx, [edx - 0x20]
        mov ebx, 0x80000000
        shr ebx, cl
        mov ecx, dword ptr [ebp + 0x8]
        or dword ptr [ecx + 0x4], ebx
    loc_6d1532:
        lea ecx, [edx - 0x20]
        mov edx, 0x80000000
        shr edx, cl
        lea eax, [eax + 4*edi + 0xc4]
        or dword ptr [eax], edx
    loc_6d1545:
        mov eax, dword ptr [ebp - 0x4]
        mov dword ptr [esi], eax
        mov dword ptr [eax + esi - 0x4], eax
        mov eax, dword ptr [ebp - 0x10]
        dec dword ptr [eax]
        jne loc_6d1650
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        test eax, eax
        je loc_6d1642
        mov ecx, dword ptr [crt_small_deferred_group_00faeb4c]
        mov esi, dword ptr [VirtualFree]
        shl ecx, 0xf
        add ecx, dword ptr [eax + 0xc]
        mov ebx, 0x8000
        push 0x4000
        push ebx
        push ecx
        call esi
        mov ecx, dword ptr [crt_small_deferred_group_00faeb4c]
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        mov edx, 0x80000000
        shr edx, cl
        or dword ptr [eax + 0x8], edx
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        mov ecx, dword ptr [crt_small_deferred_group_00faeb4c]
        mov eax, dword ptr [eax + 0x10]
        and dword ptr [eax + 4*ecx + 0xc4], 0x0
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        mov eax, dword ptr [eax + 0x10]
        dec byte ptr [eax + 0x43]
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        mov ecx, dword ptr [eax + 0x10]
        cmp byte ptr [ecx + 0x43], 0x0
        jne short loc_6d15d3
        and dword ptr [eax + 0x4], -0x2
        mov eax, dword ptr [crt_small_deferred_00faeb58]
    loc_6d15d3:
        cmp dword ptr [eax + 0x8], -0x1
        jne short loc_6d1642
        push ebx
        push 0x0
        push dword ptr [eax + 0xc]
        call esi
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        push dword ptr [eax + 0x10]
        push 0x0
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapFree]
        mov eax, dword ptr [crt_small_count_00faeb5c]
        mov edx, dword ptr [crt_small_headers_00faeb60]
        lea eax, [eax + 4*eax]
        shl eax, 0x2
        mov ecx, eax
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        sub ecx, eax
        lea ecx, [ecx + edx - 0x14]
        push ecx
        lea ecx, [eax + 0x14]
        push ecx
        push eax
        call crt_move_006c5390
        mov eax, dword ptr [ebp + 0x8]
        add esp, 0xc
        dec dword ptr [crt_small_count_00faeb5c]
        cmp eax, dword ptr [crt_small_deferred_00faeb58]
        jbe short loc_6d1638
        sub dword ptr [ebp + 0x8], 0x14
    loc_6d1638:
        mov eax, dword ptr [crt_small_headers_00faeb60]
        mov dword ptr [crt_small_cursor_00faeb50], eax
    loc_6d1642:
        mov eax, dword ptr [ebp + 0x8]
        mov dword ptr [crt_small_deferred_group_00faeb4c], edi
        mov dword ptr [crt_small_deferred_00faeb58], eax
    loc_6d1650:
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}

}

