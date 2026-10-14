#include "socket_address.h"
#include "core/series_profiles.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr2003::core::format_006c4f81;

__declspec(naked) void __cdecl format_socket_address_005c8410(char*, const std::uint8_t*) {
    __asm {
        sub esp, 0x30
        push esi
        mov esi, dword ptr [esp + 0x3c]
        test esi, esi
        je address_5c84a1
        mov eax, dword ptr [esi]
        test eax, eax
        jne address_5c8461
        mov ecx, dword ptr [esi + 0x4]
        mov ax, word ptr [esi + 0xe]
        and ecx, 0xff
        push eax
        mov al, byte ptr [esi + 0x6]
        xor edx, edx
        mov dl, byte ptr [esi + 0x5]
        push ecx
        xor ecx, ecx
        and eax, 0xff
        mov cl, byte ptr [esi + 0x7]
        push edx
        mov edx, dword ptr [esp + 0x44]
        push eax
        push ecx
        push offset ipv4_address_format_007538c4
        push edx
        call format_006c4f81
        add esp, 0x1c
        pop esi
        add esp, 0x30
        ret
    address_5c8461:
        cmp eax, 0x1
        jne address_5c84a1
        lea eax, [esi + 0x4]
        lea ecx, [esp + 0x14]
        push eax
        lea edx, [esp + 0x8]
        push ecx
        push edx
        call format_ipx_005c8320
        xor eax, eax
        lea ecx, [esp + 0x20]
        mov ax, word ptr [esi + 0xe]
        lea edx, [esp + 0x10]
        push eax
        mov eax, dword ptr [esp + 0x48]
        push ecx
        push edx
        push offset ipx_address_format_007538d4
        push eax
        call format_006c4f81
        add esp, 0x20
        pop esi
        add esp, 0x30
        ret
    address_5c84a1:
        mov ecx, dword ptr [esp + 0x38]
        pop esi
        mov byte ptr [ecx], 0x0
        add esp, 0x30
        ret
    }
}

}
