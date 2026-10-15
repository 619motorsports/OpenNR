#include "rts_native_scan.h"
#include <cstdarg>

namespace nr::physics {

// rts.dll 0x10016938, 52 bytes. Only the original four fields enter the string stream.
std::int32_t __cdecl rts_sscanf_10016938(const char* input, const char* format, ...) {
    RtsFile stream;
    stream.flags = 0x49;
    stream.base = const_cast<char*>(input);
    stream.cursor = const_cast<char*>(input);
    stream.count = static_cast<std::int32_t>(rts_strlen(input));
    va_list arguments;
    va_start(arguments, format);
    const auto result = rts_input_100192f8(&stream, format, reinterpret_cast<void* const*>(arguments));
    va_end(arguments);
    return result;
}

}
