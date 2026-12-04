#pragma once

#include <cstdint>

namespace nr::graphics {

extern void* ogl_session_resource_table_10065800[3];
extern void* ogl_session_resource_table_1006580c[2];
extern std::uint32_t ogl_session_resource_serial_10079dc4;

std::uint32_t __fastcall create_ogl_session_resource_1000b480(void*, void*, void**);
void __fastcall retain_ogl_session_resource_1000ccc0(void*);
std::uint32_t __fastcall release_ogl_session_resource_1000ccd0(void*);
void* __fastcall delete_ogl_session_reference_1000cce0(void*, void*, std::uint8_t);
void __fastcall retain_ogl_session_reference_1000d260(void*);
std::uint32_t __fastcall release_ogl_session_reference_1000d270(void*);

}
