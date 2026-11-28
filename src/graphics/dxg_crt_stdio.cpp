#include "dxg_crt_stream.h"

#include <windows.h>

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace nr::graphics {

void __cdecl fail_dxg_crt_10086cca(std::int32_t);
void __cdecl dxg_crt_lock_1008b1f1(std::int32_t);
void __cdecl dxg_crt_unlock_1008b252(std::int32_t);
void* __cdecl dxg_crt_calloc_100881af(std::uint32_t, std::uint32_t);
void __cdecl dxg_crt_free_10087447(void*);

// These providers own the DirectX CRT descriptor table, not the main EXE's table.
struct DxgCrtDescriptor;
extern DxgCrtDescriptor* volatile dxg_crt_descriptor_blocks_100e17c0[64];
std::int32_t __cdecl dxg_crt_write_descriptor_10091a4a(std::int32_t, const void*, std::uint32_t);
std::int32_t __cdecl dxg_crt_commit_descriptor_10091ee7(std::int32_t);
std::int32_t __cdecl dxg_crt_close_descriptor_100937f5(std::int32_t);

namespace {

struct LockedStream {
    DxgCrtStream stream;
    CRITICAL_SECTION lock;
};

static_assert(sizeof(DxgCrtStream) == 0x20);
static_assert(offsetof(DxgCrtStream, flags) == 0x0c);
static_assert(offsetof(DxgCrtStream, descriptor) == 0x10);
static_assert(offsetof(DxgCrtStream, temporary_name) == 0x1c);
static_assert(offsetof(LockedStream, lock) == 0x20);

constexpr std::int32_t static_stream_count = 20;
constexpr std::int32_t first_static_stream_lock = 28;
constexpr std::int32_t stream_table_lock = 2;
constexpr std::uint32_t active_stream_flags = 0x83;
constexpr std::uint32_t write_flag = 0x02;
constexpr std::uint32_t owned_buffer_flag = 0x08;
constexpr std::uint32_t error_flag = 0x20;
constexpr std::uint32_t string_stream_flag = 0x40;
constexpr std::uint32_t read_write_flag = 0x80;
constexpr std::uint32_t buffered_flags = 0x108;
constexpr std::uint32_t commit_flag = 0x4000;

CRITICAL_SECTION* stream_lock(DxgCrtStream* stream) {
    return &reinterpret_cast<LockedStream*>(stream)->lock;
}

std::uint8_t low_flags(const DxgCrtStream* stream) {
    return *reinterpret_cast<const volatile std::uint8_t*>(&stream->flags);
}

// 10089DD0. Align first, then check four bytes at a time.
std::int32_t string_stream_length_10089dd0(const std::uint8_t* input) {
    const auto* cursor = input;
    while ((reinterpret_cast<std::uintptr_t>(cursor) & 3) != 0) {
        if (!*cursor) return static_cast<std::int32_t>(cursor - input);
        ++cursor;
    }
    for (;; cursor += 4) {
        std::uint32_t word;
        std::memcpy(&word, cursor, sizeof(word));
        if ((((word + 0x7efefeffu) ^ ~word) & 0x81010100u) == 0) continue;
        for (unsigned index = 0; index < 4; ++index) {
            if (!cursor[index]) return static_cast<std::int32_t>(cursor + index - input);
        }
    }
}

} // namespace

// 100860FE. The scan stream reads directly from the caller's string.
int __cdecl dxg_crt_sscanf_100860fe(const char* input, const char* format, ...) {
    auto* buffer = reinterpret_cast<std::uint8_t*>(const_cast<char*>(input));
    DxgCrtStream stream;
    stream.current = stream.buffer = buffer;
    stream.flags = 0x49;
    stream.remaining = string_stream_length_10089dd0(buffer);
    std::va_list arguments;
    va_start(arguments, format);
    const auto count = dxg_crt_scan_stream_10089311(&stream, format, arguments);
    va_end(arguments);
    return count;
}

// 10087361. The string stream keeps the native byte limit and termination rule.
int __cdecl dxg_crt_vsnprintf_10087361(char* output, std::int32_t limit, const char* format, std::va_list arguments) {
    auto* buffer = reinterpret_cast<std::uint8_t*>(output);
    DxgCrtStream stream;
    stream.current = stream.buffer = buffer;
    stream.flags = 0x42;
    stream.remaining = limit;
    const auto count = dxg_crt_format_stream_10089fd8(&stream, format, arguments);
    const auto count_before_end = stream.remaining;
    const auto remaining = count_before_end == (std::numeric_limits<std::int32_t>::min)()
        ? (std::numeric_limits<std::int32_t>::max)() : count_before_end - 1;
    stream.remaining = remaining;
    if (remaining >= 0) *stream.current = 0;
    else dxg_crt_flush_character_10089ec0(0, &stream);
    return count;
}

int __cdecl dxg_crt_snprintf_10086da3(char* output, std::int32_t limit, const char* format, ...) {
    std::va_list arguments;
    va_start(arguments, format);
    const auto count = dxg_crt_vsnprintf_10087361(output, limit, format, arguments);
    va_end(arguments);
    return count;
}

int __cdecl dxg_crt_sprintf_1008620b(char* output, const char* format, ...) {
    std::va_list arguments;
    va_start(arguments, format);
    const auto count = dxg_crt_vsnprintf_10087361(output, (std::numeric_limits<std::int32_t>::max)(), format, arguments);
    va_end(arguments);
    return count;
}

std::uint8_t dxg_crt_stdin_buffer_100e18e0[0x1000];
DxgCrtStream dxg_crt_static_streams_100b1960[static_stream_count]{
    {dxg_crt_stdin_buffer_100e18e0, 0, dxg_crt_stdin_buffer_100e18e0, 0x101, 0, 0, 0x1000, nullptr},
    {nullptr, 0, nullptr, 2, 1, 0, 0, nullptr},
    {nullptr, 0, nullptr, 2, 2, 0, 0, nullptr},
};
DxgCrtStream* volatile* volatile dxg_crt_stream_table_100e18d4;
volatile std::int32_t dxg_crt_stream_count_100e28e0;

// 1008673B. The C initializer publishes the allocation before checking it.
void __cdecl dxg_crt_initialize_streams_1008673b() {
    auto count = dxg_crt_stream_count_100e28e0;
    if (count == 0) {
        count = 512;
        dxg_crt_stream_count_100e28e0 = count;
    } else if (count < static_stream_count) {
        count = static_stream_count;
        dxg_crt_stream_count_100e28e0 = count;
    }
    auto* table = static_cast<DxgCrtStream**>(
        dxg_crt_calloc_100881af(static_cast<std::uint32_t>(count), sizeof(DxgCrtStream*)));
    dxg_crt_stream_table_100e18d4 = table;
    if (!table) {
        dxg_crt_stream_count_100e28e0 = static_stream_count;
        table = static_cast<DxgCrtStream**>(dxg_crt_calloc_100881af(static_stream_count, sizeof(DxgCrtStream*)));
        dxg_crt_stream_table_100e18d4 = table;
        if (!table) fail_dxg_crt_10086cca(26);
    }
    for (std::int32_t index = 0; index < static_stream_count; ++index) {
        dxg_crt_stream_table_100e18d4[index] = &dxg_crt_static_streams_100b1960[index];
    }
    for (std::int32_t index = 0; index < 3; ++index) {
        const auto* entry = reinterpret_cast<const std::byte*>(dxg_crt_descriptor_blocks_100e17c0[0]) + index * 0x24;
        const auto handle = *reinterpret_cast<HANDLE const volatile*>(entry);
        if (!handle || handle == INVALID_HANDLE_VALUE) dxg_crt_static_streams_100b1960[index].descriptor = -1;
    }
}

namespace {

// 10086826 and 10086878: the table index selects the lock.
void lock_stream_index(std::int32_t index, DxgCrtStream* stream) {
    if (index < static_stream_count) dxg_crt_lock_1008b1f1(index + first_static_stream_lock);
    else EnterCriticalSection(stream_lock(stream));
}

void unlock_stream_index(std::int32_t index, DxgCrtStream* stream) {
    if (index < static_stream_count) dxg_crt_unlock_1008b252(index + first_static_stream_lock);
    else LeaveCriticalSection(stream_lock(stream));
}

} // namespace

// 100867F7 and 10086849: the single-stream paths use pointer membership instead.
void __cdecl dxg_crt_lock_stream_100867f7(DxgCrtStream* stream) {
    const auto offset = reinterpret_cast<std::uintptr_t>(stream) -
        reinterpret_cast<std::uintptr_t>(dxg_crt_static_streams_100b1960);
    if (offset <= sizeof(dxg_crt_static_streams_100b1960) - sizeof(*stream)) {
        dxg_crt_lock_1008b1f1(first_static_stream_lock + static_cast<std::int32_t>(offset / sizeof(*stream)));
    } else {
        EnterCriticalSection(stream_lock(stream));
    }
}

void __cdecl dxg_crt_unlock_stream_10086849(DxgCrtStream* stream) {
    const auto offset = reinterpret_cast<std::uintptr_t>(stream) -
        reinterpret_cast<std::uintptr_t>(dxg_crt_static_streams_100b1960);
    if (offset <= sizeof(dxg_crt_static_streams_100b1960) - sizeof(*stream)) {
        dxg_crt_unlock_1008b252(first_static_stream_lock + static_cast<std::int32_t>(offset / sizeof(*stream)));
    } else {
        LeaveCriticalSection(stream_lock(stream));
    }
}

// 1008B5DD. Even a failed write resets the count and current pointer.
std::int32_t __cdecl dxg_crt_flush_buffer_1008b5dd(DxgCrtStream* stream) {
    std::int32_t result = 0;
    const auto flags = stream->flags;
    if ((flags & 3) == write_flag && (flags & buffered_flags) != 0) {
        const auto* const buffer = stream->buffer;
        const auto count = reinterpret_cast<std::uintptr_t>(stream->current) -
            reinterpret_cast<std::uintptr_t>(buffer);
        if (static_cast<std::int32_t>(count) > 0) {
            if (dxg_crt_write_descriptor_10091a4a(stream->descriptor, buffer, count) != static_cast<std::int32_t>(count)) {
                stream->flags |= error_flag;
                result = -1;
            } else if (const auto updated_flags = stream->flags; updated_flags & read_write_flag) {
                stream->flags = updated_flags & ~write_flag;
            }
        }
    }
    auto* const buffer = stream->buffer;
    stream->remaining = 0;
    stream->current = buffer;
    return result;
}

// 1008B5AF. Commit only after a successful buffer flush.
std::int32_t __cdecl dxg_crt_flush_stream_1008b5af(DxgCrtStream* stream) {
    if (dxg_crt_flush_buffer_1008b5dd(stream) != 0) return -1;
    if ((reinterpret_cast<const volatile std::uint8_t*>(&stream->flags)[1] & (commit_flag >> 8)) != 0 &&
        dxg_crt_commit_descriptor_10091ee7(stream->descriptor) != 0) return -1;
    return 0;
}

// 1008B642. Re-read the table after acquiring and before releasing each stream lock.
std::int32_t __cdecl dxg_crt_flush_streams_1008b642(std::int32_t mode) {
    std::int32_t flushed = 0;
    std::int32_t result = 0;
    dxg_crt_lock_1008b1f1(stream_table_lock);
    for (std::int32_t index = 0; index < dxg_crt_stream_count_100e28e0; ++index) {
        auto* stream = dxg_crt_stream_table_100e18d4[index];
        if (!stream || (low_flags(stream) & active_stream_flags) == 0) continue;
        lock_stream_index(index, stream);
        stream = dxg_crt_stream_table_100e18d4[index];
        const auto flags = stream->flags;
        if ((flags & active_stream_flags) != 0) {
            if (mode == 1) {
                if (dxg_crt_flush_stream_1008b5af(stream) != -1) ++flushed;
            } else if (mode == 0 && (flags & write_flag) != 0) {
                if (dxg_crt_flush_stream_1008b5af(stream) == -1) result = -1;
            }
        }
        unlock_stream_index(index, dxg_crt_stream_table_100e18d4[index]);
    }
    dxg_crt_unlock_1008b252(stream_table_lock);
    return mode == 1 ? flushed : result;
}

// 1008B639. Mode 1 counts all successful flushes, including input streams.
std::int32_t __cdecl dxg_crt_flush_all_1008b639() {
    return dxg_crt_flush_streams_1008b642(1);
}

// 100938D5. Do not release caller-supplied buffers.
void __cdecl dxg_crt_free_stream_buffer_100938d5(DxgCrtStream* stream) {
    const auto flags = stream->flags;
    if ((flags & active_stream_flags) != 0 && (flags & owned_buffer_flag) != 0) {
        dxg_crt_free_10087447(stream->buffer);
        *reinterpret_cast<volatile std::uint16_t*>(&stream->flags) &= 0xfbf7;
        stream->current = nullptr;
        stream->buffer = nullptr;
        stream->remaining = 0;
    }
}

// 10091E9B. Descriptor failure leaves the temporary name allocated.
std::int32_t __cdecl dxg_crt_close_stream_locked_10091e9b(DxgCrtStream* stream) {
    std::int32_t result = -1;
    if ((low_flags(stream) & active_stream_flags) != 0) {
        result = dxg_crt_flush_buffer_1008b5dd(stream);
        dxg_crt_free_stream_buffer_100938d5(stream);
        if (dxg_crt_close_descriptor_100937f5(stream->descriptor) < 0) {
            result = -1;
        } else if (auto* name = stream->temporary_name) {
            dxg_crt_free_10087447(name);
            stream->temporary_name = nullptr;
        }
    }
    stream->flags = 0;
    return result;
}

// 10091E6A. String streams clear their flags without touching a descriptor.
std::int32_t __cdecl dxg_crt_close_stream_10091e6a(DxgCrtStream* stream) {
    if ((low_flags(stream) & string_stream_flag) != 0) {
        stream->flags = 0;
        return -1;
    }
    dxg_crt_lock_stream_100867f7(stream);
    const auto result = dxg_crt_close_stream_locked_10091e9b(stream);
    dxg_crt_unlock_stream_10086849(stream);
    return result;
}

// 1008B52E. Keep standard streams and discard each allocated record, even if inactive.
std::int32_t __cdecl dxg_crt_close_open_streams_1008b52e() {
    std::int32_t closed = 0;
    dxg_crt_lock_1008b1f1(stream_table_lock);
    for (std::int32_t index = 3; index < dxg_crt_stream_count_100e28e0; ++index) {
        auto* const stream = dxg_crt_stream_table_100e18d4[index];
        if (!stream) continue;
        if ((low_flags(stream) & active_stream_flags) != 0 && dxg_crt_close_stream_10091e6a(stream) != -1) ++closed;
        if (index >= static_stream_count) {
            DeleteCriticalSection(stream_lock(dxg_crt_stream_table_100e18d4[index]));
            dxg_crt_free_10087447(dxg_crt_stream_table_100e18d4[index]);
            dxg_crt_stream_table_100e18d4[index] = nullptr;
        }
    }
    dxg_crt_unlock_1008b252(stream_table_lock);
    return closed;
}

} // namespace nr::graphics
