#pragma once
#include "game_server.h"

namespace nr2003::core {
void __cdecl format_server_discovery_sessions_005469c0(char*,int,std::int32_t,const void*);
void __cdecl format_server_discovery_options_00546c20(char*,int,const void*);
void __cdecl format_server_discovery_limits_00546ea0(char*,int,const std::uint8_t*,const std::uint8_t*,std::uint32_t);
std::uint8_t __cdecl publish_server_discovery_00624940(const void*,const void*,std::uint32_t,std::uint32_t);
extern char advertisement_format_0074c8a4[3];
extern char advertisement_format_0074c8a8[6];
extern char advertisement_format_0074c8b0[6];
extern char advertisement_format_0074c8b8[25];
extern char advertisement_format_0074c8d4[9];
extern char advertisement_format_0074c8e0[5];
extern char advertisement_format_0074c908[65];
extern std::uint8_t server_discovery_payload_00f786d8[];
extern std::uint8_t server_discovery_payload_size_00f9cd88[];
extern std::uint8_t server_discovery_snapshot_00f78858[];
extern std::uint8_t server_discovery_snapshot_pending_00f9cd86[];
extern std::uint8_t server_discovery_mode_00f9cd8c[];
}
