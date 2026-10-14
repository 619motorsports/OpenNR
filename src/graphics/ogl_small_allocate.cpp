#include "ogl_small_allocation.h"

namespace nr::graphics {
// rend_ogl.dll 100606FA, 777 bytes.
void* __cdecl allocate_ogl_small_block_100606fa(std::uint32_t requested) {
    const auto count = static_cast<std::uint32_t>(ogl_small_count_101943d8);
    const auto headers = reinterpret_cast<std::uintptr_t>(ogl_small_headers_101943dc);
    const auto end = headers + count * 20;
    const auto rounded = (requested + 0x17) & 0xfffffff0u;
    const auto category = (static_cast<std::int32_t>(rounded) >> 4) - 1;
    const auto lower_mask = category < 32 ? 0xffffffffu >> (static_cast<std::uint32_t>(category) & 31) : 0;
    const auto upper_mask = category < 32 ? 0xffffffffu : 0xffffffffu >> ((static_cast<std::uint32_t>(category) - 32) & 31);
    const auto current = reinterpret_cast<std::uintptr_t>(ogl_small_current_101943d0);
    const auto eligible = [lower_mask, upper_mask](std::uintptr_t fields, unsigned lower, unsigned upper) {
        const auto high = ogl_small_word(fields, upper);
        const auto low = ogl_small_word(fields, lower);
        return ((high & upper_mask) | (low & lower_mask)) != 0;
    };
    auto header = current;
    while (header < end && !eligible(header, 0, 4)) header += 20;
    if (header == end) {
        header = headers;
        while (header < current && !eligible(header, 0, 4)) header += 20;
        if (header == current) {
            while (header < end && !ogl_small_word(header, 8)) header += 20;
            if (header == end) {
                header = headers;
                while (header < current && !ogl_small_word(header, 8)) header += 20;
                if (header == current) {
                    header = reinterpret_cast<std::uintptr_t>(create_ogl_small_region_10060a03());
                    if (!header) return nullptr;
                }
            }
            const auto selected = commit_ogl_small_group_10060ab4(reinterpret_cast<void*>(header));
            ogl_small_word(ogl_small_word(header, 16)) = static_cast<std::uint32_t>(selected);
            if (ogl_small_word(ogl_small_word(header, 16)) == 0xffffffffu) return nullptr;
        }
    }
    ogl_small_current_101943d0 = reinterpret_cast<std::uint8_t*>(header);
    const auto control = ogl_small_word(header, 16);
    auto group = ogl_small_word(control);
    if (group == 0xffffffffu || !eligible(control, 0x44 + group * 4, 0xc4 + group * 4)) {
        group = 0;
        while (!eligible(control, 0x44 + group * 4, 0xc4 + group * 4)) ++group;
    }
    const auto lists = control + group * 0x204 + 0x144;
    auto selected_mask = ogl_small_word(control, 0x44 + group * 4) & lower_mask;
    std::int32_t selected_class = 0;
    if (!selected_mask) { selected_mask = ogl_small_word(control, 0xc4 + group * 4) & upper_mask; selected_class = 32; }
    while (static_cast<std::int32_t>(selected_mask) >= 0) { selected_mask <<= 1; ++selected_class; }
    auto block = ogl_small_word(lists, static_cast<std::uint32_t>(selected_class) * 8 + 4);
    const auto remaining = ogl_small_word(block) - rounded;
    auto remainder_class = (static_cast<std::int32_t>(remaining) >> 4) - 1;
    if (remainder_class > 63) remainder_class = 63;
    if (remainder_class != selected_class) {
        const auto next = ogl_small_word(block, 4);
        if (next == ogl_small_word(block, 8)) {
            const auto upper = selected_class >= 32;
            const auto bit = ~(0x80000000u >> ((static_cast<std::uint32_t>(selected_class) - (upper ? 32 : 0)) & 31));
            ogl_small_word(control, (upper ? 0xc4 : 0x44) + group * 4) &= bit;
            const auto old = ogl_small_byte(control, static_cast<std::uint32_t>(selected_class) + 4);
            const auto value = static_cast<std::uint8_t>(old - 1);
            ogl_small_byte(control, static_cast<std::uint32_t>(selected_class) + 4) = value;
            if (!value) ogl_small_word(header, upper ? 4 : 0) &= bit;
        }
        auto previous = ogl_small_word(block, 8);
        auto following = ogl_small_word(block, 4);
        ogl_small_word(previous, 4) = following;
        following = ogl_small_word(block, 4);
        previous = ogl_small_word(block, 8);
        ogl_small_word(following, 8) = previous;
        if (remaining) {
            const auto head = lists + static_cast<std::uint32_t>(remainder_class) * 8;
            ogl_small_word(block, 4) = ogl_small_word(head, 4);
            ogl_small_word(block, 8) = head;
            ogl_small_word(head, 4) = block;
            following = ogl_small_word(block, 4);
            ogl_small_word(following, 8) = block;
            following = ogl_small_word(block, 4);
            if (following == ogl_small_word(block, 8)) {
                const auto old = ogl_small_byte(control, static_cast<std::uint32_t>(remainder_class) + 4);
                const auto upper = remainder_class >= 32;
                ogl_small_byte(control, static_cast<std::uint32_t>(remainder_class) + 4) = static_cast<std::uint8_t>(old + 1);
                const auto bit = 0x80000000u >> ((static_cast<std::uint32_t>(remainder_class) - (upper ? 32 : 0)) & 31);
                if (!old) ogl_small_word(header, upper ? 4 : 0) |= bit;
                ogl_small_word(control, (upper ? 0xc4 : 0x44) + group * 4) |= bit;
            }
        }
    }
    if (remaining) {
        ogl_small_word(block) = remaining;
        ogl_small_word(block + remaining - 4) = remaining;
    }
    block += remaining;
    ogl_small_word(block) = rounded + 1;
    ogl_small_word(block + rounded - 4) = rounded + 1;
    const auto old = ogl_small_word(lists);
    ogl_small_word(lists) = old + 1;
    if (!old && header == ogl_small_field_101943d4 && group == ogl_small_group_101943cc) ogl_small_field_101943d4 &= 0;
    ogl_small_word(control) = group;
    return reinterpret_cast<void*>(block + 4);
}
}
