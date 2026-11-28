#include "rts_archive_file.h"

namespace nr::physics {
using archive_detail::field;
using archive_detail::add;
namespace {
void* lower_bound(void* cache, void* temporary) {
    auto* node = field<void*>(cache, 0x28);
    void* candidate = nullptr;
    if (node) {
        const auto key = field<std::uint32_t>(temporary);
        do {
            auto* entry = field<void*>(node, 0x10);
            if (field<std::uint32_t>(entry) < key) node = field<void*>(node, 12);
            else { candidate = node; node = field<void*>(node, 8); }
        } while (node);
        if (candidate && key >= field<std::uint32_t>(field<void*>(candidate, 0x10))) return candidate;
    }
    return add(cache, 0x20);
}
}

// rts.dll 10003540, 260 bytes. Tree removal and LRU removal retain separate callback epochs.
void __thiscall RtsArchiveCacheOpaque::remove_10003540(void* key) {
    std::uint32_t temporary[6];
    auto* temp = reinterpret_cast<RtsArchiveCacheEntryOpaque*>(temporary);
    temp->construct_10003340(nullptr, key, 0);
    auto* node = lower_bound(this, temporary);
    if (node != add(this, 0x20)) {
        const auto count = field<std::uint32_t>(this, 0x1c);
        auto* entry = field<void*>(node, 0x10);
        if (count) {
            rts_profile_next_node_100024c0(node);
            field<std::uint32_t>(this, 0x1c) = field<std::uint32_t>(this, 0x1c) - 1;
            reinterpret_cast<RtsProfileOpaque*>(add(this, 0x20))->remove_node_10012af0(node);
            auto guard = field<std::uint8_t>(rts_archive_cache_guard_10058f95);
            field<void*>(node, 8) = nullptr;
            field<void*>(node, 12) = nullptr;
            field<void*>(node, 4) = nullptr;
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
        }
        auto* next = field<void*>(entry, 0x10);
        auto* previous = field<void*>(entry, 12);
        field<void*>(next, 12) = previous;
        field<void*>(previous, 0x10) = next;
        reinterpret_cast<RtsArchiveCacheEntryOpaque*>(entry)->destroy_10003480();
        rts_memory_free_1000c5b0(entry);
    }
    temp->destroy_10003480();
}

// RTS 10003760. Reuse the key word for the selected cache entry.
__declspec(noinline) std::uint32_t __thiscall RtsArchiveCacheOpaque::activate_10003760(void* volatile key_word) {
    struct Scratch { void* allocated; std::uint32_t temporary[6]; } scratch;
    static_assert(sizeof(Scratch) == 28);
    static_assert(offsetof(Scratch, temporary) == 4);
    auto* key = key_word;
    auto* temp = reinterpret_cast<RtsArchiveCacheEntryOpaque*>(scratch.temporary);
    temp->construct_10003340(nullptr, key, 0);
    auto* node = lower_bound(this, scratch.temporary);
    std::uint32_t created = 0;
    void* entry;
    if (node == add(this, 0x20)) {
        const auto bytes = field<std::uint32_t>(key, 4);
        reserve_10003710(bytes);
        const auto allocated = rts_memory_allocate_1000c530(&scratch.allocated, 24);
        auto* storage = allocated ? *reinterpret_cast<void* volatile*>(&scratch.allocated) : nullptr;
        if (!allocated || !storage) {
            key_word = nullptr;
            return temp->destroy_10003480() & 0xffffff00;
        }
        entry = reinterpret_cast<RtsArchiveCacheEntryOpaque*>(storage)->construct_10003340(this, key, bytes);
        key_word = entry;
        if (!entry) return temp->destroy_10003480() & 0xffffff00;
        reinterpret_cast<RtsArchiveCacheTreeOpaque*>(add(this, 0x1c))->insert_10003f70(
            &scratch.allocated, const_cast<void**>(&key_word));
        entry = key_word;
        created = 1;
    } else {
        entry = field<void*>(node, 0x10);
        key_word = entry;
    }
    auto* next = field<void*>(entry, 0x10);
    if (next) {
        auto* previous = field<void*>(entry, 12);
        field<void*>(next, 12) = previous;
        entry = key_word;
    }
    auto* previous = field<void*>(entry, 12);
    if (previous) {
        auto* late_next = field<void*>(entry, 0x10);
        field<void*>(previous, 0x10) = late_next;
        entry = key_word;
    }
    auto* tail = field<void*>(this, 12);
    field<void*>(entry, 12) = tail;
    entry = key_word;
    field<void*>(entry, 0x10) = this;
    entry = key_word;
    field<void*>(tail, 0x10) = entry;
    entry = key_word;
    field<void*>(this, 12) = entry;
    const auto result = temp->destroy_10003480();
    return (result & 0xffffff00) | created;
}

} // namespace nr::physics
