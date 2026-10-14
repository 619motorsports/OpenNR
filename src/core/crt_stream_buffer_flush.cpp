#include "crt_stream_state.h"

namespace nr2003::core {

// NR2003.exe 0x006D2F4A through 0x006D2FA5.
std::int32_t __cdecl crt_flush_buffer_006d2f4a(CrtStream* stream) {
    std::int32_t result = 0;
    const auto flags = stream->flags;
    if ((flags & 3) == 2 && (flags & 0x108) != 0) {
        auto* const buffer = stream->buffer;
        const auto pending = static_cast<std::int32_t>(
            reinterpret_cast<std::uintptr_t>(stream->current) -
            reinterpret_cast<std::uintptr_t>(buffer));
        if (pending > 0) {
            if (crt_write_descriptor_006d3dac(stream->descriptor, buffer, pending) == pending) {
                const auto updated_flags = stream->flags;
                if ((updated_flags & 0x80) != 0) stream->flags = updated_flags & ~2u;
            } else {
                stream->flags |= 0x20;
                result = -1;
            }
        }
    }
    auto* const buffer = stream->buffer;
    // Preserve the original count read before clearing it.
    auto* const remaining = reinterpret_cast<volatile std::int32_t*>(&stream->remaining);
    *remaining &= 0;
    stream->current = buffer;
    return result;
}

}

