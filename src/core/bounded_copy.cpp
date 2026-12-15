#include "crt_startup.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
using Word = std::uint32_t;
void zero_suffix(Word destination, Word remaining, bool align) {
    if (align) {
        while ((destination & 3u) && remaining) {
            *reinterpret_cast<volatile std::uint8_t*>(destination) = 0;
            ++destination;
            --remaining;
        }
    }
    for (Word words = remaining >> 2; words; --words) {
        *reinterpret_cast<volatile Word*>(destination) = 0;
        destination += 4u;
    }
    for (Word bytes = remaining & 3u; bytes; --bytes) {
        *reinterpret_cast<volatile std::uint8_t*>(destination) = 0;
        ++destination;
    }
}
}

// Main 006C4B00..006C4BFD, 254 bytes. Reload the original destination home after copying.
__declspec(noinline) char* __cdecl copy_n_006c4b00(char* dst, const char* src, std::size_t count) {
#ifndef _WIN32
    if (!count) return dst;
    return std::strncpy(dst, src, count);
#else
    (void)dst; (void)src; (void)count;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word remaining = homes[2];
    if (!remaining) return reinterpret_cast<char*>(homes[0]);
    Word source = homes[1];
    Word destination = homes[0];
    if (source & 3u) {
        do {
            const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(source);
            ++source;
            *reinterpret_cast<volatile std::uint8_t*>(destination) = byte;
            ++destination;
            if (--remaining == 0) return reinterpret_cast<char*>(homes[0]);
            if (byte == 0) {
                zero_suffix(destination, remaining, true);
                return reinterpret_cast<char*>(homes[0]);
            }
        } while (source & 3u);
    }
    Word words = remaining >> 2;
    while (words) {
        const Word probe = *reinterpret_cast<const volatile Word*>(source);
        const Word suspect = (~probe) ^ (probe + 0x7EFEFEFFu);
        Word value = *reinterpret_cast<const volatile Word*>(source);
        source += 4u;
        bool terminated = false;
        if (suspect & 0x81010100u) {
            terminated = true;
            if ((value & 0xFFu) == 0) value = 0;
            else if ((value & 0xFF00u) == 0) value &= 0xFFu;
            else if ((value & 0xFF0000u) == 0) value &= 0xFFFFu;
            else if (value & 0xFF000000u) terminated = false;
        }
        *reinterpret_cast<volatile Word*>(destination) = value;
        destination += 4u;
        --words;
        if (terminated) {
            zero_suffix(destination, (words << 2) + (remaining & 3u), false);
            return reinterpret_cast<char*>(homes[0]);
        }
    }
    remaining &= 3u;
    while (remaining) {
        const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(source);
        ++source;
        *reinterpret_cast<volatile std::uint8_t*>(destination) = byte;
        ++destination;
        --remaining;
        if (byte == 0) {
            zero_suffix(destination, remaining, false);
            break;
        }
    }
    return reinterpret_cast<char*>(homes[0]);
#endif
}
}
