#include "crt_x87.h"

namespace nr2003::core {

// NR2003.exe 0x006CFE37, complete original body.
__declspec(naked) void __cdecl crt_x87_error_frame_006cfe37() {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        ADD ESP,-0x20
        MOV dword ptr [EBP + -0x20],EAX
        FSTP qword ptr [EBP + -0x8]
        MOV dword ptr [EBP + -0x1c],ECX
        MOV EAX,dword ptr [EBP + 0x10]
        MOV ECX,dword ptr [EBP + 0x14]
        MOV dword ptr [EBP + -0x18],EAX
        MOV dword ptr [EBP + -0x14],ECX
        LEA EAX,[EBP + 0x8]
        LEA ECX,[EBP + -0x20]
        PUSH EAX
        PUSH ECX
        PUSH EDX
        CALL crt_x87_error_dispatch_006d7209
        ADD ESP,0xc
        FLD qword ptr [EBP + -0x8]
        CMP word ptr [EBP + 0x8],0x27f
        JZ math_006cfe71
        FLDCW word ptr [EBP + 0x8]
    math_006cfe71:
        LEAVE
        RET
    }
}

}

