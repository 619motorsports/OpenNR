#pragma once
#include <cstdint>

namespace nr2003::core {
std::int32_t __cdecl initialize_server_recorded_storage_00562520();
void __cdecl initialize_server_recorded_array_00562530();
std::int32_t __cdecl register_server_recorded_exit_00562700();
void __cdecl destroy_server_recorded_array_00562710();

extern const void* const server_recorded_table_006f5dc8[9];
}
