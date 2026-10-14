#include "ogl_small_lifetime.h"

namespace nr::graphics {
// rend_ogl.dll 10060BAF, 758 bytes.
int __cdecl resize_ogl_small_block_10060baf(void* region, void* pointer, std::uint32_t requested) {
    const auto header = reinterpret_cast<std::uintptr_t>(region);
    const auto address = reinterpret_cast<std::uintptr_t>(pointer);
    const auto rounded = (requested + 0x17) & 0xfffffff0u;
    const auto group = (address - ogl_small_word(header, 12)) >> 15;
    const auto control = ogl_small_word(header, 16);
    const auto lists = control + group * 0x204 + 0x144;
    const auto size = ogl_small_word(address - 4) - 1;
    const auto next_block = address + size - 4;
    const auto next_size = ogl_small_word(next_block);
    if (static_cast<std::int32_t>(rounded) > static_cast<std::int32_t>(size)) {
        if ((next_size & 1) || static_cast<std::int32_t>(rounded) > static_cast<std::int32_t>(next_size + size)) return 0;
        ogl_small_erase(header, control, group, ogl_small_free_class(next_size), next_block);
        const auto remainder = next_size + size - rounded;
        if (static_cast<std::int32_t>(remainder) > 0) {
            const auto block = address + rounded - 4;
            ogl_small_insert(header, control, group, ogl_small_free_class(remainder), lists, block);
            ogl_small_word(block) = remainder;
            ogl_small_word(block + remainder - 4) = remainder;
        }
        ogl_small_word(address - 4) = rounded + 1;
        ogl_small_word(address + rounded - 8) = rounded + 1;
    } else if (static_cast<std::int32_t>(rounded) < static_cast<std::int32_t>(size)) {
        auto remainder = size - rounded;
        ogl_small_word(address - 4) = rounded + 1;
        const auto block = address + rounded - 4;
        ogl_small_word(block - 4) = rounded + 1;
        if (!(next_size & 1)) {
            ogl_small_erase(header, control, group, ogl_small_free_class(next_size), next_block);
            remainder += next_size;
        }
        ogl_small_insert(header, control, group, ogl_small_free_class(remainder), lists, block);
        ogl_small_word(block) = remainder;
        ogl_small_word(block + remainder - 4) = remainder;
    }
    return 1;
}
}
