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

std::uint32_t __cdecl rts_file_write_double_10006bf0(void*, double);
std::uint32_t __cdecl rts_file_write_float_10006c10(void*, float);
std::uint32_t __cdecl rts_file_write_int8_10006c30(void*, signed char);
std::uint32_t __cdecl rts_file_write_int16_10006c50(void*, short);
std::uint32_t __cdecl rts_file_write_uint8_10006c90(void*, unsigned char);
std::uint32_t __cdecl rts_file_write_uint16_10006cb0(void*, unsigned short);

}
