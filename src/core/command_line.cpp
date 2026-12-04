#include "command_line.h"

namespace nr2003::core {

// This is the original loop inside WinMain, not the Windows standard parser.
void split_command_line_005f5277(const char* input, CommandLine& output) {
    output.count = 0;
    char* destination = output.text;
    bool quoted = false;
    bool new_argument = true;
    while (*input != '\0' && destination < output.text + 0xFFF && output.count < 128) {
        const auto value = static_cast<signed char>(*input++);
        if (value <= 0x20) {
            if (quoted) {
                *destination++ = ' ';
            } else if (!new_argument) {
                new_argument = true;
                *destination++ = '\0';
            }
        } else if (value == '"') {
            if (new_argument) {
                output.arguments[output.count++] = destination;
                new_argument = false;
                quoted = true;
            } else {
                quoted = !quoted;
            }
        } else {
            if (new_argument) {
                output.arguments[output.count++] = destination;
                new_argument = false;
            }
            *destination++ = static_cast<char>(value);
        }
    }
    *destination = '\0';
}

}
