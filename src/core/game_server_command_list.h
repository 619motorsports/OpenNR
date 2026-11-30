#pragma once

#if defined(NR2003_SERVER_FOREGROUND)
#include <cstdint>

namespace nr2003::server {
std::uint8_t* __cdecl server_command_registry_005a5cb0();
std::int32_t __cdecl list_server_commands_005a5da0();
void __cdecl report_server_command_text_005a6180(const char*);
}
#else
#include "game_server_command_registry.h"

namespace nr2003::core {
extern std::uint8_t list_command_descriptor_00e0bd70[16];
extern void* const list_command_table_006f3e80[1];
extern void* const base_command_table_006f3e84[1];
extern char list_command_name_00751670[14];
extern char command_separator_00751680[3];
std::uint32_t __fastcall invoke_server_command_004fdb60(void*,void*,char*);
std::int32_t __cdecl start_list_command_005a6130();
void __cdecl initialize_list_command_005a6140();
std::int32_t __cdecl register_list_command_exit_005a6170();
void __cdecl finalize_list_command_005a6180();
std::uint32_t __cdecl list_server_commands_005a6290();
void __cdecl report_server_command_text_005a6670(const char*);
}
#endif
