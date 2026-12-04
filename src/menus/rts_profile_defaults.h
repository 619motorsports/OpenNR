#pragma once

#include <cstdint>

namespace nr::physics {
extern void* volatile rts_profile_defaults_head_1004ce88[1];

void __cdecl rts_register_profile_defaults_10011e40(void*);
void __cdecl rts_unregister_profile_defaults_10011e60(void*);
std::uint32_t __cdecl rts_set_profile_defaults_10011ea0();
}
