#include "crt_arguments.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_classify_byte_006d7587(std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
            MOVZX EAX,byte ptr [ESP + 0x4]
            MOV CL,byte ptr [ESP + 0xc]
            TEST byte ptr [EAX + crt_multibyte_type_00faea40 + 1],CL
            JNZ loc_006d75b4
            CMP dword ptr [ESP + 0x8],0x0
            JZ loc_006d75ad
            MOVZX EAX,word ptr [EAX*0x2 + default_ctype_0075d258 + 2]
            AND EAX,dword ptr [ESP + 0x8]
            JMP loc_006d75af
        loc_006d75ad:
            XOR EAX,EAX
        loc_006d75af:
            TEST EAX,EAX
            JNZ loc_006d75b4
            RET
        loc_006d75b4:
            PUSH 0x1
            POP EAX
            RET
    }
}

}

