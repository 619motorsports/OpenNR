#include "game_server_command_list.h"
#include "menus/resource_objects.h"

namespace nr2003::core {
alignas(4) std::uint8_t list_command_descriptor_00e0bd70[16]{};
void* const list_command_table_006f3e80[1]={reinterpret_cast<void*>(invoke_server_command_004fdb60)};
void* const base_command_table_006f3e84[1]={reinterpret_cast<void*>(menus::pure_call_006c4ac0)};
char list_command_name_00751670[14]="list_commands";
char command_separator_00751680[3]=", ";
}
