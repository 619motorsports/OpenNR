#include "tapi_loader.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) std::int32_t __stdcall load_tapi_function_006bf2e8(const char*, std::uintptr_t*) {
    __asm {
        mov eax, dword ptr tapi_module_00f9da04
        test eax, eax
        jne tapi_6bf30d
        push offset tapi_module_name_006fe80c
        call dword ptr [LoadLibraryA]
        test eax, eax
        mov dword ptr tapi_module_00f9da04, eax
        jne tapi_6bf30d
        or eax, -0x1
        mov dword ptr tapi_module_00f9da04, eax
    tapi_6bf30d:
        cmp eax, -0x1
        je tapi_6bf32b
        push dword ptr [esp + 0x4]
        push eax
        call dword ptr [GetProcAddress]
        test eax, eax
        mov ecx, dword ptr [esp + 0x8]
        mov dword ptr [ecx], eax
        je tapi_6bf32b
        xor eax, eax
        jmp tapi_6bf330
    tapi_6bf32b:
        mov eax, 0x80000049
    tapi_6bf330:
        ret 0x8
    }
}

}
