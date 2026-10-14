#include "context_protected.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) std::uint32_t* __fastcall allocate_protected_cell_004f6900(ProtectedPool*) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x8
        mov eax, dword ptr [ecx + 0x4]
        push esi
        xor esi, esi
        push edi
        test eax, eax
        jle pool_4f6957
        xor edx, edx
    pool_4f6913:
        mov eax, dword ptr [ecx + 0x8]
        add eax, edx
        mov dword ptr [ebp - 0x4], eax
        mov eax, dword ptr [ebp - 0x4]
        _emit 0xF0
        inc dword ptr [eax]
        mov eax, 0x1
        je pool_4f6929
        dec eax
    pool_4f6929:
        mov dword ptr [ebp - 0x8], eax
        mov eax, dword ptr [ebp - 0x8]
        test eax, eax
        je pool_4f693e
        mov eax, dword ptr [ecx + 0x8]
        mov edi, dword ptr [eax + edx + 0x8]
        test edi, edi
        jne pool_4f695f
    pool_4f693e:
        mov eax, dword ptr [ecx + 0x8]
        add eax, edx
        mov dword ptr [ebp - 0x4], eax
        mov eax, dword ptr [ebp - 0x4]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, dword ptr [ecx + 0x4]
        inc esi
        add edx, 0xc
        cmp esi, eax
        jl pool_4f6913
    pool_4f6957:
        pop edi
        xor eax, eax
        pop esi
        mov esp, ebp
        pop ebp
        ret
    pool_4f695f:
        mov edx, dword ptr [ecx + 0x8]
        lea eax, [esi + 2*esi]
        shl eax, 0x2
        mov esi, dword ptr [edx + eax + 0x8]
        mov edi, dword ptr [edx + eax + 0x8]
        lea edx, [edx + eax + 0x8]
        mov edi, dword ptr [edi]
        mov dword ptr [edx], edi
        mov edx, dword ptr [ecx + 0x8]
        mov edi, dword ptr [edx + eax + 0x4]
        lea edx, [edx + eax + 0x4]
        dec edi
        mov dword ptr [edx], edi
        mov ecx, dword ptr [ecx + 0x8]
        add ecx, eax
        mov dword ptr [ebp - 0x8], ecx
        mov eax, dword ptr [ebp - 0x8]
        _emit 0xF0
        dec dword ptr [eax]
        mov eax, esi
        pop edi
        pop esi
        mov esp, ebp
        pop ebp
        ret
    }
}

}

