#include "rts_message_format.h"
#include <cstdarg>

namespace nr2003::network {

char rts_message_number_format_1002b610[5] = "@#%d";

// rts.dll 100166E0, 82 bytes. Only four native stream fields receive initial values.
std::int32_t __cdecl rts_format_buffer_100166e0(char* output, const char* format, ...) {
    nr::physics::RtsFile stream;
    auto* target = *reinterpret_cast<char* volatile*>(&output);
    stream.base = target;
    stream.cursor = target;
    stream.flags = 0x42;
    const auto* pattern = *reinterpret_cast<const char* volatile*>(&format);
    stream.count = 0x7fffffff;
    va_list arguments;
    va_start(arguments, format);
    const auto result = rts_format_stream_10018459(&stream, pattern, arguments);
    va_end(arguments);
    const auto remaining = static_cast<std::uint32_t>(stream.count) - 1u;
    stream.count = static_cast<std::int32_t>(remaining);
    if (static_cast<std::int32_t>(remaining) >= 0) {
        auto* cursor = stream.cursor;
        *reinterpret_cast<volatile std::uint8_t*>(cursor) &= 0;
    } else {
        rts_flush_character_10018341(0, &stream);
    }
    return result;
}

}
