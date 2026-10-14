#include "socket_ticks.h"
#include "crc32.h"
#include "core/series_profiles.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr2003::core::format_006c4f81;

__declspec(naked) void __cdecl socket_send_phase_005c61a0(SocketObject*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 0x8]
        push edi
        push esi
        call socket_phase_005c6ba0
        add esp, 0x4
        dec eax
        je tick_5c626e
        dec eax
        jne tick_5c6331
        mov eax, dword ptr [esi + 0x8]
        mov cl, byte ptr [eax + 0xf5]
        test cl, cl
        mov ecx, dword ptr [eax + 0xec]
        je tick_5c6230
        dec ecx
        mov dword ptr [eax + 0xec], ecx
        jns tick_5c6331
        mov eax, dword ptr [esi + 0x4]
        push esi
        call dword ptr [eax + 0x3c]
        add esp, 0x4
        test al, al
        je tick_5c6331
        mov edi, dword ptr [esi + 0x8]
        push offset server_identity_007530dc
        push esi
        add edi, 0x127
        call socket_port_token_005c6b30
        add esp, 0x4
        and eax, 0xffff
        push eax
        push offset server_reply_format_0075379c
        push edi
        call format_006c4f81
        or ecx, -0x1
        xor eax, eax
        repne scasb
        mov edx, dword ptr [esi + 0x4]
        not ecx
        push ecx
        push esi
        call dword ptr [edx + 0x40]
        add esp, 0x18
        jmp tick_5c631b
    tick_5c6230:
        dec ecx
        mov dword ptr [eax + 0xec], ecx
        jns tick_5c6331
        mov ecx, dword ptr [esi + 0x4]
        push esi
        call dword ptr [ecx + 0x3c]
        add esp, 0x4
        test al, al
        je tick_5c6331
        mov ecx, dword ptr [esi + 0x8]
        mov eax, offset client_identity_007530f8
        lea edx, [ecx + 0x127]
        sub edx, eax
    tick_5c625f:
        mov cl, byte ptr [eax]
        mov byte ptr [edx + eax], cl
        inc eax
        test cl, cl
        jne tick_5c625f
        jmp tick_5c630f
    tick_5c626e:
        mov eax, dword ptr [esi + 0x8]
        mov cl, byte ptr [eax + 0xf5]
        test cl, cl
        mov ecx, dword ptr [eax + 0xec]
        je tick_5c62de
        dec ecx
        mov dword ptr [eax + 0xec], ecx
        jns tick_5c6331
        mov ecx, dword ptr [esi + 0x4]
        push esi
        call dword ptr [ecx + 0x3c]
        add esp, 0x4
        test al, al
        je tick_5c6331
        mov edi, dword ptr [esi + 0x8]
        push offset server_identity_007530dc
        push esi
        add edi, 0x127
        call socket_port_token_005c6b30
        add esp, 0x4
        and eax, 0xffff
        push eax
        push offset client_reply_format_007537a4
        push edi
        call format_006c4f81
        or ecx, -0x1
        xor eax, eax
        repne scasb
        mov edx, dword ptr [esi + 0x4]
        not ecx
        push ecx
        push esi
        call dword ptr [edx + 0x40]
        add esp, 0x18
        jmp tick_5c631b
    tick_5c62de:
        dec ecx
        mov dword ptr [eax + 0xec], ecx
        jns tick_5c6331
        mov ecx, dword ptr [esi + 0x4]
        push esi
        call dword ptr [ecx + 0x3c]
        add esp, 0x4
        test al, al
        je tick_5c6331
        mov ecx, dword ptr [esi + 0x8]
        mov eax, offset client_identity_007530f8
        lea edx, [ecx + 0x127]
        sub edx, eax
    tick_5c6305:
        mov cl, byte ptr [eax]
        mov byte ptr [edx + eax], cl
        inc eax
        test cl, cl
        jne tick_5c6305
    tick_5c630f:
        mov edx, dword ptr [esi + 0x4]
        push 0x19
        push esi
        call dword ptr [edx + 0x40]
        add esp, 0x8
    tick_5c631b:
        test al, al
        je tick_5c6331
        mov esi, dword ptr [esi + 0x8]
        mov al, byte ptr [esi + 0xa5]
        and eax, 0xf
        mov dword ptr [esi + 0xec], eax
    tick_5c6331:
        pop edi
        pop esi
        ret
    }
}

}

