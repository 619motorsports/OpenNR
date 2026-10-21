#include "ogl_crt_input.h"
#include <cstdarg>

namespace nr::graphics {
// rend_ogl.dll 10059EA7..10059EDA. Only the four native stream fields receive initial values.
std::int32_t __cdecl ogl_scan_string_10059ea7(const char* input, const char* format, ...) {
    OglCrtStream stream;
    stream.flags = 0x49;
    stream.cursor = stream.base = const_cast<char*>(input);
    stream.count = static_cast<std::int32_t>(ogl_strlen_1005d2d0(input));
    va_list arguments;
    va_start(arguments, format);
    const auto result = ogl_scan_stream_1005c814(&stream, format, reinterpret_cast<void* const*>(arguments));
    va_end(arguments);
    return result;
}
}
