#include "crt_float_producer.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_format_extended_006d8bf4(std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::int32_t, void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x1c
        MOV EAX,dword ptr [EBP + 0x10]
        PUSH EBX
        MOV EBX,dword ptr [EBP + 0x1c]
        PUSH ESI
        MOV ECX,EAX
        MOV ESI,0x7fff
        AND ECX,0x8000
        AND EAX,ESI
        TEST CX,CX
        PUSH EDI
        MOV byte ptr [EBP + -0x1c],0xcc
        MOV byte ptr [EBP + -0x1b],0xcc
        MOV byte ptr [EBP + -0x1a],0xcc
        MOV byte ptr [EBP + -0x19],0xcc
        MOV byte ptr [EBP + -0x18],0xcc
        MOV byte ptr [EBP + -0x17],0xcc
        MOV byte ptr [EBP + -0x16],0xcc
        MOV byte ptr [EBP + -0x15],0xcc
        MOV byte ptr [EBP + -0x14],0xcc
        MOV byte ptr [EBP + -0x13],0xcc
        MOV byte ptr [EBP + -0x12],0xfb
        MOV byte ptr [EBP + -0x11],0x3f
        MOV dword ptr [EBP + -0x4],0x1
        MOV EDX,EAX
        JZ producer_006d8c56
        MOV byte ptr [EBX + 0x2],0x2d
        JMP producer_006d8c5a
    producer_006d8c56:
        MOV byte ptr [EBX + 0x2],0x20
    producer_006d8c5a:
        MOV EDI,dword ptr [EBP + 0xc]
        TEST DX,DX
        JNZ producer_006d8c80
        TEST EDI,EDI
        JNZ producer_006d8c80
        CMP dword ptr [EBP + 0x8],EDI
        JNZ producer_006d8c80
    producer_006d8c6b:
        AND word ptr [EBX],0x0
        MOV byte ptr [EBX + 0x2],0x20
        MOV byte ptr [EBX + 0x3],0x1
        MOV byte ptr [EBX + 0x4],0x30
        JMP producer_006d8e7e
    producer_006d8c80:
        CMP DX,SI
        JNZ producer_006d8cff
        MOV EAX,0x80000000
        MOV word ptr [EBX],0x1
        CMP EDI,EAX
        JNZ producer_006d8c99
        CMP dword ptr [EBP + 0x8],0x0
        JZ producer_006d8ca8
    producer_006d8c99:
        TEST EDI,0x40000000
        JNZ producer_006d8ca8
        PUSH offset crt_signaling_nan_text_00700ab8
        JMP producer_006d8cee
    producer_006d8ca8:
        TEST CX,CX
        JZ producer_006d8cc2
        CMP EDI,0xc0000000
        JNZ producer_006d8cc2
        CMP dword ptr [EBP + 0x8],0x0
        JNZ producer_006d8ce9
        PUSH offset crt_indefinite_text_00700ab0
        JMP producer_006d8cd1
    producer_006d8cc2:
        CMP EDI,EAX
        JNZ producer_006d8ce9
        CMP dword ptr [EBP + 0x8],0x0
        JNZ producer_006d8ce9
        PUSH offset crt_infinity_text_00700aa8
    producer_006d8cd1:
        LEA EAX,[EBX + 0x4]
        PUSH EAX
        CALL crt_strcpy_006d3a20
        POP ECX
        MOV byte ptr [EBX + 0x3],0x5
        POP ECX
    producer_006d8ce0:
        AND dword ptr [EBP + -0x4],0x0
        JMP producer_006d8e57
    producer_006d8ce9:
        PUSH offset crt_quiet_nan_text_00700aa0
    producer_006d8cee:
        LEA EAX,[EBX + 0x4]
        PUSH EAX
        CALL crt_strcpy_006d3a20
        POP ECX
        MOV byte ptr [EBX + 0x3],0x6
        POP ECX
        JMP producer_006d8ce0
    producer_006d8cff:
        MOVZX EAX,DX
        MOV ECX,EDI
        MOV ESI,EAX
        SHR ECX,0x18
        IMUL EAX,EAX,0x4d10
        SHR ESI,0x8
        AND word ptr [EBP + -0x10],0x0
        PUSH 0x1
        LEA ECX,[ESI + ECX*2]
        MOV word ptr [EBP + -0x6],DX
        IMUL ECX,ECX,0x4d
        MOV dword ptr [EBP + -0xa],EDI
        LEA ESI,[ECX + EAX + 0xecbced0c]
        MOV EAX,dword ptr [EBP + 0x8]
        SAR ESI,0x10
        MOV dword ptr [EBP + -0xe],EAX
        MOVSX EAX,SI
        NEG EAX
        PUSH EAX
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_scale_extended_006d962a
        ADD ESP,0xc
        CMP word ptr [EBP + -0x6],0x3fff
        JC producer_006d8d60
        LEA EAX,[EBP + -0x1c]
        INC ESI
        PUSH EAX
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_multiply_extended_006d940a
        POP ECX
        POP ECX
    producer_006d8d60:
        TEST byte ptr [EBP + 0x18],0x1
        MOV word ptr [EBX],SI
        JZ producer_006d8d7a
        MOV EDI,dword ptr [EBP + 0x14]
        MOVSX EAX,SI
        ADD EDI,EAX
        TEST EDI,EDI
        JG producer_006d8d7d
        JMP producer_006d8c6b
    producer_006d8d7a:
        MOV EDI,dword ptr [EBP + 0x14]
    producer_006d8d7d:
        CMP EDI,0x15
        JLE producer_006d8d85
        PUSH 0x15
        POP EDI
    producer_006d8d85:
        MOVZX ESI,word ptr [EBP + -0x6]
        SUB ESI,0x3ffe
        AND word ptr [EBP + -0x6],0x0
        MOV dword ptr [EBP + 0x1c],0x8
    producer_006d8d9b:
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_shift_extended_left_006d85c5
        DEC dword ptr [EBP + 0x1c]
        POP ECX
        JNZ producer_006d8d9b
        TEST ESI,ESI
        JGE producer_006d8dc5
        NEG ESI
        AND ESI,0xff
        JLE producer_006d8dc5
    producer_006d8db8:
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_shift_extended_right_006d85f3
        DEC ESI
        POP ECX
        JNZ producer_006d8db8
    producer_006d8dc5:
        LEA ECX,[EDI + 0x1]
        LEA EAX,[EBX + 0x4]
        TEST ECX,ECX
        MOV dword ptr [EBP + 0x1c],EAX
        JLE producer_006d8e22
        MOV dword ptr [EBP + 0x14],ECX
    producer_006d8dd5:
        LEA ESI,[EBP + -0x10]
        LEA EDI,[EBP + 0x8]
        MOVSD
        MOVSD
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        MOVSD
        CALL crt_shift_extended_left_006d85c5
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_shift_extended_left_006d85c5
        LEA EAX,[EBP + 0x8]
        PUSH EAX
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_add_extended_words_006d8567
        LEA EAX,[EBP + -0x10]
        PUSH EAX
        CALL crt_shift_extended_left_006d85c5
        MOV AL,byte ptr [EBP + -0x5]
        MOV ECX,dword ptr [EBP + 0x1c]
        AND byte ptr [EBP + -0x5],0x0
        ADD ESP,0x14
        ADD AL,0x30
        INC dword ptr [EBP + 0x1c]
        DEC dword ptr [EBP + 0x14]
        MOV byte ptr [ECX],AL
        JNZ producer_006d8dd5
        MOV EAX,dword ptr [EBP + 0x1c]
    producer_006d8e22:
        MOV CL,byte ptr [EAX + -0x1]
        DEC EAX
        DEC EAX
        CMP CL,0x35
        LEA ECX,[EBX + 0x4]
        JL producer_006d8e5f
    producer_006d8e2f:
        CMP EAX,ECX
        JC producer_006d8e42
        CMP byte ptr [EAX],0x39
        JNZ producer_006d8e3e
        MOV byte ptr [EAX],0x30
        DEC EAX
        JMP producer_006d8e2f
    producer_006d8e3e:
        CMP EAX,ECX
        JNC producer_006d8e46
    producer_006d8e42:
        INC EAX
        INC word ptr [EBX]
    producer_006d8e46:
        INC byte ptr [EAX]
    producer_006d8e48:
        SUB AL,BL
        SUB AL,0x3
        MOV byte ptr [EBX + 0x3],AL
        MOVSX EAX,AL
        AND byte ptr [EAX + EBX + 0x4],0x0
    producer_006d8e57:
        MOV EAX,dword ptr [EBP + -0x4]
    producer_006d8e5a:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    producer_006d8e5f:
        CMP EAX,ECX
        JC producer_006d8e6f
        CMP byte ptr [EAX],0x30
        JNZ producer_006d8e6b
        DEC EAX
        JMP producer_006d8e5f
    producer_006d8e6b:
        CMP EAX,ECX
        JNC producer_006d8e48
    producer_006d8e6f:
        AND word ptr [EBX],0x0
        MOV byte ptr [EBX + 0x2],0x20
        MOV byte ptr [EBX + 0x3],0x1
        MOV byte ptr [ECX],0x30
    producer_006d8e7e:
        AND byte ptr [EBX + 0x5],0x0
        PUSH 0x1
        POP EAX
        JMP producer_006d8e5a
    }
}

}
