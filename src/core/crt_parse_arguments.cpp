#include "crt_arguments.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_parse_arguments_006d08ba(const char*, char**, char*, std::int32_t*, std::int32_t*) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            MOV ECX,dword ptr [EBP + 0x18]
            MOV EAX,dword ptr [EBP + 0x14]
            PUSH EBX
            PUSH ESI
            AND dword ptr [ECX],0x0
            MOV ESI,dword ptr [EBP + 0x10]
            PUSH EDI
            MOV EDI,dword ptr [EBP + 0xc]
            MOV dword ptr [EAX],0x1
            MOV EAX,dword ptr [EBP + 0x8]
            TEST EDI,EDI
            JZ loc_006d08e4
            MOV dword ptr [EDI],ESI
            ADD EDI,0x4
            MOV dword ptr [EBP + 0xc],EDI
        loc_006d08e4:
            CMP byte ptr [EAX],0x22
            JNZ loc_006d092d
        loc_006d08e9:
            MOV DL,byte ptr [EAX + 0x1]
            INC EAX
            CMP DL,0x22
            JZ loc_006d091b
            TEST DL,DL
            JZ loc_006d091b
            MOVZX EDX,DL
            TEST byte ptr [EDX + crt_multibyte_type_00faea40 + 1],0x4
            JZ loc_006d090e
            INC dword ptr [ECX]
            TEST ESI,ESI
            JZ loc_006d090e
            MOV DL,byte ptr [EAX]
            MOV byte ptr [ESI],DL
            INC ESI
            INC EAX
        loc_006d090e:
            INC dword ptr [ECX]
            TEST ESI,ESI
            JZ loc_006d08e9
            MOV DL,byte ptr [EAX]
            MOV byte ptr [ESI],DL
            INC ESI
            JMP loc_006d08e9
        loc_006d091b:
            INC dword ptr [ECX]
            TEST ESI,ESI
            JZ loc_006d0925
            AND byte ptr [ESI],0x0
            INC ESI
        loc_006d0925:
            CMP byte ptr [EAX],0x22
            JNZ loc_006d0970
            INC EAX
            JMP loc_006d0970
        loc_006d092d:
            INC dword ptr [ECX]
            TEST ESI,ESI
            JZ loc_006d0938
            MOV DL,byte ptr [EAX]
            MOV byte ptr [ESI],DL
            INC ESI
        loc_006d0938:
            MOV DL,byte ptr [EAX]
            INC EAX
            MOVZX EBX,DL
            TEST byte ptr [EBX + crt_multibyte_type_00faea40 + 1],0x4
            JZ loc_006d0953
            INC dword ptr [ECX]
            TEST ESI,ESI
            JZ loc_006d0952
            MOV BL,byte ptr [EAX]
            MOV byte ptr [ESI],BL
            INC ESI
        loc_006d0952:
            INC EAX
        loc_006d0953:
            CMP DL,0x20
            JZ loc_006d0961
            TEST DL,DL
            JZ loc_006d0965
            CMP DL,0x9
            JNZ loc_006d092d
        loc_006d0961:
            TEST DL,DL
            JNZ loc_006d0968
        loc_006d0965:
            DEC EAX
            JMP loc_006d0970
        loc_006d0968:
            TEST ESI,ESI
            JZ loc_006d0970
            AND byte ptr [ESI + -0x1],0x0
        loc_006d0970:
            AND dword ptr [EBP + 0x18],0x0
        loc_006d0974:
            CMP byte ptr [EAX],0x0
            JZ loc_006d0a5d
        loc_006d097d:
            MOV DL,byte ptr [EAX]
            CMP DL,0x20
            JZ loc_006d0989
            CMP DL,0x9
            JNZ loc_006d098c
        loc_006d0989:
            INC EAX
            JMP loc_006d097d
        loc_006d098c:
            CMP byte ptr [EAX],0x0
            JZ loc_006d0a5d
            TEST EDI,EDI
            JZ loc_006d09a1
            MOV dword ptr [EDI],ESI
            ADD EDI,0x4
            MOV dword ptr [EBP + 0xc],EDI
        loc_006d09a1:
            MOV EDX,dword ptr [EBP + 0x14]
            INC dword ptr [EDX]
        loc_006d09a6:
            MOV dword ptr [EBP + 0x8],0x1
            XOR EBX,EBX
        loc_006d09af:
            CMP byte ptr [EAX],0x5c
            JNZ loc_006d09b8
            INC EAX
            INC EBX
            JMP loc_006d09af
        loc_006d09b8:
            CMP byte ptr [EAX],0x22
            JNZ loc_006d09e9
            TEST BL,0x1
            JNZ loc_006d09e7
            XOR EDI,EDI
            CMP dword ptr [EBP + 0x18],EDI
            JZ loc_006d09d6
            CMP byte ptr [EAX + 0x1],0x22
            LEA EDX,[EAX + 0x1]
            JNZ loc_006d09d6
            MOV EAX,EDX
            JMP loc_006d09d9
        loc_006d09d6:
            MOV dword ptr [EBP + 0x8],EDI
        loc_006d09d9:
            MOV EDI,dword ptr [EBP + 0xc]
            XOR EDX,EDX
            CMP dword ptr [EBP + 0x18],EDX
            SETZ DL
            MOV dword ptr [EBP + 0x18],EDX
        loc_006d09e7:
            SHR EBX,0x1
        loc_006d09e9:
            MOV EDX,EBX
            DEC EBX
            TEST EDX,EDX
            JZ loc_006d09fe
            INC EBX
        loc_006d09f1:
            TEST ESI,ESI
            JZ loc_006d09f9
            MOV byte ptr [ESI],0x5c
            INC ESI
        loc_006d09f9:
            INC dword ptr [ECX]
            DEC EBX
            JNZ loc_006d09f1
        loc_006d09fe:
            MOV DL,byte ptr [EAX]
            TEST DL,DL
            JZ loc_006d0a4e
            CMP dword ptr [EBP + 0x18],0x0
            JNZ loc_006d0a14
            CMP DL,0x20
            JZ loc_006d0a4e
            CMP DL,0x9
            JZ loc_006d0a4e
        loc_006d0a14:
            CMP dword ptr [EBP + 0x8],0x0
            JZ loc_006d0a48
            TEST ESI,ESI
            JZ loc_006d0a37
            MOVZX EBX,DL
            TEST byte ptr [EBX + crt_multibyte_type_00faea40 + 1],0x4
            JZ loc_006d0a30
            MOV byte ptr [ESI],DL
            INC ESI
            INC EAX
            INC dword ptr [ECX]
        loc_006d0a30:
            MOV DL,byte ptr [EAX]
            MOV byte ptr [ESI],DL
            INC ESI
            JMP loc_006d0a46
        loc_006d0a37:
            MOVZX EDX,DL
            TEST byte ptr [EDX + crt_multibyte_type_00faea40 + 1],0x4
            JZ loc_006d0a46
            INC EAX
            INC dword ptr [ECX]
        loc_006d0a46:
            INC dword ptr [ECX]
        loc_006d0a48:
            INC EAX
            JMP loc_006d09a6
        loc_006d0a4e:
            TEST ESI,ESI
            JZ loc_006d0a56
            AND byte ptr [ESI],0x0
            INC ESI
        loc_006d0a56:
            INC dword ptr [ECX]
            JMP loc_006d0974
        loc_006d0a5d:
            TEST EDI,EDI
            JZ loc_006d0a64
            AND dword ptr [EDI],0x0
        loc_006d0a64:
            MOV EAX,dword ptr [EBP + 0x14]
            POP EDI
            POP ESI
            POP EBX
            INC dword ptr [EAX]
            POP EBP
            RET
    }
}

}

