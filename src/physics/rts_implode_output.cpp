#include "../platform/msvc_alias.h"
#include "rts_public_compressed.h"

namespace nr::physics {
using archive_detail::field;
using archive_detail::add;

// rts.dll 10015E30, 55 bytes. Copies progress forward in DWORDs, then BYTES.
__declspec(noinline) void __cdecl rts_implode_copy_10015e30(void* output, const void* input, std::uint32_t count) {
    auto dwords = count >> 2;
    while (dwords--) {
        const auto value = field<std::uint32_t>(const_cast<void*>(input));
        input = add(const_cast<void*>(input), 4);
        field<std::uint32_t>(output) = value;
        output = add(output, 4);
    }
    auto bytes = count & 3;
    while (bytes--) {
        const auto value = field<std::uint8_t>(const_cast<void*>(input));
        input = add(const_cast<void*>(input), 1);
        field<std::uint8_t>(output) = value;
        output = add(output, 1);
    }
}

// rts.dll 10015E70, 110 bytes. Only the low input BYTE supplies the fill value.
__declspec(noinline) void __cdecl rts_implode_fill_10015e70(void* output, std::uint32_t value, std::uint32_t count) {
    const auto byte = value & 255;
    const auto word = byte | (byte << 8) | (byte << 16) | (byte << 24);
    auto dwords = count >> 2;
    while (dwords--) {
        field<std::uint32_t>(output) = word;
        output = add(output, 4);
    }
    auto bytes = count & 3;
    while (bytes--) {
        field<std::uint8_t>(output) = static_cast<std::uint8_t>(byte);
        output = add(output, 1);
    }
}

// rts.dll 10015EE0, 123 bytes. Capture both carry BYTES after the output callback.
__declspec(noinline) void __cdecl rts_implode_flush_10015ee0(void* work) {
    struct Scratch { std::uint8_t padding[3]; volatile std::uint8_t carry; volatile std::uint32_t count; } scratch;
    NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 8), "");
    NR_ASSERT_LAYOUT_32((offsetof(Scratch, carry) == 3), "");
    scratch.count = 0x800;
    auto* buffer = add(work, 0x1fca);
    auto* data = field<void*>(work, 0x9b0);
    field<RtsExplodeOutput>(work, 0x9b8)(buffer, const_cast<std::uint32_t*>(&scratch.count), data);
    const auto current = field<std::uint32_t>(work, 4);
    const auto first = field<std::uint8_t>(work, 0x27ca);
    const auto remaining = current - 0x800;
    scratch.carry = field<std::uint8_t>(work, remaining + 0x27ca);
    field<std::uint32_t>(work, 4) = remaining;
    rts_implode_fill_10015e70(buffer, 0, 0x802);
    const auto count = field<std::uint32_t>(work, 4);
    if (count) field<std::uint8_t>(buffer) = first;
    if (field<std::uint32_t>(work, 8)) field<std::uint8_t>(work, count + 0x1fca) = scratch.carry;
}

// rts.dll 10015DA0, 139 bytes. Recursive low-byte output precedes the late work-field reads.
__declspec(noinline) void __cdecl rts_implode_bits_10015da0(void* work, std::uint32_t count, std::uint32_t value) {
    if (count > 8) {
        const auto low = value;
        count -= 8;
        value >>= 8;
        rts_implode_bits_10015da0(work, 8, low);
    }
    const auto used = field<std::uint32_t>(work, 8);
    const auto cursor = field<std::uint32_t>(work, 4);
    const auto byte = static_cast<std::uint8_t>((value & 255) << (used & 31));
    const auto combined = used + count;
    field<std::uint8_t>(work, cursor + 0x1fca) |= byte;
    field<std::uint32_t>(work, 8) = combined;
    if (combined > 8) {
        const auto next = field<std::uint32_t>(work, 4) + 1;
        const auto shift = static_cast<std::uint8_t>(8 - static_cast<std::uint8_t>(used)) & 31;
        value >>= shift;
        field<std::uint32_t>(work, 4) = next;
        field<std::uint8_t>(work, next + 0x1fca) = static_cast<std::uint8_t>(value);
        field<std::uint32_t>(work, 8) &= 7;
    } else {
        field<std::uint32_t>(work, 8) = combined & 7;
        if (!(combined & 7)) ++field<std::uint32_t>(work, 4);
    }
    if (field<std::uint32_t>(work, 4) >= 0x800) rts_implode_flush_10015ee0(work);
}

}
