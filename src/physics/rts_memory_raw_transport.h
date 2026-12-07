#pragma once
#include "../platform/msvc_alias.h"

#include <cstdint>

namespace nr::physics::raw_memory_detail {
using Word = std::uint32_t;
struct State { Word eax, ecx, edx; };
NR_ASSERT_LAYOUT_32((sizeof(State) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");
}
