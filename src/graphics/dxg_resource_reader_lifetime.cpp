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

static_assert(sizeof(ReaderNodeLinks) == 0x10 && offsetof(ReaderNodeLinks, parent) == 4 &&
              offsetof(ReaderNodeLinks, left) == 8 && offsetof(ReaderNodeLinks, right) == 0xc);
static_assert(sizeof(ReaderTree) == 0x14 && offsetof(ReaderTree, sentinel) == 4);

struct ReaderEntry {
    ReaderNodeLinks links;
    std::uintptr_t key;
    void* value;
};
static_assert(sizeof(ReaderEntry) == 0x18 && offsetof(ReaderEntry, value) == 0x14);

ReaderEntry& entry_of(ReaderNodeLinks* links) {
    return *reinterpret_cast<ReaderEntry*>(links);
}

ReaderTree cached_readers_100b58b8;
volatile Byte cache_exit_guard_100b58a0;
volatile Byte reader_pool_guard_100e14da;
// 100077F0 returns this identity. The cleanup path does not access its contents.
alignas(32) Byte reader_pool_identity_100e14c0;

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
}

// 10007470. Keep the first entry for equal keys, including nested builds.
ReaderNodeLinks* find_reader(std::uintptr_t key) {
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
    return true;
}

bool names_match(const char* name, const char* registered) {
    while (*name == *registered) {
        if (!*name) return true;
        ++name;
        ++registered;
    }
    return false;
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
    auto* row = *get_dxg_descriptor_registry_100073c0();
    for (; row; row = row->next) {
        if (!names_match(name, row->name)) continue;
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
}

void __cdecl dxg_cpp_init_10006f40() {
    // 10006F50 initializes the sentinel before 10006F80 registers cleanup.
    auto& tree = cached_readers_100b58b8;
    tree.sentinel.parent = &tree.sentinel;
    tree.count = 0;
    tree.sentinel.tag = 0;
    tree.sentinel.left = nullptr;
    tree.sentinel.right = nullptr;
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
    auto* const node = find_reader(reinterpret_cast<std::uintptr_t>(descriptor));
    if (!node || !tree.count) return;
    tree.count = tree.count - 1u;
    reinterpret_cast<RBNodeBase*>(&tree.sentinel)->Remove(reinterpret_cast<RBNodeBase*>(node));
    node->left = nullptr;
    node->right = nullptr;
    node->parent = nullptr;
    get_reader_pool_100077f0();
    const auto guard = reader_pool_guard_100e14da;
    if (!(guard & 1u)) register_reader_pool_exit(guard);
    ::_memFree(node);
}

} // namespace nr::graphics
