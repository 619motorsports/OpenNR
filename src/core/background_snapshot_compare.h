#pragma once
#include "background_state_update.h"
#include <cstdint>

namespace nr2003::core {
void __cdecl copy_weekend_configuration_0056e6b0(void*, const void*);
std::uint32_t __fastcall compare_weekend_options_0056e8e0(void*, void*, const void*);
// The unused EDX slot leaves the right operand on the stack.
std::uint32_t __fastcall different_weekend_pair_0056ea60(const void* left, void*, const void* right);
}
