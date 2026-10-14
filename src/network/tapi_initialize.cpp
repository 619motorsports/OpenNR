#include "tapi_loader.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) std::int32_t __stdcall tapi_initialize_006c0fd2(
    std::uint32_t*, HINSTANCE, TapiCallback, const char*, std::uint32_t*) {
    __asm {
        push ebp
        mov ebp, esp
        cmp dword ptr tapi_initialize_api_00f9db9c, 0x0
        jne tapi_6c0ffa
        push offset tapi_initialize_api_00f9db9c
        push offset tapi_initialize_name_006fef88
        call load_tapi_function_006bf2e8
        test eax, eax
        je tapi_6c0ffa
        or dword ptr tapi_initialize_api_00f9db9c, -0x1
        jmp tapi_6c101c
    tapi_6c0ffa:
        mov eax, dword ptr tapi_initialize_api_00f9db9c
        cmp eax, -0x1
        jne tapi_6c100b
        mov eax, 0x80000049
        jmp tapi_6c101c
    tapi_6c100b:
        push dword ptr [ebp + 0x18]
        push dword ptr [ebp + 0x14]
        push dword ptr [ebp + 0x10]
        push dword ptr [ebp + 0xc]
        push dword ptr [ebp + 0x8]
        call eax
    tapi_6c101c:
        pop ebp
        ret 0x14
    }
}

}
