#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl format_006c4f81(char*, const char*, ...) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x20
        MOV EAX,dword ptr [EBP + 0x8]
        PUSH ESI
        MOV dword ptr [EBP + -0x18],EAX
        MOV dword ptr [EBP + -0x20],EAX
        LEA EAX,[EBP + 0x10]
        MOV dword ptr [EBP + -0x14],0x42
        PUSH EAX
        LEA EAX,[EBP + -0x20]
        PUSH dword ptr [EBP + 0xc]
        MOV dword ptr [EBP + -0x1c],0x7fffffff
        PUSH EAX
        CALL crt_format_stream_006cc5c4
        ADD ESP,0xc
        DEC dword ptr [EBP + -0x1c]
        MOV ESI,EAX
        JS output_006c4fc1
        MOV EAX,dword ptr [EBP + -0x20]
        AND byte ptr [EAX],0x0
        JMP output_006c4fce
    output_006c4fc1:
        LEA EAX,[EBP + -0x20]
        PUSH EAX
        PUSH 0x0
        CALL crt_flush_character_006cc4ac
        POP ECX
        POP ECX
    output_006c4fce:
        MOV EAX,ESI
        POP ESI
        LEAVE
        RET
    }
}

}
