#pragma once

#include "core/series_profiles.h"

extern "C" {
extern const std::uint32_t rts_profile_value_table_100251e8[11];
extern const std::uint32_t rts_profile_file_table_10025420[1];
std::int32_t __cdecl rts_profile_purecall_10016732();
}

namespace nr::physics {

extern nr2003::core::SeriesProfileValue* rts_deferred_profile_head_1004ce70;
nr2003::core::SeriesProfileValue** __cdecl rts_profile_deferred_head_10010340();
std::int32_t __cdecl rts_profile_isspace_10016a3f(std::int32_t);
std::int32_t __cdecl rts_profile_ispunct_10016a67(std::int32_t);
std::int32_t __cdecl rts_profile_iscntrl_10016b19(std::int32_t);
std::int32_t __cdecl rts_profile_isprint_10016abd(std::int32_t);

extern std::uint8_t rts_profiles_initialized_1004ce74;
extern std::uint8_t rts_profiles_initializing_1004ce75;
extern void* rts_cached_profile_file_1004ce78;
extern std::int32_t rts_cached_profile_id_1004ce7c;
extern void* rts_cached_profile_section_1004ce80;
extern const char* rts_cached_profile_section_name_1004ce84;
extern std::uint8_t rts_profile_guard_10058f36;
extern char rts_profile_node_name_1002b190[5];
extern char rts_profile_source_name_1002ba2c[51];
extern char rts_profile_manager_name_1002ba60[16];
extern char rts_profile_source_name_1002ba70[51];
extern char rts_profile_manager_name_1002baa4[16];

// Original status occupies AL. Incidental upper EAX bits are not this API result.
std::uint8_t __cdecl rts_register_profile_10010500(nr2003::core::SeriesProfileValue*);
std::uint8_t __cdecl rts_unregister_profile_10010a20(nr2003::core::SeriesProfileValue*);

// ABI-only opaque tag. No data layout or C++ instance is created.
struct RtsProfileOpaque {
    void* __thiscall construct_tree_100027f0();
    void* __thiscall allocate_node_100027c0(std::uint32_t, std::uint32_t, const char*);
    void* __thiscall construct_node_10012680(void**);
    void** __thiscall tree_end_100124c0(void**);
    void __thiscall rotate_left_10011f20();
    void __thiscall rotate_right_10011f60();
    void* __thiscall construct_section_10011fa0(const char*);
    void* __thiscall construct_section_tree_10011fc0();
    void** __thiscall insert_value_10012010(void**, void**);
    void** __thiscall insert_section_10012260(void**, void**);
    void __thiscall remove_node_10012af0(void*);
    RtsProfileOpaque* __thiscall delete_file_10011ef0(std::uint8_t);
    void __thiscall destroy_file_key_10010270();
    void __thiscall destroy_section_key_10010190();
    RtsProfileOpaque* __thiscall delete_section_10011ec0(std::uint8_t);
    void __thiscall erase_section_nodes_100124d0(void*);
    void __thiscall erase_file_nodes_10012560(void*);
    void __thiscall erase_profile_nodes_100125f0(void*);
    void __thiscall section_tree_end_10012250(void**);
};

#ifdef _WIN32
#pragma comment(linker, "/alternatename:?remove_node_10012af0@RtsProfileOpaque@physics@nr@@QAEXPAX@Z=?remove_10012af0@ResourceNodeBase@menus@nr2003@@QAEXPAU123@@Z")
#endif

// Genuine original callees. None is a host CRT or native DLL adapter.
std::uint8_t __cdecl rts_defer_profile_10010960(nr2003::core::SeriesProfileValue*);
std::uint8_t __cdecl rts_valid_profile_name_100108b0(const char*);
void* __cdecl rts_find_profile_file_100110f0(std::int32_t);
void* __cdecl rts_find_profile_section_10011180(void*, const char*);
std::int32_t __cdecl rts_memory_allocate_1000c530(void**, std::uint32_t);
void __cdecl rts_memory_free_1000c5b0(void*);
void* __cdecl rts_profile_allocate_1000ab10(std::uint32_t, const char*, const char*);
void* __cdecl rts_profile_file_tree_10010350();
void* __cdecl rts_profile_node_pool_10012700();
std::int32_t __cdecl rts_compare_profile_names_100180e0(const char*, const char*);
void* __fastcall rts_profile_next_node_100024c0(void*);
#ifdef _WIN32
#pragma comment(linker, "/alternatename:?rts_profile_next_node_100024c0@physics@nr@@YIPAXPAX@Z=?successor_100024c0@menus@nr2003@@YIPAUResourceNodeBase@12@PAU312@@Z")
#endif
std::int32_t __cdecl rts_register_exit_100167b9(void (__cdecl*)());
void __cdecl rts_profile_teardown_10012750();

}
