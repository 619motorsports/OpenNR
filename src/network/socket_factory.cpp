#include "socket_factory.h"
#include "context_protocol.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) int __cdecl create_socket_object_005c51f0(SocketObject**, const SocketAddressList*) {
    __asm {
        push ecx
        mov eax, dword ptr [esp + 0x8]
        push ebp
        push esi
        xor esi, esi
        mov dword ptr [eax], 0x0
        mov eax, dword ptr [esp + 0x14]
        push edi
        mov ebp, dword ptr [eax]
        test ebp, ebp
        jle factory_5c523e
        add eax, 0x8
        mov dword ptr [esp + 0xc], eax
    factory_5c5211:
        mov edi, dword ptr [eax]
        test edi, edi
        jne factory_5c5220
        call ipv4_available_005c7d30
        test al, al
        je factory_5c523e
    factory_5c5220:
        cmp edi, 0x1
        jne factory_5c522e
        call ipx_available_005c7e70
        test al, al
        je factory_5c523e
    factory_5c522e:
        mov eax, dword ptr [esp + 0xc]
        inc esi
        add eax, 0x12
        cmp esi, ebp
        mov dword ptr [esp + 0xc], eax
        jl factory_5c5211
    factory_5c523e:
        cmp esi, ebp
        jne factory_5c53a3
        call acquire_socket_object_005c6ca0
        mov ebp, eax
        test ebp, ebp
        je factory_5c53a3
        mov edi, dword ptr [ebp + 0x8]
        or eax, -0x1
        mov cl, 0x1
        push ebx
        mov dword ptr [edi + 0x8], eax
        mov byte ptr [edi + 0xf4], cl
        lea esi, [edi + 0xa4]
        mov byte ptr [edi + 0xf5], cl
        push 0x11
        mov byte ptr [edi + 0xf6], 0x0
        push esi
        mov dword ptr [ebp], 0x2
        mov dword ptr [ebp + 0x4], offset socket_dispatch_00753118
        mov dword ptr [edi + 0xe8], eax
        call set_packet_count_005c3670
        mov cl, byte ptr [packet_config_0075316c + 0x10]
        mov ax, word ptr [esi]
        xor edx, edx
        add edi, 0x10
        mov dh, cl
        and ecx, 0xf
        xor edx, eax
        push 0x0
        and edx, 0xf00
        push ebp
        xor edx, eax
        mov word ptr [esi], dx
        mov ax, word ptr [edi + 0x96]
        and eax, 0xf2f0
        mov edx, 0x304
        xor eax, ecx
        mov ecx, dword ptr [packet_config_0075316c + 0x18]
        or ah, 0x2
        mov word ptr [edi + 0x96], ax
        mov eax, dword ptr [packet_config_0075316c + 0x14]
        mov word ptr [edi + 0x98], ax
        mov word ptr [edi + 0x9c], ax
        mov eax, ecx
        mov word ptr [edi + 0xa0], dx
        mov bx, word ptr [esi]
        and ecx, 0xf
        shl eax, 0xc
        xor bx, ax
        and ebx, 0xfff
        xor ebx, eax
        mov word ptr [esi], bx
        mov ax, word ptr [edi + 0x96]
        shl ecx, 0x4
        and eax, 0xf0f
        mov esi, dword ptr [esp + 0x2c]
        xor ecx, eax
        mov eax, dword ptr [packet_config_0075316c + 0x1C]
        or ch, 0x20
        mov word ptr [edi + 0x96], cx
        mov word ptr [edi + 0x9a], ax
        mov word ptr [edi + 0x9e], ax
        mov word ptr [edi + 0xa2], dx
        mov ecx, 0x25
        rep movsd
        call set_socket_state_005c6b70
        mov eax, dword ptr [ebp + 0x8]
        xor ecx, ecx
        add esp, 0x10
        lea edx, [eax + 0xb8]
        mov dword ptr [eax + 0xb8], ecx
        mov dword ptr [edx + 0x4], ecx
        mov dword ptr [edx + 0x8], ecx
        mov dword ptr [edx + 0xc], ecx
        lea edx, [eax + 0xc8]
        add eax, 0xd8
        mov dword ptr [edx], ecx
        mov dword ptr [edx + 0x4], ecx
        mov dword ptr [edx + 0x8], ecx
        mov dword ptr [edx + 0xc], ecx
        mov edx, dword ptr [esp + 0x18]
        mov dword ptr [eax], ecx
        mov dword ptr [edx], ebp
        mov dword ptr [eax + 0x4], ecx
        mov dword ptr [eax + 0x8], ecx
        mov dword ptr [eax + 0xc], ecx
        mov eax, 0x1
        pop ebx
        pop edi
        pop esi
        pop ebp
        pop ecx
        ret
    factory_5c53a3:
        pop edi
        pop esi
        xor eax, eax
        pop ebp
        pop ecx
        ret
    }
}

}

