#include "crt_formatted_output.h"

#include <cstring>

namespace nr2003::core {

// 006CC4AC queues the new byte even if writing the old buffer fails.
std::int32_t __cdecl crt_flush_character_006cc4ac(std::int32_t byte, CrtStream* stream) {
    auto& fields = *static_cast<volatile CrtStream*>(stream);
    auto flags = fields.flags;
    const auto descriptor = fields.descriptor;
    if (!(flags & 0x82) || (flags & 0x40)) {
        fields.flags = flags | 0x20;
        return -1;
    }
    if (flags & 1) {
        fields.remaining = 0;
        if (!(flags & 0x10)) {
            fields.flags = flags | 0x20;
            return -1;
        }
        fields.current = fields.buffer;
        fields.flags = flags & ~1u;
    }

    flags = (fields.flags & ~0x10u) | 2;
    fields.remaining = 0;
    fields.flags = flags;
    if (!(flags & 0x10c) &&
        ((stream != &crt_static_streams_0075cc90[1] && stream != &crt_static_streams_0075cc90[2]) ||
         !crt_descriptor_is_tty_006d711b(descriptor))) {
        crt_allocate_stream_buffer_006d646f(stream);
    }

    std::int32_t requested;
    std::int32_t written;
    if (fields.flags & 0x108) {
        auto* const buffer = fields.buffer;
        const auto offset = reinterpret_cast<std::uintptr_t>(fields.current) - reinterpret_cast<std::uintptr_t>(buffer);
        requested = static_cast<std::int32_t>(offset);
        fields.current = buffer + 1;
        std::uint32_t capacity;
        std::memcpy(&capacity, stream->unknown_14 + 4, sizeof capacity);
        fields.remaining = static_cast<std::int32_t>(capacity - 1u);
        written = 0;
        if (requested > 0) {
            written = crt_write_descriptor_006d3dac(descriptor, buffer, static_cast<std::uint32_t>(requested));
        } else {
            const auto& entry = descriptor == -1 ? crt_bad_descriptor_0075da60 :
                crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31];
            if (entry.flags & 0x20) crt_seek_descriptor_006d46fa(descriptor, 0, FILE_END);
        }
        *fields.buffer = static_cast<std::uint8_t>(byte);
    } else {
        requested = 1;
        written = crt_write_descriptor_006d3dac(descriptor, &byte, 1);
    }
    if (written == requested) return static_cast<std::uint8_t>(byte);
    fields.flags |= 0x20;
    return -1;
}

}
