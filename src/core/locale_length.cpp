#include "crt_locale.h"

namespace nr2003::core {

std::int32_t __cdecl locale_text_length_006d04e8(const char* text, std::int32_t limit) {
    const auto original_limit = limit;
    const char* cursor = text;
    auto remaining = static_cast<std::uint32_t>(limit);
    while (remaining != 0) {
        --remaining;
        if (*cursor == 0) break;
        ++cursor;
    }
    if (*cursor != 0) return original_limit;
    return static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(cursor) - reinterpret_cast<std::uintptr_t>(text));
}

}
