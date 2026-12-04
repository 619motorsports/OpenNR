#include <cstdint>
#include "x87_integer.h"

#pragma STDC FENV_ACCESS ON

namespace nr2003::input {

// Main 006C5018 / Server 006C4B28 convert the live product, not a stored float.
std::int32_t __cdecl project_window_coordinate(std::uint32_t coordinate, float scale) {
    const auto value = static_cast<long double>(__builtin_bit_cast(std::int32_t, coordinate));
    return static_cast<std::int32_t>(core::binding_truncate_integer(value * scale));
}

}
