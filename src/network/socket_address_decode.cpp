#include "socket_address.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) void __cdecl decode_socket_address_005c84b0(std::uint8_t*, const sockaddr*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0xc]
        test esi, esi
        je address_5c8520
        mov ax, word ptr [esi]
        _emit 0x66
        _emit 0x3D
        _emit 0x02
        _emit 0x00
        jne address_5c84ea
        mov ax, word ptr [esi + 0x2]
        push edi
        push eax
        call host_native_short_006c37be
        mov edi, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esi + 0x4]
        push ecx
        mov word ptr [edi + 0xe], ax
        mov dword ptr [edi], 0x0
        call host_native_long_006c37c4
        mov dword ptr [edi + 0x4], eax
        pop edi
        pop esi
        ret
    address_5c84ea:
        _emit 0x66
        _emit 0x3D
        _emit 0x06
        _emit 0x00
        jne address_5c8520
        mov dx, word ptr [esi + 0xc]
        push edx
        call host_native_short_006c37be
        mov ecx, dword ptr [esp + 0x8]
        add esi, 0x6
        mov word ptr [ecx + 0xe], ax
        mov eax, dword ptr [esi - 0x4]
        mov edx, dword ptr [esi]
        mov dword ptr [ecx], 0x1
        mov dword ptr [ecx + 0x4], eax
        add ecx, 0x8
        mov ax, word ptr [esi + 0x4]
        mov dword ptr [ecx], edx
        mov word ptr [ecx + 0x4], ax
    address_5c8520:
        pop esi
        ret
    }
}

}
