#include "crt_float_backends.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_shift_float_text_006cc06a(char*, std::int32_t) {
    __asm {
            PUSH EDI
            MOV EDI,dword ptr [ESP + 0xc]
            TEST EDI,EDI
            JZ loc_006cc08d
            PUSH ESI
            MOV ESI,dword ptr [ESP + 0xc]
            PUSH ESI
            CALL crt_strlen_006cbb00
            INC EAX
            PUSH EAX
            PUSH ESI
            ADD ESI,EDI
            PUSH ESI
            CALL crt_move_006c5390
            ADD ESP,0x10
            POP ESI
        loc_006cc08d:
            POP EDI
            RET
    }
}

}

