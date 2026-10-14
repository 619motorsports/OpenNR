#include "crt_float_entries.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_scan_double_006d6f01(double*, const char*) {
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
            CALL crt_extended_to_double_006d6e5b
            ADD ESP,0x24
            LEAVE
            RET
    }
}

}

