#include "crt_heap_resize.h"
#include "crt_memory.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl resize_small_block_006d1b0a(CrtSmallHeader*, void*, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0xc
        mov ecx, dword ptr [ebp + 0x8]
        mov eax, dword ptr [ebp + 0x10]
        push ebx
        push esi
        push edi
        mov edi, dword ptr [ebp + 0xc]
        mov edx, edi
        lea esi, [eax + 0x17]
        sub edx, dword ptr [ecx + 0xc]
        mov eax, dword ptr [ecx + 0x10]
        and esi, -0x10
        shr edx, 0xf
        mov ecx, edx
        imul ecx, ecx, 0x204
        lea ecx, [ecx + eax + 0x144]
        mov dword ptr [ebp - 0xc], ecx
        mov ecx, dword ptr [edi - 0x4]
        dec ecx
        cmp esi, ecx
        mov dword ptr [ebp + 0x10], ecx
        mov ebx, dword ptr [ecx + edi - 0x4]
        lea edi, [ecx + edi - 0x4]
        mov dword ptr [ebp - 0x4], ebx
        jle loc_6d1cb8
        test bl, 0x1
        jne loc_6d1cb1
        add ebx, ecx
        cmp esi, ebx
        jg loc_6d1cb1
        mov ecx, dword ptr [ebp - 0x4]
        sar ecx, 0x4
        dec ecx
        cmp ecx, 0x3f
        mov dword ptr [ebp - 0x8], ecx
        jbe short loc_6d1b81
        push 0x3f
        pop ecx
        mov dword ptr [ebp - 0x8], ecx
    loc_6d1b81:
        mov ebx, dword ptr [edi + 0x4]
        cmp ebx, dword ptr [edi + 0x8]
        jne short loc_6d1bd1
        cmp ecx, 0x20
        jae short loc_6d1bad
        mov ebx, 0x80000000
        shr ebx, cl
        mov ecx, dword ptr [ebp - 0x8]
        lea ecx, [ecx + eax + 0x4]
        not ebx
        and dword ptr [eax + 4*edx + 0x44], ebx
        dec byte ptr [ecx]
        jne short loc_6d1bd1
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx], ebx
        jmp short loc_6d1bd1
    loc_6d1bad:
        add ecx, -0x20
        mov ebx, 0x80000000
        shr ebx, cl
        mov ecx, dword ptr [ebp - 0x8]
        lea ecx, [ecx + eax + 0x4]
        not ebx
        and dword ptr [eax + 4*edx + 0xc4], ebx
        dec byte ptr [ecx]
        jne short loc_6d1bd1
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx + 0x4], ebx
    loc_6d1bd1:
        mov ecx, dword ptr [edi + 0x8]
        mov ebx, dword ptr [edi + 0x4]
        mov dword ptr [ecx + 0x4], ebx
        mov ecx, dword ptr [edi + 0x4]
        mov edi, dword ptr [edi + 0x8]
        mov dword ptr [ecx + 0x8], edi
        mov ecx, dword ptr [ebp + 0x10]
        sub ecx, esi
        add dword ptr [ebp - 0x4], ecx
        cmp dword ptr [ebp - 0x4], 0x0
        jle loc_6d1c9f
        mov edi, dword ptr [ebp - 0x4]
        mov ecx, dword ptr [ebp + 0xc]
        sar edi, 0x4
        dec edi
        lea ecx, [ecx + esi - 0x4]
        cmp edi, 0x3f
        jbe short loc_6d1c0b
        push 0x3f
        pop edi
    loc_6d1c0b:
        mov ebx, dword ptr [ebp - 0xc]
        lea ebx, [ebx + 8*edi]
        mov dword ptr [ebp + 0x10], ebx
        mov ebx, dword ptr [ebx + 0x4]
        mov dword ptr [ecx + 0x4], ebx
        mov ebx, dword ptr [ebp + 0x10]
        mov dword ptr [ecx + 0x8], ebx
        mov dword ptr [ebx + 0x4], ecx
        mov ebx, dword ptr [ecx + 0x4]
        mov dword ptr [ebx + 0x8], ecx
        mov ebx, dword ptr [ecx + 0x4]
        cmp ebx, dword ptr [ecx + 0x8]
        jne short loc_6d1c8d
        mov cl, byte ptr [edi + eax + 0x4]
        cmp edi, 0x20
        mov byte ptr [ebp + 0x13], cl
        inc cl
        mov byte ptr [edi + eax + 0x4], cl
        jae short loc_6d1c64
        cmp byte ptr [ebp + 0x13], 0x0
        jne short loc_6d1c57
        mov ebx, 0x80000000
        mov ecx, edi
        shr ebx, cl
        mov ecx, dword ptr [ebp + 0x8]
        or dword ptr [ecx], ebx
    loc_6d1c57:
        lea eax, [eax + 4*edx + 0x44]
        mov edx, 0x80000000
        mov ecx, edi
        jmp short loc_6d1c89
    loc_6d1c64:
        cmp byte ptr [ebp + 0x13], 0x0
        jne short loc_6d1c7a
        lea ecx, [edi - 0x20]
        mov ebx, 0x80000000
        shr ebx, cl
        mov ecx, dword ptr [ebp + 0x8]
        or dword ptr [ecx + 0x4], ebx
    loc_6d1c7a:
        lea eax, [eax + 4*edx + 0xc4]
        lea ecx, [edi - 0x20]
        mov edx, 0x80000000
    loc_6d1c89:
        shr edx, cl
        or dword ptr [eax], edx
    loc_6d1c8d:
        mov edx, dword ptr [ebp + 0xc]
        mov ecx, dword ptr [ebp - 0x4]
        lea eax, [edx + esi - 0x4]
        mov dword ptr [eax], ecx
        mov dword ptr [ecx + eax - 0x4], ecx
        jmp short loc_6d1ca2
    loc_6d1c9f:
        mov edx, dword ptr [ebp + 0xc]
    loc_6d1ca2:
        lea eax, [esi + 0x1]
        mov dword ptr [edx - 0x4], eax
        mov dword ptr [edx + esi - 0x8], eax
        jmp loc_6d1df8
    loc_6d1cb1:
        xor eax, eax
        jmp loc_6d1dfb
    loc_6d1cb8:
        jge loc_6d1df8
        mov ebx, dword ptr [ebp + 0xc]
        sub dword ptr [ebp + 0x10], esi
        lea ecx, [esi + 0x1]
        mov dword ptr [ebx - 0x4], ecx
        lea ebx, [ebx + esi - 0x4]
        mov esi, dword ptr [ebp + 0x10]
        mov dword ptr [ebp + 0xc], ebx
        sar esi, 0x4
        dec esi
        mov dword ptr [ebx - 0x4], ecx
        cmp esi, 0x3f
        jbe short loc_6d1ce3
        push 0x3f
        pop esi
    loc_6d1ce3:
        test byte ptr [ebp - 0x4], 0x1
        jne loc_6d1d72
        mov esi, dword ptr [ebp - 0x4]
        sar esi, 0x4
        dec esi
        cmp esi, 0x3f
        jbe short loc_6d1cfc
        push 0x3f
        pop esi
    loc_6d1cfc:
        mov ecx, dword ptr [edi + 0x4]
        cmp ecx, dword ptr [edi + 0x8]
        jne short loc_6d1d4b
        cmp esi, 0x20
        jae short loc_6d1d27
        mov ebx, 0x80000000
        mov ecx, esi
        shr ebx, cl
        lea esi, [esi + eax + 0x4]
        not ebx
        and dword ptr [eax + 4*edx + 0x44], ebx
        dec byte ptr [esi]
        jne short loc_6d1d48
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx], ebx
        jmp short loc_6d1d48
    loc_6d1d27:
        lea ecx, [esi - 0x20]
        mov ebx, 0x80000000
        shr ebx, cl
        lea ecx, [esi + eax + 0x4]
        not ebx
        and dword ptr [eax + 4*edx + 0xc4], ebx
        dec byte ptr [ecx]
        jne short loc_6d1d48
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx + 0x4], ebx
    loc_6d1d48:
        mov ebx, dword ptr [ebp + 0xc]
    loc_6d1d4b:
        mov ecx, dword ptr [edi + 0x8]
        mov esi, dword ptr [edi + 0x4]
        mov dword ptr [ecx + 0x4], esi
        mov ecx, dword ptr [edi + 0x4]
        mov esi, dword ptr [edi + 0x8]
        mov dword ptr [ecx + 0x8], esi
        mov esi, dword ptr [ebp + 0x10]
        add esi, dword ptr [ebp - 0x4]
        mov dword ptr [ebp + 0x10], esi
        sar esi, 0x4
        dec esi
        cmp esi, 0x3f
        jbe short loc_6d1d72
        push 0x3f
        pop esi
    loc_6d1d72:
        mov ecx, dword ptr [ebp - 0xc]
        mov edi, dword ptr [ecx + 8*esi + 0x4]
        lea ecx, [ecx + 8*esi]
        mov dword ptr [ebx + 0x4], edi
        mov dword ptr [ebx + 0x8], ecx
        mov dword ptr [ecx + 0x4], ebx
        mov ecx, dword ptr [ebx + 0x4]
        mov dword ptr [ecx + 0x8], ebx
        mov ecx, dword ptr [ebx + 0x4]
        cmp ecx, dword ptr [ebx + 0x8]
        jne short loc_6d1def
        mov cl, byte ptr [esi + eax + 0x4]
        cmp esi, 0x20
        mov byte ptr [ebp + 0xf], cl
        inc cl
        mov byte ptr [esi + eax + 0x4], cl
        jae short loc_6d1dc6
        cmp byte ptr [ebp + 0xf], 0x0
        jne short loc_6d1db9
        mov edi, 0x80000000
        mov ecx, esi
        shr edi, cl
        mov ecx, dword ptr [ebp + 0x8]
        or dword ptr [ecx], edi
    loc_6d1db9:
        lea eax, [eax + 4*edx + 0x44]
        mov edx, 0x80000000
        mov ecx, esi
        jmp short loc_6d1deb
    loc_6d1dc6:
        cmp byte ptr [ebp + 0xf], 0x0
        jne short loc_6d1ddc
        lea ecx, [esi - 0x20]
        mov edi, 0x80000000
        shr edi, cl
        mov ecx, dword ptr [ebp + 0x8]
        or dword ptr [ecx + 0x4], edi
    loc_6d1ddc:
        lea eax, [eax + 4*edx + 0xc4]
        lea ecx, [esi - 0x20]
        mov edx, 0x80000000
    loc_6d1deb:
        shr edx, cl
        or dword ptr [eax], edx
    loc_6d1def:
        mov eax, dword ptr [ebp + 0x10]
        mov dword ptr [ebx], eax
        mov dword ptr [eax + ebx - 0x4], eax
    loc_6d1df8:
        push 0x1
        pop eax
    loc_6d1dfb:
        pop edi
        pop esi
        pop ebx
        leave
        ret
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        test eax, eax
        je loc_6d1ed0
        mov ecx, dword ptr [crt_small_deferred_group_00faeb4c]
        push 0x4000
        shl ecx, 0xf
        add ecx, dword ptr [eax + 0xc]
        push 0x8000
        push ecx
        call dword ptr [VirtualFree]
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
        jne short loc_6d1e77
        and dword ptr [eax + 0x4], -0x2
        mov eax, dword ptr [crt_small_deferred_00faeb58]
    loc_6d1e77:
        cmp dword ptr [eax + 0x8], -0x1
        jne short loc_6d1ec9
        cmp dword ptr [crt_small_count_00faeb5c], 0x1
        jle short loc_6d1ec9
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
        add esp, 0xc
        dec dword ptr [crt_small_count_00faeb5c]
    loc_6d1ec9:
        and dword ptr [crt_small_deferred_00faeb58], 0x0
    loc_6d1ed0:
        ret
    }
}

}
