#include "socket_pool.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) bool __cdecl active_state1_socket_005c6cf0() {
    __asm {
        mov ecx, offset socket_data_storage_00f48eb8 + 0xF5
        mov eax, 0x1
    pool_5c6cfa:
        mov dl, byte ptr [ecx - 0x1]
        test dl, dl
        je pool_5c6d0e
        cmp byte ptr [ecx], 0x0
        je pool_5c6d0e
        cmp dword ptr [ecx - 0xf5], eax
        je pool_5c6d1e
    pool_5c6d0e:
        add ecx, 0x42f
        cmp ecx, offset socket_data_storage_00f48eb8 + 0xB0AB
        jl pool_5c6cfa
        xor al, al
    pool_5c6d1e:
        ret
    }
}

__declspec(naked) bool __cdecl active_socket_object_005c6d20() {
    __asm {
        mov eax, offset socket_data_storage_00f48eb8 + 0xF4
    pool_5c6d25:
        cmp byte ptr [eax], 0x0
        jne pool_5c6d39
        add eax, 0x42f
        cmp eax, offset socket_data_storage_00f48eb8 + 0xB0AA
        jl pool_5c6d25
        xor al, al
        ret
    pool_5c6d39:
        mov al, 0x1
        ret
    }
}

}
