#include "crt_x87.h"

namespace nr2003::core {

// NR2003.exe 0x006CFE95, complete original body.
__declspec(naked) void __cdecl crt_x87_set_precision_006cfe95() {
    __asm {
        MOV EDX,dword ptr [ESP + 0x4]
        AND EDX,0x300
        OR EDX,0x7f
        MOV word ptr [ESP + 0x6],DX
        FLDCW word ptr [ESP + 0x6]
        RET
    }
}

// NR2003.exe 0x006CFEAC, complete original body.
__declspec(naked) void __cdecl crt_x87_nan_006cfeac() {
    __asm {
        TEST EAX,0x80000
        JZ math_006cfeb9
        MOV EAX,0x7
        RET
    math_006cfeb9:
        FADD qword ptr [crt_x87_one_006fff80]
        MOV EAX,0x1
        RET
    }
}

// NR2003.exe 0x006CFF1E, complete original body.
__declspec(naked) void __cdecl crt_x87_control_exit_006cff1e() {
    __asm {
        CMP word ptr [ESP],0x27f
        JZ math_006cff29
        FLDCW word ptr [ESP]
    math_006cff29:
        POP EDX
        RET
    }
}

// NR2003.exe 0x006CFF2B, complete original body.
__declspec(naked) void __cdecl crt_x87_math_exit_006cff2b() {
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
        CALL crt_x87_error_frame_006cfe37
        POP EDX
        RET
    math_006cff50:
        FLDCW word ptr [ESP]
    math_006cff53:
        POP EDX
        RET
    }
}

}

