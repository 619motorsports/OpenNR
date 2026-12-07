#include "../platform/msvc_alias.h"
#include "rts_archive_lifecycle.h"
#include <windows.h>
#include <intrin.h>

namespace nr::physics {
using archive_detail::field;
using archive_detail::add;

namespace {
CRITICAL_SECTION g_archive_cache_cs{};
volatile long g_archive_cache_cs_state = 0;
}

void __cdecl rts_archive_cache_lock() {
    while (g_archive_cache_cs_state != 2) {
        if (_InterlockedCompareExchange(&g_archive_cache_cs_state, 1, 0) == 0) {
            InitializeCriticalSection(&g_archive_cache_cs);
            _InterlockedExchange(&g_archive_cache_cs_state, 2);
            break;
        }
        Sleep(0);
    }
    EnterCriticalSection(&g_archive_cache_cs);
}

void __cdecl rts_archive_cache_unlock() {
    LeaveCriticalSection(&g_archive_cache_cs);
}

// rts.dll 10003890, 172 bytes. Publish the cache only after both allocation attempts.
void __cdecl rts_archive_cache_begin_10003890() {
    RtsArchiveCacheGuard cache_guard;
    struct Scratch { void* cache; void* sentinel; } scratch;
    NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 8), "");
    const auto allocated = rts_memory_allocate_1000c530(&scratch.cache, 0x34);
    auto* cache = allocated ? *reinterpret_cast<void* volatile*>(&scratch.cache) : nullptr;
    if (allocated && cache) {
        reinterpret_cast<RtsArchiveCacheEntryOpaque*>(cache)->construct_10003340(nullptr, nullptr, 0);
        auto* root = add(cache, 0x20);
        field<void*>(cache, 0x18) = nullptr;
        field<std::uint32_t>(cache, 0x1c) = 0;
        field<std::uint32_t>(root) = 0;
        field<std::uint32_t>(root, 4) = 0;
        field<std::uint32_t>(root, 8) = 0;
        field<std::uint32_t>(root, 12) = 0;
        field<void*>(cache, 0x24) = root;
        field<std::uint32_t>(cache, 0x30) = 0;
        const auto reserved = rts_memory_allocate_1000c530(&scratch.sentinel, 0x18);
        auto* storage = reserved ? *reinterpret_cast<void* volatile*>(&scratch.sentinel) : nullptr;
        void* sentinel = nullptr;
        if (reserved && storage)
            sentinel = reinterpret_cast<RtsArchiveCacheEntryOpaque*>(storage)->construct_10003340(cache, nullptr, 0);
        field<void*>(cache, 0x18) = sentinel;
        if (sentinel) {
            field<void*>(sentinel, 0x10) = cache;
            field<void*>(cache, 12) = sentinel;
        }
        field<void*>(rts_archive_buffer_head_1003bd18) = nullptr;
        field<void*>(rts_archive_decode_cache_1003bd1c) = cache;
    } else {
        field<void*>(rts_archive_decode_cache_1003bd1c) = nullptr;
        field<void*>(rts_archive_buffer_head_1003bd18) = nullptr;
    }
    field<std::uint8_t>(rts_archive_decode_enabled_1003bd20) = 1;
}

// rts.dll 100041C0, 139 bytes. The guard reload follows the actual exit callback.
void __thiscall RtsArchiveCacheTreeLifecycleOpaque::erase_100041c0(void* node) {
    if (!node) return;
    auto* child = field<void*>(node, 8);
    if (child) erase_100041c0(child);
    child = field<void*>(node, 12);
    field<void*>(node, 8) = nullptr;
    if (child) erase_100041c0(child);
    auto guard = field<std::uint8_t>(rts_archive_cache_guard_10058f95);
    field<void*>(node, 12) = nullptr;
    if (!(guard & 1)) {
        field<std::uint8_t>(rts_archive_cache_guard_10058f95) = guard | 1;
        rts_register_exit_100167b9(rts_archive_cache_exit_10004280);
        guard = field<std::uint8_t>(rts_archive_cache_guard_10058f95);
        if (!(guard & 1)) {
            field<std::uint8_t>(rts_archive_cache_guard_10058f95) = guard | 1;
            rts_register_exit_100167b9(rts_archive_cache_exit_10004280);
        }
    }
    rts_memory_free_1000c5b0(node);
    field<std::uint32_t>(this) = field<std::uint32_t>(this) - 1;
}

// rts.dll 10003650, 191 bytes. Capture the LRU sentinel before the first destructor callback.
void __thiscall RtsArchiveCacheLifecycleOpaque::clear_10003650() {
    auto* entry = field<void*>(this, 12);
    if (entry) {
        auto* sentinel = field<void*>(this, 0x18);
        while (entry != sentinel) {
            auto* next = field<void*>(entry, 12);
            reinterpret_cast<RtsArchiveCacheEntryOpaque*>(entry)->destroy_10003480();
            rts_memory_free_1000c5b0(entry);
            entry = next;
            if (!entry) break;
        }
    }
    auto* node = field<void*>(this, 0x28);
    auto* tree = add(this, 0x1c);
    if (node) {
        auto* child = field<void*>(node, 8);
        if (child) reinterpret_cast<RtsArchiveCacheTreeLifecycleOpaque*>(tree)->erase_100041c0(child);
        child = field<void*>(node, 12);
        field<void*>(node, 8) = nullptr;
        if (child) reinterpret_cast<RtsArchiveCacheTreeLifecycleOpaque*>(tree)->erase_100041c0(child);
        auto guard = field<std::uint8_t>(rts_archive_cache_guard_10058f95);
        field<void*>(node, 12) = nullptr;
        if (!(guard & 1)) {
            field<std::uint8_t>(rts_archive_cache_guard_10058f95) = guard | 1;
            rts_register_exit_100167b9(rts_archive_cache_exit_10004280);
            guard = field<std::uint8_t>(rts_archive_cache_guard_10058f95);
            if (!(guard & 1)) {
                field<std::uint8_t>(rts_archive_cache_guard_10058f95) = guard | 1;
                rts_register_exit_100167b9(rts_archive_cache_exit_10004280);
            }
        }
        rts_memory_free_1000c5b0(node);
        field<std::uint32_t>(tree) = field<std::uint32_t>(tree) - 1;
    }
    field<void*>(tree, 12) = nullptr;
}

// rts.dll 10003960, 108 bytes. Reload the global head only after the forward chain callbacks.
void __cdecl rts_archive_buffers_clear_10003960() {
    auto* head = field<void*>(rts_archive_buffer_head_1003bd18);
    if (!head) return;
    auto* entry = field<void*>(head, 12);
    if (entry) {
        do {
            auto* buffer = field<void*>(entry);
            auto* next = field<void*>(entry, 12);
            if (buffer) rts_memory_free_1000c5b0(buffer);
            rts_memory_free_1000c5b0(entry);
            entry = next;
        } while (entry);
        head = field<void*>(rts_archive_buffer_head_1003bd18);
    }
    entry = head;
    while (entry) {
        auto* buffer = field<void*>(entry);
        auto* previous = field<void*>(entry, 8);
        if (buffer) rts_memory_free_1000c5b0(buffer);
        rts_memory_free_1000c5b0(entry);
        entry = previous;
    }
    field<void*>(rts_archive_buffer_head_1003bd18) = nullptr;
}

// rts.dll 10003940, 20 bytes.
void __cdecl rts_archive_cache_flush_10003940() {
    RtsArchiveCacheGuard cache_guard;
    auto* cache = field<void*>(rts_archive_decode_cache_1003bd1c);
    if (cache) reinterpret_cast<RtsArchiveCacheLifecycleOpaque*>(cache)->clear_10003650();
    rts_archive_buffers_clear_10003960();
}

// rts.dll 100039D0, 93 bytes. Keep the native dangling cache word after destruction.
void __cdecl rts_archive_cache_end_100039d0() {
    RtsArchiveCacheGuard cache_guard;
    auto* initial = field<void*>(rts_archive_decode_cache_1003bd1c);
    field<std::uint8_t>(rts_archive_decode_enabled_1003bd20) = 0;
    if (initial) {
        rts_archive_cache_flush_10003940();
        auto* cache = field<void*>(rts_archive_decode_cache_1003bd1c);
        if (cache) {
            auto* sentinel = field<void*>(cache, 0x18);
            if (sentinel) {
                reinterpret_cast<RtsArchiveCacheEntryOpaque*>(sentinel)->destroy_10003480();
                rts_memory_free_1000c5b0(sentinel);
            }
            field<void*>(cache, 0x28) = nullptr;
            field<std::uint32_t>(cache, 0x1c) = 0;
            reinterpret_cast<RtsArchiveCacheEntryOpaque*>(cache)->destroy_10003480();
            rts_memory_free_1000c5b0(cache);
        }
    }
    rts_archive_buffers_clear_10003960();
}

// rts.dll 10006B00, 5 bytes.
void __cdecl rts_archive_flush_10006b00() {
    rts_archive_cache_flush_10003940();
}

}
