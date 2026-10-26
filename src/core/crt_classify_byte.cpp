#include "crt_arguments.h"

namespace nr2003::core {

// Main 006D7587. The mask home is read again after the type-table read.
std::int32_t __cdecl crt_classify_byte_006d7587(
    std::uint32_t character, volatile std::uint32_t mask, std::uint32_t multibyte_mask) {
    const auto byte = *reinterpret_cast<volatile std::uint8_t*>(&character);
    const auto bits = *reinterpret_cast<volatile std::uint8_t*>(&multibyte_mask);
    if (static_cast<volatile std::uint8_t&>(crt_multibyte_type_00faea40[byte + 1]) & bits)
        return 1;
    if (mask == 0) return 0;
    const auto type = static_cast<volatile std::uint16_t&>(default_ctype_0075d258[byte + 1]);
    return (type & mask) != 0;
}

}
