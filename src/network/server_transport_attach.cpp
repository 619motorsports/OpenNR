#include "server_activation.h"
#include "session_contexts.h"

namespace nr2003::core {

// NR2003.exe 004FA760, 44 bytes. The existing unsized record view also names the preceding native prefix.
__declspec(noinline) void __cdecl bind_game_server_context_004fa760(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    auto* output = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)
        - 0x18Fu + index * 0x3ECu);
    for (std::uint32_t offset = 0; offset != 0x3EC; offset += 4) {
        network::client_field<std::uint32_t>(output, offset) = 0;
    }
}

}

namespace nr2003::network {

// NR2003.exe 004FA790, 251 bytes. Acquisition rewrites the actual first incoming word.
__declspec(noinline) void __cdecl attach_server_transports_004fa790(std::uint8_t*, void*) {
    struct Capture {
        std::uint8_t* volatile* incoming;
        std::uint8_t* config;
        std::uint8_t* options;
        std::uint8_t* entry;
        std::int32_t index;
        std::int32_t result;
    } volatile captured;
    std::uint8_t* initial_context;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov initial_context, eax
    }
    if (context_mode_005c2d20(initial_context) != 1) return;
    __asm {
        lea eax, [ebp + 8]
        mov dword ptr captured.incoming, eax
        mov eax, dword ptr [ebp + 0Ch]
        mov captured.config, eax
    }
    captured.options = captured.config + 4;
    if (client_field<std::int32_t>(captured.config, 4) == 2 && discovery_enabled_005cc7b0() != 0) {
        captured.index = 0;
        if (client_field<std::int32_t>(captured.config, 8) > 0) {
            captured.entry = captured.config + 0x14;
            do {
                if (!(client_field<std::int32_t>(captured.entry, 0xFFFFFFFCu) == 0
                    && add_discovery_ipv4_005cc7f0(reinterpret_cast<const std::uint32_t*>(captured.entry)) != 0)) {
                    if (client_field<std::int32_t>(captured.entry, 0xFFFFFFFCu) != 1
                        || add_discovery_ipx_005cc870(captured.entry) == 0) break;
                }
                const auto count = client_field<std::int32_t>(captured.config, 8);
                captured.index = static_cast<std::int32_t>(static_cast<std::uint32_t>(captured.index) + 1u);
                captured.entry = captured.entry + 0x12;
                if (captured.index >= count) break;
            } while (true);
        }
        if (captured.index != client_field<std::int32_t>(captured.config, 8)) close_discovery_sockets_005cc900();
    }
    captured.index = 0;
    if (client_field<std::int32_t>(captured.config, 0) <= 0) return;
    do {
        if (acquire_alternative_context_005c2940(const_cast<std::uint8_t**>(captured.incoming)) == 0) return;
        core::bind_game_server_context_004fa760(*captured.incoming);
        // The index call leaves its second word pending for the selector.
        __asm {
            mov ebx, dword ptr captured.incoming
            mov eax, dword ptr [ebx]
            push captured.options
            push eax
            call context_index_005c2e10
            mov ecx, eax
            add esp, 4
            shl ecx, 6
            sub ecx, eax
            shl ecx, 2
            sub ecx, eax
            lea edx, [ecx * 4]
            add edx, offset core::game_server_records_00be11a7
            add edx, 0C8h
            push edx
            call create_server_transport_005c35a0
            add esp, 8
            mov captured.result, eax
        }
        if (captured.result == 0) {
            release_alternative_context_005c29d0(*captured.incoming);
            return;
        }
        core::copy_game_server_options_00544d50(*captured.incoming,
            reinterpret_cast<const std::uint32_t*>(captured.options));
        const auto count = client_field<std::int32_t>(captured.config, 0);
        captured.index = static_cast<std::int32_t>(static_cast<std::uint32_t>(captured.index) + 1u);
        if (captured.index >= count) return;
    } while (true);
}

}
