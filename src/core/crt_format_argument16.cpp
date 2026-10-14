#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) std::uint16_t __cdecl crt_format_argument16_006ccdc0(const void**) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        ADD dword ptr [EAX],0x4
        MOV EAX,dword ptr [EAX]
        MOV AX,word ptr [EAX + -0x4]
        RET
    }
}

}
