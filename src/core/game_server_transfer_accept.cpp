#include "game_server_phases.h"
#include "../network/session_transfer_accept.h"

namespace nr2003::core {

// NR2003.exe 005A7290, 330 instruction bytes. The third argument is unused.
std::uint32_t __cdecl accept_server_transfer_005a7290(std::uint8_t* context,
    std::uint32_t identifier, std::uint32_t) {
    std::uint8_t* result;
    const auto identifier_word = *reinterpret_cast<volatile std::uint32_t*>(&identifier);
    switch (static_cast<std::uint8_t>(identifier_word)) {
    case 0: case 2: case 3: case 4: case 5: case 6: case 0xD: case 0xE:
    case 0x40: case 0x41: case 0x42: case 0x45: case 0xCF: case 0xD0: case 0xD1: {
        const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        auto* destination = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7) +
            0xD5u + index * 0x3ECu);
        result = network::accept_context_transfer_005c3ab0(context, destination);
        break;
    }
    case 1: case 7: case 8: case 9: case 0xA: case 0xCC: case 0xCD: case 0xCE:
        result = network::accept_context_transfer_005c3ab0(context, nullptr);
        break;
    case 0xB:
        result = network::accept_context_transfer_005c3ab0(context, game_server_reset_00bebe46 + 4);
        break;
    case 0xC:
        return 1;
    case 0x43: case 0x44:
        result = network::reject_context_transfer_005c3ad0(context);
        break;
    default:
        result = network::reject_context_transfer_005c3ad0(context);
        return reinterpret_cast<std::uint32_t>(result) & 0xFFFFFF00u;
    }
    return (reinterpret_cast<std::uint32_t>(result) & 0xFFFFFF00u) | 1;
}

}
