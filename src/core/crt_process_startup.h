#pragma once

#include "crt_seh.h"
#include "crt_termination.h"

namespace nr2003::core {

extern std::uint32_t crt_os_build_00f9f200;
extern std::uint32_t crt_os_version_00f9f204;
extern std::uint32_t crt_os_major_00f9f208;
extern std::uint32_t crt_os_minor_00f9f20c;
extern char* crt_command_line_00fafcb4;
extern char* crt_environment_block_00f9f1f0;
extern std::int32_t crt_multibyte_initialized_00fafca8;
extern ExitFunction crt_optional_initializer_0075cb98;
extern ExitFunction crt_c_initializers_0071e7b4[];
extern ExitFunction crt_cpp_initializers_0071b000[];
extern const CrtSehScope crt_process_scope_006ffa78[1];

void __cdecl crt_process_entry_006c6600();
void __cdecl crt_fatal_exit_006c672d(std::int32_t);
void __cdecl crt_run_initializers_006c7a92();
char* __cdecl crt_argument_tail_006d0710();

// Actual startup dependencies retain their original boundaries and ABI.
void __cdecl crt_initialize_math_006c4e62();
char* __cdecl crt_get_environment_006d0a6e();
void __cdecl crt_initialize_arguments_006d0821();
void __cdecl crt_initialize_environment_006d0768();
void __cdecl crt_initialize_multibyte_006d63b9();
std::int32_t __cdecl crt_is_lead_byte_006d753e(std::uint32_t);

}
