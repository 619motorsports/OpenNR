#include "ogl_fp_startup.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 1005F6B4, 53 bytes. Keep the original waiting FSTCW and argument-slot FLDCW.
__declspec(naked) std::uint32_t __cdecl control_ogl_x87_1005f6b4(std::uint32_t, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        PUSH ESI
        FSTCW word ptr [EBP - 4]
        PUSH dword ptr [EBP - 4]
        CALL decode_ogl_control_word_1005f6ff
        MOV ESI,EAX
        MOV EAX,dword ptr [EBP + 0Ch]
        NOT EAX
        AND ESI,EAX
        MOV EAX,dword ptr [EBP + 8]
        AND EAX,dword ptr [EBP + 0Ch]
        OR ESI,EAX
        PUSH ESI
        CALL encode_ogl_control_word_1005f791
        POP ECX
        MOV dword ptr [EBP + 0Ch],EAX
        POP ECX
        FLDCW word ptr [EBP + 0Ch]
        MOV EAX,ESI
        POP ESI
        LEAVE
        RET
    }
}

// rend_ogl.dll 1005A5FF, 62 bytes. The historical FDIV probe depends on x87 rounding and flags.
__declspec(naked) int __cdecl probe_ogl_divide_1005a5ff() {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,18h
        FLD qword ptr [ogl_divide_denominator_10067410]
        FSTP qword ptr [EBP - 8]
        FLD qword ptr [ogl_divide_numerator_10067408]
        FSTP qword ptr [EBP - 10h]
        FLD qword ptr [EBP - 10h]
        FDIV qword ptr [EBP - 8]
        FMUL qword ptr [EBP - 8]
        FSUBR qword ptr [EBP - 10h]
        FSTP qword ptr [EBP - 18h]
        FLD qword ptr [EBP - 18h]
        FCOMP qword ptr [ogl_divide_threshold_10067400]
        FNSTSW AX
        SAHF
        JBE loc_no_divide_error
        PUSH 1
        POP EAX
        LEAVE
        RET
    loc_no_divide_error:
        XOR EAX,EAX
        LEAVE
        RET
    }
}

}
