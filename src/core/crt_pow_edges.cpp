#include "crt_pow.h"

namespace nr2003::core {

// NR2003.exe 006c5e35, original register and stack-frame contract.
__declspec(naked) void __cdecl crt_x87_pow_parity_006c5e35() {
    __asm {
        FLD ST(0)
        FRNDINT
        FCOMP
        MOV CL,0x0
        FSTSW AX
        SAHF
        JNZ pow_006c5e5a
        FMUL qword ptr [crt_pow_half_0075cc10]
        INC CL
        FLD ST(0)
        FRNDINT
        FCOMPP
        FSTSW AX
        SAHF
        JNZ pow_006c5e59
        INC CL
    pow_006c5e59:
        RET
    pow_006c5e5a:
        FSTP ST(0)
        RET
    }
}

// NR2003.exe 006cfe20, original register and stack-frame contract.
__declspec(naked) void __cdecl crt_x87_binary_error_frame_006cfe20() {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        ADD ESP,-0x20
        MOV dword ptr [EBP + -0x20],EAX
        MOV EAX,dword ptr [EBP + 0x18]
        MOV dword ptr [EBP + -0x10],EAX
        MOV EAX,dword ptr [EBP + 0x1c]
        MOV dword ptr [EBP + -0xc],EAX
        JMP crt_x87_error_frame_006cfe37 + 9
    }
}

// NR2003.exe 006cfe80, original register and stack-frame contract.
__declspec(naked) void __cdecl crt_x87_exp2_006cfe80() {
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

// NR2003.exe 006cfec5, original register and stack-frame contract.
__declspec(naked) void __cdecl crt_x87_fload_006cfec5() {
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

// NR2003.exe 006cff69, original register and stack-frame contract.
__declspec(naked) void __cdecl crt_x87_result_exit_006cff69() {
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
        CALL crt_x87_error_frame_006cfe37
        POP EDX
        RET
    pow_006cffae:
        CALL crt_x87_binary_error_frame_006cfe20
        POP EDX
        RET
    pow_006cffb5:
        FLDCW word ptr [ESP]
    pow_006cffb8:
        POP EDX
        RET
    pow_006cffba:
        FLD qword ptr [crt_pow_upshift_006fffac]
        FXCH
        FSCALE
        FSTP ST(1)
        FLD ST(0)
        FABS
        FCOMP qword ptr [crt_pow_minimum_006fff9c]
        FSTSW AX
        SAHF
        MOV EAX,0x4
        JNC pow_006cffa2
        FMUL qword ptr [crt_pow_underflow_006fffbc]
        JMP pow_006cffa2
    pow_006cffe3:
        FLD qword ptr [crt_pow_downshift_006fffa4]
        FXCH
        FSCALE
        FSTP ST(1)
        FLD ST(0)
        FABS
        FCOMP qword ptr [crt_pow_maximum_006fff94]
        FSTSW AX
        SAHF
        MOV EAX,0x3
        JBE pow_006cffa2
        FMUL qword ptr [crt_pow_overflow_006fffb4]
        JMP pow_006cffa2
    }
}

}

