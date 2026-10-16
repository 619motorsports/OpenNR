#include "rts_archive_file.h"

namespace nr::physics {
namespace {
template<class T> volatile T& field(void* base, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}
void* address(void* base, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}
std::uint32_t shift(std::uint32_t value, std::uint32_t count) { return value >> (count & 31); }
}

// rts.dll 100166A0, 55 bytes. Forward DWORD copies precede the remaining bytes.
void __cdecl rts_explode_copy_100166a0(void* output, const void* input, std::uint32_t count) {
    auto out = reinterpret_cast<std::uintptr_t>(output);
    auto in = reinterpret_cast<std::uintptr_t>(input);
    auto words = count >> 2;
    while (words--) {
        const auto value = *reinterpret_cast<const volatile std::uint32_t*>(in);
        *reinterpret_cast<volatile std::uint32_t*>(out) = value;
        in += 4;
        out += 4;
    }
    auto bytes = count & 3;
    while (bytes--) {
        const auto value = *reinterpret_cast<const volatile std::uint8_t*>(in++);
        *reinterpret_cast<volatile std::uint8_t*>(out++) = value;
    }
}

// rts.dll 100164D0, 144 bytes. The refill callback receives the actual cursor word.
__declspec(noinline) std::uint32_t __cdecl rts_explode_bits_100164d0(void*, std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    struct Capture { void* volatile work; volatile std::uint32_t count; } captured;
    static_assert(sizeof(Capture) == 8);
    captured.work = reinterpret_cast<void*>(words[0]);
    captured.count = words[1];
    auto* work = captured.work;
    const auto count = captured.count;
    const auto available = field<std::uint32_t>(work, 0x18);
    if (available >= count) {
        field<std::uint32_t>(work, 0x18) = available - count;
        field<std::uint32_t>(work, 0x14) = shift(field<std::uint32_t>(work, 0x14), count);
        return 0;
    }
    field<std::uint32_t>(work, 0x14) = shift(field<std::uint32_t>(work, 0x14), available);
    if (field<std::uint32_t>(work, 0x1c) == field<std::uint32_t>(work, 0x20)) {
        auto* data = field<void*>(work, 0x24);
        field<std::uint32_t>(work, 0x1c) = 0x800;
        const auto received = field<RtsExplodeInput>(work, 0x28)(
            address(work, 0x2234), reinterpret_cast<std::uint32_t*>(address(work, 0x1c)), data);
        field<std::uint32_t>(work, 0x20) = received;
        if (!received) return 1;
        field<std::uint32_t>(work, 0x1c) = 0;
    }
    const auto cursor = field<std::uint32_t>(work, 0x1c);
    const auto byte = field<std::uint8_t>(work, 0x2234 + cursor);
    field<std::uint32_t>(work, 0x1c) = cursor + 1;
    const auto merged = (static_cast<std::uint32_t>(byte) << 8) | field<std::uint32_t>(work, 0x14);
    const auto late_available = field<std::uint32_t>(work, 0x18);
    field<std::uint32_t>(work, 0x14) = merged;
    field<std::uint32_t>(work, 0x14) = shift(merged, count - late_available);
    field<std::uint32_t>(work, 0x18) = late_available - count + 8;
    return 0;
}

// rts.dll 10016450, 126 bytes. The length argument reload follows the refill callback.
__declspec(noinline) std::uint32_t __cdecl rts_explode_distance_10016450(void*, std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* work = reinterpret_cast<void*>(words[0]);
    auto distance = static_cast<std::uint32_t>(field<std::uint8_t>(work, 0x2a34 + (field<std::uint32_t>(work, 0x14) & 0xff)));
    const auto prefix_bits = field<std::uint8_t>(work, 0x30b4 + distance);
    if (rts_explode_bits_100164d0(work, prefix_bits)) return 0;
    if (words[1] == 2) {
        distance = (distance << 2) | (field<std::uint32_t>(work, 0x14) & 3);
        if (rts_explode_bits_100164d0(work, 2)) return 0;
    } else {
        const auto bits = field<std::uint32_t>(work, 0xc);
        const auto low = field<std::uint32_t>(work, 0x10) & field<std::uint32_t>(work, 0x14);
        distance = (distance << (bits & 31)) | low;
        if (rts_explode_bits_100164d0(work, bits)) return 0;
    }
    return distance + 1;
}

// rts.dll 100162A0, 426 bytes. Length and literal tables retain native byte widths.
std::uint32_t __cdecl rts_explode_token_100162a0(void* work) {
    const bool length = (field<std::uint8_t>(work, 0x14) & 1) != 0;
    if (rts_explode_bits_100164d0(work, 1)) return 0x306;
    if (length) {
        auto index = static_cast<std::uint32_t>(field<std::uint8_t>(work, 0x2b34 + (field<std::uint32_t>(work, 0x14) & 0xff)));
        const auto bits = field<std::uint8_t>(work, 0x30f4 + index);
        if (rts_explode_bits_100164d0(work, bits)) return 0x306;
        const auto extra_bits = field<std::uint8_t>(work, 0x3104 + index);
        if (extra_bits) {
            const auto extra = ((std::uint32_t{1} << (extra_bits & 31)) - 1) & field<std::uint32_t>(work, 0x14);
            if (rts_explode_bits_100164d0(work, extra_bits) && index + extra != 0x10e) return 0x306;
            index = field<std::uint16_t>(work, 0x3114 + index * 2) + extra;
        }
        return index + 0x100;
    }
    if (field<std::uint32_t>(work, 4) == 0) {
        const auto value = field<std::uint32_t>(work, 0x14) & 0xff;
        return rts_explode_bits_100164d0(work, 8) ? 0x306 : value;
    }
    const auto captured_bits = field<std::uint32_t>(work, 0x14);
    std::uint32_t value;
    if (captured_bits & 0xff) {
        value = field<std::uint8_t>(work, 0x2c34 + (captured_bits & 0xff));
        if (value == 0xff) {
            if (captured_bits & 0x3f) {
                if (rts_explode_bits_100164d0(work, 4)) return 0x306;
                value = field<std::uint8_t>(work, 0x2d34 + (field<std::uint32_t>(work, 0x14) & 0xff));
            } else {
                if (rts_explode_bits_100164d0(work, 6)) return 0x306;
                value = field<std::uint8_t>(work, 0x2e34 + (field<std::uint32_t>(work, 0x14) & 0x7f));
            }
        }
    } else {
        if (rts_explode_bits_100164d0(work, 8)) return 0x306;
        value = field<std::uint8_t>(work, 0x2eb4 + (field<std::uint32_t>(work, 0x14) & 0xff));
    }
    const auto bits = field<std::uint8_t>(work, 0x2fb4 + value);
    return rts_explode_bits_100164d0(work, bits) ? 0x306 : value;
}

// rts.dll 10016560, 58 bytes. Each table entry is written before the unsigned bound test.
void __cdecl rts_explode_lookup_10016560(std::uint32_t count, const void* lengths, const void* codes, void* output) {
    auto index = count - 1;
    if (static_cast<std::int32_t>(index) < 0) return;
    do {
        const auto bits = *reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(lengths) + index);
        const auto stride = std::uint32_t{1} << (bits & 31);
        auto value = static_cast<std::uint32_t>(*reinterpret_cast<const volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(codes) + index));
        do {
            field<std::uint8_t>(output, value) = static_cast<std::uint8_t>(index);
            value += stride;
        } while (value < 0x100);
        --index;
    } while (static_cast<std::int32_t>(index) >= 0);
}

// rts.dll 100165A0, 244 bytes. Long literals use the original secondary table splits.
void __cdecl rts_explode_literals_100165a0(void* work) {
    std::uint32_t index = 0xff;
    do {
        auto* code = reinterpret_cast<const volatile std::uint16_t*>(rts_explode_literal_codes_1002c318 + index * 2);
        auto bits = static_cast<std::uint32_t>(field<std::uint8_t>(work, 0x2fb4 + index));
        std::uint32_t table = 0x2c34;
        std::uint32_t value;
        if (bits <= 8) {
            value = *code;
        } else if (*code & 0xff) {
            field<std::uint8_t>(work, 0x2c34 + (*code & 0xff)) = 0xff;
            if (*reinterpret_cast<const volatile std::uint8_t*>(code) & 0x3f) {
                bits = static_cast<std::uint8_t>(field<std::uint8_t>(work, 0x2fb4 + index) - 4);
                field<std::uint8_t>(work, 0x2fb4 + index) = static_cast<std::uint8_t>(bits);
                value = *code >> 4;
                table = 0x2d34;
            } else {
                bits = static_cast<std::uint8_t>(field<std::uint8_t>(work, 0x2fb4 + index) - 6);
                field<std::uint8_t>(work, 0x2fb4 + index) = static_cast<std::uint8_t>(bits);
                value = *code >> 6;
                table = 0x2e34;
            }
        } else {
            bits = static_cast<std::uint8_t>(bits - 8);
            field<std::uint8_t>(work, 0x2fb4 + index) = static_cast<std::uint8_t>(bits);
            value = *code >> 8;
            table = 0x2eb4;
        }
        const auto stride = std::uint32_t{1} << (bits & 31);
        const std::uint32_t limit = table == 0x2e34 ? 0x80 : 0x100;
        do {
            field<std::uint8_t>(work, table + value) = static_cast<std::uint8_t>(index);
            value += stride;
        } while (value < limit);
        --index;
    } while (static_cast<std::int32_t>(index) >= 0);
}

// rts.dll 100161A0, 250 bytes. The callback count aliases the live token scratch word.
std::uint32_t __cdecl rts_explode_expand_100161a0(void* work) {
    struct Scratch { volatile std::uint32_t token; volatile std::uint32_t count; } scratch;
    static_assert(sizeof(Scratch) == 8);
    static_assert(offsetof(Scratch, count) == 4);
    field<std::uint32_t>(work, 8) = 0x1000;
    for (;;) {
        scratch.token = rts_explode_token_100162a0(work);
        if (scratch.token >= 0x305) break;
        if (scratch.token < 0x100) {
            const auto position = field<std::uint32_t>(work, 8);
            field<std::uint8_t>(work, 0x30 + position) = static_cast<std::uint8_t>(scratch.token);
            field<std::uint32_t>(work, 8) = field<std::uint32_t>(work, 8) + 1;
        } else {
            scratch.token = scratch.token - 0xfe;
            const auto distance = rts_explode_distance_10016450(work, scratch.token);
            if (!distance) { scratch.token = 0x306; break; }
            const auto position = field<std::uint32_t>(work, 8);
            auto out = reinterpret_cast<std::uintptr_t>(work) + position + 0x30;
            auto in = out - distance;
            field<std::uint32_t>(work, 8) = position + scratch.token;
            do {
                const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(in++);
                *reinterpret_cast<volatile std::uint8_t*>(out++) = byte;
                scratch.token = scratch.token - 1;
            } while (scratch.token);
        }
        if (field<std::uint32_t>(work, 8) < 0x2000) continue;
        auto* data = field<void*>(work, 0x24);
        scratch.token = 0x1000;
        field<RtsExplodeOutput>(work, 0x2c)(address(work, 0x1030), const_cast<std::uint32_t*>(&scratch.token), data);
        const auto count = field<std::uint32_t>(work, 8) - 0x1000;
        rts_explode_copy_100166a0(address(work, 0x30), address(work, 0x1030), count);
        field<std::uint32_t>(work, 8) = field<std::uint32_t>(work, 8) - 0x1000;
    }
    const auto count = field<std::uint32_t>(work, 8) - 0x1000;
    auto* data = field<void*>(work, 0x24);
    scratch.count = count;
    field<RtsExplodeOutput>(work, 0x2c)(address(work, 0x1030), const_cast<std::uint32_t*>(&scratch.count), data);
    return scratch.token;
}

// rts.dll 10016020, 373 bytes. The work allocation belongs to the caller.
__declspec(noinline) std::uint32_t __cdecl rts_explode_10016020(RtsExplodeInput, RtsExplodeOutput, void*, void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    const auto input = reinterpret_cast<RtsExplodeInput>(words[0]);
    const auto output = reinterpret_cast<RtsExplodeOutput>(words[1]);
    auto* work = reinterpret_cast<void*>(words[2]);
    auto* data = reinterpret_cast<void*>(words[3]);
    field<RtsExplodeInput>(work, 0x28) = input;
    field<RtsExplodeOutput>(work, 0x2c) = output;
    field<void*>(work, 0x24) = data;
    field<std::uint32_t>(work, 0x1c) = 0x800;
    auto* callback_data = field<void*>(work, 0x24);
    const auto received = field<RtsExplodeInput>(work, 0x28)(address(work, 0x2234), reinterpret_cast<std::uint32_t*>(address(work, 0x1c)), callback_data);
    field<std::uint32_t>(work, 0x20) = received;
    if (received <= 4) return 3;
    field<std::uint32_t>(work, 4) = field<std::uint8_t>(work, 0x2234);
    field<std::uint32_t>(work, 0xc) = field<std::uint8_t>(work, 0x2235);
    field<std::uint32_t>(work, 0x14) = field<std::uint8_t>(work, 0x2236);
    field<std::uint32_t>(work, 0x18) = 0;
    field<std::uint32_t>(work, 0x1c) = 3;
    const auto dictionary = field<std::uint32_t>(work, 0xc);
    if (dictionary < 4 || dictionary > 6) return 1;
    field<std::uint32_t>(work, 0x10) = 0xffffu >> ((16 - dictionary) & 31);
    const auto mode = field<std::uint32_t>(work, 4);
    if (mode) {
        if (mode != 1) return 2;
        rts_explode_copy_100166a0(address(work, 0x2fb4), rts_explode_literal_lengths_1002c218, 0x100);
        rts_explode_literals_100165a0(work);
    }
    rts_explode_copy_100166a0(address(work, 0x30f4), rts_explode_length_lengths_1002c1f8, 0x10);
    rts_explode_lookup_10016560(0x10, address(work, 0x30f4), rts_explode_length_codes_1002c208, address(work, 0x2b34));
    rts_explode_copy_100166a0(address(work, 0x3104), rts_explode_extra_lengths_1002c1c8, 0x10);
    rts_explode_copy_100166a0(address(work, 0x3114), rts_explode_length_bases_1002c1d8, 0x20);
    rts_explode_copy_100166a0(address(work, 0x30b4), rts_explode_distance_lengths_1002c148, 0x40);
    rts_explode_lookup_10016560(0x40, address(work, 0x30b4), rts_explode_distance_codes_1002c188, address(work, 0x2a34));
    return rts_explode_expand_100161a0(work) - 0x306 < 1u ? 4u : 0u;
}
}
