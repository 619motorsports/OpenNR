#pragma once
#include <cstdint>
namespace nr2003::menus {
std::uint32_t __fastcall column_control_selection_00608b70(void*, void*, std::uint32_t*, std::uint32_t*);
std::uint32_t __fastcall set_column_control_selection_00608ba0(void*, void*, std::int32_t, std::int32_t, std::uint32_t);
std::uint32_t __fastcall ensure_column_row_visible_00608520(void*, void*, std::int32_t);
std::uint32_t __fastcall column_selection_enabled_00608c60(void*, void*);
std::uint32_t __fastcall column_selection_hook_00608d70(void*, void*);
}
