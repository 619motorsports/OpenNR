#include "socket_pool.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) SocketObject* __cdecl acquire_socket_object_005c6ca0() {
    __asm {
        xor eax, eax
        mov ecx, offset socket_data_storage_00f48eb8 + 0xF4
    pool_5c6ca7:
        cmp byte ptr [ecx], 0x0
        je pool_5c6cbe
        add ecx, 0x42f
        inc eax
        cmp ecx, offset socket_data_storage_00f48eb8 + 0xB0AA
        jl pool_5c6ca7
        xor eax, eax
        ret
    pool_5c6cbe:
        lea edx, [eax + 4*eax]
        lea ecx, [eax + 2*eax]
        shl ecx, 0x2
        lea edx, [edx + 8*edx]
        add edx, edx
        sub edx, eax
        lea eax, [eax + 4*edx]
        lea eax, [eax + 2*eax + socket_data_storage_00f48eb8]
        mov dword ptr [ecx + socket_object_storage_00f540c8 + 0x8], eax
        lea eax, [ecx + socket_object_storage_00f540c8]
        ret
    }
}

}
