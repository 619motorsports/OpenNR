#include "socket_startup.h"
#include "crc32.h"

#include <cstring>

namespace nr2003::network {

HMODULE ras_module_00f542c0{};
FARPROC ras_enum_connections_00f542c4{};
FARPROC ras_projection_info_00f542c8{};
std::uint8_t winsock2_00f542e0{};
std::uint8_t ras_disabled_00f542e1{};
std::int32_t last_network_interrupt_00f48b5c{};
std::int32_t current_socket_index_00f48b94{};
std::int32_t network_counter_00f48e98{};

int __cdecl load_ras_005c4c20() {
    ras_enum_connections_00f542c4 = nullptr;
    ras_projection_info_00f542c8 = nullptr;
    if (ras_disabled_00f542e1 == 0) {
        ras_module_00f542c0 = LoadLibraryA("rasapi32");
        if (ras_module_00f542c0 != nullptr) {
            ras_enum_connections_00f542c4 = GetProcAddress(ras_module_00f542c0, "RasEnumConnectionsA");
            ras_projection_info_00f542c8 = GetProcAddress(ras_module_00f542c0, "RasGetProjectionInfoA");
        }
    }
    return 1;
}

void __cdecl unload_ras_005c4c80() {
    if (ras_module_00f542c0 != nullptr) {
        ras_projection_info_00f542c8 = nullptr;
        ras_enum_connections_00f542c4 = nullptr;
        FreeLibrary(ras_module_00f542c0);
        ras_module_00f542c0 = nullptr;
    }
}

int __cdecl begin_network_005c4a80() {
    normalize_network_config_005c4b40();
    if (port_disabled_00f542e2 != 0 || load_ras_005c4c20() == 0) return 0;
    WSADATA data;
    if (WSAStartup(2, &data) == 0) {
        winsock2_00f542e0 = static_cast<std::uint8_t>(data.wVersion) > 1;
        if (winsock2_00f542e0 != 0 && disable_winsock2_00753196 != 0) winsock2_00f542e0 = 0;
        if (enumerate_network_addresses_005c7390() != 0 && initialize_socket_port_005c7cc0() != 0) {
            socket_count_00f48b58 = 0;
            last_network_interrupt_00f48b5c = static_cast<std::int32_t>(
                static_cast<std::uint32_t>(interrupt_count_005f7cd0()) - 1);
            current_socket_index_00f48b94 = 0;
            std::memset(&packet_crc_stats_00f53fc0, 0, sizeof(packet_crc_stats_00f53fc0));
            network_counter_00f48e98 = 0;
            network_started_00f542cc = 1;
            return 1;
        }
        WSACleanup();
    }
    unload_ras_005c4c80();
    return 0;
}

void __cdecl end_network_005c4cb0() {
    if (port_disabled_00f542e2 == 0 && network_started_00f542cc != 0) WSACleanup();
    unload_ras_005c4c80();
    network_started_00f542cc = 0;
}

void __cdecl begin_network_contexts_005c2560() {
    if (channel_limit_00753038 < 1) channel_limit_00753038 = 1;
    else if (channel_limit_00753038 > 0x30) channel_limit_00753038 = 0x30;
    for (auto& context : socket_context_storage_00f0d698) {
        set_context_state_005c3480(context, 0);
        context[0] = 0;
        std::memset(context + 9, 0, 4);
    }
    contexts_initialized_00f45ed8 = 1;
    core::register_task_communication_005f7a80(&network_communication_00753024);
}

void __cdecl end_network_contexts_005c25d0() {
    core::register_task_communication_005f7a80(nullptr);
    for (auto& context : socket_context_storage_00f0d698) {
        set_context_state_005c3480(context, 0);
        context[0] = 0;
        std::memset(context + 9, 0, 4);
    }
    contexts_initialized_00f45ed8 = 0;
}

}
