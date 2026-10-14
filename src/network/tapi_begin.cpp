#include "tapi_lifecycle.h"
#include "core/application.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

using namespace nr2003::network;

__declspec(naked) void __cdecl begin_005c8730(const char*) {
    __asm {
        mov al, byte ptr tapi_disabled_00f575ac
        test al, al
        jne tapi_5c8763
        mov eax, dword ptr [esp + 0x4]
        push offset tapi_device_count_00f575a0
        push eax
        push offset tapi_callback_005c95e0
        call application_instance_005f50c0
        push eax
        push offset tapi_application_00f5759c
        call tapi_initialize_006c0fd2
        test eax, eax
        sete cl
        mov byte ptr tapi_initialized_00f57599, cl
    tapi_5c8763:
        ret
    }
}

}
