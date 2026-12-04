#pragma once
#include "internet_client_fields.h"
#include "discovery_startup.h"
#include "core/game_server.h"

namespace nr2003::network {

// This native read-only address view has no recovered storage owner.
extern const std::uint8_t empty_adapter_ipx_006f7958[];

std::int32_t __cdecl ipv4_adapter_count_005c7d80();
std::int32_t __cdecl ipx_adapter_count_005c7ea0();
void __cdecl copy_ipv4_adapter_005c7e20(void*, std::int32_t);
void __cdecl copy_ipx_adapter_005c7f80(void*, std::int32_t);
void __cdecl attach_server_transports_004fa790(std::uint8_t*, void*);
void __cdecl activate_discovery_adapters_005baea0();
std::uint32_t __cdecl submit_client_activation_005bae70(const void*);
void __cdecl close_client_activation_005bae90(void*);
std::uint32_t __cdecl stop_activation_discovery_005baf20();

}
