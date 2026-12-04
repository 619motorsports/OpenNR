#include "ogl_first_context.h"

namespace nr::graphics {
// rend_ogl.dll 10059DF0, 62 bytes.
std::uint32_t __cdecl span_ogl_extension_10059df0(const char* input, const char* delimiters) {
    std::uint32_t bits[8]{};
    auto delimiter = reinterpret_cast<const volatile std::uint8_t*>(delimiters);
    for (auto value = *delimiter; value; value = *++delimiter)
        bits[value >> 5] |= 1u << (value & 31u);
    auto current = reinterpret_cast<const volatile std::uint8_t*>(input);
    std::uint32_t count = 0;
    for (;;) {
        const auto value = *current;
        if (!value) return count;
        ++current;
        if (bits[value >> 5] & (1u << (value & 31u))) return count;
        ++count;
    }
}

// rend_ogl.dll 1000B2D0, 111 bytes. Native callers use AL and eight stack bytes.
bool __stdcall has_ogl_extension_1000b2d0(const char* extensions, const char* token) {
    auto scan = reinterpret_cast<const volatile std::uint8_t*>(extensions);
    while (*scan) ++scan;
    const auto end = reinterpret_cast<std::uintptr_t>(scan);
    auto current = reinterpret_cast<std::uintptr_t>(extensions);
    while (current < end) {
        const auto span = span_ogl_extension_10059df0(reinterpret_cast<const char*>(current), ogl_initial_text_1006ec52);
        auto name = reinterpret_cast<const volatile std::uint8_t*>(token);
        std::uint32_t length = 0;
        while (*name++) ++length;
        if (length == span && !compare_ogl_selector_prefix_10059db0(token, reinterpret_cast<const char*>(current), span))
            return true;
        current += span + 1u;
    }
    return false;
}
}
