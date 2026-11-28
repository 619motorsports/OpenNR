#include "sierrapt_config.h"

#include <mbstring.h>

#include <cstring>

namespace {

bool readHtmlAssociation(const char* keyName, char (&value)[MAX_PATH + 1]) {
    HKEY key;
    if (RegOpenKeyExA(HKEY_CLASSES_ROOT, keyName, 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) {
        return false;
    }
    DWORD size = MAX_PATH;
    const LSTATUS result = RegQueryValueExA(key, "", nullptr, nullptr,
                                          reinterpret_cast<BYTE*>(value), &size);
    RegCloseKey(key);
    return result == ERROR_SUCCESS;
}

bool readHtmlCommand(char (&value)[MAX_PATH + 1]) {
    if (!readHtmlAssociation(".html", value)) {
        return false;
    }
    std::string key(value);
    key += "\\shell\\open\\command";
    return readHtmlAssociation(key.c_str(), value);
}

char* findQuote(char* text) {
    return reinterpret_cast<char*>(_mbschr(reinterpret_cast<unsigned char*>(text), '"'));
}

// The unquoted branch keeps the suffix starting at the first quote.
const char* htmlHandler(char (&command)[MAX_PATH + 1], char (&shortPath)[MAX_PATH]) {
    char* const quote = findQuote(command);
    if (quote == nullptr) {
        return nullptr;
    }
    if (quote == command) {
        char* const path = quote + 1;
        if (char* const end = findQuote(path)) {
            *end = '\0';
        }
        const DWORD length = GetShortPathNameA(path, shortPath, MAX_PATH);
        return length != 0 && length < MAX_PATH ? shortPath : nullptr;
    }
    char* end = quote + std::strlen(quote);
    while (end != quote && (end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\n')) {
        --end;
    }
    *end = '\0';
    return quote;
}

// SierraUp.exe 0043F160 searches bytes, not multibyte characters.
bool selectSierraUpBrowser(std::string& application) {
    application.clear();
    char value[MAX_PATH + 1]{};
    if (!readHtmlCommand(value)) {
        return false;
    }

    char* const quote = std::strchr(value, '"');
    if (quote == nullptr) {
        return false;
    }
    if (quote == value) {
        char* const path = value + 1;
        // The second search starts at index 1 after removing the opening quote.
        if (*path != '\0') {
            if (char* const end = std::strchr(path + 1, '"')) {
                *end = '\0';
            }
        }
        char shortPath[MAX_PATH];
        const DWORD length = GetShortPathNameA(path, shortPath, MAX_PATH);
        if (length == 0 || length >= MAX_PATH) {
            return false;
        }
        application = shortPath;
    } else {
        const char* end = quote + std::strlen(quote);
        while (end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\n') {
            --end;
        }
        application.assign(quote, static_cast<std::size_t>(end - quote));
    }
    return !application.empty();
}

bool launchBrowser(const char* application, std::string& arguments) {
    STARTUPINFOA startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process;
    if (CreateProcessA(application, arguments.data(), nullptr, nullptr, FALSE, 0,
                       nullptr, nullptr, &startup, &process) != TRUE) {
        return false;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
}

} // namespace

// SierraUp.exe 0043EF90 takes a counted string and appends it verbatim.
bool sierra_pt::browseFromSierraUp(std::string_view url) {
    std::string application;
    if (!selectSierraUpBrowser(application)) {
        return false;
    }
    std::string arguments(1, ' ');
    arguments.append(url);
    return launchBrowser(application.c_str(), arguments);
}

// SierraPt.dll 1000E590, via 10017620 and 10017740.
extern "C" bool __cdecl SP_BrowseToWebPage(const char* url) {
    char value[MAX_PATH + 1]{};
    if (!readHtmlCommand(value)) {
        return false;
    }
    char shortPath[MAX_PATH];
    const char* const application = htmlHandler(value, shortPath);
    if (application == nullptr) {
        return false;
    }
    std::string arguments(1, ' ');
    if (url != nullptr) {
        arguments += url;
    }
    return launchBrowser(application, arguments);
}
