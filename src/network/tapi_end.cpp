#include "tapi_lifecycle.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

using namespace nr2003::network;

__declspec(naked) void __cdecl end_005c8770() {
    __asm {
        mov al, byte ptr tapi_disabled_00f575ac
        test al, al
        jne tapi_5c87a2
        cmp byte ptr tapi_initialized_00f57599, 0x1
        jne tapi_5c87a2
        mov eax, dword ptr tapi_application_00f5759c
        test eax, eax
        je tapi_5c879b
        push eax
        call tapi_shutdown_006c2325
        mov dword ptr tapi_application_00f5759c, 0x0
    tapi_5c879b:
        mov byte ptr tapi_initialized_00f57599, 0x0
    tapi_5c87a2:
        ret
    }
}

}
