#pragma once
#include "network/context_protected.h"
#include <cstdint>

namespace nr2003::network {
extern ProtectedPool protected_double_pool_00f6f108;
alignas(4) extern std::uint8_t protected_double_storage_00f6f118[0x1800];
extern std::uint32_t protected_double_mask_00f72120[2];
extern std::uint8_t protected_double_ready_00f7212b;
extern std::uint32_t protected_double_selector_00c067d8;
// Native views. Their complete allocation extents remain unknown.
extern std::uint8_t protected_double_modes_00c06995[];
extern std::uint8_t protected_double_configuration_00c055c0[];

std::uint8_t* __cdecl initialize_selected_double_00550c60();
void* __fastcall relocate_double_cell_0051c850(void*, void*, void*);
std::uint64_t __stdcall fill_double_cycles_0040c050(void*, std::uint32_t);
std::uint8_t* __cdecl selected_double_controller_0051a000();
std::uint32_t __cdecl selected_double_mode_0055a690();
struct ProtectedDoubleConfiguration {
    std::uint32_t* __thiscall field_00557d60(std::uint32_t);
};
std::uint32_t __cdecl selected_session_mode_index_0055a6a0();
std::uint32_t __cdecl set_selected_session_mode_index_0055a6c0(std::uint32_t);
std::uint8_t* __cdecl selected_session_mode_record_0055a700();
std::int32_t __cdecl selected_session_kind_00567280();
}
