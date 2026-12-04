#include "crt_strings.h"

namespace nr2003::core {

// Main 006C6530.
std::int32_t __cdecl compare_strings_006c6530(const char* left, const char* right) {
    if (locale_identifier_00f9f3a8 == 0) return string_detail::compare_ascii(left, right);
    InterlockedIncrement(&locale_readers_00faec90);
    const bool locked = locale_writers_00faec8c > 0;
    if (locked) {
        InterlockedDecrement(&locale_readers_00faec90);
        crt_lock_006d0236(19);
    }
    const auto result = string_detail::compare_locale<locale_lower_006c62c3>(left, right);
    if (locked) crt_unlock_006d0297(19);
    else InterlockedDecrement(&locale_readers_00faec90);
    return result;
}

}
