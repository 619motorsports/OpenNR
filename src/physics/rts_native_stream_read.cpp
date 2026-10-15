#include "rts_concrete_file.h"
#include "rts_native_scan.h"
#include "rts_native_crt_startup.h"

namespace nr::physics {

// rts.dll 1001748D, 47 bytes. Reload the incoming arguments after the lock provider.
std::uint32_t __cdecl rts_read_stream_1001748d(void* output, std::uint32_t size,
    std::uint32_t count, RtsFile* stream) {
    rts_lock_file(*reinterpret_cast<RtsFile* volatile*>(&stream));
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    const auto elements = *reinterpret_cast<volatile std::uint32_t*>(&count);
    const auto width = *reinterpret_cast<volatile std::uint32_t*>(&size);
    auto* destination = *reinterpret_cast<void* volatile*>(&output);
    const auto result = rts_read_stream_locked_100174bc(destination, width, elements, file);
    rts_unlock_file(*reinterpret_cast<RtsFile* volatile*>(&stream));
    return result;
}

// rts.dll 100174BC, 232 bytes. Keep unsigned counts and the native WORD flag tests.
std::uint32_t __cdecl rts_read_stream_locked_100174bc(void* output, std::uint32_t size,
    std::uint32_t count, RtsFile* stream) {
    const auto width = *reinterpret_cast<volatile std::uint32_t*>(&size);
    const auto total = width * *reinterpret_cast<volatile std::uint32_t*>(&count);
    auto* destination = static_cast<std::uint8_t*>(*reinterpret_cast<void* volatile*>(&output));
    std::uint32_t remaining = total;
    if (total == 0) return 0;
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    auto* flags = reinterpret_cast<volatile std::uint16_t*>(&file->flags);
    std::uint32_t capacity = (*flags & 0x10cu) != 0
        ? static_cast<std::uint32_t>(file->buffer_size) : 0x1000u;
    do {
        if ((*flags & 0x10cu) != 0) {
            const auto available = static_cast<std::uint32_t>(file->count);
            if (available != 0) {
                const auto copied = remaining < available ? remaining : available;
                rts_memcpy_1001b3f0(destination, file->cursor, copied);
                remaining -= copied;
                file->count = static_cast<std::int32_t>(static_cast<std::uint32_t>(file->count) - copied);
                file->cursor = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(file->cursor) + copied);
                destination = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(destination) + copied);
                continue;
            }
        }
        if (remaining >= capacity) {
            const auto bytes = capacity == 0 ? remaining : remaining - remaining % capacity;
            const auto read = rts_read_1001b1a6(file->descriptor, destination, bytes);
            if (read == 0) {
                file->flags |= 0x10u;
                break;
            }
            if (read == -1) {
                file->flags |= 0x20u;
                break;
            }
            remaining -= static_cast<std::uint32_t>(read);
            destination = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(destination) + static_cast<std::uint32_t>(read));
        } else {
            const auto character = rts_filbuf_1001b0ca(file);
            if (character == UINT32_MAX) break;
            *reinterpret_cast<volatile std::uint8_t*>(destination) = static_cast<std::uint8_t>(character);
            capacity = static_cast<std::uint32_t>(file->buffer_size);
            destination = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(destination) + 1u);
            --remaining;
        }
    } while (remaining != 0);
    if (remaining == 0) return *reinterpret_cast<volatile std::uint32_t*>(&count);
    return (total - remaining) / *reinterpret_cast<volatile std::uint32_t*>(&size);
}

}
