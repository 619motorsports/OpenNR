#include "game_server_phases.h"

namespace nr2003::core {

using network::context_transfer_pending_005c39b0;
using network::query_context_transfer_005c3a60;
using network::take_context_transfer_005c3ae0;

// NR2003.exe 005A7210, 124 bytes. Byte-only queries leave the upper three stack bytes untouched.
__declspec(naked) void __cdecl update_server_transfer_005a7210(std::uint8_t*) {
    __asm {
        sub esp, 8
        push esi
        mov esi, dword ptr [esp + 0x10]
        push esi
        call context_transfer_pending_005c39b0
        add esp, 4
        test al, al
        jnz transfer_ready
        lea eax, [esp + 0x10]
        lea ecx, [esp + 4]
        push eax
        push ecx
        push esi
        call query_context_transfer_005c3a60
        add esp, 0xc
        test al, al
        jz transfer_end
        mov edx, dword ptr [esp + 0x10]
        mov eax, dword ptr [esp + 4]
        push edx
        push eax
        push esi
        call accept_server_transfer_005a7290
        add esp, 0xc
        test al, al
        jz transfer_end
    transfer_ready:
        lea ecx, [esp + 8]
        lea edx, [esp + 0x10]
        push ecx
        lea eax, [esp + 8]
        push edx
        push eax
        push esi
        call take_context_transfer_005c3ae0
        add esp, 0x10
        test al, al
        jz transfer_end
        mov ecx, dword ptr [esp + 8]
        mov edx, dword ptr [esp + 0x10]
        mov eax, dword ptr [esp + 4]
        push ecx
        push edx
        push eax
        push esi
        call dispatch_server_transfer_005a74f0
        add esp, 0x10
    transfer_end:
        pop esi
        add esp, 8
        ret
    }
}

}
