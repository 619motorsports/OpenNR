#pragma once

#include "crt_locale.h"

namespace nr2003::core {

std::int32_t __cdecl crt_strtol_006c702b(const char*, char**, std::int32_t);
std::uint32_t __cdecl crt_strtoul_006c7247(const char*, char**, std::int32_t);
std::uint32_t __cdecl crt_parse_integer_006c7042(const char*, char**, std::int32_t, std::uint32_t);

}
