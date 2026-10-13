#pragma once

#include "crt_startup.h"

namespace nr2003::core {

extern std::int32_t crt_error_mode_00f9f1f8;
extern std::int32_t crt_application_type_0075cc24;
extern ExitFunction crt_banner_callback_00f9f4cc;
extern void (__cdecl* crt_exit_pointer_0075cc20)(std::int32_t);
void __cdecl crt_error_banner_006d102a();
void __cdecl crt_error_write_006d1063(std::int32_t);
void __cdecl crt_immediate_exit_006c7ad0(std::int32_t);
void __cdecl crt_finalize_exit_006c7aff(std::int32_t, std::int32_t, std::int32_t);

}
