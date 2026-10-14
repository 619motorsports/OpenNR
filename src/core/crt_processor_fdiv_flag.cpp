#include "crt_math_startup.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_processor_fdiv_flag_006cbc40() {
    __asm {
            PUSH offset crt_kernel32_name_006ffdcc
            CALL dword ptr [GetModuleHandleA]
            TEST EAX,EAX
            JZ loc_006cbc64
            PUSH offset crt_processor_feature_name_006ffdb0
            PUSH EAX
            CALL dword ptr [GetProcAddress]
            TEST EAX,EAX
            JZ loc_006cbc64
            PUSH 0x0
            CALL EAX
            RET
        loc_006cbc64:
            JMP crt_fdiv_probe_006cbc02
    }
}

}

