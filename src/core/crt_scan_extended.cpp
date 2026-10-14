#include "crt_float_producer.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_scan_extended_006d86e7(void*, const char**, const char*, std::int32_t, std::int32_t, std::int32_t, std::int32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x5c
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [EBP + 0x10]
        LEA EAX,[EBP + -0x5c]
        PUSH 0x1
        MOV dword ptr [EBP + -0xc],EAX
        XOR EAX,EAX
        POP EDX
        MOV dword ptr [EBP + -0x28],EAX
        MOV dword ptr [EBP + -0x18],EDX
        MOV dword ptr [EBP + -0x4],EAX
        MOV dword ptr [EBP + -0x10],EAX
        MOV dword ptr [EBP + -0x24],EAX
        MOV dword ptr [EBP + -0x20],EAX
        MOV dword ptr [EBP + -0x2c],EAX
        MOV dword ptr [EBP + -0x30],EAX
        MOV dword ptr [EBP + -0x1c],EAX
        MOV dword ptr [EBP + -0x8],EAX
        MOV dword ptr [EBP + -0x14],EAX
        MOV dword ptr [EBP + 0x10],EDI
    producer_006d8722:
        MOV CL,byte ptr [EDI]
        CMP CL,0x20
        JZ producer_006d8738
        CMP CL,0x9
        JZ producer_006d8738
        CMP CL,0xa
        JZ producer_006d8738
        CMP CL,0xd
        JNZ producer_006d873b
    producer_006d8738:
        INC EDI
        JMP producer_006d8722
    producer_006d873b:
        PUSH 0x4
        POP ESI
    producer_006d873e:
        MOV BL,byte ptr [EDI]
        INC EDI
        CMP EAX,0xb
        JA producer_006d89c1
        JMP dword ptr [EAX*4 + crt_scan_states_006d8b88]
        CMP BL,0x31
        JL producer_006d8762
        CMP BL,0x39
        JG producer_006d8762
    producer_006d875b:
        PUSH 0x3
        JMP producer_006d897f
    producer_006d8762:
        CMP BL,byte ptr [crt_decimal_point_0075d460]
        JNZ producer_006d8771
    producer_006d876a:
        PUSH 0x5
        JMP producer_006d89b7
    producer_006d8771:
        MOVSX EAX,BL
        SUB EAX,0x2b
        JZ producer_006d8797
        DEC EAX
        DEC EAX
        JZ producer_006d878b
        SUB EAX,0x3
        JNZ producer_006d8a5a
        JMP producer_006d881a
    producer_006d878b:
        PUSH 0x2
        MOV dword ptr [EBP + -0x28],0x8000
        POP EAX
        JMP producer_006d873e
    producer_006d8797:
        AND dword ptr [EBP + -0x28],0x0
        PUSH 0x2
        POP EAX
        JMP producer_006d873e
        CMP BL,0x31
        MOV dword ptr [EBP + -0x10],EDX
        JL producer_006d87ad
        CMP BL,0x39
        JLE producer_006d875b
    producer_006d87ad:
        CMP BL,byte ptr [crt_decimal_point_0075d460]
        JZ producer_006d8875
        CMP BL,0x2b
        JZ producer_006d87ef
        CMP BL,0x2d
        JZ producer_006d87ef
        CMP BL,0x30
        JZ producer_006d881a
    producer_006d87c8:
        CMP BL,0x43
        JLE producer_006d8a5a
        CMP BL,0x45
        JLE producer_006d87e8
        CMP BL,0x63
        JLE producer_006d8a5a
        CMP BL,0x65
        JG producer_006d8a5a
    producer_006d87e8:
        PUSH 0x6
        JMP producer_006d89b7
    producer_006d87ef:
        DEC EDI
        PUSH 0xb
        JMP producer_006d89b7
        CMP BL,0x31
        JL producer_006d8805
        CMP BL,0x39
        JLE producer_006d875b
    producer_006d8805:
        CMP BL,byte ptr [crt_decimal_point_0075d460]
        JZ producer_006d876a
        CMP BL,0x30
        JNZ producer_006d89cf
    producer_006d881a:
        MOV EAX,EDX
        JMP producer_006d873e
        MOV dword ptr [EBP + -0x10],EDX
    producer_006d8824:
        CMP dword ptr [multibyte_width_0075d45c],EDX
        JLE producer_006d883d
        MOVZX EAX,BL
        PUSH ESI
        PUSH EAX
        CALL classify_character_006cbb7b
        POP ECX
        POP ECX
        PUSH 0x1
        POP EDX
        JMP producer_006d884b
    producer_006d883d:
        MOV ECX,dword ptr [ctype_table_0075d250]
        MOVZX EAX,BL
        MOV AL,byte ptr [ECX + EAX*2]
        AND EAX,ESI
    producer_006d884b:
        TEST EAX,EAX
        JZ producer_006d886d
        CMP dword ptr [EBP + -0x4],0x19
        JNC producer_006d8865
        MOV EAX,dword ptr [EBP + -0xc]
        INC dword ptr [EBP + -0x4]
        SUB BL,0x30
        INC dword ptr [EBP + -0xc]
        MOV byte ptr [EAX],BL
        JMP producer_006d8868
    producer_006d8865:
        INC dword ptr [EBP + -0x8]
    producer_006d8868:
        MOV BL,byte ptr [EDI]
        INC EDI
        JMP producer_006d8824
    producer_006d886d:
        CMP BL,byte ptr [crt_decimal_point_0075d460]
        JNZ producer_006d88dc
    producer_006d8875:
        MOV EAX,ESI
        JMP producer_006d873e
        CMP dword ptr [EBP + -0x4],0x0
        MOV dword ptr [EBP + -0x10],EDX
        MOV dword ptr [EBP + -0x24],EDX
        JNZ producer_006d8895
    producer_006d8888:
        CMP BL,0x30
        JNZ producer_006d8895
        DEC dword ptr [EBP + -0x8]
        MOV BL,byte ptr [EDI]
        INC EDI
        JMP producer_006d8888
    producer_006d8895:
        CMP dword ptr [multibyte_width_0075d45c],EDX
        JLE producer_006d88ae
        MOVZX EAX,BL
        PUSH ESI
        PUSH EAX
        CALL classify_character_006cbb7b
        POP ECX
        POP ECX
        PUSH 0x1
        POP EDX
        JMP producer_006d88bc
    producer_006d88ae:
        MOV ECX,dword ptr [ctype_table_0075d250]
        MOVZX EAX,BL
        MOV AL,byte ptr [ECX + EAX*2]
        AND EAX,ESI
    producer_006d88bc:
        TEST EAX,EAX
        JZ producer_006d88dc
        CMP dword ptr [EBP + -0x4],0x19
        JNC producer_006d88d7
        MOV EAX,dword ptr [EBP + -0xc]
        INC dword ptr [EBP + -0x4]
        SUB BL,0x30
        INC dword ptr [EBP + -0xc]
        DEC dword ptr [EBP + -0x8]
        MOV byte ptr [EAX],BL
    producer_006d88d7:
        MOV BL,byte ptr [EDI]
        INC EDI
        JMP producer_006d8895
    producer_006d88dc:
        CMP BL,0x2b
        JZ producer_006d87ef
        CMP BL,0x2d
        JZ producer_006d87ef
        JMP producer_006d87c8
        CMP dword ptr [multibyte_width_0075d45c],EDX
        MOV dword ptr [EBP + -0x24],EDX
        JLE producer_006d890f
        MOVZX EAX,BL
        PUSH ESI
        PUSH EAX
        CALL classify_character_006cbb7b
        POP ECX
        POP ECX
        PUSH 0x1
        POP EDX
        JMP producer_006d891d
    producer_006d890f:
        MOV ECX,dword ptr [ctype_table_0075d250]
        MOVZX EAX,BL
        MOV AL,byte ptr [ECX + EAX*2]
        AND EAX,ESI
    producer_006d891d:
        TEST EAX,EAX
        JZ producer_006d89cf
        MOV EAX,ESI
        JMP producer_006d8980
        LEA ECX,[EDI + -0x2]
        CMP BL,0x31
        MOV dword ptr [EBP + 0x10],ECX
        JL producer_006d8939
        CMP BL,0x39
        JLE producer_006d897d
    producer_006d8939:
        MOVSX EAX,BL
        SUB EAX,0x2b
        JZ producer_006d89b5
        DEC EAX
        DEC EAX
        JZ producer_006d89a9
        SUB EAX,0x3
        JNZ producer_006d8a5d
    producer_006d894e:
        PUSH 0x8
        JMP producer_006d89b7
        MOV dword ptr [EBP + -0x20],EDX
    producer_006d8955:
        CMP BL,0x30
        JNZ producer_006d895f
        MOV BL,byte ptr [EDI]
        INC EDI
        JMP producer_006d8955
    producer_006d895f:
        CMP BL,0x31
        JL producer_006d8a5a
        CMP BL,0x39
        JG producer_006d8a5a
        JMP producer_006d897d
        CMP BL,0x31
        JL producer_006d8986
        CMP BL,0x39
        JG producer_006d8986
    producer_006d897d:
        PUSH 0x9
    producer_006d897f:
        POP EAX
    producer_006d8980:
        DEC EDI
        JMP producer_006d873e
    producer_006d8986:
        CMP BL,0x30
        JNZ producer_006d89cf
        JMP producer_006d894e
        CMP dword ptr [EBP + 0x20],0x0
        JZ producer_006d89bd
        MOVSX EAX,BL
        LEA ECX,[EDI + -0x1]
        SUB EAX,0x2b
        MOV dword ptr [EBP + 0x10],ECX
        JZ producer_006d89b5
        DEC EAX
        DEC EAX
        JNZ producer_006d8a5d
    producer_006d89a9:
        OR dword ptr [EBP + -0x18],0xffffffff
        PUSH 0x7
        POP EAX
        JMP producer_006d873e
    producer_006d89b5:
        PUSH 0x7
    producer_006d89b7:
        POP EAX
        JMP producer_006d873e
    producer_006d89bd:
        PUSH 0xa
        DEC EDI
        POP EAX
    producer_006d89c1:
        CMP EAX,0xa
        JZ producer_006d8a5f
        JMP producer_006d873e
    producer_006d89cf:
        MOV EDI,dword ptr [EBP + 0x10]
        JMP producer_006d8a5f
        MOV dword ptr [EBP + -0x20],0x1
        XOR ESI,ESI
    producer_006d89e0:
        CMP dword ptr [multibyte_width_0075d45c],0x1
        JLE producer_006d89f8
        MOVZX EAX,BL
        PUSH 0x4
        PUSH EAX
        CALL classify_character_006cbb7b
        POP ECX
        POP ECX
        JMP producer_006d8a07
    producer_006d89f8:
        MOV ECX,dword ptr [ctype_table_0075d250]
        MOVZX EAX,BL
        MOV AL,byte ptr [ECX + EAX*2]
        AND EAX,0x4
    producer_006d8a07:
        TEST EAX,EAX
        JZ producer_006d8a27
        MOVSX ECX,BL
        LEA EAX,[ESI + ESI*4]
        LEA ESI,[ECX + EAX*2 + -0x30]
        CMP ESI,0x1450
        JG producer_006d8a22
        MOV BL,byte ptr [EDI]
        INC EDI
        JMP producer_006d89e0
    producer_006d8a22:
        MOV ESI,0x1451
    producer_006d8a27:
        MOV dword ptr [EBP + -0x1c],ESI
    producer_006d8a2a:
        CMP dword ptr [multibyte_width_0075d45c],0x1
        JLE producer_006d8a42
        MOVZX EAX,BL
        PUSH 0x4
        PUSH EAX
        CALL classify_character_006cbb7b
        POP ECX
        POP ECX
        JMP producer_006d8a51
    producer_006d8a42:
        MOV ECX,dword ptr [ctype_table_0075d250]
        MOVZX EAX,BL
        MOV AL,byte ptr [ECX + EAX*2]
        AND EAX,0x4
    producer_006d8a51:
        TEST EAX,EAX
        JZ producer_006d8a5a
        MOV BL,byte ptr [EDI]
        INC EDI
        JMP producer_006d8a2a
    producer_006d8a5a:
        DEC EDI
        JMP producer_006d8a5f
    producer_006d8a5d:
        MOV EDI,ECX
    producer_006d8a5f:
        MOV EAX,dword ptr [EBP + 0xc]
        CMP dword ptr [EBP + -0x10],0x0
        MOV dword ptr [EAX],EDI
        JZ producer_006d8b47
        PUSH 0x18
        POP EAX
        CMP dword ptr [EBP + -0x4],EAX
        JBE producer_006d8a8b
        CMP byte ptr [EBP + -0x45],0x5
        JL producer_006d8a7f
        INC byte ptr [EBP + -0x45]
    producer_006d8a7f:
        MOV dword ptr [EBP + -0x4],EAX
        MOV EAX,dword ptr [EBP + -0xc]
        DEC EAX
        INC dword ptr [EBP + -0x8]
        JMP producer_006d8a8e
    producer_006d8a8b:
        MOV EAX,dword ptr [EBP + -0xc]
    producer_006d8a8e:
        CMP dword ptr [EBP + -0x4],0x0
        JBE producer_006d8b3d
    producer_006d8a98:
        DEC EAX
        CMP byte ptr [EAX],0x0
        JNZ producer_006d8aa6
        DEC dword ptr [EBP + -0x4]
        INC dword ptr [EBP + -0x8]
        JMP producer_006d8a98
    producer_006d8aa6:
        LEA EAX,[EBP + -0x40]
        PUSH EAX
        LEA EAX,[EBP + -0x5c]
        PUSH dword ptr [EBP + -0x4]
        PUSH EAX
        CALL crt_digits_to_extended_006d8620
        MOV EAX,dword ptr [EBP + -0x1c]
        XOR ECX,ECX
        ADD ESP,0xc
        CMP dword ptr [EBP + -0x18],ECX
        JGE producer_006d8ac5
        NEG EAX
    producer_006d8ac5:
        ADD EAX,dword ptr [EBP + -0x8]
        CMP dword ptr [EBP + -0x20],ECX
        JNZ producer_006d8ad0
        ADD EAX,dword ptr [EBP + 0x18]
    producer_006d8ad0:
        CMP dword ptr [EBP + -0x24],ECX
        JNZ producer_006d8ad8
        SUB EAX,dword ptr [EBP + 0x1c]
    producer_006d8ad8:
        CMP EAX,0x1450
        JLE producer_006d8b0f
        MOV dword ptr [EBP + -0x2c],0x1
    producer_006d8ae6:
        MOV EBX,dword ptr [EBP + 0x10]
        MOV ESI,dword ptr [EBP + 0x10]
        MOV EAX,dword ptr [EBP + 0x10]
        MOV EDX,dword ptr [EBP + 0x10]
    producer_006d8af2:
        CMP dword ptr [EBP + -0x2c],0x0
        JZ producer_006d8b58
        XOR EBX,EBX
        MOV EAX,0x7fff
        MOV ESI,0x80000000
        XOR EDX,EDX
        MOV dword ptr [EBP + -0x14],0x2
        JMP producer_006d8b6d
    producer_006d8b0f:
        CMP EAX,0xffffebb0
        JGE producer_006d8b1f
        MOV dword ptr [EBP + -0x30],0x1
        JMP producer_006d8ae6
    producer_006d8b1f:
        PUSH dword ptr [EBP + 0x14]
        PUSH EAX
        LEA EAX,[EBP + -0x40]
        PUSH EAX
        CALL crt_scale_extended_006d962a
        MOV EDX,dword ptr [EBP + -0x40]
        MOV EBX,dword ptr [EBP + -0x3e]
        MOV ESI,dword ptr [EBP + -0x3a]
        MOV EAX,dword ptr [EBP + -0x36]
        ADD ESP,0xc
        JMP producer_006d8af2
    producer_006d8b3d:
        XOR EDX,EDX
        XOR EAX,EAX
        XOR ESI,ESI
        XOR EBX,EBX
        JMP producer_006d8af2
    producer_006d8b47:
        XOR EDX,EDX
        XOR EAX,EAX
        XOR ESI,ESI
        XOR EBX,EBX
        MOV dword ptr [EBP + -0x14],0x4
        JMP producer_006d8b6d
    producer_006d8b58:
        CMP dword ptr [EBP + -0x30],0x0
        JZ producer_006d8b6d
        XOR EDX,EDX
        XOR EAX,EAX
        XOR ESI,ESI
        XOR EBX,EBX
        MOV dword ptr [EBP + -0x14],0x1
    producer_006d8b6d:
        MOV ECX,dword ptr [EBP + 0x8]
        OR EAX,dword ptr [EBP + -0x28]
        POP EDI
        MOV dword ptr [ECX + 0x6],ESI
        MOV dword ptr [ECX + 0x2],EBX
        MOV word ptr [ECX + 0xa],AX
        MOV EAX,dword ptr [EBP + -0x14]
        POP ESI
        MOV word ptr [ECX],DX
        POP EBX
        LEAVE
        RET
    }
}

}
