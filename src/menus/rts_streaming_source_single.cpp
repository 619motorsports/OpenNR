#include "../platform/msvc_alias.h"
#include "rts_streaming_source.h"
#include "../physics/rts_profile.h"
#include "../physics/rts_startup_providers.h"
#include <intrin.h>

// The existing RTS image owner contains the 100587E8 pool and its 10058B28 pointer.
struct RtsImageZero;
extern "C" RtsImageZero rts_image_zero;

namespace nr2003::menus {

using nr::physics::rts_memory_allocate_1000c530;
using nr::physics::rts_memory_free_1000c5b0;
using nr::physics::rts_profile_read_file_10006680;

#pragma pack(push, 1)
#ifndef _WIN32
template<class T>
struct SinglePtr32 {
    volatile std::uint32_t token;
    T get() const {
        return nr::platform::u32_to_ptr<std::remove_pointer_t<T>>(token);
    }
    operator T() const { return get(); }
    explicit operator bool() const { return get() != nullptr; }
    SinglePtr32& operator=(T value) {
        token = nr::platform::ptr_to_u32(value);
        return *this;
    }
    SinglePtr32& operator=(std::nullptr_t) {
        token = 0u;
        return *this;
    }
    bool operator==(T other) const { return get() == other; }
    bool operator!=(T other) const { return get() != other; }
    bool operator==(std::nullptr_t) const { return get() == nullptr; }
    bool operator!=(std::nullptr_t) const { return get() != nullptr; }
};
#endif

struct SingleStreamBuffer {
#ifndef _WIN32
    SinglePtr32<const std::uintptr_t*> table;
    volatile std::uint32_t references;
    SinglePtr32<std::uint8_t*> bytes;
#else
    const std::uintptr_t* volatile table;
    volatile std::uint32_t references;
    std::uint8_t* volatile bytes;
#endif
    volatile std::uint8_t marked;
};

struct SingleStream {
#ifndef _WIN32
    SinglePtr32<const std::uintptr_t*> table;
#else
    const std::uintptr_t* volatile table;
#endif
    volatile std::uint32_t references;
    volatile std::uint32_t capacity;
    volatile std::uint32_t read_cursor;
    volatile std::uint32_t write_cursor;
#ifndef _WIN32
    SinglePtr32<std::uint8_t*> buffer;
#else
    std::uint8_t* volatile buffer;
#endif
    volatile std::uint32_t file_length;
    volatile std::uint32_t file_cursor;
    volatile std::uint32_t file_start;
#ifndef _WIN32
    SinglePtr32<void*> file;
    SinglePtr32<SingleStreamBuffer*> buffer_ref;
#else
    void* volatile file;
    SingleStreamBuffer* volatile buffer_ref;
#endif
    volatile std::uint8_t reset_pending;
    volatile std::uint8_t read_blocked;
    volatile std::uint8_t repeat;
    volatile std::uint8_t empty;
    volatile std::uint8_t external_buffer;
    volatile std::uint8_t closing;
    volatile std::uint8_t clone_enabled;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(SingleStream) == 0x33 && sizeof(SingleStreamBuffer) == 0xd), "");
NR_ASSERT_LAYOUT_32((offsetof(SingleStream, buffer) == 0x14 && offsetof(SingleStream, file) == 0x24), "");
NR_ASSERT_LAYOUT_32((offsetof(SingleStream, buffer_ref) == 0x28 && offsetof(SingleStream, closing) == 0x31), "");

namespace {
enum StreamSlot : std::size_t {
    retain_slot = 1, dispose_slot = 3, pump_slot = 6, file_slot = 8,
    start_slot = 9, length_slot = 10, deleting_destructor_slot = 17,
};
enum BufferSlot : std::size_t { retain_buffer_slot = 0, release_buffer_slot = 1, mark_buffer_slot = 3 };
using StreamAction = void (__thiscall*)(SingleStream*);
using StreamCountAction = void (__thiscall*)(SingleStream*, std::uint32_t);
using StreamFileAction = void (__thiscall*)(SingleStream*, void*);
using StreamDeleteAction = SingleStream* (__thiscall*)(SingleStream*, std::uint32_t);
using BufferAction = void (__thiscall*)(SingleStreamBuffer*);

#pragma pack(push, 1)
#ifndef _WIN32
struct PoolLink { SinglePtr32<PoolLink*> next; };
#else
struct PoolLink { PoolLink* volatile next; };
#endif
#pragma pack(pop)

PoolLink* single_stream_pool() {
    auto* image = reinterpret_cast<unsigned char*>(&rts_image_zero);
#ifndef _WIN32
    return nr::platform::u32_to_ptr<PoolLink>(*reinterpret_cast<const volatile std::uint32_t*>(image + 0x28b28));
#else
    return *reinterpret_cast<PoolLink* volatile*>(image + 0x28b28);
#endif
}

std::uint8_t* advance_bytes(std::uint8_t* bytes, std::uint32_t count) {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(bytes) + count);
}

// Keep the stock forward DWORD copy and byte tail, including overlapping ranges.
void copy_bytes(std::uint8_t* destination, std::uint8_t* source, std::uint32_t count) {
    const auto dwords = count / 4;
    __movsd(reinterpret_cast<unsigned long*>(destination),
        reinterpret_cast<const unsigned long*>(source), dwords);
    __movsb(advance_bytes(destination, dwords * 4), advance_bytes(source, dwords * 4), count % 4);
}

void clear_bytes(std::uint8_t* destination, std::uint32_t count) {
    const auto dwords = count / 4;
    __stosd(reinterpret_cast<unsigned long*>(destination), 0, dwords);
    __stosb(advance_bytes(destination, dwords * 4), 0, count % 4);
}
}

extern const std::uintptr_t single_stream_table_10025430[18];
__declspec(noinline) void __attribute__((thiscall)) close_single_stream_10013a50(SingleStream*);

// Keep the stock member names without letting Clang generate a different vtable.
extern "C" SingleStream* __attribute__((thiscall)) construct_single_stream_10013470(
    SingleStream*, std::uint32_t, std::uint8_t, std::uint8_t)
    NR_MSVC_ALIAS("??0cBufferedStreamingReadFromFile@@QAE@I_N0@Z");
extern "C" void __attribute__((thiscall)) destroy_single_stream_100134d0(SingleStream*)
    NR_MSVC_ALIAS("??1cBufferedStreamingReadFromFile@@UAE@XZ");

extern "C" __declspec(noinline) SingleStream* __attribute__((thiscall)) construct_single_stream_10013470(
    SingleStream* stream, std::uint32_t capacity, std::uint8_t repeat, std::uint8_t clone) {
    stream->capacity = capacity;
    stream->references = 1;
    stream->read_blocked = 1;
    stream->empty = 1;
    stream->read_cursor = 0;
    stream->repeat = repeat;
    stream->write_cursor = 0;
    stream->file_length = 0;
    stream->file_cursor = 0;
    stream->file_start = 0;
    stream->file = nullptr;
    stream->buffer_ref = nullptr;
    stream->reset_pending = 0;
    stream->external_buffer = 0;
    stream->closing = 0;
    stream->clone_enabled = clone;
    stream->table = single_stream_table_10025430;
    stream->buffer = nullptr;
    return stream;
}

extern "C" __declspec(noinline) void __attribute__((thiscall)) destroy_single_stream_100134d0(
    SingleStream* stream) {
    stream->table = single_stream_table_10025430;
    [[clang::musttail]] return close_single_stream_10013a50(stream);
}

__declspec(noinline) SingleStream* __cdecl allocate_single_stream_100134e0(std::uint32_t) {
    auto* pool = single_stream_pool();
    PoolLink* first = pool->next;
    if (first != nullptr) pool->next = static_cast<PoolLink*>(first->next);
    return reinterpret_cast<SingleStream*>(first);
}

__declspec(noinline) void __cdecl free_single_stream_10013500(SingleStream* stream, std::uint32_t) {
    auto* pool = single_stream_pool();
    PoolLink* first = pool->next;
    auto* slot = reinterpret_cast<PoolLink*>(stream);
    pool->next = slot;
    slot->next = first;
}

// A short read requires status 1. The wrapping path only checks for status zero.
__declspec(noinline) void __attribute__((thiscall)) read_single_stream_file_10013510(
    SingleStream* stream, std::uint8_t* destination, std::uint32_t count) {
    const auto cursor = stream->file_cursor;
    const auto remaining = stream->file_length - cursor;
    void* file = stream->file;
    if (count <= remaining) {
        if (rts_profile_read_file_10006680(file, destination, count) != 1) clear_bytes(destination, count);
        stream->file_cursor = stream->file_cursor + count;
        return;
    }

    const auto wrapped = count - remaining;
    if (rts_profile_read_file_10006680(file, destination, remaining) == 0) {
        // The unread tail stays untouched if the first part fails.
        clear_bytes(destination, remaining);
    } else {
        auto* tail = advance_bytes(destination, remaining);
        if (seek_stream_file_10006900(file, stream->file_start) == 0 ||
            rts_profile_read_file_10006680(file, tail, wrapped) == 0) {
            clear_bytes(tail, wrapped);
        }
    }
    stream->file_cursor = wrapped;
}

void __attribute__((thiscall)) pump_single_stream_100135d0(SingleStream* stream, std::uint32_t requested) {
    if (requested == 0 || stream->closing) {
        stream->read_blocked = 0;
        return;
    }

    const auto capacity = stream->capacity;
    if (capacity != 0 && stream->buffer == nullptr) {
        if (stream->external_buffer) return;

        // Both allocator calls use the same output word.
        void* allocation = stream;
        auto* home = static_cast<void* volatile*>(&allocation);
        const auto buffer_result = rts_memory_allocate_1000c530(&allocation, capacity);
        auto* bytes = static_cast<std::uint8_t*>(*home);
        if (buffer_result == 0) bytes = nullptr;
        stream->buffer = bytes;

        SingleStreamBuffer* reference = nullptr;
        if (rts_memory_allocate_1000c530(&allocation, sizeof(SingleStreamBuffer)) != 0) {
            reference = static_cast<SingleStreamBuffer*>(*home);
            if (reference != nullptr) {
                reference->table = stream_buffer_base_table_10025488;
                reference->table = stream_buffer_table_10025478;
                reference->bytes = bytes;
                reference->references = 1;
                reference->marked = 0;
            }
        }
        stream->buffer_ref = reference;
    }

    const auto reset = stream->reset_pending;
    auto write = stream->write_cursor;
    if (reset) {
        const auto start = stream->file_start;
        void* file = stream->file;
        stream->read_blocked = 1;
        seek_stream_file_10006900(file, start);
        stream->read_cursor = 0;
        stream->file_cursor = 0;
        stream->reset_pending = 0;
        stream->empty = 1;
        stream->write_cursor = 0;
        write = 0;
    }

    const auto empty = stream->empty;
    const auto read = stream->read_cursor;
    stream->read_blocked = empty;
    std::uint32_t count;
    if (empty) {
        count = capacity - 1;
        stream->empty = 0;
    } else if (read > write) {
        count = read - write - 1;
    } else {
        count = capacity - write + read - 1;
    }

    if (count > requested) count = requested;
    const auto cursor = stream->file_cursor;
    const auto remaining = stream->file_length - cursor;
    if (count > remaining && !stream->repeat) count = remaining;

    if (count != 0) {
        const auto position = stream->file_start + cursor;
        void* file = stream->file;
        if (seek_stream_file_10006900(file, position) != 0) {
            auto* destination = advance_bytes(stream->buffer, write);
            if (read > write) {
                read_single_stream_file_10013510(stream, destination, count);
                stream->read_blocked = 0;
                stream->write_cursor = write + count;
                return;
            }

            const auto contiguous = capacity - write;
            if (count <= contiguous) {
                read_single_stream_file_10013510(stream, destination, count);
                const auto next = (write + count) % stream->capacity;
                stream->read_blocked = 0;
                stream->write_cursor = next;
                return;
            }

            read_single_stream_file_10013510(stream, destination, contiguous);
            write = count - contiguous;
            read_single_stream_file_10013510(stream, stream->buffer, write);
        }
    }
    stream->write_cursor = write;
    stream->read_blocked = 0;
}

void __attribute__((thiscall)) pump_single_stream_capacity_10013780(SingleStream* stream) {
    const auto capacity = stream->capacity;
    stream_method<StreamCountAction>(stream, pump_slot)(stream, capacity);
}

// This slot returns a bool in AL. The caller receives the byte count separately.
bool __attribute__((thiscall)) read_single_stream_10013790(
    SingleStream* stream, std::uint8_t* const volatile* destination,
    std::uint32_t requested, std::uint32_t alignment, volatile std::uint32_t* transferred) {
    if (stream->read_blocked || stream->closing) {
        *transferred = 0;
        return true;
    }
    std::uint8_t* buffer = stream->buffer;
    if (buffer == nullptr || stream->empty) {
        *transferred = 0;
        return true;
    }

    const auto read = stream->read_cursor;
    const auto write = stream->write_cursor;
    *transferred = 0;
    *transferred = read > write ? stream->capacity - read + write : write - read;
    if (*transferred > requested) *transferred = requested;
    if (alignment > 1) *transferred = *transferred & ~(alignment - 1);

    auto count = *transferred;
    if (count == 0) {
        const auto length = stream->file_length;
        *transferred = 0;
        return length != stream->file_cursor || stream->repeat;
    }

    if (read < write) {
        if (auto* output = *destination) copy_bytes(output, advance_bytes(buffer, read), count);
        stream->read_cursor = read + *transferred;
        return true;
    }

    const auto contiguous = stream->capacity - read;
    if (count <= contiguous) {
        if (auto* output = *destination) copy_bytes(output, advance_bytes(buffer, read), count);
        const auto next = read + *transferred;
        stream->read_cursor = next % stream->capacity;
        return true;
    }

    if (auto* output = *destination) {
        copy_bytes(output, advance_bytes(buffer, read), contiguous);
        output = *destination;
        buffer = stream->buffer;
        count = *transferred;
        copy_bytes(advance_bytes(output, contiguous), buffer, count - contiguous);
    }
    stream->read_cursor = count - contiguous;
    return true;
}

SingleStream* __attribute__((thiscall)) clone_single_stream_10013910(SingleStream* stream) {
    if (!stream->clone_enabled) {
        stream_method<StreamAction>(stream, retain_slot)(stream);
        return stream;
    }

    auto* copy = allocate_single_stream_100134e0(sizeof(SingleStream));
    if (copy == nullptr) return nullptr;
    const auto repeat = stream->repeat;
    const auto capacity = stream->capacity;
    copy = construct_single_stream_10013470(copy, capacity, repeat, 1);
    if (copy == nullptr) return nullptr;

    void* file = stream->file;
    stream_method<StreamFileAction>(copy, file_slot)(copy, file);
    const auto start = stream->file_start;
    stream_method<StreamCountAction>(copy, start_slot)(copy, start);
    const auto length = stream->file_length;
    stream_method<StreamCountAction>(copy, length_slot)(copy, length);
    return copy;
}

void __attribute__((thiscall)) retain_single_stream_10013980(SingleStream* stream) {
    stream->references = stream->references + 1;
}

void __attribute__((thiscall)) release_single_stream_10013990(SingleStream* stream) {
    const auto references = stream->references - 1;
    stream->references = references;
    if (static_cast<std::int32_t>(references) <= 0) {
        [[clang::musttail]] return stream_method<StreamAction>(stream, dispose_slot)(stream);
    }
}

void __attribute__((thiscall)) dispose_single_stream_100139b0(SingleStream* stream) {
    if (stream != nullptr) stream_method<StreamDeleteAction>(stream, deleting_destructor_slot)(stream, 1);
}

void __attribute__((thiscall)) reset_single_stream_100139c0(SingleStream* stream) {
    stream->reset_pending = 1;
}

void __attribute__((thiscall)) set_single_stream_file_100139d0(SingleStream* stream, void* file) {
    stream->file = file;
}

void __attribute__((thiscall)) set_single_stream_offset_100139e0(SingleStream* stream, std::uint32_t start) {
    stream->file_start = start;
}

void __attribute__((thiscall)) set_single_stream_total_100139f0(SingleStream* stream, std::uint32_t length) {
    stream->file_length = length;
}

std::uint32_t __attribute__((thiscall)) get_single_stream_offset_10013a00(SingleStream* stream) {
    return stream->file_start;
}

std::uint32_t __attribute__((thiscall)) get_single_stream_total_10013a10(SingleStream* stream) {
    return stream->file_length;
}

void __attribute__((thiscall)) set_single_stream_buffer_10013a20(
    SingleStream* stream, std::uint8_t* buffer, std::uint32_t capacity) {
    if (buffer == nullptr || capacity == 0) return;
    stream->capacity = capacity;
    stream->read_cursor = 0;
    stream->buffer = buffer;
    stream->external_buffer = 1;
    stream->write_cursor = 0;
    stream->empty = 1;
}

void __attribute__((thiscall)) close_single_stream_10013a50(SingleStream* stream) {
    std::uint8_t* buffer = stream->buffer;
    if (buffer == nullptr || stream->external_buffer) return;

    SingleStreamBuffer* reference = stream->buffer_ref;
    stream->closing = 1;
    if (reference != nullptr) {
        stream_method<BufferAction>(reference, mark_buffer_slot)(reference);
        stream_method<BufferAction>(reference, release_buffer_slot)(reference);
        stream->read_cursor = 0;
        stream->buffer_ref = nullptr;
    } else {
        rts_memory_free_1000c5b0(buffer);
        stream->read_cursor = 0;
    }
    stream->buffer = nullptr;
    stream->write_cursor = 0;
    stream->empty = 1;
    stream->closing = 0;
}

bool __attribute__((thiscall)) single_stream_prepared_10013ac0(SingleStream*) {
    return true;
}

SingleStreamBuffer* __attribute__((thiscall)) retain_single_stream_buffer_10013ad0(SingleStream* stream) {
    SingleStreamBuffer* reference = stream->buffer_ref;
    if (reference != nullptr) stream_method<BufferAction>(reference, retain_buffer_slot)(reference);
    return reference;
}

SingleStream* __attribute__((thiscall)) delete_single_stream_10014520(SingleStream* stream, std::uint32_t flags) {
    destroy_single_stream_100134d0(stream);
    if (flags & 1) free_single_stream_10013500(stream, sizeof(SingleStream));
    return stream;
}

// RTS 10025430..10025477. Slot 17 is the deleting destructor.
const std::uintptr_t single_stream_table_10025430[18] = {
    reinterpret_cast<std::uintptr_t>(&clone_single_stream_10013910),
    reinterpret_cast<std::uintptr_t>(&retain_single_stream_10013980),
    reinterpret_cast<std::uintptr_t>(&release_single_stream_10013990),
    reinterpret_cast<std::uintptr_t>(&dispose_single_stream_100139b0),
    reinterpret_cast<std::uintptr_t>(&reset_single_stream_100139c0),
    reinterpret_cast<std::uintptr_t>(&read_single_stream_10013790),
    reinterpret_cast<std::uintptr_t>(&pump_single_stream_100135d0),
    reinterpret_cast<std::uintptr_t>(&pump_single_stream_capacity_10013780),
    reinterpret_cast<std::uintptr_t>(&set_single_stream_file_100139d0),
    reinterpret_cast<std::uintptr_t>(&set_single_stream_offset_100139e0),
    reinterpret_cast<std::uintptr_t>(&set_single_stream_total_100139f0),
    reinterpret_cast<std::uintptr_t>(&get_single_stream_offset_10013a00),
    reinterpret_cast<std::uintptr_t>(&get_single_stream_total_10013a10),
    reinterpret_cast<std::uintptr_t>(&set_single_stream_buffer_10013a20),
    reinterpret_cast<std::uintptr_t>(&close_single_stream_10013a50),
    reinterpret_cast<std::uintptr_t>(&single_stream_prepared_10013ac0),
    reinterpret_cast<std::uintptr_t>(&retain_single_stream_buffer_10013ad0),
    reinterpret_cast<std::uintptr_t>(&delete_single_stream_10014520)
};
NR_ASSERT_LAYOUT_32((sizeof(single_stream_table_10025430) == 0x48), "");

}
