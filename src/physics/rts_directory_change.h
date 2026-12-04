#pragma once

#include "rts_directory_crt.h"
#include "rts_native_multibyte.h"
#include "rts_profile_command_line.h"
#include "../network/rts_runtime_file_lifecycle.h"

namespace nr::physics {

extern char rts_directory_alternate_root_1003bdf8[];
extern char rts_directory_alternate_base_1003c1fc[];
extern char rts_directory_log_operation_1002b3cc[6];

std::int32_t __cdecl rts_change_directory_crt_100181b0(const char*);
std::uint32_t __cdecl rts_multibyte_upper_1001cbe0(std::uint32_t);

}
