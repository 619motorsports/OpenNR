#include "crt_multibyte.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_multibyte_locale_006d61c8(std::int32_t) {
    __asm {
            MOV EAX,dword ptr [ESP + 0x4]
            SUB EAX,0x3a4
            JZ loc_006d61f5
            SUB EAX,0x4
            JZ loc_006d61ef
            SUB EAX,0xd
            JZ loc_006d61e9
            DEC EAX
            JZ loc_006d61e3
            XOR EAX,EAX
            RET
        loc_006d61e3:
            MOV EAX,0x404
            RET
        loc_006d61e9:
            MOV EAX,0x412
            RET
        loc_006d61ef:
            MOV EAX,0x804
            RET
        loc_006d61f5:
            MOV EAX,0x411
            RET
    }
}

}

