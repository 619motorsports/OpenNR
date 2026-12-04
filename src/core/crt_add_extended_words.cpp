#include "crt_float_producer.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D8567..006D85C4, 94 bytes. Read each source word before its destination word.
__declspec(noinline) std::uint32_t __cdecl crt_add_extended_words_006d8567(
    std::uint32_t* volatile destination_home, const std::uint32_t* volatile source_home) {
    auto* destination = static_cast<volatile std::uint32_t*>(destination_home);
    auto* source = static_cast<const volatile std::uint32_t*>(source_home);
    auto source_word = source[0];
    auto destination_word = destination[0];
    auto carry = crt_add_mantissa_word_006d8546(destination_word, source_word, const_cast<std::uint32_t*>(destination));
    if (carry != 0) {
        destination_word = destination[1];
        carry = crt_add_mantissa_word_006d8546(destination_word, 1, const_cast<std::uint32_t*>(destination + 1));
        if (carry != 0) destination[2] = destination[2] + 1u;
    }
    source_word = source[1];
    destination_word = destination[1];
    carry = crt_add_mantissa_word_006d8546(destination_word, source_word, const_cast<std::uint32_t*>(destination + 1));
    if (carry != 0) destination[2] = destination[2] + 1u;
    source_word = source[2];
    destination_word = destination[2];
    return crt_add_mantissa_word_006d8546(destination_word, source_word, const_cast<std::uint32_t*>(destination + 2));
}
#pragma optimize("", on)

}
