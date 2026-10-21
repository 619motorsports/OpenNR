#pragma once
#include "game_server_transfer_dispatch.h"

namespace nr2003::core {
extern char server_chat_scan_pattern_00752310[22];
extern std::uint8_t server_last_command_00e0bd98[];
struct ServerCommandRegistry {std::uint32_t __thiscall dispatch_005a6490(char*);};
struct ServerCommandKey {std::uint32_t __thiscall less_005a6540(const ServerCommandKey*);};
ServerCommandRegistry* __cdecl server_command_registry_005a61a0();
void __fastcall rebuild_server_commands_005a63e0(ServerCommandRegistry*);
}
