#include "crt_heap_resize.h"
#include "crt_memory.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl resize_old_small_block_006d2846(CrtOldSmallHeader*, void*, void*, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push ecx
        mov edx, dword ptr [ebp + 0x10]
        push ebx
        mov ebx, dword ptr [ebp + 0xc]
        push esi
        movzx ecx, byte ptr [edx]
        push edi
        mov edi, dword ptr [ebp + 0x8]
        and dword ptr [ebp - 0x4], 0x0
        mov eax, ebx
        sub eax, dword ptr [edi + 0x10]
        sar eax, 0xc
        cmp ecx, dword ptr [ebp + 0x14]
        lea edi, [edi + 8*eax + 0x18]
        jbe short loc_6d2880
        mov eax, dword ptr [ebp + 0x14]
        sub ecx, eax
        mov byte ptr [edx], al
        add dword ptr [edi], ecx
        mov dword ptr [edi + 0x4], 0xf1
        jmp short loc_6d28e0
    loc_6d2880:
        jae short loc_6d28e7
        mov eax, dword ptr [ebp + 0x14]
        lea esi, [edx + eax]
        lea eax, [ebx + 0xf8]
        cmp eax, esi
        jb short loc_6d28e7
        lea eax, [ecx + edx]
    loc_6d2895:
        cmp eax, esi
        jae short loc_6d28a3
        cmp byte ptr [eax], 0x0
        jne short loc_6d28a1
        inc eax
        jmp short loc_6d2895
    loc_6d28a1:
        cmp eax, esi
    loc_6d28a3:
        jne short loc_6d28e7
        mov al, byte ptr [ebp + 0x14]
        mov byte ptr [edx], al
        mov eax, dword ptr [ebx]
        cmp edx, eax
        ja short loc_6d28db
        cmp esi, eax
        jbe short loc_6d28db
        lea eax, [ebx + 0xf8]
        cmp esi, eax
        jae short loc_6d28d2
        xor eax, eax
        mov dword ptr [ebx], esi
        cmp byte ptr [esi], al
        jne short loc_6d28cd
    loc_6d28c6:
        inc eax
        cmp byte ptr [esi + eax], 0x0
        je short loc_6d28c6
    loc_6d28cd:
        mov dword ptr [ebx + 0x4], eax
        jmp short loc_6d28db
    loc_6d28d2:
        and dword ptr [ebx + 0x4], 0x0
        lea eax, [ebx + 0x8]
        mov dword ptr [ebx], eax
    loc_6d28db:
        sub ecx, dword ptr [ebp + 0x14]
        add dword ptr [edi], ecx
    loc_6d28e0:
        mov dword ptr [ebp - 0x4], 0x1
    loc_6d28e7:
        mov eax, dword ptr [ebp - 0x4]
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}

}
