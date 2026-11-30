#pragma once

#include "view_registry.h"

namespace nr2003::menus {

extern const float registry_aspect_limit_006f8e34;
void __fastcall set_registry_rectangle_00610a70(ViewRegistry*, void*,
    std::int32_t, std::int32_t, std::int32_t, std::int32_t);
void __fastcall refresh_registry_geometry_00610b10(ViewRegistry*, void*);
ViewRegistry* __fastcall initialize_child_registry_00610c30(ViewRegistry*, void*,
    std::int32_t, std::int32_t, std::int32_t, std::int32_t);
ViewRegistry* __cdecl create_child_registry_006108d0(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t);
void* __cdecl get_renderer_surface_005d35f0();
void check_view_registry_geometry();

}

namespace nr2003::server {

menus::ViewRegistry* __cdecl get_view_registry_006103a0();
void __fastcall refresh_registry_geometry_00610620(menus::ViewRegistry*, void*);

}
