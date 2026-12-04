#pragma once
#include "game_server_chat.h"

namespace nr2003::core {
extern std::uint8_t server_command_state_00e0bd38[25];
extern std::uint8_t server_command_guard_00e0bd84;
extern std::uint8_t server_command_pool_guard_00fa8d78;
extern std::uint8_t server_command_pool_00fa8d80[0xe10];
void __cdecl clear_server_commands_005a6200();
void __fastcall attach_server_command_005a65e0(void*);
void __fastcall detach_server_command_005a6610(void*);
void** __fastcall insert_server_command_005a67a0(ServerCommandRegistry*,void*,void**,const void*);
void __fastcall release_server_command_tree_005a6a10(ServerCommandRegistry*,void*,void*);
void* __fastcall allocate_server_command_node_005a6b20(void*,void*,std::uint32_t,std::uint32_t,const char*);
void* __cdecl server_command_pool_005a6b40();
void __cdecl server_command_pool_exit_005a6bb0();
void* __fastcall initialize_server_command_pool_005a6bc0(void*);
void* __fastcall reset_server_command_pool_005a6c10(void*);
}
