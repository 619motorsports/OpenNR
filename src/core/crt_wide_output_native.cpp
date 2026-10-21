#include "crt_wide_output_native.h"
#include "crt_formatted_output.h"

#pragma optimize("", off)
namespace nr2003::core {
namespace {
CrtDescriptor* descriptor_record(std::int32_t descriptor) {
    if (descriptor == -1) return &crt_bad_descriptor_0075da60;
    const auto slot = reinterpret_cast<std::uintptr_t>(crt_descriptor_blocks_00faeb80) +
        static_cast<std::uint32_t>(descriptor >> 5) * 4u;
    auto* block = *reinterpret_cast<CrtDescriptor* volatile*>(slot);
    return reinterpret_cast<CrtDescriptor*>(reinterpret_cast<std::uintptr_t>(block) +
        (static_cast<std::uint32_t>(descriptor) & 31u) * 0x24u);
}
}

// Main 006D73A1..006D7499 uses the incoming stream word as conversion output storage.
std::uint16_t __cdecl crt_put_wide_006d73a1(volatile std::uint32_t character, CrtStream* volatile stream) {
    auto* captured = stream;
    auto& current = *static_cast<volatile CrtStream*>(captured);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&captured->flags) & 0x40u) == 0) {
        auto* descriptor = descriptor_record(current.descriptor);
        if ((static_cast<volatile std::uint8_t&>(descriptor->flags) & 0x80u) != 0) {
            using ConvertWord = std::int32_t (__cdecl*)(char*, std::uint32_t);
            const auto convert = reinterpret_cast<ConvertWord>(crt_wide_character_006d7144);
            const auto converted = convert(reinterpret_cast<char*>(const_cast<CrtStream**>(&stream)), character);
            if (converted == -1) {
                *thread_errno_006d0586() = 42;
                return 0xffff;
            }
            const auto total = converted == 1 ? 1u : 2u;
            for (unsigned index = 0; index != total; ++index) {
                const auto remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(current.remaining) - 1u);
                current.remaining = remaining;
                const auto* scratch = reinterpret_cast<const volatile std::uint8_t*>(&stream);
                std::int32_t result;
                if (remaining < 0) result = crt_flush_character_006cc4ac(static_cast<std::int8_t>(scratch[index]), captured);
                else {
                    auto* destination = current.current;
                    const auto byte = scratch[index];
                    *static_cast<volatile std::uint8_t*>(destination) = byte;
                    // The one-byte and second-byte paths read before increment; the first of two reads after it.
                    if (total == 2 && index == 0) {
                        current.current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(current.current) + 1u);
                        result = scratch[index];
                    } else {
                        result = scratch[index];
                        current.current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(current.current) + 1u);
                    }
                }
                if (result == -1) return 0xffff;
            }
            return static_cast<std::uint16_t>(character);
        }
    }
    const auto remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(current.remaining) - 2u);
    current.remaining = remaining;
    if (remaining < 0) return static_cast<std::uint16_t>(crt_flush_wide_006d8f34(static_cast<std::uint16_t>(character), captured));
    auto* destination = current.current;
    *reinterpret_cast<volatile std::uint16_t*>(destination) = static_cast<std::uint16_t>(character);
    current.current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(current.current) + 2u);
    return static_cast<std::uint16_t>(character);
}

// Main 006D8F34..006D905A reuses the incoming stream word as the write-result count.
std::uint32_t __cdecl crt_flush_wide_006d8f34(volatile std::uint32_t character, CrtStream* volatile stream) {
    auto* captured = stream;
    auto& current = *static_cast<volatile CrtStream*>(captured);
    auto flags = current.flags;
    const auto descriptor = current.descriptor;
    if ((flags & 0x82u) == 0 || (flags & 0x40u) != 0) {
        current.flags = flags | 0x20u;
        return 0xffff;
    }
    if ((flags & 1u) != 0) {
        current.remaining = 0;
        if ((flags & 0x10u) == 0) {
            current.flags = flags | 0x20u;
            return 0xffff;
        }
        current.current = current.buffer;
        current.flags = flags & ~1u;
    }
    flags = current.flags;
    current.remaining = 0;
    stream = nullptr;
    flags = (flags & ~0x10u) | 2u;
    current.flags = flags;
    if ((flags & 0x10cu) == 0) {
        if ((captured != &crt_static_streams_0075cc90[1] && captured != &crt_static_streams_0075cc90[2]) ||
                crt_descriptor_is_tty_006d711b(descriptor) == 0) crt_allocate_stream_buffer_006d646f(captured);
    }
    std::uint32_t pending;
    std::uint32_t saved_character;
    if ((*reinterpret_cast<volatile std::uint16_t*>(&captured->flags) & 0x108u) != 0) {
        auto* base = current.buffer;
        pending = reinterpret_cast<std::uintptr_t>(current.current) - reinterpret_cast<std::uintptr_t>(base);
        current.current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(base) + 2u);
        const auto capacity = *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uint8_t*>(captured) + 0x18);
        current.remaining = static_cast<std::int32_t>(capacity - 2u);
        if (static_cast<std::int32_t>(pending) > 0) {
            stream = reinterpret_cast<CrtStream*>(static_cast<std::uint32_t>(crt_write_descriptor_006d3dac(descriptor, base, pending)));
        } else if ((static_cast<volatile std::uint8_t&>(descriptor_record(descriptor)->flags) & 0x20u) != 0) {
            crt_seek_descriptor_006d46fa(descriptor, 0, 2);
        }
        base = current.buffer;
        saved_character = character;
        *reinterpret_cast<volatile std::uint16_t*>(base) = static_cast<std::uint16_t>(saved_character);
    } else {
        saved_character = character;
        pending = 2;
        *reinterpret_cast<volatile std::uint16_t*>(&character) = static_cast<std::uint16_t>(saved_character);
        stream = reinterpret_cast<CrtStream*>(static_cast<std::uint32_t>(crt_write_descriptor_006d3dac(
            descriptor, const_cast<const std::uint32_t*>(&character), pending)));
    }
    if (reinterpret_cast<std::uintptr_t>(stream) == pending) return saved_character & 0xffffu;
    current.flags |= 0x20u;
    return 0xffff;
}

}
#pragma optimize("", on)
