#pragma once
#include "../platform/msvc_alias.h"

#include "ogl_crt_error.h"
#include <cstddef>

namespace nr::graphics {

struct OglCrtStream {
    char* volatile cursor;
    volatile std::int32_t count;
    char* volatile base;
    volatile std::uint32_t flags;
    volatile std::int32_t descriptor;
    volatile std::uint32_t word_14;
    volatile std::uint32_t word_18;
    char* volatile temporary_name;
};
NR_ASSERT_LAYOUT_32((sizeof(OglCrtStream) == 32), "");
NR_ASSERT_LAYOUT_32((offsetof(OglCrtStream, cursor) == 0), "");
NR_ASSERT_LAYOUT_32((offsetof(OglCrtStream, count) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(OglCrtStream, base) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(OglCrtStream, flags) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(OglCrtStream, descriptor) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(OglCrtStream, word_14) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(OglCrtStream, word_18) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(OglCrtStream, temporary_name) == 0x1c), "");
extern OglCrtStream ogl_static_streams_100724d8[20];
extern char ogl_input_buffer_10194520[4096];
extern OglCrtStream* volatile* volatile ogl_stream_table_1019450c;
extern volatile std::int32_t ogl_stream_count_10195520;

std::int32_t __cdecl ogl_flush_stream_table_1005c57e(std::int32_t);
std::int32_t __cdecl ogl_flush_stream_1005c4eb(OglCrtStream*);
std::int32_t __cdecl ogl_flush_stream_buffer_1005c519(OglCrtStream*);
std::int32_t __cdecl ogl_close_stream_10061e45(OglCrtStream*);
std::int32_t __cdecl ogl_fclose_lk_10061e76(OglCrtStream*);
void __cdecl ogl_free_stream_buffer_10063997(OglCrtStream*);
void __cdecl ogl_lock_stream_10059b52(OglCrtStream*);
void __cdecl ogl_unlock_stream_10059ba4(OglCrtStream*);
void __cdecl ogl_lock_stream_index_10059b81(std::int32_t, OglCrtStream*);
void __cdecl ogl_unlock_stream_index_10059bd3(std::int32_t, OglCrtStream*);

std::int32_t __cdecl ogl_write_descriptor_10061f55(std::uint32_t, char*, std::uint32_t);
std::int32_t __cdecl ogl_commit_descriptor_10061ec2(std::uint32_t);
std::int32_t __cdecl ogl_close_descriptor_100638b7(std::uint32_t);

inline volatile std::uint8_t& ogl_stream_flag_byte(OglCrtStream* stream, unsigned byte = 0) {
    return reinterpret_cast<volatile std::uint8_t*>(&stream->flags)[byte];
}
inline LPCRITICAL_SECTION ogl_stream_lock_address(OglCrtStream* stream) {
    return reinterpret_cast<LPCRITICAL_SECTION>(reinterpret_cast<std::uint8_t*>(stream) + 0x20);
}

}
