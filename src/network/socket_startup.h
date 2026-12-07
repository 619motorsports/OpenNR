#pragma once
#include "../platform/msvc_alias.h"

#include "socket_service.h"
#include "socket_port.h"
#include "core/task_scheduler.h"

namespace nr2003::network {

struct NetworkPacketConfig {
    std::int32_t count;
    std::uint32_t bytes;
};

NR_ASSERT_LAYOUT_32((sizeof(NetworkPacketConfig) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(core::TaskSignals, interrupt_count) == 0xC), "");
extern NetworkPacketConfig packet_config_0075316c[4];
extern std::uint8_t disable_winsock2_00753196;
extern std::int32_t channel_limit_00753038;
extern std::uint8_t contexts_initialized_00f45ed8;
extern core::TaskCommunication network_communication_00753024;

extern HMODULE ras_module_00f542c0;
extern FARPROC ras_enum_connections_00f542c4;
extern FARPROC ras_projection_info_00f542c8;
extern std::uint8_t ipv4_ready_00f542cd;
extern std::uint8_t ipx_ready_00f542d4;
extern std::uint8_t winsock2_00f542e0;
extern std::uint8_t ras_disabled_00f542e1;
extern std::uint32_t port_override_00f542e8;
extern std::int32_t last_network_interrupt_00f48b5c;
extern std::int32_t current_socket_index_00f48b94;
extern std::int32_t network_counter_00f48e98;

void __cdecl normalize_network_config_005c4b40();
int __cdecl load_ras_005c4c20();
void __cdecl unload_ras_005c4c80();
int __cdecl begin_network_005c4a80();
void __cdecl end_network_005c4cb0();
int __cdecl enumerate_network_addresses_005c7390();
std::int32_t __cdecl interrupt_count_005f7cd0();

void __cdecl begin_network_contexts_005c2560();
void __cdecl end_network_contexts_005c25d0();
void __cdecl set_context_state_005c3480(std::uint8_t*, std::int32_t);
bool __cdecl next_state_context_005c2db0(std::uint8_t**);
bool __cdecl alternative_context_005c2e00(const std::uint8_t*);
bool __cdecl valid_context_005c2cf0(const std::uint8_t*);
std::int32_t __cdecl context_index_005c2e10(const std::uint8_t*);
void check_network_startup_primitives();

}
