#include "crt_x87_acos.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define ACOS_IMAGE(main, server) server
namespace nr2003::server {
// Server 006CFA18 and Main 006CFF08 have the same classifier bytes.
using core::crt_x87_classify_006cff08;
char crt_x87_name_acos_0075bcf0[5] = "acos";
#else
#define ACOS_IMAGE(main, server) main
namespace nr2003::core {
#endif
// Main 006C72B0 / Server 006C6DC0: ST0 holds the argument and result.
__declspec(naked) void __cdecl ACOS_IMAGE(crt_x87_acos_006c72b0, crt_x87_acos_006c6dc0)() {
    __asm {
        SUB ESP,0x8
        FST qword ptr [ESP]
        CALL crt_x87_classify_006cff08
        CALL ACOS_IMAGE(crt_x87_acos_kernel_006c72cd, crt_x87_acos_kernel_006c6ddd)
        ADD ESP,0x8
        RET
    }
}

// Main 006C72CD / Server 006C6DDD consume the classifier's ZF and EAX.
__declspec(naked) void __cdecl ACOS_IMAGE(crt_x87_acos_kernel_006c72cd, crt_x87_acos_kernel_006c6ddd)() {
    __asm {
        PUSH EDX
        FSTCW word ptr [ESP]
        JZ L006c7341
        CMP word ptr [ESP],0x27f
        JZ L006c72e1
        CALL ACOS_IMAGE(crt_x87_set_precision_006cfe95, crt_x87_set_precision_006cf9a5)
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
        CMP dword ptr [ACOS_IMAGE(crt_x87_fast_mode_00f9f1cc, crt_fast_math_00f9e23c)],0x0
        JNZ ACOS_IMAGE(crt_x87_control_exit_006cff1e, crt_x87_control_exit_006cfa2e)
        MOV EDX,0xd
        LEA ECX,[ACOS_IMAGE(crt_x87_name_acos_0075cc80, crt_x87_name_acos_0075bcf0)]
        JMP ACOS_IMAGE(crt_x87_math_exit_006cff2b, crt_x87_math_exit_006cfa3b)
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
        CALL ACOS_IMAGE(crt_x87_nan_006cfeac, crt_x87_nan_006cf9bc)
        JMP L006c735c
    L006c7341:
        TEST EAX,0xfffff
        JNZ L006c733a
        CMP dword ptr [ESP + 0x8],0x0
        JNZ L006c733a
    L006c734f:
        FSTP st(0)
        FLD tbyte ptr [ACOS_IMAGE(crt_x87_nan_0075d5a0, crt_x87_nan_0075c610)]
        MOV EAX,0x1
    L006c735c:
        CMP dword ptr [ACOS_IMAGE(crt_x87_fast_mode_00f9f1cc, crt_fast_math_00f9e23c)],0x0
        JNZ ACOS_IMAGE(crt_x87_control_exit_006cff1e, crt_x87_control_exit_006cfa2e)
        MOV EDX,0xd
        LEA ECX,[ACOS_IMAGE(crt_x87_name_acos_0075cc80, crt_x87_name_acos_0075bcf0)]
        CALL ACOS_IMAGE(crt_x87_error_frame_006cfe37, crt_x87_error_frame_006cf947)
        POP EDX
        RET
    }
}

}

#undef ACOS_IMAGE
