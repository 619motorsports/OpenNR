#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_write_float_exponent_006cbdc8(char*, std::int32_t, std::int32_t, void*, std::int32_t) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            PUSH EBX
            XOR EBX,EBX
            CMP byte ptr [EBP + 0x18],BL
            PUSH ESI
            MOV ESI,dword ptr [EBP + 0x14]
            PUSH EDI
            MOV EDI,dword ptr [EBP + 0x8]
            JZ loc_006cbdf6
            XOR EAX,EAX
            CMP dword ptr [EBP + 0xc],EBX
            SETG AL
            PUSH EAX
            XOR EAX,EAX
            CMP dword ptr [ESI],0x2d
            SETZ AL
            ADD EAX,EDI
            PUSH EAX
            CALL crt_shift_float_text_006cc06a
            POP ECX
            POP ECX
        loc_006cbdf6:
            CMP dword ptr [ESI],0x2d
            MOV EAX,EDI
            JNZ loc_006cbe03
            MOV byte ptr [EDI],0x2d
            LEA EAX,[EDI + 0x1]
        loc_006cbe03:
            CMP dword ptr [EBP + 0xc],EBX
            JLE loc_006cbe1a
            MOV DL,byte ptr [EAX + 0x1]
            LEA ECX,[EAX + 0x1]
            MOV byte ptr [EAX],DL
            MOV EAX,ECX
            MOV CL,byte ptr [crt_decimal_point_0075d460]
            MOV byte ptr [EAX],CL
        loc_006cbe1a:
            XOR ECX,ECX
            CMP byte ptr [EBP + 0x18],BL
            PUSH offset crt_float_exponent_template_006ffdd8
            SETZ CL
            ADD ECX,EAX
            ADD ECX,dword ptr [EBP + 0xc]
            PUSH ECX
            CALL crt_strcpy_006d3a20
            CMP dword ptr [EBP + 0x10],EBX
            POP ECX
            POP ECX
            MOV ECX,EAX
            JZ loc_006cbe3e
            MOV byte ptr [ECX],0x45
        loc_006cbe3e:
            MOV EAX,dword ptr [ESI + 0xc]
            INC ECX
            CMP byte ptr [EAX],0x30
            JZ loc_006cbe83
            MOV EBX,dword ptr [ESI + 0x4]
            DEC EBX
            JNS loc_006cbe52
            NEG EBX
            MOV byte ptr [ECX],0x2d
        loc_006cbe52:
            INC ECX
            CMP EBX,0x64
            JL loc_006cbe69
            MOV EAX,EBX
            PUSH 0x64
            CDQ
            POP ESI
            IDIV ESI
            ADD byte ptr [ECX],AL
            MOV EAX,EBX
            CDQ
            IDIV ESI
            MOV EBX,EDX
        loc_006cbe69:
            INC ECX
            CMP EBX,0xa
            JL loc_006cbe80
            MOV EAX,EBX
            PUSH 0xa
            CDQ
            POP ESI
            IDIV ESI
            ADD byte ptr [ECX],AL
            MOV EAX,EBX
            CDQ
            IDIV ESI
            MOV EBX,EDX
        loc_006cbe80:
            ADD byte ptr [ECX + 0x1],BL
        loc_006cbe83:
            MOV EAX,EDI
            POP EDI
            POP ESI
            POP EBX
            POP EBP
            RET
    }
}

}

