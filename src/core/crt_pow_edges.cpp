#include "crt_pow.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define CRT_POW_PROFILE(main, server) server
namespace nr2003::server {
#else
#define CRT_POW_PROFILE(main, server) main
namespace nr2003::core {
#endif

// Main 006C5E35 / Server 006C5945: consumes ST0 and returns parity in CL.
#if defined(NR2003_SERVER_FOREGROUND)
#define CRT_POW_PARITY_HALF crt_pow_half_0075bc80
__declspec(naked) void __cdecl crt_x87_pow_parity_006c5945() {
#else
#define CRT_POW_PARITY_HALF crt_pow_half_0075cc10
__declspec(naked) void __cdecl crt_x87_pow_parity_006c5e35() {
#endif
    __asm {
        FLD ST(0)
        FRNDINT
        FCOMP ST(1)
        MOV CL,0x0
        FSTSW AX
        SAHF
        JNZ parity_pop
        FMUL qword ptr [CRT_POW_PARITY_HALF]
        INC CL
        FLD ST(0)
        FRNDINT
        FCOMPP
        FSTSW AX
        SAHF
        JNZ parity_done
        INC CL
    parity_done:
        RET
    parity_pop:
        FSTP ST(0)
        RET
    }
}
#undef CRT_POW_PARITY_HALF

// Main 006CFE20 / Server 006CF930: enter the shared body past its prologue.
__declspec(naked) void __cdecl
CRT_POW_PROFILE(crt_x87_binary_error_frame_006cfe20, crt_x87_binary_error_frame_006cf930)() {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        ADD ESP,-0x20
        MOV dword ptr [EBP + -0x20],EAX
        MOV EAX,dword ptr [EBP + 0x18]
        MOV dword ptr [EBP + -0x10],EAX
        MOV EAX,dword ptr [EBP + 0x1c]
        MOV dword ptr [EBP + -0xc],EAX
        JMP CRT_POW_PROFILE(crt_x87_error_frame_006cfe37, crt_x87_error_frame_006cf947) + 9
    }
}

// Main 006CFE80 / Server 006CF990: original x87 stack contract.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) void __cdecl crt_x87_exp2_006cf990() {
#else
__declspec(naked) void __cdecl crt_x87_exp2_006cfe80() {
#endif
    __asm {
        FLD ST(0)
        FRNDINT
        FSUBR ST(1),ST(0)
        FXCH
        FCHS
        F2XM1
        FLD1
        FADDP ST(1),ST(0)
        FSCALE
        FSTP ST(1)
        RET
    }
}

// Main 006CFEC5 / Server 006CF9D5: load the value addressed by EDX into ST0.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) void __cdecl crt_x87_fload_006cf9d5() {
#else
__declspec(naked) void __cdecl crt_x87_fload_006cfec5() {
#endif
    __asm {
        MOV EAX,dword ptr [EDX + 0x4]
        AND EAX,0x7ff00000
        CMP EAX,0x7ff00000
        JZ pow_006cfed7
        FLD qword ptr [EDX]
        RET
    pow_006cfed7:
        MOV EAX,dword ptr [EDX + 0x4]
        SUB ESP,0xa
        OR EAX,0x7fff0000
        MOV dword ptr [ESP + 0x6],EAX
        MOV EAX,dword ptr [EDX + 0x4]
        MOV ECX,dword ptr [EDX]
        SHLD EAX,ECX,0xb
        SHL ECX,0xb
        MOV dword ptr [ESP + 0x4],EAX
        MOV dword ptr [ESP],ECX
        FLD tbyte ptr [ESP]
        ADD ESP,0xa
        TEST EAX,0x0
        MOV EAX,dword ptr [EDX + 0x4]
        RET
    }
}

// Main 006CFF69 / Server 006CFA79, original register and stack-frame contract.
__declspec(naked) void __cdecl
CRT_POW_PROFILE(crt_x87_result_exit_006cff69, crt_x87_result_exit_006cfa79)() {
    __asm {
        SUB ESP,0x8
        FST qword ptr [ESP]
        MOV EAX,dword ptr [ESP + 0x4]
        ADD ESP,0x8
        AND EAX,0x7ff00000
        JZ pow_006cffba
        CMP EAX,0x7ff00000
        JZ pow_006cffe3
        MOV AX,word ptr [ESP]
        CMP AX,0x27f
        JZ pow_006cffb8
        AND AX,0x20
        JNZ pow_006cffb5
        FSTSW AX
        AND AX,0x20
        JZ pow_006cffb5
        MOV EAX,0x8
    pow_006cffa2:
        CMP EDX,0x1d
        JZ pow_006cffae
        CALL CRT_POW_PROFILE(crt_x87_error_frame_006cfe37, crt_x87_error_frame_006cf947)
        POP EDX
        RET
    pow_006cffae:
        CALL CRT_POW_PROFILE(crt_x87_binary_error_frame_006cfe20, crt_x87_binary_error_frame_006cf930)
        POP EDX
        RET
    pow_006cffb5:
        FLDCW word ptr [ESP]
    pow_006cffb8:
        POP EDX
        RET
    pow_006cffba:
        FLD qword ptr [CRT_POW_PROFILE(crt_pow_upshift_006fffac, crt_pow_upshift_006fefac)]
        FXCH
        FSCALE
        FSTP ST(1)
        FLD ST(0)
        FABS
        FCOMP qword ptr [CRT_POW_PROFILE(crt_pow_minimum_006fff9c, crt_pow_minimum_006fef9c)]
        FSTSW AX
        SAHF
        MOV EAX,0x4
        JNC pow_006cffa2
        FMUL qword ptr [CRT_POW_PROFILE(crt_pow_underflow_006fffbc, crt_pow_underflow_006fefbc)]
        JMP pow_006cffa2
    pow_006cffe3:
        FLD qword ptr [CRT_POW_PROFILE(crt_pow_downshift_006fffa4, crt_pow_downshift_006fefa4)]
        FXCH
        FSCALE
        FSTP ST(1)
        FLD ST(0)
        FABS
        FCOMP qword ptr [CRT_POW_PROFILE(crt_pow_maximum_006fff94, crt_pow_maximum_006fef94)]
        FSTSW AX
        SAHF
        MOV EAX,0x3
        JBE pow_006cffa2
        FMUL qword ptr [CRT_POW_PROFILE(crt_pow_overflow_006fffb4, crt_pow_overflow_006fefb4)]
        JMP pow_006cffa2
    }
}

}

#undef CRT_POW_PROFILE

