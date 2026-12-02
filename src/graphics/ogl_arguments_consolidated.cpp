#include "ogl_arguments.h"

// === src/graphics/ogl_arguments_parse.cpp ===
namespace nr::graphics {
// rend_ogl.dll 1005EFC8, 436 bytes.
void __cdecl parse_ogl_arguments_1005efc8(const std::uint8_t* command, char** arguments,
    std::uint8_t* output, std::uint32_t* count, std::uint32_t* bytes) {
    *bytes = 0;
    *count = 1;
    if (arguments) *arguments++ = reinterpret_cast<char*>(output);
    if (*command == '"') {
        for (;;) {
            const auto next = *++command;
            if (next == '"' || next == 0) break;
            if (ogl_multibyte_types_101942c0[next + 1] & 4) {
                ++*bytes;
                // The original count-only path does not advance this lead byte.
                if (output) *output++ = *command++;
            }
            ++*bytes;
            if (output) *output++ = *command;
        }
        ++*bytes;
        if (output) *output++ = 0;
        if (*command == '"') ++command;
    } else {
        std::uint8_t next;
        do {
            ++*bytes;
            if (output) *output++ = *command;
            next = *command++;
            if (ogl_multibyte_types_101942c0[next + 1] & 4) {
                ++*bytes;
                if (output) *output++ = *command;
                ++command;
            }
        } while (next != ' ' && next != 0 && next != '\t');
        if (!next) --command;
        else if (output) output[-1] = 0;
    }
    bool quoted = false;
    while (*command) {
        while (*command == ' ' || *command == '\t') ++command;
        if (!*command) break;
        if (arguments) *arguments++ = reinterpret_cast<char*>(output);
        ++*count;
        for (;;) {
            bool copy = true;
            std::uint32_t slashes = 0;
            while (*command == '\\') { ++command; ++slashes; }
            if (*command == '"') {
                if (!(slashes & 1)) {
                    if (quoted && command[1] == '"') ++command;
                    else copy = false;
                    quoted = !quoted;
                }
                slashes >>= 1;
            }
            while (slashes--) {
                if (output) *output++ = '\\';
                ++*bytes;
            }
            const auto next = *command;
            if (!next || (!quoted && (next == ' ' || next == '\t'))) break;
            if (copy) {
                if (output) {
                    if (ogl_multibyte_types_101942c0[next + 1] & 4) {
                        *output++ = next;
                        ++command;
                        ++*bytes;
                    }
                    *output++ = *command;
                } else if (ogl_multibyte_types_101942c0[next + 1] & 4) {
                    ++command;
                    ++*bytes;
                }
                ++*bytes;
            }
            ++command;
        }
        if (output) *output++ = 0;
        ++*bytes;
    }
    if (arguments) *arguments = nullptr;
    ++*count;
}
}

// === src/graphics/ogl_arguments_initialize.cpp ===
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

// === src/graphics/ogl_arguments_data.cpp ===
namespace nr::graphics {
volatile std::uint32_t ogl_argument_count_1017a994;
char** volatile ogl_arguments_1017a998;
char* volatile ogl_program_name_1017a9b0;
char ogl_module_name_1017aa48[260];
char* volatile ogl_command_line_10194504;
}
