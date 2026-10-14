#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_double_to_extended_006d705c(void*, const double*) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            PUSH ECX
            MOV EDX,dword ptr [EBP + 0xc]
            PUSH EBX
            PUSH ESI
            PUSH EDI
            MOV AX,word ptr [EDX + 0x6]
            MOV EDI,0x7ff
            MOV ECX,EAX
            AND EAX,0x8000
            SHR ECX,0x4
            AND ECX,EDI
            MOV dword ptr [EBP + 0xc],EAX
            MOV EAX,dword ptr [EDX + 0x4]
            MOV EDX,dword ptr [EDX]
            MOVZX EBX,CX
            MOV ESI,0x80000000
            AND EAX,0xfffff
            TEST EBX,EBX
            MOV dword ptr [EBP + -0x4],ESI
            JZ loc_006d70aa
            CMP EBX,EDI
            JZ loc_006d70a3
            LEA EDI,[ECX + 0x3c00]
            JMP loc_006d70cb
        loc_006d70a3:
            MOV EDI,0x7fff
            JMP loc_006d70cb
        loc_006d70aa:
            XOR EBX,EBX
            CMP EAX,EBX
            JNZ loc_006d70c2
            CMP EDX,EBX
            JNZ loc_006d70c2
            MOV EAX,dword ptr [EBP + 0x8]
            MOV dword ptr [EAX + 0x4],EBX
            MOV dword ptr [EAX],EBX
            MOV word ptr [EAX + 0x8],BX
            JMP loc_006d710d
        loc_006d70c2:
            LEA EDI,[ECX + 0x3c01]
            MOV dword ptr [EBP + -0x4],EBX
        loc_006d70cb:
            MOV ECX,EDX
            SHR ECX,0x15
            SHL EAX,0xb
            OR ECX,EAX
            MOV EAX,dword ptr [EBP + 0x8]
            OR ECX,dword ptr [EBP + -0x4]
            SHL EDX,0xb
            MOV dword ptr [EAX + 0x4],ECX
            MOV dword ptr [EAX],EDX
        loc_006d70e3:
            // Preserve the original TEST encoding instead of the assembler's reversed form.
            _emit 0x85
            _emit 0xce
            JNZ loc_006d7104
            MOV EDX,dword ptr [EAX]
            ADD ECX,ECX
            MOV EBX,EDX
            SHR EBX,0x1f
            OR EBX,ECX
            LEA ECX,[EDX + EDX*0x1]
            MOV dword ptr [EAX],ECX
            MOV dword ptr [EAX + 0x4],EBX
            ADD EDI,0xffff
            MOV ECX,EBX
            JMP loc_006d70e3
        loc_006d7104:
            MOV ECX,dword ptr [EBP + 0xc]
            OR ECX,EDI
            MOV word ptr [EAX + 0x8],CX
        loc_006d710d:
            POP EDI
            POP ESI
            POP EBX
            LEAVE
            RET
    }
}

}

