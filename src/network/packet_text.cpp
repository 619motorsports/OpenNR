#include "packet_text.h"

#include <windows.h>

namespace nr2003 {
namespace network {

static_assert(sizeof(long) == 4, "Locale counter width");
std::uint32_t text_locale_00f9f3a8{};
volatile long text_locale_writers_00faec8c{};
volatile long text_locale_readers_00faec90{};

int __cdecl compare_packet_text_006d8090(const std::uint8_t* left, const char* right,
                                        std::uint32_t length) {
    if (length == 0) {
        return 0;
    }
    if (text_locale_00f9f3a8 == 0) {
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
    InterlockedIncrement(&text_locale_readers_00faec90);
    const auto locked = text_locale_writers_00faec8c > 0;
    if (locked) {
        InterlockedDecrement(&text_locale_readers_00faec90);
        lock_text_locale_006d0236(0x13);
    }
    int result = 0;
    do {
        std::uint32_t left_byte = *left;
        std::uint32_t right_byte = static_cast<std::uint8_t>(*right);
        const auto at_end = left_byte == 0 || right_byte == 0;
        if (!at_end) {
            ++left;
            ++right;
            right_byte = lowercase_text_006c62c3(right_byte);
            left_byte = lowercase_text_006c62c3(left_byte);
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
        unlock_text_locale_006d0297(0x13);
    } else {
        InterlockedDecrement(&text_locale_readers_00faec90);
    }
    return result;
}

}
}
