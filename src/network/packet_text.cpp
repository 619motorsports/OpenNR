#include "../platform/msvc_alias.h"
#include "packet_text.h"
#include "core/crt_locale.h"

#include <windows.h>

namespace nr2003 {
namespace network {

NR_ASSERT_LAYOUT_32((sizeof(long) == 4), "Locale counter width");
using core::locale_identifier_00f9f3a8;
using core::locale_writers_00faec8c;
using core::locale_readers_00faec90;

int __cdecl compare_packet_text_006d8090(const std::uint8_t* left, const char* right,
                                        std::uint32_t length) {
    if (length == 0) {
        return 0;
    }
    if (locale_identifier_00f9f3a8 == 0) {
        do {
            auto left_byte = *left;
            auto right_byte = static_cast<std::uint8_t>(*right);
            if (left_byte == 0 || right_byte == 0) {
                return left_byte == right_byte ? 0 : left_byte < right_byte ? -1 : 1;
            }
            ++left;
            ++right;
            if (left_byte >= 'A' && left_byte <= 'Z') {
                left_byte += 0x20;
            }
            if (right_byte >= 'A' && right_byte <= 'Z') {
                right_byte += 0x20;
            }
            if (left_byte != right_byte) {
                return left_byte < right_byte ? -1 : 1;
            }
        } while (--length != 0);
        return 0;
    }
    InterlockedIncrement(&locale_readers_00faec90);
    const auto locked = locale_writers_00faec8c > 0;
    if (locked) {
        InterlockedDecrement(&locale_readers_00faec90);
        core::crt_lock_006d0236(0x13);
    }
    int result = 0;
    do {
        std::uint32_t left_byte = *left;
        std::uint32_t right_byte = static_cast<std::uint8_t>(*right);
        const auto at_end = left_byte == 0 || right_byte == 0;
        if (!at_end) {
            ++left;
            ++right;
            right_byte = core::locale_lower_006c62c3(right_byte);
            left_byte = core::locale_lower_006c62c3(left_byte);
        }
        if (left_byte != right_byte) {
            result = left_byte < right_byte ? -1 : 1;
            break;
        }
        if (at_end) {
            break;
        }
    } while (--length != 0);
    if (locked) {
        core::crt_unlock_006d0297(0x13);
    } else {
        InterlockedDecrement(&locale_readers_00faec90);
    }
    return result;
}

}
}
