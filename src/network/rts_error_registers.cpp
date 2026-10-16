#include "rts_error_startup.h"

namespace nr2003::network {

// Bridge the real register callback ABI without exposing a DF-set state to C++.
__declspec(naked) void __cdecl rts_error_invoke(RtsErrorRoutine, RtsErrorRegisters*) {
    __asm {
        push ebp
        mov ebp, esp
        pushad
        push dword ptr [ebp + 12]
        push dword ptr [ebp + 8]
        mov eax, [esp + 4]
        test dword ptr [eax + 32], 400h
        jz load_registers
        std
    load_registers:
        mov edi, [eax]
        mov esi, [eax + 4]
        mov ebp, [eax + 8]
        mov ebx, [eax + 16]
        mov edx, [eax + 20]
        mov ecx, [eax + 24]
        mov eax, [eax + 28]
        call dword ptr [esp]
        pushfd
        pushad
        cld
        mov edi, [esp + 40]
        mov eax, [esp]
        mov [edi], eax
        mov eax, [esp + 4]
        mov [edi + 4], eax
        mov eax, [esp + 8]
        mov [edi + 8], eax
        mov eax, [esp + 16]
        mov [edi + 16], eax
        mov eax, [esp + 20]
        mov [edi + 20], eax
        mov eax, [esp + 24]
        mov [edi + 24], eax
        mov eax, [esp + 28]
        mov [edi + 28], eax
        mov eax, [esp + 32]
        mov [edi + 32], eax
        add esp, 44
        popad
        pop ebp
        ret
    }
}
}
