#include "../platform/msvc_alias.h"
#include "dxg_descriptor_registry.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

class RBNodeBase {
public:
    __declspec(dllimport) void __thiscall Remove(RBNodeBase*);
};

namespace nr::graphics {

std::int32_t __cdecl dxg_crt_atexit_10085ca3(void (__cdecl*)());
void __cdecl dxg_empty_exit_callback_10027a00();
std::uint8_t __cdecl release_node_100073d0(void*);
extern void* volatile dxg_light_scene_100c58a0;

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

// Only the node's link header is used during cleanup.
struct ReaderNodeLinks {
    volatile Word tag;
    ReaderNodeLinks* volatile parent;
    ReaderNodeLinks* volatile left;
    ReaderNodeLinks* volatile right;
};

struct ReaderTree {
    volatile Word count;
    ReaderNodeLinks sentinel;
};

NR_ASSERT_LAYOUT_32((sizeof(ReaderNodeLinks) == 0x10 && offsetof(ReaderNodeLinks, parent) == 4 &&
              offsetof(ReaderNodeLinks, left) == 8 && offsetof(ReaderNodeLinks, right) == 0xc), "");
NR_ASSERT_LAYOUT_32((sizeof(ReaderTree) == 0x14 && offsetof(ReaderTree, sentinel) == 4), "");

struct ReaderEntry {
    ReaderNodeLinks links;
    std::uintptr_t key;
    void* value;
};
NR_ASSERT_LAYOUT_32((sizeof(ReaderEntry) == 0x18 && offsetof(ReaderEntry, value) == 0x14), "");

ReaderEntry& entry_of(ReaderNodeLinks* links) {
    return *reinterpret_cast<ReaderEntry*>(links);
}

ReaderTree cached_readers_100b58b8;
volatile Byte cache_exit_guard_100b58a0;
volatile Byte reader_pool_guard_100e14da;
// 100077F0 returns this identity. The cleanup path does not access its contents.
alignas(32) Byte reader_pool_identity_100e14c0;

// O(1) open-addressing side-table synchronized with cached_readers_100b58b8.
// Tracks the earliest (leftmost) RB-tree node per key and duplicate count so
// nested builds with equal keys preserve exact find_reader/remove semantics.
struct ReaderHashSlot {
    std::uintptr_t key;
    ReaderNodeLinks* node;
    Word dup_count;
};

constexpr std::size_t kReaderHashInitialCap = 2048;
ReaderHashSlot reader_hash_inline_slots[kReaderHashInitialCap];
ReaderHashSlot* reader_hash_slots = reader_hash_inline_slots;
std::size_t reader_hash_cap = kReaderHashInitialCap;
std::size_t reader_hash_count = 0;
bool reader_hash_valid = true;

std::uint32_t hash_reader_key(std::uintptr_t key) {
    std::uint32_t h = static_cast<std::uint32_t>(key);
    h ^= h >> 16;
    h *= 0x85ebca6bu;
    h ^= h >> 13;
    h *= 0xc2b2ae35u;
    h ^= h >> 16;
    return h;
}

void reader_hash_clear() {
    if (reader_hash_count != 0 || !reader_hash_valid) {
        std::memset(reader_hash_slots, 0, reader_hash_cap * sizeof(ReaderHashSlot));
        reader_hash_count = 0;
        reader_hash_valid = true;
    }
}

void reader_hash_grow() {
    const std::size_t new_cap = reader_hash_cap * 2;
    auto* const new_slots = new (std::nothrow) ReaderHashSlot[new_cap]();
    if (!new_slots) {
        reader_hash_valid = false;
        return;
    }
    const std::size_t mask = new_cap - 1;
    for (std::size_t i = 0; i < reader_hash_cap; ++i) {
        if (!reader_hash_slots[i].node) continue;
        std::size_t idx = hash_reader_key(reader_hash_slots[i].key) & mask;
        while (new_slots[idx].node) idx = (idx + 1) & mask;
        new_slots[idx] = reader_hash_slots[i];
    }
    if (reader_hash_slots != reader_hash_inline_slots) delete[] reader_hash_slots;
    reader_hash_slots = new_slots;
    reader_hash_cap = new_cap;
}

ReaderHashSlot* reader_hash_find_slot(std::uintptr_t key) {
    if (!reader_hash_valid || reader_hash_count == 0) return nullptr;
    const std::size_t mask = reader_hash_cap - 1;
    std::size_t idx = hash_reader_key(key) & mask;
    while (reader_hash_slots[idx].node) {
        if (reader_hash_slots[idx].key == key) return &reader_hash_slots[idx];
        idx = (idx + 1) & mask;
    }
    return nullptr;
}

void reader_hash_insert(std::uintptr_t key, ReaderNodeLinks* node) {
    if (!reader_hash_valid) return;
    if ((reader_hash_count + 1) * 10 >= reader_hash_cap * 7) {
        reader_hash_grow();
        if (!reader_hash_valid) return;
    }
    const std::size_t mask = reader_hash_cap - 1;
    std::size_t idx = hash_reader_key(key) & mask;
    while (reader_hash_slots[idx].node) {
        if (reader_hash_slots[idx].key == key) {
            ++reader_hash_slots[idx].dup_count;
            return;
        }
        idx = (idx + 1) & mask;
    }
    reader_hash_slots[idx] = {key, node, 1u};
    ++reader_hash_count;
}

void reader_hash_erase_slot(std::size_t idx) {
    const std::size_t mask = reader_hash_cap - 1;
    std::size_t hole = idx;
    std::size_t cur = (hole + 1) & mask;
    while (reader_hash_slots[cur].node) {
        const std::size_t ideal = hash_reader_key(reader_hash_slots[cur].key) & mask;
        const bool moves = (hole < cur) ? (ideal <= hole || ideal > cur) : (ideal <= hole && ideal > cur);
        if (moves) {
            reader_hash_slots[hole] = reader_hash_slots[cur];
            hole = cur;
        }
        cur = (cur + 1) & mask;
    }
    reader_hash_slots[hole] = {0, nullptr, 0};
    --reader_hash_count;
}

// Small O(1) name cache for the descriptor registration linked list.
constexpr std::size_t kRegCacheCap = 128;
struct RegCacheSlot {
    std::uint32_t hash;
    DxgDescriptorRegistration* row;
};
RegCacheSlot reg_cache_slots[kRegCacheCap];
DxgDescriptorRegistration* reg_cache_head = nullptr;
bool reg_cache_valid = false;

std::uint32_t hash_cstr(const char* s) {
    std::uint32_t h = 2166136261u;
    for (; *s; ++s) {
        h ^= static_cast<std::uint8_t>(*s);
        h *= 16777619u;
    }
    return h ? h : 1u;
}

void rebuild_reg_cache(DxgDescriptorRegistration* head) {
    std::memset(reg_cache_slots, 0, sizeof(reg_cache_slots));
    reg_cache_head = head;
    std::size_t inserted = 0;
    constexpr std::size_t mask = kRegCacheCap - 1;
    for (auto* row = head; row; row = row->next) {
        if (inserted >= 96) {
            reg_cache_valid = false;
            return;
        }
        const char* rname = row->name;
        const std::uint32_t h = hash_cstr(rname);
        std::size_t idx = h & mask;
        bool duplicate = false;
        while (reg_cache_slots[idx].row) {
            if (reg_cache_slots[idx].hash == h && std::strcmp(reg_cache_slots[idx].row->name, rname) == 0) {
                duplicate = true;
                break;
            }
            idx = (idx + 1) & mask;
        }
        if (!duplicate) {
            reg_cache_slots[idx] = {h, row};
            ++inserted;
        }
    }
    reg_cache_valid = true;
}

void register_reader_pool_exit(Byte guard) {
    reader_pool_guard_100e14da = static_cast<Byte>(guard | 1u);
    dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
}

void* __cdecl get_reader_pool_100077f0() {
    const auto guard = reader_pool_guard_100e14da;
    if (!(guard & 1u))
        register_reader_pool_exit(guard);
    return &reader_pool_identity_100e14c0;
}

// ECX holds the tree. EDX is unused, so the node stays on the stack (RET 4).
void __fastcall free_reader_branch_10007740(ReaderTree* tree, void*, ReaderNodeLinks* node);

void free_reader_children(ReaderTree* tree, ReaderNodeLinks* node) {
    if (auto* const left = node->left)
        free_reader_branch_10007740(tree, nullptr, left);
    auto* const right = node->right;
    node->left = nullptr;
    if (right != nullptr)
        free_reader_branch_10007740(tree, nullptr, right);
}

void __fastcall free_reader_branch_10007740(ReaderTree* tree, void*, ReaderNodeLinks* node) {
    if (node == nullptr)
        return;
    free_reader_children(tree, node);
    const auto guard = reader_pool_guard_100e14da;
    node->right = nullptr;
    if (!(guard & 1u)) {
        register_reader_pool_exit(guard);
        const auto updated_guard = reader_pool_guard_100e14da;
        if (!(updated_guard & 1u))
            register_reader_pool_exit(updated_guard);
    }
    // 100603C0 forwards to RTS _memFree. Do not release the cached value.
    ::_memFree(node);
    tree->count = tree->count - 1u;
}

void __cdecl destroy_reader_cache_10006f90() {
    const auto guard = cache_exit_guard_100b58a0;
    if (guard & 1u)
        return;

    auto& tree = cached_readers_100b58b8;
    auto* const root = tree.sentinel.left;
    cache_exit_guard_100b58a0 = static_cast<Byte>(guard | 1u);
    if (root != nullptr) {
        free_reader_children(&tree, root);
        root->right = nullptr;
        get_reader_pool_100077f0();
        const auto pool_guard = reader_pool_guard_100e14da;
        if (!(pool_guard & 1u))
            register_reader_pool_exit(pool_guard);
        ::_memFree(root);
    }
    tree.sentinel.left = nullptr;
    tree.count = 0;
    reader_hash_clear();
    if (reader_hash_slots != reader_hash_inline_slots) {
        delete[] reader_hash_slots;
        reader_hash_slots = reader_hash_inline_slots;
        reader_hash_cap = kReaderHashInitialCap;
    }
}

// 10007470. Keep the first entry for equal keys, including nested builds.
ReaderNodeLinks* find_reader_tree(std::uintptr_t key) {
    auto* node = cached_readers_100b58b8.sentinel.left;
    ReaderNodeLinks* candidate = nullptr;
    while (node) {
        if (entry_of(node).key < key) {
            node = node->right;
        } else {
            candidate = node;
            node = node->left;
        }
    }
    return candidate && entry_of(candidate).key == key ? candidate : nullptr;
}

ReaderNodeLinks* find_reader(std::uintptr_t key) {
    if (!reader_hash_valid) return find_reader_tree(key);
    if (auto* slot = reader_hash_find_slot(key)) return slot->node;
    return nullptr;
}

void replace_parent_link(ReaderNodeLinks* old_node, ReaderNodeLinks* replacement) {
    auto* const parent = old_node->parent;
    replacement->parent = parent;
    if (old_node == parent->left) parent->left = replacement;
    else parent->right = replacement;
}

void rotate_reader_left(ReaderNodeLinks* node) {
    auto* const pivot = node->right;
    auto* const moved = pivot->left;
    node->right = moved;
    if (moved) moved->parent = node;
    replace_parent_link(node, pivot);
    pivot->left = node;
    node->parent = pivot;
}

void rotate_reader_right(ReaderNodeLinks* node) {
    auto* const pivot = node->left;
    auto* const moved = pivot->right;
    node->left = moved;
    if (moved) moved->parent = node;
    replace_parent_link(node, pivot);
    pivot->right = node;
    node->parent = pivot;
}

// 100074C0. Equal keys enter on the right. This allows a nested factory to cache its own result.
bool insert_reader(std::uintptr_t key, void* value) {
    get_reader_pool_100077f0();
    void* storage;
    if (!::_memAlloc(&storage, sizeof(ReaderEntry)) || !storage) return false;
    auto* const entry = ::new (storage) ReaderEntry{{0, nullptr, nullptr, nullptr}, key, value};
    auto& tree = cached_readers_100b58b8;
    auto* parent = &tree.sentinel;
    auto* link = &parent->left;
    while (auto* current = *link) {
        parent = current;
        link = key < entry_of(current).key ? &current->left : &current->right;
    }
    auto* node = &entry->links;
    node->parent = parent;
    *link = node;
    node->tag = 1;
    while (parent != &tree.sentinel && parent->tag == 1) {
        auto* const grandparent = parent->parent;
        if (parent == grandparent->left) {
            auto* const uncle = grandparent->right;
            if (uncle && uncle->tag == 1) {
                uncle->tag = parent->tag = 0;
                grandparent->tag = 1;
                node = grandparent;
                parent = node->parent;
                continue;
            }
            if (node == parent->right) {
                node = parent;
                rotate_reader_left(node);
                parent = node->parent;
            }
            parent->tag = 0;
            grandparent->tag = 1;
            rotate_reader_right(grandparent);
        } else {
            auto* const uncle = grandparent->left;
            if (uncle && uncle->tag == 1) {
                uncle->tag = parent->tag = 0;
                grandparent->tag = 1;
                node = grandparent;
                parent = node->parent;
                continue;
            }
            if (node == parent->left) {
                node = parent;
                rotate_reader_right(node);
                parent = node->parent;
            }
            parent->tag = 0;
            grandparent->tag = 1;
            rotate_reader_left(grandparent);
        }
        break;
    }
    auto* const root = tree.sentinel.left;
    tree.count = tree.count + 1u;
    root->tag = 0;
    reader_hash_insert(key, &entry->links);
    return true;
}

bool names_match(const char* name, const char* registered) {
    return std::strcmp(name, registered) == 0;
}

DxgDescriptorRegistration* find_descriptor_registration(const char* name) {
    auto* const head = *get_dxg_descriptor_registry_100073c0();
    if (head != reg_cache_head) rebuild_reg_cache(head);
    if (reg_cache_valid) {
        const std::uint32_t h = hash_cstr(name);
        constexpr std::size_t mask = kRegCacheCap - 1;
        std::size_t idx = h & mask;
        while (reg_cache_slots[idx].row) {
            if (reg_cache_slots[idx].hash == h && names_match(name, reg_cache_slots[idx].row->name))
                return reg_cache_slots[idx].row;
            idx = (idx + 1) & mask;
        }
        return nullptr;
    }
    for (auto* row = head; row; row = row->next) {
        if (names_match(name, row->name)) return row;
    }
    return nullptr;
}

template<class Create>
void* acquire_reader(void* descriptor, Create create) {
    using Name = const char* (__thiscall*)(void*);
    Name name_method;
    const void* table;
    std::memcpy(&table, descriptor, sizeof table);
    std::memcpy(&name_method, static_cast<const Byte*>(table) + 4, sizeof name_method);
    const auto* const name = name_method(descriptor);
    const auto key = reinterpret_cast<std::uintptr_t>(descriptor);
    if (cached_readers_100b58b8.count != 0) {
        if (auto* cached = find_reader(key)) {
            auto* const object = static_cast<Byte*>(entry_of(cached).value);
            Word references;
            std::memcpy(&references, object + 4, sizeof references);
            ++references;
            std::memcpy(object + 4, &references, sizeof references);
            return object;
        }
    }
    if (auto* const row = find_descriptor_registration(name)) {
        void* const object = create(*row);
        if (!object) return nullptr;
        if (insert_reader(key, object)) return object;
        release_node_100073d0(object);
        return nullptr;
    }
    return nullptr;
}
} // namespace

// World traversal owns the borrowed cache entries, not their values.
void __cdecl clear_dxg_world_reader_cache() {
    auto& tree = cached_readers_100b58b8;
    free_reader_branch_10007740(&tree, nullptr, tree.sentinel.left);
    tree.sentinel.left = nullptr;
    reader_hash_clear();
}

// 10058486: free the borrowed entries without releasing their values.
void __cdecl clear_dxg_scene_reader_cache_10058486() {
    auto& tree = cached_readers_100b58b8;
    auto* const root = tree.sentinel.left;
    dxg_light_scene_100c58a0 = nullptr;
    if (root) {
        free_reader_children(&tree, root);
        root->right = nullptr;
        get_reader_pool_100077f0();
        get_reader_pool_100077f0();
        ::_memFree(root);
        tree.count = tree.count - 1u;
    }
    tree.sentinel.left = nullptr;
    reader_hash_clear();
}

// 100214B5 uses a distinct pool guard for the root left by a failed build.
void __cdecl clear_dxg_failed_world_reader_cache() {
    static volatile Byte root_pool_guard_100dc376;
    auto& tree = cached_readers_100b58b8;
    if (auto* const root = tree.sentinel.left) {
        free_reader_children(&tree, root);
        const auto guard = root_pool_guard_100dc376;
        root->right = nullptr;
        if (!(guard & 1u)) {
            root_pool_guard_100dc376 = static_cast<Byte>(guard | 1u);
            dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
            const auto updated_guard = root_pool_guard_100dc376;
            if (!(updated_guard & 1u)) {
                root_pool_guard_100dc376 = static_cast<Byte>(updated_guard | 1u);
                dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
            }
        }
        ::_memFree(root);
        tree.count = tree.count - 1u;
    }
    tree.sentinel.left = nullptr;
    reader_hash_clear();
}

void __cdecl dxg_cpp_init_10006f40() {
    // 10006F50 initializes the sentinel before 10006F80 registers cleanup.
    auto& tree = cached_readers_100b58b8;
    tree.sentinel.parent = &tree.sentinel;
    tree.count = 0;
    tree.sentinel.tag = 0;
    tree.sentinel.left = nullptr;
    tree.sentinel.right = nullptr;
    reader_hash_clear();
    dxg_crt_atexit_10085ca3(destroy_reader_cache_10006f90);
}

void* __cdecl acquire_dxg_resource_reader_10007060(void* descriptor, Word first, Word second) {
    return acquire_reader(descriptor, [&](const DxgDescriptorRegistration& row) {
        return row.create(descriptor, first, second);
    });
}

void* __cdecl acquire_dxg_alternate_reader_10007180(void* descriptor, Word context) {
    return acquire_reader(descriptor, [&](const DxgDescriptorRegistration& row) {
        return row.create_alternate(descriptor, context);
    });
}

// 100072A0. Remove the borrowed entry; its object is owned by the caller.
void __cdecl remove_dxg_resource_reader_100072a0(const void* descriptor) {
    auto& tree = cached_readers_100b58b8;
    if (!tree.count) return;
    const auto key = reinterpret_cast<std::uintptr_t>(descriptor);
    ReaderHashSlot* const slot = reader_hash_valid ? reader_hash_find_slot(key) : nullptr;
    auto* const node = reader_hash_valid ? (slot ? slot->node : nullptr) : find_reader_tree(key);
    if (!node || !tree.count) return;
    tree.count = tree.count - 1u;
    reinterpret_cast<RBNodeBase*>(&tree.sentinel)->Remove(reinterpret_cast<RBNodeBase*>(node));
    node->left = nullptr;
    node->right = nullptr;
    node->parent = nullptr;
    if (slot) {
        if (slot->dup_count > 1u) {
            --slot->dup_count;
            slot->node = find_reader_tree(key);
            if (!slot->node) reader_hash_erase_slot(static_cast<std::size_t>(slot - reader_hash_slots));
        } else {
            reader_hash_erase_slot(static_cast<std::size_t>(slot - reader_hash_slots));
        }
    }
    get_reader_pool_100077f0();
    const auto guard = reader_pool_guard_100e14da;
    if (!(guard & 1u)) register_reader_pool_exit(guard);
    ::_memFree(node);
}

} // namespace nr::graphics
