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
void rotate(void* node, std::uint32_t child_offset, std::uint32_t opposite_offset) {
    auto* child = field<void*>(node, child_offset);
    auto* inner = field<void*>(child, opposite_offset);
    field<void*>(node, child_offset) = inner;
    inner = field<void*>(child, opposite_offset);
    if (inner) field<void*>(inner, 4) = node;
    auto* parent = field<void*>(node, 4);
    field<void*>(child, 4) = parent;
    parent = field<void*>(node, 4);
    if (node == field<void*>(parent, 8)) field<void*>(parent, 8) = child;
    else field<void*>(parent, 12) = child;
    field<void*>(child, opposite_offset) = node;
    field<void*>(node, 4) = child;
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

// rts.dll 10003760, 282 bytes. The live incoming key slot becomes the selected entry pointer.
__declspec(noinline) std::uint32_t __thiscall RtsArchiveCacheOpaque::activate_10003760(void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    struct Scratch { void* allocated; std::uint32_t temporary[6]; } scratch;
    static_assert(sizeof(Scratch) == 28);
    static_assert(offsetof(Scratch, temporary) == 4);
    auto* key = reinterpret_cast<void*>(words[0]);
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
            words[0] = 0;
            return temp->destroy_10003480() & 0xffffff00;
        }
        entry = reinterpret_cast<RtsArchiveCacheEntryOpaque*>(storage)->construct_10003340(this, key, bytes);
        words[0] = reinterpret_cast<std::uintptr_t>(entry);
        if (!entry) return temp->destroy_10003480() & 0xffffff00;
        reinterpret_cast<RtsArchiveCacheTreeOpaque*>(add(this, 0x1c))->insert_10003f70(
            &scratch.allocated, reinterpret_cast<void**>(const_cast<std::uint32_t*>(words)));
        entry = reinterpret_cast<void*>(words[0]);
        created = 1;
    } else {
        entry = field<void*>(node, 0x10);
        words[0] = reinterpret_cast<std::uintptr_t>(entry);
    }
    auto* next = field<void*>(entry, 0x10);
    if (next) {
        auto* previous = field<void*>(entry, 12);
        field<void*>(next, 12) = previous;
        entry = reinterpret_cast<void*>(words[0]);
    }
    auto* previous = field<void*>(entry, 12);
    if (previous) {
        auto* late_next = field<void*>(entry, 0x10);
        field<void*>(previous, 0x10) = late_next;
        entry = reinterpret_cast<void*>(words[0]);
    }
    auto* tail = field<void*>(this, 12);
    field<void*>(entry, 12) = tail;
    entry = reinterpret_cast<void*>(words[0]);
    field<void*>(entry, 0x10) = this;
    entry = reinterpret_cast<void*>(words[0]);
    field<void*>(tail, 0x10) = entry;
    entry = reinterpret_cast<void*>(words[0]);
    field<void*>(this, 12) = entry;
    const auto result = temp->destroy_10003480();
    return (result & 0xffffff00) | created;
}

// rts.dll 10003F70, 532 bytes. This tree compares pointer keys and uses DWORD colors.
__declspec(noinline) void** __thiscall RtsArchiveCacheTreeOpaque::insert_10003f70(void**, void**) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    auto* allocator = rts_archive_cache_allocator_10004250();
    auto* node = reinterpret_cast<RtsProfileOpaque*>(add(allocator, 0x14))->allocate_node_100027c0(20, 1, rts_profile_node_name_1002b190);
    if (!node) {
        auto* output = reinterpret_cast<void**>(words[0]);
        *reinterpret_cast<void* volatile*>(output) = add(this, 4);
        return output;
    }
    reinterpret_cast<RtsProfileOpaque*>(node)->construct_tree_100027f0();
    auto* reference = reinterpret_cast<void*>(words[1]);
    auto* entry = field<void*>(reference);
    auto* cursor = field<void*>(this, 12);
    auto* parent = add(this, 4);
    bool left = true;
    field<void*>(node, 0x10) = entry;
    if (cursor) {
        const auto key = field<std::uint32_t>(entry);
        do {
            auto* current_entry = field<void*>(cursor, 0x10);
            parent = cursor;
            left = key < field<std::uint32_t>(current_entry);
            cursor = field<void*>(cursor, left ? 8 : 12);
        } while (cursor);
    }
    field<void*>(node, 4) = parent;
    field<void*>(parent, left ? 8 : 12) = node;
    field<std::uint32_t>(node) = 1;
    auto* current = node;
    auto* parent_word = add(node, 4);
    auto* sentinel = add(this, 4);
    while (field<void*>(parent_word) != sentinel) {
        parent = field<void*>(parent_word);
        if (field<std::uint32_t>(parent) != 1) break;
        auto* grand = field<void*>(parent, 4);
        const bool parent_left = parent == field<void*>(grand, 8);
        auto* uncle = field<void*>(grand, parent_left ? 12 : 8);
        if (uncle && field<std::uint32_t>(uncle) == 1) {
            field<std::uint32_t>(parent) = 0;
            field<std::uint32_t>(uncle) = 0;
            auto* late_parent = field<void*>(parent_word);
            auto* late_grand = field<void*>(late_parent, 4);
            field<std::uint32_t>(late_grand) = 1;
            late_parent = field<void*>(parent_word);
            current = field<void*>(late_parent, 4);
        } else {
            if (current == field<void*>(parent, parent_left ? 12 : 8)) {
                current = parent;
                parent_word = add(current, 4);
                rotate(current, parent_left ? 12 : 8, parent_left ? 8 : 12);
            }
            auto* late_parent = field<void*>(parent_word);
            field<std::uint32_t>(late_parent) = 0;
            late_parent = field<void*>(parent_word);
            auto* late_grand = field<void*>(late_parent, 4);
            field<std::uint32_t>(late_grand) = 1;
            late_parent = field<void*>(parent_word);
            late_grand = field<void*>(late_parent, 4);
            rotate(late_grand, parent_left ? 8 : 12, parent_left ? 12 : 8);
        }
        parent_word = add(current, 4);
    }
    const auto count = field<std::uint32_t>(this);
    auto* root = field<void*>(this, 12);
    field<std::uint32_t>(this) = count + 1;
    auto* output = reinterpret_cast<void**>(words[0]);
    *reinterpret_cast<void* volatile*>(output) = node;
    field<std::uint32_t>(root) = 0;
    return output;
}
}
