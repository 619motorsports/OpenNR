#pragma once
#include "../platform/msvc_alias.h"
#include "ogl_first_context.h"
#include "menus/resource_manager.h"

namespace nr::graphics {
NR_ASSERT_LAYOUT_32((sizeof(nr2003::menus::ResourceNodeBase) == 16), "");
NR_ASSERT_LAYOUT_32((offsetof(nr2003::menus::ResourceNodeBase, color) == offsetof(OglTextureNode, color)), "");
NR_ASSERT_LAYOUT_32((offsetof(nr2003::menus::ResourceNodeBase, parent) == offsetof(OglTextureNode, parent)), "");
NR_ASSERT_LAYOUT_32((offsetof(nr2003::menus::ResourceNodeBase, left) == offsetof(OglTextureNode, left)), "");
NR_ASSERT_LAYOUT_32((offsetof(nr2003::menus::ResourceNodeBase, right) == offsetof(OglTextureNode, right)), "");

extern char ogl_white_name_10070f54[16];
extern void* ogl_white_table_10065e50[10];
extern void* ogl_white_table_10065e78[1];
extern void* ogl_white_table_10065e88[17];
extern void* ogl_white_table_10065ecc[10];
extern std::uint8_t ogl_texture_accounting_1016fa1c[];

bool __fastcall release_ogl_white_reference_10015940(void*);
const char* __fastcall name_ogl_white_100159a0(void*);
void* __fastcall delete_ogl_white_100159b0(void*, void*, std::uint8_t);
void* __fastcall identity_ogl_white_10016ce0(void*);
void* __fastcall delete_ogl_white_view_10015e00(void*, void*, std::uint8_t);
void __fastcall retain_ogl_white_view_10015e10(void*);
bool __fastcall release_ogl_white_view_10015e20(void*);
std::uint32_t __fastcall read_ogl_white_word_10015950(void*);
std::uint32_t __fastcall read_ogl_white_word_10015960(void*);
std::uint32_t __fastcall zero_ogl_white_10005c10(void*);
std::uint8_t __fastcall clear_ogl_white_dirty_10015970(void*);
void __fastcall set_ogl_white_dirty_10015990(void*);
std::uint32_t __fastcall zero_ogl_white_10036650(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall zero_ogl_white_10036660(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall zero_ogl_white_10036670(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall zero_ogl_white_10036680(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall destroy_ogl_white_10036450(void*);
std::uint32_t __fastcall key_ogl_white_100369f0(void*, void*, const void*);
void* __fastcall erase_ogl_white_cache_10037030(void*, void*, void**, void*);
void* __fastcall leftmost_ogl_node_10011cc0(void*);
void __fastcall remove_ogl_node_10057dce(void*, void*, void*);
}
