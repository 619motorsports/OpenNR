#pragma once
#include "game_server_discovery_advertisement.h"
namespace nr2003::core {
extern std::uint8_t server_messages_enabled_00f9cd85[1];
extern std::uint8_t race_result_limits_00bebdf9[77];
extern std::uint8_t server_discovery_payload_00f786d8[384];
extern std::uint8_t server_discovery_snapshot_00f78858[16];
extern std::uint8_t server_discovery_payload_size_00f9cd88[4];
extern std::uint8_t server_discovery_snapshot_pending_00f9cd86[1];
extern std::uint8_t server_discovery_mode_00f9cd8c[1];
extern std::uint8_t server_discovery_initial_00f9cd8d[1];
extern std::uint8_t server_discovery_pending_00f9cd8e[1];
std::uint8_t __cdecl acquire_server_discovery_00625dc0(void**,std::int32_t*,std::uint8_t*);
void __cdecl release_server_discovery_00625e20(std::uint32_t);
}
