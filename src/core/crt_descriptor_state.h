#pragma once
#include "../platform/msvc_alias.h"

#include "crt_stream_state.h"
#include "network/crt_thread.h"

namespace nr2003::core {

struct CrtDescriptor {
    HANDLE handle;
    std::uint8_t flags;
    std::uint8_t unknown_05[3];
    std::int32_t lock_initialized;
    CRITICAL_SECTION lock;
};
NR_ASSERT_LAYOUT_32((sizeof(CrtDescriptor) == 0x24), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtDescriptor, flags) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtDescriptor, lock_initialized) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtDescriptor, lock) == 0x0C), "");

extern CrtDescriptor* crt_descriptor_blocks_00faeb80[64];
extern std::uint32_t crt_descriptor_count_00faec80;
extern CrtStream crt_static_streams_0075cc90[20];
extern std::uint8_t crt_stdin_buffer_00faeca0[0x1000];

void __cdecl crt_lock_stream_006c7c8c(CrtStream*);
void __cdecl crt_unlock_stream_006c7cde(CrtStream*);
std::int32_t __cdecl crt_close_stream_locked_006c8cca(CrtStream*);
void __cdecl crt_free_stream_buffer_006d43b5(CrtStream*);
void __cdecl crt_lock_descriptor_006d7d28(std::int32_t);
void __cdecl crt_unlock_descriptor_006d7d87(std::int32_t);
HANDLE __cdecl crt_descriptor_handle_006d7c3f(std::int32_t);
std::int32_t __cdecl crt_clear_descriptor_handle_006d7bc0(std::int32_t);
std::int32_t __cdecl crt_close_descriptor_006d42d5(std::int32_t);
std::int32_t __cdecl crt_close_descriptor_locked_006d4332(std::int32_t);
std::int32_t __cdecl crt_write_descriptor_locked_006d3e11(std::int32_t, const void*, std::uint32_t);
DWORD __cdecl crt_seek_descriptor_locked_006d475f(std::int32_t, LONG, DWORD);
void check_crt_descriptor_data();

}
