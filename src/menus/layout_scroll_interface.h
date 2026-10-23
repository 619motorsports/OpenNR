#pragma once
#include <cstdint>
namespace nr2003::menus {
void* __fastcall destroy_scroll_group_00607360(void*, void*, std::uint32_t);
std::uint32_t __fastcall configure_scroll_group_child_006072a0(void*, void*);
std::uint32_t __fastcall forward_scroll_group_selection_00607350(void*, void*, std::uint32_t);
std::int32_t __fastcall read_scroll_group_selection_00607160(void*, void*, std::int32_t*);
std::uint32_t __fastcall clear_scroll_group_if_enabled_00607210(void*, void*);
std::uint32_t __fastcall enable_scroll_group_if_enabled_00607250(void*, void*);
std::uint32_t __fastcall forward_scroll_group_event_00607120(void*, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall ignore_scroll_group_word_00607340(void*, void*, std::uint32_t);
std::uint32_t __fastcall propagate_scroll_group_range_00607170(void*, void*, void*, std::uint32_t, std::uint32_t);
}
