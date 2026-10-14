#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_shift_mantissa_006d6c62(std::uint32_t*, std::int32_t) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            SUB ESP,0xc
            MOV EAX,dword ptr [EBP + 0xc]
            PUSH EBX
            PUSH ESI
            PUSH EDI
            PUSH 0x20
            MOV EDI,dword ptr [EBP + 0x8]
            POP EBX
            OR ESI,0xffffffff
            CDQ
            MOV ECX,EBX
            MOV dword ptr [EBP + -0x4],0x3
            IDIV ECX
            MOV dword ptr [EBP + -0xc],EAX
            MOV EAX,dword ptr [EBP + 0xc]
            CDQ
            IDIV ECX
            AND dword ptr [EBP + 0xc],0x0
            MOV ECX,EDX
            SHL ESI,CL
            SUB EBX,EDX
            NOT ESI
        loc_006d6c98:
            MOV EAX,dword ptr [EDI]
            MOV ECX,EAX
            AND ECX,ESI
            MOV dword ptr [EBP + -0x8],ECX
            MOV ECX,EDX
            SHR EAX,CL
            OR EAX,dword ptr [EBP + 0xc]
            MOV dword ptr [EDI],EAX
            MOV EAX,dword ptr [EBP + -0x8]
            MOV ECX,EBX
            ADD EDI,0x4
            SHL EAX,CL
            DEC dword ptr [EBP + -0x4]
            MOV dword ptr [EBP + 0xc],EAX
            JNZ loc_006d6c98
            MOV EDI,dword ptr [EBP + -0xc]
            PUSH 0x2
            POP EBX
            MOV ESI,EDI
            PUSH 0x8
            POP ECX
            SHL ESI,0x2
        loc_006d6cca:
            CMP EBX,EDI
            JL loc_006d6cdd
            MOV EDX,dword ptr [EBP + 0x8]
            MOV EAX,ECX
            SUB EAX,ESI
            MOV EAX,dword ptr [EAX + EDX*0x1]
            MOV dword ptr [ECX + EDX*0x1],EAX
            JMP loc_006d6ce4
        loc_006d6cdd:
            MOV EAX,dword ptr [EBP + 0x8]
            AND dword ptr [ECX + EAX*0x1],0x0
        loc_006d6ce4:
            DEC EBX
            SUB ECX,0x4
            JNS loc_006d6cca
            POP EDI
            POP ESI
            POP EBX
            LEAVE
            RET
    }
}

}

