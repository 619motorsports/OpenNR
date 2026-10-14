#include "crt_float_producer.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_scale_extended_006d962a(void*, std::int32_t, std::int32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0xc
        PUSH EBX
        MOV EBX, offset crt_positive_powers_007604c0
        XOR ECX,ECX
        SUB EBX,0x60
        CMP dword ptr [EBP + 0xc],ECX
        JZ producer_006d96a3
        JGE producer_006d9652
        MOV EAX,dword ptr [EBP + 0xc]
        MOV EBX, offset crt_negative_powers_00760620
        NEG EAX
        MOV dword ptr [EBP + 0xc],EAX
        SUB EBX,0x60
    producer_006d9652:
        CMP dword ptr [EBP + 0x10],ECX
        JNZ producer_006d965d
        MOV EAX,dword ptr [EBP + 0x8]
        MOV word ptr [EAX],CX
    producer_006d965d:
        CMP dword ptr [EBP + 0xc],ECX
        JZ producer_006d96a3
        PUSH ESI
        PUSH EDI
    producer_006d9664:
        MOV EAX,dword ptr [EBP + 0xc]
        ADD EBX,0x54
        SAR dword ptr [EBP + 0xc],0x3
        AND EAX,0x7
        CMP EAX,ECX
        JZ producer_006d969c
        LEA EAX,[EAX + EAX*2]
        CMP word ptr [EBX + EAX*4],0x8000
        LEA ESI,[EBX + EAX*4]
        JC producer_006d968f
        LEA EDI,[EBP + -0xc]
        MOVSD
        MOVSD
        MOVSD
        DEC dword ptr [EBP + -0xa]
        LEA ESI,[EBP + -0xc]
    producer_006d968f:
        PUSH ESI
        PUSH dword ptr [EBP + 0x8]
        CALL crt_multiply_extended_006d940a
        POP ECX
        POP ECX
        XOR ECX,ECX
    producer_006d969c:
        CMP dword ptr [EBP + 0xc],ECX
        JNZ producer_006d9664
        POP EDI
        POP ESI
    producer_006d96a3:
        POP EBX
        LEAVE
        RET
    }
}

}
