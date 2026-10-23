#pragma once
#include <cstdint>

namespace nr::physics {
// Keep the two public words and native operation packet above private helpers.
std::int32_t __cdecl rts_memory_allocate_from_home(volatile std::uint32_t*);
}
