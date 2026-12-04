#include "crt_x87.h"

// Main 006CFE95 / Server 006CF9A5: load precision bits from the incoming stack DWORD.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) void __cdecl nr2003::server::crt_x87_set_precision_006cf9a5() {
#else
__declspec(naked) void __cdecl nr2003::core::crt_x87_set_precision_006cfe95() {
#endif
    __asm {
        MOV EDX,dword ptr [ESP + 0x4]
        AND EDX,0x300
        OR EDX,0x7f
        MOV word ptr [ESP + 0x6],DX
        FLDCW word ptr [ESP + 0x6]
        RET
    }
}

// Main 006CFEAC / Server 006CF9BC distinguish quiet and signaling NaNs.
#if defined(NR2003_SERVER_FOREGROUND)
const std::uint32_t nr2003::server::crt_x87_one_006fef80[2] = {0, 0x3ff00000u};
__declspec(naked) void __cdecl nr2003::server::crt_x87_nan_006cf9bc() {
#else
__declspec(naked) void __cdecl nr2003::core::crt_x87_nan_006cfeac() {
#endif
    __asm {
        TEST EAX,0x80000
        JZ math_006cfeb9
        MOV EAX,0x7
        RET
    math_006cfeb9:
#if defined(NR2003_SERVER_FOREGROUND)
        FADD qword ptr [crt_x87_one_006fef80]
#else
        FADD qword ptr [crt_x87_one_006fff80]
#endif
        MOV EAX,0x1
        RET
    }
}

// Main 006CFF1E / Server 006CFA2E: [ESP] is the inherited saved control slot,
// not a return address; RET uses the address below that DWORD.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) void __cdecl nr2003::server::crt_x87_control_exit_006cfa2e() {
#else
__declspec(naked) void __cdecl nr2003::core::crt_x87_control_exit_006cff1e() {
#endif
    __asm {
        CMP word ptr [ESP],0x27f
        JZ math_006cff29
        FLDCW word ptr [ESP]
    math_006cff29:
        POP EDX
        RET
    }
}

// Main 006CFF2B / Server 006CFA3B dispatch a masked inexact result.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) void __cdecl nr2003::server::crt_x87_math_exit_006cfa3b() {
#else
__declspec(naked) void __cdecl nr2003::core::crt_x87_math_exit_006cff2b() {
#endif
    __asm {
        MOV AX,word ptr [ESP]
        CMP AX,0x27f
        JZ math_006cff53
        AND AX,0x20
        JZ math_006cff50
        FSTSW AX
        AND AX,0x20
        JZ math_006cff50
        MOV EAX,0x8
#if defined(NR2003_SERVER_FOREGROUND)
        CALL crt_x87_error_frame_006cf947
#else
        CALL crt_x87_error_frame_006cfe37
#endif
        POP EDX
        RET
    math_006cff50:
        FLDCW word ptr [ESP]
    math_006cff53:
        POP EDX
        RET
    }
}

