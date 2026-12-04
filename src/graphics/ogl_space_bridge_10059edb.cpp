#include "ogl_space_bridge_10059edb.h"

namespace nr::graphics {
// rend_ogl.dll 10059EDB..10059F02.
std::uint32_t __cdecl classify_ogl_space_10059edb(int character) {
    if (static_cast<const volatile std::int32_t&>(ogl_multibyte_width_10072bac) > 1)
        return classify_ogl_character_1005d34b(character, 8);
    const auto* const classes = static_cast<const unsigned short* const volatile&>(ogl_character_types_100729a0);
    return static_cast<const volatile unsigned short*>(classes)[character] & 8u;
}
}
