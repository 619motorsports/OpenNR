#include "crt_formatted_output.h"
#include <cstdarg>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 006C5990..006C59FE. Keep the untouched stream fields and both byte terminators.
std::int32_t __cdecl format_wide_006c5990(std::uint16_t* output, const std::uint16_t* format, ...) {
    CrtStream stream;
    auto& current = static_cast<volatile CrtStream&>(stream);
    current.buffer = reinterpret_cast<std::uint8_t*>(output);
    current.current = reinterpret_cast<std::uint8_t*>(output);
    current.flags = 0x42;
    va_list arguments;
    va_start(arguments, format);
    current.remaining = INT32_MAX;
    const auto result = crt_format_wide_stream_006cf045(&stream, format, arguments);
    va_end(arguments);
    auto remaining = static_cast<std::int32_t>(std::uint32_t(current.remaining) - 1u);
    current.remaining = remaining;
    if (remaining < 0) crt_flush_character_006cc4ac(0, &stream);
    else {
        *reinterpret_cast<volatile std::uint8_t*>(current.current) &= 0;
        current.current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(current.current) + 1u);
    }
    remaining = static_cast<std::int32_t>(std::uint32_t(current.remaining) - 1u);
    current.remaining = remaining;
    if (remaining < 0) crt_flush_character_006cc4ac(0, &stream);
    else *reinterpret_cast<volatile std::uint8_t*>(current.current) &= 0;
    return result;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
