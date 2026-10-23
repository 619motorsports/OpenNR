#pragma once
#include <cstdint>
namespace nr2003::menus {
extern const std::uint16_t menu_column_blank_first_0073c124[];
extern const std::uint16_t menu_column_blank_second_0073c128[];
std::uint32_t __fastcall clear_menu_column_row_0048cde0(void*, void*, std::int32_t);
std::uint32_t __fastcall clear_menu_column_rows_0048ce20(void*, void*);
std::uint32_t __fastcall enable_menu_column_row_0048ce50(void*, void*, std::int32_t);
std::uint32_t __fastcall disable_menu_column_row_0048ce80(void*, void*, std::int32_t);
}
