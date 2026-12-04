#pragma once

#include "ogl_startup_fallback.h"

namespace nr::graphics {

extern const std::uint32_t ogl_configuration_table_10066158[1];

void* __fastcall construct_ogl_configuration_1001a670(void*);
void* __fastcall delete_ogl_configuration_1001cf40(void*, void*, std::uint32_t);
std::int32_t __cdecl initialize_ogl_configuration_1001a320();
void* __cdecl construct_ogl_global_configuration_1001a330();
std::int32_t __cdecl register_ogl_configuration_exit_1001a340();
void __cdecl destroy_ogl_global_configuration_1001a350();

}
