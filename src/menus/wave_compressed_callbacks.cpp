#include "wave_compressed.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

using nr2003::core::divide_signed64_006c6b50;

__declspec(naked) std::uint32_t __cdecl read_compressed_callback_004f0ba0(void*, std::uint32_t, std::uint32_t, CompressedWaveState*) {
    __asm {
        push ebx
        push ebp
        push edi
        mov edi, dword ptr [esp + 01ch]
        mov ebp, dword ptr [edi]
        test ebp, ebp
        je compressed_4f0bb9
        mov eax, dword ptr [ebp]
        mov ebx, dword ptr [ebp + 04h]
        inc eax
        mov dword ptr [ebp], eax
        jmp compressed_4f0bbb
    compressed_4f0bb9:
        xor ebx, ebx
    compressed_4f0bbb:
        test ebp, ebp
        je compressed_4f0bd8
        mov eax, dword ptr [ebp]
        dec eax
        mov dword ptr [ebp], eax
        jne compressed_4f0bd8
        mov ecx, ebp
        call dispose_wave_block_004f0f90
        push ebp
        call mem_free_005cfccc
        add esp, 04h
    compressed_4f0bd8:
        test ebx, ebx
        jle compressed_4f0c83
        mov ecx, dword ptr [edi + 02e4h]
        mov eax, ebx
        push esi
        mov esi, dword ptr [edi + 02e0h]
        mov edi, dword ptr [esp + 018h]
        push 00h
        cdq
        sub eax, esi
        push edi
        sbb edx, ecx
        push edx
        push eax
        call divide_signed64_006c6b50
        mov ebx, dword ptr [esp + 01ch]
        xor ecx, ecx
        cmp edx, ecx
        jg compressed_4f0c18
        jl compressed_4f0c12
        cmp eax, ebx
        jae compressed_4f0c18
    compressed_4f0c12:
        mov dword ptr [esp + 018h], eax
        jmp compressed_4f0c1c
    compressed_4f0c18:
        mov dword ptr [esp + 018h], ebx
    compressed_4f0c1c:
        test ebp, ebp
        je compressed_4f0c23
        inc dword ptr [ebp]
    compressed_4f0c23:
        mov ebx, dword ptr [esp + 018h]
        lea esi, [esi + ebp + 08h]
        imul ebx, edi
        mov edi, dword ptr [esp + 014h]
        mov ecx, ebx
        mov eax, ecx
        shr ecx, 02h
        rep movsd
        mov ecx, eax
        and ecx, 03h
        test ebp, ebp
        rep movsb
        je compressed_4f0c58
        mov eax, dword ptr [ebp]
        dec eax
        mov dword ptr [ebp], eax
        jne compressed_4f0c58
        push ebp
        call mem_free_005cfccc
        add esp, 04h
    compressed_4f0c58:
        mov eax, dword ptr [esp + 020h]
        xor ecx, ecx
        mov esi, dword ptr [eax + 02e0h]
        mov edx, dword ptr [eax + 02e4h]
        add ebx, esi
        pop esi
        adc ecx, edx
        pop edi
        mov dword ptr [eax + 02e0h], ebx
        mov dword ptr [eax + 02e4h], ecx
        mov eax, dword ptr [esp + 010h]
        pop ebp
        pop ebx
        ret
    compressed_4f0c83:
        pop edi
        pop ebp
        xor eax, eax
        pop ebx
        ret
    }
}

__declspec(naked) std::int32_t __cdecl seek_compressed_callback_004f0c90(CompressedWaveState*, std::int64_t, std::int32_t) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 08h]
        push esi
        push edi
        mov eax, dword ptr [ebx]
        test eax, eax
        je compressed_4f0ca7
        mov ecx, dword ptr [eax]
        mov edi, dword ptr [eax + 04h]
        inc ecx
        mov dword ptr [eax], ecx
        jmp compressed_4f0ca9
    compressed_4f0ca7:
        xor edi, edi
    compressed_4f0ca9:
        test eax, eax
        je compressed_4f0cbd
        mov ecx, dword ptr [eax]
        dec ecx
        mov dword ptr [eax], ecx
        jne compressed_4f0cbd
        push eax
        call mem_free_005cfccc
        add esp, 04h
    compressed_4f0cbd:
        test edi, edi
        jle compressed_4f0d30
        mov eax, dword ptr [esp + 01ch]
        sub eax, 00h
        je compressed_4f0cff
        dec eax
        je compressed_4f0ce5
        dec eax
        jne compressed_4f0d30
        mov eax, edi
        cdq
        mov ecx, edx
        mov edx, dword ptr [esp + 014h]
        mov esi, eax
        mov eax, dword ptr [esp + 018h]
        sub esi, edx
        sbb ecx, eax
        jmp compressed_4f0d07
    compressed_4f0ce5:
        mov esi, dword ptr [ebx + 02e0h]
        mov ecx, dword ptr [esp + 014h]
        mov eax, dword ptr [esp + 018h]
        add esi, ecx
        mov ecx, dword ptr [ebx + 02e4h]
        adc ecx, eax
        jmp compressed_4f0d07
    compressed_4f0cff:
        mov esi, dword ptr [esp + 014h]
        mov ecx, dword ptr [esp + 018h]
    compressed_4f0d07:
        test ecx, ecx
        jl compressed_4f0d30
        jg compressed_4f0d11
        test esi, esi
        jb compressed_4f0d30
    compressed_4f0d11:
        mov eax, edi
        cdq
        cmp ecx, edx
        jg compressed_4f0d30
        jl compressed_4f0d1e
        cmp esi, eax
        ja compressed_4f0d30
    compressed_4f0d1e:
        mov dword ptr [ebx + 02e0h], esi
        pop edi
        mov dword ptr [ebx + 02e4h], ecx
        pop esi
        xor eax, eax
        pop ebx
        ret
    compressed_4f0d30:
        pop edi
        pop esi
        or eax, -01h
        pop ebx
        ret
    }
}

}

