#include "socket_lifecycle.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) void __cdecl begin_socket_005c55c0(SocketObject*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        push edi
        push 0x1
        push esi
        call set_socket_state_005c6b70
        mov edi, dword ptr [esi + 0x8]
        add esp, 0x8
        mov dword ptr [edi + 0xb4], 0x0
        mov al, byte ptr [edi + 0xf5]
        test al, al
        je socklife_5c564d
        call socket_list_open_005c6ec0
        test al, al
        jne socklife_5c5627
        lea eax, [edi + 0x10]
        push eax
        call open_socket_list_005c6d40
        add esp, 0x4
        test eax, eax
        jne socklife_5c5627
        push 0x40c
        push esi
        call set_socket_error_005c3170
        push 0x4
        push esi
        call set_socket_state_005c6b70
        push 0x0
        push 0x40c
        push esi
        call report_socket_005c2ff0
        add esp, 0x1c
        pop edi
        pop esi
        ret
    socklife_5c5627:
        mov al, byte ptr [connection_log_flag_00f45ed9]
        mov dword ptr [edi + 0xec], 0x0
        test al, al
        je socklife_5c566f
        push 0x0
        push 0x408
        push esi
        call report_socket_005c2ff0
        add esp, 0xc
        pop edi
        pop esi
        ret
    socklife_5c564d:
        push 0x1
        push esi
        mov dword ptr [edi + 0xec], 0x0
        call set_socket_phase_005c6b90
        push 0x0
        push 0x408
        push esi
        call report_socket_005c2ff0
        add esp, 0x14
    socklife_5c566f:
        pop edi
        pop esi
        ret
    }
}

}

