#include "crt_float_entries.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_float_convert_006cc019(const double*, char*, std::int32_t, std::int32_t, std::int32_t) {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            CMP dword ptr [EBP + 0x10],0x65
            JZ loc_006cc054
            CMP dword ptr [EBP + 0x10],0x45
            JZ loc_006cc054
            CMP dword ptr [EBP + 0x10],0x66
            JNZ loc_006cc041
            PUSH dword ptr [EBP + 0x14]
            PUSH dword ptr [EBP + 0xc]
            PUSH dword ptr [EBP + 0x8]
            CALL crt_float_fixed_006cbe8a
            ADD ESP,0xc
            POP EBP
            RET
        loc_006cc041:
            PUSH dword ptr [EBP + 0x18]
            PUSH dword ptr [EBP + 0x14]
            PUSH dword ptr [EBP + 0xc]
            PUSH dword ptr [EBP + 0x8]
            CALL crt_float_general_006cbf86
            JMP loc_006cc065
        loc_006cc054:
            PUSH dword ptr [EBP + 0x18]
            PUSH dword ptr [EBP + 0x14]
            PUSH dword ptr [EBP + 0xc]
            PUSH dword ptr [EBP + 0x8]
            CALL crt_float_exponential_006cbd67
        loc_006cc065:
            ADD ESP,0x10
            POP EBP
            RET
    }
}

}

