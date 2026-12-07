#pragma once
#include "../platform/msvc_alias.h"

#include "rts_profile_native_error.h"
#include "rts_profile_selector.h"

namespace nr::physics {

// Actual 32-byte RTS stream record. Dynamic streams append their native lock at offset 32.
struct RtsFile {
    char* volatile cursor;
    volatile std::int32_t count;
    char* volatile base;
    volatile std::uint32_t flags;
    volatile std::uint32_t descriptor;
    volatile std::uint32_t character_buffer;
    volatile std::int32_t buffer_size;
    char* volatile temporary_name;
};
NR_ASSERT_LAYOUT_32((sizeof(RtsFile) == 32), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsFile, flags) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsFile, descriptor) == 16), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsFile, temporary_name) == 28), "");

extern RtsFile rts_iob_1002c860[20];
extern char rts_stdin_buffer_10059380[4096];
extern void* volatile rts_lowio_pages_10059260[64];
extern volatile std::uint32_t rts_lowio_limit_10059360;
extern RtsFile* volatile* volatile rts_stream_table_10059364;
extern volatile std::int32_t rts_stream_limit_1005a380;

std::int32_t __cdecl rts_flushall();
std::int32_t __cdecl rts_flushall_mode(std::int32_t);
std::int32_t __cdecl rts_fflush_lk(RtsFile*);
std::int32_t __cdecl rts_flush(RtsFile*);
void __cdecl rts_freebuf(RtsFile*);
std::int32_t __cdecl rts_fclose(RtsFile*);
std::int32_t __cdecl rts_fclose_lk(RtsFile*);
void __cdecl rts_lock_file(RtsFile*);
void __cdecl rts_unlock_file(RtsFile*);
void __cdecl rts_lock_file_index(std::int32_t, RtsFile*);
void __cdecl rts_unlock_file_index(std::int32_t, RtsFile*);
std::int32_t __cdecl rts_close(std::uint32_t);
std::int32_t __cdecl rts_commit(std::uint32_t);
std::uint32_t* __cdecl rts_doserrno();

// Genuine native low-level I/O callees; no host stream or handle provider replaces them.
std::int32_t __cdecl rts_write_1001a567(std::uint32_t, const void*, std::uint32_t);
std::int32_t __cdecl rts_close_lk_1001aafc(std::uint32_t);
void __cdecl rts_lock_handle_1001fba3(std::uint32_t);
void __cdecl rts_unlock_handle_1001fc02(std::uint32_t);
HANDLE __cdecl rts_get_osfhandle_1001faba(std::uint32_t);

}
