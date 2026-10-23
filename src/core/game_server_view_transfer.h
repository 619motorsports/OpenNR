#pragma once
#include "game_server_status_packets.h"

namespace nr2003::core {
std::uint8_t __cdecl queue_server_view_request_00625e90(std::int32_t, std::int32_t, const void*);
void __cdecl copy_server_view_received_00625f30(std::int32_t, std::uint32_t, const void*);
}
