#include "rts_native_stream_operations.h"
#include "rts_native_lowio.h"
#include "../network/rts_message_format.h"

namespace nr::physics {

// rts.dll 1001730A, 34 bytes. The native wrapper captures one stream across both lock calls.
std::int32_t __cdecl rts_tell_stream_1001730a(RtsFile* stream) {
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    rts_lock_file(file);
    const auto result = rts_tell_stream_locked_1001732c(file);
    rts_unlock_file(file);
    return result;
}

// rts.dll 1001732C, 353 bytes. The actual incoming stream word becomes the read-buffer adjustment.
std::int32_t __cdecl rts_tell_stream_locked_1001732c(RtsFile* stream) {
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    const auto descriptor = file->descriptor;
    if (file->count < 0) file->count = 0;
    auto position = static_cast<std::uint32_t>(nr2003::network::rts_seek_descriptor_1001aff2(descriptor, 0, 1));
    if (static_cast<std::int32_t>(position) < 0) return -1;
    const auto flags = file->flags;
    if ((flags & 0x108u) == 0) return static_cast<std::int32_t>(position - static_cast<std::uint32_t>(file->count));
    const auto cursor = reinterpret_cast<std::uintptr_t>(file->cursor);
    const auto base = reinterpret_cast<std::uintptr_t>(file->base);
    auto offset = static_cast<std::uint32_t>(cursor - base);
    if ((flags & 3u) != 0) {
        if ((rts_lowio_entry(descriptor)->flags & 0x80u) != 0) {
            for (auto current = base; current < cursor; ++current) {
                if (*reinterpret_cast<const volatile std::uint8_t*>(current) == '\n') ++offset;
            }
        }
    } else if ((flags & 0x80u) == 0) {
        *rts_errno() = 22;
        return -1;
    }
    if (position == 0) return static_cast<std::int32_t>(offset);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&file->flags) & 1u) != 0) {
        const auto available = static_cast<std::uint32_t>(file->count);
        if (available == 0) {
            offset = 0;
        } else {
            *reinterpret_cast<volatile std::uint32_t*>(&stream) = static_cast<std::uint32_t>(cursor - base) + available;
            if ((rts_lowio_entry(descriptor)->flags & 0x80u) != 0) {
                const auto end = static_cast<std::uint32_t>(nr2003::network::rts_seek_descriptor_1001aff2(descriptor, 0, 2));
                bool extra;
                if (end == position) {
                    auto current = reinterpret_cast<std::uintptr_t>(file->base);
                    const auto limit = current + *reinterpret_cast<volatile std::uint32_t*>(&stream);
                    while (current < limit) {
                        if (*reinterpret_cast<const volatile std::uint8_t*>(current) == '\n') ++*reinterpret_cast<volatile std::uint32_t*>(&stream);
                        ++current;
                    }
                    extra = (reinterpret_cast<volatile std::uint8_t*>(&file->flags)[1] & 0x20u) != 0;
                } else {
                    nr2003::network::rts_seek_descriptor_1001aff2(descriptor, static_cast<std::int32_t>(position), 0);
                    auto capacity = 512u;
                    const auto buffered = *reinterpret_cast<volatile std::uint32_t*>(&stream);
                    if (buffered > capacity || (*reinterpret_cast<volatile std::uint8_t*>(&file->flags) & 8u) == 0
                        || (reinterpret_cast<volatile std::uint8_t*>(&file->flags)[1] & 4u) != 0) {
                        capacity = static_cast<std::uint32_t>(file->buffer_size);
                    }
                    *reinterpret_cast<volatile std::uint32_t*>(&stream) = capacity;
                    extra = (rts_lowio_entry(descriptor)->flags & 4u) != 0;
                }
                if (extra) ++*reinterpret_cast<volatile std::uint32_t*>(&stream);
            }
            position -= *reinterpret_cast<volatile std::uint32_t*>(&stream);
        }
    }
    return static_cast<std::int32_t>(offset + position);
}

// rts.dll 100175A4, 44 bytes. Reload all three actual argument words after locking.
std::int32_t __cdecl rts_seek_stream_100175a4(RtsFile* stream, std::int32_t distance, std::uint32_t origin) {
    rts_lock_file(*reinterpret_cast<RtsFile* volatile*>(&stream));
    const auto where = *reinterpret_cast<volatile std::uint32_t*>(&origin);
    const auto offset = *reinterpret_cast<volatile std::int32_t*>(&distance);
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    const auto result = rts_seek_stream_locked_100175d0(file, offset, where);
    rts_unlock_file(*reinterpret_cast<RtsFile* volatile*>(&stream));
    return result;
}

// rts.dll 100175D0, 141 bytes. Relative seek updates the actual incoming distance word after tell.
__declspec(noinline) std::int32_t __cdecl rts_seek_stream_locked_100175d0(RtsFile* stream, std::int32_t distance, std::uint32_t origin) {
    auto* file = *reinterpret_cast<RtsFile* volatile*>(&stream);
    const auto flags = file->flags;
    if ((flags & 0x83u) == 0) {
        *rts_errno() = 22;
        return -1;
    }
    auto where = *reinterpret_cast<volatile std::uint32_t*>(&origin);
    if (where != 0 && where != 1 && where != 2) {
        *rts_errno() = 22;
        return -1;
    }
    file->flags = flags & 0xffffffefu;
    if (where == 1) {
        const auto position = static_cast<std::uint32_t>(rts_tell_stream_locked_1001732c(file));
        *reinterpret_cast<volatile std::uint32_t*>(&distance) += position;
        where = 0;
    }
    rts_flush(file);
    const auto current_flags = file->flags;
    if ((current_flags & 0x80u) != 0) file->flags = current_flags & 0xfffffffcu;
    else if ((current_flags & 1u) != 0 && (current_flags & 8u) != 0 && (current_flags & 0x400u) == 0) file->buffer_size = 512;
    const auto offset = *reinterpret_cast<volatile std::int32_t*>(&distance);
    const auto handle = file->descriptor;
    const auto result = nr2003::network::rts_seek_descriptor_1001aff2(handle, offset, where);
    return result != -1 ? 0 : -1;
}

}
