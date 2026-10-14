#include "context_protected.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) void __fastcall free_protected_cell_004f69a0(ProtectedPool*, void*, std::uint32_t*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x8
        mov eax, dword ptr [ecx + 0x4]
        push ebx
        push esi
        push edi
        xor edi, edi
        xor edx, edx
        test eax, eax
        mov ebx, 0x600
        jle pool_4f6a05
        xor esi, esi
    pool_4f69bb:
        mov eax, dword ptr [ecx + 0x8]
        add eax, esi
        mov dword ptr [ebp - 0x4], eax
        mov eax, dword ptr [ebp - 0x4]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je pool_4f69d1
        dec eax
    pool_4f69d1:
        mov dword ptr [ebp - 0x8], eax
        mov eax, dword ptr [ebp - 0x8]
        test eax, eax
        je pool_4f69ec
        mov eax, dword ptr [ecx + 0x8]
        cmp dword ptr [eax + esi + 0x4], ebx
        lea eax, [eax + esi + 0x4]
        jge pool_4f69ec
        mov ebx, dword ptr [eax]
        mov edx, edi
    pool_4f69ec:
        mov eax, dword ptr [ecx + 0x8]
        add eax, esi
        mov dword ptr [ebp - 0x4], eax
        mov eax, dword ptr [ebp - 0x4]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, dword ptr [ecx + 0x4]
        inc edi
        add esi, 0xc
        cmp edi, eax
        jl pool_4f69bb
    pool_4f6a05:
        mov eax, dword ptr [ecx + 0x8]
        lea esi, [edx + 2*edx]
        shl esi, 0x2
        add eax, esi
        mov dword ptr [ebp - 0x8], eax
        mov eax, dword ptr [ebp - 0x8]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je pool_4f6a21
        dec eax
    pool_4f6a21:
        mov dword ptr [ebp - 0x4], eax
        mov eax, dword ptr [ebp - 0x4]
        test eax, eax
        jne pool_4f6a42
        mov eax, dword ptr [ecx + 0x8]
        add eax, esi
        mov dword ptr [ebp - 0x8], eax
        mov eax, dword ptr [ebp - 0x8]
        _emit 0xF0
        dec dword ptr [eax]
        lea eax, [edx + 0x1]
        cdq
        idiv dword ptr [ecx + 0x4]
        jmp pool_4f6a05
    pool_4f6a42:
        lea eax, [edx + 2*edx]
        mov edx, dword ptr [ecx + 0x8]
        shl eax, 0x2
        mov esi, dword ptr [edx + eax + 0x8]
        mov edx, dword ptr [ebp + 0x8]
        mov dword ptr [edx], esi
        mov esi, dword ptr [ecx + 0x8]
        mov dword ptr [esi + eax + 0x8], edx
        mov edx, dword ptr [ecx + 0x8]
        mov esi, dword ptr [edx + eax + 0x4]
        lea edx, [edx + eax + 0x4]
        inc esi
        mov dword ptr [edx], esi
        mov ecx, dword ptr [ecx + 0x8]
        add ecx, eax
        mov dword ptr [ebp + 0x8], ecx
        mov eax, dword ptr [ebp + 0x8]
        _emit 0xF0
        dec dword ptr [eax]
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 0x4
    }
}

}

