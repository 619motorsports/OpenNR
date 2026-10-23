#pragma once
#include "game_server.h"

namespace nr2003::core {
void __cdecl mark_server_model_updated_004f7f20(std::uint8_t*,std::uint32_t);
std::int32_t __cdecl server_selection_wait_0056e170();
extern std::uint8_t server_selection_cooldown_00b6e950[];
extern std::uint8_t server_selection_wait_0074ee8c[];
}
