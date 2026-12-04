#include "crt_strings.h"

namespace nr2003::core {

void* __cdecl find_byte_006c7500(const void* buffer, std::int32_t value, std::uint32_t size) {
    if (size == 0) return nullptr;
    auto* cursor = static_cast<const volatile std::uint8_t*>(buffer);
    const auto byte = static_cast<std::uint8_t>(value);
    while ((reinterpret_cast<std::uintptr_t>(cursor) & 3) != 0) {
        if (*cursor++ == byte) return const_cast<std::uint8_t*>(cursor - 1);
        if (--size == 0) return nullptr;
    }
    const std::uint32_t repeated = byte * 0x01010101u;
    while (size >= 4) {
        const auto word = *reinterpret_cast<const volatile std::uint32_t*>(cursor);
        const auto different = word ^ repeated;
        const auto candidate = ((different + 0x7EFEFEFFu) ^ ~different) & 0x81010100u;
        cursor += 4;
        if (candidate != 0) {
            const auto candidate_word = *reinterpret_cast<const volatile std::uint32_t*>(cursor - 4);
            for (unsigned index = 0; index != 4; ++index)
                if (static_cast<std::uint8_t>(candidate_word >> (8 * index)) == byte)
                    return const_cast<std::uint8_t*>(cursor - 4 + index);
        }
        size -= 4;
    }
    while (size != 0) {
        if (*cursor++ == byte) return const_cast<std::uint8_t*>(cursor - 1);
        --size;
    }
    return nullptr;
}

}
