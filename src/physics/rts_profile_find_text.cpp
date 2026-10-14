#include "rts_profile_selector.h"

namespace nr::physics {

// rts.dll 0x100178e0, CRT strstr.
char* __cdecl rts_strstr(const char* text, const char* pattern) {
    if (pattern[0] == '\0') return const_cast<char*>(text);
    if (pattern[1] == '\0') return rts_strchr(text, static_cast<unsigned char>(pattern[0]));

    for (const char* candidate = text;; ++candidate) {
        if (*candidate == '\0') return nullptr;
        if (candidate[0] != pattern[0] || candidate[1] != pattern[1]) continue;
        const char* source = candidate + 2;
        const char* match = pattern + 2;
        for (;;) {
            if (match[0] == '\0') return const_cast<char*>(candidate);
            if (source[0] != match[0]) break;
            if (match[1] == '\0') return const_cast<char*>(candidate);
            if (source[1] != match[1]) break;
            source += 2;
            match += 2;
        }
    }
}

}
