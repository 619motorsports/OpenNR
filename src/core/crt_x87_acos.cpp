#include "crt_x87_acos.h"

namespace nr2003::core {
// NR2003.exe 006C72B0, 20 bytes. Original register/flags/x87 intrinsic ABI.
__declspec(naked) void __cdecl crt_x87_acos_006c72b0() {
    __asm {
        SUB ESP,0x8
        FST qword ptr [ESP]
        CALL crt_x87_classify_006cff08
        CALL crt_x87_acos_kernel_006c72cd
        ADD ESP,0x8
        RET
    }
}

// NR2003.exe 006C72CD, 174 bytes. Original register/flags/x87 intrinsic ABI.
__declspec(naked) void __cdecl crt_x87_acos_kernel_006c72cd() {
    __asm {
        PUSH EDX
        FSTCW word ptr [ESP]
        JZ L006c7341
        CMP word ptr [ESP],0x27f
        JZ L006c72e1
        CALL crt_x87_set_precision_006cfe95
    L006c72e1:
        CMP EAX,0x3ff00000
        JNC L006c7315
        FLD1
        FADD st(0),st(1)
        FLD1
        FSUB st(0),st(2)
        FMULP st(1), st(0)
        FSQRT
        FXCH st(1)
        FPATAN
    L006c72f8:
        CMP dword ptr [crt_x87_fast_mode_00f9f1cc],0x0
        JNZ crt_x87_control_exit_006cff1e
        MOV EDX,0xd
        LEA ECX,[crt_x87_name_acos_0075cc80]
        JMP crt_x87_math_exit_006cff2b
    L006c7315:
        JA L006c734f
        MOV EAX,dword ptr [ESP + 0xc]
        MOV ECX,EAX
        AND EAX,0xfffff
        OR EAX,dword ptr [ESP + 0x8]
        JNZ L006c734f
        AND ECX,0x80000000
        FSTP st(0)
        JZ L006c7336
        FLDPI
        JMP L006c72f8
    L006c7336:
        FLDZ
        JMP L006c72f8
    L006c733a:
        CALL crt_x87_nan_006cfeac
        JMP L006c735c
    L006c7341:
        TEST EAX,0xfffff
        JNZ L006c733a
        CMP dword ptr [ESP + 0x8],0x0
        JNZ L006c733a
    L006c734f:
        FSTP st(0)
        FLD tbyte ptr [crt_x87_nan_0075d5a0]
        MOV EAX,0x1
    L006c735c:
        CMP dword ptr [crt_x87_fast_mode_00f9f1cc],0x0
        JNZ crt_x87_control_exit_006cff1e
        MOV EDX,0xd
        LEA ECX,[crt_x87_name_acos_0075cc80]
        CALL crt_x87_error_frame_006cfe37
        POP EDX
        RET
    }
}

}
