#include "../platform/msvc_alias.h"
#include "rts_archive_manager_startup.h"
#include "rts_archive_manager.h"
#include "rts_native_crt_startup.h"
#include "rts_archive_file.h"
#include "rts_directory_find.h"
#include "rts_persistent_archive_lifecycle.h"
#include "rts_persistent_fields.h"
#include "rts_startup_providers.h"
#include "rts_archive_transfer_data.h"
#include "rts_profile.h"
#include "rts_archive_hash_insert.h"
#include <cstring>
#include <intrin.h>
#include "rts_memory_allocate_internal.h"

// === src/physics/rts_archive_manager_startup.cpp ===
namespace nr::physics {

// RTS 10007B70, 10 bytes. The existing CRT slot ignores the returned EAX.
void __cdecl rts_initializer_10007b70() {
    rts_archive_manager_construct_global_10007b80();
    rts_archive_manager_register_exit_10007b90();
}

// RTS 10007B80, 10 bytes. Initialize the real shared receiver and return its result.
void* __cdecl rts_archive_manager_construct_global_10007b80() {
    return reinterpret_cast<RtsArchiveManagerOpaque*>(rts_archive_manager_1003ca10)->initialize_10009870();
}

// RTS 10007B90, 12 bytes. Preserve the registration status without normalizing it.
int __cdecl rts_archive_manager_register_exit_10007b90() {
    return rts_register_exit_100167b9(rts_archive_manager_destroy_global_10007ba0);
}

// RTS 10007BA0, 10 bytes. Invoke the complete existing destructor on the real receiver.
void __cdecl rts_archive_manager_destroy_global_10007ba0() {
    reinterpret_cast<RtsArchiveManagerOpaque*>(rts_archive_manager_1003ca10)->destroy_100098e0();
}

}

// === src/physics/rts_archive_explode.cpp ===
namespace nr::physics {
namespace {
using archive_detail::field;
void* address(void* base, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}
std::uint32_t shift(std::uint32_t value, std::uint32_t count) { return value >> (count & 31); }
}

// rts.dll 100166A0, 55 bytes. Forward DWORD copies precede the remaining bytes.
void __cdecl rts_explode_copy_100166a0(void* output, const void* input, std::uint32_t count) {
    if (count) std::memmove(output, input, count);
}

// rts.dll 100164D0, 144 bytes. The refill callback receives the actual cursor word.
__declspec(noinline) std::uint32_t __cdecl rts_explode_bits_100164d0(void* work, std::uint32_t count) {
    const auto available = field<std::uint32_t>(work, 0x18);
    if (available >= count) {
        field<std::uint32_t>(work, 0x18) = available - count;
        field<std::uint32_t>(work, 0x14) = shift(field<std::uint32_t>(work, 0x14), count);
        return 0;
    }
    field<std::uint32_t>(work, 0x14) = shift(field<std::uint32_t>(work, 0x14), available);
    if (field<std::uint32_t>(work, 0x1c) == field<std::uint32_t>(work, 0x20)) {
        void* data = field<void*>(work, 0x24);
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

// rts.dll 10016450, 126 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_explode_distance_10016450(void* work, std::uint32_t length) {
    auto distance = static_cast<std::uint32_t>(field<std::uint8_t>(work, 0x2a34 + (field<std::uint32_t>(work, 0x14) & 0xff)));
    const auto prefix_bits = field<std::uint8_t>(work, 0x30b4 + distance);
    if (rts_explode_bits_100164d0(work, prefix_bits)) return 0;
    if (length == 2) {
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
    NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 8), "");
    NR_ASSERT_LAYOUT_32((offsetof(Scratch, count) == 4), "");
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
            std::uint32_t remaining = scratch.token;
            auto* out = reinterpret_cast<std::uint8_t*>(work) + position + 0x30;
            const auto* in = out - distance;
            field<std::uint32_t>(work, 8) = position + remaining;
            if (distance >= remaining) {
                std::memcpy(out, in, remaining);
            } else {
                do {
                    *out++ = *in++;
                } while (--remaining);
            }
            scratch.token = 0;
        }
        if (field<std::uint32_t>(work, 8) < 0x2000) continue;
        void* data = field<void*>(work, 0x24);
        scratch.token = 0x1000;
        field<RtsExplodeOutput>(work, 0x2c)(address(work, 0x1030), const_cast<std::uint32_t*>(&scratch.token), data);
        const auto count = field<std::uint32_t>(work, 8) - 0x1000;
        rts_explode_copy_100166a0(address(work, 0x30), address(work, 0x1030), count);
        field<std::uint32_t>(work, 8) = field<std::uint32_t>(work, 8) - 0x1000;
    }
    const auto count = field<std::uint32_t>(work, 8) - 0x1000;
    void* data = field<void*>(work, 0x24);
    scratch.count = count;
    field<RtsExplodeOutput>(work, 0x2c)(address(work, 0x1030), const_cast<std::uint32_t*>(&scratch.count), data);
    return scratch.token;
}

// rts.dll 10016020, 373 bytes. The work allocation belongs to the caller.
__declspec(noinline) std::uint32_t __cdecl rts_explode_10016020(RtsExplodeInput input, RtsExplodeOutput output, void* work, void* data) {
    field<RtsExplodeInput>(work, 0x28) = input;
    field<RtsExplodeOutput>(work, 0x2c) = output;
    field<void*>(work, 0x24) = data;
    field<std::uint32_t>(work, 0x1c) = 0x800;
    void* callback_data = field<void*>(work, 0x24);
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

// === src/physics/rts_archive_cache_pool.cpp ===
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

// rts.dll 10003390, 234 bytes.
void* __cdecl rts_archive_buffer_acquire_10003390(std::uint32_t requested) {
    void* allocated;
    void* head = field<void*>(rts_archive_buffer_head_1003bd18);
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
    void* buffer = field<void*>(descriptor);
    bool allocate = !buffer;
    if (buffer) {
        const auto capacity = field<std::int32_t>(descriptor, 4);
        if (capacity >= static_cast<std::int32_t>(requested) &&
            capacity <= static_cast<std::int32_t>(requested * 10)) return descriptor;
        rts_memory_free_1000c5b0(buffer);
        allocate = true;
    }
    if (allocate) {
        void* allocated_buffer = nullptr;
        const auto result = rts_memory_allocate_1000c530(&allocated_buffer, requested);
        void* value = result != 0 ? *reinterpret_cast<void* volatile*>(&allocated_buffer) : nullptr;
        descriptor = field<void*>(rts_archive_buffer_head_1003bd18);
        field<void*>(descriptor) = value;
        field<std::uint32_t>(descriptor, 4) = requested;
    }
    return descriptor;
}

// rts.dll 100034B0, 130 bytes. Each free can replace the shared head.
void __cdecl rts_archive_buffer_release_100034b0(void* input) {
    if (!input) return;
    void* head = field<void*>(rts_archive_buffer_head_1003bd18);
    if (input != head) return;
    void* next = field<void*>(head, 12);
    if (next) {
        void* buffer = field<void*>(next);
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
    void* previous = field<void*>(head, 8);
    if (previous) {
        field<void*>(rts_archive_buffer_head_1003bd18) = previous;
        return;
    }
    void* buffer = field<void*>(head);
    if (buffer) {
        rts_memory_free_1000c5b0(buffer);
        head = field<void*>(rts_archive_buffer_head_1003bd18);
    }
    if (head) rts_memory_free_1000c5b0(head);
    field<void*>(rts_archive_buffer_head_1003bd18) = nullptr;
}

// rts.dll 10003480, 39 bytes. EAX retains the owner pointer for the partial-AL caller.
std::uint32_t __thiscall RtsArchiveCacheEntryOpaque::destroy_10003480() {
    void* buffer = field<void*>(this, 4);
    if (!buffer) return 0;
    rts_archive_buffer_release_100034b0(buffer);
    void* owner = field<void*>(this, 0x14);
    if (owner) {
        const auto bytes = field<std::uint32_t>(this, 8);
        field<std::uint32_t>(owner, 0x30) = field<std::uint32_t>(owner, 0x30) - bytes;
    }
    return reinterpret_cast<std::uintptr_t>(owner);
}

// rts.dll 10003710, 78 bytes. Signed capacity tests use wrapped DWORD sums.
void __thiscall RtsArchiveCacheOpaque::reserve_10003710(std::uint32_t bytes) {
    void* entry = field<void*>(this, 0x18);
    if (!entry) return;
    auto total = field<std::uint32_t>(this, 0x30);
    auto limit = field<std::int32_t>(rts_archive_cache_limit_1002b198);
    entry = field<void*>(entry, 0x10);
    while (static_cast<std::int32_t>(total + bytes) > limit && entry && entry != this) {
        void* key = field<void*>(entry);
        void* next = field<void*>(entry, 0x10);
        remove_10003540(key);
        total = field<std::uint32_t>(this, 0x30);
        limit = field<std::int32_t>(rts_archive_cache_limit_1002b198);
        entry = next;
    }
}

// rts.dll 10003880, 16 bytes. Both native callers consume the preserved EDX word.
std::uint64_t __fastcall rts_archive_cached_bytes_10003880(void* cache, std::uint32_t carried) {
    void* entry = field<void*>(cache, 0xc);
    std::uint32_t bytes = 0;
    if (entry) {
        void* descriptor = field<void*>(entry, 4);
        bytes = field<std::uint32_t>(descriptor);
    }
    return (static_cast<std::uint64_t>(carried) << 32) | bytes;
}

// rts.dll 10004280, one byte. This is the original empty exit callback.
void __cdecl rts_archive_cache_exit_10004280() {}

// rts.dll 10004250, 41 bytes. The registration guard is stored before the callback.
void* __cdecl rts_archive_cache_allocator_10004250() {
    const auto guard = field<std::uint8_t>(rts_archive_cache_guard_10058f95);
    if (!(guard & 1)) {
        field<std::uint8_t>(rts_archive_cache_guard_10058f95) = guard | 1;
        rts_register_exit_100167b9(rts_archive_cache_exit_10004280);
    }
    return rts_archive_cache_allocator_10058f80;
}

// rts.dll 10003A30, 18 bytes.
void __stdcall rts_archive_release_compressed_10003a30(void* key) {
    RtsArchiveCacheGuard cache_guard;
    void* cache = field<void*>(rts_archive_decode_cache_1003bd1c);
    if (cache) {
        reinterpret_cast<RtsArchiveCacheOpaque*>(cache)->remove_10003540(key);
    }
}
}

// === src/physics/rts_archive_file_open.cpp ===
namespace nr::physics {
using namespace archive_detail;

namespace {

#pragma pack(push, 1)
struct ArchiveKey {
    std::uint32_t length;
    void* buffer;
};
struct ArchiveEntryRecord {
    ArchiveKey key;
    std::uint8_t metadata[14];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ArchiveKey) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(ArchiveEntryRecord) == 22), "");

void close_virtual(RtsArchiveFileOpaque* self) {
    using Close = std::uint32_t (__thiscall*)(void*);
    void** table = field<void**>(self, 0);
    reinterpret_cast<Close>(*reinterpret_cast<void* volatile*>(table + 1))(self);
}

std::uint32_t archive_name_from_directory(char* output, std::uint32_t drive, const char* directory) {
    const bool matches_primary = drive == field<std::uint32_t>(rts_file_primary_drive_1003deec) &&
        rts_compare_profile_names_100180e0(directory, rts_start_directory_1003c608 + 2) == 0;
    const bool matches_alternate = !matches_primary &&
        drive == field<std::uint32_t>(rts_file_alternate_drive_1003def4) &&
        rts_compare_profile_names_100180e0(directory, rts_directory_alternate_root_1003bdf8 + 2) == 0;
    if (matches_primary || matches_alternate) {
        copy_text(output, rts_archive_main_name_1002b41c);
        return 1;
    }
    const auto* slash = nr2003::network::rts_file_find_last_character_100171e0(directory, '\\');
    if (slash == nullptr) return 0;
    copy_text(output, slash + 1);
    auto* tail = add(output, length(output));
    field<std::uint32_t>(tail) = field<std::uint32_t>(rts_archive_name_suffix_1002b428);
    field<std::uint8_t>(tail, 4) = field<std::uint8_t>(rts_archive_name_suffix_1002b428, 4);
    return 1;
}

}

// rts.dll 100092A0, 138 bytes.
std::uint32_t __thiscall RtsArchiveFileOpaque::open_100092a0(std::uint32_t drive, const char* entry_name) {
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    char archive_name[0x100];
    char directory[0x404];
    if (rts_file_set_drive_10006980(drive) != 1) return 0;
    if (rts_file_get_directory_10006140(directory) != 1) return 0;
    if (archive_name_from_directory(archive_name, drive, directory) != 1) return 0;
    return open_entry_10008df0(drive, directory, archive_name, entry_name) == 1 ? 1u : 0u;
}

// rts.dll 10008DF0, 1021 bytes.
std::uint32_t RtsArchiveFileOpaque::open_entry_10008df0(
    std::uint32_t drive, const char* directory, const char* archive_name, const char* entry_name) {
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    field<std::uint8_t>(this, 0x128) = 0;
    auto* record = manager()->find_name_10009dc0(drive, directory, archive_name);
    if (record != nullptr) {
        field<void*>(this, 0x120) = field<void*>(record, 0x0c);
        const auto access_count = field<std::uint32_t>(rts_archive_manager_1003ca10) + 1;
        field<std::uint32_t>(rts_archive_manager_1003ca10) = access_count;
        field<std::uint32_t>(record, 0x08) = access_count;
        if (rts_archive_log_enabled_10007a50() != 0) {
            if (void* log_file = field<void*>(record, 0x10)) {
                rts_archive_log_name_100091f0(log_file, entry_name);
            }
        }
        if (rts_file_log_enabled_10007a70() != 0) {
            rts_file_log_10007a80(rts_archive_cached_log_1002b3ec, entry_name);
        }
        const auto registered = manager()->register_file_10009950(field<void*>(record, 0x0c), drive, directory, archive_name);
        if (registered != 1) {
            if (registered == 0) close_virtual(this);
            return registered;
        }
        field<std::uint8_t>(this, 0x128) = 1;
    } else {
        const auto opened = rts_file_open_raw_100064c0(reinterpret_cast<void**>(add(this, 0x120)), archive_name);
        if (opened != 1) {
            if (opened == 0) close_virtual(this);
            return opened;
        }
        void* file = field<void*>(this, 0x120);
        field<std::uint8_t>(this, 0x128) = 1;
        const auto registered = manager()->register_file_10009950(file, drive, directory, archive_name);
        if (registered != 1) {
            if (registered == 0) close_virtual(this);
            return registered;
        }
        record = manager()->find_file_10009d80(file);
        if (record == nullptr) {
            close_virtual(this);
            return 0;
        }
        if (rts_archive_log_enabled_10007a50() != 0) {
            char report_name[0x100];
            copy_text(report_name, archive_name);
            const auto name_len = length(report_name);
            report_name[name_len - 2] = 'd';
            report_name[name_len - 1] = 'f';
            auto** report_slot = reinterpret_cast<void**>(add(record, 0x10));
            if (rts_archive_create_report_10005c60(report_slot, report_name) != 0) {
                void* report_file = field<void*>(record, 0x10);
                rts_archive_file_write_10006a80(report_file, rts_archive_report_prefix_1002b400, length(rts_archive_report_measure_1002b3f4));
                rts_archive_file_write_10006a80(report_file, archive_name, length(archive_name));
                rts_archive_file_write_10006a80(report_file, rts_archive_report_newline_1002b40a, 1);
                rts_archive_log_name_100091f0(report_file, entry_name);
            } else {
                field<void*>(record, 0x10) = nullptr;
            }
        }
        if (rts_file_log_enabled_10007a70() != 0) {
            rts_file_log_10007a80(rts_archive_open_log_1002b40c, entry_name);
        }
        const auto access_count = field<std::uint32_t>(rts_archive_manager_1003ca10) + 1;
        field<std::uint32_t>(record, 0x08) = access_count;
        field<std::uint32_t>(rts_archive_manager_1003ca10) = access_count;
    }

    field<void*>(this, 0x118) = record;
    void* found_node = nullptr;
    if (!archive_hash_lookup_entry(record, entry_name, &found_node)) {
        ArchiveKey query_key{0, nullptr};
        if (entry_name != nullptr) {
            const auto name_len = length(entry_name);
            const auto capacity = (name_len + 16u) & ~15u;
            void* temp = nullptr;
            rts_archive_allocate_text_1000ad30(&temp, entry_name, name_len, capacity);
            if (temp != nullptr) ++field<std::uint32_t>(temp);
            rts_archive_release_buffer_1000acb0(query_key.buffer);
            query_key.buffer = temp;
            key(&temp)->clear_reference_1000ac80();
            if (query_key.buffer != nullptr) query_key.length = name_len;
        }
        lower_text(add(query_key.buffer, 8), query_key.length);

        auto* tree = add(record, 0x28);
        if (field<std::uint32_t>(tree) != 0) {
            ArchiveEntryRecord search_record{};
            key(&search_record)->copy_key_1000a9e0(&query_key);
            auto* root_meta = add(field<void*>(tree, 0x0c), 0x18);
            for (std::uint32_t offset = 0; offset < 12; offset += 4) {
                field<std::uint32_t>(search_record.metadata, offset) = field<std::uint32_t>(root_meta, offset);
            }
            field<std::uint16_t>(search_record.metadata, 12) = field<std::uint16_t>(root_meta, 12);
            key(tree)->tree_find_1000a5c0(&found_node, &search_record);
            key(&search_record)->clear_key_1000ab30();
        } else {
            key(tree)->tree_end_1000a5b0(&found_node);
        }
        rts_archive_release_buffer_1000acb0(query_key.buffer);
        query_key.buffer = nullptr;
    }

    if (found_node != add(record, 0x2c)) {
        const auto flags = field<std::uint8_t>(found_node, 0x19) & 0x07u;
        if (flags == 0) {
            field<std::uint32_t>(this, 0x10c) = field<std::uint32_t>(found_node, 0x1a);
            field<std::uint32_t>(this, 0x108) = field<std::uint32_t>(found_node, 0x22);
            field<std::uint32_t>(this, 0x110) = 0;
            field<std::uint32_t>(this, 0x114) = 0;
            synchronize_10009810();
            return 1;
        }
        if (flags == 2) {
            field<std::uint32_t>(this, 0x110) = field<std::uint32_t>(found_node, 0x1e);
            field<std::uint32_t>(this, 0x108) = field<std::uint32_t>(found_node, 0x22);
            field<std::uint32_t>(this, 0x10c) = field<std::uint32_t>(found_node, 0x1a);
            field<std::uint32_t>(this, 0x114) = 0;
            synchronize_10009810();
            return 1;
        }
    }
    close_virtual(this);
    return 0;
}

}

// === src/physics/rts_archive_read_dispatch.cpp ===
namespace nr::physics {
namespace {
struct ReadScratch { std::uint32_t result; std::uint32_t arguments[5]; };
NR_ASSERT_LAYOUT_32((sizeof(ReadScratch) == 24), "");
NR_ASSERT_LAYOUT_32((offsetof(ReadScratch, arguments) == 4), "");
}
// rts.dll 10005C60, 105 bytes.
std::uint32_t __cdecl rts_archive_create_report_10005c60(void** output, const char* name) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_directory_raw_10005660(
            reinterpret_cast<std::uintptr_t>(output),
            reinterpret_cast<std::uintptr_t>(name));
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    ReadScratch scratch;
    scratch.arguments[0] = reinterpret_cast<std::uintptr_t>(&output);
    scratch.arguments[1] = reinterpret_cast<std::uintptr_t>(&name);
    scratch.arguments[2] = 0;
    scratch.arguments[3] = 0;
    scratch.arguments[4] = 7;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&scratch.result), scratch.arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&scratch.result);
}

// rts.dll 10006600, 111 bytes.
std::uint32_t __cdecl rts_archive_read_at_most_10006600(void* file, std::uint32_t* produced, void* output, std::uint32_t bytes) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_directory_raw_10005a90(
            reinterpret_cast<std::uintptr_t>(file),
            reinterpret_cast<std::uintptr_t>(produced),
            reinterpret_cast<std::uintptr_t>(output),
            bytes);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    ReadScratch scratch;
    scratch.arguments[0] = reinterpret_cast<std::uintptr_t>(&file);
    scratch.arguments[1] = reinterpret_cast<std::uintptr_t>(&produced);
    scratch.arguments[2] = reinterpret_cast<std::uintptr_t>(&output);
    scratch.arguments[3] = reinterpret_cast<std::uintptr_t>(&bytes);
    scratch.arguments[4] = 22;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&scratch.result), scratch.arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&scratch.result);
}
}

// === src/physics/rts_archive_support.cpp ===
namespace nr::physics {
using namespace archive_detail;

// rts.dll 10007A50, the complete three-byte partial-AL result.
std::uint8_t __cdecl rts_archive_log_enabled_10007a50() {
    return 0;
}

// rts.dll 1001699A, 40 bytes.
std::uint32_t __cdecl rts_archive_is_upper_1001699a(std::int32_t character) {
    if (field<std::int32_t>(&rts_profile_multibyte_width_1002c83c) > 1) return rts_isctype(character, 1);
    void* table = field<void*>(&rts_profile_character_pointer_1002c630);
    return field<std::uint8_t>(table, static_cast<std::uint32_t>(character) * 2u) & 1u;
}

// RTS 10006760 and 100067E0. A short read is not success.
std::uint32_t __cdecl rts_archive_read_int16_10006760(void* file, void* output) {
    return rts_profile_read_file_10006680(file, output, 2) == 1;
}

std::uint32_t __cdecl rts_archive_read_uint32_100067e0(void* file, void* output) {
    return rts_profile_read_file_10006680(file, output, 4) == 1;
}

// rts.dll 10009270, 40 bytes.
void __cdecl rts_archive_log_text_10009270(void* file, const char* text) {
    if (file == nullptr) return;
    const auto count = length(text);
    rts_archive_file_write_10006a80(file, text, count);
}

// rts.dll 100091F0, 119 bytes. The name read follows the formatter callback.
void __cdecl rts_archive_log_name_100091f0(void* file, const char* volatile name) {
    if (file == nullptr) return;
    char buffer[128];
    nr2003::network::rts_format_buffer_100166e0(buffer, rts_archive_log_prefix_1002b414);
    auto* destination = add(buffer, length(buffer));
    auto* source = name;
    auto byte = field<std::int8_t>(const_cast<char*>(source));
    while (byte != 0) {
        if (byte >= 'A' && byte <= 'Z') byte += 32;
        field<std::uint8_t>(destination) = static_cast<std::uint8_t>(byte);
        ++source;
        destination = add(destination, 1);
        byte = field<std::int8_t>(const_cast<char*>(source));
    }
    field<std::uint8_t>(destination) = 10;
    field<std::uint8_t>(destination, 1) = 0;
    rts_archive_log_text_10009270(file, buffer);
}
}

// === src/physics/rts_archive_file_dispatch.cpp ===
namespace nr::physics {
namespace {
struct FileScratch {
    std::uint32_t result;
    std::uint32_t arguments[5];
};
NR_ASSERT_LAYOUT_32((sizeof(FileScratch) == 24), "");
NR_ASSERT_LAYOUT_32((offsetof(FileScratch, arguments) == 4), "");
}

// rts.dll 10006A80, 111 bytes.
std::uint32_t __cdecl rts_archive_file_write_10006a80(void* file, const void* buffer, std::uint32_t bytes) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        return rts_directory_raw_10005b30(
            reinterpret_cast<std::uintptr_t>(file),
            reinterpret_cast<std::uintptr_t>(buffer),
            bytes);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    FileScratch scratch;
    scratch.arguments[0] = reinterpret_cast<std::uintptr_t>(&file);
    scratch.arguments[1] = reinterpret_cast<std::uintptr_t>(&buffer);
    scratch.arguments[2] = reinterpret_cast<std::uintptr_t>(&bytes);
    scratch.arguments[3] = 0;
    scratch.arguments[4] = 29;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&scratch.result), scratch.arguments);
    return *reinterpret_cast<volatile std::uint32_t*>(&scratch.result);
}
}

// === src/physics/rts_archive_manager_lifecycle.cpp ===
namespace nr::physics {
using namespace archive_detail;

// rts.dll 10009FF0, 29 bytes. The first manager word is cleared on every native iteration.
void RtsArchiveManagerOpaque::reset_10009ff0() {
    archive_hash_clear_all();
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* slot = add(this, index * 61u);
        field<std::uint8_t>(slot, 64) = 0;
        field<std::uint32_t>(slot, 8) = 0;
        field<std::uint32_t>(this) = 0;
        field<std::uint32_t>(slot, 20) = 0;
    }
}

// rts.dll 10009870, 63 bytes.
void* RtsArchiveManagerOpaque::initialize_10009870() {
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* slot = add(this, index * 61u);
        for (std::uint32_t offset = 28; offset <= 60; offset += 4) field<std::uint32_t>(slot, offset) = 0;
        field<void*>(slot, 52) = add(slot, 48);
    }
    reset_10009ff0();
    return this;
}

// rts.dll 1000A010, 27 bytes.
std::uint32_t RtsArchiveManagerOpaque::released_1000a010() {
    std::uint32_t result = 1;
    for (std::uint32_t index = 0; index < 20; ++index) if (field<std::uint8_t>(this, 64u + index * 61u) != 0) result = 0;
    return result;
}

// rts.dll 100098B0, 42 bytes. The scanned active bytes belong to the actual global manager, not the receiver.
void RtsArchiveManagerOpaque::release_all_100098b0() {
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* active = add(rts_archive_manager_1003ca10, 64u + index * 61u);
        if (field<std::uint8_t>(active) != 0) release_file_10009c60(field<void*>(active, 0xffffffd0u));
        field<std::uint8_t>(active) = 0;
    }
}

// rts.dll 100098E0, 107 bytes.
void RtsArchiveManagerOpaque::destroy_100098e0() {
    for (std::int32_t index = 19; index >= 0; --index) {
        auto* slot = add(this, static_cast<std::uint32_t>(index) * 61u);
        void* root = field<void*>(slot, 56);
        if (root != nullptr) {
            key(add(slot, 44))->clear_subtree_1000a8f0(root);
        }
        field<void*>(slot, 56) = nullptr;
        field<std::uint32_t>(slot, 44) = 0;
        field<std::uint32_t>(slot, 36) = 0;
        void* name_buffer = field<void*>(slot, 40);
        if (name_buffer != nullptr) {
            const auto refs = field<std::uint32_t>(name_buffer) - 1;
            field<std::uint32_t>(name_buffer) = refs;
            if (refs == 0) rts_memory_free_1000c5b0(name_buffer);
        }
        field<void*>(slot, 40) = nullptr;
        field<std::uint32_t>(slot, 28) = 0;
        void* dir_buffer = field<void*>(slot, 32);
        if (dir_buffer != nullptr) {
            const auto refs = field<std::uint32_t>(dir_buffer) - 1;
            field<std::uint32_t>(dir_buffer) = refs;
            if (refs == 0) rts_memory_free_1000c5b0(dir_buffer);
        }
        field<void*>(slot, 32) = nullptr;
    }
}
}

// === src/physics/rts_archive_manager_register.cpp ===
namespace nr::physics {
using namespace archive_detail;

// rts.dll 10009950, 775 bytes.
std::uint32_t RtsArchiveManagerOpaque::register_file_10009950(
    void* file, std::uint32_t drive, const char* directory, const char* archive_name) {
    if (auto* existing = find_file_10009d80(file)) {
        ++field<std::uint32_t>(existing, 4);
        return 1;
    }

    std::uint32_t index = 0;
    while (index < 20 && field<std::uint8_t>(this, index * 61u + 64u) != 0) {
        ++index;
    }
    if (index == 20) {
        auto best_stamp = field<std::int32_t>(this, 0x4d0);
        std::uint32_t best_slot = 0;
        for (std::uint32_t candidate = 1; candidate < 20; ++candidate) {
            const auto stamp = field<std::int32_t>(this, candidate * 61u + 12u);
            if (stamp < best_stamp) {
                best_slot = candidate;
                best_stamp = stamp;
            }
        }
        release_file_10009c60(field<void*>(this, best_slot * 61u + 16u));
        index = best_slot;
    }

    auto* slot = add(this, index * 61u);
    field<void*>(slot, 0x10) = file;
    field<std::uint8_t>(slot, 0x40) = 1;
    field<std::uint32_t>(slot, 0x04) = drive;
    field<std::uint32_t>(slot, 0x08) = 2;
    field<std::uint32_t>(slot, 0x18) = 0;

    if (directory == nullptr) {
        const auto len = length(rts_archive_unspecified_path_1002b434);
        void* existing_buf = field<void*>(slot, 0x20);
        const auto capacity = existing_buf != nullptr ? field<std::int32_t>(existing_buf, 4) : 0;
        if (capacity > static_cast<std::int32_t>(len)) {
            rts_archive_copy_bytes_1000ad00(add(existing_buf, 8), rts_archive_unspecified_path_1002b434, len);
            field<std::uint32_t>(slot, 0x1c) = len;
        } else {
            void* temp = nullptr;
            rts_archive_allocate_text_1000ad30(&temp, rts_archive_unspecified_path_1002b434, len, (len + 16u) & ~15u);
            if (temp != nullptr) {
                field<std::uint32_t>(slot, 0x1c) = len;
                key(add(slot, 0x20))->assign_reference_1000ac50(&temp);
            }
            key(&temp)->clear_reference_1000ac80();
        }
    } else {
        const auto len = length(directory);
        void* temp = nullptr;
        rts_archive_allocate_text_1000ad30(&temp, directory, len, (len + 16u) & ~15u);
        void* dir_buf = nullptr;
        key(&dir_buf)->assign_reference_1000ac50(&temp);
        key(&temp)->clear_reference_1000ac80();
        const auto actual_len = dir_buf != nullptr ? len : 0u;
        lower_text(add(dir_buf, 8), actual_len);
        field<std::uint32_t>(slot, 0x1c) = actual_len;
        key(add(slot, 0x20))->assign_reference_1000ac50(&dir_buf);
        rts_archive_release_buffer_1000acb0(dir_buf);
    }

    if (archive_name == nullptr) {
        const auto len = rts_archive_text_length_1000ace0(rts_archive_unspecified_name_1002b448);
        void* existing_buf = field<void*>(slot, 0x28);
        const auto capacity = existing_buf != nullptr ? field<std::int32_t>(existing_buf, 4) : 0;
        if (capacity > static_cast<std::int32_t>(len)) {
            rts_archive_copy_bytes_1000ad00(add(existing_buf, 8), rts_archive_unspecified_name_1002b448, len);
            field<std::uint32_t>(slot, 0x24) = len;
        } else {
            void* temp = nullptr;
            rts_archive_allocate_text_1000ad30(&temp, rts_archive_unspecified_name_1002b448, len, (len + 16u) & ~15u);
            if (temp != nullptr) {
                field<std::uint32_t>(slot, 0x24) = len;
                key(add(slot, 0x28))->assign_reference_1000ac50(&temp);
            }
            key(&temp)->clear_reference_1000ac80();
        }
    } else {
        struct { std::uint32_t len; void* buf; } name_key{};
        key(&name_key)->construct_text_1000aa00(archive_name);
        lower_text(add(name_key.buf, 8), name_key.len);
        field<std::uint32_t>(slot, 0x24) = name_key.len;
        key(add(slot, 0x28))->assign_reference_1000ac50(&name_key.buf);
        key(&name_key)->clear_key_1000ab30();
    }

    parse_1000a030(file, index);
    return 1;
}
}

// === src/physics/rts_archive_enumeration.cpp ===
namespace nr::physics {
using namespace archive_detail;
namespace {
char* node_text(void* node) {
    void* buffer = field<void*>(node, 20);
    if (buffer == nullptr) return nullptr;
    field<std::uint8_t>(buffer, field<std::uint32_t>(node, 16) + 8u) = 0;
    return static_cast<char*>(add(buffer, 8));
}
struct FindScratch {
    void* file;
    std::uint32_t drive;
    void* iterator;
    char archive[256];
    char directory[1028];
};
NR_ASSERT_LAYOUT_32((sizeof(FindScratch) == 1296), "");
NR_ASSERT_LAYOUT_32((offsetof(FindScratch, archive) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(FindScratch, directory) == 268), "");
}

// rts.dll 10008360, 38 bytes. The native success byte does not replace the full returned EAX.
std::uint32_t __cdecl rts_directory_raw_10008360(std::uint32_t output, std::uint32_t pattern) {
    field<std::uint8_t>(rts_file_alternate_active_1003def8, 1) = 1;
    const auto result = rts_archive_enumerate_10008390(output, pattern);
    field<std::uint8_t>(rts_file_alternate_active_1003def8, 1) = result == 1 ? 1 : 0;
    return result;
}

// rts.dll 10008420, 16 bytes, and 10008430, 25 bytes.
std::uint32_t __cdecl rts_directory_raw_10008420(std::uint32_t output) { return rts_archive_enumerate_10008390(output, 0); }
std::uint32_t __cdecl rts_directory_raw_10008430() {
    field<std::uint8_t>(rts_file_alternate_active_1003def8, 1) = 0;
    rts_archive_enumerate_10008390(0, 0);
    return 1;
}

// rts.dll 10008390, 129 bytes. Preserve the native archive-to-directory fallback and its late mode store.
std::uint32_t __cdecl rts_archive_enumerate_10008390(std::uint32_t output, std::uint32_t pattern) {
    const auto mode = field<std::uint8_t>(rts_archive_directory_mode_1002b3c8);
    const auto destination = *reinterpret_cast<volatile std::uint32_t*>(&output);
    if (destination == 0) {
        if (mode == 0) {
            field<std::uint8_t>(rts_archive_directory_mode_1002b3c8) = 1;
            rts_directory_find_done_10005e30();
        }
        return 1;
    }
    if (mode == 0) return rts_directory_raw_10005830(destination);
    const auto requested = *reinterpret_cast<volatile std::uint32_t*>(&pattern);
    std::uint32_t result;
    if (requested != 0) {
        copy_text(rts_archive_pattern_1003c400, reinterpret_cast<void*>(requested));
        result = rts_archive_find_first_10008740(destination, requested);
    } else result = rts_archive_find_next_100089d0(destination);
    if (result == 0) {
        result = rts_directory_raw_100056b0(destination, reinterpret_cast<std::uintptr_t>(rts_archive_pattern_1003c400));
        field<std::uint8_t>(rts_archive_directory_mode_1002b3c8) = 0;
    }
    return result;
}

// rts.dll 10009330, 246 bytes.
std::uint32_t __cdecl rts_archive_name_10009330(char* output, std::uint32_t drive) {
    char directory[0x404];
    if (rts_file_set_drive_10006980(drive) != 1) return 0;
    if (rts_file_get_directory_10006140(directory) != 1) return 0;
    const bool matches_primary = drive == field<std::uint32_t>(rts_file_primary_drive_1003deec) &&
        rts_compare_profile_names_100180e0(directory, rts_start_directory_1003c608 + 2) == 0;
    const bool matches_alternate = !matches_primary &&
        drive == field<std::uint32_t>(rts_file_alternate_drive_1003def4) &&
        rts_compare_profile_names_100180e0(directory, rts_directory_alternate_root_1003bdf8 + 2) == 0;
    if (matches_primary || matches_alternate) {
        copy_text(output, rts_archive_main_name_1002b41c);
        return 1;
    }
    const auto* slash = nr2003::network::rts_file_find_last_character_100171e0(directory, '\\');
    if (slash == nullptr) return 0;
    copy_text(output, slash + 1);
    auto* tail = add(output, length(output));
    field<std::uint32_t>(tail) = field<std::uint32_t>(rts_archive_name_suffix_1002b428);
    field<std::uint8_t>(tail, 4) = field<std::uint8_t>(rts_archive_name_suffix_1002b428, 4);
    return 1;
}

// rts.dll 10008740, 643 bytes. A successful archive result retains the selected drive and current iterator.
std::uint32_t __cdecl rts_archive_find_first_10008740(std::uint32_t output, std::uint32_t pattern_address) {
    auto* pattern = reinterpret_cast<char*>(pattern_address);
    FindScratch scratch;
    auto* extension = rts_strchr(pattern, '.');
    if (extension == nullptr) return 0;
    copy_text(rts_archive_extension_1003c200, extension);
    if (rts_file_get_drive_100062c0(&scratch.drive) == 1 && rts_file_set_drive_10006980(field<std::uint32_t>(rts_file_primary_drive_1003deec)) == 1) {
        if (rts_file_get_directory_10006140(scratch.directory) == 1 && rts_archive_name_10009330(scratch.archive, field<std::uint32_t>(rts_file_primary_drive_1003deec)) == 1) {
            auto* selected = manager()->find_name_10009dc0(field<std::uint32_t>(rts_file_primary_drive_1003deec), scratch.directory, scratch.archive);
            field<void*>(rts_archive_current_1003dee4) = selected;
            if (selected == nullptr) {
                if (rts_file_open_raw_100064c0(&scratch.file, scratch.archive) == 1 &&
                    manager()->register_file_10009950(field<void*>(&scratch), field<std::uint32_t>(rts_file_primary_drive_1003deec), scratch.directory, scratch.archive) == 1)
                    field<void*>(rts_archive_current_1003dee4) = manager()->find_file_10009d80(field<void*>(&scratch));
            } else manager()->register_file_10009950(field<void*>(selected, 12), field<std::uint32_t>(rts_file_primary_drive_1003deec), scratch.directory, scratch.archive);
            if (field<void*>(rts_archive_current_1003dee4) != nullptr) {
                void* old = field<void*>(rts_archive_iterator_1003dee0);
                if (old != nullptr) rts_memory_free_1000c5b0(old);
                void* iterator = nullptr;
                if (rts_memory_allocate_1000c530(&scratch.iterator, 4) != 0 && field<void*>(&scratch, 8) != nullptr) {
                    iterator = field<void*>(&scratch, 8);
                    void* current = field<void*>(rts_archive_current_1003dee4);
                    void* root = field<void*>(current, 52);
                    if (root != nullptr) {
                        auto* first = rts_profile_leftmost_node_100024a0(root);
                        field<void*>(&scratch) = first;
                        field<void*>(iterator) = first;
                    } else {
                        key(add(current, 40))->tree_end_1000a5b0(&scratch.file);
                        field<void*>(iterator) = field<void*>(&scratch);
                    }
                }
                auto* end = add(field<void*>(rts_archive_current_1003dee4), 44);
                void* node = field<void*>(iterator);
                field<void*>(rts_archive_iterator_1003dee0) = iterator;
                while (node != end) {
                    if (rts_strstr(node_text(node), rts_archive_extension_1003c200) != nullptr) { iterator = field<void*>(rts_archive_iterator_1003dee0); break; }
                    void* captured = field<void*>(rts_archive_iterator_1003dee0);
                    auto* next = rts_profile_next_node_100024c0(field<void*>(captured));
                    end = add(field<void*>(rts_archive_current_1003dee4), 44);
                    field<void*>(captured) = next;
                    iterator = field<void*>(rts_archive_iterator_1003dee0);
                    node = field<void*>(iterator);
                }
                end = add(field<void*>(rts_archive_current_1003dee4), 44);
                node = field<void*>(iterator);
                if (node != end) {
                    auto* text = node_text(node);
                    copy_text(reinterpret_cast<void*>(output), text);
                    return 1;
                }
            }
        }
        rts_file_set_drive_10006980(field<std::uint32_t>(&scratch, 4));
    }
    void* current = field<void*>(rts_archive_current_1003dee4);
    if (current != nullptr) manager()->release_file_10009c60(field<void*>(current, 12));
    field<void*>(rts_archive_current_1003dee4) = nullptr;
    return 0;
}

// rts.dll 100089D0, 245 bytes. Copy the current match before the native inline successor walk.
std::uint32_t __cdecl rts_archive_find_next_100089d0(std::uint32_t output) {
    void* current = field<void*>(rts_archive_current_1003dee4);
    if (current != nullptr) {
        void* iterator = field<void*>(rts_archive_iterator_1003dee0);
        auto* end = add(current, 44);
        void* node = field<void*>(iterator);
        while (node != end) {
            auto* found = rts_strstr(node_text(node), rts_archive_extension_1003c200);
            iterator = field<void*>(rts_archive_iterator_1003dee0);
            if (found != nullptr) { current = field<void*>(rts_archive_current_1003dee4); break; }
            auto* next = rts_profile_next_node_100024c0(field<void*>(iterator));
            current = field<void*>(rts_archive_current_1003dee4);
            field<void*>(iterator) = next;
            end = add(current, 44);
            node = next;
        }
        node = field<void*>(iterator);
        if (node != add(current, 44)) {
            auto* text = node_text(node);
            copy_text(reinterpret_cast<void*>(*reinterpret_cast<volatile std::uint32_t*>(&output)), text);
            node = field<void*>(iterator);
            void* next = field<void*>(node, 12);
            if (next != nullptr) {
                void* child = field<void*>(next, 8);
                while (child != nullptr) { next = child; child = field<void*>(next, 8); }
            } else {
                next = field<void*>(node, 4);
                if (node == field<void*>(next, 12)) do { auto* previous = next; next = field<void*>(next, 4); if (previous != field<void*>(next, 12)) break; } while (true);
            }
            field<void*>(iterator) = next;
            return 1;
        }
        if (current != nullptr) manager()->release_file_10009c60(field<void*>(current, 12));
    }
    field<void*>(rts_archive_current_1003dee4) = nullptr;
    return 0;
}
}

// === src/physics/rts_archive_open_name.cpp ===
namespace nr::physics {
std::uint32_t __thiscall RtsArchiveLifecycle::open_name_10001b60(const char* name, std::uint32_t volatile mode) {
    const auto direction = mode;
    const auto opened = direction == 0
        ? rts_profile_open_read_10008340(reinterpret_cast<void**>(this), name)
        : rts_archive_create_report_10005c60(reinterpret_cast<void**>(this), name);
    if (opened != 1) return 0;
    auto* file = persistent_detail::pointer(persistent_detail::word(this));
    *reinterpret_cast<volatile std::uint8_t*>(persistent_detail::add(this, 4)) = 1;
    return open_file_10001bc0(file, direction);
}
}

// === src/physics/rts_archive_pointer_storage.cpp ===
namespace nr::physics {
using namespace persistent_detail;

// rts.dll 10001F50.
extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_pointer_only_10001f50(
    void* archive, void*, void** destination, std::uint32_t bytes) {
    if (word(archive, 5) == 0) {
        word(destination) = 0;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, &bytes, 4) != 1) return 0;
        if (bytes != 0) {
            void* allocated = nullptr;
            const auto status = rts_memory_allocate_1000c530(&allocated, bytes);
            void* published = status != 0 ? *reinterpret_cast<void* volatile*>(&allocated) : nullptr;
            word(destination) = address(published);
            if (!published) return 0;
            auto* current = published;
            for (auto count = bytes >> 2u; count != 0; --count) {
                word(current) = 0;
                current = add(current, 4);
            }
            for (auto count = bytes & 3u; count != 0; --count) {
                *static_cast<volatile std::uint8_t*>(current) = 0;
                current = add(current, 1);
            }
        }
    } else {
        if (bytes == 0 || word(destination) == 0) bytes = 0;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, &bytes, 4) != 1) return 0;
    }
    return 1;
}
}

// === src/physics/rts_archive_class_release.cpp ===
namespace nr::physics {
using namespace persistent_detail;
namespace {
void free_class_nodes(void* tree, void* node, std::uint8_t* guard, void (__cdecl* exit)()) {
    if (node == nullptr) return;
    auto* left = pointer(word(node, 8));
    if (left != nullptr) free_class_nodes(tree, left, guard, exit);
    auto* right = pointer(word(node, 12));
    word(node, 8) = 0;
    if (right != nullptr) free_class_nodes(tree, right, guard, exit);
    const auto previous = *reinterpret_cast<volatile std::uint8_t*>(guard);
    word(node, 12) = 0;
    if ((previous & 1u) == 0) {
        *reinterpret_cast<volatile std::uint8_t*>(guard) = previous | 1u;
        rts_register_exit_100167b9(exit);
        const auto current = *reinterpret_cast<volatile std::uint8_t*>(guard);
        if ((current & 1u) == 0) {
            *reinterpret_cast<volatile std::uint8_t*>(guard) = current | 1u;
            rts_register_exit_100167b9(exit);
        }
    }
    rts_memory_free_1000c5b0(node);
    const auto count = word(tree);
    word(tree) = count - 1u;
}
}
void __thiscall RtsArchiveClassTree::free_names_10002800(void* node) {
    free_class_nodes(this, node, persistent_name_pool_guard_10058ff6, persistent_name_pool_exit_10002c60);
}
void __thiscall RtsArchiveClassTree::free_identifiers_10002b30(void* node) {
    free_class_nodes(this, node, persistent_id_pool_guard_10058ff5, persistent_id_pool_exit_10002c50);
}
std::uint32_t* __thiscall RtsArchiveClassTree::end_10002890(std::uint32_t* output) {
    auto* destination = output;
    word(destination) = address(this) + 4u;
    return destination;
}
}

// === src/physics/rts_archive_hash_release.cpp ===
namespace nr::physics {
using namespace persistent_detail;
void __thiscall RtsArchiveHashView::free_table_100022f0() {
    for (std::uint32_t index = 0; index != 0x1000; ++index) {
        auto* node = pointer(word(this, index * 4u));
        while (node != nullptr) {
            auto* next = pointer(word(node, 8));
            rts_memory_free_1000c5b0(node);
            node = next;
        }
    }
    for (std::uint32_t index = 0; index != 0x1000; ++index) word(this, index * 4u) = 0;
}
}

// === src/physics/rts_archive_hash_insert.cpp ===
namespace nr::physics {
#pragma pack(push, 1)
struct ArchiveInsertWord { volatile std::uint32_t value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ArchiveInsertWord) == 4 && alignof(ArchiveInsertWord) == 1), "");

// RTS 10002390: allocation replaces the original public pointer word.
std::uint32_t __thiscall RtsArchiveHashView::add_by_pointer_10002390(void* pointer, std::int32_t identifier) {
    const auto key = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
    const auto bucket = reinterpret_cast<std::uintptr_t>(this) + 4u * ((key >> 4) & 0xfffu);
    void* allocation = pointer;
    if (rts_memory_allocate_1000c530(&allocation, 12) == 0)
        return 0;
    const auto node = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(allocation));
    if (node == 0)
        return 0;
    const auto previous = reinterpret_cast<ArchiveInsertWord*>(bucket)->value;
    reinterpret_cast<ArchiveInsertWord*>(bucket)->value = node;
    reinterpret_cast<ArchiveInsertWord*>(node)->value = key;
    reinterpret_cast<ArchiveInsertWord*>(node + 4u)->value = static_cast<std::uint32_t>(identifier);
    reinterpret_cast<ArchiveInsertWord*>(node + 8u)->value = previous;
    return 1;
}

// RTS 100023F0: capture the identifier before its public word becomes the node.
std::uint32_t __thiscall RtsArchiveHashView::add_by_identifier_100023f0(void* pointer, std::int32_t identifier) {
    const auto id = static_cast<std::uint32_t>(identifier);
    const auto bucket = reinterpret_cast<std::uintptr_t>(this) + 4u * (id & 0xfffu);
    void* allocation = reinterpret_cast<void*>(static_cast<std::uintptr_t>(id));
    if (rts_memory_allocate_1000c530(&allocation, 12) == 0)
        return 0;
    const auto node = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(allocation));
    if (node == 0)
        return 0;
    const auto previous = reinterpret_cast<ArchiveInsertWord*>(bucket)->value;
    const auto key = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
    reinterpret_cast<ArchiveInsertWord*>(bucket)->value = node;
    reinterpret_cast<ArchiveInsertWord*>(node)->value = key;
    reinterpret_cast<ArchiveInsertWord*>(node + 4u)->value = id;
    reinterpret_cast<ArchiveInsertWord*>(node + 8u)->value = previous;
    return 1;
}
}

// === src/physics/rts_archive_hash_find.cpp ===
namespace nr::physics {
#pragma pack(push, 1)
struct ArchiveFindWord { volatile std::uint32_t value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ArchiveFindWord) == 4 && alignof(ArchiveFindWord) == 1), "");

void* __thiscall RtsArchiveHashView::find_by_pointer_10002330(void* pointer) {
    const auto key = reinterpret_cast<std::uintptr_t>(pointer);
    const auto index = (key >> 4) & 0xfffu;
    auto entry = reinterpret_cast<ArchiveFindWord*>(this)[index].value;
    while (entry != 0) {
        auto* words = reinterpret_cast<ArchiveFindWord*>(entry);
        if (words[0].value == key) break;
        entry = words[2].value;
    }
    return reinterpret_cast<void*>(entry);
}

void* __thiscall RtsArchiveHashView::find_by_identifier_10002360(std::int32_t identifier) {
    const auto key = static_cast<std::uint32_t>(identifier);
    auto entry = reinterpret_cast<ArchiveFindWord*>(this)[key & 0xfffu].value;
    while (entry != 0) {
        auto* words = reinterpret_cast<ArchiveFindWord*>(entry);
        if (words[1].value == key) break;
        entry = words[2].value;
    }
    return reinterpret_cast<void*>(entry);
}

void* __fastcall find_archive_pointer_10001da0(void* archive, void*, std::int32_t identifier) {
    auto* table = reinterpret_cast<RtsArchiveHashView*>(reinterpret_cast<std::uintptr_t>(archive) + 0xfu);
    auto* entry = static_cast<ArchiveFindWord*>(table->find_by_identifier_10002360(identifier));
    return entry == nullptr ? nullptr : reinterpret_cast<void*>(entry[0].value);
}

std::uint32_t __fastcall find_archive_identifier_10001dc0(void* archive, void*, void* pointer) {
    auto* table = reinterpret_cast<RtsArchiveHashView*>(reinterpret_cast<std::uintptr_t>(archive) + 0xfu);
    auto* entry = static_cast<ArchiveFindWord*>(table->find_by_pointer_10002330(pointer));
    return entry == nullptr ? 0 : entry[1].value;
}
}

// === src/physics/rts_archive_transfer_data.cpp ===
namespace nr::physics {
#pragma pack(push, 1)
struct ArchiveTransferWord { volatile std::uint32_t value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ArchiveTransferWord) == 4 && alignof(ArchiveTransferWord) == 1), "");
static volatile std::uint32_t& archive_word(const void* p) {
    return reinterpret_cast<ArchiveTransferWord*>(const_cast<void*>(p))->value;
}

extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_bytes_10001e20(
    void* archive, void*, void* volatile data, std::uint32_t volatile bytes) {
    const auto mode = archive_word(static_cast<std::uint8_t*>(archive) + 5u);
    const auto amount = bytes;
    auto* buffer = data;
    auto* file = reinterpret_cast<void*>(archive_word(archive));
    if (mode == 0) return rts_profile_read_file_10006680(file, buffer, amount);
    return rts_archive_file_write_10006a80(file, buffer, amount);
}

// rts.dll 10001EA0.
extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_pointer_10001ea0(
    void* archive, void*, void** destination, std::uint32_t bytes) {
    using namespace persistent_detail;
    const auto mode = word(archive, 5);
    if (mode == 0) {
        word(destination) = 0;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, &bytes, 4) != 1) return 0;
        if (bytes == 0) return 1;
        void* allocated = nullptr;
        const auto status = rts_memory_allocate_1000c530(&allocated, bytes);
        void* published = status != 0 ? *reinterpret_cast<void* volatile*>(&allocated) : nullptr;
        word(destination) = address(published);
        if (!published) return 0;
    } else {
        if (bytes == 0 || word(destination) == 0) bytes = 0;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, &bytes, 4) != 1) return 0;
    }
    if (bytes != 0) {
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, pointer(word(destination)), bytes) != 1) return 0;
    }
    return 1;
}

// rts.dll 10001E60.
extern "C" __declspec(noinline) std::uint32_t __fastcall rts_archive_transfer_string_10001e60(
    void* archive, void*, char** text) {
    using namespace persistent_detail;
    std::uint32_t length = 0;
    if (word(archive, 5) != 0 && text != nullptr && *text != nullptr) {
        const auto* current = *text;
        while (current[length] != '\0') ++length;
        ++length;
    }
    return rts_archive_transfer_pointer_10001ea0(archive, nullptr, reinterpret_cast<void**>(text), length);
}
}

// === src/physics/rts_archive_hash_publish.cpp ===
namespace nr::physics {
// rts.dll 10001DE0, 21 bytes.
std::uint32_t __fastcall publish_archive_identifier_10001de0(void* archive, void*, std::int32_t identifier, void* pointer) {
    auto* view = reinterpret_cast<RtsArchiveHashView*>(static_cast<std::uint8_t*>(archive) + 0x0f);
    return view->add_by_identifier_100023f0(pointer, identifier);
}

// rts.dll 10001E00, 21 bytes.
std::uint32_t __fastcall publish_archive_pointer_10001e00(void* archive, void*, std::int32_t identifier, void* pointer) {
    auto* view = reinterpret_cast<RtsArchiveHashView*>(static_cast<std::uint8_t*>(archive) + 0x0f);
    return view->add_by_pointer_10002390(pointer, identifier);
}
}
