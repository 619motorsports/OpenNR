#pragma once

#include "crt_descriptor_state.h"

namespace nr2003::core {

void __cdecl initialize_crt_descriptors_006d0ba0();
void __cdecl delete_crt_descriptors_006d0d5c();
std::int32_t __cdecl allocate_crt_descriptor_006d7a21();
std::int32_t __cdecl assign_crt_descriptor_handle_006d7b44(std::int32_t, HANDLE);
std::int32_t __cdecl adopt_crt_descriptor_handle_006d7c81(HANDLE, std::uint32_t);
void check_crt_descriptor_native_io();

}
