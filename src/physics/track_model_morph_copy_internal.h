#pragma once
#include <cstdint>

namespace nr::physics {
// These implementation helpers consume the original exposed words.
std::uint32_t __cdecl lower_morph_array_home(volatile std::uint32_t*);
std::uint32_t __cdecl lower_morph_rows_home(volatile std::uint32_t*, volatile std::uint32_t*);
}
