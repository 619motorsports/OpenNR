#pragma once

#include "rts_public_compressed.h"
#include "../menus/rts_streaming_source.h"

namespace nr::physics {

std::uint32_t __cdecl rts_file_write_compressed_100031a0(void*, const void*, std::uint32_t, std::uint32_t*);
std::uint32_t __cdecl rts_public_implode_write_10003220(const void*, std::uint32_t*, void*);
std::uint32_t __cdecl rts_file_write_int32_10006c70(void*, std::int32_t);
std::uint32_t __cdecl rts_file_write_uint32_10006cd0(void*, std::uint32_t);
std::uint32_t __cdecl rts_piff_pad_1000d330(void*);
std::uint32_t __cdecl rts_piff_header_1000d370(void*, std::uint32_t, std::uint32_t, std::int32_t);
std::uint32_t __cdecl rts_piff_start_1000d3c0(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl rts_piff_end_1000d3f0(void*, const void*);
std::uint32_t __cdecl rts_piff_write_1000d460(void*, std::uint32_t, std::uint32_t, std::int32_t, const void*);

}
