#pragma once
#include <cstdint>

namespace nr2003::core {
void* __cdecl initialize_recorded_arrays_005aa010();
void* __fastcall initialize_recorded_model_base_005aa920(void*);
void __cdecl initialize_recorded_double_pool_005aaae0();
std::int32_t __cdecl initialize_recorded_storage_005aa000();
std::int32_t __cdecl register_recorded_storage_exit_005aa0c0();
void __cdecl destroy_recorded_storage_005aa0d0();
void __stdcall destroy_object_array_00401f80(void*,std::uint32_t,std::uint32_t,void*);
std::uint32_t __cdecl try_recorded_pool_lock_005aabd0(void*);
void* __cdecl release_recorded_pool_lock_005aabf0(void*);
void __fastcall prepare_recorded_float_return_005aac00(void*);
void __fastcall prepare_recorded_double_return_005aac10(void*);

// Native views; no storage extent or ownership is added.
extern const std::uint8_t recorded_base_table_006f5dec[];
extern const std::uint8_t recorded_model_table_006f70e8[];
extern const std::uint8_t recorded_auxiliary_table_006f70e0[];
extern std::uint8_t recorded_grid_rows_00e56d6c[];
extern std::uint8_t recorded_grid_columns_00e6ed6c[];
extern std::uint8_t recorded_grid_times_00e6f06c[];
}
