#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_descriptor_is_tty_006d711b(std::int32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        CMP EAX,dword ptr [crt_descriptor_count_00faec80]
        JC output_006d712a
        XOR EAX,EAX
        RET
    output_006d712a:
        MOV ECX,EAX
        AND EAX,0x1f
        SAR ECX,0x5
        LEA EAX,[EAX + EAX*8]
        MOV ECX,dword ptr [ECX*4 + crt_descriptor_blocks_00faeb80]
        MOV AL,byte ptr [ECX + EAX*4 + 0x4]
        AND EAX,0x40
        RET
    }
}

}
