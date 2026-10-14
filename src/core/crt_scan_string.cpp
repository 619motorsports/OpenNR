#include "crt_scan.h"
#include "crt_error_text.h"

#include <cstdarg>

namespace nr2003::core {

// NR2003.exe 006C4AC9..006C4AFC, recovered sscanf.
std::int32_t __cdecl scan_006c4ac9(const char* input, const char* format, ...) {
    CrtStream stream;
    stream.flags = 0x49;
    stream.current = stream.buffer = reinterpret_cast<std::uint8_t*>(const_cast<char*>(input));
    stream.remaining = static_cast<std::int32_t>(crt_strlen_006cbb00(input));
    va_list arguments;
    va_start(arguments, format);
    const auto result = crt_scan_stream_006cb04b(&stream, format, reinterpret_cast<void* const*>(arguments));
    va_end(arguments);
    return result;
}

}
