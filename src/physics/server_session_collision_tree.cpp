#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "menus/resource_manager.h"
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#pragma intrinsic(_AddressOfReturnAddress)
#pragma runtime_checks("", off)

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
extern const char node_allocation_name_0073373c[] = "Node";

namespace {
using Word = std::uint32_t;
using Links = menus::ResourceNodeBase;

struct Tree {
    Word count;
    Links sentinel;
};

struct Node {
    Links links;
    Word payload[4];
};

struct Pool {
    Word head;
    Word base;
    Word bytes;
    Word stride;
};

constexpr Word pool_guard_address = 0x00fa8db1;
constexpr Word bank_exit_guard_address = 0x00fa8d7a;
constexpr Word pool_cells_address = 0x00fa8dc0;
constexpr Word pool_record_address = 0x00fad5c0;
constexpr Word pool_capacity = 576;
constexpr Word node_stride = 0x20;
constexpr Word pool_bytes = pool_capacity * node_stride;

NR_ASSERT_LAYOUT_32((sizeof(Tree) == 0x14 && offsetof(Tree, sentinel) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(Links, parent) == 4 && offsetof(Links, left) == 8 && offsetof(Links, right) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(Node) == node_stride && offsetof(Node, payload) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(Pool) == 0x10 && offsetof(Pool, base) == 4 &&
              offsetof(Pool, bytes) == 8 && offsetof(Pool, stride) == 12), "");
static_assert(pool_cells_address + pool_bytes == pool_record_address);

std::uint8_t* image_cell(Word address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}

volatile Pool* tree_pool() {
    return reinterpret_cast<volatile Pool*>(image_cell(pool_record_address));
}

Word cell_base() {
    return nr::platform::ptr_to_u32(image_cell(pool_cells_address));
}

volatile Word& free_link(Word cell) {
    return *reinterpret_cast<volatile Word*>(cell);
}

volatile Links* fields(Links* node) { return node; }

void* publish(void* output, Links* node) {
    *static_cast<void* volatile*>(output) = node;
    return output;
}

// Server 00519820 is a one-byte RET, registered with the Server CRT.
void __cdecl finish_physical_tree_pool_00519820() {}

// The constructor starts with its stride argument; the rebuild reads it from
// the record. Both reload the final stride before terminating the free list.
Word link_pool_range(volatile Pool& pool, Word cursor, Word end, Word stride) {
    while (cursor < end) {
        free_link(cursor) = cursor + stride;
        stride = pool.stride;
        cursor += stride;
    }
    const Word last_stride = pool.stride;
    free_link(cursor - last_stride) = 0;
    const Word base = pool.base;
    pool.head = base;
    return base;
}

// 00519710: construct from the cell address and the stack stride argument.
__declspec(noinline) volatile Pool* __fastcall construct_tree_pool_00519710(
    volatile Pool* pool, void*, Word base, Word stride) {
    const Word bytes = stride * pool_capacity;
    pool->base = base;
    pool->bytes = bytes;
    pool->stride = stride;
    link_pool_range(*pool, base, base + bytes, stride);
    return pool;
}

// 00519760: rebuild from the record's existing extent and stride.
__declspec(noinline) Word __fastcall rebuild_tree_pool_00519760(volatile Pool* pool) {
    const Word base = pool->base;
    const Word end = base + pool->bytes;
    return link_pool_range(*pool, base, end, base < end ? pool->stride : 0);
}

// The inlined loops at 005197E3 and 0057967D use the record address as the
// bound and carry the last loaded stride into the terminating store.
void link_fixed_pool(volatile Pool& pool, Word cursor) {
    const Word end = nr::platform::ptr_to_u32(&pool);
    Word stride = node_stride;
    do {
        free_link(cursor) = cursor + stride;
        stride = pool.stride;
        cursor += stride;
    } while (cursor < end);
    free_link(cursor - stride) = 0;
    const Word base = pool.base;
    pool.head = base;
}

// 005197B0 returns the cell area, not the free-list head.
__declspec(noinline) Word __cdecl acquire_tree_pool_storage_005197b0() {
    auto& guard = *static_cast<volatile std::uint8_t*>(image_cell(pool_guard_address));
    const auto first = guard;
    if (!(first & 1u)) {
        guard = first | 1u;
        auto* pool = tree_pool();
        const Word base = cell_base();
        pool->base = base;
        pool->bytes = pool_bytes;
        pool->stride = node_stride;
        link_fixed_pool(*pool, base);
        register_exit_006c4a50(finish_physical_tree_pool_00519820);
    }
    return cell_base();
}

// 00519600 consumes all three stack arguments but does not inspect them.
__declspec(noinline) Node* __fastcall pop_tree_pool_cell_00519600(
    volatile Pool* pool, void*, Word, Word, const char*) {
    const Word head = pool->head;
    if (head) pool->head = free_link(head);
    return reinterpret_cast<Node*>(head);
}

// 005195D0: unsigned first word, signed second word; only AL is consumed.
bool payload_less(const volatile Word* a, const volatile Word* b) {
    const Word first = a[0];
    const Word other = b[0];
    if (first != other) return first < other;
    const auto second = static_cast<std::int32_t>(a[1]);
    return second < static_cast<std::int32_t>(b[1]);
}

void rotate_left(Links* node) {
    auto* n = fields(node);
    auto* promoted = n->right;
    auto* pivot = fields(promoted);
    n->right = pivot->left;
    if (auto* child = fields(pivot->left)) child->parent = node;
    pivot->parent = n->parent;
    auto* parent = fields(n->parent);
    if (node == parent->left) parent->left = promoted;
    else parent->right = promoted;
    pivot->left = node;
    n->parent = promoted;
}

void rotate_right(Links* node) {
    auto* n = fields(node);
    auto* promoted = n->left;
    auto* pivot = fields(promoted);
    n->left = pivot->right;
    if (auto* child = fields(pivot->right)) child->parent = node;
    pivot->parent = n->parent;
    auto* parent = fields(n->parent);
    if (node == parent->left) parent->left = promoted;
    else parent->right = promoted;
    pivot->right = node;
    n->parent = promoted;
}

Links* grandparent_of(Links* node) {
    return fields(fields(node)->parent)->parent;
}

void rebalance_after_insert(Links* sentinel, Links* node) {
    auto* cursor = node;
    while (fields(cursor)->parent != sentinel) {
        auto* parent = fields(cursor)->parent;
        if (fields(parent)->color != 1) break;
        auto* grandparent = fields(parent)->parent;
        auto* uncle = fields(grandparent)->left;
        const bool parent_is_left = parent == uncle;
        if (parent_is_left) uncle = fields(grandparent)->right;
        if (uncle && fields(uncle)->color == 1) {
            fields(parent)->color = 0;
            fields(uncle)->color = 0;
            fields(grandparent_of(cursor))->color = 1;
            cursor = grandparent_of(cursor);
        } else {
            if (parent_is_left && cursor == fields(parent)->right) {
                cursor = parent;
                rotate_left(cursor);
            } else if (!parent_is_left && cursor == fields(parent)->left) {
                cursor = parent;
                rotate_right(cursor);
            }
            fields(fields(cursor)->parent)->color = 0;
            fields(grandparent_of(cursor))->color = 1;
            auto* rotate_node = grandparent_of(cursor);
            if (parent_is_left) rotate_right(rotate_node);
            else rotate_left(rotate_node);
        }
    }
}
} // namespace

// Server 00519390..005195CD. 00519790 copies the four payload words in order.
void* __fastcall insert_physical_tree_node_00519390(void* object, void*, void**, void*) {
    auto* const home = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* tree = static_cast<Tree*>(object);
    auto* sentinel = &tree->sentinel;
    const Word base = acquire_tree_pool_storage_005197b0();
    auto* node = pop_tree_pool_cell_00519600(reinterpret_cast<volatile Pool*>(base + pool_bytes),
                                            nullptr, node_stride, 1, node_allocation_name_0073373c);
    if (!node) return publish(home[0], sentinel);

    // 0045B1F0 is identical in both images and touches no global data.
    menus::initialize_node_base_0045b1f0(&node->links);
    const auto* source = static_cast<const volatile Word*>(home[1]);
    auto* value = static_cast<volatile Node*>(node)->payload;
    value[0] = source[0];
    value[1] = source[1];
    value[2] = source[2];
    value[3] = source[3];

    auto* cursor = fields(sentinel)->left;
    auto* parent = sentinel;
    bool left = true;
    while (cursor) {
        parent = cursor;
        const auto* fresh_source = static_cast<const volatile Word*>(home[1]);
        const auto* candidate = reinterpret_cast<const volatile Node*>(cursor);
        left = payload_less(fresh_source, candidate->payload);
        cursor = left ? fields(cursor)->left : fields(cursor)->right;
    }
    auto* inserted = &node->links;
    fields(inserted)->parent = parent;
    if (left) fields(parent)->left = inserted;
    else fields(parent)->right = inserted;
    fields(inserted)->color = 1;
    rebalance_after_insert(sentinel, inserted);
    fields(fields(sentinel)->left)->color = 0;
    auto& count = static_cast<volatile Tree*>(tree)->count;
    count = count + 1u;
    return publish(home[0], inserted);
}

// Server 00519620..0051970C. Compute the successor before unlinking the node.
void* __fastcall erase_physical_tree_node_00519620(void* object, void*, void**, void*) {
    auto* const home = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* tree = static_cast<Tree*>(object);
    auto* sentinel = &tree->sentinel;
    auto& count = static_cast<volatile Tree*>(tree)->count;
    if (!count) return publish(home[0], sentinel);

    auto* node = static_cast<Links*>(home[1]);
    auto* successor = fields(node)->right;
    if (successor) {
        // 004712B0: minimum of the right subtree.
        while (auto* left = fields(successor)->left) successor = left;
    } else {
        successor = fields(node)->parent;
        auto* child = node;
        while (child == fields(successor)->right) {
            child = successor;
            successor = fields(successor)->parent;
        }
    }

    count = count - 1u;
    // 005CF914 [006E8624] -> RTS ?Remove@RBNodeBase@@QAEXPAV1@@Z (10012AF0).
    sentinel->remove_10012af0(node);
    fields(node)->left = nullptr;
    fields(node)->right = nullptr;
    fields(node)->parent = nullptr;

    auto& guard = *static_cast<volatile std::uint8_t*>(image_cell(pool_guard_address));
    auto* pool = tree_pool();
    const auto first = guard;
    if (!(first & 1u)) {
        guard = first | 1u;
        construct_tree_pool_00519710(pool, nullptr, cell_base(), node_stride);
        register_exit_006c4a50(finish_physical_tree_pool_00519820);
        const auto second = guard;
        if (!(second & 1u)) {
            pool->base = cell_base();
            guard = second | 1u;
            pool->bytes = pool_bytes;
            pool->stride = node_stride;
            rebuild_tree_pool_00519760(pool);
            register_exit_006c4a50(finish_physical_tree_pool_00519820);
        }
    }
    fields(node)->color = pool->head;
    void* const output = home[0];
    pool->head = nr::platform::ptr_to_u32(node);
    return publish(output, successor);
}

// Server 005795C0..005796C8. Bank exit uses a separate guard on the same pool.
void __fastcall destroy_physical_model_bank_tree_005795c0(void* object, void*, void* selected) {
    auto* node = static_cast<Links*>(selected);
    if (!node) return;
    if (auto* left = fields(node)->left)
        destroy_physical_model_bank_tree_005795c0(object, nullptr, left);
    auto* right = fields(node)->right;
    fields(node)->left = nullptr;
    if (right) destroy_physical_model_bank_tree_005795c0(object, nullptr, right);
    fields(node)->right = nullptr;

    auto& guard = *static_cast<volatile std::uint8_t*>(image_cell(bank_exit_guard_address));
    auto* pool = tree_pool();
    const auto first = guard;
    if (!(first & 1u)) {
        pool->base = cell_base();
        guard = first | 1u;
        pool->bytes = pool_bytes;
        pool->stride = node_stride;
        rebuild_tree_pool_00519760(pool);
        register_exit_006c4a50(finish_physical_tree_pool_00519820);
        const auto second = guard;
        if (!(second & 1u)) {
            guard = second | 1u;
            const Word base = cell_base();
            pool->base = base;
            pool->bytes = pool_bytes;
            pool->stride = node_stride;
            link_fixed_pool(*pool, base);
            register_exit_006c4a50(finish_physical_tree_pool_00519820);
        }
    }
    fields(node)->color = pool->head;
    pool->head = nr::platform::ptr_to_u32(node);
    auto& count = static_cast<volatile Tree*>(object)->count;
    count = count - 1u;
}
} // namespace nr2003::server

#pragma runtime_checks("", restore)
