#pragma once

#include "profile_layout.h"

#include <cstdint>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {
extern void* const layout_column_child_table_006f9920[26];
extern void* const layout_column_control_table_006f9988[42];

// Main loader-zero data view; the allocator receiver and guard are at +18h and +19h.
extern std::uint8_t layout_column_pool_state_00fae7a0[0x1a];

void* __fastcall initialize_layout_control_006086e0(void*, void*, LayoutCursor*);
void* __fastcall initialize_layout_column_child_00607580(void*, void*, const void*);
void* __fastcall destroy_layout_column_child_00609280(void*, void*, std::uint32_t);
void __fastcall draw_layout_column_child_00608110(void*, void*, std::int32_t, std::int32_t);

// Outer lifetime (+04h) and the constructor's mode setter.
void __fastcall dispose_layout_column_control_006087c0(void*, void*);
void* __fastcall destroy_layout_column_control_00609350(void*, void*, std::uint32_t);
void* __fastcall set_column_control_mode_00608c80(void*, void*, std::uint32_t);

// Outer +08h, +24h, +48h, +78h, +7Ch, +8Ch, +90h, +94h, +98h, +A0h, +A4h.
std::uint32_t __fastcall dispatch_column_control_event_00608a60(void*, void*, const void*);
std::uint32_t __fastcall bind_column_control_event_view_00608e30(void*, void*, std::uint32_t);
void __fastcall column_control_disable_hook_00608970(void*, void*);
std::uint32_t __fastcall step_column_control_first_row_00608910(void*, void*, std::int32_t);
void __fastcall column_control_range_hook_00608920(void*, void*, std::uint32_t, std::uint32_t);
bool __fastcall reject_column_control_query_00608830(void*, void*, std::uint32_t);
std::uint32_t __fastcall page_column_control_backward_006092f0(void*, void*);
std::uint32_t __fastcall page_column_control_forward_00609310(void*, void*);
std::uint32_t __fastcall select_and_reveal_column_control_00609330(void*, void*, std::int32_t, std::int32_t);
std::uint32_t __fastcall append_column_control_observer_006090e0(void*, void*, void*);
std::uint32_t __fastcall remove_column_control_observer_006091c0(void*, void*, void*);

// Child +28h; not the base implementation that reads child+3Eh.
bool __fastcall column_child_live_00609270(void*, void*);
}  // namespace nr2003::menus
