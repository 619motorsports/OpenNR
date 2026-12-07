#include "../platform/msvc_alias.h"
#include "rts_public_write.h"

namespace nr::physics {
using archive_detail::field;

struct WriteCompressedScratch {
    std::uint32_t dictionary;
    std::uint32_t mode;
    void* file;
    const void* input;
    std::uint32_t cursor;
    std::uint32_t remaining;
    std::uint32_t produced;
};
NR_ASSERT_LAYOUT_32((sizeof(WriteCompressedScratch) == 28), "");
NR_ASSERT_LAYOUT_32((offsetof(WriteCompressedScratch, file) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(WriteCompressedScratch, produced) == 24), "");

// rts.dll 100031A0, 117 bytes.
std::uint32_t __cdecl rts_file_write_compressed_100031a0(
    void* file, const void* input, std::uint32_t size, std::uint32_t* out_produced) {
    WriteCompressedScratch scratch{};
    scratch.dictionary = 0x1000u;
    scratch.mode = 0u;
    scratch.file = file;
    scratch.input = input;
    scratch.cursor = 0u;
    scratch.remaining = size;
    scratch.produced = 0u;

    const std::uint32_t result = rts_implode_10015540(
        rts_public_implode_input_10003130,
        reinterpret_cast<RtsExplodeOutput>(rts_public_implode_write_10003220),
        rts_public_implode_work_10032f40,
        &scratch.file,
        &scratch.mode,
        &scratch.dictionary);

    *out_produced = scratch.produced;
    return result == 0u ? 1u : 0u;
}

// rts.dll 10003220, 44 bytes.
std::uint32_t __cdecl rts_public_implode_write_10003220(
    const void* buffer, std::uint32_t* count, void* data) {
    const std::uint32_t amount = *count;
    if (amount == 0) {
        return reinterpret_cast<std::uintptr_t>(count);
    }
    void* file = field<void*>(data);
    const std::uint32_t result = rts_archive_file_write_10006a80(file, buffer, amount);
    if (result == 1) {
        field<std::uint32_t>(data, 16) = field<std::uint32_t>(data, 16) + amount;
    }
    return result;
}

}
