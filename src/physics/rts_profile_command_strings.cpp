#include "rts_profile_command_line.h"
#include "rts_profile_locale.h"
#include <intrin.h>

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

namespace nr::physics {
namespace {

std::uint8_t byte_at(const char* text) {
    return *reinterpret_cast<const volatile std::uint8_t*>(text);
}

}

// rts.dll 100172D0, 58 bytes. The local bitmap contains exactly 256 bits.
char* __cdecl rts_profile_find_marker_100172d0(const char* text, const char* accepted) {
    std::uint32_t bits[8]{};
    for (;;) {
        const auto character = byte_at(accepted);
        if (character == 0) break;
        ++accepted;
        bits[character >> 5] |= 1u << (character & 31);
    }
    for (;;) {
        const auto character = byte_at(text);
        if (character == 0) return nullptr;
        ++text;
        if ((bits[character >> 5] & (1u << (character & 31))) != 0) return const_cast<char*>(text - 1);
    }
}

// rts.dll 10018240, 257 bytes. Locale conversion retains each complete DWORD between low-byte reloads.
std::int32_t __cdecl rts_profile_compare_prefix_10018240(const char* first, const char* second, std::uint32_t count) {
    if (count == 0) return 0;
    if (*reinterpret_cast<volatile std::uint32_t*>(rts_profile_locale_ids_10058c1c + 2) == 0) {
        for (;;) {
            auto left = byte_at(first);
            auto right = byte_at(second);
            if (left == 0 || right == 0) return left == right ? 0 : left < right ? -1 : 1;
            ++first;
            ++second;
            if (left >= 'A' && left <= 'Z') left += 32;
            if (right >= 'A' && right <= 'Z') right += 32;
            if (left != right) return left < right ? -1 : 1;
            if (--count == 0) return 0;
        }
    }
    auto* readers = reinterpret_cast<volatile long*>(&rts_profile_locale_readers_10059254);
    _InterlockedIncrement(readers);
    const auto locked = *reinterpret_cast<volatile std::int32_t*>(&rts_profile_locale_writers_10059250) > 0;
    if (locked) {
        _InterlockedDecrement(readers);
        rts_profile_lock_1001a7ec(19);
    }
    std::uint32_t left = 0;
    std::uint32_t right = 0;
    std::int32_t result;
    for (;;) {
        left = (left & 0xffffff00u) | byte_at(first);
        right = (right & 0xffffff00u) | byte_at(second);
        if (left == 0 || right == 0) {
            result = left == right ? 0 : left < right ? -1 : 1;
            break;
        }
        ++first;
        ++second;
        right = static_cast<std::uint32_t>(rts_profile_tolower_100179d7(static_cast<std::int32_t>(right)));
        left = static_cast<std::uint32_t>(rts_profile_tolower_100179d7(static_cast<std::int32_t>(left)));
        if (left != right) {
            result = left < right ? -1 : 1;
            break;
        }
        if (--count == 0) {
            result = 0;
            break;
        }
    }
    if (locked) rts_profile_unlock_1001a84d(19);
    else _InterlockedDecrement(readers);
    return result;
}

}
