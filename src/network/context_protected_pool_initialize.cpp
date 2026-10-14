#include "context_protected.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) void __fastcall initialize_protected_pool_004f6a80(ProtectedPool*, void*, void*, std::int32_t, std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 0x8]
        push ebx
        mov ebx, dword ptr [esp + 0x10]
        push ebp
        xor ebp, ebp
        push esi
        lea edx, [ebx + 2*ebx]
        push edi
        shl edx, 0x2
        sub eax, edx
        mov dword ptr [ecx], 0x4
        cmp eax, ebp
        mov dword ptr [ecx + 0x4], ebp
        mov dword ptr [ecx + 0x8], ebp
        jle pool_4f6b21
        mov esi, dword ptr [esp + 0x14]
        xor edi, edi
        mov dword ptr [ecx + 0x8], esi
        add esi, edx
        cmp ebx, ebp
        mov dword ptr [ecx + 0x4], ebx
        jle pool_4f6add
        xor edx, edx
    pool_4f6aba:
        mov ebx, dword ptr [ecx + 0x8]
        inc edi
        mov dword ptr [edx + ebx], 0xffffffff
        mov ebx, dword ptr [ecx + 0x8]
        mov dword ptr [ebx + edx + 0x8], ebp
        mov ebx, dword ptr [ecx + 0x8]
        mov dword ptr [ebx + edx + 0x4], ebp
        mov ebx, dword ptr [ecx + 0x4]
        add edx, 0xc
        cmp edi, ebx
        jl pool_4f6aba
    pool_4f6add:
        mov edi, dword ptr [ecx]
        cdq
        idiv edi
        imul eax, edi
        add eax, esi
        xor edi, edi
        cmp esi, eax
        jae pool_4f6b21
    pool_4f6aed:
        mov ebx, dword ptr [ecx + 0x8]
        lea edx, [edi + 2*edi]
        shl edx, 0x2
        mov ebx, dword ptr [ebx + edx + 0x8]
        mov dword ptr [esi], ebx
        mov ebx, dword ptr [ecx + 0x8]
        mov dword ptr [ebx + edx + 0x8], esi
        mov ebx, dword ptr [ecx + 0x8]
        lea edx, [ebx + edx + 0x4]
        mov ebx, dword ptr [edx]
        inc ebx
        mov dword ptr [edx], ebx
        mov edx, dword ptr [ecx]
        add esi, edx
        mov edx, dword ptr [ecx + 0x4]
        inc edi
        cmp edi, edx
        jne pool_4f6b1d
        xor edi, edi
    pool_4f6b1d:
        cmp esi, eax
        jb pool_4f6aed
    pool_4f6b21:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 0xc
    }
}

}

