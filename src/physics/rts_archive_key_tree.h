#pragma once

#include "rts_profile.h"

namespace nr::physics {

extern std::uint8_t rts_archive_key_allocator_10058f40[];
extern std::uint8_t rts_archive_key_guard_10058f67[];
extern char rts_archive_key_allocation_name_1002b478[];
extern char rts_archive_key_source_name_1002b488[];

// ABI-only receiver. This tag defines no host object or storage extent.
struct RtsArchiveKeyOpaque {
    void* __thiscall copy_record_1000a9a0(void*);
    void* __thiscall copy_key_1000a9e0(void*);
    void* __thiscall construct_text_1000aa00(const char*);
    void __thiscall clear_key_1000ab30();
    char* __thiscall text_1000ab60();
    void* __thiscall copy_reference_1000ac30(void**);
    void* __thiscall assign_reference_1000ac50(void**);
    void __thiscall clear_reference_1000ac80();
    void* __thiscall retain_buffer_1000aea0(void*);
    void* __thiscall fill_buffer_1000aec0(std::int32_t, const std::uint8_t*);
    void** __thiscall tree_begin_1000a580(void**);
    void** __thiscall tree_end_1000a5b0(void**);
    void** __thiscall tree_find_1000a5c0(void**, void*);
    void** __thiscall tree_insert_1000a6b0(void**, void*);
    void __thiscall clear_subtree_1000a8f0(void*);
};

std::uint32_t __cdecl rts_archive_key_equal_1000ab80(void*, void*);
std::uint32_t __cdecl rts_archive_key_less_1000adf0(void*, void*);
void __stdcall rts_archive_release_buffer_1000acb0(void*);
void __cdecl rts_archive_buffer_hook_1000acd0();
std::uint32_t __cdecl rts_archive_text_length_1000ace0(const char*);
void __cdecl rts_archive_copy_bytes_1000ad00(void*, const void*, std::uint32_t);
void** __cdecl rts_archive_allocate_text_1000ad30(void**, const void*, std::uint32_t, std::uint32_t);
void* __cdecl rts_archive_key_allocator_1000abe0();
void __cdecl rts_archive_key_exit_1000ac10();

}
