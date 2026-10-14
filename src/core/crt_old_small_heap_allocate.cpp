#include "crt_old_small_heap.h"

namespace nr2003::core {

__declspec(naked) void* __cdecl crt_old_small_heap_allocate_006d251a(std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        push ecx
        push ebx
        push esi
        mov esi, dword ptr [crt_old_small_cursor_0075fb38]
        push edi
    loc_6d2528:
        mov edx, dword ptr [esi + 0x10]
        cmp edx, -0x1
        je loc_6d25d3
        mov edi, dword ptr [esi + 0x8]
        lea ecx, [esi + 0x2018]
        mov eax, edi
        sub eax, esi
        sub eax, 0x18
        sar eax, 0x3
        shl eax, 0xc
        add eax, edx
        cmp edi, ecx
        mov dword ptr [ebp - 0x4], eax
        jae short loc_6d258d
    loc_6d2553:
        mov ecx, dword ptr [edi]
        mov ebx, dword ptr [ebp + 0x8]
        cmp ecx, ebx
        jl short loc_6d2576
        cmp dword ptr [edi + 0x4], ebx
        jbe short loc_6d2576
        push ebx
        push ecx
        push eax
        call allocate_old_small_page_006d2722
        add esp, 0xc
        test eax, eax
        jne short loc_6d25e5
        mov eax, dword ptr [ebp - 0x4]
        mov dword ptr [edi + 0x4], ebx
    loc_6d2576:
        add edi, 0x8
        lea ecx, [esi + 0x2018]
        add eax, 0x1000
        cmp edi, ecx
        mov dword ptr [ebp - 0x4], eax
        jb short loc_6d2553
        jmp short loc_6d2590
    loc_6d258d:
        mov ebx, dword ptr [ebp + 0x8]
    loc_6d2590:
        mov eax, dword ptr [esi + 0x8]
        mov ecx, dword ptr [esi + 0x10]
        lea edi, [esi + 0x18]
        mov dword ptr [ebp - 0x8], eax
        cmp edi, eax
        mov dword ptr [ebp - 0x4], ecx
        jae short loc_6d25d6
    loc_6d25a3:
        mov eax, dword ptr [edi]
        cmp eax, ebx
        jl short loc_6d25c2
        cmp dword ptr [edi + 0x4], ebx
        jbe short loc_6d25c2
        push ebx
        push eax
        push dword ptr [ebp - 0x4]
        call allocate_old_small_page_006d2722
        add esp, 0xc
        test eax, eax
        jne short loc_6d25e5
        mov dword ptr [edi + 0x4], ebx
    loc_6d25c2:
        add dword ptr [ebp - 0x4], 0x1000
        add edi, 0x8
        cmp edi, dword ptr [ebp - 0x8]
        jb short loc_6d25a3
        jmp short loc_6d25d6
    loc_6d25d3:
        mov ebx, dword ptr [ebp + 0x8]
    loc_6d25d6:
        mov esi, dword ptr [esi]
        cmp esi, dword ptr [crt_old_small_cursor_0075fb38]
        je short loc_6d25f5
        jmp loc_6d2528
    loc_6d25e5:
        mov dword ptr [crt_old_small_cursor_0075fb38], esi
        sub dword ptr [edi], ebx
        mov dword ptr [esi + 0x8], edi
        jmp loc_6d271d
    loc_6d25f5:
        mov eax, offset crt_old_small_header_0075db18
        mov edi, eax
    loc_6d25fc:
        cmp dword ptr [edi + 0x10], -0x1
        je short loc_6d2608
        cmp dword ptr [edi + 0xc], 0x0
        jne short loc_6d2614
    loc_6d2608:
        mov edi, dword ptr [edi]
        cmp edi, eax
        je loc_6d26e9
        jmp short loc_6d25fc
    loc_6d2614:
        mov ebx, dword ptr [edi + 0xc]
        and dword ptr [ebp - 0x4], 0x0
        mov esi, ebx
        mov eax, ebx
        sub esi, edi
        sub esi, 0x18
        sar esi, 0x3
        shl esi, 0xc
        add esi, dword ptr [edi + 0x10]
        cmp dword ptr [ebx], -0x1
        jne short loc_6d2643
    loc_6d2632:
        cmp dword ptr [ebp - 0x4], 0x10
        jge short loc_6d2643
        add eax, 0x8
        inc dword ptr [ebp - 0x4]
        cmp dword ptr [eax], -0x1
        je short loc_6d2632
    loc_6d2643:
        mov eax, dword ptr [ebp - 0x4]
        push 0x4
        shl eax, 0xc
        push 0x1000
        push eax
        push esi
        mov dword ptr [ebp - 0x8], eax
        call dword ptr [VirtualAlloc]
        cmp eax, esi
        jne loc_6d271b
        push 0x0
        push dword ptr [ebp - 0x8]
        push esi
        call crt_fill_006d5d40
        mov edx, dword ptr [ebp - 0x4]
        add esp, 0xc
        test edx, edx
        mov ecx, ebx
        jle short loc_6d26aa
        lea eax, [esi + 0x4]
        mov dword ptr [ebp - 0x4], edx
    loc_6d2680:
        or byte ptr [eax + 0xf4], -0x1
        lea edx, [eax + 0x4]
        mov dword ptr [eax - 0x4], edx
        mov edx, 0xf0
        mov dword ptr [eax], edx
        mov dword ptr [ecx], edx
        mov dword ptr [ecx + 0x4], 0xf1
        add eax, 0x1000
        add ecx, 0x8
        dec dword ptr [ebp - 0x4]
        jne short loc_6d2680
    loc_6d26aa:
        mov dword ptr [crt_old_small_cursor_0075fb38], edi
        lea eax, [edi + 0x2018]
    loc_6d26b6:
        cmp ecx, eax
        jae short loc_6d26c6
        cmp dword ptr [ecx], -0x1
        je short loc_6d26c4
        add ecx, 0x8
        jmp short loc_6d26b6
    loc_6d26c4:
        cmp ecx, eax
    loc_6d26c6:
        sbb eax, eax
        and eax, ecx
        mov dword ptr [edi + 0xc], eax
        mov eax, dword ptr [ebp + 0x8]
        mov byte ptr [esi + 0x8], al
        mov dword ptr [edi + 0x8], ebx
        sub dword ptr [ebx], eax
        sub dword ptr [esi + 0x4], eax
        lea ecx, [esi + eax + 0x8]
        lea eax, [esi + 0x100]
        mov dword ptr [esi], ecx
        jmp short loc_6d271d
    loc_6d26e9:
        call create_old_small_region_006d2222
        test eax, eax
        je short loc_6d271b
        mov ecx, dword ptr [eax + 0x10]
        mov byte ptr [ecx + 0x8], bl
        lea edx, [ecx + ebx + 0x8]
        mov dword ptr [crt_old_small_cursor_0075fb38], eax
        mov dword ptr [ecx], edx
        mov edx, 0xf0
        sub edx, ebx
        mov dword ptr [ecx + 0x4], edx
        movzx edx, bl
        sub dword ptr [eax + 0x18], edx
        lea eax, [ecx + 0x100]
        jmp short loc_6d271d
    loc_6d271b:
        xor eax, eax
    loc_6d271d:
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}

}

