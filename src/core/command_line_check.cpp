#include "command_line.h"

#include <cassert>
#include <cstring>
#include <string>

namespace nr2003::core {

void check_command_line() {
    CommandLine output;
    split_command_line_005f5277("  game \"two\twords\" \"\" end", output);
    assert(output.count == 4);
    assert(std::strcmp(output.arguments[0], "game") == 0);
    assert(std::strcmp(output.arguments[1], "two words") == 0);
    assert(output.arguments[2][0] == '\0');
    assert(std::strcmp(output.arguments[3], "end") == 0);
    split_command_line_005f5277("\"unterminated text", output);
    assert(output.count == 1 && std::strcmp(output.arguments[0], "unterminated text") == 0);
    const char high_byte[]{'a', static_cast<char>(0x80), 'b', '\0'};
    split_command_line_005f5277(high_byte, output);
    assert(output.count == 2 && std::strcmp(output.arguments[0], "a") == 0);
    assert(std::strcmp(output.arguments[1], "b") == 0);
    split_command_line_005f5277(std::string(5000, 'x').c_str(), output);
    assert(output.count == 1 && std::strlen(output.arguments[0]) == 0xFFF);
    std::string many;
    for (int index = 0; index < 130; ++index) many += "x ";
    split_command_line_005f5277(many.c_str(), output);
    assert(output.count == 128 && std::strcmp(output.arguments[127], "x") == 0);
    split_command_line_005f5277("", output);
    assert(output.count == 0 && output.text[0] == '\0');
}

}
