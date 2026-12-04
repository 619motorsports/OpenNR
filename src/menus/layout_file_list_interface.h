#pragma once
#include <cstdint>
namespace nr2003::menus {
std::uint32_t __fastcall bind_file_list_view_00606070(void*, void*, void*);
std::uint32_t __fastcall set_file_list_first_row_00606920(void*, void*, std::uint32_t);
std::uint32_t __fastcall get_file_list_first_row_00606960(void*, void*);
std::uint32_t* __fastcall get_file_list_row_range_00606970(void*, void*, std::uint32_t*);
std::uint32_t __fastcall get_file_list_state_006072f0(void*, void*);
std::uint32_t __fastcall mark_file_list_link_00607300(void*, void*);
std::uint32_t __fastcall file_list_unused_00606950(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall reject_file_list_action_00605f70(void*, void*, std::uint32_t);
}
