#include "socket_handshake.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) bool __cdecl socket_address_exists_005c7050(const sockaddr*, std::uint32_t) {
    __asm {
        mov edx, dword ptr [esp + 0x8]
        push ebx
        mov ebx, dword ptr [esp + 0x8]
        push ebp
        push esi
        push edi
        mov eax, offset socket_data_storage_00f48eb8
    handshake_5c7061:
        mov cl, byte ptr [eax + 0xf4]
        test cl, cl
        je handshake_5c7095
        mov cl, byte ptr [eax + 0xf5]
        test cl, cl
        je handshake_5c7095
        mov ecx, dword ptr [eax]
        cmp ecx, 0x1
        jg handshake_5c7085
        jne handshake_5c7095
        mov ecx, dword ptr [eax + 0x4]
        test ecx, ecx
        jle handshake_5c7095
    handshake_5c7085:
        mov ecx, edx
        mov edi, ebx
        lea esi, [eax + 0xc8]
        xor ebp, ebp
        repe cmpsb
        je handshake_5c70a8
    handshake_5c7095:
        add eax, 0x42f
        cmp eax, offset socket_data_storage_00f48eb8 + 0xAFB6
        jl handshake_5c7061
        pop edi
        pop esi
        pop ebp
        xor al, al
        pop ebx
        ret
    handshake_5c70a8:
        pop edi
        pop esi
        pop ebp
        mov al, 0x1
        pop ebx
        ret
    }
}

}

