#include "crt_formatted_output.h"

namespace nr2003::core {

// Main 006CCD6B. Pass each byte as a signed value to the stream writer.
void __cdecl crt_output_span_006ccd6b(const char* text, std::int32_t length, CrtStream* stream, std::int32_t* count) {
    const auto* next = reinterpret_cast<const volatile std::int8_t*>(text);
    for (; length > 0; --length) {
        const auto byte = *next++;
        crt_output_character_006ccd05(byte, stream, count);
        if (*static_cast<volatile std::int32_t*>(count) == -1) break;
    }
}

}
