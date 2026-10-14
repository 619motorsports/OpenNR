#include "crt_pow.h"

namespace nr2003::core {

// NR2003.exe 006c5c40, original register and stack-frame contract.
__declspec(naked) void __cdecl crt_x87_pow_006c5c40() {
    __asm {
        SUB ESP,0x10
        FXCH
        FSTP qword ptr [ESP]
        FST qword ptr [ESP + 0x8]
        MOV EAX,dword ptr [ESP + 0xc]
        CALL crt_x87_pow_kernel_006c5c62
        ADD ESP,0x10
        RET
    }
}

// NR2003.exe 006c5c62, original register and stack-frame contract.
__declspec(naked) void __cdecl crt_x87_pow_kernel_006c5c62() {
    __asm {
        MOV ECX,EAX
        PUSH EAX
        FSTCW word ptr [ESP]
        CMP word ptr [ESP],0x27f
        JZ pow_006c5c76
        CALL crt_x87_set_precision_006cfe95
    pow_006c5c76:
        AND ECX,0x7ff00000
        LEA EDX,[ESP + 0x8]
        CMP ECX,0x7ff00000
        JZ pow_006c5d29
        CALL crt_x87_fload_006cfec5
        JZ pow_006c5d25
        TEST EAX,0x7ff00000
        JZ pow_006c5d98
    pow_006c5ca2:
        MOV CL,byte ptr [ESP + 0xf]
        AND CL,0x80
        JNZ pow_006c5e10
    pow_006c5caf:
        FYL2X
        CALL crt_x87_exp2_006cfe80
        CMP CL,0x1
        JNZ pow_006c5cbd
        FCHS
    pow_006c5cbd:
        CMP dword ptr [crt_x87_fast_mode_00f9f1cc],0x0
        JNZ crt_x87_control_exit_006cff1e
        LEA ECX,[crt_pow_name_0075cc18]
        MOV EDX,0x1d
        JMP crt_x87_result_exit_006cff69
    pow_006c5cda:
        CMP dword ptr [crt_x87_fast_mode_00f9f1cc],0x0
        JNZ crt_x87_control_exit_006cff1e
        LEA ECX,[crt_pow_name_0075cc18]
        MOV EDX,0x1d
        CALL crt_x87_binary_error_frame_006cfe20
        POP EDX
        RET
    pow_006c5cf9:
        LEA EDX,[ESP + 0x8]
        CALL crt_x87_fload_006cfec5
        TEST byte ptr [ESP + 0x16],0x8
        JNZ pow_006c5d0c
        INC ECX
        JMP pow_006c5d3f
    pow_006c5d0c:
        FADDP ST(1),ST(0)
        MOV EAX,0x1
        JMP pow_006c5cda
    pow_006c5d15:
        TEST byte ptr [ESP + 0xe],0x8
        JNZ pow_006c5d0c
    pow_006c5d1c:
        FADDP ST(1),ST(0)
        MOV EAX,0x7
        JMP pow_006c5cda
    pow_006c5d25:
        XOR ECX,ECX
        JMP pow_006c5d3f
    pow_006c5d29:
        XOR ECX,ECX
        AND EAX,0xfffff
        OR EAX,dword ptr [ESP + 0x10]
        JNZ pow_006c5cf9
        LEA EDX,[ESP + 0x8]
        CALL crt_x87_fload_006cfec5
    pow_006c5d3f:
        MOV EAX,dword ptr [ESP + 0xc]
        MOV EDX,EAX
        AND EAX,0x7ff00000
        AND EDX,0xfffff
        CMP EAX,0x7ff00000
        JNZ pow_006c5d5d
        OR EDX,dword ptr [ESP + 0x8]
        JNZ pow_006c5d15
    pow_006c5d5d:
        TEST ECX,ECX
        JNZ pow_006c5d1c
        SUB ESP,0x74
        MOV ECX,ESP
        PUSH ECX
        SUB ESP,0x10
        FSTP qword ptr [ESP]
        FSTP qword ptr [ESP + 0x8]
        FSAVE [ECX + 0x8]
        CALL crt_pow_special_006d000c
        ADD ESP,0x10
        POP ECX
        FRSTOR [ECX + 0x8]
        FLD qword ptr [ECX]
        ADD ESP,0x74
        TEST EAX,EAX
        JZ crt_x87_control_exit_006cff1e
        MOV EAX,0x1
        JMP pow_006c5cda
    pow_006c5d98:
        MOV EAX,dword ptr [ESP + 0xc]
        AND EAX,0xfffff
        OR EAX,dword ptr [ESP + 0x8]
        JNZ pow_006c5ca2
        FSTP ST(0)
        MOV EAX,dword ptr [ESP + 0x14]
        TEST EAX,0x7ff00000
        JZ pow_006c5df5
        CALL crt_x87_pow_parity_006c5e35
        MOV CH,byte ptr [ESP + 0xf]
        SHR CH,0x7
        TEST dword ptr [ESP + 0x17],0x80
        JZ pow_006c5de4
        FLD tbyte ptr [crt_pow_pole_0075d750]
        TEST CH,CL
        JZ pow_006c5dda
        FCHS
    pow_006c5dda:
        MOV EAX,0x2
        JMP pow_006c5cda
    pow_006c5de4:
        FLDZ
        TEST CH,CL
        JZ crt_x87_control_exit_006cff1e
        FCHS
        JMP crt_x87_control_exit_006cff1e
    pow_006c5df5:
        FSTP ST(0)
        AND EAX,0xfffff
        OR EAX,dword ptr [ESP + 0x10]
        JNZ pow_006c5e09
        FLD1
        JMP crt_x87_control_exit_006cff1e
    pow_006c5e09:
        FLDZ
        JMP crt_x87_control_exit_006cff1e
    pow_006c5e10:
        FLD ST(1)
        CALL crt_x87_pow_parity_006c5e35
        FCHS
        TEST CL,CL
        JNZ pow_006c5caf
        FSTP ST(0)
        FSTP ST(0)
        FLD tbyte ptr [crt_x87_nan_0075d5a0]
        MOV EAX,0x1
        JMP pow_006c5cda
    }
}

}

