#pragma once

#include "rts_runtime_startup.h"
#include "../physics/rts_profile_file_open.h"

namespace nr2003::network {

struct RtsOpenFilePool {
    std::uint32_t __thiscall add_10007940(void*, const char*);
    void __thiscall remove_100079d0(void*);
    void __thiscall clear_10007a00();
    std::uint32_t __thiscall released_10007a20();
};
extern std::uint8_t rts_file_pool_1003bd80[];
extern volatile std::uint8_t rts_file_started_1003bde4;
extern void* volatile rts_file_log_handle_1003bdec;
extern char rts_file_log_name_1003bdf4[];
extern char rts_file_drive_prefix_1003c600[];
extern char rts_file_closing_message_1002b28c[17];

const char* __cdecl rts_file_main_command_10012ee0();
void __cdecl rts_file_stop_log_10007a60(std::uint32_t);
const char* __cdecl rts_file_find_last_character_100171e0(const char*, std::int32_t);
#pragma comment(linker, "/alternatename:?rts_file_find_last_character_100171e0@network@nr2003@@YAPBDPBDH@Z=?find_last_character_006c5b20@core@nr2003@@YAPBDPBDH@Z")

}
