#include "socket_address.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

// Preserve the original CMPSW prefix order and low-byte return.
__declspec(naked) bool __cdecl find_socket_adapter_005c5130(std::int32_t*, const std::uint8_t*) {
    __asm {
        mov ecx, dword ptr [esp + 0x8]
        push ebx
        push ebp
        push esi
        mov eax, dword ptr [ecx]
        push edi
        test eax, eax
        jne address_5c5181
        mov edx, dword ptr [ipv4_count_00f542d0]
        test edx, edx
        jle address_5c5163
        lea esi, [ecx + 0x4]
        mov ecx, offset ipv4_records_00f48490
    address_5c5150:
        mov edi, dword ptr [ecx]
        mov ebx, dword ptr [esi]
        cmp edi, ebx
        je address_5c5174
        inc eax
        add ecx, 0x119
        cmp eax, edx
        jl address_5c5150
    address_5c5163:
        mov ecx, dword ptr [esp + 0x14]
        pop edi
        pop esi
        pop ebp
        mov dword ptr [ecx], 0x0
        xor al, al
        pop ebx
        ret
    address_5c5174:
        mov ecx, dword ptr [esp + 0x14]
        pop edi
        pop esi
        pop ebp
        mov dword ptr [ecx], eax
        mov al, 0x1
        pop ebx
        ret
    address_5c5181:
        cmp eax, 0x1
        jne address_5c5163
        mov ebx, dword ptr [ipx_count_00f542d8]
        xor edx, edx
        test ebx, ebx
        jle address_5c5163
        add ecx, 0x4
        mov eax, offset ipx_records_00f48b98
        mov dword ptr [esp + 0x18], ecx
    address_5c519e:
        mov edi, dword ptr [esp + 0x18]
        mov ecx, 0x5
        mov esi, eax
        xor ebp, ebp
        _emit 0x66
        _emit 0xF3
        _emit 0xA7
        je address_5c51c7
        inc edx
        add eax, 0x12b
        cmp edx, ebx
        jl address_5c519e
        mov ecx, dword ptr [esp + 0x14]
        pop edi
        pop esi
        xor al, al
        mov dword ptr [ecx], ebp
        pop ebp
        pop ebx
        ret
    address_5c51c7:
        mov eax, dword ptr [esp + 0x14]
        pop edi
        pop esi
        pop ebp
        mov dword ptr [eax], edx
        mov al, 0x1
        pop ebx
        ret
    }
}

}
