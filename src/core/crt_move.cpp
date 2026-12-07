#include "../platform/msvc_alias.h"
#include "crt_memory.h"

#include <intrin.h>

// Public stack homes must stay in the caller's frame, including Debug builds.
#pragma runtime_checks("", off)
#pragma intrinsic(__movsd, __readeflags, __writeeflags)

namespace nr2003::core {
namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;

// The source of a MOVSD need not be aligned. Keep one four-byte access,
// including when that access crosses a page boundary.
#pragma pack(push, 1)
struct UnalignedWord {
    Word value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(UnalignedWord) == 4 && alignof(UnalignedWord) == 1), "");
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

__forceinline void move_byte(Word destination, Word source) {
    const Byte value = *reinterpret_cast<const volatile Byte*>(source);
    *reinterpret_cast<volatile Byte*>(destination) = value;
}

__forceinline void move_word(Word& destination, Word& source, Word stride) {
    const Word value = reinterpret_cast<const volatile UnalignedWord*>(source)->value;
    reinterpret_cast<volatile UnalignedWord*>(destination)->value = value;
    source += stride;
    destination += stride;
}

__forceinline void move_words(Word& destination, Word& source, Word count, Word stride) {
    if (count >= 8u) {
        const bool backward = stride != 4u;
        if (backward) __writeeflags(__readeflags() | 0x400u);
        __movsd(reinterpret_cast<unsigned long*>(destination),
            reinterpret_cast<const unsigned long*>(source), count);
        if (backward) __writeeflags(__readeflags() & ~0x400u);
        source += count * stride;
        destination += count * stride;
    } else {
        // Both native small-word tables enter an unrolled fall-through chain.
        switch (count) {
        case 7: move_word(destination, source, stride); [[fallthrough]];
        case 6: move_word(destination, source, stride); [[fallthrough]];
        case 5: move_word(destination, source, stride); [[fallthrough]];
        case 4: move_word(destination, source, stride); [[fallthrough]];
        case 3: move_word(destination, source, stride); [[fallthrough]];
        case 2: move_word(destination, source, stride); [[fallthrough]];
        case 1: move_word(destination, source, stride); [[fallthrough]];
        case 0: break;
        }
    }
}

__forceinline void move_bytes(Word destination, Word source, Word length) {
    // All addresses and additions are native unsigned 32-bit values. In
    // particular, source + length can wrap before the overlap comparison.
    const Word source_end = source + length;
    if (destination <= source || destination >= source_end) {
        if (length >= 4u && (destination & 3u) != 0) {
            const Word head = 4u - (destination & 3u);
            for (Word index = 0; index != head; ++index) {
                move_byte(destination, source);
                ++source;
                ++destination;
            }
            length -= head;
        }
        move_words(destination, source, length >> 2, 4u);
        for (Word tail = length & 3u; tail != 0; --tail) {
            move_byte(destination, source);
            ++source;
            ++destination;
        }
    } else {
        // Native backward cursors address the last four-byte word, not the
        // last byte. This also defines the byte-only path for length < 4.
        source = source_end - 4u;
        destination += length - 4u;
        if (length >= 4u) {
            const Word head = destination & 3u;
            for (Word index = 0; index != head; ++index) {
                move_byte(destination + 3u, source + 3u);
                --source;
                --destination;
            }
            length -= head;
        }
        move_words(destination, source, length >> 2, 0xfffffffcu);
        for (Word tail = length & 3u; tail != 0; --tail) {
            move_byte(destination + 3u, source + 3u);
            --source;
            --destination;
        }
    }
}
}

// Main 006C5390..006C56C4 and 006D3FA0..006D42D4 include embedded tables.
// DF is clear on entry and return. Reload the destination home after copying;
// a destination alias can change the returned value.
__declspec(noinline) void* __cdecl crt_move_006c5390(void*, const void*, std::uint32_t) {
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word source = homes[1];
    const Word length = homes[2];
    const Word destination = homes[0];
    move_bytes(destination, source, length);
    return reinterpret_cast<void*>(homes[0]);
}

__declspec(noinline) void* __cdecl crt_move_006d3fa0(void*, const void*, std::uint32_t) {
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word source = homes[1];
    const Word length = homes[2];
    const Word destination = homes[0];
    move_bytes(destination, source, length);
    return reinterpret_cast<void*>(homes[0]);
}

}
