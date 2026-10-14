#include "crt_integer_parse.h"

namespace nr2003::core {

__declspec(naked) std::uint32_t __cdecl crt_strtoul_006c7247(const char*, char**, std::int32_t) {
    __asm {
        push 0x1
        push dword ptr [esp + 0x10]
        push dword ptr [esp + 0x10]
        push dword ptr [esp + 0x10]
        call crt_parse_integer_006c7042
        add esp, 0x10
        ret
    }
}

}
