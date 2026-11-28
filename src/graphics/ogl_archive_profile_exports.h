#pragma once

#include <cstdint>

class PersistentLoadingInfo;
class PersistentObject;

namespace nr::graphics {

using OglLoadingFactory = ::PersistentObject* (__cdecl*)();

// ECX holds the receiver. If the stock method takes arguments, the unused EDX
// slot leaves those arguments and their callee cleanup on the stack.
extern "C" {
void* __fastcall ogl_construct_archive_100010c0(void*);
void* __fastcall ogl_construct_archive_hash_entry_100010a0(void*, void*, void*, long, void*);
::PersistentLoadingInfo* __fastcall ogl_construct_loading_info_10001070(
    ::PersistentLoadingInfo*, void*, const char*, OglLoadingFactory);
void* __fastcall ogl_construct_persistent_10001020(void*);
void* __fastcall ogl_construct_profile_10015540(void*);
void __fastcall ogl_destroy_archive_10001130(void*);
void __fastcall ogl_destroy_persistent_10001040(void*);
const char* __fastcall ogl_bool_profile_default_string_10015d70(void*, void*, char*, std::uint32_t);
void __fastcall ogl_bool_profile_initialize_10015c60(
    void*, void*, std::int32_t, const char*, const char*, const char*,
    volatile std::uint8_t*, std::int32_t, std::int32_t);
const char* __fastcall ogl_bool_profile_parsed_string_10015db0(void*, void*, char*, std::uint32_t);
void __fastcall ogl_bool_profile_reset_default_10015cb0(void*);
void __fastcall ogl_bool_profile_restore_default_10015cd0(void*);
void __fastcall ogl_program_profile_set_file_name_1000b350(void*, void*, const char*);
void __fastcall ogl_bool_profile_set_value_10015610(void*, void*, char*, std::uint8_t);
std::uint32_t __fastcall ogl_bool_profile_equals_default_10015cf0(void*);
const char* __fastcall ogl_bool_profile_value_string_10015d20(void*, void*, char*, std::uint32_t);
void __fastcall ogl_add_persistent_ref_10001030(void*);
std::uint32_t __fastcall ogl_archive_is_reading_10001220(void*);
}

}
