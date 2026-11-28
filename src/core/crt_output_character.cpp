#include "crt_formatted_output.h"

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
