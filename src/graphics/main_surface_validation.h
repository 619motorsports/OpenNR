#pragma once
#include "../platform/msvc_alias.h"

#include "main_image.h"
#include "runtime/rts.h"

namespace nr2003::menus {

struct MainSurfaceEntry {
    unsigned long identifier;
    std::int32_t (__cdecl* callback)(void*, unsigned long, unsigned long, long, ::PapyFile*);
};
NR_ASSERT_LAYOUT_32((sizeof(MainSurfaceEntry) == 8), "");

extern MainSurfaceEntry main_surface_validation_table_007553fc[3];

std::int32_t __cdecl skip_main_surface_005eb9c0(PapyFile*);
std::int32_t __cdecl validate_main_surface_header_005ebb30(void*, unsigned long, unsigned long, long, ::PapyFile*);
std::int32_t __cdecl skip_main_surface_data_005ebce0(void*, unsigned long, unsigned long, long, ::PapyFile*);
std::int32_t __cdecl main_surface_reject_005ebbb0(void*, unsigned long, unsigned long, long, ::PapyFile*);

}

namespace nr2003::server {
std::int32_t __cdecl skip_startup_surface_005eb4d0(PapyFile*);
}
