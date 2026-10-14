#include "platform_lifecycle.h"

namespace nr2003::core {

// NR2003.exe 005D03F0..005D040C.
__declspec(naked) void __cdecl begin_005d03f0(std::int32_t) {
    __asm {
        cmp dword ptr [esp + 4], 1
        sete al
        push eax
        call platform_option_005d1ba0
        add esp, 4
        mov byte ptr platform_active_00f5d4f0, 1
        jmp platform_initialize_005d0950
    }
}

}
