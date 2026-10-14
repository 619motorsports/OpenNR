#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) std::uint64_t __cdecl crt_format_argument64_006ccdb0(const void**) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        ADD dword ptr [EAX],0x8
        MOV ECX,dword ptr [EAX]
        MOV EAX,dword ptr [ECX + -0x8]
        MOV EDX,dword ptr [ECX + -0x4]
        RET
    }
}

}
