#pragma once

#include "crt_formatted_output.h"

namespace nr2003::core {
void __cdecl crt_output_wide_character_006cf792(std::uint32_t, CrtStream*, std::int32_t*);
void __cdecl crt_output_wide_repeated_006cf7b2(std::uint32_t, std::int32_t, CrtStream*, std::int32_t*);
void __cdecl crt_output_wide_span_006cf7e3(const std::uint16_t*, std::int32_t, CrtStream*, std::int32_t*);
std::uint32_t __cdecl crt_wide_format_argument32_006cf81c(const void**);
std::uint64_t __cdecl crt_wide_format_argument64_006cf829(const void**);
}
