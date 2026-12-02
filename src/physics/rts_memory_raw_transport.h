#pragma once

#include <cstdint>

namespace nr::physics::raw_memory_detail {
using Word = std::uint32_t;
struct State { Word eax, ecx, edx; };
static_assert(sizeof(State) == 12);
static_assert(sizeof(void*) == 4);
}
