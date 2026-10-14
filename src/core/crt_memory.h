#pragma once

#include <cstdint>

namespace nr2003::core {

extern "C" void* __cdecl crt_move_006c5390(void*, const void*, std::uint32_t);
extern "C" void* __cdecl crt_move_006d3fa0(void*, const void*, std::uint32_t);
void check_crt_move();

}
