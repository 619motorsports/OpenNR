#include "game_server_track_reset_startup.h"

namespace nr2003::core {
// Main 005BEA40, 118 bytes. Keep native pending arguments and x87 operands.
__declspec(naked) void __cdecl initialize_track_reset_descriptor_005bea40(void*, float, float, std::uint32_t, std::uint32_t) {
    __asm {
        fld	dword ptr [esp + 08h]
        fsqrt
        fdivr	qword ptr [offset nr::physics::track_constant_006e9808]
        call crt_x87_acos_006c72b0
        fld	st(0)
        fptan
        mov	dl, byte ptr [esp + 014h]
        mov	ecx, dword ptr [esp + 010h]
        xor	eax, eax
        test	dl, dl
        setne	al
        sub	ecx, eax
        mov	eax, 01h
        shl	eax, cl
        mov	ecx, dword ptr [esp + 04h]
        dec	eax
        test	dl, dl
        mov	dword ptr [esp + 014h], eax
        mov	dword ptr [ecx + 014h], eax
        fstp	st(0)
        je loc_005bea83
        neg	eax
        jmp loc_005bea85
    loc_005bea83:
        xor	eax, eax
    loc_005bea85:
        fld	dword ptr [esp + 0ch]
        fdivr	st, st(1)
        mov	dword ptr [ecx + 010h], eax
        fstp	dword ptr [ecx]
        fild	dword ptr [esp + 014h]
        fld	dword ptr [offset nr::physics::track_half_006ea44c]
        fadd	st, st(1)
        fdiv	st, st(3)
        fstp	dword ptr [ecx + 04h]
        fxch	st(2)
        fdiv	st, st(2)
        fstp	dword ptr [ecx + 08h]
        fstp	st(1)
        fld	dword ptr [esp + 0ch]
        fdiv	st, st(1)
        fstp	dword ptr [ecx + 0ch]
        fstp	st(0)
        ret
    }
}
}
