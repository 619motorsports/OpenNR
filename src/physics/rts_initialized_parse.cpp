#include "rts_initialized_loader.h"

namespace nr::physics {
namespace {

std::uint8_t byte_at(const char* text) {
    return *reinterpret_cast<const volatile std::uint8_t*>(text);
}

bool space(std::uint8_t character) {
    return rts_profile_isspace_10016a3f(static_cast<std::int8_t>(character)) != 0;
}

}

// rts.dll 10011910, 136 bytes. Destructive trimming precedes validation and initialized-tree lookup.
void* __cdecl rts_parse_initialized_section_10011910(void* tree, char* text) {
    if (text == nullptr || byte_at(text) != '[') return nullptr;
    auto* start = text + 1;
    auto character = byte_at(start);
    while (character != 0 && space(character)) {
        character = byte_at(start + 1);
        ++start;
    }
    character = byte_at(start);
    auto* cursor = start;
    auto* last = start;
    while (character != 0) {
        if (character == ']') goto found;
        if (!space(character)) last = cursor;
        character = byte_at(cursor + 1);
        ++cursor;
    }
    if (byte_at(cursor) != ']') return nullptr;
found:
    *reinterpret_cast<volatile std::uint8_t*>(last + 1) = 0;
    if (rts_valid_profile_name_100108b0(start) == 0) return nullptr;
    return rts_find_profile_section_10011180(tree, start);
}

// rts.dll 10011790, 216 bytes. The real tokenizer cursor remains shared with reentrant callbacks.
void __cdecl rts_parse_profile_text_10011790(std::int32_t file_id, char* text, std::uint32_t mode) {
    if (*reinterpret_cast<volatile std::uint8_t*>(&rts_profiles_initialized_1004ce74) == 0) {
        rts_parse_deferred_text_100116c0(file_id, text, mode);
        return;
    }
    auto* tree = rts_find_profile_file_100110f0(file_id);
    if (tree == nullptr) return;
    void* section = nullptr;
    auto* line = rts_strtok_10017b04(text, rts_initialized_first_line_1002bb06);
    while (line != nullptr) {
        auto* comment = line;
        auto character = byte_at(comment);
        while (character != 0) {
            if (character == ';') {
                *reinterpret_cast<volatile std::uint8_t*>(comment) = 0;
                break;
            }
            character = byte_at(comment + 1);
            ++comment;
        }
        const auto skipped = rts_strspn_10017bb0(line, rts_initialized_space_set_1002bb08);
        std::uint32_t length = 0;
        while (byte_at(line + length) != 0) ++length;
        if (skipped != length) {
            auto* content = line + skipped;
            const auto first = byte_at(content);
            if (first != ';') {
                if (first == '[')
                    section = rts_parse_initialized_section_10011910(tree, content);
                else if (section != nullptr)
                    rts_parse_initialized_assignment_10011a50(section, content, mode);
            }
        }
        line = rts_strtok_10017b04(nullptr, rts_initialized_next_line_1002bb10);
    }
}

}
