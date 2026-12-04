#pragma once
#include "ogl_display_modes.h"

namespace nr::graphics {
extern void* const ogl_display_adapter_table_1006575c[8];
extern void* const ogl_display_adapter_reference_table_10065750[3];
extern const char ogl_display_label_1006e58c[7];
extern const char ogl_display_label_1006e594[4];
std::uint32_t __fastcall create_ogl_display_adapter_10009cd0(void*, void*, void**);
void __fastcall destroy_ogl_display_adapter_1000a6b0(void*);
void* __fastcall delete_ogl_display_adapter_1000a780(void*, void*, std::uint32_t);
void* __fastcall get_ogl_display_mode_1000a730(void*, void*, std::uint32_t);
bool __fastcall has_ogl_display_capability_1000a6a0(void*);
const char* __fastcall get_ogl_display_label_1000a760(void*, void*, std::uint32_t);
}
