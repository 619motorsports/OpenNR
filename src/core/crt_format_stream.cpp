#include "crt_formatted_output.h"
#include "crt_math_startup.h"
#include "crt_narrow_format_engine.h"

namespace nr2003::core {

// Main 006CC5C4. Keep the Main stream and locale owners.
std::int32_t __cdecl crt_format_stream_006cc5c4(CrtStream* stream, const char* format, const void* arguments) {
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
}

}
