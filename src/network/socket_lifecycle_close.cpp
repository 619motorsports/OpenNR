#include "socket_lifecycle.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) void __cdecl close_socket_object_005c5680(SocketObject*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        mov eax, dword ptr [esi + 0x8]
        mov eax, dword ptr [eax + 0x8]
        cmp eax, -0x1
        je socklife_5c56e3
        push eax
        call close_native_socket_006c3776
        cmp eax, -0x1
        je socklife_5c569f
        push 0x0
        jmp socklife_5c56a1
    socklife_5c569f:
        push 0x4
    socklife_5c56a1:
        push esi
        call set_socket_state_005c6b70
        mov eax, dword ptr [esi + 0x8]
        add esp, 0x8
        mov dword ptr [eax + 0x8], 0xffffffff
        mov dword ptr [eax + 0xe8], 0xffffffff
        mov cl, byte ptr [eax + 0xf5]
        test cl, cl
        je socklife_5c56d1
        mov al, byte ptr [connection_log_flag_00f45ed9]
        test al, al
        je socklife_5c56ee
    socklife_5c56d1:
        push 0x0
        push 0x40a
        push esi
        call report_socket_005c2ff0
        add esp, 0xc
        pop esi
        ret
    socklife_5c56e3:
        push 0x0
        push esi
        call set_socket_state_005c6b70
        add esp, 0x8
    socklife_5c56ee:
        pop esi
        ret
    }
}

__declspec(naked) void __cdecl force_close_socket_005c56f0(SocketObject*) {
    __asm {
        push esi
        push edi
        mov edi, dword ptr [esp + 0xc]
        mov esi, dword ptr [edi + 0x8]
        mov eax, dword ptr [esi + 0x8]
        cmp eax, -0x1
        je socklife_5c573b
        push eax
        call close_native_socket_006c3776
        mov dword ptr [esi + 0x8], 0xffffffff
        mov dword ptr [esi + 0xe8], 0xffffffff
        mov al, byte ptr [esi + 0xf5]
        test al, al
        je socklife_5c572b
        mov al, byte ptr [connection_log_flag_00f45ed9]
        test al, al
        je socklife_5c573b
    socklife_5c572b:
        push 0x0
        push 0x40a
        push edi
        call report_socket_005c2ff0
        add esp, 0xc
    socklife_5c573b:
        push 0x0
        push edi
        call set_socket_state_005c6b70
        add esp, 0x8
        pop edi
        pop esi
        ret
    }
}

}

