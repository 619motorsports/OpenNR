#include "crt_scan.h"

#include <cstring>

namespace nr2003::core {

// NR2003.exe 006CAB87..006CABF4, recovered ungetc.
std::uint32_t __cdecl crt_unget_character_006cab87(std::uint32_t character, CrtStream* stream) {
    const auto flags = stream->flags;
    if (character == UINT32_MAX || ((flags & 1) == 0 && ((flags & 0x80) == 0 || (flags & 2) != 0)))
        return UINT32_MAX;
    if (stream->buffer == nullptr) crt_allocate_stream_buffer_006d646f(stream);
    if (stream->current == stream->buffer) {
        if (stream->remaining != 0) return UINT32_MAX;
        ++stream->current;
    }
    --stream->current;
    if ((stream->flags & 0x40) == 0) *stream->current = static_cast<std::uint8_t>(character);
    else if (*stream->current != static_cast<std::uint8_t>(character)) {
        ++stream->current;
        return UINT32_MAX;
    }
    stream->remaining = static_cast<std::int32_t>(std::uint32_t(stream->remaining) + 1);
    stream->flags = (stream->flags & 0xffffffef) | 1;
    return character & 0xff;
}

// NR2003.exe 006D43E0..006D44BB, recovered _filbuf.
std::uint32_t __cdecl crt_refill_stream_006d43e0(CrtStream* stream) {
    const auto flags = stream->flags;
    if ((flags & 0x83) == 0 || (flags & 0x40) != 0) return UINT32_MAX;
    if ((flags & 2) != 0) {
        stream->flags = flags | 0x20;
        return UINT32_MAX;
    }
    stream->flags = flags | 1;
    if ((flags & 0x10c) == 0) crt_allocate_stream_buffer_006d646f(stream);
    else stream->current = stream->buffer;
    std::uint32_t capacity;
    std::memcpy(&capacity, stream->unknown_14 + 4, 4);
    const auto count = crt_read_descriptor_006d44bc(stream->descriptor, stream->buffer, capacity);
    stream->remaining = count;
    if (count == 0 || count == -1) {
        stream->flags |= count == 0 ? 0x10 : 0x20;
        stream->remaining = 0;
        return UINT32_MAX;
    }
    if ((stream->flags & 0x82) == 0) {
        const auto descriptor = stream->descriptor;
        const auto* entry = descriptor == -1 ? &crt_bad_descriptor_0075da60
            : &crt_descriptor_blocks_00faeb80[descriptor >> 5][descriptor & 31];
        if ((entry->flags & 0x82) == 0x82) stream->flags |= 0x2000;
    }
    if (capacity == 0x200 && (stream->flags & 8) != 0 && (stream->flags & 0x400) == 0) {
        capacity = 0x1000;
        std::memcpy(stream->unknown_14 + 4, &capacity, 4);
    }
    stream->remaining = static_cast<std::int32_t>(std::uint32_t(count) - 1);
    return *stream->current++;
}

}
