#include "../platform/msvc_alias.h"
#include "ogl_resource_hierarchy.h"

#include <cstring>
#include <new>

namespace nr::graphics {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

struct StripBounds {
    OglPoolInitialState state;
    Byte padding[3];
};

struct StripBranch {
    void** table;
    StripBounds bounds[2];
    Byte is_leaf[2];
    Byte padding[2];
    void* children[2];
};
NR_ASSERT_LAYOUT_32((sizeof(StripBounds) == 0x1c && sizeof(StripBranch) == 0x48), "");
NR_ASSERT_LAYOUT_32((offsetof(StripBranch, bounds) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(StripBranch, is_leaf) == 0x3c && offsetof(StripBranch, children) == 0x40), "");

struct StripIndexFamily {
    std::size_t chain_offset;
    std::size_t root_offset;
    void** table;
};

constexpr StripIndexFamily first_strip_index{0x2bee1, 0x2bfaa, ogl_scene_partition_table_100673a8 + 3};
constexpr StripIndexFamily second_strip_index{0x2bee5, 0x2bfae, ogl_scene_partition_table_100673a8 + 4};

void* allocate_bytes(Word size, Word seed = 0) {
    auto* storage = reinterpret_cast<void*>(static_cast<std::uintptr_t>(seed));
    return ogl_mem_allocate_10057d0e(&storage, size) != 0 ? storage : nullptr;
}

// 10056250 and 100564D0 initialize the same fields and install different tables.
StripBranch* construct_branch(void* storage, void** table, bool root) {
    if (!storage) return nullptr;
    auto* branch = ::new (storage) StripBranch;
    branch->bounds[0].state = {};
    if (root) initialize_ogl_pool_state_10015920(&branch->bounds[1].state);
    else branch->bounds[1].state = {};
    branch->is_leaf[0] = 1;
    branch->is_leaf[1] = 1;
    branch->table = table;
    branch->children[0] = nullptr;
    branch->children[1] = nullptr;
    return branch;
}

void set_leaf(StripBranch& branch, std::size_t side, void* piece, const void* bounds) {
    branch.is_leaf[side] = 1;
    std::memcpy(&branch.bounds[side], bounds, sizeof(StripBounds));
    branch.children[side] = piece;
}

// 100562A0 and 10056520 split contiguous ranges in chain order. Only branches own children.
// The root inlines this split and calls 10001000 for each immediate branch.
template<bool Root>
bool split_pieces(StripBranch& branch, Word count, void* const* pieces,
                  const void* const* bounds, void** table) {
    const auto left_count = count >> 1;
    branch.bounds[0].state.flag = 0;
    branch.bounds[1].state.flag = 0;
    for (std::size_t side = 0; side != 2; ++side) {
        if (side == 1 && count == 1) {
            branch.children[1] = nullptr;
            branch.is_leaf[1] = 1;
            return true;
        }
        const auto start = side == 0 ? 0 : left_count;
        const auto child_count = side == 0 ? left_count : count - left_count;
        if (child_count < 2) {
            set_leaf(branch, side, pieces[start], bounds[start]);
            continue;
        }

        branch.is_leaf[side] = 0;
        // 10001000 seeds its allocator cell with the size. The recursive right
        // allocation uses the original count word as its output cell.
        const auto seed = Root ? static_cast<Word>(sizeof(StripBranch)) : (side == 0 ? 0 : count);
        auto* child = construct_branch(allocate_bytes(sizeof(StripBranch), seed), table, false);
        branch.children[side] = child;
        if (!child || !split_pieces<false>(*child, child_count, pieces + start, bounds + start, table))
            return false;

        merge_ogl_resource_bounds_100218b0(&branch.bounds[side], nullptr, &child->bounds[0]);
        merge_ogl_resource_bounds_100218b0(&branch.bounds[side], nullptr, &child->bounds[1]);
    }
    return true;
}

void delete_published_root(void* scene, std::size_t offset) {
    if (auto* root = ogl_module_field<void*>(scene, offset)) hierarchy_detail::delete_child(root);
}

Word rebuild_index(void* scene, const StripIndexFamily& family) {
    delete_published_root(scene, family.root_offset);
    auto* piece = ogl_module_field<void*>(scene, family.chain_offset);
    ogl_module_store<void*>(scene, family.root_offset, nullptr);

    Word count = 0;
    for (; piece; piece = ogl_module_field<void*>(piece, 0x30)) ++count;
    if (static_cast<std::int32_t>(count) <= 0) return 1;

    auto* root = construct_branch(allocate_bytes(sizeof(StripBranch)), family.table, true);
    ogl_module_store(scene, family.root_offset, root);
    if (!root) return 0;

    // Stock attempts both allocations before it tests either result.
    const Word array_size = count * sizeof(void*);
    auto** pieces = static_cast<void**>(allocate_bytes(array_size));
    auto** bounds = static_cast<const void**>(allocate_bytes(array_size));
    bool built = false;
    if (pieces && bounds) {
        piece = ogl_module_field<void*>(scene, family.chain_offset);
        for (Word i = 0; i < count; ++i) {
            pieces[i] = piece;
            bounds[i] = static_cast<const Byte*>(piece) + 4;
            piece = ogl_module_field<void*>(piece, 0x30);
        }
        root = ogl_module_field<StripBranch*>(scene, family.root_offset);
        built = split_pieces<true>(*root, count, pieces, bounds, family.table);
    }

    if (pieces) ogl_mem_free_10057d08(pieces);
    if (bounds) ogl_mem_free_10057d08(bounds);
    if (built) return 1;

    delete_published_root(scene, family.root_offset);
    ogl_module_store<void*>(scene, family.root_offset, nullptr);
    return 0;
}
} // namespace

// rend_ogl.dll 10053990..10053CAC.
std::uint32_t __fastcall rebuild_ogl_track_strip_index_10053990(void* scene) {
    return rebuild_index(scene, first_strip_index);
}

// rend_ogl.dll 10053CB0..10053FCC.
std::uint32_t __fastcall rebuild_ogl_track_strip_index_10053cb0(void* scene) {
    return rebuild_index(scene, second_strip_index);
}
} // namespace nr::graphics
