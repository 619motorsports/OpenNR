#include "socket_pool.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) void __cdecl release_socket_object_005c53b0(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        push esi
        mov esi, dword ptr [eax + 0x8]
        mov byte ptr [esi + 0xf4], 0x0
        call active_socket_object_005c6d20
        test al, al
        jne pool_5c53dd
        call socket_list_open_005c6ec0
        test al, al
        je pool_5c53dd
        add esi, 0x10
        push esi
        call close_socket_list_005c6ed0
        add esp, 0x4
    pool_5c53dd:
        pop esi
        ret
    }
}

}
