#include "context_protected.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) void __fastcall xor_bytes_00425e80(void*, void*, void*, const void*, const void*, std::uint32_t) {
    __asm {
        mov ecx, dword ptr [esp + 0xc]
        push ebx
        push esi
        mov esi, dword ptr [esp + 0x10]
        push edi
        mov edi, dword ptr [esp + 0x1c]
        cmp edi, 0x4
        jl producer_425ebc
        mov edx, edi
        push ebp
        shr edx, 0x2
        mov eax, edx
        neg eax
        lea edi, [edi + 4*eax]
        mov eax, dword ptr [esp + 0x14]
    producer_425ea5:
        mov ebx, dword ptr [esi]
        mov ebp, dword ptr [ecx]
        xor ebx, ebp
        add esi, 0x4
        mov dword ptr [eax], ebx
        add eax, 0x4
        add ecx, 0x4
        dec edx
        jne producer_425ea5
        pop ebp
        jmp producer_425ec0
    producer_425ebc:
        mov eax, dword ptr [esp + 0x10]
    producer_425ec0:
        test edi, edi
        je producer_425ed2
    producer_425ec4:
        mov dl, byte ptr [esi]
        mov bl, byte ptr [ecx]
        xor dl, bl
        mov byte ptr [eax], dl
        inc eax
        inc ecx
        inc esi
        dec edi
        jne producer_425ec4
    producer_425ed2:
        pop edi
        pop esi
        pop ebx
        ret 0x10
    }
}

}

