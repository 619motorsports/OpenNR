#pragma once

#include "ogl_crt_stream.h"

namespace nr::graphics {
std::uint32_t __cdecl ogl_unget_character_1006248b(std::uint32_t, OglCrtStream*);
std::uint32_t __cdecl ogl_refill_character_100623af(OglCrtStream*);
std::uint32_t __cdecl ogl_input_character_1005d270(OglCrtStream*);
void __cdecl ogl_return_character_1005d28a(std::uint32_t, OglCrtStream*);
std::uint32_t __cdecl ogl_skip_space_1005d2a1(volatile std::int32_t*, OglCrtStream*);
std::uint32_t __cdecl ogl_scan_digit_1005d239(std::uint32_t);
std::int32_t __cdecl ogl_scan_multibyte_10062261(wchar_t*, const char*, std::uint32_t);
std::int32_t __cdecl ogl_scan_multibyte_lk_100622be(wchar_t*, const char*, std::uint32_t);
extern char ogl_scan_space_set_10072990[];
extern char ogl_scan_character_set_10072998[];
std::int32_t __cdecl ogl_scan_stream_1005c814(OglCrtStream*, const char*, void* const*);
std::int32_t __cdecl ogl_scan_string_10059ea7(const char*, const char*, ...);
}
