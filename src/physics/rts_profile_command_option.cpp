#include "rts_profile_command_line.h"
#include "network/rts_message_format.h"

namespace nr::physics {
namespace {

std::uint32_t length(const char* text) {
    std::uint32_t bytes = 0;
    while (*reinterpret_cast<const volatile std::uint8_t*>(text + bytes) != 0) ++bytes;
    return bytes;
}

void append(char* output, const char* text) {
    const auto bytes = length(text) + 1u;
    auto* target = output + length(output);
    std::uint32_t offset = 0;
    for (auto words = bytes >> 2; words != 0; --words, offset += 4)
        *reinterpret_cast<volatile std::uint32_t*>(target + offset) =
            *reinterpret_cast<const volatile std::uint32_t*>(text + offset);
    for (auto tail = bytes & 3; tail != 0; --tail, ++offset)
        *reinterpret_cast<volatile std::uint8_t*>(target + offset) =
            *reinterpret_cast<const volatile std::uint8_t*>(text + offset);
}

}

// rts.dll 10011570, 326 bytes. The actual tokenizer cursor remains shared with nested profile parsing.
void __cdecl rts_profile_command_option_10011570(std::int32_t identifier, char* text) {
    char output[1024];
    auto* section = rts_strtok_10017b04(text, rts_command_section_delimiter_1002bae8);
    if (section == nullptr) return;
    const auto section_bytes = length(section) + 2u;
    if (static_cast<std::int32_t>(section_bytes) > 1023) return;
    nr2003::network::rts_format_buffer_100166e0(output, rts_command_section_format_1002baec, section);
    auto remaining = 1023u - section_bytes;
    auto* key = rts_strtok_10017b04(nullptr, rts_command_key_delimiter_1002baf2);
    if (key == nullptr) return;
    const auto key_bytes = length(key) + 1u;
    if (static_cast<std::int32_t>(key_bytes) > static_cast<std::int32_t>(remaining)) return;
    append(output, key);
    auto* end = output + length(output);
    const auto separator = *reinterpret_cast<volatile std::uint16_t*>(rts_command_assignment_separator_1002baf6);
    remaining -= key_bytes;
    *reinterpret_cast<volatile std::uint16_t*>(end) = separator;
    auto* value = rts_strtok_10017b04(nullptr, rts_command_value_delimiter_1002baf4);
    const auto value_bytes = value != nullptr ? length(value) : 0u;
    if (static_cast<std::int32_t>(value_bytes) > static_cast<std::int32_t>(remaining)) return;
    if (static_cast<std::int32_t>(value_bytes) > 0) append(output, value);
    const auto current = *reinterpret_cast<volatile std::int32_t*>(&identifier);
    rts_parse_profile_text_10011790(current, output, 1);
}

}
