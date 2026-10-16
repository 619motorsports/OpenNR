#include "ogl_crt_output.h"

namespace nr::graphics {

// rend_ogl.dll 1005C6FC, 280 bytes. The actual stream argument becomes the write count.
__declspec(noinline) std::uint32_t __cdecl ogl_flush_character_1005c6fc(std::uint32_t, OglCrtStream*) {
    volatile std::uint32_t* packet;
    __asm {
        lea eax, [ebp + 8]
        mov packet, eax
    }
    auto stream = reinterpret_cast<OglCrtStream*>(packet[1]);
    auto flags = stream->flags;
    const auto descriptor = static_cast<std::uint32_t>(stream->descriptor);
    if (!(flags & 0x82u) || (flags & 0x40u)) {
        stream->flags = flags | 0x20u;
        return 0xffffffffu;
    }
    if (flags & 1u) {
        stream->count &= 0;
        if (!(flags & 0x10u)) {
            stream->flags = flags | 0x20u;
            return 0xffffffffu;
        }
        auto base = stream->base;
        flags &= ~1u;
        stream->cursor = base;
        stream->flags = flags;
    }
    flags = stream->flags;
    stream->count &= 0;
    packet[1] &= 0;
    flags = (flags & ~0x10u) | 2u;
    stream->flags = flags;
    if (!(flags & 0x10cu)) {
        bool allocate = true;
        if (stream == &ogl_static_streams_100724d8[1] || stream == &ogl_static_streams_100724d8[2])
            allocate = ogl_descriptor_terminal_10061ce2(descriptor) == 0;
        if (allocate) ogl_allocate_stream_buffer_1006221d(stream);
    }
    std::uint32_t expected;
    if (*reinterpret_cast<volatile std::uint16_t*>(&stream->flags) & 0x108u) {
        auto base = stream->base;
        expected = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(stream->cursor) - reinterpret_cast<std::uintptr_t>(base));
        stream->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(base) + 1u);
        stream->count = static_cast<std::int32_t>(stream->word_18 - 1u);
        if (static_cast<std::int32_t>(expected) > 0) {
            packet[1] = static_cast<std::uint32_t>(ogl_write_descriptor_10061f55(descriptor, base, expected));
        } else {
            auto entry = descriptor == 0xffffffffu
                ? reinterpret_cast<volatile std::uint8_t*>(ogl_bad_descriptor_10072968)
                : reinterpret_cast<volatile std::uint8_t*>(ogl_descriptor_entry(descriptor));
            if (entry[4] & 0x20u) ogl_seek_descriptor_10062145(descriptor, 0, 2);
        }
        auto destination = stream->base;
        *reinterpret_cast<volatile std::uint8_t*>(destination) = *reinterpret_cast<volatile std::uint8_t*>(packet);
    } else {
        expected = 1;
        packet[1] = static_cast<std::uint32_t>(ogl_write_descriptor_10061f55(
            descriptor, reinterpret_cast<char*>(const_cast<std::uint32_t*>(packet)), expected));
    }
    if (packet[1] != expected) {
        stream->flags |= 0x20u;
        return 0xffffffffu;
    }
    volatile std::uint32_t character = packet[0];
    return character & 0xffu;
}

}
