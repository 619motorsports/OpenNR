#include "ogl_crt_input.h"
#include "ogl_crt_output.h"

namespace nr::graphics {
// rend_ogl.dll 100623AF..1006248A. See docs/graphics.md.
std::uint32_t __cdecl ogl_refill_character_100623af(OglCrtStream* stream) {
    auto flags = stream->flags;
    if (!(flags & 0x83u) || (flags & 0x40u)) return 0xffffffffu;
    if (flags & 2u) {
        stream->flags = flags | 0x20u;
        return 0xffffffffu;
    }
    flags |= 1u;
    stream->flags = flags;
    if (!(flags & 0x10cu)) ogl_allocate_stream_buffer_1006221d(stream);
    else stream->cursor = stream->base;
    const auto size = stream->word_18;
    auto* const buffer = stream->base;
    const auto descriptor = static_cast<std::uint32_t>(stream->descriptor);
    auto count = ogl_read_descriptor_10063b04(descriptor, buffer, size);
    stream->count = count;
    if (count == 0 || count == -1) {
        stream->flags = stream->flags | (count == 0 ? 0x10u : 0x20u);
        stream->count = 0;
        return 0xffffffffu;
    }
    flags = stream->flags;
    if (!(flags & 0x82u)) {
        const auto file = static_cast<std::uint32_t>(stream->descriptor);
        const auto* const entry = file == 0xffffffffu
            ? reinterpret_cast<const OglDescriptorEntry*>(ogl_bad_descriptor_10072968)
            : ogl_descriptor_entry(file);
        if ((entry->flags & 0x82u) == 0x82u) stream->flags = flags | 0x2000u;
    }
    if (stream->word_18 == 0x200u) {
        flags = stream->flags;
        if ((flags & 8u) && !(flags & 0x400u)) stream->word_18 = 0x1000u;
    }
    auto* const cursor = reinterpret_cast<const volatile std::uint8_t*>(stream->cursor);
    count = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1u);
    stream->count = count;
    const auto character = *cursor;
    stream->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(cursor) + 1u);
    return character;
}
}
