#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_float_digits_006d7000(double, void*, char*) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            SUB ESP,0x28
            PUSH ESI
            LEA EAX,[EBP + 0x8]
            PUSH EDI
            PUSH EAX
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            CALL crt_double_to_extended_006d705c
            POP ECX
            LEA EAX,[EBP + -0x28]
            POP ECX
            LEA ESI,[EBP + -0xc]
            PUSH EAX
            PUSH 0x0
            PUSH 0x11
            SUB ESP,0xc
            MOV EDI,ESP
            MOVSD
            MOVSD
            MOVSW
            CALL crt_format_extended_006d8bf4
            MOV ESI,dword ptr [EBP + 0x10]
            MOV EDI,dword ptr [EBP + 0x14]
            MOV dword ptr [ESI + 0x8],EAX
            MOVSX EAX,byte ptr [EBP + -0x26]
            MOV dword ptr [ESI],EAX
            MOVSX EAX,word ptr [EBP + -0x28]
            MOV dword ptr [ESI + 0x4],EAX
            LEA EAX,[EBP + -0x24]
            PUSH EAX
            PUSH EDI
            CALL crt_strcpy_006d3a20
            ADD ESP,0x20
            MOV dword ptr [ESI + 0xc],EDI
            MOV EAX,ESI
            POP EDI
            POP ESI
            LEAVE
            RET
    }
}

}

