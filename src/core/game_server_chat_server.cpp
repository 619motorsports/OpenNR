#include <cstdint>
#include <cstring>

namespace nr2003::server {

std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
std::int32_t __cdecl scan_006c45d9(const char *, const char *, ...);
extern char car_number_format_00722544[4];
extern char car_number_format_0072253c[7];
extern char car_number_format_00722534[6];
extern char car_number_format_0072252c[5];

char server_chat_scan_pattern_00751378[22] = "%%02x(#%%[^)]) %%[^\x01]";

// Server 005B5B40..005B5C99.
std::uint32_t __cdecl decode_server_chat_005b5b40(
    void *car_out, void *flags_out, char *text_out, std::int32_t text_capacity,
    const char *input) {
    if (static_cast<std::int32_t>(std::strlen(input)) >= text_capacity) {
        return 0;
    }
    char pattern[32];
    char number_text[24];
    std::uint32_t flags = 0;
    format_006c4a91(pattern, server_chat_scan_pattern_00751378);
    if (scan_006c45d9(input, pattern, &flags, number_text, text_out) != 3) {
        return 0;
    }
    text_out[text_capacity - 1] = '\0';

    char *const formats[4] = {
        car_number_format_00722544,
        car_number_format_0072253c,
        car_number_format_00722534,
        car_number_format_0072252c,
    };
    const char *cursor = number_text;
    while (*cursor != '\0' && (*cursor < '0' || *cursor > '9')) {
        ++cursor;
    }

    auto *const car_words = static_cast<std::uint32_t *>(car_out);
    auto *const flags_word = static_cast<std::uint32_t *>(flags_out);
    if (*cursor == '\0') {
        car_words[1] = 0xffffffffu;
        car_words[0] = 0u;
        *flags_word = flags;
        return 1;
    }

    std::int32_t value = 0;
    std::int32_t digits = 0;
    while (*cursor >= '0' && *cursor <= '9') {
        value = value * 10 + (*cursor - '0');
        ++digits;
        ++cursor;
    }
    if (*cursor != '\0' || digits < 1 || digits > 3) {
        car_words[1] = 0xffffffffu;
        car_words[0] = 0u;
        *flags_word = flags;
        return 1;
    }

    std::int32_t format_index = digits;
    if (digits == 1 || (value > 9 && digits == 2) || (value > 99 && digits == 3)) {
        format_index = 0;
    }
    car_words[1] = static_cast<std::uint32_t>(value + format_index * 1000);
    car_words[0] = 0u;
    format_006c4a91(static_cast<char *>(car_out), formats[format_index], value);
    *flags_word = flags;
    return 1;
}

} // namespace nr2003::server
