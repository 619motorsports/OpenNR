#include "ogl_heap_realloc.h"

namespace nr::graphics {
// rend_ogl.dll 100614C9, 169 bytes.
int __cdecl resize_ogl_legacy_block_100614c9(void* owner, std::uint32_t page, void* marker, std::uint32_t requested) {
    const auto address = reinterpret_cast<std::uintptr_t>(marker);
    const auto old = ogl_small_byte(address);
    const auto region = reinterpret_cast<std::uintptr_t>(owner);
    const auto delta = page - ogl_small_word(region, 16);
    const auto index = static_cast<std::int32_t>(delta) >> 12;
    const auto pair = region + 24 + static_cast<std::uint32_t>(index) * 8;
    if (requested < old) {
        ogl_small_byte(address) = static_cast<std::uint8_t>(requested);
        ogl_small_word(pair) += static_cast<std::uint32_t>(old) - requested;
        ogl_small_word(pair, 4) = 0xf1;
        return 1;
    }
    if (requested == old) return 0;
    const auto end = address + requested;
    if (page + 0xf8 < end) return 0;
    auto scan = address + old;
    while (scan < end && !ogl_small_byte(scan)) ++scan;
    if (scan != end) return 0;
    ogl_small_byte(address) = static_cast<std::uint8_t>(requested);
    const auto cursor = ogl_small_word(page);
    if (address <= cursor && cursor < end) {
        if (end < page + 0xf8) {
            std::uint32_t count = 0;
            ogl_small_word(page) = end;
            while (!ogl_small_byte(end + count)) ++count;
            ogl_small_word(page, 4) = count;
        } else {
            ogl_small_word(page, 4) &= 0;
            ogl_small_word(page) = page + 8;
        }
    }
    ogl_small_word(pair) += static_cast<std::uint32_t>(old) - requested;
    return 1;
}
}
