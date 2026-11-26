#include "game_server.h"
#include "../network/socket_startup.h"
#include <intrin.h>

namespace nr2003::core {

alignas(4) std::uint8_t game_server_active_0074c86c[4]{1};

// NR2003.exe 00544E60, six bytes; 00544E70, twenty bytes.
std::int32_t __cdecl game_server_phase_00544e60() {
    return *reinterpret_cast<volatile std::int32_t*>(game_server_phase_00bebd30);
}
void __cdecl set_game_server_phase_00544e70(std::int32_t phase) {
    *reinterpret_cast<volatile std::uint32_t*>(game_server_phase_count_00bebd34) = 0;
    *reinterpret_cast<volatile std::int32_t*>(game_server_phase_00bebd30) = phase;
}

// NR2003.exe 00544D50, 48 bytes. The native copy is forward, including overlapping input.
void __cdecl copy_game_server_options_00544d50(std::uint8_t* context, const std::uint32_t* input) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    const auto output = reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7) + index * 1004u + 0x30u;
    __movsd(reinterpret_cast<unsigned long*>(output), reinterpret_cast<const unsigned long*>(input), 38);
}

// NR2003.exe 00547230 and 00547240, eleven bytes each.
void __cdecl activate_game_server_00547230() {
    *reinterpret_cast<volatile std::uint32_t*>(game_server_active_0074c86c) = 1;
}
void __cdecl reset_game_server_counter_00547240() {
    *reinterpret_cast<volatile std::uint32_t*>(game_server_counter_00bef370) = 0;
}

}
