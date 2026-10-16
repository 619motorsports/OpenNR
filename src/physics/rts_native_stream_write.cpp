#include "rts_native_stream_operations.h"
#include "rts_native_crt_startup.h"
#include "../network/rts_message_format.h"

namespace nr::physics {

// rts.dll 1001765D, 47 bytes. Retain actual argument reloads after lock and before unlock.
std::uint32_t __cdecl rts_write_stream_1001765d(const void* input, std::uint32_t size, std::uint32_t count, RtsFile* stream) {
    rts_lock_file(*reinterpret_cast<RtsFile* volatile*>(&stream));
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    const auto elements = *reinterpret_cast<volatile std::uint32_t*>(&count);
    const auto width = *reinterpret_cast<volatile std::uint32_t*>(&size);
    const auto* buffer = *reinterpret_cast<const void* volatile*>(&input);
    const auto result = rts_write_stream_locked_1001768c(buffer, width, elements, file);
    rts_unlock_file(*reinterpret_cast<RtsFile* volatile*>(&stream));
    return result;
}

// rts.dll 1001768C, 266 bytes. The actual stream word becomes capacity, and the input word advances in place.
__declspec(noinline) std::uint32_t __cdecl rts_write_stream_locked_1001768c(const void* input, std::uint32_t size, std::uint32_t count, RtsFile* stream) {
    const auto width = *reinterpret_cast<volatile std::uint32_t*>(&size);
    const auto total = width * *reinterpret_cast<volatile std::uint32_t*>(&count);
    auto* buffer = *reinterpret_cast<const void* volatile*>(&input);
    *reinterpret_cast<const void* volatile*>(&input) = buffer;
    auto remaining = total;
    if (total == 0) return 0;
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    const auto flags = *reinterpret_cast<volatile std::uint16_t*>(&file->flags);
    *reinterpret_cast<volatile std::uint32_t*>(&stream) = (flags & 0x10cu) != 0
        ? static_cast<std::uint32_t>(file->buffer_size) : 0x1000u;
    do {
        const auto buffered = file->flags & 0x108u;
        if (buffered != 0) {
            const auto available = static_cast<std::uint32_t>(file->count);
            if (available != 0) {
                const auto copied = remaining < available ? remaining : available;
                rts_memcpy_1001b3f0(file->cursor, *reinterpret_cast<const void* volatile*>(&input), copied);
                file->count = static_cast<std::int32_t>(static_cast<std::uint32_t>(file->count) - copied);
                file->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(file->cursor) + copied);
                remaining -= copied;
                *reinterpret_cast<volatile std::uint32_t*>(&input) += copied;
                continue;
            }
        }
        const auto capacity = *reinterpret_cast<volatile std::uint32_t*>(&stream);
        if (remaining >= capacity) {
            if (buffered != 0 && rts_flush(file) != 0) break;
            const auto current_capacity = *reinterpret_cast<volatile std::uint32_t*>(&stream);
            const auto bytes = current_capacity == 0 ? remaining : remaining - remaining % current_capacity;
            const auto* current = *reinterpret_cast<const void* volatile*>(&input);
            const auto descriptor = file->descriptor;
            const auto written = static_cast<std::uint32_t>(rts_write_1001a567(descriptor, current, bytes));
            if (written == UINT32_MAX) {
                file->flags |= 0x20u;
                break;
            }
            *reinterpret_cast<volatile std::uint32_t*>(&input) += written;
            remaining -= written;
            if (written < bytes) {
                file->flags |= 0x20u;
                break;
            }
        } else {
            const auto* current = *reinterpret_cast<const std::int8_t* volatile*>(&input);
            const auto character = *reinterpret_cast<const volatile std::int8_t*>(current);
            if (nr2003::network::rts_flush_character_10018341(character, file) == -1) break;
            ++*reinterpret_cast<volatile std::uint32_t*>(&input);
            const auto next_capacity = static_cast<std::uint32_t>(file->buffer_size);
            --remaining;
            *reinterpret_cast<volatile std::uint32_t*>(&stream) = next_capacity;
            if (static_cast<std::int32_t>(next_capacity) <= 0) *reinterpret_cast<volatile std::uint32_t*>(&stream) = 1;
        }
    } while (remaining != 0);
    if (remaining == 0) return *reinterpret_cast<volatile std::uint32_t*>(&count);
    return (total - remaining) / *reinterpret_cast<volatile std::uint32_t*>(&size);
}

}
