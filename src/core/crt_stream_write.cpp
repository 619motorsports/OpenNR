#include "crt_stream_write.h"
#include "crt_formatted_output.h"
#include "crt_memory.h"

namespace nr2003::core {

// NR2003.exe 006C8B60, 47 bytes. Lock even when the product wraps to zero.
std::uint32_t __cdecl crt_write_stream_006c8b60(
    const void* input, std::uint32_t size, std::uint32_t count, CrtStream* stream) {
    crt_lock_stream_006c7c8c(stream);
    const auto result = crt_write_stream_locked_006c8b8f(input, size, count, stream);
    crt_unlock_stream_006c7cde(stream);
    return result;
}

// NR2003.exe 006C8B8F, 266 bytes.
std::uint32_t __cdecl crt_write_stream_locked_006c8b8f(
    const void* input, std::uint32_t size, std::uint32_t count, CrtStream* stream) {
    const auto total = size * count;
    if (total == 0) return 0;
    auto remaining = total;
    auto source = reinterpret_cast<std::uintptr_t>(input);
    auto* const capacity = reinterpret_cast<const volatile std::uint32_t*>(stream->unknown_14 + 4);
    const auto* flag_word = reinterpret_cast<const volatile std::uint16_t*>(&stream->flags);
    auto block = (*flag_word & 0x10c) != 0 ? *capacity : 0x1000u;
    do {
        const auto buffered = stream->flags & 0x108;
        const auto available = buffered ? static_cast<std::uint32_t>(stream->remaining) : 0u;
        if (available != 0) {
            const auto copied = remaining < available ? remaining : available;
            crt_move_006d3fa0(stream->current, reinterpret_cast<const void*>(source), copied);
            auto* const room = reinterpret_cast<volatile std::uint32_t*>(&stream->remaining);
            *room -= copied;
            auto* const current = reinterpret_cast<std::uint8_t* volatile*>(&stream->current);
            *current = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(*current) + copied);
            remaining -= copied;
            source += copied;
        } else if (remaining >= block) {
            if (buffered && crt_flush_buffer_006d2f4a(stream) != 0) break;
            const auto requested = block != 0 ? remaining - remaining % block : remaining;
            const auto written = static_cast<std::uint32_t>(
                crt_write_descriptor_006d3dac(stream->descriptor, reinterpret_cast<const void*>(source), requested));
            if (written != 0xffffffffu) {
                source += written;
                remaining -= written;
            }
            if (written == 0xffffffffu || written < requested) {
                stream->flags |= 0x20;
                break;
            }
        } else {
            const auto byte = *reinterpret_cast<const volatile std::int8_t*>(source);
            if (crt_flush_character_006cc4ac(byte, stream) == -1) break;
            ++source;
            block = *capacity;
            --remaining;
            if (static_cast<std::int32_t>(block) <= 0) block = 1;
        }
    } while (remaining != 0);
    return remaining == 0 ? count : (total - remaining) / size;
}

}
