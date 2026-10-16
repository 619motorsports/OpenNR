#include "rts_public_compressed.h"

namespace nr::physics {
using archive_detail::field;
using archive_detail::add;

// rts.dll 100030D0, 96 bytes. The mode, dictionary, context and produced count share one native packet.
std::uint32_t __cdecl rts_file_compressed_size_100030d0(const void* input, std::uint32_t size) {
    struct Scratch {
        std::uint32_t dictionary, mode, unused;
        const void* input;
        std::uint32_t cursor, remaining, produced;
    } scratch;
    static_assert(sizeof(Scratch) == 28);
    static_assert(offsetof(Scratch, unused) == 8);
    static_assert(offsetof(Scratch, input) == 12);
    scratch.input = input;
    scratch.mode = 0;
    scratch.unused = 0;
    scratch.cursor = 0;
    scratch.produced = 0;
    scratch.remaining = size;
    scratch.dictionary = 0x1000;
    const auto result = rts_implode_10015540(rts_public_implode_input_10003130, rts_public_implode_count_10003180,
        rts_public_implode_work_10032f40, &scratch.unused, &scratch.mode, &scratch.dictionary);
    const auto count = *reinterpret_cast<volatile std::uint32_t*>(&scratch.produced);
    return (0u - static_cast<std::uint32_t>(result == 0)) & count;
}

// rts.dll 10003130, 79 bytes. Both cursor and remaining updates follow all forward copies.
__declspec(noinline) std::uint32_t __cdecl rts_public_implode_input_10003130(void*, std::uint32_t*, void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* data = reinterpret_cast<void*>(words[2]);
    auto* count = reinterpret_cast<void*>(words[1]);
    const auto remaining = field<std::uint32_t>(data, 12);
    const auto requested = field<std::uint32_t>(count);
    const auto amount = remaining > requested ? requested : remaining;
    if (!amount) return 0;
    const auto* base = field<const void*>(data, 4);
    const auto cursor = field<std::uint32_t>(data, 8);
    const void* input = add(const_cast<void*>(base), cursor);
    void* output = reinterpret_cast<void*>(words[0]);
    implode_detail::copy_words(output, input, amount >> 2);
    implode_detail::copy_bytes(output, input, amount & 3);
    const auto late_cursor = field<std::uint32_t>(data, 8);
    field<std::uint32_t>(data, 12) = remaining - amount;
    field<std::uint32_t>(data, 8) = late_cursor + amount;
    return amount;
}

// rts.dll 10003180, 19 bytes. The output callback counts bytes without reading their buffer.
void __cdecl rts_public_implode_count_10003180(const void*, std::uint32_t* count, void* data) {
    const auto amount = *reinterpret_cast<volatile std::uint32_t*>(count);
    field<std::uint32_t>(data, 16) = field<std::uint32_t>(data, 16) + amount;
}

}
