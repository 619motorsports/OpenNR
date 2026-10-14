#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_output_repeated_006ccd3a(std::int32_t, std::int32_t, CrtStream*, std::int32_t*) {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0x10]
        MOV EAX,EDI
        DEC EDI
        TEST EAX,EAX
        JLE output_006ccd68
        MOV ESI,dword ptr [ESP + 0x18]
    output_006ccd4b:
        PUSH ESI
        PUSH dword ptr [ESP + 0x18]
        PUSH dword ptr [ESP + 0x14]
        CALL crt_output_character_006ccd05
        ADD ESP,0xc
        CMP dword ptr [ESI],-0x1
        JZ output_006ccd68
        MOV EAX,EDI
        DEC EDI
        TEST EAX,EAX
        JG output_006ccd4b
    output_006ccd68:
        POP EDI
        POP ESI
        RET
    }
}

}
