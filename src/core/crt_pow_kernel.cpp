#include "crt_pow.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define CRT_POW_PROFILE(main, server) server
namespace nr2003::server {
#else
#define CRT_POW_PROFILE(main, server) main
namespace nr2003::core {
#endif

// Main 006C5C40 / Server 006C5750: ST0 is the exponent, ST1 is the base.
__declspec(naked) void __cdecl
CRT_POW_PROFILE(crt_x87_pow_006c5c40, crt_x87_pow_006c5750)() {
    __asm {
        SUB ESP,0x10
        FXCH
        FSTP qword ptr [ESP]
        FST qword ptr [ESP + 0x8]
        MOV EAX,dword ptr [ESP + 0xc]
        CALL CRT_POW_PROFILE(crt_x87_pow_kernel_006c5c62, crt_x87_pow_kernel_006c5772)
        ADD ESP,0x10
        RET
    }
}

// Main 006C5C62 / Server 006C5772: the outer entry supplies both binary64 homes.
__declspec(naked) void __cdecl
CRT_POW_PROFILE(crt_x87_pow_kernel_006c5c62, crt_x87_pow_kernel_006c5772)() {
    __asm {
        MOV ECX,EAX
        PUSH EAX
        FSTCW word ptr [ESP]
        CMP word ptr [ESP],0x27f
        JZ pow_006c5c76
        CALL CRT_POW_PROFILE(crt_x87_set_precision_006cfe95, crt_x87_set_precision_006cf9a5)
    pow_006c5c76:
        AND ECX,0x7ff00000
        LEA EDX,[ESP + 0x8]
        CMP ECX,0x7ff00000
        JZ pow_006c5d29
        CALL CRT_POW_PROFILE(crt_x87_fload_006cfec5, crt_x87_fload_006cf9d5)
        JZ pow_006c5d25
        TEST EAX,0x7ff00000
        JZ pow_006c5d98
    pow_006c5ca2:
        MOV CL,byte ptr [ESP + 0xf]
        AND CL,0x80
        JNZ pow_006c5e10
    pow_006c5caf:
        FYL2X
        CALL CRT_POW_PROFILE(crt_x87_exp2_006cfe80, crt_x87_exp2_006cf990)
        CMP CL,0x1
        JNZ pow_006c5cbd
        FCHS
    pow_006c5cbd:
        CMP dword ptr [CRT_POW_PROFILE(crt_x87_fast_mode_00f9f1cc, crt_fast_math_00f9e23c)],0x0
        JNZ CRT_POW_PROFILE(crt_x87_control_exit_006cff1e, crt_x87_control_exit_006cfa2e)
        LEA ECX,[CRT_POW_PROFILE(crt_pow_name_0075cc18, crt_pow_name_0075bc88)]
        MOV EDX,0x1d
        JMP CRT_POW_PROFILE(crt_x87_result_exit_006cff69, crt_x87_result_exit_006cfa79)
    pow_006c5cda:
        CMP dword ptr [CRT_POW_PROFILE(crt_x87_fast_mode_00f9f1cc, crt_fast_math_00f9e23c)],0x0
        JNZ CRT_POW_PROFILE(crt_x87_control_exit_006cff1e, crt_x87_control_exit_006cfa2e)
        LEA ECX,[CRT_POW_PROFILE(crt_pow_name_0075cc18, crt_pow_name_0075bc88)]
        MOV EDX,0x1d
        CALL CRT_POW_PROFILE(crt_x87_binary_error_frame_006cfe20, crt_x87_binary_error_frame_006cf930)
        POP EDX
        RET
    pow_006c5cf9:
        LEA EDX,[ESP + 0x8]
        CALL CRT_POW_PROFILE(crt_x87_fload_006cfec5, crt_x87_fload_006cf9d5)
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
        CALL CRT_POW_PROFILE(crt_x87_fload_006cfec5, crt_x87_fload_006cf9d5)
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
        CALL CRT_POW_PROFILE(crt_pow_special_006d000c, crt_pow_special_006cfb1c)
        ADD ESP,0x10
        POP ECX
        FRSTOR [ECX + 0x8]
        FLD qword ptr [ECX]
        ADD ESP,0x74
        TEST EAX,EAX
        JZ CRT_POW_PROFILE(crt_x87_control_exit_006cff1e, crt_x87_control_exit_006cfa2e)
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
        CALL CRT_POW_PROFILE(crt_x87_pow_parity_006c5e35, crt_x87_pow_parity_006c5945)
        MOV CH,byte ptr [ESP + 0xf]
        SHR CH,0x7
        TEST dword ptr [ESP + 0x17],0x80
        JZ pow_006c5de4
        FLD tbyte ptr [CRT_POW_PROFILE(crt_pow_pole_0075d750, crt_pow_pole_0075c7c0)]
        TEST CH,CL
        JZ pow_006c5dda
        FCHS
    pow_006c5dda:
        MOV EAX,0x2
        JMP pow_006c5cda
    pow_006c5de4:
        FLDZ
        TEST CH,CL
        JZ CRT_POW_PROFILE(crt_x87_control_exit_006cff1e, crt_x87_control_exit_006cfa2e)
        FCHS
        JMP CRT_POW_PROFILE(crt_x87_control_exit_006cff1e, crt_x87_control_exit_006cfa2e)
    pow_006c5df5:
        FSTP ST(0)
        AND EAX,0xfffff
        OR EAX,dword ptr [ESP + 0x10]
        JNZ pow_006c5e09
        FLD1
        JMP CRT_POW_PROFILE(crt_x87_control_exit_006cff1e, crt_x87_control_exit_006cfa2e)
    pow_006c5e09:
        FLDZ
        JMP CRT_POW_PROFILE(crt_x87_control_exit_006cff1e, crt_x87_control_exit_006cfa2e)
    pow_006c5e10:
        FLD ST(1)
        CALL CRT_POW_PROFILE(crt_x87_pow_parity_006c5e35, crt_x87_pow_parity_006c5945)
        FCHS
        TEST CL,CL
        // Server 006C592B branches to FYL2X at 006C57BF, before the exp2 call.
        JNZ pow_006c5caf
        FSTP ST(0)
        FSTP ST(0)
        FLD tbyte ptr [CRT_POW_PROFILE(crt_x87_nan_0075d5a0, crt_x87_nan_0075c610)]
        MOV EAX,0x1
        JMP pow_006c5cda
    }
}

}

#undef CRT_POW_PROFILE

