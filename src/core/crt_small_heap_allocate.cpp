#include "crt_small_heap.h"

namespace nr2003::core {

__declspec(naked) void* __cdecl crt_small_heap_allocate_006d1655(std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x14
        mov eax, dword ptr [crt_small_count_00faeb5c]
        mov edx, dword ptr [crt_small_headers_00faeb60]
        push ebx
        push esi
        lea eax, [eax + 4*eax]
        push edi
        lea edi, [edx + 4*eax]
        mov eax, dword ptr [ebp + 0x8]
        mov dword ptr [ebp - 0x4], edi
        lea ecx, [eax + 0x17]
        and ecx, -0x10
        mov dword ptr [ebp - 0x10], ecx
        sar ecx, 0x4
        dec ecx
        cmp ecx, 0x20
        jge short loc_6d1695
        or esi, -0x1
        shr esi, cl
        or dword ptr [ebp - 0x8], -0x1
        mov dword ptr [ebp - 0xc], esi
        jmp short loc_6d16a5
    loc_6d1695:
        add ecx, -0x20
        or eax, -0x1
        xor esi, esi
        shr eax, cl
        mov dword ptr [ebp - 0xc], esi
        mov dword ptr [ebp - 0x8], eax
    loc_6d16a5:
        mov eax, dword ptr [crt_small_cursor_00faeb50]
        mov ebx, eax
        cmp ebx, edi
        mov dword ptr [ebp + 0x8], ebx
        jae short loc_6d16cc
    loc_6d16b3:
        mov ecx, dword ptr [ebx + 0x4]
        mov edi, dword ptr [ebx]
        and ecx, dword ptr [ebp - 0x8]
        and edi, esi
        or ecx, edi
        jne short loc_6d16cc
        add ebx, 0x14
        cmp ebx, dword ptr [ebp - 0x4]
        mov dword ptr [ebp + 0x8], ebx
        jb short loc_6d16b3
    loc_6d16cc:
        cmp ebx, dword ptr [ebp - 0x4]
        jne short loc_6d174a
        mov ebx, edx
    loc_6d16d3:
        cmp ebx, eax
        mov dword ptr [ebp + 0x8], ebx
        jae short loc_6d16ef
        mov ecx, dword ptr [ebx + 0x4]
        mov edi, dword ptr [ebx]
        and ecx, dword ptr [ebp - 0x8]
        and edi, esi
        or ecx, edi
        jne short loc_6d16ed
        add ebx, 0x14
        jmp short loc_6d16d3
    loc_6d16ed:
        cmp ebx, eax
    loc_6d16ef:
        jne short loc_6d174a
    loc_6d16f1:
        cmp ebx, dword ptr [ebp - 0x4]
        jae short loc_6d1707
        cmp dword ptr [ebx + 0x8], 0x0
        jne short loc_6d1704
        add ebx, 0x14
        mov dword ptr [ebp + 0x8], ebx
        jmp short loc_6d16f1
    loc_6d1704:
        cmp ebx, dword ptr [ebp - 0x4]
    loc_6d1707:
        jne short loc_6d172f
        mov ebx, edx
    loc_6d170b:
        cmp ebx, eax
        mov dword ptr [ebp + 0x8], ebx
        jae short loc_6d171f
        cmp dword ptr [ebx + 0x8], 0x0
        jne short loc_6d171d
        add ebx, 0x14
        jmp short loc_6d170b
    loc_6d171d:
        cmp ebx, eax
    loc_6d171f:
        jne short loc_6d172f
        call create_small_region_006d195e
        mov ebx, eax
        test ebx, ebx
        mov dword ptr [ebp + 0x8], ebx
        je short loc_6d1743
    loc_6d172f:
        push ebx
        call commit_small_group_006d1a0f
        pop ecx
        mov ecx, dword ptr [ebx + 0x10]
        mov dword ptr [ecx], eax
        mov eax, dword ptr [ebx + 0x10]
        cmp dword ptr [eax], -0x1
        jne short loc_6d174a
    loc_6d1743:
        xor eax, eax
        jmp loc_6d1959
    loc_6d174a:
        mov dword ptr [crt_small_cursor_00faeb50], ebx
        mov eax, dword ptr [ebx + 0x10]
        mov edx, dword ptr [eax]
        cmp edx, -0x1
        mov dword ptr [ebp - 0x4], edx
        je short loc_6d1771
        mov ecx, dword ptr [eax + 4*edx + 0xc4]
        mov edi, dword ptr [eax + 4*edx + 0x44]
        and ecx, dword ptr [ebp - 0x8]
        and edi, esi
        or ecx, edi
        jne short loc_6d17a8
    loc_6d1771:
        mov edx, dword ptr [eax + 0xc4]
        mov esi, dword ptr [eax + 0x44]
        and edx, dword ptr [ebp - 0x8]
        and esi, dword ptr [ebp - 0xc]
        and dword ptr [ebp - 0x4], 0x0
        lea ecx, [eax + 0x44]
        or edx, esi
        mov esi, dword ptr [ebp - 0xc]
        jne short loc_6d17a5
    loc_6d178e:
        mov edx, dword ptr [ecx + 0x84]
        inc dword ptr [ebp - 0x4]
        and edx, dword ptr [ebp - 0x8]
        add ecx, 0x4
        mov edi, esi
        and edi, dword ptr [ecx]
        or edx, edi
        je short loc_6d178e
    loc_6d17a5:
        mov edx, dword ptr [ebp - 0x4]
    loc_6d17a8:
        mov ecx, edx
        xor edi, edi
        imul ecx, ecx, 0x204
        lea ecx, [ecx + eax + 0x144]
        mov dword ptr [ebp - 0xc], ecx
        mov ecx, dword ptr [eax + 4*edx + 0x44]
        and ecx, esi
        jne short loc_6d17d1
        mov ecx, dword ptr [eax + 4*edx + 0xc4]
        push 0x20
        and ecx, dword ptr [ebp - 0x8]
        pop edi
    loc_6d17d1:
        test ecx, ecx
        jl short loc_6d17da
        shl ecx, 1
        inc edi
        jmp short loc_6d17d1
    loc_6d17da:
        mov ecx, dword ptr [ebp - 0xc]
        mov edx, dword ptr [ecx + 8*edi + 0x4]
        mov ecx, dword ptr [edx]
        sub ecx, dword ptr [ebp - 0x10]
        mov esi, ecx
        mov dword ptr [ebp - 0x8], ecx
        sar esi, 0x4
        dec esi
        cmp esi, 0x3f
        jle short loc_6d17f7
        push 0x3f
        pop esi
    loc_6d17f7:
        cmp esi, edi
        je loc_6d190c
        mov ecx, dword ptr [edx + 0x4]
        cmp ecx, dword ptr [edx + 0x8]
        jne short loc_6d1868
        cmp edi, 0x20
        jge short loc_6d1837
        mov ebx, 0x80000000
        mov ecx, edi
        shr ebx, cl
        mov ecx, dword ptr [ebp - 0x4]
        lea edi, [eax + edi + 0x4]
        not ebx
        mov dword ptr [ebp - 0x14], ebx
        and ebx, dword ptr [eax + 4*ecx + 0x44]
        mov dword ptr [eax + 4*ecx + 0x44], ebx
        dec byte ptr [edi]
        jne short loc_6d1865
        mov ebx, dword ptr [ebp + 0x8]
        mov ecx, dword ptr [ebp - 0x14]
        and dword ptr [ebx], ecx
        jmp short loc_6d1868
    loc_6d1837:
        lea ecx, [edi - 0x20]
        mov ebx, 0x80000000
        shr ebx, cl
        mov ecx, dword ptr [ebp - 0x4]
        lea edi, [eax + edi + 0x4]
        lea ecx, [eax + 4*ecx + 0xc4]
        not ebx
        and dword ptr [ecx], ebx
        dec byte ptr [edi]
        mov dword ptr [ebp - 0x14], ebx
        jne short loc_6d1865
        mov ebx, dword ptr [ebp + 0x8]
        mov ecx, dword ptr [ebp - 0x14]
        and dword ptr [ebx + 0x4], ecx
        jmp short loc_6d1868
    loc_6d1865:
        mov ebx, dword ptr [ebp + 0x8]
    loc_6d1868:
        mov ecx, dword ptr [edx + 0x8]
        mov edi, dword ptr [edx + 0x4]
        cmp dword ptr [ebp - 0x8], 0x0
        mov dword ptr [ecx + 0x4], edi
        mov ecx, dword ptr [edx + 0x4]
        mov edi, dword ptr [edx + 0x8]
        mov dword ptr [ecx + 0x8], edi
        je loc_6d1918
        mov ecx, dword ptr [ebp - 0xc]
        mov edi, dword ptr [ecx + 8*esi + 0x4]
        lea ecx, [ecx + 8*esi]
        mov dword ptr [edx + 0x4], edi
        mov dword ptr [edx + 0x8], ecx
        mov dword ptr [ecx + 0x4], edx
        mov ecx, dword ptr [edx + 0x4]
        mov dword ptr [ecx + 0x8], edx
        mov ecx, dword ptr [edx + 0x4]
        cmp ecx, dword ptr [edx + 0x8]
        jne short loc_6d1909
        mov cl, byte ptr [esi + eax + 0x4]
        cmp esi, 0x20
        mov byte ptr [ebp + 0xb], cl
        jge short loc_6d18da
        inc cl
        cmp byte ptr [ebp + 0xb], 0x0
        mov byte ptr [esi + eax + 0x4], cl
        jne short loc_6d18c8
        mov edi, 0x80000000
        mov ecx, esi
        shr edi, cl
        or dword ptr [ebx], edi
    loc_6d18c8:
        mov edi, 0x80000000
        mov ecx, esi
        shr edi, cl
        mov ecx, dword ptr [ebp - 0x4]
        or dword ptr [eax + 4*ecx + 0x44], edi
        jmp short loc_6d1909
    loc_6d18da:
        inc cl
        cmp byte ptr [ebp + 0xb], 0x0
        mov byte ptr [esi + eax + 0x4], cl
        jne short loc_6d18f3
        lea ecx, [esi - 0x20]
        mov edi, 0x80000000
        shr edi, cl
        or dword ptr [ebx + 0x4], edi
    loc_6d18f3:
        mov ecx, dword ptr [ebp - 0x4]
        lea edi, [eax + 4*ecx + 0xc4]
        lea ecx, [esi - 0x20]
        mov esi, 0x80000000
        shr esi, cl
        or dword ptr [edi], esi
    loc_6d1909:
        mov ecx, dword ptr [ebp - 0x8]
    loc_6d190c:
        test ecx, ecx
        je short loc_6d191b
        mov dword ptr [edx], ecx
        mov dword ptr [ecx + edx - 0x4], ecx
        jmp short loc_6d191b
    loc_6d1918:
        mov ecx, dword ptr [ebp - 0x8]
    loc_6d191b:
        mov esi, dword ptr [ebp - 0x10]
        add edx, ecx
        lea ecx, [esi + 0x1]
        mov dword ptr [edx], ecx
        mov dword ptr [edx + esi - 0x4], ecx
        mov esi, dword ptr [ebp - 0xc]
        mov ecx, dword ptr [esi]
        test ecx, ecx
        lea edi, [ecx + 0x1]
        mov dword ptr [esi], edi
        jne short loc_6d1951
        cmp ebx, dword ptr [crt_small_deferred_00faeb58]
        jne short loc_6d1951
        mov ecx, dword ptr [ebp - 0x4]
        cmp ecx, dword ptr [crt_small_deferred_group_00faeb4c]
        jne short loc_6d1951
        and dword ptr [crt_small_deferred_00faeb58], 0x0
    loc_6d1951:
        mov ecx, dword ptr [ebp - 0x4]
        mov dword ptr [eax], ecx
        lea eax, [edx + 0x4]
    loc_6d1959:
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
}

}

