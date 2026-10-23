#pragma once
#include <cstdint>

namespace nr::graphics {
extern void* const ogl_basic_adapter_reference_table_1006577c[3];
extern void* const ogl_basic_adapter_table_10065788[4];
std::uint32_t __fastcall create_ogl_basic_adapter_10009d50(void*, void*, void**);
std::uint32_t __fastcall has_ogl_basic_adapter_1000a7b0(void*);
const char* __fastcall get_ogl_basic_adapter_label_1000a7c0(void*, void*, std::uint32_t);
void* __fastcall delete_ogl_basic_adapter_1000a7e0(void*, void*, std::uint32_t);
}
namespace nr2003::menus {
std::uint32_t __cdecl create_renderer_basic_adapter_005d3580(void**);
}
