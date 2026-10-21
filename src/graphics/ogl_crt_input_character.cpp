#include "ogl_crt_input.h"
#include "ogl_space_bridge_10059edb.h"

namespace nr::graphics {
// rend_ogl.dll 1005D270..1005D289. See docs/graphics.md.
std::uint32_t __cdecl ogl_input_character_1005d270(OglCrtStream* stream) {
    const auto count = static_cast<std::int32_t>(static_cast<std::uint32_t>(stream->count) - 1u);
    stream->count = count;
    if (count < 0) return ogl_refill_character_100623af(stream);
    auto* const cursor = reinterpret_cast<const volatile std::uint8_t*>(stream->cursor);
    const auto character = *cursor;
    stream->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(cursor) + 1u);
    return character;
}

// rend_ogl.dll 1005D28A..1005D2A0. Its actual callers discard EAX.
void __cdecl ogl_return_character_1005d28a(std::uint32_t character, OglCrtStream* stream) {
    if (character != 0xffffffffu) ogl_unget_character_1006248b(character, stream);
}

// rend_ogl.dll 1005D2A1..1005D2C4. Count every sample, including the terminating byte.
std::uint32_t __cdecl ogl_skip_space_1005d2a1(volatile std::int32_t* count, OglCrtStream* stream) {
    std::uint32_t character;
    do {
        *count = static_cast<std::int32_t>(static_cast<std::uint32_t>(*count) + 1u);
        character = ogl_input_character_1005d270(stream);
    } while (classify_ogl_space_10059edb(static_cast<std::int32_t>(character)) != 0);
    return character;
}

// rend_ogl.dll 1005D239..1005D26F. The caller supplies an already-classified hexadecimal byte.
std::uint32_t __cdecl ogl_scan_digit_1005d239(std::uint32_t character) {
    std::uint32_t digit;
    if (*reinterpret_cast<const volatile std::int32_t*>(&ogl_multibyte_width_10072bac) < 2) {
        const auto* table = ogl_character_types_100729a0;
        digit = *reinterpret_cast<const volatile std::uint8_t*>(table + static_cast<std::int32_t>(character)) & 4u;
    } else digit = classify_ogl_character_1005d34b(static_cast<std::int32_t>(character), 4u);
    return digit ? character : (character & ~0x20u) - 7u;
}
}
