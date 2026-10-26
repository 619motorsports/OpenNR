#pragma once
#include <cstdint>
namespace nr2003::menus {
std::uint32_t __fastcall update_column_hover_00608980(void*, void*);
std::uint32_t __fastcall clear_column_hover_00608a10(void*, void*);
std::uint32_t __fastcall column_row_at_y_006085f0(void*, void*, std::int32_t);
std::uint32_t __fastcall column_at_x_00608610(void*, void*, std::int32_t);
std::uint32_t __fastcall column_tree_begin_006094d0(void*, void*, void**);
std::uint32_t __fastcall query_column_hit_selection_00608580(void*, void*, std::int32_t, std::int32_t, std::uint32_t*, std::uint32_t*);
}
