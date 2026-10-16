#include "rts_archive_file.h"

namespace nr::physics {
using archive_detail::field;

// rts.dll 10003340, 77 bytes. The charge uses the captured owner and requested size.
void* __thiscall RtsArchiveCacheEntryOpaque::construct_10003340(void* owner, void* key, std::uint32_t bytes) {
    field<void*>(this) = key;
    field<void*>(this, 4) = nullptr;
    field<std::uint32_t>(this, 8) = bytes;
    field<void*>(this, 0xc) = nullptr;
    field<void*>(this, 0x10) = nullptr;
    field<void*>(this, 0x14) = owner;
    if (bytes) {
        field<void*>(this, 4) = rts_archive_buffer_acquire_10003390(bytes);
        if (owner) field<std::uint32_t>(owner, 0x30) = field<std::uint32_t>(owner, 0x30) + bytes;
    }
    return this;
}

// rts.dll 10003390, 234 bytes. Allocation writes through the actual incoming count word.
__declspec(noinline) void* __cdecl rts_archive_buffer_acquire_10003390(std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    void* allocated;
    auto* head = field<void*>(rts_archive_buffer_head_1003bd18);
    void* descriptor;
    if (!head) {
        const auto result = rts_memory_allocate_1000c530(&allocated, 16);
        if (!result || !(descriptor = *reinterpret_cast<void* volatile*>(&allocated))) {
            field<void*>(rts_archive_buffer_head_1003bd18) = nullptr;
            return nullptr;
        }
        field<std::uint32_t>(descriptor) = 0;
        field<std::uint32_t>(descriptor, 4) = 0;
        field<std::uint32_t>(descriptor, 8) = 0;
        field<std::uint32_t>(descriptor, 12) = 0;
    } else {
        descriptor = field<void*>(head, 12);
        if (!descriptor) {
            const auto result = rts_memory_allocate_1000c530(&allocated, 16);
            if (!result || !(descriptor = *reinterpret_cast<void* volatile*>(&allocated))) return nullptr;
            head = field<void*>(rts_archive_buffer_head_1003bd18);
            field<std::uint32_t>(descriptor) = 0;
            field<std::uint32_t>(descriptor, 4) = 0;
            field<std::uint32_t>(descriptor, 8) = 0;
            field<std::uint32_t>(descriptor, 12) = 0;
            field<void*>(head, 12) = descriptor;
            field<void*>(descriptor, 8) = head;
        }
    }
    field<void*>(rts_archive_buffer_head_1003bd18) = descriptor;
    if (!descriptor) return descriptor;
    auto* buffer = field<void*>(descriptor);
    const auto requested = words[0];
    bool allocate = !buffer;
    if (buffer) {
        const auto capacity = field<std::int32_t>(descriptor, 4);
        if (capacity >= static_cast<std::int32_t>(requested) &&
            capacity <= static_cast<std::int32_t>(requested * 10)) return descriptor;
        if (buffer) rts_memory_free_1000c5b0(buffer);
        allocate = true;
    }
    if (allocate) {
        const auto result = rts_memory_allocate_1000c530(reinterpret_cast<void**>(const_cast<std::uint32_t*>(words)), requested);
        const auto allocated_word = words[0];
        const auto value = (0u - static_cast<std::uint32_t>(result != 0)) & allocated_word;
        descriptor = field<void*>(rts_archive_buffer_head_1003bd18);
        field<std::uint32_t>(descriptor) = value;
        field<std::uint32_t>(descriptor, 4) = requested;
    }
    return descriptor;
}

// rts.dll 100034B0, 130 bytes. Each free can replace the shared head.
void __cdecl rts_archive_buffer_release_100034b0(void* input) {
    if (!input) return;
    auto* head = field<void*>(rts_archive_buffer_head_1003bd18);
    if (input != head) return;
    auto* next = field<void*>(head, 12);
    if (next) {
        auto* buffer = field<void*>(next);
        if (buffer) {
            rts_memory_free_1000c5b0(buffer);
            head = field<void*>(rts_archive_buffer_head_1003bd18);
        }
        next = field<void*>(head, 12);
        if (next) {
            rts_memory_free_1000c5b0(next);
            head = field<void*>(rts_archive_buffer_head_1003bd18);
        }
        field<void*>(head, 12) = nullptr;
    }
    auto* previous = field<void*>(head, 8);
    if (previous) {
        field<void*>(rts_archive_buffer_head_1003bd18) = previous;
        return;
    }
    auto* buffer = field<void*>(head);
    if (buffer) {
        rts_memory_free_1000c5b0(buffer);
        head = field<void*>(rts_archive_buffer_head_1003bd18);
    }
    if (head) rts_memory_free_1000c5b0(head);
    field<void*>(rts_archive_buffer_head_1003bd18) = nullptr;
}

// rts.dll 10003480, 39 bytes. EAX retains the owner pointer for the partial-AL caller.
std::uint32_t __thiscall RtsArchiveCacheEntryOpaque::destroy_10003480() {
    auto* buffer = field<void*>(this, 4);
    if (!buffer) return 0;
    rts_archive_buffer_release_100034b0(buffer);
    auto* owner = field<void*>(this, 0x14);
    if (owner) {
        const auto bytes = field<std::uint32_t>(this, 8);
        field<std::uint32_t>(owner, 0x30) = field<std::uint32_t>(owner, 0x30) - bytes;
    }
    return reinterpret_cast<std::uintptr_t>(owner);
}

// rts.dll 10003710, 78 bytes. Signed capacity tests use wrapped DWORD sums.
void __thiscall RtsArchiveCacheOpaque::reserve_10003710(std::uint32_t bytes) {
    auto* entry = field<void*>(this, 0x18);
    if (!entry) return;
    auto total = field<std::uint32_t>(this, 0x30);
    auto limit = field<std::int32_t>(rts_archive_cache_limit_1002b198);
    entry = field<void*>(entry, 0x10);
    while (static_cast<std::int32_t>(total + bytes) > limit && entry && entry != this) {
        auto* key = field<void*>(entry);
        auto* next = field<void*>(entry, 0x10);
        remove_10003540(key);
        total = field<std::uint32_t>(this, 0x30);
        limit = field<std::int32_t>(rts_archive_cache_limit_1002b198);
        entry = next;
    }
}

// rts.dll 10003880, 16 bytes. Both native callers consume the preserved EDX word.
std::uint64_t __fastcall rts_archive_cached_bytes_10003880(void* cache, std::uint32_t carried) {
    auto* entry = field<void*>(cache, 0xc);
    std::uint32_t bytes = 0;
    if (entry) {
        auto* descriptor = field<void*>(entry, 4);
        bytes = field<std::uint32_t>(descriptor);
    }
    return (static_cast<std::uint64_t>(carried) << 32) | bytes;
}

// rts.dll 10004280, one byte. This is the original empty exit callback.
__declspec(naked) void __cdecl rts_archive_cache_exit_10004280() { __asm _emit 0xc3 }

// rts.dll 10004250, 41 bytes. The registration guard is stored before the callback.
void* __cdecl rts_archive_cache_allocator_10004250() {
    const auto guard = field<std::uint8_t>(rts_archive_cache_guard_10058f95);
    if (!(guard & 1)) {
        field<std::uint8_t>(rts_archive_cache_guard_10058f95) = guard | 1;
        rts_register_exit_100167b9(rts_archive_cache_exit_10004280);
    }
    return rts_archive_cache_allocator_10058f80;
}

// rts.dll 10003A30, 18 bytes. The actual argument frame continues into cache removal.
__declspec(naked) void __stdcall rts_archive_release_compressed_10003a30(void*) {
    __asm {
        mov ecx, dword ptr [rts_archive_decode_cache_1003bd1c]
        test ecx, ecx
        jz done
        jmp RtsArchiveCacheOpaque::remove_10003540
    done:
        ret 4
    }
}
}
