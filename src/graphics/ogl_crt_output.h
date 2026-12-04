#pragma once

#include "ogl_crt_lowio.h"

namespace nr::graphics {

extern OglDescriptorEntry ogl_bad_descriptor_10072968;
extern volatile std::uint32_t ogl_buffer_requests_1017a9c4;

std::uint32_t __cdecl ogl_output_character_1005c054(std::uint32_t, OglCrtStream*, volatile std::int32_t*);
std::uint32_t __cdecl ogl_repeat_character_1005c089(std::uint32_t, std::int32_t, OglCrtStream*, volatile std::int32_t*);
std::uint32_t __cdecl ogl_output_span_1005c0ba(const char*, std::int32_t, OglCrtStream*, volatile std::int32_t*);
std::uint32_t __cdecl ogl_flush_character_1005c6fc(std::uint32_t, OglCrtStream*);
std::uint32_t __cdecl ogl_descriptor_terminal_10061ce2(std::uint32_t);
char* __cdecl ogl_allocate_stream_buffer_1006221d(OglCrtStream*);
std::uint32_t __cdecl ogl_seek_descriptor_10062145(std::uint32_t, std::int32_t, std::uint32_t);

}
