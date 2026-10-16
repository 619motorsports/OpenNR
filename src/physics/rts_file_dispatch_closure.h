#pragma once

#include "rts_file_create.h"
#include "rts_startup_providers.h"

namespace nr::physics {

extern char rts_file_exists_mode_1002b2a0[];
extern char rts_file_mode_log_1002b2f8[];
extern char rts_file_mode_log_1002b300[];
std::uint32_t __cdecl rts_file_open_mode_10006ff0(void**, const char*);
std::uint32_t __cdecl rts_file_open_mode_10007080(void**, const char*);

}
