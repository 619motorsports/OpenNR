#include "crt_multibyte.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_resolve_multibyte_codepage_006d617e(std::int32_t) {
    __asm {
            MOV EAX,dword ptr [ESP + 0x4]
            AND dword ptr [crt_multibyte_default_00f9f550],0x0
            CMP EAX,-0x2
            JNZ loc_006d619e
            MOV dword ptr [crt_multibyte_default_00f9f550],0x1
            JMP dword ptr [GetOEMCP]
        loc_006d619e:
            CMP EAX,-0x3
            JNZ loc_006d61b3
            MOV dword ptr [crt_multibyte_default_00f9f550],0x1
            JMP dword ptr [GetACP]
        loc_006d61b3:
            CMP EAX,-0x4
            JNZ loc_006d61c7
            MOV EAX,[locale_codepage_00f9f3b8]
            MOV dword ptr [crt_multibyte_default_00f9f550],0x1
        loc_006d61c7:
            RET
    }
}

}

