#pragma once
#include <cstdint>
namespace nr2003::menus {
std::uint32_t __fastcall remove_column_control_row_00608f80(void*, void*, std::int32_t);
std::uint32_t __fastcall mark_column_selection_00607d00(void*, void*, std::int32_t, std::int32_t);
std::uint32_t __fastcall clear_column_selection_00607dd0(void*, void*, std::int32_t, std::int32_t);
std::int32_t __fastcall column_row_count_00607ac0(void*, void*);
std::int32_t __fastcall column_control_row_count_006090a0(void*, void*);
std::int32_t __fastcall column_control_visible_count_006090c0(void*, void*);
std::uint32_t __fastcall notify_column_row_scroll_00608ca0(void*, void*);
std::uint32_t __fastcall set_column_control_first_row_006088e0(void*, void*, std::int32_t);
std::uint32_t __fastcall set_column_first_row_00607920(void*, void*, std::int32_t);
std::int32_t __fastcall column_control_first_row_00608930(void*, void*);
std::uint32_t* __fastcall column_control_scroll_range_00608940(void*, void*, std::uint32_t*);
}
