#include "crt_float_producer.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_digits_to_extended_006d8620(const std::uint8_t*, std::uint32_t, void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x10
        MOV EAX,dword ptr [EBP + 0xc]
        PUSH EBX
        MOV EBX,dword ptr [EBP + 0x10]
        XOR EDX,EDX
        CMP EAX,EDX
        PUSH ESI
        MOV dword ptr [EBP + -0x4],0x404e
        MOV dword ptr [EBX],EDX
        MOV dword ptr [EBX + 0x4],EDX
        MOV dword ptr [EBX + 0x8],EDX
        JBE producer_006d8694
        PUSH EDI
        MOV dword ptr [EBP + 0x10],EAX
    producer_006d8647:
        MOV ESI,EBX
        LEA EDI,[EBP + -0x10]
        MOVSD
        MOVSD
        PUSH EBX
        MOVSD
        CALL crt_shift_extended_left_006d85c5
        PUSH EBX
        CALL crt_shift_extended_left_006d85c5
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        PUSH EBX
        CALL crt_add_extended_words_006d8567
        PUSH EBX
        CALL crt_shift_extended_left_006d85c5
        MOV EAX,dword ptr [EBP + 0x8]
        AND dword ptr [EBP + -0xc],0x0
        AND dword ptr [EBP + -0x8],0x0
        MOVSX EAX,byte ptr [EAX]
        MOV dword ptr [EBP + -0x10],EAX
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        PUSH EBX
        CALL crt_add_extended_words_006d8567
        ADD ESP,0x1c
        INC dword ptr [EBP + 0x8]
        DEC dword ptr [EBP + 0x10]
        JNZ producer_006d8647
        XOR EDX,EDX
        POP EDI
    producer_006d8694:
        CMP dword ptr [EBX + 0x8],EDX
        JNZ producer_006d86c1
        MOV ECX,dword ptr [EBX + 0x4]
        MOV EAX,ECX
        SHR EAX,0x10
        MOV dword ptr [EBX + 0x8],EAX
        MOV EAX,dword ptr [EBX]
        MOV ESI,EAX
        SHR ESI,0x10
        SHL ECX,0x10
        OR ESI,ECX
        SHL EAX,0x10
        ADD dword ptr [EBP + -0x4],0xfff0
        MOV dword ptr [EBX + 0x4],ESI
        MOV dword ptr [EBX],EAX
        JMP producer_006d8694
    producer_006d86c1:
        MOV ESI,0x8000
    producer_006d86c6:
        TEST dword ptr [EBX + 0x8],ESI
        JNZ producer_006d86db
        PUSH EBX
        CALL crt_shift_extended_left_006d85c5
        ADD dword ptr [EBP + -0x4],0xffff
        POP ECX
        JMP producer_006d86c6
    producer_006d86db:
        MOV AX,word ptr [EBP + -0x4]
        POP ESI
        MOV word ptr [EBX + 0xa],AX
        POP EBX
        LEAVE
        RET
    }
}

}
