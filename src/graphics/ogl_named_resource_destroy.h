#pragma once

#include "ogl_named_resource_runtime.h"

namespace nr::graphics {

void __fastcall destroy_ogl_named_base_10005f60(void*);
void* __fastcall next_ogl_named_node_1002ddc0(void*);
void __fastcall destroy_ogl_named_reference_1002fc10(void*);
void __fastcall destroy_ogl_compact_reference_100302f0(void*);
void __fastcall destroy_ogl_tiled_reference_100306c0(void*);
void __fastcall destroy_ogl_split_reference_10031140(void*);
void* __fastcall delete_ogl_compact_reference_10031250(void*, void*, std::uint8_t);
void* __fastcall delete_ogl_named_reference_100312f0(void*, void*, std::uint8_t);
void* __fastcall delete_ogl_tiled_reference_10031320(void*, void*, std::uint8_t);
void* __fastcall delete_ogl_split_reference_10031350(void*, void*, std::uint8_t);
void* __fastcall delete_ogl_split_region_100313a0(void*, void*, std::uint8_t);

}
