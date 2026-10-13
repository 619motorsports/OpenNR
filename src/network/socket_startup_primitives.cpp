#include "socket_startup.h"

#include <cstring>

namespace nr2003::network {

NetworkPacketConfig packet_config_0075316c[4] = {{2, 0x304}, {2, 0x104}, {3, 0x74}, {3, 0x74}};
std::uint8_t disable_winsock2_00753196 = 1;
std::int32_t channel_limit_00753038 = 4;
std::uint8_t contexts_initialized_00f45ed8{};
std::uint8_t ipv4_ready_00f542cd{};
std::uint8_t ipx_ready_00f542d4{};
std::uint32_t port_override_00f542e8{};

void __cdecl normalize_network_config_005c4b40() {
    for (auto& config : packet_config_0075316c) {
        if (config.count < 1) config.count = 1;
        if (config.bytes < 0x14) config.bytes = 0x14;
        else if (config.bytes > 0x304) config.bytes = 0x304;
    }
    port_ready_00f542dc = 0;
    ipx_ready_00f542d4 = 0;
    ipv4_ready_00f542cd = 0;
    if (port_override_00f542e8 != 0) {
        port_ready_00f542dc = 1;
        port_value_00f542de = static_cast<std::uint16_t>(port_override_00f542e8);
    }
}

void __cdecl set_context_state_005c3480(std::uint8_t* context, std::int32_t state) {
    std::memcpy(context + 1, &state, 4);
    const std::int32_t zero = 0;
    std::memcpy(context + 5, &zero, 4);
}

bool __cdecl next_state_context_005c2db0(std::uint8_t** context) {
    const auto first = reinterpret_cast<std::uintptr_t>(socket_contexts_00f0e925);
    const auto last = first + 42 * 0x128D;
    auto address = reinterpret_cast<std::uintptr_t>(*context);
    if (address == 0) address = first;
    else {
        address += 0x128D;
        if (address > last) {
            *context = nullptr;
            return false;
        }
    }
    do {
        *context = reinterpret_cast<std::uint8_t*>(address);
        std::int32_t state;
        std::memcpy(&state, *context + 1, 4);
        if (state != 0) return true;
        address += 0x128D;
    } while (address <= last);
    *context = nullptr;
    return false;
}

bool __cdecl alternative_context_005c2e00(const std::uint8_t* context) {
    return reinterpret_cast<std::uintptr_t>(context) >
           reinterpret_cast<std::uintptr_t>(primary_socket_context_00f0d698);
}

bool __cdecl valid_context_005c2cf0(const std::uint8_t* context) {
    const auto address = reinterpret_cast<std::uintptr_t>(context);
    const auto first = reinterpret_cast<std::uintptr_t>(primary_socket_context_00f0d698);
    return address >= first && address <= first + 43 * 0x128D && (address - first) % 0x128D == 0;
}

std::int32_t __cdecl context_index_005c2e10(const std::uint8_t* context) {
    const auto difference = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(context) -
                            reinterpret_cast<std::uintptr_t>(primary_socket_context_00f0d698));
    return difference / 0x128D;
}

std::int32_t __cdecl interrupt_count_005f7cd0() {
    return core::task_signals_007559b8.interrupt_count;
}

}
