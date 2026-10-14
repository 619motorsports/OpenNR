#include "socket_handshake.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

// Preserve CMP AX's original accumulator-form encoding.
__declspec(naked) int __cdecl advance_socket_handshake_005c70b0(SocketObject*) {
    __asm {
        push ecx
        mov ecx, dword ptr [current_socket_index_00f48b94]
        push ebx
        push ebp
        push esi
        xor edx, edx
        mov eax, offset socket_data_storage_00f48eb8 + 0xE8
        push edi
    handshake_5c70c2:
        mov bl, byte ptr [eax + 0xc]
        test bl, bl
        je handshake_5c70ce
        cmp dword ptr [eax], ecx
        jne handshake_5c70ce
        inc edx
    handshake_5c70ce:
        add eax, 0x42f
        cmp eax, offset socket_data_storage_00f48eb8 + 0xB09E
        jl handshake_5c70c2
        mov ebx, dword ptr [esp + 0x18]
        lea eax, [ecx + 8*ecx]
        mov esi, dword ptr [ebx + 0x8]
        lea edi, [esi + 2*eax]
        mov eax, dword ptr [esi + 2*eax + 0x14]
        cmp edx, eax
        jl handshake_5c70fc
        call queue_socket_handshake_005c7330
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        pop ecx
        ret
    handshake_5c70fc:
        mov ax, word ptr [socket_received_address_00f48b80]
        or ebp, -0x1
        _emit 0x66
        _emit 0x3D
        _emit 0x02
        _emit 0x00
        mov dword ptr [esi + 0x8], ebp
        jne handshake_5c716e
        push 0x11
        push 0x2
        push 0x2
        call create_native_socket_006c378e
        mov dword ptr [esi + 0x8], eax
        mov al, byte ptr [winsock2_00f542e0]
        test al, al
        je handshake_5c7135
        push 0x1
        push 0x3
        push 0x2
        call create_native_socket_006c378e
        mov dword ptr [esi + 0xc], eax
        jmp handshake_5c7138
    handshake_5c7135:
        mov dword ptr [esi + 0xc], ebp
    handshake_5c7138:
        push ebx
        mov word ptr [esi + 0xb8], 0x2
        call socket_port_token_005c6b30
        add esp, 0x4
        push eax
        call network_native_short_006c37ca
        mov word ptr [esi + 0xba], ax
        mov ecx, dword ptr [edi + 0x1c]
        push ecx
        call bind_native_socket_006c37d6
        mov dword ptr [esi + 0xbc], eax
        mov ax, word ptr [socket_received_address_00f48b80]
        jmp handshake_5c71d3
    handshake_5c716e:
        _emit 0x66
        _emit 0x3D
        _emit 0x06
        _emit 0x00
        jne handshake_5c71cd
        push 0x3e8
        push 0x2
        push 0x6
        call create_native_socket_006c378e
        mov dword ptr [esi + 0x8], eax
        mov dword ptr [esi + 0xc], ebp
        mov word ptr [esi + 0xb8], 0x6
        mov edx, dword ptr [edi + 0x1c]
        add edi, 0x20
        mov dword ptr [esi + 0xba], edx
        lea eax, [esi + 0xbe]
        push ebx
        mov ecx, dword ptr [edi]
        mov dword ptr [eax], ecx
        mov dx, word ptr [edi + 0x4]
        mov word ptr [eax + 0x4], dx
        call socket_port_token_005c6b30
        add esp, 0x4
        push eax
        call network_native_short_006c37ca
        mov word ptr [esi + 0xc4], ax
        mov ax, word ptr [socket_received_address_00f48b80]
        jmp handshake_5c71d3
    handshake_5c71cd:
        mov dword ptr [esi + 0x8], ebp
        mov dword ptr [esi + 0xc], ebp
    handshake_5c71d3:
        mov ebx, dword ptr [ebx + 0x8]
        cmp dword ptr [ebx + 0x8], ebp
        je handshake_5c7327
        _emit 0x66
        _emit 0x3D
        _emit 0x02
        _emit 0x00
        jne handshake_5c71f8
        mov cl, byte ptr [winsock2_00f542e0]
        test cl, cl
        je handshake_5c71f8
        cmp dword ptr [ebx + 0xc], ebp
        je handshake_5c7327
    handshake_5c71f8:
        _emit 0x66
        _emit 0x3D
        _emit 0x06
        _emit 0x00
        mov dword ptr [esp + 0x18], 0x1
        je handshake_5c724d
        mov ecx, dword ptr [ebx + 0x8]
        lea eax, [esp + 0x18]
        push 0x4
        push eax
        push 0x10
        push 0xffff
        push ecx
        call set_native_socket_option_006c3788
        test eax, eax
        jne handshake_5c730b
        mov al, byte ptr [winsock2_00f542e0]
        test al, al
        je handshake_5c724d
        mov eax, dword ptr [ebx + 0xc]
        lea edx, [esp + 0x18]
        push 0x4
        push edx
        push 0x10
        push 0xffff
        push eax
        call set_native_socket_option_006c3788
        test eax, eax
        jne handshake_5c730b
    handshake_5c724d:
        mov ecx, dword ptr [ebx + 0x8]
        lea esi, [ebx + 0xb8]
        push 0x10
        push esi
        push ecx
        call get_native_socket_option_006c3782
        test eax, eax
        jne handshake_5c730b
        mov edi, 0x2
        cmp word ptr [socket_received_address_00f48b80], di
        jne handshake_5c728e
        mov al, byte ptr [winsock2_00f542e0]
        test al, al
        je handshake_5c728e
        mov edx, dword ptr [ebx + 0xc]
        push 0x10
        push esi
        push edx
        call get_native_socket_option_006c3782
        test eax, eax
        jne handshake_5c730b
    handshake_5c728e:
        lea eax, [esp + 0x10]
        mov dword ptr [esp + 0x10], 0x1
        mov ecx, dword ptr [ebx + 0x8]
        push eax
        push 0x8004667e
        push ecx
        call ioctl_native_socket_006c377c
        test eax, eax
        jne handshake_5c730b
        cmp word ptr [socket_received_address_00f48b80], di
        jne handshake_5c72d6
        mov al, byte ptr [winsock2_00f542e0]
        test al, al
        je handshake_5c72d6
        mov eax, dword ptr [ebx + 0xc]
        lea edx, [esp + 0x10]
        push edx
        push 0x8004667e
        push eax
        call ioctl_native_socket_006c377c
        test eax, eax
        jne handshake_5c730b
    handshake_5c72d6:
        mov ecx, dword ptr [socket_received_address_size_00f48b90]
        mov esi, offset socket_received_address_00f48b80
        mov edx, ecx
        lea edi, [ebx + 0xc8]
        shr ecx, 0x2
        rep movsd
        mov eax, dword ptr [current_socket_index_00f48b94]
        mov ecx, edx
        and ecx, 0x3
        rep movsb
        pop edi
        pop esi
        mov dword ptr [ebx + 0xe8], eax
        pop ebp
        mov eax, 0x1
        pop ebx
        pop ecx
        ret
    handshake_5c730b:
        mov ecx, dword ptr [ebx + 0x8]
        push ecx
        call close_native_socket_006c3776
        mov dword ptr [ebx + 0x8], ebp
        mov eax, dword ptr [ebx + 0xc]
        cmp eax, ebp
        je handshake_5c7327
        push eax
        call close_native_socket_006c3776
        mov dword ptr [ebx + 0xc], ebp
    handshake_5c7327:
        pop edi
        pop esi
        pop ebp
        xor eax, eax
        pop ebx
        pop ecx
        ret
    }
}

}

