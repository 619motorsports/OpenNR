#pragma once

#include "rts_directory_state.h"
#include "rts_native_lowio.h"
#include "../network/rts_runtime_startup.h"

namespace nr::physics {

char* __cdecl rts_get_directory_locked_10017fc8(std::uint32_t, char*, std::uint32_t);
std::uint32_t __cdecl rts_drive_present_1001809d(std::uint32_t);

}
