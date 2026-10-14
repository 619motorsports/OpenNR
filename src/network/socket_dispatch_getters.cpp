#include "socket_factory.h"
#include "physics/track_coordinates.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr::physics::track_five_006ea514;

__declspec(naked) float __cdecl socket_parameter_005c53f0() {
    __asm {
        fld dword ptr [track_five_006ea514]
        ret
    }
}

__declspec(naked) float __cdecl socket_parameter_005c5400() {
    __asm {
        fld dword ptr [track_five_006ea514]
        ret
    }
}

__declspec(naked) std::int32_t __cdecl socket_state_005c5450(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov ecx, dword ptr [eax + 0x8]
        mov eax, dword ptr [ecx]
        ret
    }
}

__declspec(naked) std::uint32_t __cdecl socket_send_capacity_005c5460(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov ecx, dword ptr [eax + 0x8]
        mov eax, dword ptr [ecx + 0xa8]
        and eax, 0xffff
        ret
    }
}

__declspec(naked) std::uint32_t __cdecl socket_receive_size_005c5480(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov ecx, dword ptr [eax + 0x8]
        xor eax, eax
        mov ax, word ptr [ecx + 0xaa]
        ret
    }
}

__declspec(naked) std::int32_t __cdecl socket_send_interval_005c54a0(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov ecx, dword ptr [eax + 0x8]
        mov al, byte ptr [ecx + 0xa5]
        and eax, 0xf
        ret
    }
}

__declspec(naked) std::int32_t __cdecl socket_receive_interval_005c54c0(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        xor edx, edx
        mov ecx, dword ptr [eax + 0x8]
        mov dx, word ptr [ecx + 0xa4]
        mov eax, edx
        shr eax, 0xc
        ret
    }
}

__declspec(naked) std::uint8_t* __cdecl socket_send_buffer_005c55a0(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov eax, dword ptr [eax + 0x8]
        add eax, 0x127
        ret
    }
}

__declspec(naked) std::uint8_t* __cdecl socket_receive_buffer_005c55b0(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov eax, dword ptr [eax + 0x8]
        add eax, 0x127
        ret
    }
}

__declspec(naked) bool __cdecl socket_ready_005c5750(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov ecx, dword ptr [eax + 0x8]
        mov eax, dword ptr [ecx + 0xb4]
        test eax, eax
        setle al
        ret
    }
}

}

