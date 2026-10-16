#pragma once
#include "menus/layout_multiline_interaction.h"

namespace nr2003::menus {
std::uint32_t __fastcall bind_multiline_group_child_005fddc0(void*, void*, void*);
std::uint32_t __fastcall propagate_multiline_range_005fdf00(void*, void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall forward_multiline_group_selection_005ff950(void*, void*, std::uint32_t);
std::uint32_t __fastcall read_multiline_group_selection_005ff960(void*, void*, std::uint32_t*);
std::uint32_t __fastcall multiline_group_selection_005ff970(void*, void*);
std::uint32_t __fastcall clamp_multiline_group_selection_005ff980(void*, void*);
std::uint32_t __fastcall compare_multiline_group_selection_005ff9b0(void*, void*, std::uint32_t);
std::uint32_t __fastcall acquire_layout_focus_00609cb0(void*, void*);
std::uint32_t __fastcall release_layout_focus_00609ce0(void*, void*, void*);
std::uint32_t __fastcall bind_layout_event_view_00609d10(void*, void*, std::uint32_t);
std::uint32_t __fastcall clear_layout_control_state_00609e20(void*, void*);
std::uint32_t __fastcall set_layout_control_state_00609e40(void*, void*);
std::uint32_t __fastcall clear_layout_group_state_0060a140(void*, void*);
std::uint32_t __fastcall set_layout_group_state_0060a170(void*, void*);
std::uint32_t __fastcall enable_layout_group_0060a1a0(void*, void*);
std::uint32_t __fastcall disable_layout_group_0060a1d0(void*, void*);
std::uint32_t __fastcall layout_group_views_bound_0060a390(void*, void*);
std::uint32_t __fastcall append_layout_group_child_0060a3c0(void*, void*, void*);
std::uint32_t __fastcall layout_parent_chain_contains_0060a410(void*, void*, void*);
std::uint32_t __fastcall layout_group_has_focus_children_0060a430(void*, void*);
std::uint32_t __fastcall dispatch_layout_group_focus_0060a440(void*, void*, std::uint32_t);
std::uint32_t __fastcall forward_multiline_selection_005fdac0(void*, void*, std::uint32_t);
std::uint32_t __fastcall read_multiline_selection_005fdad0(void*, void*, std::uint32_t*);
std::uint32_t __fastcall fix_multiline_selection_005fdaf0(void*, void*);
std::uint32_t __fastcall ignore_multiline_range_005fd880(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall enable_multiline_control_005fd9e0(void*, void*);
std::uint32_t __fastcall disable_multiline_control_005fd9f0(void*, void*);
std::uint32_t __fastcall multiline_has_focus_children_005fda20(void*, void*);
std::uint32_t __fastcall multiline_focus_event_005fda30(void*, void*, std::uint32_t);
}
