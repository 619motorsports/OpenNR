#include "../platform/msvc_alias.h"
#include "rts_public_compressed.h"
#include "rts_public_write.h"

// === src/physics/rts_public_compressed_read.cpp ===
namespace nr::physics {
using archive_detail::field;
using archive_detail::add;

// rts.dll 10003250, 96 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_file_read_compressed_10003250(void* file, void* output, std::uint32_t input_size, std::uint32_t expected_size) {
    struct Scratch { void* file; void* output; std::uint32_t cursor, remaining, produced; } scratch;
    NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 20), "");
    scratch.file = file;
    scratch.output = output;
    scratch.cursor = 0;
    scratch.produced = 0;
    scratch.remaining = input_size;
    if (rts_explode_10016020(rts_public_explode_input_100032b0, rts_public_explode_output_10003300,
        rts_public_explode_work_1002fe08, &scratch) != 0) return 0;
    const auto produced = *reinterpret_cast<volatile std::uint32_t*>(&scratch.produced);
    return produced == expected_size ? 1 : 0;
}

// rts.dll 100032B0, 67 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_public_explode_input_100032b0(void* buffer, std::uint32_t* count, void* data) {
    const auto requested = field<std::uint32_t>(count);
    const auto remaining = field<std::uint32_t>(data, 12);
    const auto amount = remaining > requested ? requested : remaining;
    if (!amount) return 0;
    auto* file = field<void*>(data);
    if (rts_profile_read_file_10006680(file, buffer, amount) != 1) return 0;
    field<std::uint32_t>(data, 12) = remaining - amount;
    return amount;
}

// rts.dll 10003300, 64 bytes.
__declspec(noinline) void __cdecl rts_public_explode_output_10003300(const void* input, std::uint32_t* count, void* data) {
    const auto amount = field<std::uint32_t>(count);
    if (!amount) return;
    const auto cursor = field<std::uint32_t>(data, 8);
    void* output = add(field<void*>(data, 4), cursor);
    implode_detail::copy_words(output, input, amount >> 2);
    field<std::uint32_t>(data, 8) = cursor + amount;
    implode_detail::copy_bytes(output, input, amount & 3);
    field<std::uint32_t>(data, 16) = field<std::uint32_t>(data, 16) + amount;
}

}

// === src/physics/rts_public_scalar_write.cpp ===
namespace nr::physics {

// rts.dll 10006C70, 27 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_int32_10006c70(void* file, std::int32_t value) {
    return rts_archive_file_write_10006a80(file, &value, 4) == 1;
}

// rts.dll 10006CD0, 27 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_uint32_10006cd0(void* file, std::uint32_t value) {
    return rts_archive_file_write_10006a80(file, &value, 4) == 1;
}

// rts.dll 10006BF0, 27 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_double_10006bf0(void* file, double value) {
    return rts_archive_file_write_10006a80(file, &value, 8) == 1;
}

// rts.dll 10006C10, 27 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_float_10006c10(void* file, float value) {
    return rts_archive_file_write_10006a80(file, &value, 4) == 1;
}

// rts.dll 10006C30, 27 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_int8_10006c30(void* file, signed char value) {
    return rts_archive_file_write_10006a80(file, &value, 1) == 1;
}

// rts.dll 10006C50, 27 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_int16_10006c50(void* file, short value) {
    return rts_archive_file_write_10006a80(file, &value, 2) == 1;
}

// rts.dll 10006C90, 27 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_uint8_10006c90(void* file, unsigned char value) {
    return rts_archive_file_write_10006a80(file, &value, 1) == 1;
}

// rts.dll 10006CB0, 27 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_file_write_uint16_10006cb0(void* file, unsigned short value) {
    return rts_archive_file_write_10006a80(file, &value, 2) == 1;
}

}
