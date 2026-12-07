#include "../platform/msvc_alias.h"
#include "rendserv_descriptor_registry.h"
#include "../runtime/rts_startup.h"

#include <cstring>
#include <new>

namespace nr::graphics {

using DescriptorExitCallback = void (__cdecl*)();

struct RendservDescriptorCacheLinks {
    std::uint32_t color;
    RendservDescriptorCacheLinks* parent;
    RendservDescriptorCacheLinks* left;
    RendservDescriptorCacheLinks* right;
};

struct RendservDescriptorCacheEntry {
    void* descriptor;
    RendservRefCounted* result;
};

struct RendservDescriptorCacheNode {
    RendservDescriptorCacheLinks links;
    RendservDescriptorCacheEntry entry;
};

struct RendservDescriptorCache {
    std::uint32_t count;
    RendservDescriptorCacheLinks end;
};

NR_ASSERT_LAYOUT_32((sizeof(RendservDescriptorCacheLinks) == 0x10 &&
              offsetof(RendservDescriptorCacheLinks, parent) == 4 &&
              offsetof(RendservDescriptorCacheLinks, left) == 8 &&
              offsetof(RendservDescriptorCacheLinks, right) == 0x0c), "");
NR_ASSERT_LAYOUT_32((sizeof(RendservDescriptorCacheNode) == 0x18 &&
              offsetof(RendservDescriptorCacheNode, entry) == 0x10 &&
              offsetof(RendservDescriptorCacheEntry, result) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(RendservDescriptorCache) == 0x14 && offsetof(RendservDescriptorCache, end) == 4), "");

extern "C" {
DescriptorExitCallback __cdecl rendserv_append_exit_10029169(DescriptorExitCallback);
void __cdecl rendserv_noop_10004e10();

// The root cell at 100421E8 is the sentinel's left link, not a second tree.
RendservDescriptorCache rendserv_descriptor_cache_100421dc;
}

namespace {

using Links = RendservDescriptorCacheLinks;
using Node = RendservDescriptorCacheNode;
using Byte = std::uint8_t;

RendservDescriptorRegistration* registry_100421f4;
volatile Byte exit_guard_100421f0;
volatile Byte initializer_guard_10057516;
volatile Byte node_guard_10057539;
volatile Byte detail_root_guard_100573f6;

void register_noop_once(volatile Byte& guard) {
    const auto value = guard;
    if ((value & 1u) == 0) {
        guard = static_cast<Byte>(value | 1u);
        rendserv_append_exit_10029169(rendserv_noop_10004e10);
    }
}

RendservDescriptorCacheEntry& entry(Links* node) {
    return reinterpret_cast<Node*>(node)->entry;
}

std::uintptr_t address(const void* pointer) { return reinterpret_cast<std::uintptr_t>(pointer); }

void rotate_left(Links* node) {
    auto* const next = node->right;
    node->right = next->left;
    if (node->right) node->right->parent = node;
    auto* const parent = node->parent;
    next->parent = parent;
    (parent->left == node ? parent->left : parent->right) = next;
    next->left = node;
    node->parent = next;
}

void rotate_right(Links* node) {
    auto* const next = node->left;
    node->left = next->right;
    if (node->left) node->left->parent = node;
    auto* const parent = node->parent;
    next->parent = parent;
    (parent->left == node ? parent->left : parent->right) = next;
    next->right = node;
    node->parent = next;
}

void restore_insert_colors(Links* end, Links* node) {
    node->color = 1;
    while (node->parent != end && node->parent->color == 1) {
        auto* parent = node->parent;
        auto* const grandparent = parent->parent;
        const bool on_left = parent == grandparent->left;
        auto* const uncle = on_left ? grandparent->right : grandparent->left;
        if (uncle && uncle->color == 1) {
            parent->color = 0;
            uncle->color = 0;
            grandparent->color = 1;
            node = grandparent;
        } else {
            if (node == (on_left ? parent->right : parent->left)) {
                node = parent;
                if (on_left) rotate_left(node); else rotate_right(node);
                parent = node->parent;
            }
            parent->color = 0;
            grandparent->color = 1;
            if (on_left) rotate_right(grandparent); else rotate_left(grandparent);
        }
    }
}

} // namespace

// 10005250. The registration records and their names belong to the factories.
extern "C" RendservDescriptorRegistration** __cdecl rendserv_descriptor_registry_head_10005250() {
    return &registry_100421f4;
}

// Prepend sequence in the registration writers, including 1001BD80.
extern "C" void __cdecl rendserv_register_descriptor(
    RendservDescriptorRegistration* record, const char* name, DescriptorFactory factory) {
    record->name = name;
    record->factory = factory;
    auto** const head = rendserv_descriptor_registry_head_10005250();
    auto* const previous = *head;
    *head = record;
    record->next = previous;
}

// 10005300. The result cell holds the first equal key or the embedded sentinel.
extern "C" Links** __fastcall rendserv_descriptor_cache_find_10005300(
    RendservDescriptorCache* tree, void*, Links** output, void* const* key) {
    auto* node = tree->end.left;
    auto* result = &tree->end;
    if (node) {
        const auto wanted = address(*key);
        Links* candidate = nullptr;
        do {
            if (address(entry(node).descriptor) < wanted) {
                node = node->right;
            } else {
                candidate = node;
                node = node->left;
            }
        } while (node);
        if (candidate && wanted >= address(entry(candidate).descriptor)) result = candidate;
    }
    *output = result;
    return output;
}

// 10005350. The allocator at 10005590 forwards only the byte count to RTS.
extern "C" Links** __fastcall rendserv_descriptor_cache_insert_10005350(
    RendservDescriptorCache* tree, void*, Links** output, const RendservDescriptorCacheEntry* pair) {
    register_noop_once(node_guard_10057539); // 10005660
    void* home = nullptr;
    if (static_cast<int>(::_memAlloc(&home, sizeof(Node))) == 0 || !home) {
        *output = &tree->end;
        return output;
    }
    auto* const node = ::new (home) Node{{0, nullptr, nullptr, nullptr}, *pair}; // 100055C0, then the pair
    const auto key = address(node->entry.descriptor);
    auto* parent = &tree->end;
    bool on_left = true;
    for (auto* current = tree->end.left; current;) {
        parent = current;
        on_left = key < address(entry(current).descriptor);
        current = on_left ? current->left : current->right;
    }
    node->links.parent = parent;
    (on_left ? parent->left : parent->right) = &node->links;
    restore_insert_colors(&tree->end, &node->links);
    auto* const root = tree->end.left;
    ++tree->count;
    *output = &node->links;
    root->color = 0;
    return output;
}

extern "C" void __fastcall rendserv_descriptor_cache_forget_branch_100055d0(
    RendservDescriptorCache*, void*, Links*);

namespace {

void forget_children(RendservDescriptorCache* tree, Links* node) {
    if (auto* const left = node->left) rendserv_descriptor_cache_forget_branch_100055d0(tree, nullptr, left);
    auto* const right = node->right;
    node->left = nullptr;
    if (right) rendserv_descriptor_cache_forget_branch_100055d0(tree, nullptr, right);
    node->right = nullptr;
}

void free_branch(RendservDescriptorCache* tree, Links* node, volatile Byte& guard) {
    forget_children(tree, node);
    register_noop_once(guard);
    register_noop_once(guard);
    ::_memFree(node);
}

void reset_root(volatile Byte& guard) {
    auto* const tree = &rendserv_descriptor_cache_100421dc;
    if (auto* const root = tree->end.left) {
        free_branch(tree, root, guard);
        --tree->count;
    }
    tree->end.left = nullptr;
}

} // namespace

// 100055D0. Free the tree nodes in left, right, parent order. The pair is borrowed.
extern "C" void __fastcall rendserv_descriptor_cache_forget_branch_100055d0(
    RendservDescriptorCache* tree, void*, Links* node) {
    if (!node) return;
    free_branch(tree, node, node_guard_10057539);
    --tree->count;
}

// Cache-only reset sequences inside slots 70, 72 and 78.
extern "C" void __cdecl rendserv_descriptor_cache_reset_1001054a() {
    reset_root(node_guard_10057539);
}

extern "C" void __cdecl rendserv_descriptor_cache_reset_100108a7() {
    auto* const tree = &rendserv_descriptor_cache_100421dc;
    rendserv_descriptor_cache_forget_branch_100055d0(tree, nullptr, tree->end.left);
    tree->end.left = nullptr;
}

extern "C" void __cdecl rendserv_descriptor_cache_reset_10010a90() {
    reset_root(detail_root_guard_100573f6);
}

// 10005060. At exit, the guard stays set and the count is forced to zero.
extern "C" void __cdecl rendserv_descriptor_cache_exit_10005060() {
    const auto guard = exit_guard_100421f0;
    if (guard & 1u) return;
    auto* const tree = &rendserv_descriptor_cache_100421dc;
    auto* const root = tree->end.left;
    exit_guard_100421f0 = static_cast<Byte>(guard | 1u);
    if (root) free_branch(tree, root, node_guard_10057539);
    tree->end.left = nullptr;
    tree->count = 0;
}

// 10005010 = 10005020 followed by 10005050. CRT table cell 10038030.
extern "C" void __cdecl rendserv_descriptor_cache_init_10005010() {
    auto* const tree = &rendserv_descriptor_cache_100421dc;
    tree->end.parent = &tree->end;
    tree->count = 0;
    tree->end.color = 0;
    tree->end.left = nullptr;
    tree->end.right = nullptr;
    rendserv_append_exit_10029169(rendserv_descriptor_cache_exit_10005060);
}

// 100052A0 / 100052C0. CRT table cell 10038034. The append is unconditional.
extern "C" void __cdecl rendserv_descriptor_cache_noop_init_100052a0() {
    const auto guard = initializer_guard_10057516;
    if ((guard & 1u) == 0) initializer_guard_10057516 = static_cast<Byte>(guard | 1u);
    rendserv_append_exit_10029169(rendserv_noop_10004e10);
}

// 10005130. The name call precedes the cache check, even on a hit.
extern "C" RendservRefCounted* __cdecl rendserv_compile_descriptor_10005130(void* descriptor) {
    using Name = const char* (__thiscall*)(void*);
    const void* const* table;
    std::memcpy(&table, descriptor, sizeof table);
    const auto* const name = reinterpret_cast<Name>(const_cast<void*>(table[1]))(descriptor);

    auto* const tree = &rendserv_descriptor_cache_100421dc;
    auto* found = &tree->end; // 1001B2C0, for an empty cache
    if (tree->count != 0) {
        // 1000515C reads the payload even though 10005300 compares only the key.
        const auto& root_entry = static_cast<const volatile RendservDescriptorCacheEntry&>(entry(tree->end.left));
        static_cast<void>(root_entry.result);
        rendserv_descriptor_cache_find_10005300(tree, nullptr, &found, &descriptor);
    }
    if (found != &tree->end) {
        auto* const result = entry(found).result;
        rendserv_ref_retain_10005290(result);
        return result;
    }

    for (auto* record = registry_100421f4; record; record = record->next) {
        if (std::strcmp(name, record->name) != 0) continue;
        auto* const result = record->factory(descriptor);
        if (!result) return nullptr;

        // Do not insert an in-progress entry or look up the key again after the call.
        const RendservDescriptorCacheEntry pair{descriptor, result};
        rendserv_descriptor_cache_insert_10005350(tree, nullptr, &found, &pair);
        if (found != &tree->end) return result;
        rendserv_ref_release_10005260(result);
        return nullptr;
    }
    return nullptr;
}

} // namespace nr::graphics
