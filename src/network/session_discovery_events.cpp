#include "server_activation.h"
#include <intrin.h>
#include "session_transfer_submit.h"
#include "session_contexts.h"

namespace nr2003::network {

// NR2003.exe 005BAEA0..005BAF10 reloads each adapter count after its add call.
__declspec(noinline) __declspec(safebuffers) void __cdecl activate_discovery_adapters_005baea0() {
    struct Scratch { std::uint32_t ipv4; std::uint8_t ipx[10]; std::uint8_t unused[2]; } scratch;
    static_assert(sizeof(Scratch) == 16 && offsetof(Scratch, ipx) == 4);
    if (discovery_enabled_005cc7b0() == 0) return;
    close_discovery_sockets_005cc900();
    for (std::int32_t index = 0; index < ipv4_adapter_count_005c7d80();
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u)) {
        copy_ipv4_adapter_005c7e20(&scratch.ipv4, index);
        add_discovery_ipv4_005cc7f0(&scratch.ipv4);
    }
    for (std::int32_t index = 0; index < ipx_adapter_count_005c7ea0();
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u)) {
        copy_ipx_adapter_005c7f80(scratch.ipx, index);
        add_discovery_ipx_005cc870(scratch.ipx);
    }
}

#pragma runtime_checks("", off)
// Main 005BAE70..005BAE8B captures the caller input before the global context load.
__declspec(noinline) std::uint32_t __cdecl submit_client_activation_005bae70(const void*) {
    const auto* home = reinterpret_cast<const void* const volatile*>(_AddressOfReturnAddress()) + 1;
    const auto input = *home;
    const auto context = core::game_background_context_00c08194;
    return submit_context_transfer_005c38b0(context, 4, 0xAF, input);
}

// Main 005BAE90..005BAE9D publishes the captured context in the original argument home.
// Optimization otherwise repeats the public home store when it forms a tail call.
#pragma optimize("", off)
__declspec(noinline) void __cdecl close_client_activation_005bae90(void* volatile argument_home) {
    const auto context = core::game_background_context_00c08194;
    argument_home = context;
    close_primary_context_005c2910(context);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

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
