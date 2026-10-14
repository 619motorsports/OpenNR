#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_output_character_006ccd05(std::int32_t, CrtStream*, std::int32_t*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        MOV ECX,dword ptr [EBP + 0xc]
        DEC dword ptr [ECX + 0x4]
        JS output_006ccd1e
        MOV EDX,dword ptr [ECX]
        MOV AL,byte ptr [EBP + 0x8]
        MOV byte ptr [EDX],AL
        INC dword ptr [ECX]
        MOVZX EAX,AL
        JMP output_006ccd29
    output_006ccd1e:
        PUSH ECX
        PUSH dword ptr [EBP + 0x8]
        CALL crt_flush_character_006cc4ac
        POP ECX
        POP ECX
    output_006ccd29:
        CMP EAX,-0x1
        MOV EAX,dword ptr [EBP + 0x10]
        JNZ output_006ccd36
        OR dword ptr [EAX],0xffffffff
        POP EBP
        RET
    output_006ccd36:
        INC dword ptr [EAX]
        POP EBP
        RET
    }
}

}
