#include "crt_float_entries.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_float_output_006cbcc3(char*) {
    __asm {
            MOV EAX,dword ptr [ESP + 0x4]
            MOV DL,byte ptr [crt_decimal_point_0075d460]
            MOV CL,byte ptr [EAX]
            TEST CL,CL
            JZ loc_006cbcdf
        loc_006cbcd3:
            CMP CL,DL
            JZ loc_006cbcdf
            MOV CL,byte ptr [EAX + 0x1]
            INC EAX
            TEST CL,CL
            JNZ loc_006cbcd3
        loc_006cbcdf:
            MOV CL,byte ptr [EAX]
            INC EAX
            TEST CL,CL
            JZ loc_006cbd10
        loc_006cbce6:
            MOV CL,byte ptr [EAX]
            TEST CL,CL
            JZ loc_006cbcf9
            CMP CL,0x65
            JZ loc_006cbcf9
            CMP CL,0x45
            JZ loc_006cbcf9
            INC EAX
            JMP loc_006cbce6
        loc_006cbcf9:
            MOV ECX,EAX
        loc_006cbcfb:
            DEC EAX
            CMP byte ptr [EAX],0x30
            JZ loc_006cbcfb
            CMP byte ptr [EAX],DL
            JNZ loc_006cbd06
            DEC EAX
        loc_006cbd06:
            MOV DL,byte ptr [ECX]
            INC EAX
            INC ECX
            TEST DL,DL
            MOV byte ptr [EAX],DL
            JNZ loc_006cbd06
        loc_006cbd10:
            RET
    }
}

}

