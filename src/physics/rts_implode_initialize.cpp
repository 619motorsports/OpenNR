#include "rts_public_compressed.h"

namespace nr::physics {
using archive_detail::field;
using archive_detail::add;

// rts.dll 10015540, 412 bytes. Preserve the native parameter captures before each work store.
__declspec(noinline) std::uint32_t __cdecl rts_implode_10015540(RtsExplodeInput, RtsExplodeOutput, void*, void*, std::uint32_t*, std::uint32_t*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    const auto input = words[0];
    const auto output = words[1];
    auto* work = reinterpret_cast<void*>(words[2]);
    auto* dictionary = reinterpret_cast<void*>(words[5]);
    field<std::uint32_t>(work, 0x9b4) = input;
    field<std::uint32_t>(work, 0x9b8) = output;
    auto* mode = reinterpret_cast<void*>(words[4]);
    const auto size = field<std::uint32_t>(dictionary);
    field<std::uint32_t>(work, 0x18) = size;
    auto* data = reinterpret_cast<void*>(words[3]);
    const auto kind = field<std::uint32_t>(mode);
    field<std::uint32_t>(work, 0x14) = kind;
    field<void*>(work, 0x9b0) = data;
    field<std::uint32_t>(work, 12) = 4;
    field<std::uint32_t>(work, 16) = 15;
    const auto capacity = field<std::uint32_t>(dictionary);
    if (capacity != 0x400) {
        if (capacity != 0x800) {
            if (capacity != 0x1000) return 1;
            ++field<std::uint32_t>(work, 12);
            field<std::uint32_t>(work, 16) |= 0x20;
        }
        ++field<std::uint32_t>(work, 12);
        field<std::uint32_t>(work, 16) |= 0x10;
    }
    const auto selection = field<std::uint32_t>(mode);
    std::uint32_t index = 0;
    if (!selection) {
        std::uint16_t code = 0;
        do {
            field<std::uint8_t>(work, index + 0x9c) = 9;
            field<std::uint16_t>(work, 2 * index + 0x3a2) = code;
            ++index;
            code = static_cast<std::uint16_t>(code + 2);
        } while (index < 0x100);
    } else {
        if (selection != 1) return 2;
        do {
            const auto length = field<std::uint8_t>(rts_implode_literal_lengths_1002bd80, index);
            field<std::uint8_t>(work, index + 0x9c) = static_cast<std::uint8_t>(length + 1);
            const auto code = field<std::uint16_t>(rts_implode_literal_codes_1002be80, 2 * index);
            field<std::uint16_t>(work, 2 * index + 0x3a2) = static_cast<std::uint16_t>(code * 2);
            ++index;
        } while (index < 0x100);
    }
    std::uint32_t token = 0;
    do {
        const auto count = 1u << (field<std::uint8_t>(rts_implode_extra_lengths_1002bd50, token) & 31);
        if (count) {
            std::uint32_t extra = 0;
            do {
                const auto extra_bits = field<std::uint8_t>(rts_implode_extra_lengths_1002bd50, token);
                const auto prefix_bits = field<std::uint8_t>(rts_implode_length_lengths_1002bd60, token);
                field<std::uint8_t>(work, index + 0x9c) = static_cast<std::uint8_t>(extra_bits + prefix_bits + 1);
                const auto shift = (field<std::uint8_t>(rts_implode_length_lengths_1002bd60, token) + 1u) & 31;
                const auto prefix = field<std::uint8_t>(rts_implode_length_codes_1002bd70, token);
                const auto code = static_cast<std::uint16_t>(((extra & 65535u) << shift) | (prefix * 2u) | 1u);
                field<std::uint16_t>(work, index * 2 + 0x3a2) = code;
                ++index;
                ++extra;
            } while (extra < (1u << (field<std::uint8_t>(rts_implode_extra_lengths_1002bd50, token) & 31)));
        }
        ++token;
    } while (token < 16);
    rts_implode_copy_10015e30(add(work, 0x5c), rts_implode_distance_codes_1002bd10, 64);
    rts_implode_copy_10015e30(add(work, 0x1c), rts_implode_distance_lengths_1002bcd0, 64);
    rts_implode_encode_100156e0(work);
    return 0;
}

}
