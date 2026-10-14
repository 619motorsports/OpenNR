#include "socket_ticks.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) void __cdecl socket_second_tick_005c6340(SocketObject*) {
    __asm {
        push esi
        push edi
        mov edi, dword ptr [esp + 0xc]
        mov esi, dword ptr [edi + 0x8]
        mov al, byte ptr [esi + 0xf5]
        test al, al
        je tick_5c638a
        call interrupt_count_005f7cd0
        cmp dword ptr [socket_last_interrupt_00753198], eax
        je tick_5c638a
        call active_state1_socket_005c6cf0
        test al, al
        jne tick_5c6380
        call poll_socket_handshake_005c6f30
        test al, al
        je tick_5c6380
    tick_5c6372:
        call queue_socket_handshake_005c7330
        call poll_socket_handshake_005c6f30
        test al, al
        jne tick_5c6372
    tick_5c6380:
        call interrupt_count_005f7cd0
        mov dword ptr [socket_last_interrupt_00753198], eax
    tick_5c638a:
        mov eax, dword ptr [esi]
        dec eax
        jne tick_5c6398
        push edi
        call socket_receive_phase_005c63a0
        add esp, 0x4
    tick_5c6398:
        pop edi
        pop esi
        ret
    }
}

}

