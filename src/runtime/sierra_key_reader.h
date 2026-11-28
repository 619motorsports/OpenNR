#pragma once

#include <cstdint>
#include <cstring>

#include "sierra_integer_storage.h"

namespace sierra_detail {

template<class String>
struct KeyReader {
    String input;
    std::uint32_t cursor;
    std::uint8_t valid;
};

template<auto Grow, class String>
std::uint8_t key_byte(KeyReader<String>& reader, bool advance) {
    auto& input = reader.input;
    const auto index = reader.cursor;
    if (index >= input.length) {
        reader.valid = 0;
        return 0;
    }
    if (advance) ++reader.cursor;
    if (!input.bytes) return 0;
    if (input.bytes[-1]) Grow(input, input.length);
    input.bytes[-1] = 0;
    return static_cast<std::uint8_t>(input.bytes[index]);
}

// The sequence length is consumed, but it does not limit later reads.
template<auto Grow, class String>
void skip_key_sequence_length(KeyReader<String>& reader) {
    const auto first = key_byte<Grow>(reader, true);
    if (first < 0x80) return;
    auto bytes = first & 0x7fu;
    if (reader.input.length - reader.cursor < bytes) return;
    auto next = key_byte<Grow>(reader, true);
    while (!next && bytes > 1) {
        --bytes;
        next = key_byte<Grow>(reader, true);
    }
    if (bytes == 2) key_byte<Grow>(reader, true);
}

template<auto Grow, auto Release, auto Import, class String>
std::uint8_t read_key_integer(KeyReader<String>& reader, IntegerStorage& value) {
    if (!reader.valid || key_byte<Grow>(reader, true) != 0x02) return 0;
    unsigned length;
    if (key_byte<Grow>(reader, false) < 0x80) {
        length = key_byte<Grow>(reader, true);
    } else {
        const auto lengthBytes = key_byte<Grow>(reader, true) & 0x7fu;
        if (lengthBytes > 2) return 0;
        length = key_byte<Grow>(reader, true);
        if (lengthBytes == 2) length = (length << 8) | key_byte<Grow>(reader, true);
    }
    if (!reader.valid || reader.cursor >= reader.input.length) return 0;
    key_byte<Grow>(reader, false);
    const auto allocator = static_cast<std::uint8_t>(length);
    while (length && !key_byte<Grow>(reader, false)) {
        ++reader.cursor;
        --length;
    }

    struct Payload {
        String bytes;
        explicit Payload(std::uint8_t allocator) : bytes{allocator, nullptr, 0, 0} {}
        ~Payload() { Release(bytes); }
    } payload(allocator);
    auto& bytes = payload.bytes;
    if (length) {
        Grow(bytes, length);
        std::memset(bytes.bytes, 0, length);
        bytes.length = length;
        bytes.bytes[length] = '\0';
        for (unsigned i = 0; i < length; ++i) bytes.bytes[i] = static_cast<char>(key_byte<Grow>(reader, true));
    }
    // An EOF during the payload still updates the integer.
    Import(value, bytes);
    return reader.valid;
}

} // namespace sierra_detail
