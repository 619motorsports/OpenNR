#include "rts_native_scan.h"

namespace nr::physics {

// rts.dll 0x1001e9d8, 110 bytes. A failed string pushback retains the native cursor change.
std::uint32_t __cdecl rts_ungetc_1001e9d8(std::uint32_t character, RtsFile* stream) {
    if (character == UINT32_MAX) return UINT32_MAX;
    const auto flags = stream->flags;
    if ((flags & 1) == 0 && ((flags & 0x80) == 0 || (flags & 2) != 0)) return UINT32_MAX;
    if (stream->base == nullptr) rts_getbuf_1001cc5b(stream);
    const auto initial_cursor = stream->cursor;
    if (initial_cursor == stream->base) {
        if (stream->count != 0) return UINT32_MAX;
        stream->cursor = initial_cursor + 1;
    }
    if ((*reinterpret_cast<const volatile std::uint8_t*>(&stream->flags) & 0x40) == 0) {
        --stream->cursor;
        *reinterpret_cast<volatile std::uint8_t*>(stream->cursor) = static_cast<std::uint8_t>(character);
    } else {
        --stream->cursor;
        const auto cursor = stream->cursor;
        if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != static_cast<std::uint8_t>(character)) {
            stream->cursor = cursor + 1;
            return UINT32_MAX;
        }
    }
    const auto completed_flags = stream->flags;
    stream->count = static_cast<std::int32_t>(std::uint32_t(stream->count) + 1);
    stream->flags = (completed_flags & 0xffffffef) | 1;
    return character & 0xff;
}

// rts.dll 0x1001b0ca, 220 bytes. The genuine bad-descriptor base has no guessed extent.
std::uint32_t __cdecl rts_filbuf_1001b0ca(RtsFile* stream) {
    const auto flags = stream->flags;
    if ((flags & 0x83) == 0 || (flags & 0x40) != 0) return UINT32_MAX;
    if ((flags & 2) != 0) {
        stream->flags = flags | 0x20;
        return UINT32_MAX;
    }
    stream->flags = flags | 1;
    if ((flags & 0x10c) == 0) rts_getbuf_1001cc5b(stream);
    else stream->cursor = stream->base;
    const auto capacity = stream->buffer_size;
    const auto count = rts_read_1001b1a6(stream->descriptor, stream->base, static_cast<std::uint32_t>(capacity));
    stream->count = count;
    if (count == 0 || count == -1) {
        stream->flags |= count == 0 ? 0x10 : 0x20;
        stream->count = 0;
        return UINT32_MAX;
    }
    const auto read_flags = stream->flags;
    if ((read_flags & 0x82) == 0) {
        const auto descriptor = stream->descriptor;
        const auto entry_flags = descriptor == UINT32_MAX
            ? *reinterpret_cast<const volatile std::uint8_t*>(rts_bad_lowio_1002cd08 + 4)
            : rts_lowio_entry(descriptor)->flags;
        if ((entry_flags & 0x82) == 0x82) stream->flags = read_flags | 0x2000;
    }
    if (stream->buffer_size == 0x200) {
        const auto buffer_flags = stream->flags;
        if ((buffer_flags & 8) != 0 && (buffer_flags & 0x400) == 0) stream->buffer_size = 0x1000;
    }
    const auto cursor = stream->cursor;
    stream->count = static_cast<std::int32_t>(std::uint32_t(count) - 1);
    const auto character = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
    stream->cursor = cursor + 1;
    return character;
}

// rts.dll 0x1001cc5b, 68 bytes. Allocation failure retains the two-byte stream-local buffer.
void __cdecl rts_getbuf_1001cc5b(RtsFile* stream) {
    ++rts_stream_buffer_requests_10058ba0;
    const auto allocated = static_cast<char*>(rts_profile_crt_malloc_100191be(4096));
    stream->base = allocated;
    if (allocated == nullptr) {
        stream->flags |= 4;
        stream->base = reinterpret_cast<char*>(const_cast<std::uint32_t*>(&stream->character_buffer));
        stream->buffer_size = 2;
    } else {
        stream->flags |= 8;
        stream->buffer_size = 4096;
    }
    const auto base = stream->base;
    stream->count &= 0;
    stream->cursor = base;
}

}
