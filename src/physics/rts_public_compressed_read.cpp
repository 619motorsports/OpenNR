#include "rts_public_compressed.h"

namespace nr::physics {
using archive_detail::field;
using archive_detail::add;

// rts.dll 10003250, 96 bytes. The expected output count reload follows both decoder callbacks.
__declspec(noinline) std::uint32_t __cdecl rts_file_read_compressed_10003250(void*, void*, std::uint32_t, std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    struct Scratch { void* file; void* output; std::uint32_t cursor, remaining, produced; } scratch;
    static_assert(sizeof(Scratch) == 20);
    scratch.file = reinterpret_cast<void*>(words[0]);
    scratch.output = reinterpret_cast<void*>(words[1]);
    const auto input = words[2];
    scratch.cursor = 0;
    scratch.produced = 0;
    scratch.remaining = input;
    if (rts_explode_10016020(rts_public_explode_input_100032b0, rts_public_explode_output_10003300,
        rts_public_explode_work_1002fe08, &scratch) != 0) return 0;
    const auto produced = *reinterpret_cast<volatile std::uint32_t*>(&scratch.produced);
    return produced == words[3] ? 1 : 0;
}

// rts.dll 100032B0, 67 bytes. Remaining input is captured before the actual read callback.
__declspec(noinline) std::uint32_t __cdecl rts_public_explode_input_100032b0(void*, std::uint32_t*, void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* count = reinterpret_cast<void*>(words[1]);
    auto* data = reinterpret_cast<void*>(words[2]);
    const auto requested = field<std::uint32_t>(count);
    const auto remaining = field<std::uint32_t>(data, 12);
    const auto amount = remaining > requested ? requested : remaining;
    if (!amount) return 0;
    auto* buffer = reinterpret_cast<void*>(words[0]);
    auto* file = field<void*>(data);
    if (rts_profile_read_file_10006680(file, buffer, amount) != 1) return 0;
    field<std::uint32_t>(data, 12) = remaining - amount;
    return amount;
}

// rts.dll 10003300, 64 bytes. The cursor store separates the DWORD and trailing BYTE copies.
__declspec(noinline) void __cdecl rts_public_explode_output_10003300(const void*, std::uint32_t*, void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* count = reinterpret_cast<void*>(words[1]);
    const auto amount = field<std::uint32_t>(count);
    if (!amount) return;
    auto* data = reinterpret_cast<void*>(words[2]);
    const auto cursor = field<std::uint32_t>(data, 8);
    const void* input = reinterpret_cast<void*>(words[0]);
    void* output = add(field<void*>(data, 4), cursor);
    implode_detail::copy_words(output, input, amount >> 2);
    field<std::uint32_t>(data, 8) = cursor + amount;
    implode_detail::copy_bytes(output, input, amount & 3);
    field<std::uint32_t>(data, 16) = field<std::uint32_t>(data, 16) + amount;
}

}
