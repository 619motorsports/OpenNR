#include "server_activation.h"
#include "session_transfer_submit.h"
#include "session_contexts.h"

namespace nr2003::network {

// NR2003.exe 005BAEA0, 113 bytes. Each getter leaves two words pending for the add call.
__declspec(noinline) void __cdecl activate_discovery_adapters_005baea0() {
    struct Scratch { std::uint32_t ipv4; std::uint8_t ipx[10]; std::uint8_t unused[2]; } scratch;
    static_assert(sizeof(Scratch) == 16 && offsetof(Scratch, ipx) == 4);
    if (discovery_enabled_005cc7b0() == 0) return;
    close_discovery_sockets_005cc900();
    for (std::int32_t index = 0; index < ipv4_adapter_count_005c7d80();
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u)) {
        __asm {
            lea eax, scratch.ipv4
            push index
            push eax
            call copy_ipv4_adapter_005c7e20
            lea eax, scratch.ipv4
            push eax
            call add_discovery_ipv4_005cc7f0
            add esp, 0Ch
        }
    }
    for (std::int32_t index = 0; index < ipx_adapter_count_005c7ea0();
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u)) {
        __asm {
            lea eax, scratch.ipx
            push index
            push eax
            call copy_ipx_adapter_005c7f80
            lea eax, scratch.ipx
            push eax
            call add_discovery_ipx_005cc870
            add esp, 0Ch
        }
    }
}

// NR2003.exe 005BAE70, 28 bytes. Retain the complete submit packet and raw EAX result.
__declspec(naked) std::uint32_t __cdecl submit_client_activation_005bae70(const void*) {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov ecx, core::game_background_context_00c08194
        push eax
        push 0AFh
        push 4
        push ecx
        call submit_context_transfer_005c38b0
        add esp, 10h
        ret
    }
}

// NR2003.exe 005BAE90, 14 bytes. The tail updates the actual caller argument word.
__declspec(naked) void __cdecl close_client_activation_005bae90(void*) {
    __asm {
        mov eax, core::game_background_context_00c08194
        mov dword ptr [esp + 4], eax
        jmp close_primary_context_005c2910
    }
}

// NR2003.exe 005BAF20, 24 bytes. Preserve the partial early result and real close tail.
__declspec(naked) std::uint32_t __cdecl stop_activation_discovery_005baf20() {
    __asm {
        call discovery_enabled_005cc7b0
        test al, al
        jz done
        call discovery_socket_count_005cc7e0
        test eax, eax
        jle done
        jmp close_discovery_sockets_005cc900
    done:
        ret
    }
}

}
