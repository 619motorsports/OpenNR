#pragma once
#include <cstdint>
namespace nr2003::menus {
std::uint32_t __fastcall set_column_cell_default_00608e50(void*, void*, std::int32_t, std::int32_t, const std::uint16_t*);
std::uint32_t __fastcall set_column_cell_00608e80(void*, void*, std::int32_t, std::int32_t, const std::uint16_t*, std::int32_t);
std::uint32_t __fastcall update_column_cell_00607a10(void*, void*, std::int32_t, std::int32_t, const std::uint16_t*, std::int32_t);
void* __fastcall find_column_cell_006074c0(void*, void*, std::int32_t);
std::uint32_t __fastcall replace_column_cell_006073e0(void*, void*, std::int32_t, const std::uint16_t*, std::int32_t);
void** __fastcall find_column_node_00609510(void*, void*, void**, const std::int32_t*);
}
