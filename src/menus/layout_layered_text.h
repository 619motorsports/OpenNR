#pragma once

#include "layout_controls.h"

namespace nr2003::menus {
void* __fastcall initialize_layered_text_00616830(void*, void*, std::int32_t, std::int32_t,
    std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall set_text_layer_00616b20(void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t, const char*, std::uint32_t);
void* __fastcall initialize_layout_control_0060bb60(void*, void*, LayoutCursor*);
void __fastcall build_label_button_0060bbe0(void*, void*, std::int32_t, std::int32_t,
    std::uint32_t, const char*, const char*, std::int32_t*, std::int32_t*,
    const char*, const char*, const char*, const char*, const char*, std::uint32_t);
}
