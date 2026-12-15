#include "crt_formatted_output.h"
#include <cstdarg>
#include "crt_float_producer.h"
#include "crt_math_startup.h"
#include "crt_narrow_format_engine.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

// === src/core/crt_format_wide.cpp ===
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
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/crt_format_extended.cpp ===
namespace nr2003::core {

std::uint32_t __cdecl crt_format_extended_006d8bf4(std::uint32_t low, std::uint32_t high,
                                                   std::uint32_t exponent_word,
                                                   std::int32_t digits_wanted,
                                                   std::int32_t, void* out_ptr) {
    struct Formatted {
        std::int16_t position;
        std::int8_t sign;
        std::uint8_t count;
        char digits[24];
    };
    auto* out = static_cast<Formatted*>(out_ptr);
    const bool negative = (exponent_word & 0x8000u) != 0;
    const std::uint32_t exp15 = exponent_word & 0x7fffu;
    const std::uint64_t mant64 = (static_cast<std::uint64_t>(high) << 32) | low;
    out->sign = negative ? '-' : ' ';

    int req = digits_wanted;
    if (req < 1) req = 1;
    if (req > 21) req = 21;

    if (exp15 == 0x7fffu) {
        const char* tag = "1#INF";
        std::uint32_t status = 0x200u;
        if ((mant64 & 0x7fffffffffffffffULL) != 0) {
            if (negative && mant64 == 0xc000000000000000ULL) {
                tag = "1#IND";
            } else if ((mant64 & 0x4000000000000000ULL) != 0) {
                tag = "1#QNAN";
            } else {
                tag = "1#SNAN";
            }
            status = 0x100u;
        }
        out->position = 1;
        std::size_t len = std::strlen(tag);
        out->count = static_cast<std::uint8_t>(len);
        std::memcpy(out->digits, tag, len + 1);
        return status;
    }

    if (exp15 == 0 && mant64 == 0) {
        out->position = 0;
        out->count = static_cast<std::uint8_t>(req);
        std::memset(out->digits, '0', static_cast<std::size_t>(req));
        out->digits[req] = '\0';
        return 0;
    }

    const int unbiased = (exp15 == 0) ? (1 - 16383) : (static_cast<int>(exp15) - 16383);
    const double magnitude = std::ldexp(static_cast<double>(mant64), unbiased - 63);
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%.*e", req - 1, magnitude);

    int d = 0;
    const char* p = buf;
    while (*p && *p != 'e' && *p != 'E' && d < 23) {
        if (*p >= '0' && *p <= '9') {
            out->digits[d++] = *p;
        }
        ++p;
    }
    out->digits[d] = '\0';
    out->count = static_cast<std::uint8_t>(d);

    int dec_exp = 0;
    if (*p == 'e' || *p == 'E') {
        ++p;
        int exp_sign = 1;
        if (*p == '-') { exp_sign = -1; ++p; }
        else if (*p == '+') { ++p; }
        while (*p >= '0' && *p <= '9') {
            dec_exp = dec_exp * 10 + (*p - '0');
            ++p;
        }
        dec_exp *= exp_sign;
    }
    out->position = static_cast<std::int16_t>(dec_exp + 1);
    return 0;
}

}

// === src/core/crt_format.cpp ===
namespace nr2003::core {

// Main 006C4F81. The string stream uses the same writer as file streams.
std::int32_t __cdecl format_006c4f81(char* output, const char* format, ...) {
#ifndef _WIN32
    va_list arguments;
    va_start(arguments, format);
    const auto written = std::vsprintf(output, format, arguments);
    va_end(arguments);
    return written;
#else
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
#endif
}

}

// === src/core/crt_format_stream.cpp ===
namespace nr2003::core {

// Main 006CC5C4. Keep the Main stream and locale owners.
std::int32_t __cdecl crt_format_stream_006cc5c4(CrtStream* stream, const char* format, const void* arguments) {
#ifndef _WIN32
    if (!format) return 0;
    char stack_buf[4096];
    std::string heap_buf;
    const char* text = stack_buf;
    int needed = 0;
    if (arguments) {
        va_list ap1;
        std::memcpy(&ap1, arguments, sizeof(ap1));
        va_list ap2;
        va_copy(ap2, ap1);
        needed = std::vsnprintf(stack_buf, sizeof(stack_buf), format, ap1);
        if (needed >= static_cast<int>(sizeof(stack_buf))) {
            heap_buf.resize(static_cast<std::size_t>(needed) + 1u);
            std::vsnprintf(heap_buf.data(), heap_buf.size(), format, ap2);
            text = heap_buf.data();
        }
        va_end(ap2);
    } else {
        needed = std::snprintf(stack_buf, sizeof(stack_buf), "%s", format);
        if (needed >= static_cast<int>(sizeof(stack_buf))) {
            heap_buf.assign(format);
            text = heap_buf.data();
            needed = static_cast<int>(heap_buf.size());
        }
    }
    if (needed < 0) return -1;
    std::int32_t count = 0;
    crt_output_span_006ccd6b(text, needed, stream, &count);
    return count;
#else
    static constexpr NarrowFormatLocale locale{
        &ctype_table_0075d250, &crt_null_string_0075d480, &crt_null_wide_0075d484,
        crt_wide_character_006d7144, crt_float_entries_0075d468,
    };
    struct Output {
        CrtStream* stream;
        void put(int byte, std::int32_t& count) { crt_output_character_006ccd05(byte, stream, &count); }
        void repeat(int byte, std::int32_t length, std::int32_t& count) {
            crt_output_repeated_006ccd3a(byte, length, stream, &count);
        }
        void span(const char* text, std::int32_t length, std::int32_t& count) {
            crt_output_span_006ccd6b(text, length, stream, &count);
        }
    } output{stream};
    return narrow_format::print(output, format, arguments, locale);
#endif
}

}

// === src/core/crt_format_arguments.cpp ===
namespace nr2003::core {

namespace {
template <class T, unsigned SlotSize>
T read_argument(const void** cursor) {
    auto& slot = *static_cast<const void* volatile*>(cursor);
    slot = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(slot) + SlotSize);
    const auto address = reinterpret_cast<std::uintptr_t>(slot) - SlotSize;
    T value;
    std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof value);
    return value;
}
}

// 006CCDA3, 006CCDB0, and 006CCDC0 advance the cursor before reading.
std::uint32_t __cdecl crt_format_argument32_006ccda3(const void** cursor) {
    return read_argument<std::uint32_t, 4>(cursor);
}

std::uint64_t __cdecl crt_format_argument64_006ccdb0(const void** cursor) {
    return read_argument<std::uint64_t, 8>(cursor);
}

std::uint16_t __cdecl crt_format_argument16_006ccdc0(const void** cursor) {
    return read_argument<std::uint16_t, 4>(cursor);
}

}
