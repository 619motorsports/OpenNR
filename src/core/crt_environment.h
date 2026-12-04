#pragma once

#include "crt_process_startup.h"
#include "crt_c_initializers.h"
#include "crt_error_text.h"
#include "crt_memory.h"

namespace nr2003::core {

extern std::int32_t crt_environment_api_00f9f4c8;
extern char** crt_environment_vector_00f9f21c;
extern std::int32_t crt_environment_ready_00fafca4;
std::int32_t __cdecl crt_set_multibyte_codepage_006d5fd1(std::int32_t);
void check_crt_environment_capture();
void check_crt_environment_vector();

}
