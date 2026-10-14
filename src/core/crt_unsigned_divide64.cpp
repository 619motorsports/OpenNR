#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) std::uint64_t __stdcall crt_unsigned_divide64_006c6980(std::uint64_t, std::uint64_t) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV EAX,dword ptr [ESP + 0x18]
        OR EAX,EAX
        JNZ output_006c69a2
        MOV ECX,dword ptr [ESP + 0x14]
        MOV EAX,dword ptr [ESP + 0x10]
        XOR EDX,EDX
        DIV ECX
        MOV EBX,EAX
        MOV EAX,dword ptr [ESP + 0xc]
        DIV ECX
        MOV EDX,EBX
        JMP output_006c69e3
    output_006c69a2:
        MOV ECX,EAX
        MOV EBX,dword ptr [ESP + 0x14]
        MOV EDX,dword ptr [ESP + 0x10]
        MOV EAX,dword ptr [ESP + 0xc]
    output_006c69b0:
        SHR ECX,0x1
        RCR EBX,0x1
        SHR EDX,0x1
        RCR EAX,0x1
        OR ECX,ECX
        JNZ output_006c69b0
        DIV EBX
        MOV ESI,EAX
        MUL dword ptr [ESP + 0x18]
        MOV ECX,EAX
        MOV EAX,dword ptr [ESP + 0x14]
        MUL ESI
        ADD EDX,ECX
        JC output_006c69de
        CMP EDX,dword ptr [ESP + 0x10]
        JA output_006c69de
        JC output_006c69df
        CMP EAX,dword ptr [ESP + 0xc]
        JBE output_006c69df
    output_006c69de:
        DEC ESI
    output_006c69df:
        XOR EDX,EDX
        MOV EAX,ESI
    output_006c69e3:
        POP ESI
        POP EBX
        RET 0x10
    }
}

}
