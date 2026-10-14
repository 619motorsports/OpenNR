#include "crt_float_entries.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_scan_float_006d6f5c(float*, const char*) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            SUB ESP,0xc
            XOR EAX,EAX
            PUSH EAX
            PUSH EAX
            PUSH EAX
            PUSH EAX
            PUSH dword ptr [EBP + 0xc]
            LEA EAX,[EBP + 0xc]
            PUSH EAX
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            CALL crt_scan_extended_006d86e7
            PUSH dword ptr [EBP + 0x8]
            LEA EAX,[EBP + -0xc]
            PUSH EAX
            CALL crt_extended_to_float_006d6e71
            ADD ESP,0x24
            LEAVE
            RET
    }
}

}

