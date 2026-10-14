#include "socket_factory.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) void __cdecl write_socket_header_005c54e0(SocketObject*, std::uint8_t*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov edx, dword ptr [esp + 0x8]
        mov ecx, dword ptr [eax + 0x8]
        add ecx, 0xa4
        mov eax, dword ptr [ecx]
        mov dword ptr [edx], eax
        mov eax, dword ptr [ecx + 0x4]
        mov dword ptr [edx + 0x4], eax
        mov eax, dword ptr [ecx + 0x8]
        mov dword ptr [edx + 0x8], eax
        mov ecx, dword ptr [ecx + 0xc]
        mov dword ptr [edx + 0xc], ecx
        ret
    }
}

__declspec(naked) void __cdecl read_socket_header_005c5510(SocketObject*, std::uint8_t*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        push esi
        push edi
        mov edi, dword ptr [esp + 0x10]
        mov eax, dword ptr [eax + 0x8]
        mov cx, word ptr [edi + 0x2]
        mov dl, cl
        shr dl, 0x4
        mov esi, edx
        mov dl, byte ptr [eax + 0xa5]
        and dl, 0xf
        and esi, 0xf
        movzx dx, dl
        cmp si, dx
        je leaf_5c556a
        mov dl, byte ptr [eax + 0xa7]
        and dl, 0xf
        movzx dx, dl
        cmp si, dx
        jb leaf_5c556a
        mov dx, word ptr [eax + 0xa4]
        shl ecx, 0x4
        xor ecx, edx
        and ecx, 0xf00
        xor ecx, edx
        mov word ptr [eax + 0xa4], cx
    leaf_5c556a:
        mov dx, word ptr [edi + 0xa]
        mov esi, dword ptr [eax + 0xa8]
        mov ecx, edx
        and esi, 0xffff
        and ecx, 0xffff
        cmp ecx, esi
        je leaf_5c559d
        mov esi, dword ptr [eax + 0xb0]
        and esi, 0xffff
        cmp ecx, esi
        ja leaf_5c559d
        mov word ptr [eax + 0xa8], dx
    leaf_5c559d:
        pop edi
        pop esi
        ret
    }
}

}

