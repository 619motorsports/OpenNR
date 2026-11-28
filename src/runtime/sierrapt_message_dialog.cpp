#include "sierrapt_config.h"

#include <charconv>
#include <cctype>
#include <clocale>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace sierra_pt {
const char* find_framework_substring_1004c522(const char*, const char*);
const char* find_framework_colon_1004c355(const char*);
}

namespace sierra_pt::message_dialog {

namespace {
// 10014550 searches from the start again after each replacement.
void replaceTextTokenAt(std::string& text, const char* token, std::string_view replacement,
                        const char* found) {
    const auto width = std::char_traits<char>::length(token);
    while (found) {
        text.replace(found - text.c_str(), width, replacement);
        found = find_framework_substring_1004c522(text.c_str(), token);
    }
}

void replaceTextToken(std::string& text, const char* token, std::string_view replacement) {
    replaceTextTokenAt(text, token, replacement, find_framework_substring_1004c522(text.c_str(), token));
}

void replacePatchString(std::string& text, const char* token, const ValidationPatch* patch,
                        char* ValidationPatch::* member) {
    if (const auto* found = find_framework_substring_1004c522(text.c_str(), token)) {
        const auto* replacement = patch->*member;
        replaceTextTokenAt(text, token, replacement ? replacement : "", found);
    }
}

void expandMessageTcpPorts(const UpdaterState& state, std::string& text) {
    std::vector<WORD> ports;
    ports.reserve(state.directoryServers.size() + 2);
    ports.push_back(21);
    ports.push_back(15101);
    std::string replacement = "21, 15101";
    for (const auto& server : state.directoryServers) {
        const auto* suffix = find_framework_colon_1004c355(server.c_str());
        if (!suffix) {
            continue;
        }
        ++suffix;
        while (std::isspace(static_cast<unsigned char>(*suffix))) {
            ++suffix;
        }
        const bool negative = *suffix == '-';
        if (negative || *suffix == '+') {
            ++suffix;
        }
        // The old parser wraps, then the port list keeps the low word.
        WORD port = 0;
        while (*suffix >= '0' && *suffix <= '9') {
            port = static_cast<WORD>(port * 10 + (*suffix++ - '0'));
        }
        if (negative) {
            port = static_cast<WORD>(-port);
        }
        bool duplicate = false;
        for (const WORD seen : ports) {
            if (port == seen) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) {
            ports.push_back(port);
            char digits[6];
            const auto end = std::to_chars(digits, digits + sizeof(digits), static_cast<short>(port));
            replacement.append(", ").append(digits, end.ptr);
        }
    }
    replaceTextToken(text, "%TCP_PORT%", replacement);
}

bool hasTextToken(const std::string& text, const char* token) {
    return find_framework_substring_1004c522(text.c_str(), token) != nullptr;
}

std::string formatPatchSize(int size) {
    // 0x10014380 formats groups with the first monetary thousands separator byte.
    const unsigned magnitude = size < 0 ? 0u - static_cast<unsigned>(size)
                                        : static_cast<unsigned>(size);
    if (!magnitude) {
        return "0";
    }
    std::setlocale(LC_ALL, "");
    const int separator = *std::localeconv()->mon_thousands_sep;
    char value[17];
    char* digits = value;
    if (size < 0) {
        *digits++ = '-';
    }
    const unsigned last = magnitude % 1000;
    const unsigned middle = (magnitude / 1000) % 1000;
    const unsigned first = (magnitude / 1000000) % 1000;
    const unsigned billions = magnitude / 1000000000;
    if (billions) {
        wsprintfA(digits, "%u%c%03u%c%03u%c%03u",
                  billions, separator, first, separator, middle, separator, last);
    } else if (first) {
        wsprintfA(digits, "%u%c%03u%c%03u", first, separator, middle, separator, last);
    } else if (middle) {
        wsprintfA(digits, "%u%c%03u", middle, separator, last);
    } else {
        wsprintfA(digits, "%u", last);
    }
    return value;
}

void expandMessagePatchText(const UpdaterState& state, std::string& text,
                            const ValidationPatch* patch) {
    replacePatchString(text, "%PATCH_NAME%", patch, &ValidationPatch::patchName);
    replacePatchString(text, "%HOST_NAME%", patch, &ValidationPatch::hostName);
    replacePatchString(text, "%HOST_TEXT%", patch, &ValidationPatch::hostText);
    if (!hasTextToken(text, "%PATCH_SIZE%")) {
        return;
    }
    auto units = loadUpdaterText(state, 0x237E);
    int size = static_cast<std::int32_t>(patch->size);
    if (size > 10240) {
        units = loadUpdaterText(state, 0x237F);
        size = static_cast<int>(static_cast<unsigned>(size) + 1023) / 1024;
        if (size > 10240) {
            units = loadUpdaterText(state, 0x2380);
            size = (size + 1023) / 1024;
        }
    }
    replaceTextToken(text, "%PATCH_SIZE%", formatPatchSize(size));
    replaceTextToken(text, "%PATCH_SIZE_UNITS%", units);
}

} // namespace

std::string loadUpdaterText(const UpdaterState& state, UINT id) {
    char text[514]{};
    const auto modules = state.resourceModules();
    for (std::size_t i = 0; i < modules.size(); ++i) {
        if (i == modules.size() - 1 || modules[i]) {
            if (LoadStringA(modules[i], id, text, static_cast<int>(sizeof(text)))) {
                break;
            }
        }
    }
    std::string result(text);
    replaceTextToken(result, "%DISPLAY_NAME%", state.displayName.c_str());
    replaceTextToken(result, "%CUR_VERSION%", state.currentVersion.c_str());
    replaceTextToken(result, "%NEW_VERSION%", state.patchVersion.c_str());
    if (hasTextToken(result, "%TCP_PORT%")) {
        expandMessageTcpPorts(state, result);
    }
    if (const auto* patch = state.activeValidationPatch) {
        expandMessagePatchText(state, result, patch);
    }
    return result;
}
} // namespace sierra_pt::message_dialog
