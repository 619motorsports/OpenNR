#pragma once
#include "ogl_environment.h"

namespace nr::graphics {
extern volatile std::uint32_t ogl_argument_count_1017a994;
extern char** volatile ogl_arguments_1017a998;
extern char* volatile ogl_program_name_1017a9b0;
extern char ogl_module_name_1017aa48[260];
extern char* volatile ogl_command_line_10194504;
void __cdecl initialize_ogl_arguments_1005ef2f();
void __cdecl parse_ogl_arguments_1005efc8(const std::uint8_t*, char**, std::uint8_t*, std::uint32_t*, std::uint32_t*);
void check_ogl_arguments();
}
