#pragma once
#include "../platform/msvc_alias.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#include <atomic>
#endif

#include "session_contexts.h"

namespace nr2003::network {

#ifndef _WIN32
struct ProtectedPoolBucket {
    volatile std::int32_t lock;
    std::int32_t free_count;
    std::uint32_t first_offset;
};
struct ProtectedBucketPtr32 {
    std::uint32_t token;
    ProtectedBucketPtr32& operator=(ProtectedPoolBucket* ptr) {
        token = nr::platform::ptr_to_u32(ptr);
        return *this;
    }
    void operator=(ProtectedPoolBucket* ptr) volatile {
        token = nr::platform::ptr_to_u32(ptr);
    }
    operator ProtectedPoolBucket*() const {
        return nr::platform::u32_to_ptr<ProtectedPoolBucket>(token);
    }
    operator ProtectedPoolBucket*() const volatile {
        return nr::platform::u32_to_ptr<ProtectedPoolBucket>(token);
    }
};
struct ProtectedPool {
    std::int32_t cell_width;
    std::int32_t bucket_count;
    ProtectedBucketPtr32 buckets;
};
static_assert(sizeof(ProtectedPoolBucket) == 12, "");
static_assert(sizeof(ProtectedPool) == 12, "");
static_assert(offsetof(ProtectedPool, buckets) == 8, "");

namespace lp64_protected_pool {
inline std::uint32_t init(ProtectedPool* pool, void* backing, std::int32_t size,
                          std::int32_t bucket_count, std::int32_t cell_width) {
    const std::int32_t header_bytes = bucket_count * 12;
    const std::int32_t remaining = size - header_bytes;
    pool->cell_width = cell_width;
    pool->bucket_count = 0;
    pool->buckets = nullptr;
    if (remaining <= 0) return static_cast<std::uint32_t>(remaining);
    auto* buckets = reinterpret_cast<ProtectedPoolBucket*>(backing);
    pool->buckets = buckets;
    pool->bucket_count = bucket_count;
    for (std::int32_t i = 0; i < bucket_count; ++i) {
        buckets[i].lock = -1;
        buckets[i].free_count = 0;
        buckets[i].first_offset = 0;
    }
    auto* base = static_cast<std::uint8_t*>(backing);
    const std::uint32_t used = static_cast<std::uint32_t>(remaining / cell_width) *
                               static_cast<std::uint32_t>(cell_width);
    std::uint32_t cursor = static_cast<std::uint32_t>(header_bytes);
    const std::uint32_t end = cursor + used;
    std::int32_t index = 0;
    while (cursor < end) {
        auto& bucket = buckets[index];
        *reinterpret_cast<std::uint32_t*>(base + cursor) = bucket.first_offset;
        bucket.first_offset = cursor;
        ++bucket.free_count;
        cursor += static_cast<std::uint32_t>(cell_width);
        if (++index == bucket_count) index = 0;
    }
    return end;
}

inline std::uint32_t* alloc(ProtectedPool* pool) {
    const std::int32_t count = pool->bucket_count;
    ProtectedPoolBucket* buckets = pool->buckets;
    if (count <= 0 || !buckets) return nullptr;
    auto* base = reinterpret_cast<std::uint8_t*>(buckets);
    for (std::int32_t i = 0; i < count; ++i) {
        auto& bucket = buckets[i];
        if (__atomic_add_fetch(&bucket.lock, 1, __ATOMIC_ACQ_REL) == 0) {
            const std::uint32_t off = bucket.first_offset;
            if (off != 0) {
                auto* cell = reinterpret_cast<std::uint32_t*>(base + off);
                bucket.first_offset = *cell;
                --bucket.free_count;
                __atomic_sub_fetch(&bucket.lock, 1, __ATOMIC_RELEASE);
                return cell;
            }
        }
        __atomic_sub_fetch(&bucket.lock, 1, __ATOMIC_RELEASE);
    }
    return nullptr;
}

inline void free_cell(ProtectedPool* pool, std::uint32_t* cell) {
    if (!pool || !cell) return;
    const std::int32_t count = pool->bucket_count;
    ProtectedPoolBucket* buckets = pool->buckets;
    if (count <= 0 || !buckets) return;
    auto* base = reinterpret_cast<std::uint8_t*>(buckets);
    const std::uint32_t off = static_cast<std::uint32_t>(
        reinterpret_cast<std::uint8_t*>(cell) - base);
    std::int32_t selected = 0;
    std::int32_t best = 0x7fffffff;
    for (std::int32_t i = 0; i < count; ++i) {
        auto& bucket = buckets[i];
        if (__atomic_add_fetch(&bucket.lock, 1, __ATOMIC_ACQ_REL) == 0) {
            if (bucket.free_count < best) {
                best = bucket.free_count;
                selected = i;
            }
        }
        __atomic_sub_fetch(&bucket.lock, 1, __ATOMIC_RELEASE);
    }
    for (;;) {
        auto& bucket = buckets[selected];
        if (__atomic_add_fetch(&bucket.lock, 1, __ATOMIC_ACQ_REL) == 0) {
            *cell = bucket.first_offset;
            bucket.first_offset = off;
            ++bucket.free_count;
            __atomic_sub_fetch(&bucket.lock, 1, __ATOMIC_RELEASE);
            return;
        }
        __atomic_sub_fetch(&bucket.lock, 1, __ATOMIC_RELEASE);
        selected = (selected + 1) % count;
    }
}
} // namespace lp64_protected_pool
#else
struct ProtectedPoolBucket {
    volatile LONG lock;
    std::int32_t free_count;
    std::uint32_t* first;
};
struct ProtectedPool {
    std::int32_t cell_width;
    std::int32_t bucket_count;
    ProtectedPoolBucket* buckets;
};
#endif
NR_ASSERT_LAYOUT_32((sizeof(ProtectedPoolBucket) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(ProtectedPool) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(ProtectedPool, buckets) == 8), "");
extern ProtectedPool protected_pool_00f6eafc;
alignas(4) extern std::uint8_t protected_pool_storage_00f70918[0x1800];
NR_ASSERT_LAYOUT_32((sizeof(protected_pool_storage_00f70918) == 0x1800), "");
extern std::uint8_t protected_pool_ready_00f7212a;

std::int32_t __cdecl acquire_primary_context_005c2860(std::uint8_t**);
void check_context_protected_data();
void check_context_protected_pool();
void check_context_protected_xor();
std::uint32_t __cdecl initialize_protected_contexts_005c2060();
std::uint32_t __cdecl destroy_protected_contexts_005c21b0();
void __cdecl register_protected_context_exit_005c21a0();
void __cdecl initialize_protected_lock_005f5870(void*, ...);
void __cdecl destroy_protected_lock_005f5880(void*);

// The original providers retain the ECX receiver and stack cleanup.
std::uint32_t __fastcall initialize_protected_pool_004f6a80(
    ProtectedPool*, void*, void*, std::int32_t, std::int32_t);
std::uint32_t* __fastcall allocate_protected_cell_004f6900(ProtectedPool*);
std::uint32_t __fastcall free_protected_cell_004f69a0(ProtectedPool*, void*, std::uint32_t*);
void __fastcall initialize_protected_storage_004f67d0(void*);

}

namespace nr2003::server {
void __cdecl initialize_protected_lock_005f5380(void*, ...);
void __cdecl destroy_protected_lock_005f5390(void*);
void __cdecl lock_protected_005f53a0(void*);
void __cdecl unlock_protected_005f53b0(void*);
void __fastcall refill_key_004f63d0(void*, void*, void*, std::uint32_t);
}
