#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) std::uint64_t __stdcall crt_unsigned_remainder64_006c82d0(std::uint64_t, std::uint64_t) {
    __asm {
        PUSH EBX
        MOV EAX,dword ptr [ESP + 0x14]
        OR EAX,EAX
        JNZ output_006c82f1
        MOV ECX,dword ptr [ESP + 0x10]
        MOV EAX,dword ptr [ESP + 0xc]
        XOR EDX,EDX
        DIV ECX
        MOV EAX,dword ptr [ESP + 0x8]
        DIV ECX
        MOV EAX,EDX
        XOR EDX,EDX
        JMP output_006c8341
    output_006c82f1:
        MOV ECX,EAX
        MOV EBX,dword ptr [ESP + 0x10]
        MOV EDX,dword ptr [ESP + 0xc]
        MOV EAX,dword ptr [ESP + 0x8]
    output_006c82ff:
        SHR ECX,0x1
        RCR EBX,0x1
        SHR EDX,0x1
        RCR EAX,0x1
        OR ECX,ECX
        JNZ output_006c82ff
        DIV EBX
        MOV ECX,EAX
        MUL dword ptr [ESP + 0x14]
        XCHG EAX,ECX
        MUL dword ptr [ESP + 0x10]
        ADD EDX,ECX
        JC output_006c832a
        CMP EDX,dword ptr [ESP + 0xc]
        JA output_006c832a
        JC output_006c8332
        CMP EAX,dword ptr [ESP + 0x8]
        JBE output_006c8332
    output_006c832a:
        SUB EAX,dword ptr [ESP + 0x10]
        SBB EDX,dword ptr [ESP + 0x14]
    output_006c8332:
        SUB EAX,dword ptr [ESP + 0x8]
        SBB EDX,dword ptr [ESP + 0xc]
        NEG EDX
        NEG EAX
        SBB EDX,0x0
    output_006c8341:
        POP EBX
        RET 0x10
    }
}

}
