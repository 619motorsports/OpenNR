#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_output_span_006ccd6b(const char*, std::int32_t, CrtStream*, std::int32_t*) {
    __asm {
        PUSH EBX
        MOV EBX,dword ptr [ESP + 0xc]
        MOV EAX,EBX
        DEC EBX
        PUSH ESI
        PUSH EDI
        TEST EAX,EAX
        JLE output_006ccd9f
        MOV EDI,dword ptr [ESP + 0x1c]
        MOV ESI,dword ptr [ESP + 0x10]
    output_006ccd81:
        MOVSX EAX,byte ptr [ESI]
        PUSH EDI
        INC ESI
        PUSH dword ptr [ESP + 0x1c]
        PUSH EAX
        CALL crt_output_character_006ccd05
        ADD ESP,0xc
        CMP dword ptr [EDI],-0x1
        JZ output_006ccd9f
        MOV EAX,EBX
        DEC EBX
        TEST EAX,EAX
        JG output_006ccd81
    output_006ccd9f:
        POP EDI
        POP ESI
        POP EBX
        RET
    }
}

}
