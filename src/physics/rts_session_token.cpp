#include "../platform/msvc_alias.h"
#include "rts_session_token.h"
#include "rts_deferred_loader.h"

#include <cstring>

namespace nr::physics {

// 100145E0. Find the end before the tokenizer writes its terminator.
char* __cdecl rts_get_token_100145e0(const char* separators, char* text, char** resume) {
    if (!*text) return nullptr;
    auto* const end = text + std::strlen(text);
    auto* const token = rts_strtok_10017b04(text, separators);
    auto* next = end;
    if (token) {
        auto* const terminator = token + std::strlen(token);
        if (terminator < end) next = terminator + 1;
    }
    *resume = next;
    return token;
}

extern "C" {
decltype(&rts_get_token_100145e0) get_token
    NR_MSVC_ALIAS("__imp_?getToken@@YAPADPBDPADPAPAD@Z") = rts_get_token_100145e0;
}

} // namespace nr::physics
