#include "socket_ticks.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) std::uint32_t __cdecl socket_port_token_005c6b30(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        push esi
        push eax
        call socket_object_index_005c6b50
        add esp, 0x4
        mov esi, eax
        call socket_port_005c7ff0
        lea eax, [esi + eax + 0x2]
        pop esi
        ret
    }
}

__declspec(naked) std::int32_t __cdecl socket_object_index_005c6b50(SocketObject*) {
    __asm {
        mov ecx, dword ptr [esp + 0x4]
        mov eax, 0x2aaaaaab
        sub ecx, offset socket_object_storage_00f540c8
        imul ecx
        mov eax, edx
        sar eax, 1
        mov ecx, eax
        shr ecx, 0x1f
        add eax, ecx
        ret
    }
}

}

