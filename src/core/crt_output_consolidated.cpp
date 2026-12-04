#include "crt_formatted_output.h"

// === src/core/crt_output_character.cpp ===
namespace nr2003::core {

// Main 006CCD05. A failed write replaces the count with EOF.
void __cdecl crt_output_character_006ccd05(std::int32_t byte, CrtStream* stream, std::int32_t* count) {
    auto& fields = *static_cast<volatile CrtStream*>(stream);
    const auto remaining = static_cast<std::int32_t>(std::uint32_t(fields.remaining) - 1u);
    fields.remaining = remaining;
    bool ok;
    if (remaining < 0) ok = crt_flush_character_006cc4ac(byte, stream) != -1;
    else {
        *static_cast<volatile std::uint8_t*>(fields.current) = static_cast<std::uint8_t>(byte);
        fields.current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(fields.current) + 1u);
        ok = true;
    }
    auto* const written = static_cast<volatile std::int32_t*>(count);
    *written = ok ? static_cast<std::int32_t>(std::uint32_t(*written) + 1u) : -1;
}

}

// === src/core/crt_output_repeated.cpp ===
namespace nr2003::core {

// Main 006CCD3A. Stop after the first failed write.
void __cdecl crt_output_repeated_006ccd3a(std::int32_t byte, std::int32_t length, CrtStream* stream, std::int32_t* count) {
    for (; length > 0; --length) {
        crt_output_character_006ccd05(byte, stream, count);
        if (*static_cast<volatile std::int32_t*>(count) == -1) break;
    }
}

}

// === src/core/crt_output_span.cpp ===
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
