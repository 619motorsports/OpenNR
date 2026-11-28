#include "crt_formatted_output.h"
#include <cstdarg>

namespace nr2003::core {

// Main 006C4F81. The string stream uses the same writer as file streams.
std::int32_t __cdecl format_006c4f81(char* output, const char* format, ...) {
    CrtStream stream;
    auto& fields = static_cast<volatile CrtStream&>(stream);
    fields.buffer = reinterpret_cast<std::uint8_t*>(output);
    fields.current = reinterpret_cast<std::uint8_t*>(output);
    fields.flags = 0x42;
    va_list arguments;
    va_start(arguments, format);
    fields.remaining = INT32_MAX;
    const auto written = crt_format_stream_006cc5c4(&stream, format, arguments);
    va_end(arguments);
    const auto remaining = static_cast<std::int32_t>(std::uint32_t(fields.remaining) - 1u);
    fields.remaining = remaining;
    if (remaining < 0) crt_flush_character_006cc4ac(0, &stream);
    else *reinterpret_cast<volatile std::uint8_t*>(fields.current) = 0;
    return written;
}

}
