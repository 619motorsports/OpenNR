#include "crt_scan.h"
#include "crt_error_text.h"
#include <cstdarg>
#include "crt_float_entries.h"
#include "crt_float_producer.h"
#include <cmath>
#include <cstdlib>
#include <cstring>

// === src/core/crt_scan_data.cpp ===
namespace nr2003::core {

char crt_scan_space_set_0075d240[6] = {' ', '\t', '-', '\r', ']', '\0'};
char crt_scan_character_set_0075d248[2] = {']', '\0'};

}

// === src/core/crt_scan_primitives.cpp ===
namespace nr2003::core {

// NR2003.exe 006C4CD1..006C4CF8.
std::uint32_t __cdecl is_space_006c4cd1(std::int32_t character) {
    if (multibyte_width_0075d45c > 1) return classify_character_006cbb7b(character, 8);
    return ctype_table_0075d250[character] & 8;
}

// NR2003.exe 006CBA70..006CBAA6.
std::uint32_t __cdecl crt_scan_hex_digit_006cba70(std::uint32_t character) {
    const auto digit = multibyte_width_0075d45c > 1
        ? classify_character_006cbb7b(static_cast<std::int32_t>(character), 4)
        : ctype_table_0075d250[static_cast<std::int32_t>(character)] & 4;
    return digit ? character : (character & 0xffffffdf) - 7;
}

// NR2003.exe 006CBAA7..006CBAC0.
std::uint32_t __cdecl crt_scan_get_006cbaa7(CrtStream* stream) {
    stream->remaining = static_cast<std::int32_t>(std::uint32_t(stream->remaining) - 1);
    if (stream->remaining < 0) return crt_refill_stream_006d43e0(stream);
    return *stream->current++;
}

// NR2003.exe 006CBAC1..006CBAD7.
void __cdecl crt_scan_unget_006cbac1(std::uint32_t character, CrtStream* stream) {
    if (character != UINT32_MAX) crt_unget_character_006cab87(character, stream);
}

// NR2003.exe 006CBAD8..006CBAFB.
std::uint32_t __cdecl crt_scan_skip_space_006cbad8(std::uint32_t* consumed, CrtStream* stream) {
    std::uint32_t character;
    do {
        ++*consumed;
        character = crt_scan_get_006cbaa7(stream);
    } while (is_space_006c4cd1(static_cast<std::int32_t>(character)) != 0);
    return character;
}

}

// === src/core/crt_scan_string.cpp ===
namespace nr2003::core {

// NR2003.exe 006C4AC9..006C4AFC, recovered sscanf.
std::int32_t __cdecl scan_006c4ac9(const char* input, const char* format, ...) {
#ifndef _WIN32
    va_list arguments;
    va_start(arguments, format);
    const auto result = std::vsscanf(input, format, arguments);
    va_end(arguments);
    return result;
#else
    CrtStream stream;
    stream.flags = 0x49;
    stream.current = stream.buffer = reinterpret_cast<std::uint8_t*>(const_cast<char*>(input));
    stream.remaining = static_cast<std::int32_t>(crt_strlen_006cbb00(input));
    va_list arguments;
    va_start(arguments, format);
    const auto result = crt_scan_stream_006cb04b(&stream, format, reinterpret_cast<void* const*>(arguments));
    va_end(arguments);
    return result;
#endif
}

}

// === src/core/crt_scan_double.cpp ===
namespace nr2003::core {

void __cdecl crt_scan_double_006d6f01(double* output, const char* source) {
    alignas(4) std::uint8_t extended[12];
    const char* cursor = source;
    crt_scan_extended_006d86e7(extended, &cursor, source, 0, 0, 0, 0);
    crt_extended_to_double_006d6e5b(extended, output);
}

}

// === src/core/crt_scan_float.cpp ===
namespace nr2003::core {

void __cdecl crt_scan_float_006d6f5c(float* output, const char* source) {
    alignas(4) std::uint8_t extended[12];
    const char* cursor = source;
    crt_scan_extended_006d86e7(extended, &cursor, source, 0, 0, 0, 0);
    crt_extended_to_float_006d6e71(extended, output);
}

}

// === src/core/crt_scan_extended.cpp ===
namespace nr2003::core {

std::uint32_t __cdecl crt_scan_extended_006d86e7(void* out_ld12, const char** endptr,
                                                 const char* source, std::int32_t,
                                                 std::int32_t, std::int32_t, std::int32_t) {
    char* end = nullptr;
    const double value = source ? std::strtod(source, &end) : 0.0;
    if (endptr) *endptr = end ? end : source;

    std::uint64_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    const std::uint16_t sign = static_cast<std::uint16_t>((bits >> 63) << 15);
    const std::uint32_t exp11 = static_cast<std::uint32_t>((bits >> 52) & 0x7ffu);
    const std::uint64_t frac52 = bits & 0x000fffffffffffffULL;

    std::uint8_t ld12[12]{};
    std::uint16_t exp15 = 0;
    std::uint64_t mant64 = 0;

    if (exp11 == 0) {
        if (frac52 != 0) {
            int shift = 0;
            std::uint64_t m = frac52;
            while ((m & 0x0010000000000000ULL) == 0) {
                m <<= 1;
                ++shift;
            }
            mant64 = m << 11;
            exp15 = static_cast<std::uint16_t>(16383 - 1022 - shift);
        }
    } else if (exp11 == 0x7ffu) {
        exp15 = 0x7fffu;
        mant64 = 0x8000000000000000ULL | (frac52 << 11);
    } else {
        exp15 = static_cast<std::uint16_t>(exp11 - 1023u + 16383u);
        mant64 = 0x8000000000000000ULL | (frac52 << 11);
    }

    const std::uint16_t header = static_cast<std::uint16_t>(sign | exp15);
    std::memcpy(ld12 + 2, &mant64, sizeof(mant64));
    std::memcpy(ld12 + 10, &header, sizeof(header));
    std::memcpy(out_ld12, ld12, sizeof(ld12));
    return 0;
}

}
