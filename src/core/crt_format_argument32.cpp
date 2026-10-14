#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_format_argument32_006ccda3(const void**) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        ADD dword ptr [EAX],0x4
        MOV EAX,dword ptr [EAX]
        MOV EAX,dword ptr [EAX + -0x4]
        RET
    }
}

}
