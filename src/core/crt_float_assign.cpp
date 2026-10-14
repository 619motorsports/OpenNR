#include "crt_float_entries.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_float_assign_006cbd29(std::int32_t, void*, const char*) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            PUSH ECX
            PUSH ECX
            CMP dword ptr [EBP + 0x8],0x0
            PUSH dword ptr [EBP + 0x10]
            JZ loc_006cbd52
            LEA EAX,[EBP + -0x8]
            PUSH EAX
            CALL crt_scan_double_006d6f01
            MOV EAX,dword ptr [EBP + 0xc]
            POP ECX
            POP ECX
            MOV ECX,dword ptr [EBP + -0x8]
            MOV dword ptr [EAX],ECX
            MOV ECX,dword ptr [EBP + -0x4]
            MOV dword ptr [EAX + 0x4],ECX
            LEAVE
            RET
        loc_006cbd52:
            LEA EAX,[EBP + 0x10]
            PUSH EAX
            CALL crt_scan_float_006d6f5c
            MOV EAX,dword ptr [EBP + 0xc]
            POP ECX
            POP ECX
            MOV ECX,dword ptr [EBP + 0x10]
            MOV dword ptr [EAX],ECX
            LEAVE
            RET
    }
}

}

