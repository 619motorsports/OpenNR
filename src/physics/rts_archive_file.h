#pragma once

#include "rts_archive_manager.h"
#include "rts_concrete_file.h"

namespace nr::physics {

extern std::uint8_t rts_archive_buffer_head_1003bd18[];
extern std::uint8_t rts_archive_decode_cache_1003bd1c[];
extern std::uint8_t rts_archive_decode_enabled_1003bd20[];
extern std::uint8_t rts_archive_cache_limit_1002b198[];
extern std::uint8_t rts_archive_cache_allocator_10058f80[];
extern std::uint8_t rts_archive_cache_guard_10058f95[];
extern char rts_archive_close_log_1002b3e4[];
extern char rts_archive_cached_log_1002b3ec[];
extern char rts_archive_report_measure_1002b3f4[];
extern char rts_archive_report_prefix_1002b400[];
extern char rts_archive_report_newline_1002b40a[];
extern char rts_archive_open_log_1002b40c[];

extern std::uint8_t rts_explode_distance_lengths_1002c148[];
extern std::uint8_t rts_explode_distance_codes_1002c188[];
extern std::uint8_t rts_explode_extra_lengths_1002c1c8[];
extern std::uint8_t rts_explode_length_bases_1002c1d8[];
extern std::uint8_t rts_explode_length_lengths_1002c1f8[];
extern std::uint8_t rts_explode_length_codes_1002c208[];
extern std::uint8_t rts_explode_literal_lengths_1002c218[];
extern std::uint8_t rts_explode_literal_codes_1002c318[];

using RtsExplodeInput = std::uint32_t (__cdecl*)(void*, std::uint32_t*, void*);
using RtsExplodeOutput = void (__cdecl*)(const void*, std::uint32_t*, void*);

std::uint32_t __cdecl rts_archive_read_at_most_10006600(void*, std::uint32_t*, void*, std::uint32_t);
std::uint32_t __cdecl rts_archive_create_report_10005c60(void**, const char*);
void* __cdecl rts_archive_buffer_acquire_10003390(std::uint32_t);
void __cdecl rts_archive_buffer_release_100034b0(void*);
void* __cdecl rts_archive_cache_allocator_10004250();
void __cdecl rts_archive_cache_exit_10004280();
void __cdecl rts_archive_cache_lock();
void __cdecl rts_archive_cache_unlock();

struct RtsArchiveCacheGuard {
    RtsArchiveCacheGuard() { rts_archive_cache_lock(); }
    ~RtsArchiveCacheGuard() { rts_archive_cache_unlock(); }
    RtsArchiveCacheGuard(const RtsArchiveCacheGuard&) = delete;
    RtsArchiveCacheGuard& operator=(const RtsArchiveCacheGuard&) = delete;
};

void __stdcall rts_archive_release_compressed_10003a30(void*);
std::uint32_t __stdcall rts_archive_read_compressed_10003a50(void*, std::uint32_t*, void*, std::uint32_t);
std::uint32_t __stdcall rts_archive_read_compressed_exact_10003be0(void*, void*, std::uint32_t);
std::uint32_t __cdecl rts_archive_decode_input_10003b50(void*, std::uint32_t*, void*);
void __cdecl rts_archive_decode_output_10003ba0(const void*, std::uint32_t*, void*);

// This ABI view retains the caller's live EDX in the returned high word.
std::uint64_t __fastcall rts_archive_cached_bytes_10003880(void*, std::uint32_t);

struct RtsArchiveCacheEntryOpaque {
    void* __thiscall construct_10003340(void*, void*, std::uint32_t);
    std::uint32_t __thiscall destroy_10003480();
};
struct RtsArchiveCacheOpaque {
    void __thiscall remove_10003540(void*);
    void __thiscall reserve_10003710(std::uint32_t);
    std::uint32_t __thiscall activate_10003760(void*);
};
struct RtsArchiveCacheTreeOpaque {
    void** __thiscall insert_10003f70(void**, void**);
};

std::uint32_t __cdecl rts_explode_10016020(RtsExplodeInput, RtsExplodeOutput, void*, void*);
std::uint32_t __cdecl rts_explode_expand_100161a0(void*);
std::uint32_t __cdecl rts_explode_token_100162a0(void*);
std::uint32_t __cdecl rts_explode_distance_10016450(void*, std::uint32_t);
std::uint32_t __cdecl rts_explode_bits_100164d0(void*, std::uint32_t);
void __cdecl rts_explode_lookup_10016560(std::uint32_t, const void*, const void*, void*);
void __cdecl rts_explode_literals_100165a0(void*);
void __cdecl rts_explode_copy_100166a0(void*, const void*, std::uint32_t);

}
