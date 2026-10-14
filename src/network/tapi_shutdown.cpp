#include "tapi_loader.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) std::int32_t __stdcall tapi_shutdown_006c2325(std::uint32_t) {
    __asm {
        cmp dword ptr tapi_shutdown_api_00f9dca4, 0x0
        jne tapi_6c234a
        push offset tapi_shutdown_api_00f9dca4
        push offset tapi_shutdown_name_006ff4a0
        call load_tapi_function_006bf2e8
        test eax, eax
        je tapi_6c234a
        or dword ptr tapi_shutdown_api_00f9dca4, -0x1
        jmp tapi_6c2361
    tapi_6c234a:
        mov eax, dword ptr tapi_shutdown_api_00f9dca4
        cmp eax, -0x1
        jne tapi_6c235b
        mov eax, 0x80000049
        jmp tapi_6c2361
    tapi_6c235b:
        push dword ptr [esp + 0x4]
        call eax
    tapi_6c2361:
        ret 0x4
    }
}

}
