#include "ogl_first_context.h"
#include <GL/glu.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These native x87 kernels require MSVC x86 inline assembly.
#endif

namespace nr::graphics {
// rend_ogl.dll 10059400, 57 bytes. The normal kernel retains EDX across this call.
__declspec(naked) std::uint32_t __cdecl next_ogl_random_10059400(std::uint32_t) {
    __asm {
        MOV ECX, DWORD PTR [ESP + 4]
        CMP ECX, 2
        JNC first_seed
        MOV EAX, DWORD PTR [ogl_random_seeds_1017a970 + ECX*4]
        IMUL EAX, EAX, 019660Dh
        ADD EAX, 03C6EF35Fh
        MOV DWORD PTR [ogl_random_seeds_1017a970 + ECX*4], EAX
        RET
    first_seed:
        MOV EAX, DWORD PTR [ogl_random_seeds_1017a970]
        IMUL EAX, EAX, 019660Dh
        ADD EAX, 03C6EF35Fh
        MOV DWORD PTR [ogl_random_seeds_1017a970], EAX
        RET
    }
}

// rend_ogl.dll 10059440, 35 bytes. The result remains in ST0.
__declspec(naked) double __cdecl uniform_ogl_random_10059440(std::uint32_t) {
    __asm {
        MOV EAX, DWORD PTR [ESP + 4]
        PUSH EAX
        CALL next_ogl_random_10059400
        AND EAX, 07FFFFFFEh
        ADD ESP, 4
        OR AL, 1
        MOV DWORD PTR [ESP + 4], EAX
        FILD DWORD PTR [ESP + 4]
        FMUL QWORD PTR [ogl_initial_math_100673d8]
        RET
    }
}

// rend_ogl.dll 10059470, 121 bytes. Retain the native rejection loop and x87 precision.
__declspec(naked) double __cdecl normal_ogl_random_10059470(std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        AND ESP, -8
        SUB ESP, 8
        MOV EDX, DWORD PTR [EBP + 8]
        JMP sample
    reject:
        FSTP ST(0)
    sample:
        PUSH EDX
        CALL uniform_ogl_random_10059440
        FSTP QWORD PTR [ESP + 4]
        PUSH EDX
        CALL uniform_ogl_random_10059440
        FSUB QWORD PTR [ogl_initial_math_10065560]
        ADD ESP, 8
        FDIV QWORD PTR [ESP]
        FMUL QWORD PTR [ogl_initial_math_100673f8]
        FLD ST(0)
        FMUL ST(0), ST(1)
        FLD QWORD PTR [ESP]
        FMUL QWORD PTR [ogl_initial_math_100673f0]
        FSUBR QWORD PTR [ogl_initial_math_100673e8]
        FLD ST(1)
        FCOMPP
        FNSTSW AX
        AND EAX, 04100h
        JNZ accept
        FLDLN2
        FLD QWORD PTR [ESP]
        FYL2X
        FMUL QWORD PTR [ogl_initial_math_100673e0]
        FXCH ST(1)
        FCOMPP
        FNSTSW AX
        AND EAX, 04100h
        JZ reject
        MOV ESP, EBP
        POP EBP
        RET
    accept:
        FSTP ST(0)
        MOV ESP, EBP
        POP EBP
        RET
    }
}

// rend_ogl.dll 10059614, 39 bytes. Input is ST0, output is EDX:EAX.
__declspec(naked) std::int64_t __cdecl truncate_ogl_x87_10059614() {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        ADD ESP, -12
        FSTCW WORD PTR [EBP - 2]
        WAIT
        MOV AX, WORD PTR [EBP - 2]
        OR AH, 0Ch
        MOV WORD PTR [EBP - 4], AX
        FLDCW WORD PTR [EBP - 4]
        FISTP QWORD PTR [EBP - 12]
        FLDCW WORD PTR [EBP - 2]
        MOV EAX, DWORD PTR [EBP - 12]
        MOV EDX, DWORD PTR [EBP - 8]
        LEAVE
        RET
    }
}

// rend_ogl.dll 100594F0, 6 bytes. Actual GLU import entry.
__declspec(naked) void __stdcall ortho_ogl_100594f0(double, double, double, double) {
    __asm { JMP gluOrtho2D }
}
}
