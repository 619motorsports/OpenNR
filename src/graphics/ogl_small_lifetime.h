#pragma once
#include "ogl_small_allocation.h"

namespace nr::graphics {
void* __cdecl move_ogl_memory_10060020(void*, const void*, std::uint32_t);
int __cdecl resize_ogl_small_block_10060baf(void*, void*, std::uint32_t);
void check_ogl_memory_move();

inline std::uint32_t ogl_small_free_class(std::uint32_t size) {
    auto category = static_cast<std::uint32_t>((static_cast<std::int32_t>(size) >> 4) - 1);
    return category > 63 ? 63 : category;
}
inline void ogl_small_erase(std::uintptr_t header, std::uintptr_t control, std::uint32_t group, std::uint32_t category, std::uintptr_t block) {
    const auto next = ogl_small_word(block, 4);
    if (next == ogl_small_word(block, 8)) {
        const auto upper = category >= 32;
        const auto bit = ~(0x80000000u >> ((category - (upper ? 32 : 0)) & 31));
        ogl_small_word(control, (upper ? 0xc4 : 0x44) + group * 4) &= bit;
        const auto old = ogl_small_byte(control, category + 4);
        const auto value = static_cast<std::uint8_t>(old - 1);
        ogl_small_byte(control, category + 4) = value;
        if (!value) ogl_small_word(header, upper ? 4 : 0) &= bit;
    }
    const auto previous = ogl_small_word(block, 8);
    const auto following = ogl_small_word(block, 4);
    ogl_small_word(previous, 4) = following;
    const auto following_again = ogl_small_word(block, 4);
    const auto previous_again = ogl_small_word(block, 8);
    ogl_small_word(following_again, 8) = previous_again;
}
inline void ogl_small_insert(std::uintptr_t header, std::uintptr_t control, std::uint32_t group, std::uint32_t category, std::uintptr_t lists, std::uintptr_t block) {
    const auto head = lists + category * 8;
    ogl_small_word(block, 4) = ogl_small_word(head, 4);
    ogl_small_word(block, 8) = head;
    ogl_small_word(head, 4) = block;
    ogl_small_word(ogl_small_word(block, 4), 8) = block;
    const auto next = ogl_small_word(block, 4);
    if (next == ogl_small_word(block, 8)) {
        const auto old = ogl_small_byte(control, category + 4);
        ogl_small_byte(control, category + 4) = static_cast<std::uint8_t>(old + 1);
        const auto upper = category >= 32;
        const auto bit = 0x80000000u >> ((category - (upper ? 32 : 0)) & 31);
        if (!old) ogl_small_word(header, upper ? 4 : 0) |= bit;
        ogl_small_word(control, (upper ? 0xc4 : 0x44) + group * 4) |= bit;
    }
}
}
