#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_increment_mantissa_006d6b3e(std::uint32_t*, std::int32_t) {
    __asm {
            MOV EAX,dword ptr [ESP + 0x8]
            PUSH EBX
            PUSH ESI
            PUSH EDI
            PUSH 0x20
            MOV EBX,dword ptr [ESP + 0x14]
            CDQ
            POP ECX
            IDIV ECX
            MOV ESI,EAX
            MOV EAX,dword ptr [ESP + 0x14]
            CDQ
            IDIV ECX
            LEA EDI,[EBX + ESI*0x4]
            PUSH EDI
            PUSH 0x1f
            POP ECX
            PUSH 0x1
            POP EAX
            SUB ECX,EDX
            SHL EAX,CL
            PUSH EAX
            PUSH dword ptr [EDI]
            CALL crt_add_mantissa_word_006d8546
            ADD ESP,0xc
            DEC ESI
            JS loc_006d6b90
            LEA EDI,[EBX + ESI*0x4]
        loc_006d6b77:
            TEST EAX,EAX
            JZ loc_006d6b90
            PUSH EDI
            PUSH 0x1
            PUSH dword ptr [EDI]
            CALL crt_add_mantissa_word_006d8546
            ADD ESP,0xc
            DEC ESI
            SUB EDI,0x4
            TEST ESI,ESI
            JGE loc_006d6b77
        loc_006d6b90:
            POP EDI
            POP ESI
            POP EBX
            RET
    }
}

}

