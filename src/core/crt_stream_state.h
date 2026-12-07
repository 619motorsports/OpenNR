#pragma once
#include "../platform/msvc_alias.h"

#include "crt_locks.h"
#include "crt_termination.h"

namespace nr2003::core {

#pragma pack(push, 4)
struct CrtStream {
    std::uint8_t* current;
    std::int32_t remaining;
    std::uint8_t* buffer;
    volatile std::uint32_t flags;
    std::int32_t descriptor;
    std::uint8_t unknown_14[12];
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(CrtStream) == 0x20), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtStream, flags) == 0x0C), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtStream, descriptor) == 0x10), "");

extern CrtStream** volatile crt_stream_table_00faec94;
extern volatile std::int32_t crt_stream_count_00fafca0;
std::int32_t __cdecl crt_flush_streams_006d2faf(std::int32_t mode);
void __cdecl crt_lock_stream_index_006c7cbb(std::int32_t index, CrtStream* stream);
void __cdecl crt_unlock_stream_index_006c7d0d(std::int32_t index, CrtStream* stream);
std::int32_t __cdecl crt_flush_stream_006d2f1c(CrtStream* stream);
std::int32_t __cdecl crt_flush_buffer_006d2f4a(CrtStream* stream);

// Genuine original dependencies, not host CRT stream functions.
std::int32_t __cdecl crt_close_stream_006c8c99(CrtStream* stream);
std::int32_t __cdecl crt_commit_descriptor_006d7641(std::int32_t descriptor);
std::int32_t __cdecl crt_write_descriptor_006d3dac(std::int32_t descriptor, const void* buffer, std::uint32_t count);
void check_crt_stream_data();

}
