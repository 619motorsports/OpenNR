#pragma once

#include <cstdint>

namespace legacy_crt {

// Bink 3002ECE1; SierraUp 00490942. Quoted argv[0] consumes a DBCS trail only when writing.
template <class IsLeadByte>
void parse_arguments(const char* cursor, char** argv, char* output, std::uint32_t& slots,
                     std::uint32_t& bytes, IsLeadByte is_lead_byte) {
    slots = 1;
    bytes = 0;
    const auto space = [](char c) { return c == ' ' || c == '\t'; };
    const auto emit = [&](char c) { if (output) *output++ = c; ++bytes; };
    if (argv) *argv++ = output;

    if (*cursor == '"') {
        for (++cursor; *cursor && *cursor != '"'; ++cursor) {
            if (is_lead_byte(*cursor)) {
                ++bytes;
                if (output) *output++ = *cursor++;
            }
            emit(*cursor);
        }
        emit('\0');
        if (*cursor == '"') ++cursor;
    } else {
        char c;
        do {
            c = *cursor++;
            emit(c);
            if (is_lead_byte(c)) emit(*cursor++);
        } while (c && !space(c));
        if (!c) --cursor;
        else if (output) output[-1] = '\0';
    }

    bool quoted = false;
    for (;;) {
        while (space(*cursor)) ++cursor;
        if (!*cursor) break;
        if (argv) *argv++ = output;
        ++slots;
        for (;;) {
            bool emit_byte = true;
            std::uint32_t slashes = 0;
            while (*cursor == '\\') { ++slashes; ++cursor; }
            if (*cursor == '"') {
                if (!(slashes & 1)) {
                    if (quoted && cursor[1] == '"') ++cursor;
                    else emit_byte = false;
                    quoted = !quoted;
                }
                slashes /= 2;
            }
            while (slashes) { emit('\\'); --slashes; }
            if (!*cursor || (!quoted && space(*cursor))) break;
            if (emit_byte) {
                if (is_lead_byte(*cursor)) emit(*cursor++);
                emit(*cursor);
            }
            ++cursor;
        }
        emit('\0');
    }
    if (argv) *argv = nullptr;
    ++slots;
}

} // namespace legacy_crt
