#include "rts_stream_formatter.h"

namespace nr2003::network {

// rts.dll 1001CA00, 104 bytes. Retain native DIV faults and EDX:EAX with RET 16.
__declspec(naked) std::uint64_t __stdcall rts_formatter_divide_1001ca00(std::uint64_t, std::uint64_t) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV EAX,dword ptr [ESP + 0x18]
        OR EAX,EAX
        JNZ L1001ca22
        MOV ECX,dword ptr [ESP + 0x14]
        MOV EAX,dword ptr [ESP + 0x10]
        XOR EDX,EDX
        DIV ECX
        MOV EBX,EAX
        MOV EAX,dword ptr [ESP + 0xc]
        DIV ECX
        MOV EDX,EBX
        JMP L1001ca63
    L1001ca22:
        MOV ECX,EAX
        MOV EBX,dword ptr [ESP + 0x14]
        MOV EDX,dword ptr [ESP + 0x10]
        MOV EAX,dword ptr [ESP + 0xc]
    L1001ca30:
        SHR ECX,0x1
        RCR EBX,0x1
        SHR EDX,0x1
        RCR EAX,0x1
        OR ECX,ECX
        JNZ L1001ca30
        DIV EBX
        MOV ESI,EAX
        MUL dword ptr [ESP + 0x18]
        MOV ECX,EAX
        MOV EAX,dword ptr [ESP + 0x14]
        MUL ESI
        ADD EDX,ECX
        JC L1001ca5e
        CMP EDX,dword ptr [ESP + 0x10]
        JA L1001ca5e
        JC L1001ca5f
        CMP EAX,dword ptr [ESP + 0xc]
        JBE L1001ca5f
    L1001ca5e:
        DEC ESI
    L1001ca5f:
        XOR EDX,EDX
        MOV EAX,ESI
    L1001ca63:
        POP ESI
        POP EBX
        RET 0x10
    }
}

// rts.dll 1001CA70, 117 bytes. Retain native DIV faults and EDX:EAX with RET 16.
__declspec(naked) std::uint64_t __stdcall rts_formatter_remainder_1001ca70(std::uint64_t, std::uint64_t) {
    __asm {
        PUSH EBX
        MOV EAX,dword ptr [ESP + 0x14]
        OR EAX,EAX
        JNZ L1001ca91
        MOV ECX,dword ptr [ESP + 0x10]
        MOV EAX,dword ptr [ESP + 0xc]
        XOR EDX,EDX
        DIV ECX
        MOV EAX,dword ptr [ESP + 0x8]
        DIV ECX
        MOV EAX,EDX
        XOR EDX,EDX
        JMP L1001cae1
    L1001ca91:
        MOV ECX,EAX
        MOV EBX,dword ptr [ESP + 0x10]
        MOV EDX,dword ptr [ESP + 0xc]
        MOV EAX,dword ptr [ESP + 0x8]
    L1001ca9f:
        SHR ECX,0x1
        RCR EBX,0x1
        SHR EDX,0x1
        RCR EAX,0x1
        OR ECX,ECX
        JNZ L1001ca9f
        DIV EBX
        MOV ECX,EAX
        MUL dword ptr [ESP + 0x14]
        XCHG EAX,ECX
        MUL dword ptr [ESP + 0x10]
        ADD EDX,ECX
        JC L1001caca
        CMP EDX,dword ptr [ESP + 0xc]
        JA L1001caca
        JC L1001cad2
        CMP EAX,dword ptr [ESP + 0x8]
        JBE L1001cad2
    L1001caca:
        SUB EAX,dword ptr [ESP + 0x10]
        SBB EDX,dword ptr [ESP + 0x14]
    L1001cad2:
        SUB EAX,dword ptr [ESP + 0x8]
        SBB EDX,dword ptr [ESP + 0xc]
        NEG EDX
        NEG EAX
        SBB EDX,0x0
    L1001cae1:
        POP EBX
        RET 0x10
    }
}

}
