#include "ogl_arguments.h"

namespace nr::graphics {
// rend_ogl.dll 1005EF2F, 153 bytes.
void __cdecl initialize_ogl_arguments_1005ef2f() {
    if (ogl_multibyte_initialized_10195528 == 0) initialize_ogl_multibyte_10062f73();
    GetModuleFileNameA(nullptr, ogl_module_name_1017aa48, 260);
    auto* command = reinterpret_cast<const std::uint8_t*>(ogl_command_line_10194504);
    ogl_program_name_1017a9b0 = ogl_module_name_1017aa48;
    if (!*command) command = reinterpret_cast<const std::uint8_t*>(ogl_module_name_1017aa48);
    std::uint32_t count, bytes;
    parse_ogl_arguments_1005efc8(command, nullptr, nullptr, &count, &bytes);
    auto** arguments = static_cast<char**>(allocate_ogl_crt_heap_1005aea9(bytes + count * 4));
    if (!arguments) ogl_amsg_exit_1005a5ba(8);
    parse_ogl_arguments_1005efc8(command, arguments,
        reinterpret_cast<std::uint8_t*>(arguments) + count * 4, &count, &bytes);
    ogl_arguments_1017a998 = arguments;
    ogl_argument_count_1017a994 = count - 1;
}
}
