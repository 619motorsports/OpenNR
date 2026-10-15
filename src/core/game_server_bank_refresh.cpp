#include "game_server_model_updates.h"

namespace nr2003::core {
// NR2003.exe 00577CB0, 230 bytes. Two minima remain extended until the native list stores.
__declspec(naked) void __thiscall ServerBankModel::refresh_00577cb0() {
    __asm {
        mov edx, [ecx + 8]
        sub esp, 030h
        test edx, edx
        jz refresh_done
        mov eax, [ecx + 038h]
        fld dword ptr [eax + 024h]
        fsub dword ptr [eax + 014h]
        mov eax, [ecx + 028h]
        fld dword ptr [eax + 024h]
        fsub dword ptr [eax + 014h]
        mov eax, [ecx + 02Ch]
        fstp dword ptr [esp]
        fld dword ptr [eax + 024h]
        fsub dword ptr [eax + 014h]
        mov eax, [ecx + 030h]
        mov ecx, [ecx + 034h]
        fstp dword ptr [esp + 0Ch]
        fld dword ptr [eax + 024h]
        fsub dword ptr [eax + 014h]
        fstp dword ptr [esp + 018h]
        fld dword ptr [ecx + 024h]
        fsub dword ptr [ecx + 014h]
        fstp dword ptr [esp + 024h]
        fcom dword ptr [esp]
        fnstsw ax
        and eax, 04100h
        jnz refresh_first_min
        fstp st(0)
        fld dword ptr [esp]
    refresh_first_min:
        fcom dword ptr [esp + 0Ch]
        fnstsw ax
        and eax, 04100h
        jnz refresh_second_min
        fstp st(0)
        fld dword ptr [esp + 0Ch]
    refresh_second_min:
        fld dword ptr [esp + 018h]
        fld dword ptr [esp + 018h]
        fcomp dword ptr [esp + 024h]
        fnstsw ax
        and eax, 04100h
        jnz refresh_third_min
        fstp st(0)
        fld dword ptr [esp + 024h]
    refresh_third_min:
        mov eax, [edx + 010h]
        test eax, eax
        jz refresh_pop
        fld st(1)
        fmul dword ptr [eax + 8]
        fadd dword ptr [eax + 014h]
        fstp dword ptr [eax + 014h]
        mov eax, [eax + 018h]
        fmul dword ptr [eax + 8]
        fadd dword ptr [eax + 014h]
        fstp dword ptr [eax + 014h]
        mov eax, [eax + 018h]
        mov ecx, [eax + 018h]
        mov edx, [ecx + 018h]
        mov eax, [edx + 018h]
        mov ecx, [eax + 018h]
        mov edx, [ecx + 018h]
        mov eax, [edx + 018h]
        fld dword ptr [eax + 8]
        fmul st(0), st(1)
        fadd dword ptr [eax + 014h]
        fstp dword ptr [eax + 014h]
        mov eax, [eax + 018h]
        fld dword ptr [eax + 8]
        fmul st(0), st(1)
        fadd dword ptr [eax + 014h]
        fstp dword ptr [eax + 014h]
        fstp st(0)
        add esp, 030h
        ret
    refresh_pop:
        fstp st(0)
        fstp st(0)
    refresh_done:
        add esp, 030h
        ret
    }
}
}
