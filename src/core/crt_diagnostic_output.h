#pragma once

#include "crt_formatted_output.h"

namespace nr2003::core {

extern std::uint8_t* volatile crt_standard_buffer_cache_00f9f4dc[2];
std::int32_t __cdecl crt_begin_temporary_buffer_006d2bcf(CrtStream*);
void __cdecl crt_end_temporary_buffer_006d2c5c(std::int32_t, CrtStream*);

}

namespace nr2003::menus {
std::int32_t __cdecl renderer_diagnostic_006c75a5(const char*, ...);
}
