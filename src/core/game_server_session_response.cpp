#include "game_server_session_advance.h"

namespace nr2003::core {
// Main 005A3BE0, 29 bytes. Keep each polynomial step extended in ST0.
__declspec(naked) void __cdecl session_engine_polynomial_005a3be0(std::uint32_t) {
    __asm {
        fld dword ptr [session_engine_polynomial_006f6f50 + 10h]
        mov eax, OFFSET session_engine_polynomial_006f6f50 + 0Ch
    polynomial_step:
        fmul dword ptr [esp + 4]
        sub eax, 4
        cmp eax, OFFSET session_engine_polynomial_006f6f50
        fadd dword ptr [eax + 4]
        jge polynomial_step
        ret
    }
}

// Main 005A3BA0, 54 bytes. The scaled second input overwrites its original public word.
__declspec(naked) void __cdecl session_engine_response_005a3ba0(std::uint32_t,std::uint32_t,std::uint32_t) {
    __asm {
        fld dword ptr [esp + 8]
        fmul dword ptr [session_engine_response_scale_006f6f78]
        mov eax, [esp + 4]
        push eax
        fstp dword ptr [esp + 0Ch]
        call session_engine_polynomial_005a3be0
        fmul dword ptr [esp + 10h]
        add esp, 4
        fmul dword ptr [session_engine_response_drag_006f6f74]
        fsubr dword ptr [esp + 8]
        fld dword ptr [esp + 4]
        fadd dword ptr [session_engine_response_bias_006ee350]
        fdivp st(1), st(0)
        ret
    }
}
}
