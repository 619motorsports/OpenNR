#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_format_stream_006cc5c4(CrtStream*, const char*, const void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x248
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [EBP + 0xc]
        XOR ESI,ESI
        MOV BL,byte ptr [EDI]
        INC EDI
        TEST BL,BL
        MOV dword ptr [EBP + -0xc],ESI
        MOV dword ptr [EBP + -0x14],ESI
        MOV dword ptr [EBP + 0xc],EDI
        JZ output_006cccdd
        MOV ECX,dword ptr [EBP + -0x10]
        XOR EDX,EDX
        JMP output_006cc5f8
    output_006cc5f0:
        MOV ECX,dword ptr [EBP + -0x10]
        MOV ESI,dword ptr [EBP + -0x30]
        XOR EDX,EDX
    output_006cc5f8:
        CMP dword ptr [EBP + -0x14],EDX
        JL output_006cccdd
        CMP BL,0x20
        JL output_006cc619
        CMP BL,0x78
        JG output_006cc619
        MOVSX EAX,BL
        MOV AL,byte ptr [EAX + crt_format_lookup_006ffe10 - 0x20]
        AND EAX,0xf
        JMP output_006cc61b
    output_006cc619:
        XOR EAX,EAX
    output_006cc61b:
        MOVSX EAX,byte ptr [ESI + EAX*8 + crt_format_lookup_006ffe10]
        SAR EAX,0x4
        CMP EAX,0x7
        MOV dword ptr [EBP + -0x30],EAX
        JA output_006ccccc
        JMP dword ptr [EAX*4 + crt_format_states_006ccce5]
        OR dword ptr [EBP + -0x10],0xffffffff
        MOV dword ptr [EBP + -0x34],EDX
        MOV dword ptr [EBP + -0x28],EDX
        MOV dword ptr [EBP + -0x20],EDX
        MOV dword ptr [EBP + -0x1c],EDX
        MOV dword ptr [EBP + -0x4],EDX
        MOV dword ptr [EBP + -0x24],EDX
        JMP output_006ccccc
        MOVSX EAX,BL
        SUB EAX,0x20
        JZ output_006cc697
        SUB EAX,0x3
        JZ output_006cc68e
        SUB EAX,0x8
        JZ output_006cc685
        DEC EAX
        DEC EAX
        JZ output_006cc67c
        SUB EAX,0x3
        JNZ output_006ccccc
        OR dword ptr [EBP + -0x4],0x8
        JMP output_006ccccc
    output_006cc67c:
        OR dword ptr [EBP + -0x4],0x4
        JMP output_006ccccc
    output_006cc685:
        OR dword ptr [EBP + -0x4],0x1
        JMP output_006ccccc
    output_006cc68e:
        OR byte ptr [EBP + -0x4],0x80
        JMP output_006ccccc
    output_006cc697:
        OR dword ptr [EBP + -0x4],0x2
        JMP output_006ccccc
        CMP BL,0x2a
        JNZ output_006cc6c8
        LEA EAX,[EBP + 0x10]
        PUSH EAX
        CALL crt_format_argument32_006ccda3
        TEST EAX,EAX
        POP ECX
        MOV dword ptr [EBP + -0x20],EAX
        JGE output_006ccccc
        OR dword ptr [EBP + -0x4],0x4
        NEG EAX
    output_006cc6c0:
        MOV dword ptr [EBP + -0x20],EAX
        JMP output_006ccccc
    output_006cc6c8:
        MOV EAX,dword ptr [EBP + -0x20]
        MOVSX ECX,BL
        LEA EAX,[EAX + EAX*4]
        LEA EAX,[ECX + EAX*2 + -0x30]
        JMP output_006cc6c0
        MOV dword ptr [EBP + -0x10],EDX
        JMP output_006ccccc
        CMP BL,0x2a
        JNZ output_006cc702
        LEA EAX,[EBP + 0x10]
        PUSH EAX
        CALL crt_format_argument32_006ccda3
        TEST EAX,EAX
        POP ECX
        MOV dword ptr [EBP + -0x10],EAX
        JGE output_006ccccc
        OR dword ptr [EBP + -0x10],0xffffffff
        JMP output_006ccccc
    output_006cc702:
        LEA EAX,[ECX + ECX*4]
        MOVSX ECX,BL
        LEA EAX,[ECX + EAX*2 + -0x30]
        MOV dword ptr [EBP + -0x10],EAX
        JMP output_006ccccc
        CMP BL,0x49
        JZ output_006cc747
        CMP BL,0x68
        JZ output_006cc73e
        CMP BL,0x6c
        JZ output_006cc735
        CMP BL,0x77
        JNZ output_006ccccc
        OR byte ptr [EBP + -0x3],0x8
        JMP output_006ccccc
    output_006cc735:
        OR dword ptr [EBP + -0x4],0x10
        JMP output_006ccccc
    output_006cc73e:
        OR dword ptr [EBP + -0x4],0x20
        JMP output_006ccccc
    output_006cc747:
        CMP byte ptr [EDI],0x36
        JNZ output_006cc760
        CMP byte ptr [EDI + 0x1],0x34
        JNZ output_006cc760
        INC EDI
        INC EDI
        OR byte ptr [EBP + -0x3],0x80
        MOV dword ptr [EBP + 0xc],EDI
        JMP output_006ccccc
    output_006cc760:
        MOV dword ptr [EBP + -0x30],EDX
        MOV ECX,dword ptr [ctype_table_0075d250]
        MOV dword ptr [EBP + -0x24],EDX
        MOVZX EAX,BL
        TEST byte ptr [ECX + EAX*2 + 0x1],0x80
        JZ output_006cc78f
        LEA EAX,[EBP + -0x14]
        PUSH EAX
        PUSH dword ptr [EBP + 0x8]
        MOVSX EAX,BL
        PUSH EAX
        CALL crt_output_character_006ccd05
        MOV BL,byte ptr [EDI]
        ADD ESP,0xc
        INC EDI
        MOV dword ptr [EBP + 0xc],EDI
    output_006cc78f:
        LEA EAX,[EBP + -0x14]
        PUSH EAX
        PUSH dword ptr [EBP + 0x8]
        MOVSX EAX,BL
        PUSH EAX
        CALL crt_output_character_006ccd05
        ADD ESP,0xc
        JMP output_006ccccc
        MOVSX EAX,BL
        CMP EAX,0x67
        JG output_006cc9cf
        CMP EAX,0x65
        JGE output_006cc852
        CMP EAX,0x58
        JG output_006cc8b0
        JZ output_006cca43
        SUB EAX,0x43
        JZ output_006cc873
        DEC EAX
        DEC EAX
        JZ output_006cc848
        DEC EAX
        DEC EAX
        JZ output_006cc848
        SUB EAX,0xc
        JNZ output_006ccbce
        TEST word ptr [EBP + -0x4],0x830
        JNZ output_006cc7f1
        OR byte ptr [EBP + -0x3],0x8
    output_006cc7f1:
        MOV ESI,dword ptr [EBP + -0x10]
        CMP ESI,-0x1
        JNZ output_006cc7fe
        MOV ESI,0x7fffffff
    output_006cc7fe:
        LEA EAX,[EBP + 0x10]
        PUSH EAX
        CALL crt_format_argument32_006ccda3
        TEST word ptr [EBP + -0x4],0x810
        POP ECX
        MOV ECX,EAX
        MOV dword ptr [EBP + -0x8],ECX
        JZ output_006cca17
        TEST ECX,ECX
        JNZ output_006cc826
        MOV ECX,dword ptr [crt_null_wide_0075d484]
        MOV dword ptr [EBP + -0x8],ECX
    output_006cc826:
        MOV dword ptr [EBP + -0x24],0x1
        MOV EAX,ECX
    output_006cc82f:
        MOV EDX,ESI
        DEC ESI
        TEST EDX,EDX
        JZ output_006cca0e
        CMP word ptr [EAX],0x0
        JZ output_006cca0e
        INC EAX
        INC EAX
        JMP output_006cc82f
    output_006cc848:
        MOV dword ptr [EBP + -0x34],0x1
        ADD BL,0x20
    output_006cc852:
        OR dword ptr [EBP + -0x4],0x40
        LEA EDI,[EBP + 0xfffffdb8]
        CMP ECX,EDX
        MOV dword ptr [EBP + -0x8],EDI
        JGE output_006cc936
        MOV dword ptr [EBP + -0x10],0x6
        JMP output_006cc944
    output_006cc873:
        TEST word ptr [EBP + -0x4],0x830
        JNZ output_006cc87f
        OR byte ptr [EBP + -0x3],0x8
    output_006cc87f:
        TEST word ptr [EBP + -0x4],0x810
        LEA EAX,[EBP + 0x10]
        PUSH EAX
        JZ output_006cc8c6
        CALL crt_format_argument16_006ccdc0
        PUSH EAX
        LEA EAX,[EBP + 0xfffffdb8]
        PUSH EAX
        CALL crt_wide_character_006d7144
        ADD ESP,0xc
        MOV dword ptr [EBP + -0xc],EAX
        TEST EAX,EAX
        JGE output_006cc8d9
        MOV dword ptr [EBP + -0x28],0x1
        JMP output_006cc8d9
    output_006cc8b0:
        SUB EAX,0x5a
        JZ output_006cc8e7
        SUB EAX,0x9
        JZ output_006cc87f
        DEC EAX
        JZ output_006ccaa9
        JMP output_006ccbce
    output_006cc8c6:
        CALL crt_format_argument32_006ccda3
        POP ECX
        MOV byte ptr [EBP + 0xfffffdb8],AL
        MOV dword ptr [EBP + -0xc],0x1
    output_006cc8d9:
        LEA EAX,[EBP + 0xfffffdb8]
        MOV dword ptr [EBP + -0x8],EAX
        JMP output_006ccbce
    output_006cc8e7:
        LEA EAX,[EBP + 0x10]
        PUSH EAX
        CALL crt_format_argument32_006ccda3
        TEST EAX,EAX
        POP ECX
        JZ output_006cc928
        MOV ECX,dword ptr [EAX + 0x4]
        TEST ECX,ECX
        JZ output_006cc928
        TEST byte ptr [EBP + -0x3],0x8
        JZ output_006cc919
        MOVSX EAX,word ptr [EAX]
        SHR EAX,0x1
        MOV dword ptr [EBP + -0x8],ECX
        MOV dword ptr [EBP + -0xc],EAX
        MOV dword ptr [EBP + -0x24],0x1
        JMP output_006ccbce
    output_006cc919:
        AND dword ptr [EBP + -0x24],0x0
        MOV dword ptr [EBP + -0x8],ECX
        MOVSX EAX,word ptr [EAX]
        JMP output_006ccbcb
    output_006cc928:
        MOV EAX,[crt_null_string_0075d480]
        MOV dword ptr [EBP + -0x8],EAX
        PUSH EAX
        JMP output_006cc9c4
    output_006cc936:
        JNZ output_006cc944
        CMP BL,0x67
        JNZ output_006cc944
        MOV dword ptr [EBP + -0x10],0x1
    output_006cc944:
        MOV EAX,dword ptr [EBP + 0x10]
        PUSH dword ptr [EBP + -0x34]
        ADD EAX,0x8
        MOV dword ptr [EBP + 0x10],EAX
        PUSH dword ptr [EBP + -0x10]
        MOV ECX,dword ptr [EAX + -0x8]
        MOV dword ptr [EBP + -0x48],ECX
        MOV EAX,dword ptr [EAX + -0x4]
        MOV dword ptr [EBP + -0x44],EAX
        MOVSX EAX,BL
        PUSH EAX
        LEA EAX,[EBP + 0xfffffdb8]
        PUSH EAX
        LEA EAX,[EBP + -0x48]
        PUSH EAX
        CALL dword ptr [crt_float_entries_0075d468]
        MOV ESI,dword ptr [EBP + -0x4]
        ADD ESP,0x14
        AND ESI,0x80
        JZ output_006cc996
        CMP dword ptr [EBP + -0x10],0x0
        JNZ output_006cc996
        LEA EAX,[EBP + 0xfffffdb8]
        PUSH EAX
        CALL dword ptr [crt_float_entries_0075d468 + 0xc]
        POP ECX
    output_006cc996:
        CMP BL,0x67
        JNZ output_006cc9ad
        TEST ESI,ESI
        JNZ output_006cc9ad
        LEA EAX,[EBP + 0xfffffdb8]
        PUSH EAX
        CALL dword ptr [crt_float_entries_0075d468 + 4]
        POP ECX
    output_006cc9ad:
        CMP byte ptr [EBP + 0xfffffdb8],0x2d
        JNZ output_006cc9c3
        OR byte ptr [EBP + -0x3],0x1
        LEA EDI,[EBP + 0xfffffdb9]
        MOV dword ptr [EBP + -0x8],EDI
    output_006cc9c3:
        PUSH EDI
    output_006cc9c4:
        CALL crt_strlen_006cbb00
        POP ECX
        JMP output_006ccbcb
    output_006cc9cf:
        SUB EAX,0x69
        JZ output_006ccaa9
        SUB EAX,0x5
        JZ output_006cca7f
        DEC EAX
        JZ output_006cca6c
        DEC EAX
        JZ output_006cca3c
        SUB EAX,0x3
        JZ output_006cc7f1
        DEC EAX
        DEC EAX
        JZ output_006ccaad
        SUB EAX,0x3
        JNZ output_006ccbce
        MOV dword ptr [EBP + -0x2c],0x27
        JMP output_006cca4a
    output_006cca0e:
        SUB EAX,ECX
        SAR EAX,0x1
        JMP output_006ccbcb
    output_006cca17:
        TEST ECX,ECX
        JNZ output_006cca24
        MOV ECX,dword ptr [crt_null_string_0075d480]
        MOV dword ptr [EBP + -0x8],ECX
    output_006cca24:
        MOV EAX,ECX
    output_006cca26:
        MOV EDX,ESI
        DEC ESI
        TEST EDX,EDX
        JZ output_006cca35
        CMP byte ptr [EAX],0x0
        JZ output_006cca35
        INC EAX
        JMP output_006cca26
    output_006cca35:
        SUB EAX,ECX
        JMP output_006ccbcb
    output_006cca3c:
        MOV dword ptr [EBP + -0x10],0x8
    output_006cca43:
        MOV dword ptr [EBP + -0x2c],0x7
    output_006cca4a:
        TEST byte ptr [EBP + -0x4],0x80
        MOV dword ptr [EBP + -0xc],0x10
        JZ output_006ccab4
        MOV AL,byte ptr [EBP + -0x2c]
        MOV byte ptr [EBP + -0x16],0x30
        ADD AL,0x51
        MOV dword ptr [EBP + -0x1c],0x2
        MOV byte ptr [EBP + -0x15],AL
        JMP output_006ccab4
    output_006cca6c:
        TEST byte ptr [EBP + -0x4],0x80
        MOV dword ptr [EBP + -0xc],0x8
        JZ output_006ccab4
        OR byte ptr [EBP + -0x3],0x2
        JMP output_006ccab4
    output_006cca7f:
        LEA EAX,[EBP + 0x10]
        PUSH EAX
        CALL crt_format_argument32_006ccda3
        TEST byte ptr [EBP + -0x4],0x20
        POP ECX
        JZ output_006cca98
        MOV CX,word ptr [EBP + -0x14]
        MOV word ptr [EAX],CX
        JMP output_006cca9d
    output_006cca98:
        MOV ECX,dword ptr [EBP + -0x14]
        MOV dword ptr [EAX],ECX
    output_006cca9d:
        MOV dword ptr [EBP + -0x28],0x1
        JMP output_006ccccc
    output_006ccaa9:
        OR dword ptr [EBP + -0x4],0x40
    output_006ccaad:
        MOV dword ptr [EBP + -0xc],0xa
    output_006ccab4:
        TEST byte ptr [EBP + -0x3],0x80
        JZ output_006ccac6
        LEA EAX,[EBP + 0x10]
        PUSH EAX
        CALL crt_format_argument64_006ccdb0
        POP ECX
        JMP output_006ccb07
    output_006ccac6:
        TEST byte ptr [EBP + -0x4],0x20
        JZ output_006ccaed
        TEST byte ptr [EBP + -0x4],0x40
        LEA EAX,[EBP + 0x10]
        PUSH EAX
        JZ output_006ccae2
        CALL crt_format_argument32_006ccda3
        POP ECX
        MOVSX EAX,AX
    output_006ccadf:
        CDQ
        JMP output_006ccb07
    output_006ccae2:
        CALL crt_format_argument32_006ccda3
        POP ECX
        MOVZX EAX,AX
        JMP output_006ccadf
    output_006ccaed:
        TEST byte ptr [EBP + -0x4],0x40
        LEA EAX,[EBP + 0x10]
        PUSH EAX
        JZ output_006ccaff
        CALL crt_format_argument32_006ccda3
        POP ECX
        JMP output_006ccadf
    output_006ccaff:
        CALL crt_format_argument32_006ccda3
        POP ECX
        XOR EDX,EDX
    output_006ccb07:
        TEST byte ptr [EBP + -0x4],0x40
        JZ output_006ccb28
        TEST EDX,EDX
        JG output_006ccb28
        JL output_006ccb17
        TEST EAX,EAX
        JNC output_006ccb28
    output_006ccb17:
        NEG EAX
        ADC EDX,0x0
        MOV ESI,EAX
        NEG EDX
        OR byte ptr [EBP + -0x3],0x1
        MOV EDI,EDX
        JMP output_006ccb2c
    output_006ccb28:
        MOV ESI,EAX
        MOV EDI,EDX
    output_006ccb2c:
        TEST byte ptr [EBP + -0x3],0x80
        JNZ output_006ccb35
        AND EDI,0x0
    output_006ccb35:
        CMP dword ptr [EBP + -0x10],0x0
        JGE output_006ccb44
        MOV dword ptr [EBP + -0x10],0x1
        JMP output_006ccb48
    output_006ccb44:
        AND dword ptr [EBP + -0x4],0xfffffff7
    output_006ccb48:
        MOV EAX,ESI
        OR EAX,EDI
        JNZ output_006ccb52
        AND dword ptr [EBP + -0x1c],0x0
    output_006ccb52:
        LEA EAX,[EBP + -0x49]
        MOV dword ptr [EBP + -0x8],EAX
    output_006ccb58:
        MOV EAX,dword ptr [EBP + -0x10]
        DEC dword ptr [EBP + -0x10]
        TEST EAX,EAX
        JG output_006ccb68
        MOV EAX,ESI
        OR EAX,EDI
        JZ output_006ccba3
    output_006ccb68:
        MOV EAX,dword ptr [EBP + -0xc]
        CDQ
        PUSH EDX
        PUSH EAX
        PUSH EDI
        PUSH ESI
        MOV dword ptr [EBP + -0x40],EAX
        MOV dword ptr [EBP + -0x3c],EDX
        CALL crt_unsigned_remainder64_006c82d0
        PUSH dword ptr [EBP + -0x3c]
        MOV EBX,EAX
        ADD EBX,0x30
        PUSH dword ptr [EBP + -0x40]
        PUSH EDI
        PUSH ESI
        CALL crt_unsigned_divide64_006c6980
        CMP EBX,0x39
        MOV ESI,EAX
        MOV EDI,EDX
        JLE output_006ccb99
        ADD EBX,dword ptr [EBP + -0x2c]
    output_006ccb99:
        MOV EAX,dword ptr [EBP + -0x8]
        DEC dword ptr [EBP + -0x8]
        MOV byte ptr [EAX],BL
        JMP output_006ccb58
    output_006ccba3:
        LEA EAX,[EBP + -0x49]
        SUB EAX,dword ptr [EBP + -0x8]
        INC dword ptr [EBP + -0x8]
        TEST byte ptr [EBP + -0x3],0x2
        MOV dword ptr [EBP + -0xc],EAX
        JZ output_006ccbce
        MOV ECX,dword ptr [EBP + -0x8]
        CMP byte ptr [ECX],0x30
        JNZ output_006ccbc1
        TEST EAX,EAX
        JNZ output_006ccbce
    output_006ccbc1:
        DEC dword ptr [EBP + -0x8]
        INC EAX
        MOV ECX,dword ptr [EBP + -0x8]
        MOV byte ptr [ECX],0x30
    output_006ccbcb:
        MOV dword ptr [EBP + -0xc],EAX
    output_006ccbce:
        CMP dword ptr [EBP + -0x28],0x0
        JNZ output_006ccccc
        MOV EBX,dword ptr [EBP + -0x4]
        TEST BL,0x40
        JZ output_006ccc06
        TEST BH,0x1
        JZ output_006ccbeb
        MOV byte ptr [EBP + -0x16],0x2d
        JMP output_006ccbff
    output_006ccbeb:
        TEST BL,0x1
        JZ output_006ccbf6
        MOV byte ptr [EBP + -0x16],0x2b
        JMP output_006ccbff
    output_006ccbf6:
        TEST BL,0x2
        JZ output_006ccc06
        MOV byte ptr [EBP + -0x16],0x20
    output_006ccbff:
        MOV dword ptr [EBP + -0x1c],0x1
    output_006ccc06:
        MOV ESI,dword ptr [EBP + -0x20]
        SUB ESI,dword ptr [EBP + -0x1c]
        SUB ESI,dword ptr [EBP + -0xc]
        TEST BL,0xc
        JNZ output_006ccc26
        LEA EAX,[EBP + -0x14]
        PUSH EAX
        PUSH dword ptr [EBP + 0x8]
        PUSH ESI
        PUSH 0x20
        CALL crt_output_repeated_006ccd3a
        ADD ESP,0x10
    output_006ccc26:
        LEA EAX,[EBP + -0x14]
        PUSH EAX
        LEA EAX,[EBP + -0x16]
        PUSH dword ptr [EBP + 0x8]
        PUSH dword ptr [EBP + -0x1c]
        PUSH EAX
        CALL crt_output_span_006ccd6b
        ADD ESP,0x10
        TEST BL,0x8
        JZ output_006ccc58
        TEST BL,0x4
        JNZ output_006ccc58
        LEA EAX,[EBP + -0x14]
        PUSH EAX
        PUSH dword ptr [EBP + 0x8]
        PUSH ESI
        PUSH 0x30
        CALL crt_output_repeated_006ccd3a
        ADD ESP,0x10
    output_006ccc58:
        CMP dword ptr [EBP + -0x24],0x0
        JZ output_006ccc9f
        CMP dword ptr [EBP + -0xc],0x0
        JLE output_006ccc9f
        MOV EAX,dword ptr [EBP + -0xc]
        MOV EBX,dword ptr [EBP + -0x8]
        LEA EDI,[EAX + -0x1]
    output_006ccc6d:
        MOV AX,word ptr [EBX]
        INC EBX
        PUSH EAX
        LEA EAX,[EBP + -0x38]
        PUSH EAX
        INC EBX
        CALL crt_wide_character_006d7144
        POP ECX
        TEST EAX,EAX
        POP ECX
        JLE output_006cccb4
        LEA ECX,[EBP + -0x14]
        PUSH ECX
        PUSH dword ptr [EBP + 0x8]
        PUSH EAX
        LEA EAX,[EBP + -0x38]
        PUSH EAX
        CALL crt_output_span_006ccd6b
        ADD ESP,0x10
        MOV EAX,EDI
        DEC EDI
        TEST EAX,EAX
        JNZ output_006ccc6d
        JMP output_006cccb4
    output_006ccc9f:
        LEA EAX,[EBP + -0x14]
        PUSH EAX
        PUSH dword ptr [EBP + 0x8]
        PUSH dword ptr [EBP + -0xc]
        PUSH dword ptr [EBP + -0x8]
        CALL crt_output_span_006ccd6b
        ADD ESP,0x10
    output_006cccb4:
        TEST byte ptr [EBP + -0x4],0x4
        JZ output_006ccccc
        LEA EAX,[EBP + -0x14]
        PUSH EAX
        PUSH dword ptr [EBP + 0x8]
        PUSH ESI
        PUSH 0x20
        CALL crt_output_repeated_006ccd3a
        ADD ESP,0x10
    output_006ccccc:
        MOV EDI,dword ptr [EBP + 0xc]
        MOV BL,byte ptr [EDI]
        INC EDI
        TEST BL,BL
        MOV dword ptr [EBP + 0xc],EDI
        JNZ output_006cc5f0
    output_006cccdd:
        MOV EAX,dword ptr [EBP + -0x14]
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
