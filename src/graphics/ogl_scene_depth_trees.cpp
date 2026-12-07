#include "../platform/msvc_alias.h"
#include "ogl_depth_atlas.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_texture_interface.h"
#include "ogl_white_resource.h"

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Address = std::uintptr_t;

struct PoolHeader {
    volatile Address head;
    volatile Address base;
    volatile Word bytes;
    volatile Word stride;
};

struct alignas(16) NodePool {
    Byte records[0x5000];
    PoolHeader header;
};
NR_ASSERT_LAYOUT_32((offsetof(NodePool, header) == 0x5000 && sizeof(PoolHeader) == 16), "");
NR_ASSERT_X87_80();

NodePool light_pool_1017fd80;
NodePool object_pool_10184da0;
NodePool region_pool_10189dc0;
volatile Byte light_guard_1017fd7d;
volatile Byte object_guard_10184d90;
volatile Byte region_guard_10189db0;

volatile Address& free_link(Address node) {
    return ogl_frame_field<Address>(reinterpret_cast<void*>(node), 0);
}

// 1000D230 publishes the head before the last record is cleared.
template<bool Rebuild>
void link_pool(PoolHeader& header, Address base, Address end) {
    auto node = base;
    auto stride = header.stride;
    while (node < end) {
        free_link(node) = node + stride;
        stride = header.stride;
        node += stride;
    }
    if constexpr (Rebuild) header.head = base;
    free_link(node - stride) = 0;
    if constexpr (!Rebuild) header.head = header.base;
}

void finish_pool(NodePool& pool, Address base) {
    pool.header.bytes = sizeof(pool.records);
    pool.header.stride = 0x14;
    link_pool<false>(pool.header, base, base + sizeof(pool.records));
    register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
}

void* get_pool(NodePool& pool, volatile Byte& guard) {
    const auto base = reinterpret_cast<Address>(pool.records);
    const auto observed = guard;
    if (!(observed & 1u)) {
        guard = observed | 1u;
        pool.header.base = base;
        finish_pool(pool, base);
    }
    return pool.records;
}

// 10055290 and 100552D0, including the sentinel's left link.
template<bool Left>
void* rotate(void* node) {
    constexpr unsigned toward = Left ? 12 : 8;
    constexpr unsigned away = Left ? 8 : 12;
    auto* const pivot = ogl_frame_field<void*>(node, toward);
    ogl_frame_field<void*>(node, toward) = ogl_frame_field<void*>(pivot, away);
    if (auto* moved = ogl_frame_field<void*>(pivot, away)) ogl_frame_field<void*>(moved, 4) = node;
    ogl_frame_field<void*>(pivot, 4) = ogl_frame_field<void*>(node, 4);
    auto* const parent = ogl_frame_field<void*>(node, 4);
    const auto branch = node == ogl_frame_field<void*>(parent, 8) ? 8u : 12u;
    ogl_frame_field<void*>(parent, branch) = pivot;
    ogl_frame_field<void*>(pivot, away) = node;
    ogl_frame_field<void*>(node, 4) = pivot;
    return pivot;
}

void repair_insertion(void* sentinel, void* node) {
    for (;;) {
        auto* parent = ogl_frame_field<void*>(node, 4);
        if (parent == sentinel || ogl_frame_field<Word>(parent, 0) != 1) return;
        auto* const grandparent = ogl_frame_field<void*>(parent, 4);
        const bool left = parent == ogl_frame_field<void*>(grandparent, 8);
        auto* const uncle = ogl_frame_field<void*>(grandparent, left ? 12 : 8);
        if (uncle && ogl_frame_field<Word>(uncle, 0) == 1) {
            ogl_frame_field<Word>(parent, 0) = 0;
            ogl_frame_field<Word>(uncle, 0) = 0;
            node = grandparent;
            ogl_frame_field<Word>(node, 0) = 1;
            continue;
        }
        if (node == ogl_frame_field<void*>(parent, left ? 12 : 8)) {
            node = parent;
            if (left) rotate<true>(parent);
            else rotate<false>(parent);
            parent = ogl_frame_field<void*>(node, 4);
        }
        ogl_frame_field<Word>(parent, 0) = 0;
        auto* const ancestor = ogl_frame_field<void*>(parent, 4);
        ogl_frame_field<Word>(ancestor, 0) = 1;
        if (left) rotate<false>(ancestor);
        else rotate<true>(ancestor);
    }
}

long double load_float(const void* record, unsigned offset) {
    return ogl_frame_field<float>(const_cast<void*>(record), offset);
}

long double delta(const void* location, const void* origin, unsigned offset) {
    const auto value = load_float(location, offset);
    return value - load_float(origin, offset);
}

using ViewVector = const void* (__thiscall*)(void*);

float camera_depth(void* view, const void* location) {
    const auto get_origin = ogl_frame_field<ViewVector>(ogl_frame_field<void*>(view, 0), 0x18);
    const auto* origin = get_origin(view);
    const auto wide_x = delta(location, origin, 0);
    view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    auto* const table = ogl_frame_field<void*>(view, 0);
    const auto x = static_cast<float>(wide_x);
    const auto y = static_cast<float>(delta(location, origin, 4));
    const auto z = static_cast<float>(delta(location, origin, 8));
    const auto* basis = ogl_frame_field<ViewVector>(table, 0x10)(view);
    const auto z_product = z * load_float(basis, 0x18);
    const auto y_product = y * load_float(basis, 0x0c);
    const auto partial = z_product + y_product;
    return static_cast<float>(partial + x * load_float(basis, 0));
}

std::uint16_t compare_depth(long double key, void* entry, unsigned offset) {
    const auto* field = reinterpret_cast<const volatile float*>(static_cast<Byte*>(entry) + offset);
    const long double rhs = static_cast<long double>(*field);
    if (key > rhs) return 0x0000u;
    if (key < rhs) return 0x0100u;
    if (key == rhs) return 0x4000u;
    return 0x4500u;
}

template<unsigned KeyOffset, bool FrameLight = false, bool FrameRegion = false>
void insert_depth(void* tree, PoolHeader& pool, void* object) {
    auto* node = take_ogl_scene_tree_node_1000d0e0(&pool, nullptr, 0x14, 1, ogl_node_label_1006a434);
    if (!node) {
        if constexpr (FrameLight || FrameRegion) {
            void* end;
            end_ogl_texture_cache_10006140(tree, nullptr, &end);
        }
        return;
    }
    initialize_ogl_texture_node_10006410(node);
    if constexpr (FrameRegion) object = ogl_frame_field<void*>(object, 8);
    ogl_frame_field<void*>(node, 0x10) = object;
    auto* const sentinel = static_cast<Byte*>(tree) + 4;
    void* parent = sentinel;
    auto* next = ogl_frame_field<void*>(tree, 12);
    unsigned branch = 8;
    if (next) {
        const auto key = FrameLight ? 0.0L : load_float(object, KeyOffset);
        do {
            parent = next;
            auto* const entry = ogl_frame_field<void*>(parent, 16);
            const auto value = FrameLight ? load_float(object, KeyOffset) : key;
            branch = (compare_depth(value, entry, KeyOffset) & 0x500u) == 0x100u ? 8u : 12u;
            next = ogl_frame_field<void*>(parent, branch);
        } while (next);
    }
    ogl_frame_field<void*>(node, 4) = parent;
    ogl_frame_field<void*>(parent, branch) = node;
    ogl_frame_field<Word>(node, 0) = 1;
    repair_insertion(sentinel, node);
    auto* const root = ogl_frame_field<void*>(tree, 12);
    if constexpr (FrameRegion) {
        ogl_frame_field<Word>(root, 0) = 0;
        ogl_frame_field<Word>(tree, 0) = ogl_frame_field<Word>(tree, 0) + 1;
    } else {
        const auto count = ogl_frame_field<Word>(tree, 0) + 1;
        ogl_frame_field<Word>(root, 0) = 0;
        ogl_frame_field<Word>(tree, 0) = count;
    }
}

using Submit = void (__fastcall*)(void*, void*, void*);

template<Submit submit>
void submit_branches(void* node, void* tree) {
    Byte saved = 0;
    auto* const bytes = static_cast<Byte*>(node);
    auto* manager = ogl_frame_field<void*>(&ogl_frustum_plane_manager_1017a914, 0);
    for (unsigned child = 0; child != 2; ++child) {
        if (track_ogl_atlas_bounds_1004b7c0(manager, nullptr, bytes + 4 + 0x1c * child, &saved)) {
            const auto leaf = ogl_frame_field<Byte>(node, 0x3c + child);
            auto* const target = ogl_frame_field<void*>(node, 0x40 + 4 * child);
            if (!leaf) submit_branches<submit>(target, tree);
            else if (target) submit(tree, nullptr, target);
        }
        manager = ogl_frame_field<void*>(&ogl_frustum_plane_manager_1017a914, 0);
        ogl_frame_field<Byte>(manager, 0x186a) = saved;
    }
}

void release_branch(void* tree, void* node, NodePool& pool, volatile Byte& guard) {
    if (!node) return;
    if (auto* left = ogl_frame_field<void*>(node, 8)) release_branch(tree, left, pool, guard);
    auto* const right = ogl_frame_field<void*>(node, 12);
    ogl_frame_field<void*>(node, 8) = nullptr;
    if (right) release_branch(tree, right, pool, guard);
    auto observed = guard;
    ogl_frame_field<void*>(node, 12) = nullptr;
    if (!(observed & 1u)) {
        const auto base = reinterpret_cast<Address>(pool.records);
        pool.header.base = base;
        guard = observed | 1u;
        pool.header.bytes = sizeof(pool.records);
        pool.header.stride = 0x14;
        link_pool<true>(pool.header, base, base + pool.header.bytes);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        get_pool(pool, guard);
    }
    free_link(reinterpret_cast<Address>(node)) = pool.header.head;
    pool.header.head = reinterpret_cast<Address>(node);
    ogl_frame_field<Word>(tree, 0) = ogl_frame_field<Word>(tree, 0) - 1;
}

template<bool Object, bool SceneTeardown = false>
void clear_frame_tree(void* tree, NodePool& pool, volatile Byte& guard) {
    if (auto* root = ogl_frame_field<void*>(tree, 12)) {
        if (auto* left = ogl_frame_field<void*>(root, 8)) release_branch(tree, left, pool, guard);
        auto* const right = ogl_frame_field<void*>(root, 12);
        ogl_frame_field<void*>(root, 8) = nullptr;
        if (right) release_branch(tree, right, pool, guard);
        if constexpr (SceneTeardown) {
            // These two standalone bodies read the guard before clearing the right link.
            const auto observed = guard;
            ogl_frame_field<void*>(root, 12) = nullptr;
            if (!(observed & 1u)) {
                const auto base = reinterpret_cast<Address>(pool.records);
                guard = observed | 1u;
                pool.header.base = base;
                finish_pool(pool, base);
                const auto after_callback = guard;
                if (!(after_callback & 1u)) {
                    guard = after_callback | 1u;
                    pool.header.bytes = sizeof(pool.records);
                    pool.header.base = base;
                    pool.header.stride = 0x14;
                    link_pool<true>(pool.header, base, base + sizeof(pool.records));
                    register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
                }
            }
        } else {
            ogl_frame_field<void*>(root, 12) = nullptr;
            get_pool(pool, guard);
            const auto observed = guard;
            if (!(observed & 1u)) {
                const auto base = reinterpret_cast<Address>(pool.records);
                guard = observed | 1u;
                pool.header.base = base;
                finish_pool(pool, base);
            }
        }
        const auto address = reinterpret_cast<Address>(root);
        if constexpr (Object) {
            const auto head = pool.header.head;
            pool.header.head = address;
            free_link(address) = head;
            ogl_frame_field<Word>(tree, 0) = ogl_frame_field<Word>(tree, 0) - 1;
        } else if constexpr (SceneTeardown) {
            free_link(address) = pool.header.head;
            pool.header.head = address;
            ogl_frame_field<Word>(tree, 0) = ogl_frame_field<Word>(tree, 0) - 1;
        } else {
            const auto count = ogl_frame_field<Word>(tree, 0) - 1;
            free_link(address) = pool.header.head;
            pool.header.head = address;
            ogl_frame_field<Word>(tree, 0) = count;
        }
    }
    ogl_frame_field<void*>(tree, 12) = nullptr;
}
} // namespace

void* __cdecl get_ogl_light_depth_pool_10057990() {
    return get_pool(light_pool_1017fd80, light_guard_1017fd7d);
}

// The size, count and label are unused; the descriptor holds the free list.
void* __fastcall take_ogl_scene_tree_node_1000d0e0(void* descriptor, void*, Word, Word, const char*) {
    auto& pool = *static_cast<PoolHeader*>(descriptor);
    const auto node = pool.head;
    if (node) pool.head = free_link(node);
    return reinterpret_cast<void*>(node);
}

// 10057810 supplies the tree sorted by the object's depth at +1B9.
void __fastcall sort_ogl_scene_object_10051660(void* tree, void*, void* object) {
    auto* view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    ogl_frame_field<float>(object, 0x1b9) = camera_depth(view, static_cast<Byte*>(object) + 0x1ad);
    get_pool(object_pool_10184da0, object_guard_10184d90);
    insert_depth<0x1b9>(tree, object_pool_10184da0.header, object);
}

// 10057880 supplies the tree sorted by the region's depth at +48.
void __fastcall sort_ogl_scene_region_10051870(void* tree, void*, void* object) {
    auto* view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    auto* transform = ogl_frame_field<Byte*>(object, 0x30);
    ogl_frame_field<float>(object, 0x48) = camera_depth(view, transform + 0x44);
    get_pool(region_pool_10189dc0, region_guard_10189db0);
    insert_depth<0x48>(tree, region_pool_10189dc0.header, object);
}

void __fastcall submit_ogl_scene_region_branches_100574f0(void* node, void*, void* tree) {
    submit_branches<sort_ogl_scene_region_10051870>(node, tree);
}

void __fastcall submit_ogl_scene_object_branches_100575c0(void* node, void*, void* tree) {
    submit_branches<sort_ogl_scene_object_10051660>(node, tree);
}

void __fastcall clear_ogl_light_depth_branch_10057200(void* tree, void*, void* node) {
    release_branch(tree, node, light_pool_1017fd80, light_guard_1017fd7d);
}

void __fastcall clear_ogl_object_depth_tree_100555e0(void* tree) {
    clear_frame_tree<true, true>(tree, object_pool_10184da0, object_guard_10184d90);
}

void __fastcall clear_ogl_region_depth_tree_10055690(void* tree) {
    clear_frame_tree<false, true>(tree, region_pool_10189dc0, region_guard_10189db0);
}

void __fastcall clear_ogl_object_depth_branch_10056fb0(void* tree, void*, void* node) {
    release_branch(tree, node, object_pool_10184da0, object_guard_10184d90);
}

void insert_ogl_frame_instance(void* tree, void* instance) {
    get_ogl_light_depth_pool_10057990();
    insert_depth<0x44, true, false>(tree, light_pool_1017fd80.header, instance);
}

void insert_ogl_frame_region_list_entry(void* tree, void* entry) {
    get_pool(region_pool_10189dc0, region_guard_10189db0);
    insert_depth<0x48, false, true>(tree, region_pool_10189dc0.header, entry);
}

void remove_ogl_frame_current_instance(void* tree, void* current) {
    auto* node = ogl_frame_field<void*>(tree, 12);
    if (!node) return;
    void* candidate = nullptr;
    const auto key = load_float(current, 0x44);
    do {
        auto* const entry = ogl_frame_field<void*>(node, 16);
        if (compare_depth(key, entry, 0x44) & 0x4100u) {
            candidate = node;
            node = ogl_frame_field<void*>(node, 8);
        } else {
            node = ogl_frame_field<void*>(node, 12);
        }
    } while (node);
    if (!candidate) return;
    auto* const entry = ogl_frame_field<void*>(candidate, 16);
    if ((compare_depth(load_float(current, 0x44), entry, 0x44) & 0x500u) == 0x100u) return;
    if (!ogl_frame_field<Word>(tree, 0)) return;

    next_ogl_named_node_1002ddc0(candidate);
    ogl_frame_field<Word>(tree, 0) = ogl_frame_field<Word>(tree, 0) - 1;
    remove_ogl_node_10057dce(static_cast<Byte*>(tree) + 4, nullptr, candidate);
    ogl_frame_field<void*>(candidate, 8) = nullptr;
    ogl_frame_field<void*>(candidate, 12) = nullptr;
    ogl_frame_field<void*>(candidate, 4) = nullptr;
    get_ogl_light_depth_pool_10057990();
    get_ogl_light_depth_pool_10057990();
    const auto address = reinterpret_cast<Address>(candidate);
    free_link(address) = light_pool_1017fd80.header.head;
    light_pool_1017fd80.header.head = address;
}

void clear_ogl_frame_trees(void* instances, void* objects, void* regions) {
    clear_frame_tree<false>(instances, light_pool_1017fd80, light_guard_1017fd7d);
    clear_frame_tree<true>(objects, object_pool_10184da0, object_guard_10184d90);
    clear_frame_tree<false>(regions, region_pool_10189dc0, region_guard_10189db0);
}
}
