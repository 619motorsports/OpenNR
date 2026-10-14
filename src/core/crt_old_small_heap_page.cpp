#include "crt_old_small_heap.h"

namespace nr2003::core {

__declspec(naked) void* __cdecl allocate_old_small_page_006d2722(void*, std::uint32_t, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        mov ecx, dword ptr [ebp + 0x8]
        mov edx, dword ptr [ebp + 0x10]
        push ebx
        push esi
        mov esi, dword ptr [ecx + 0x4]
        push edi
        mov edi, dword ptr [ecx]
        lea ebx, [ecx + 0xf8]
        cmp esi, edx
        mov dword ptr [ebp - 0x4], edi
        mov eax, edi
        mov dword ptr [ebp + 0x8], ebx
        jb short loc_6d2767
        lea eax, [edi + edx]
        mov byte ptr [edi], dl
        cmp eax, ebx
        jae short loc_6d2756
        add dword ptr [ecx], edx
        sub dword ptr [ecx + 0x4], edx
        jmp short loc_6d275f
    loc_6d2756:
        and dword ptr [ecx + 0x4], 0x0
        lea eax, [ecx + 0x8]
        mov dword ptr [ecx], eax
    loc_6d275f:
        lea eax, [edi + 0x8]
        jmp loc_6d2835
    loc_6d2767:
        add esi, edi
        cmp byte ptr [esi], 0x0
        je short loc_6d2770
        mov eax, esi
    loc_6d2770:
        lea esi, [eax + edx]
        cmp esi, ebx
        jae short loc_6d27ba
    loc_6d2777:
        mov bl, byte ptr [eax]
        test bl, bl
        jne short loc_6d27ad
        push 0x1
        lea ebx, [eax + 0x1]
        pop esi
    loc_6d2783:
        cmp byte ptr [ebx], 0x0
        jne short loc_6d278c
        inc ebx
        inc esi
        jmp short loc_6d2783
    loc_6d278c:
        cmp esi, edx
        jae short loc_6d27de
        cmp eax, dword ptr [ebp - 0x4]
        jne short loc_6d279a
        mov dword ptr [ecx + 0x4], esi
        jmp short loc_6d27a6
    loc_6d279a:
        sub dword ptr [ebp + 0xc], esi
        cmp dword ptr [ebp + 0xc], edx
        jb loc_6d283f
    loc_6d27a6:
        mov edi, dword ptr [ebp - 0x4]
        mov eax, ebx
        jmp short loc_6d27b2
    loc_6d27ad:
        movzx esi, bl
        add eax, esi
    loc_6d27b2:
        lea esi, [eax + edx]
        cmp esi, dword ptr [ebp + 0x8]
        jb short loc_6d2777
    loc_6d27ba:
        lea esi, [ecx + 0x8]
    loc_6d27bd:
        cmp esi, edi
        jae short loc_6d283f
        lea eax, [esi + edx]
        cmp eax, dword ptr [ebp + 0x8]
        jae short loc_6d283f
        mov al, byte ptr [esi]
        test al, al
        jne short loc_6d280f
        push 0x1
        lea ebx, [esi + 0x1]
        pop eax
    loc_6d27d5:
        cmp byte ptr [ebx], 0x0
        jne short loc_6d27ff
        inc ebx
        inc eax
        jmp short loc_6d27d5
    loc_6d27de:
        lea ebx, [eax + edx]
        cmp ebx, dword ptr [ebp + 0x8]
        jae short loc_6d27ef
        sub esi, edx
        mov dword ptr [ecx], ebx
        mov dword ptr [ecx + 0x4], esi
        jmp short loc_6d27f8
    loc_6d27ef:
        and dword ptr [ecx + 0x4], 0x0
        lea esi, [ecx + 0x8]
        mov dword ptr [ecx], esi
    loc_6d27f8:
        mov byte ptr [eax], dl
        add eax, 0x8
        jmp short loc_6d2835
    loc_6d27ff:
        cmp eax, edx
        jae short loc_6d2816
        sub dword ptr [ebp + 0xc], eax
        cmp dword ptr [ebp + 0xc], edx
        jb short loc_6d283f
        mov esi, ebx
        jmp short loc_6d27bd
    loc_6d280f:
        movzx eax, al
        add esi, eax
        jmp short loc_6d27bd
    loc_6d2816:
        lea ebx, [esi + edx]
        cmp ebx, dword ptr [ebp + 0x8]
        jae short loc_6d2827
        sub eax, edx
        mov dword ptr [ecx], ebx
        mov dword ptr [ecx + 0x4], eax
        jmp short loc_6d2830
    loc_6d2827:
        and dword ptr [ecx + 0x4], 0x0
        lea eax, [ecx + 0x8]
        mov dword ptr [ecx], eax
    loc_6d2830:
        mov byte ptr [esi], dl
        lea eax, [esi + 0x8]
    loc_6d2835:
        imul ecx, ecx, 0xf
        shl eax, 0x4
        sub eax, ecx
        jmp short loc_6d2841
    loc_6d283f:
        xor eax, eax
    loc_6d2841:
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}

}

