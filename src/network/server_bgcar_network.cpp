#include "../platform/ptr32.h"
#include "context_protected_values.h"
#include "internet_client_fields.h"
#include "core/game_main.h"
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error This recovered provider requires MSVC x86 intrinsics.
#endif

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
using network::ProtectedPool;
using network::ProtectedPoolBucket;
using network::client_field;
using U = std::uint32_t;

inline ProtectedPool* float_pool() {
    // Server 00F6DB6C (00760000 + 0x80DB6C)
    return reinterpret_cast<ProtectedPool*>(server_zero_state_00760000 + 0x80db6c);
}
inline std::uint8_t* float_pool_storage() {
    // Server 00F6F988 (00760000 + 0x80F988), 0x1800 bytes
    return server_zero_state_00760000 + 0x80f988;
}
inline std::uint32_t* float_check_mask() {
    // Server 00F71188 (00760000 + 0x811188)
    return reinterpret_cast<std::uint32_t*>(server_zero_state_00760000 + 0x811188);
}
inline volatile std::uint8_t* float_pool_ready() {
    // Server 00F7119A (00760000 + 0x81119A)
    return server_zero_state_00760000 + 0x81119a;
}
inline volatile std::uint32_t* protected_value_fault() {
    // Server 00F7119C (00760000 + 0x81119C)
    return reinterpret_cast<volatile std::uint32_t*>(server_zero_state_00760000 + 0x81119c);
}
} // namespace

// Server 005F5380
void __cdecl initialize_protected_lock_005f5380(void* lock, ...) {
    InitializeCriticalSection(static_cast<LPCRITICAL_SECTION>(lock));
}

// Server 005F5390
void __cdecl destroy_protected_lock_005f5390(void* lock) {
    DeleteCriticalSection(static_cast<LPCRITICAL_SECTION>(lock));
}

// Server 005F53A0
void __cdecl lock_protected_005f53a0(void* lock) {
    EnterCriticalSection(static_cast<LPCRITICAL_SECTION>(lock));
}

// Server 005F53B0
void __cdecl unlock_protected_005f53b0(void* lock) {
    LeaveCriticalSection(static_cast<LPCRITICAL_SECTION>(lock));
}

// Server 004F63D0
void __fastcall refill_key_004f63d0(void*, void*, void* destination, std::uint32_t bytes) {
    auto* output = static_cast<std::uint8_t*>(destination);
    if (static_cast<std::int32_t>(bytes) >= 4) {
        auto words = bytes >> 2;
        bytes -= words * 4u;
        do {
            *reinterpret_cast<std::uint32_t*>(output) = static_cast<std::uint32_t>(rdtsc_005cf80c());
            output += 4;
        } while (--words != 0);
    }
    while (bytes != 0) {
        *output++ = static_cast<std::uint8_t>(rdtsc_005cf80c());
        --bytes;
    }
}

#pragma runtime_checks("", off)
#pragma optimize("", off)

#ifndef _WIN32
// Server 00401F80
__declspec(noinline) void __stdcall destroy_object_array_00401f80(
    void* storage, std::uint32_t stride, std::uint32_t count, void* destructor) {
    if (static_cast<std::int32_t>(count - 1u) < 0) return;
    using Destroy = void (__thiscall*)(void*);
    Destroy const callback = reinterpret_cast<Destroy>(destructor);
    auto* cursor = static_cast<std::uint8_t*>(storage) + static_cast<std::size_t>(stride) * count;
    do {
        cursor -= stride;
        callback(cursor);
    } while (--count != 0);
}

// Server 00425E80
__declspec(noinline) void* __fastcall xor_bytes_00425e80(
    void*, void*, void* out_arg, const void* left_arg, const void* right_arg, std::uint32_t count_arg) {
    auto* out = static_cast<std::uint8_t*>(out_arg);
    const auto* left = static_cast<const std::uint8_t*>(left_arg);
    const auto* right = static_cast<const std::uint8_t*>(right_arg);
    for (std::uint32_t i = 0; i < count_arg; ++i) {
        out[i] = static_cast<std::uint8_t>(left[i] ^ right[i]);
    }
    return out + count_arg;
}

// Server 004F6410
__declspec(noinline) std::uint32_t* __fastcall allocate_protected_cell_004f6410(ProtectedPool* pool) {
    return network::lp64_protected_pool::alloc(pool);
}

// Server 004F64B0
__declspec(noinline) std::uint32_t __fastcall free_protected_cell_004f64b0(
    ProtectedPool* pool, void*, std::uint32_t* cell) {
    network::lp64_protected_pool::free_cell(pool, cell);
    return 0;
}

// Server 004F6590
__declspec(noinline) std::uint32_t __fastcall initialize_protected_pool_004f6590(
    ProtectedPool* pool, void*, void* backing, std::int32_t bytes, std::int32_t buckets) {
    return network::lp64_protected_pool::init(pool, backing, bytes, buckets, 4);
}

// Server 0051BF00
__declspec(noinline) double __fastcall store_protected_float_0051bf00(
    void* receiver, void*, const float* input_arg) {
    auto* pool = float_pool();
    auto* storage = float_pool_storage();
    auto* mask_word = float_check_mask();
    volatile auto& ready_byte = *float_pool_ready();
    volatile auto& fault = *protected_value_fault();
    auto* lock = static_cast<std::uint8_t*>(receiver) + 12u;
    lock_protected_005f53a0(lock);
    auto* encoded = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 4));
    volatile auto& live_mask = *mask_word;
    U mask = live_mask;
    auto* plain = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 0));
    if ((*encoded ^ mask) != *plain) {
        U stamp;
        do {
            stamp = static_cast<U>(rdtsc_005cf80c());
            fault = stamp;
        } while (stamp == 0);
    }
    if ((static_cast<U>(rdtsc_005cf80c()) & 0x3fu) == 0) {
        auto* key = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 8));
        *key = static_cast<U>(rdtsc_005cf80c());
    }
    auto* key = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 8));
    plain = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 0));
    const U input_value = *reinterpret_cast<const U*>(input_arg);
    *plain = (*key) ^ input_value;
    mask = live_mask;
    encoded = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 4));
    *encoded = (*plain) ^ mask;
    auto relocate_slot = [&](std::size_t off, bool use_refill) {
        auto* old_cell = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, off));
        if (!ready_byte) {
            initialize_protected_pool_004f6590(pool, nullptr, storage, 0x1800, 5);
            ready_byte = 1;
            if (use_refill) refill_key_004f63d0(receiver, nullptr, mask_word, 4);
            else live_mask = static_cast<U>(rdtsc_005cf80c());
        }
        const U saved = *old_cell;
        auto* replacement = allocate_protected_cell_004f6410(pool);
        free_protected_cell_004f64b0(pool, nullptr, old_cell);
        *replacement = saved;
        client_field<U>(receiver, off) = nr::platform::ptr_to_u32(replacement);
    };
    if ((static_cast<U>(rdtsc_005cf80c()) & 0x3ffu) == 0) relocate_slot(8, true);
    if ((static_cast<U>(rdtsc_005cf80c()) & 0x1ffu) == 0) relocate_slot(0, true);
    if ((static_cast<U>(rdtsc_005cf80c()) & 0x7ffu) == 0) relocate_slot(4, false);
    unlock_protected_005f53b0(lock);
    return *input_arg;
}

// Server 0051C0E0
__declspec(noinline) void* __fastcall relocate_protected_0051c0e0(void* receiver, void*, void* old_arg) {
    auto* pool = float_pool();
    auto* storage = float_pool_storage();
    auto* mask_word = float_check_mask();
    volatile auto& ready = *float_pool_ready();
    if (ready == 0) {
        network::lp64_protected_pool::init(pool, storage, 0x1800, 5, 4);
        ready = 1;
        refill_key_004f63d0(receiver, nullptr, mask_word, 4);
    }
    auto* old_cell = static_cast<U*>(old_arg);
    const U value = *old_cell;
    auto* replacement = network::lp64_protected_pool::alloc(pool);
    network::lp64_protected_pool::free_cell(pool, old_cell);
    *replacement = value;
    return replacement;
}
#else
// Server 00401F80
__declspec(noinline) void __stdcall destroy_object_array_00401f80(
    void* storage, std::uint32_t stride, std::uint32_t count, void* destructor) {
    volatile U remaining = count;
    volatile U step = stride;
    volatile U cursor = nr::platform::ptr_to_u32(storage) + step * remaining;
    if (static_cast<std::int32_t>(remaining - 1u) < 0) return;
    using Destroy = void (__thiscall*)(void*);
    Destroy const callback = reinterpret_cast<Destroy>(destructor);
    do {
        cursor -= step;
        callback(reinterpret_cast<void*>(cursor));
    } while (--remaining != 0);
}

// Server 00425E80
__declspec(noinline) void* __fastcall xor_bytes_00425e80(
    void*, void*, void*, const void*, const void*, std::uint32_t) {
    auto* homes = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    volatile U right = homes[2];
    volatile U left = homes[1];
    volatile U remaining = homes[3];
    volatile U output = homes[0];
    if (static_cast<std::int32_t>(remaining) >= 4) {
        auto words = remaining >> 2;
        remaining = remaining - words * 4u;
        do {
            const U a = *reinterpret_cast<volatile U*>(left);
            const U b = *reinterpret_cast<volatile U*>(right);
            left = left + 4u;
            *reinterpret_cast<volatile U*>(output) = a ^ b;
            output = output + 4u;
            right = right + 4u;
        } while (--words != 0);
    }
    while (remaining != 0) {
        const auto a = *reinterpret_cast<volatile std::uint8_t*>(left);
        const auto b = *reinterpret_cast<volatile std::uint8_t*>(right);
        *reinterpret_cast<volatile std::uint8_t*>(output) = static_cast<std::uint8_t>(a ^ b);
        output = output + 1u;
        right = right + 1u;
        left = left + 1u;
        remaining = remaining - 1u;
    }
    return reinterpret_cast<void*>(output);
}

#pragma optimize("", on)

// Server 004F6410
__declspec(noinline) std::uint32_t* __fastcall allocate_protected_cell_004f6410(ProtectedPool* pool) {
    auto* state = static_cast<volatile ProtectedPool*>(pool);
    U index = 0;
    U offset = 0;
    std::int32_t count = state->bucket_count;
    if (count <= 0) return nullptr;
    do {
        const U lock = nr::platform::ptr_to_u32(state->buckets) + offset;
        if (_InterlockedIncrement(reinterpret_cast<volatile long*>(lock)) == 0) {
            const U tested_base = nr::platform::ptr_to_u32(state->buckets);
            if (*reinterpret_cast<const volatile U*>(tested_base + offset + 8u) != 0) {
                const U base = nr::platform::ptr_to_u32(state->buckets);
                offset = index * 12u;
                const U result = *reinterpret_cast<const volatile U*>(base + offset + 8u);
                const U current = *reinterpret_cast<const volatile U*>(base + offset + 8u);
                const U next = *reinterpret_cast<const volatile U*>(current);
                *reinterpret_cast<volatile U*>(base + offset + 8u) = next;
                const U count_base = nr::platform::ptr_to_u32(state->buckets);
                const U remaining = *reinterpret_cast<const volatile U*>(count_base + offset + 4u) - 1u;
                *reinterpret_cast<volatile U*>(count_base + offset + 4u) = remaining;
                const U release = nr::platform::ptr_to_u32(state->buckets) + offset;
                _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
                return reinterpret_cast<U*>(result);
            }
        }
        const U release = nr::platform::ptr_to_u32(state->buckets) + offset;
        _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
        count = state->bucket_count;
        ++index;
        offset += 12u;
    } while (static_cast<std::int32_t>(index) < count);
    return nullptr;
}

// Server 004F64B0
__declspec(noinline) std::uint32_t __fastcall free_protected_cell_004f64b0(
    ProtectedPool* pool, void*, std::uint32_t*) {
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* state = static_cast<volatile ProtectedPool*>(pool);
    U index = 0;
    U selected = 0;
    U offset = 0;
    std::int32_t best = 0x600;
    std::int32_t count = state->bucket_count;
    if (count > 0) {
        do {
            const U lock = nr::platform::ptr_to_u32(state->buckets) + offset;
            if (_InterlockedIncrement(reinterpret_cast<volatile long*>(lock)) == 0) {
                const U base = nr::platform::ptr_to_u32(state->buckets);
                auto* score = reinterpret_cast<const volatile std::int32_t*>(base + offset + 4u);
                if (*score < best) {
                    best = *score;
                    selected = index;
                }
            }
            const U release = nr::platform::ptr_to_u32(state->buckets) + offset;
            _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
            count = state->bucket_count;
            ++index;
            offset += 12u;
        } while (static_cast<std::int32_t>(index) < count);
    }
    for (;;) {
        const U base = nr::platform::ptr_to_u32(state->buckets);
        offset = selected * 12u;
        if (_InterlockedIncrement(reinterpret_cast<volatile long*>(base + offset)) == 0) break;
        const U release = nr::platform::ptr_to_u32(state->buckets) + offset;
        _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
        selected = static_cast<U>(static_cast<std::int32_t>(selected + 1u) % state->bucket_count);
    }
    offset = selected * 12u;
    const U base = nr::platform::ptr_to_u32(state->buckets);
    const U head = *reinterpret_cast<const volatile U*>(base + offset + 8u);
    const U cell = home[0];
    *reinterpret_cast<volatile U*>(cell) = head;
    const U insert_base = nr::platform::ptr_to_u32(state->buckets);
    *reinterpret_cast<volatile U*>(insert_base + offset + 8u) = cell;
    const U count_base = nr::platform::ptr_to_u32(state->buckets);
    const U next_count = *reinterpret_cast<const volatile U*>(count_base + offset + 4u) + 1u;
    *reinterpret_cast<volatile U*>(count_base + offset + 4u) = next_count;
    const U release = nr::platform::ptr_to_u32(state->buckets) + offset;
    home[0] = release;
    const U result = home[0];
    _InterlockedDecrement(reinterpret_cast<volatile long*>(result));
    return result;
}

// Server 004F6590
__declspec(noinline) std::uint32_t __fastcall initialize_protected_pool_004f6590(
    ProtectedPool* pool, void*, void*, std::int32_t, std::int32_t) {
    auto* home = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U bytes = home[1];
    const U buckets = home[2];
    const U header_bytes = buckets * 12u;
    const U remaining = bytes - header_bytes;
    auto* state = static_cast<volatile ProtectedPool*>(pool);
    state->cell_width = 4;
    state->bucket_count = 0;
    state->buckets = nullptr;
    if (static_cast<std::int32_t>(remaining) <= 0) return remaining;
    const U backing = home[0];
    state->buckets = reinterpret_cast<ProtectedPoolBucket*>(backing);
    U cursor = backing + header_bytes;
    state->bucket_count = static_cast<std::int32_t>(buckets);
    U index = 0;
    if (static_cast<std::int32_t>(buckets) > 0) {
        U offset = 0;
        std::int32_t count;
        do {
            U base = nr::platform::ptr_to_u32(state->buckets);
            ++index;
            *reinterpret_cast<volatile U*>(base + offset) = 0xffffffffu;
            base = nr::platform::ptr_to_u32(state->buckets);
            *reinterpret_cast<volatile U*>(base + offset + 8u) = 0;
            base = nr::platform::ptr_to_u32(state->buckets);
            *reinterpret_cast<volatile U*>(base + offset + 4u) = 0;
            count = state->bucket_count;
            offset += 12u;
        } while (static_cast<std::int32_t>(index) < count);
    }
    const std::int32_t width = state->cell_width;
    const U quotient = static_cast<U>(static_cast<std::int32_t>(remaining) / width);
    const U end = cursor + quotient * static_cast<U>(width);
    index = 0;
    while (cursor < end) {
        U base = nr::platform::ptr_to_u32(state->buckets);
        const U offset = index * 12u;
        const U next = *reinterpret_cast<const volatile U*>(base + offset + 8u);
        *reinterpret_cast<volatile U*>(cursor) = next;
        base = nr::platform::ptr_to_u32(state->buckets);
        *reinterpret_cast<volatile U*>(base + offset + 8u) = cursor;
        base = nr::platform::ptr_to_u32(state->buckets);
        const U count = *reinterpret_cast<const volatile U*>(base + offset + 4u) + 1u;
        *reinterpret_cast<volatile U*>(base + offset + 4u) = count;
        const U step = static_cast<U>(state->cell_width);
        cursor += step;
        const U limit = static_cast<U>(state->bucket_count);
        ++index;
        if (index == limit) index = 0;
    }
    return end;
}

#pragma optimize("gt", on)

// Server 0051BF00
__declspec(noinline) double __fastcall store_protected_float_0051bf00(
    void* receiver, void*, const float*) {
    auto* pool = float_pool();
    auto* storage = float_pool_storage();
    auto* mask_word = float_check_mask();
    volatile auto& ready_byte = *float_pool_ready();
    volatile auto& fault = *protected_value_fault();
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U self = nr::platform::ptr_to_u32(receiver);
    auto* lock = reinterpret_cast<void*>(self + 12u);
    lock_protected_005f53a0(lock);
    U encoded = client_field<U>(receiver, 4);
    volatile auto& live_mask = *mask_word;
    U mask = live_mask;
    U plain = client_field<U>(receiver, 0);
    volatile U decoded = client_field<U>(reinterpret_cast<void*>(encoded), 0) ^ mask;
    if (decoded != client_field<U>(reinterpret_cast<void*>(plain), 0)) {
        U stamp;
        do {
            stamp = static_cast<U>(rdtsc_005cf80c());
            fault = stamp;
        } while (stamp == 0);
    }
    if ((static_cast<U>(rdtsc_005cf80c()) & 0x3fu) == 0) {
        const U key = client_field<U>(receiver, 8);
        const U stamp = static_cast<U>(rdtsc_005cf80c());
        client_field<U>(reinterpret_cast<void*>(key), 0) = stamp;
    }
    const U key = client_field<U>(receiver, 8);
    const U input = home[0];
    plain = client_field<U>(receiver, 0);
    const U key_value = client_field<U>(reinterpret_cast<void*>(key), 0);
    const U input_value = client_field<U>(reinterpret_cast<void*>(input), 0);
    client_field<U>(reinterpret_cast<void*>(plain), 0) = key_value ^ input_value;
    plain = client_field<U>(receiver, 0);
    mask = live_mask;
    encoded = client_field<U>(receiver, 4);
    const U current = client_field<U>(reinterpret_cast<void*>(plain), 0);
    client_field<U>(reinterpret_cast<void*>(encoded), 0) = current ^ mask;
    if ((static_cast<U>(rdtsc_005cf80c()) & 0x3ffu) == 0) {
        const auto ready = ready_byte;
        const U old = client_field<U>(receiver, 8);
        if (!ready) {
            initialize_protected_pool_004f6590(pool, nullptr, storage, 0x1800, 5);
            ready_byte = 1;
            refill_key_004f63d0(receiver, nullptr, mask_word, 4);
        }
        home[0] = client_field<U>(reinterpret_cast<void*>(old), 0);
        auto* replacement = allocate_protected_cell_004f6410(pool);
        free_protected_cell_004f64b0(pool, nullptr, reinterpret_cast<U*>(old));
        const U saved = home[0];
        client_field<U>(replacement, 0) = saved;
        client_field<U*>(receiver, 8) = replacement;
    }
    if ((static_cast<U>(rdtsc_005cf80c()) & 0x1ffu) == 0) {
        const auto ready = ready_byte;
        const U old = client_field<U>(receiver, 0);
        if (!ready) {
            initialize_protected_pool_004f6590(pool, nullptr, storage, 0x1800, 5);
            ready_byte = 1;
            refill_key_004f63d0(receiver, nullptr, mask_word, 4);
        }
        home[0] = client_field<U>(reinterpret_cast<void*>(old), 0);
        auto* replacement = allocate_protected_cell_004f6410(pool);
        free_protected_cell_004f64b0(pool, nullptr, reinterpret_cast<U*>(old));
        const U saved = home[0];
        client_field<U>(replacement, 0) = saved;
        client_field<U*>(receiver, 0) = replacement;
    }
    if ((static_cast<U>(rdtsc_005cf80c()) & 0x7ffu) == 0) {
        const auto ready = ready_byte;
        const U old = client_field<U>(receiver, 4);
        if (!ready) {
            initialize_protected_pool_004f6590(pool, nullptr, storage, 0x1800, 5);
            ready_byte = 1;
            live_mask = static_cast<U>(rdtsc_005cf80c());
        }
        home[0] = client_field<U>(reinterpret_cast<void*>(old), 0);
        auto* replacement = allocate_protected_cell_004f6410(pool);
        free_protected_cell_004f64b0(pool, nullptr, reinterpret_cast<U*>(old));
        const U saved = home[0];
        client_field<U>(replacement, 0) = saved;
        client_field<U*>(receiver, 4) = replacement;
    }
    unlock_protected_005f53b0(lock);
    return *reinterpret_cast<const volatile float*>(input);
}

#pragma optimize("", on)

// Server 0051C0E0
__declspec(noinline) void* __fastcall relocate_protected_0051c0e0(void* receiver, void*, void*) {
    volatile auto* pool = float_pool();
    auto* storage = float_pool_storage();
    auto* mask_word = float_check_mask();
    volatile auto& ready = *float_pool_ready();
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    if (ready == 0) {
        pool->cell_width = 4;
        pool->buckets = reinterpret_cast<ProtectedPoolBucket*>(storage);
        pool->bucket_count = 5;
        U index = 0;
        U offset = 0;
        do {
            U base = nr::platform::ptr_to_u32(pool->buckets);
            ++index;
            client_field<U>(reinterpret_cast<void*>(base), offset) = 0xffffffffu;
            base = nr::platform::ptr_to_u32(pool->buckets);
            client_field<U>(reinterpret_cast<void*>(base), offset + 8u) = 0;
            base = nr::platform::ptr_to_u32(pool->buckets);
            client_field<U>(reinterpret_cast<void*>(base), offset + 4u) = 0;
            const auto count = pool->bucket_count;
            offset += 12u;
            if (static_cast<std::int32_t>(index) >= count) break;
        } while (true);
        const auto width = pool->cell_width;
        const U used = static_cast<U>(0x17c4 / width) * static_cast<U>(width);
        U cursor = nr::platform::ptr_to_u32(storage) + 0x3cu;
        const U end = cursor + used;
        index = 0;
        while (cursor < end) {
            const U cell_offset = index * 12u;
            U base = nr::platform::ptr_to_u32(pool->buckets);
            const U head = client_field<U>(reinterpret_cast<void*>(base), cell_offset + 8u);
            *reinterpret_cast<volatile U*>(cursor) = head;
            base = nr::platform::ptr_to_u32(pool->buckets);
            client_field<U>(reinterpret_cast<void*>(base), cell_offset + 8u) = cursor;
            base = nr::platform::ptr_to_u32(pool->buckets);
            const U count = client_field<U>(reinterpret_cast<void*>(base), cell_offset + 4u);
            client_field<U>(reinterpret_cast<void*>(base), cell_offset + 4u) = count + 1u;
            const U advance = static_cast<U>(pool->cell_width);
            const U limit = static_cast<U>(pool->bucket_count);
            cursor += advance;
            ++index;
            if (index == limit) index = 0;
        }
        ready = 1;
        refill_key_004f63d0(receiver, nullptr, mask_word, 4);
    }
    const U old = home[0];
    const U value = *reinterpret_cast<const volatile U*>(old);
    U replacement = 0;
    U index = 0;
    U offset = 0;
    std::int32_t count = pool->bucket_count;
    if (count > 0) {
        do {
            home[0] = nr::platform::ptr_to_u32(pool->buckets) + offset;
            const U lock = home[0];
            const bool acquired = _InterlockedIncrement(reinterpret_cast<volatile long*>(lock)) == 0;
            U base = nr::platform::ptr_to_u32(pool->buckets);
            if (acquired && client_field<U>(reinterpret_cast<void*>(base), offset + 8u) != 0) {
                const U selected_offset = index * 12u;
                replacement = client_field<U>(reinterpret_cast<void*>(base), selected_offset + 8u);
                const U current = client_field<U>(reinterpret_cast<void*>(base), selected_offset + 8u);
                const U next = *reinterpret_cast<const volatile U*>(current);
                client_field<U>(reinterpret_cast<void*>(base), selected_offset + 8u) = next;
                base = nr::platform::ptr_to_u32(pool->buckets);
                const U available = client_field<U>(reinterpret_cast<void*>(base), selected_offset + 4u);
                client_field<U>(reinterpret_cast<void*>(base), selected_offset + 4u) = available - 1u;
                home[0] = nr::platform::ptr_to_u32(pool->buckets) + selected_offset;
                const U release = home[0];
                _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
                break;
            }
            home[0] = base + offset;
            const U release = home[0];
            _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
            count = pool->bucket_count;
            ++index;
            offset += 12u;
        } while (static_cast<std::int32_t>(index) < count);
    }
    index = 0;
    U selected = 0;
    offset = 0;
    std::int32_t best = 0x600;
    count = pool->bucket_count;
    if (count > 0) {
        do {
            home[0] = nr::platform::ptr_to_u32(pool->buckets) + offset;
            const U lock = home[0];
            const bool acquired = _InterlockedIncrement(reinterpret_cast<volatile long*>(lock)) == 0;
            const U base = nr::platform::ptr_to_u32(pool->buckets);
            if (acquired && client_field<std::int32_t>(reinterpret_cast<void*>(base), offset + 4u) < best) {
                best = client_field<std::int32_t>(reinterpret_cast<void*>(base), offset + 4u);
                selected = index;
            }
            home[0] = base + offset;
            const U release = home[0];
            _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
            count = pool->bucket_count;
            ++index;
            offset += 12u;
        } while (static_cast<std::int32_t>(index) < count);
    }
    for (;;) {
        offset = selected * 12u;
        home[0] = nr::platform::ptr_to_u32(pool->buckets) + offset;
        const U lock = home[0];
        if (_InterlockedIncrement(reinterpret_cast<volatile long*>(lock)) == 0) break;
        home[0] = nr::platform::ptr_to_u32(pool->buckets) + offset;
        const U release = home[0];
        _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
        selected = static_cast<U>(static_cast<std::int32_t>(selected + 1u) % pool->bucket_count);
    }
    offset = selected * 12u;
    U base = nr::platform::ptr_to_u32(pool->buckets);
    const U head = client_field<U>(reinterpret_cast<void*>(base), offset + 8u);
    *reinterpret_cast<volatile U*>(old) = head;
    base = nr::platform::ptr_to_u32(pool->buckets);
    client_field<U>(reinterpret_cast<void*>(base), offset + 8u) = old;
    base = nr::platform::ptr_to_u32(pool->buckets);
    const U available = client_field<U>(reinterpret_cast<void*>(base), offset + 4u);
    client_field<U>(reinterpret_cast<void*>(base), offset + 4u) = available + 1u;
    home[0] = nr::platform::ptr_to_u32(pool->buckets) + offset;
    const U release = home[0];
    _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
    *reinterpret_cast<volatile U*>(replacement) = value;
    return reinterpret_cast<void*>(replacement);
}
#endif

#pragma runtime_checks("", restore)

} // namespace nr2003::server
