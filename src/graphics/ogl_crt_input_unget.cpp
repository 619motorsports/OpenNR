#include "ogl_crt_input.h"
#include "ogl_crt_output.h"

namespace nr::graphics {
// rend_ogl.dll 1006248B..100624F8. See docs/graphics.md.
std::uint32_t __cdecl ogl_unget_character_1006248b(std::uint32_t character, OglCrtStream* stream) {
    if (character == 0xffffffffu) return 0xffffffffu;
    const auto flags = stream->flags;
    if (!(flags & 1u) && (!(flags & 0x80u) || (flags & 2u))) return 0xffffffffu;
    if (!stream->base) ogl_allocate_stream_buffer_1006221d(stream);
    auto cursor = reinterpret_cast<std::uintptr_t>(stream->cursor);
    if (cursor == reinterpret_cast<std::uintptr_t>(stream->base)) {
        if (stream->count != 0) return 0xffffffffu;
        stream->cursor = reinterpret_cast<char*>(cursor + 1u);
    }
    const auto string_input = ogl_stream_flag_byte(stream, 0) & 0x40u;
    stream->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(stream->cursor) - 1u);
    cursor = reinterpret_cast<std::uintptr_t>(stream->cursor);
    if (string_input) {
        if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != static_cast<std::uint8_t>(character)) {
            stream->cursor = reinterpret_cast<char*>(cursor + 1u);
            return 0xffffffffu;
        }
    } else {
        *reinterpret_cast<volatile std::uint8_t*>(cursor) = static_cast<std::uint8_t>(character);
    }
    const auto updated_flags = stream->flags;
    stream->count = static_cast<std::int32_t>(static_cast<std::uint32_t>(stream->count) + 1u);
    stream->flags = (updated_flags & ~0x10u) | 1u;
    return character & 0xffu;
}
}
