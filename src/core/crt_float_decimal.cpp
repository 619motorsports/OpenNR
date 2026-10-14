#include "crt_float_entries.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_float_decimal_006cbc69(char*) {
    __asm {
            PUSH ESI
            MOV ESI,dword ptr [ESP + 0x8]
            MOVSX EAX,byte ptr [ESI]
            PUSH EAX
            CALL lower_char_006c6254
            CMP EAX,0x65
            POP ECX
            JZ loc_006cbca9
        loc_006cbc7d:
            INC ESI
            CMP dword ptr [multibyte_width_0075d45c],0x1
            JLE loc_006cbc96
            MOVSX EAX,byte ptr [ESI]
            PUSH 0x4
            PUSH EAX
            CALL classify_character_006cbb7b
            POP ECX
            POP ECX
            JMP loc_006cbca5
        loc_006cbc96:
            MOVSX EAX,byte ptr [ESI]
            MOV ECX,dword ptr [ctype_table_0075d250]
            MOV AL,byte ptr [ECX + EAX*0x2]
            AND EAX,0x4
        loc_006cbca5:
            TEST EAX,EAX
            JNZ loc_006cbc7d
        loc_006cbca9:
            MOV CL,byte ptr [crt_decimal_point_0075d460]
            MOV AL,byte ptr [ESI]
            MOV byte ptr [ESI],CL
            INC ESI
        loc_006cbcb4:
            MOV CL,byte ptr [ESI]
            MOV byte ptr [ESI],AL
            MOV AL,CL
            MOV CL,byte ptr [ESI]
            INC ESI
            TEST CL,CL
            JNZ loc_006cbcb4
            POP ESI
            RET
    }
}

}

