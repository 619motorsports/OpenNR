#include "ogl_scene_lighting.h"

namespace nr::graphics {

const double ogl_scene_light_view_100674a0 = 1.0;

// rend_ogl.dll 1005B4B8..1005B4CD (22 bytes).
// Irreproducible custom ABI: MSVCRT internal x87 classifier reads the caller's
// stack double at [esp+8] and returns both EAX and EFLAGS (ZF=1 for Inf/NaN).
__declspec(naked) void __cdecl classify_ogl_light_double_1005b4b8() {
    __asm {
        mov eax, dword ptr [esp + 08h]
        and eax, 07ff00000h
        cmp eax, 07ff00000h
        je is_inf_or_nan
        ret
    is_inf_or_nan:
        mov eax, dword ptr [esp + 08h]
        ret
    }
}

// rend_ogl.dll 1005B45C..1005B474 (25 bytes).
// Irreproducible custom ABI: MSVCRT internal NaN classifier accepts high word
// in EAX and operand in ST(0), returning classification code in EAX.
__declspec(naked) void __cdecl classify_ogl_light_nan_1005b45c() {
    __asm {
        test eax, 080000h
        je is_snan
        mov eax, 07h
        ret
    is_snan:
        fadd qword ptr [ogl_scene_light_view_100674a0]
        mov eax, 01h
        ret
    }
}

// rend_ogl.dll 1005B4DB..1005B504 (42 bytes).
// Irreproducible custom ABI: MSVCRT internal x87 epilogue restores saved CW
// from [esp], pops EDX, and passes op/name in EDX/ECX on precision exception.
__declspec(naked) void __cdecl exit_ogl_light_math_1005b4db() {
    __asm {
        mov ax, word ptr [esp]
        cmp ax, 027fh
        je done
        and ax, 020h
        je restore_cw
        wait
        fnstsw ax
        and ax, 020h
        je restore_cw
        mov eax, 08h
        call ogl_pow_unary_error_frame_1005b3e7
        pop edx
        ret
    restore_cw:
        fldcw word ptr [esp]
    done:
        pop edx
        ret
    }
}

}
