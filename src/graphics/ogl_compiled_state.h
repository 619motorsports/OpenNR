#pragma once

#include "ogl_renderer_module.h"

namespace nr::graphics {

extern char compiled_state_name_1007196c[22];
extern void* ogl_pool_table_1006654c[2];
extern void* ogl_pool_table_10066554[1];
extern void* ogl_pool_table_10066558[2];
extern void* ogl_pool_table_10066560[17];
extern void* ogl_pool_table_100665a4[2];
extern void* ogl_pool_table_10065ef4[1];

std::uint32_t __cdecl initialize_ogl_defaults_10011ef0(void*);
std::uint32_t __cdecl initialize_ogl_outputs_10011f10(std::uint32_t*, std::uint32_t*, std::uint32_t*,
    std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*);
std::uint32_t __cdecl initialize_ogl_outputs_10011f90(std::uint32_t*, std::uint32_t*, std::uint32_t*,
    std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*,
    std::uint32_t*, std::uint32_t*, std::uint32_t*);
void __fastcall set_compiled_word_10022fd0(void*, void*, std::uint32_t);
void __fastcall set_compiled_word_10022fe0(void*, void*, std::uint32_t);
const char* __fastcall compiled_state_name_10022ff0(void*);
void* __fastcall compiled_state_identity_10016c40(void*);
void __fastcall add_reference_ogl_object_100060d0(void*);
void __fastcall add_reference_ogl_archive_10023040(void*);
bool __fastcall release_ogl_archive_10023050(void*);
void* __fastcall delete_compiled_state_10023000(void*, void*, std::uint8_t);
void* __fastcall delete_compiled_state_subobject_10023520(void*, void*, std::uint8_t);
void* __fastcall delete_ogl_pool_base_10015900(void*, void*, std::uint8_t);
bool __fastcall ogl_default_false_10005b00(void*);
bool __fastcall ogl_default_true_10005a30(void*);
void __fastcall ogl_empty_one_word_10005bf0(void*, void*, std::uint32_t);
void __fastcall ogl_empty_three_words_10005bd0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall ogl_empty_two_words_10005c80(void*, void*, std::uint32_t, std::uint32_t);
void __cdecl ogl_empty_10057a30();
void __cdecl ogl_purecall_1005954c();
void __cdecl ogl_amsg_exit_1005a5ba(std::int32_t);
void check_ogl_compiled_state();

}
