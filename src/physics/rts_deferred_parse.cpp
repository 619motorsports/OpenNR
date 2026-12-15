#include "rts_deferred_loader.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#include <cstring>
#endif

namespace nr::physics {
namespace {

std::uint8_t byte_at(const char* text) {
    return *reinterpret_cast<const volatile std::uint8_t*>(text);
}

bool space(std::uint8_t character) {
    return rts_profile_isspace_10016a3f(static_cast<std::int8_t>(character)) != 0;
}

void terminate(char* text) {
    *reinterpret_cast<volatile std::uint8_t*>(text) = 0;
}

}

// rts.dll 0x10011870, 152 bytes. Trimming precedes validation and changes the caller's buffer.
RtsProfileValue* __cdecl rts_parse_deferred_section_10011870(
    RtsProfileValue* first, std::int32_t file_id, char* text) {
    if (text == nullptr || byte_at(text) != '[' || first == nullptr) return nullptr;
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
    terminate(last + 1);
    if (rts_valid_profile_name_100108b0(start) == 0) return nullptr;
    return rts_find_deferred_section_100110a0(first, file_id, start);
}

// rts.dll 0x100119a0, 161 bytes. Keep the actual three virtual slots and raw stack argument words.
void __cdecl rts_parse_deferred_assignment_100119a0(
    RtsProfileValue* section, char* text, std::uint32_t mode) {
    if (text == nullptr || space(byte_at(text))) return;
    auto character = byte_at(text);
    auto* cursor = text;
    auto* last = text;
    while (character != 0) {
        if (character == '=') goto found;
        if (!space(character)) last = cursor;
        character = byte_at(cursor + 1);
        ++cursor;
    }
    if (byte_at(cursor) != '=') return;
found:
    terminate(last + 1);
    if (rts_valid_profile_name_100108b0(text) == 0) return;
    const auto address = reinterpret_cast<std::uintptr_t>(section);
#ifndef _WIN32
    std::uint32_t section_token = 0;
    std::memcpy(&section_token, reinterpret_cast<const std::uint8_t*>(section) + 8, sizeof(section_token));
    const auto* section_name = nr::platform::u32_to_ptr<const char>(section_token);
#else
    const auto section_name = *reinterpret_cast<const char* volatile*>(address + 8);
#endif
    const auto file_id = *reinterpret_cast<const volatile std::int32_t*>(address + 4);
    auto* value = rts_find_deferred_value_10011310(section, file_id, section_name, text);
    if (value == nullptr) return;
    using SetValue = void (__thiscall*)(RtsProfileValue*, char*, std::uint32_t);
    using MarkValue = void (__thiscall*)(RtsProfileValue*, std::uint32_t);
#ifndef _WIN32
    auto load_table = [](RtsProfileValue* v) -> void** {
        std::uint32_t tok = 0;
        std::memcpy(&tok, v, sizeof(tok));
        return nr::platform::u32_to_ptr<void*>(tok);
    };
    auto* table = load_table(value);
    const auto parsed = static_cast<std::uint8_t>(mode) == 0 ? 1U : 0U;
    reinterpret_cast<SetValue>(table[3])(value, cursor + 1, parsed);
    table = load_table(value);
    reinterpret_cast<MarkValue>(table[9])(value, 1);
    table = load_table(value);
    reinterpret_cast<MarkValue>(table[10])(value, mode);
#else
    auto* table = *reinterpret_cast<void** volatile*>(value);
    // Native SETE AL keeps the matched pointer's upper three bytes in this stack word.
    const auto parsed = (reinterpret_cast<std::uintptr_t>(value) & 0xffffff00U) |
        (static_cast<std::uint8_t>(mode) == 0 ? 1U : 0U);
    auto set_value = reinterpret_cast<SetValue>(
        *reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(table) + 0x0c));
    set_value(value, cursor + 1, parsed);
    table = *reinterpret_cast<void** volatile*>(value);
    auto mark_file = reinterpret_cast<MarkValue>(
        *reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(table) + 0x24));
    mark_file(value, 1);
    table = *reinterpret_cast<void** volatile*>(value);
    auto mark_command_line = reinterpret_cast<MarkValue>(
        *reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(table) + 0x28));
    mark_command_line(value, mode);
#endif
}

// rts.dll 0x100116c0, 196 bytes. Native strtok state remains shared with reentrant callbacks.
void __cdecl rts_parse_deferred_text_100116c0(std::int32_t file_id, char* text, std::uint32_t mode) {
    auto** head = rts_profile_deferred_head_10010340();
    auto* first = *reinterpret_cast<RtsProfileValue* volatile*>(head);
    first = rts_find_deferred_file_10011070(first, file_id);
    if (first == nullptr) return;
    RtsProfileValue* section = nullptr;
    auto* line = rts_strtok_10017b04(text, rts_deferred_first_line_1002baf8);
    while (line != nullptr) {
        auto* comment = line;
        auto character = byte_at(comment);
        while (character != 0) {
            if (character == ';') { terminate(comment); break; }
            character = byte_at(comment + 1);
            ++comment;
        }
        const auto skipped = rts_strspn_10017bb0(line, rts_deferred_space_set_1002bafc);
        std::uint32_t length = 0;
        while (byte_at(line + length) != 0) ++length;
        if (skipped != length) {
            auto* content = line + skipped;
            const auto first_character = byte_at(content);
            if (first_character != ';') {
                if (first_character == '[')
                    section = rts_parse_deferred_section_10011870(first, file_id, content);
                else if (section != nullptr)
                    rts_parse_deferred_assignment_100119a0(section, content, mode);
            }
        }
        line = rts_strtok_10017b04(nullptr, rts_deferred_next_line_1002bb04);
    }
}

}
