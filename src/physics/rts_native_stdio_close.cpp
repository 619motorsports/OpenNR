#include "rts_native_stdio.h"

namespace nr::physics {

// rts.dll 0x1001a41c: 20-byte entry plus actual 129-byte tail at 0x1001f81b.
std::int32_t __cdecl rts_flushall_1001a41c() {
    const auto flushed = rts_flushall();
    if (rts_callable_exit_10058b94 == 0) return flushed;
    std::int32_t closed = 0;
    rts_profile_lock_1001a7ec(2);
    for (std::int32_t index = 3; index < rts_stream_limit_1005a380; ++index) {
        auto* stream = rts_stream_table_10059364[index];
        if (stream != nullptr) {
            if ((*reinterpret_cast<const volatile std::uint8_t*>(&stream->flags) & 0x83) != 0 &&
                rts_fclose(stream) != -1) ++closed;
            if (index >= 20) {
                stream = rts_stream_table_10059364[index];
                DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(reinterpret_cast<std::uintptr_t>(stream) + 32));
                rts_profile_crt_free_1001a9b6(rts_stream_table_10059364[index]);
                // Native 1001F881 reads the fresh table slot before clearing it.
                *reinterpret_cast<volatile std::uint32_t*>(
                    reinterpret_cast<std::uintptr_t>(rts_stream_table_10059364) +
                    static_cast<std::uint32_t>(index) * 4u) &= 0u;
            }
        }
    }
    rts_profile_unlock_1001a84d(2);
    return closed;
}

// rts.dll 0x10017207, 49 bytes (fclose).
std::int32_t __cdecl rts_fclose(RtsFile* stream) {
    if ((*reinterpret_cast<const volatile std::uint8_t*>(&stream->flags) & 0x40) != 0) {
        stream->flags &= 0u;
        return -1;
    }
    rts_lock_file(stream);
    const auto result = rts_fclose_lk(stream);
    rts_unlock_file(stream);
    return result;
}

// rts.dll 0x10017238, 76 bytes (_fclose_lk).
std::int32_t __cdecl rts_fclose_lk(RtsFile* stream) {
    std::int32_t result = -1;
    if ((*reinterpret_cast<const volatile std::uint8_t*>(&stream->flags) & 0x83) != 0) {
        result = rts_flush(stream);
        rts_freebuf(stream);
        if (rts_close(stream->descriptor) < 0) result = -1;
        else {
            const auto temporary = stream->temporary_name;
            if (temporary != nullptr) {
                rts_profile_crt_free_1001a9b6(temporary);
                // Native 10017276 clears the pointer with a DWORD read and write.
                *reinterpret_cast<volatile std::uint32_t*>(
                    reinterpret_cast<std::uintptr_t>(stream) + 0x1cu) &= 0u;
            }
        }
    }
    stream->flags &= 0u;
    return result;
}

// rts.dll 0x1001ab7f, 43 bytes (_freebuf). The flag update is a WORD operation.
void __cdecl rts_freebuf(RtsFile* stream) {
    const auto flags = stream->flags;
    if ((flags & 0x83) != 0 && (flags & 8) != 0) {
        rts_profile_crt_free_1001a9b6(stream->base);
        auto* low_flags = reinterpret_cast<volatile std::uint16_t*>(&stream->flags);
        *low_flags &= 0xfbf7;
        stream->cursor = nullptr;
        stream->base = nullptr;
        stream->count = 0;
    }
}

}
