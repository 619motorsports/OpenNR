#pragma once

#include <cstdint>

namespace nr2003::core {

struct CommandLine {
    char text[0x1000];
    char* arguments[128];
    std::uint32_t count;
};

void split_command_line_005f5277(const char* input, CommandLine& output);
void check_command_line();

}
