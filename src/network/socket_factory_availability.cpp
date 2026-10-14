#include "socket_factory.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) int __cdecl ipv4_available_005c7d30() {
    __asm {
        mov al, byte ptr [network_started_00f542cc]
        test al, al
        je factory_5c7d51
        mov al, byte ptr [ipv4_ready_00f542cd]
        test al, al
        je factory_5c7d51
        mov eax, dword ptr [ipv4_count_00f542d0]
        test eax, eax
        jle factory_5c7d51
        mov eax, 0x1
        ret
    factory_5c7d51:
        xor eax, eax
        ret
    }
}

__declspec(naked) int __cdecl ipx_available_005c7e70() {
    __asm {
        mov al, byte ptr [network_started_00f542cc]
        test al, al
        je factory_5c7e91
        mov al, byte ptr [ipx_ready_00f542d4]
        test al, al
        je factory_5c7e91
        mov eax, dword ptr [ipx_count_00f542d8]
        test eax, eax
        jle factory_5c7e91
        mov eax, 0x1
        ret
    factory_5c7e91:
        xor eax, eax
        ret
    }
}

}
