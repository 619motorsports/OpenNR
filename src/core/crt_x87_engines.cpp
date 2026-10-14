#include "crt_x87.h"

namespace nr2003::core {

// NR2003.exe 0x006C6D5D, complete original body.
__declspec(naked) void __cdecl crt_x87_sin_006c6d5d() {
    __asm {
        PUSH EDX
        FSTCW word ptr [ESP]
        JZ math_006c6db4
        CMP word ptr [ESP],0x27f
        JZ math_006c6d72
        FLDCW word ptr [crt_x87_control_006fff88]
    math_006c6d72:
        FSIN
        FSTSW AX
        SAHF
        JP math_006c6d97
    math_006c6d7a:
        CMP dword ptr [crt_x87_fast_mode_00f9f1cc],0x0
        JNZ crt_x87_control_exit_006cff1e
        MOV EDX,0x1e
        LEA ECX,[crt_x87_name_sin_0075cc40]
        JMP crt_x87_math_exit_006cff2b
    math_006c6d97:
        FLD tbyte ptr [crt_x87_period_006fff8a]
        FXCH ST(1)
    math_006c6d9f:
        FPREM1
        FSTSW AX
        SAHF
        JP math_006c6d9f
        FSTP ST(1)
        FSIN
        JMP math_006c6d7a
    math_006c6dad:
        CALL crt_x87_nan_006cfeac
        JMP math_006c6dcf
    math_006c6db4:
        TEST EAX,0xfffff
        JNZ math_006c6dad
        CMP dword ptr [ESP + 0x8],0x0
        JNZ math_006c6dad
        FSTP ST(0)
        FLD tbyte ptr [crt_x87_nan_0075d5a0]
        MOV EAX,0x1
    math_006c6dcf:
        CMP dword ptr [crt_x87_fast_mode_00f9f1cc],0x0
        JNZ crt_x87_control_exit_006cff1e
        MOV EDX,0x1e
        LEA ECX,[crt_x87_name_sin_0075cc40]
        CALL crt_x87_error_frame_006cfe37
        POP EDX
        RET
    }
}

// NR2003.exe 0x006C6E0D, complete original body.
__declspec(naked) void __cdecl crt_x87_cos_006c6e0d() {
    __asm {
        PUSH EDX
        FSTCW word ptr [ESP]
        JZ math_006c6e64
        CMP word ptr [ESP],0x27f
        JZ math_006c6e22
        FLDCW word ptr [crt_x87_control_006fff88]
    math_006c6e22:
        FCOS
        FSTSW AX
        SAHF
        JP math_006c6e47
    math_006c6e2a:
        CMP dword ptr [crt_x87_fast_mode_00f9f1cc],0x0
        JNZ crt_x87_control_exit_006cff1e
        MOV EDX,0x12
        LEA ECX,[crt_x87_name_cos_0075cc50]
        JMP crt_x87_math_exit_006cff2b
    math_006c6e47:
        FLD tbyte ptr [crt_x87_period_006fff8a]
        FXCH ST(1)
    math_006c6e4f:
        FPREM1
        FSTSW AX
        SAHF
        JP math_006c6e4f
        FSTP ST(1)
        FCOS
        JMP math_006c6e2a
    math_006c6e5d:
        CALL crt_x87_nan_006cfeac
        JMP math_006c6e7f
    math_006c6e64:
        TEST EAX,0xfffff
        JNZ math_006c6e5d
        CMP dword ptr [ESP + 0x8],0x0
        JNZ math_006c6e5d
        FSTP ST(0)
        FLD tbyte ptr [crt_x87_nan_0075d5a0]
        MOV EAX,0x1
    math_006c6e7f:
        CMP dword ptr [crt_x87_fast_mode_00f9f1cc],0x0
        JNZ crt_x87_control_exit_006cff1e
        MOV EDX,0x12
        LEA ECX,[crt_x87_name_cos_0075cc50]
        CALL crt_x87_error_frame_006cfe37
        POP EDX
        RET
    }
}

// NR2003.exe 0x006C6EBD, complete original body.
__declspec(naked) void __cdecl crt_x87_sqrt_006c6ebd() {
    __asm {
        PUSH EDX
        FSTCW word ptr [ESP]
        MOV EAX,dword ptr [ESP + 0xc]
        JZ math_006c6f19
        CMP word ptr [ESP],0x27f
        JZ math_006c6ed5
        CALL crt_x87_set_precision_006cfe95
    math_006c6ed5:
        TEST EAX,0x80000000
        JNZ math_006c6efb
        FSQRT
    math_006c6ede:
        CMP dword ptr [crt_x87_fast_mode_00f9f1cc],0x0
        JNZ crt_x87_control_exit_006cff1e
        MOV EDX,0x5
        LEA ECX,[crt_x87_name_sqrt_0075cc60]
        JMP crt_x87_math_exit_006cff2b
    math_006c6efb:
        TEST EAX,0x7ff00000
        JNZ math_006c6f2e
        TEST EAX,0xfffff
        JNZ math_006c6f2e
        CMP dword ptr [ESP + 0x8],0x0
        JNZ math_006c6f2e
        JMP math_006c6ede
    math_006c6f12:
        CALL crt_x87_nan_006cfeac
        JMP math_006c6f3b
    math_006c6f19:
        TEST EAX,0xfffff
        JNZ math_006c6f12
        CMP dword ptr [ESP + 0x8],0x0
        JNZ math_006c6f12
        AND EAX,0x80000000
        JZ math_006c6ede
    math_006c6f2e:
        FSTP ST(0)
        FLD tbyte ptr [crt_x87_nan_0075d5a0]
        MOV EAX,0x1
    math_006c6f3b:
        CMP dword ptr [crt_x87_fast_mode_00f9f1cc],0x0
        JNZ crt_x87_control_exit_006cff1e
        MOV EDX,0x5
        LEA ECX,[crt_x87_name_sqrt_0075cc60]
        CALL crt_x87_error_frame_006cfe37
        POP EDX
        RET
    }
}

}

