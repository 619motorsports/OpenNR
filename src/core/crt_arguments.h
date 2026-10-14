#pragma once

#include "crt_multibyte.h"

namespace nr2003::core {

extern char crt_program_buffer_00f9f3c4[260];
extern char* crt_program_name_00f9f22c;
extern char** crt_argument_vector_00f9f214;
extern std::int32_t crt_argument_count_00f9f210;
void __cdecl crt_initialize_arguments_006d0821();
void __cdecl crt_parse_arguments_006d08ba(const char*, char**, char*, std::int32_t*, std::int32_t*);
std::int32_t __cdecl crt_is_lead_byte_006d753e(std::uint32_t);
std::int32_t __cdecl crt_classify_byte_006d7587(std::uint32_t, std::uint32_t, std::uint32_t);
void check_crt_arguments();

}

