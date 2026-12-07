#include "../platform/msvc_alias.h"
#include "ogl_depth_atlas.h"
#include "ogl_texture_interface.h"
#include "ogl_white_resource.h"

namespace nr::graphics {
namespace {
using Byte = std::uint8_t;
using SceneWord = std::uint32_t;
using Address = std::uintptr_t;

constexpr unsigned primary_tree = 0x2bf01;
constexpr unsigned secondary_tree = 0x2bf15;
constexpr unsigned node_color = 0;
constexpr unsigned node_parent = 4;
constexpr unsigned node_left = 8;
constexpr unsigned node_right = 12;
constexpr unsigned node_key = 16;
constexpr SceneWord red = 1;
constexpr SceneWord black = 0;
constexpr SceneWord record_size = 0x14;
constexpr SceneWord pool_size = 0x5000;

struct PoolHeader {
    volatile Address head;
    volatile Address base;
    volatile SceneWord bytes;
    volatile SceneWord stride;
};

struct alignas(16) RecordPool {
    Byte records[pool_size];
    PoolHeader header;
};
NR_ASSERT_LAYOUT_32((offsetof(RecordPool, header) == pool_size && sizeof(PoolHeader) == 16), "");

RecordPool record_pool_1017ad40;
volatile Byte record_pool_guard_1017ad2e;

Byte* at(void* object, unsigned offset) { return static_cast<Byte*>(object) + offset; }
void* sentinel(void* tree) { return at(tree, 4); }
void* root(void* tree) { return ogl_frame_field<void*>(tree, 12); }

volatile Address& free_link(Address node) {
    return ogl_frame_field<Address>(reinterpret_cast<void*>(node), 0);
}

enum class PoolLink { Getter, Construct, Rebuild };

template<PoolLink Link>
void link_pool(PoolHeader& header, Address base, Address end, SceneWord stride) {
    auto node = base;
    while (node < end) {
        free_link(node) = node + stride;
        if constexpr (Link == PoolLink::Getter) stride = header.stride;
        node += stride;
    }
    if constexpr (Link == PoolLink::Rebuild) stride = header.stride;
    if constexpr (Link != PoolLink::Getter) header.head = base;
    free_link(node - stride) = 0;
    if constexpr (Link == PoolLink::Getter) header.head = header.base;
}

Byte* __cdecl get_record_pool_100578f0() {
    auto* const records = record_pool_1017ad40.records;
    const auto observed = record_pool_guard_1017ad2e;
    if (!(observed & 1u)) {
        record_pool_guard_1017ad2e = observed | 1u;
        auto& header = record_pool_1017ad40.header;
        const auto base = reinterpret_cast<Address>(records);
        header.base = base;
        header.bytes = pool_size;
        header.stride = record_size;
        link_pool<PoolLink::Getter>(header, base, base + pool_size, record_size);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    return records;
}

// 10057CC0 publishes the head before it terminates the free list.
void construct_pool_10057cc0(PoolHeader& header, Address base, SceneWord stride) {
    const auto bytes = stride << 10;
    header.bytes = bytes;
    header.base = base;
    header.stride = stride;
    link_pool<PoolLink::Construct>(header, base, base + bytes, stride);
}

void rebuild_pool_1000d230(PoolHeader& header) {
    const auto base = header.base;
    const auto end = base + header.bytes;
    link_pool<PoolLink::Rebuild>(header, base, end, header.stride);
}

void rebuild_pool_for_release(Byte observed) {
    auto& header = record_pool_1017ad40.header;
    header.base = reinterpret_cast<Address>(record_pool_1017ad40.records);
    record_pool_guard_1017ad2e = observed | 1u;
    header.bytes = pool_size;
    header.stride = record_size;
    rebuild_pool_1000d230(header);
    register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
}

void recycle_node(void* node, volatile Address& head) {
    const auto address = reinterpret_cast<Address>(node);
    free_link(address) = head;
    head = address;
}

void* take_record_node() {
    auto* const pool = get_record_pool_100578f0();
    return take_ogl_scene_tree_node_1000d0e0(pool + pool_size, nullptr, record_size, 1,
                                            ogl_node_label_1006a434);
}

void* __fastcall initialize_record_node_100571d0(void* node, void*, const SceneWord* key) {
    ogl_frame_field<SceneWord>(node, node_color) = black;
    ogl_frame_field<void*>(node, node_parent) = nullptr;
    ogl_frame_field<void*>(node, node_left) = nullptr;
    ogl_frame_field<void*>(node, node_right) = nullptr;
    ogl_frame_field<SceneWord>(node, node_key) = *key;
    return node;
}

// 10055290 rotates left. 100552D0 rotates right.
template<bool Left>
void rotate(void* node) {
    constexpr auto toward = Left ? node_right : node_left;
    constexpr auto away = Left ? node_left : node_right;
    auto* const pivot = ogl_frame_field<void*>(node, toward);
    ogl_frame_field<void*>(node, toward) = ogl_frame_field<void*>(pivot, away);
    if (auto* moved = ogl_frame_field<void*>(pivot, away))
        ogl_frame_field<void*>(moved, node_parent) = node;
    ogl_frame_field<void*>(pivot, node_parent) = ogl_frame_field<void*>(node, node_parent);
    auto* const parent = ogl_frame_field<void*>(node, node_parent);
    const auto link = node == ogl_frame_field<void*>(parent, node_left) ? node_left : node_right;
    ogl_frame_field<void*>(parent, link) = pivot;
    ogl_frame_field<void*>(pivot, away) = node;
    ogl_frame_field<void*>(node, node_parent) = pivot;
}

void repair_insertion(void* end, void* node) {
    for (;;) {
        auto* parent = ogl_frame_field<void*>(node, node_parent);
        if (parent == end || ogl_frame_field<SceneWord>(parent, node_color) != red) return;
        auto* const grandparent = ogl_frame_field<void*>(parent, node_parent);
        const bool left = parent == ogl_frame_field<void*>(grandparent, node_left);
        const auto inner = left ? node_right : node_left;
        auto* const uncle = ogl_frame_field<void*>(grandparent, inner);
        if (uncle && ogl_frame_field<SceneWord>(uncle, node_color) == red) {
            ogl_frame_field<SceneWord>(parent, node_color) = black;
            ogl_frame_field<SceneWord>(uncle, node_color) = black;
            node = grandparent;
            ogl_frame_field<SceneWord>(node, node_color) = red;
            continue;
        }
        if (node == ogl_frame_field<void*>(parent, inner)) {
            node = parent;
            if (left) rotate<true>(node);
            else rotate<false>(node);
            parent = ogl_frame_field<void*>(node, node_parent);
        }
        ogl_frame_field<SceneWord>(parent, node_color) = black;
        auto* const ancestor = ogl_frame_field<void*>(parent, node_parent);
        ogl_frame_field<SceneWord>(ancestor, node_color) = red;
        if (left) rotate<false>(ancestor);
        else rotate<true>(ancestor);
    }
}

void link_node(void* tree, void* node, SceneWord key, void* first) {
    auto* const end = sentinel(tree);
    auto* parent = end;
    auto link = node_left;
    for (auto* next = first; next; next = ogl_frame_field<void*>(parent, link)) {
        parent = next;
        link = key < ogl_frame_field<SceneWord>(parent, node_key) ? node_left : node_right;
    }
    ogl_frame_field<void*>(node, node_parent) = parent;
    ogl_frame_field<void*>(parent, link) = node;
    ogl_frame_field<SceneWord>(node, node_color) = red;
    repair_insertion(end, node);
}

void** __fastcall insert_secondary_record_10055740(void* tree, void*, void** output,
                                                   const SceneWord* key_home) {
    auto* const node = take_record_node();
    if (!node) {
        *output = sentinel(tree);
        return output;
    }
    initialize_ogl_texture_node_10006410(node);
    const auto key = *key_home;
    auto* const first = root(tree);
    ogl_frame_field<SceneWord>(node, node_key) = key;
    link_node(tree, node, key, first);
    const auto count = ogl_frame_field<SceneWord>(tree, 0);
    auto* const new_root = root(tree);
    ogl_frame_field<SceneWord>(tree, 0) = count + 1u;
    *output = node;
    ogl_frame_field<SceneWord>(new_root, node_color) = black;
    return output;
}

void unlink_node(void* tree, void* node, SceneWord count) {
    ogl_frame_field<SceneWord>(tree, 0) = count - 1u;
    remove_ogl_node_10057dce(sentinel(tree), nullptr, node);
}

void clear_node_links(void* node) {
    ogl_frame_field<void*>(node, node_left) = nullptr;
    ogl_frame_field<void*>(node, node_right) = nullptr;
    ogl_frame_field<void*>(node, node_parent) = nullptr;
}

void** __fastcall erase_rollback_record_10055960(void* tree, void*, void** output, void* node) {
    const auto count = ogl_frame_field<SceneWord>(tree, 0);
    if (!count) {
        *output = sentinel(tree);
        return output;
    }
    void* next;
    if (auto* right = ogl_frame_field<void*>(node, node_right)) {
        next = leftmost_ogl_node_10011cc0(right);
    } else {
        next = ogl_frame_field<void*>(node, node_parent);
        auto* current = node;
        while (current == ogl_frame_field<void*>(next, node_right)) {
            current = next;
            next = ogl_frame_field<void*>(next, node_parent);
        }
    }
    unlink_node(tree, node, count);
    auto observed = record_pool_guard_1017ad2e;
    clear_node_links(node);
    if (!(observed & 1u)) {
        record_pool_guard_1017ad2e = observed | 1u;
        construct_pool_10057cc0(record_pool_1017ad40.header,
                                reinterpret_cast<Address>(record_pool_1017ad40.records), record_size);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        observed = record_pool_guard_1017ad2e;
        if (!(observed & 1u)) rebuild_pool_for_release(observed);
    }
    recycle_node(node, record_pool_1017ad40.header.head);
    *output = next;
    return output;
}

void* find_record(void* tree, SceneWord key) {
    void* candidate = nullptr;
    auto* node = root(tree);
    while (node) {
        if (ogl_frame_field<SceneWord>(node, node_key) < key) {
            node = ogl_frame_field<void*>(node, node_right);
        } else {
            candidate = node;
            node = ogl_frame_field<void*>(node, node_left);
        }
    }
    if (candidate && key >= ogl_frame_field<SceneWord>(candidate, node_key)) return candidate;
    return sentinel(tree);
}

void erase_record(void* tree, void* node) {
    const auto count = ogl_frame_field<SceneWord>(tree, 0);
    if (!count) return;
    unlink_node(tree, node, count);
    clear_node_links(node);
    get_record_pool_100578f0();
    auto* const pool = get_record_pool_100578f0();
    recycle_node(node, ogl_frame_field<Address>(pool, pool_size));
}

bool belongs_to_secondary_tree(void* record) {
    auto* const descriptor = ogl_frame_field<void*>(record, 0x474);
    return (ogl_frame_field<SceneWord>(descriptor, 0x0c) & 0x20u) != 0;
}
} // namespace

SceneWord __fastcall insert_ogl_scene_resource_record_10054040(void* scene, void*, void* record) {
    auto* const primary = at(scene, primary_tree);
    const auto key = reinterpret_cast<SceneWord>(record);
    auto* node = take_record_node();
    if (node) {
        node = initialize_record_node_100571d0(node, nullptr, &key);
        link_node(primary, node, key, root(primary));
        ogl_frame_field<SceneWord>(root(primary), node_color) = black;
        auto& count = ogl_frame_field<SceneWord>(primary, 0);
        count = count + 1u;
    } else {
        end_ogl_texture_cache_10006140(primary, nullptr, &node);
    }
    if (node == sentinel(primary)) return 0;
    if (!belongs_to_secondary_tree(record)) return 1;

    auto* const secondary = at(scene, secondary_tree);
    void* output;
    if (*insert_secondary_record_10055740(secondary, nullptr, &output, &key) != sentinel(secondary))
        return 1;
    erase_rollback_record_10055960(primary, nullptr, &output, node);
    return 0;
}

SceneWord __fastcall remove_ogl_scene_resource_record_10054230(void* scene, void*, SceneWord key) {
    auto* const primary = at(scene, primary_tree);
    auto* const node = find_record(primary, key);
    if (node == sentinel(primary)) return 0;
    erase_record(primary, node);
    if (!belongs_to_secondary_tree(reinterpret_cast<void*>(key))) return 1;

    auto* const secondary = at(scene, secondary_tree);
    auto* const secondary_node = find_record(secondary, key);
    if (secondary_node == sentinel(secondary)) return 0;
    erase_record(secondary, secondary_node);
    return 1;
}

void __fastcall clear_ogl_scene_record_branch_10057ad0(void* tree, void*, void* node) {
    if (!node) return;
    if (auto* left = ogl_frame_field<void*>(node, node_left))
        clear_ogl_scene_record_branch_10057ad0(tree, nullptr, left);
    auto* const right = ogl_frame_field<void*>(node, node_right);
    ogl_frame_field<void*>(node, node_left) = nullptr;
    if (right) clear_ogl_scene_record_branch_10057ad0(tree, nullptr, right);
    const auto observed = record_pool_guard_1017ad2e;
    ogl_frame_field<void*>(node, node_right) = nullptr;
    if (!(observed & 1u)) {
        rebuild_pool_for_release(observed);
        get_record_pool_100578f0();
    }
    recycle_node(node, record_pool_1017ad40.header.head);
    auto& count = ogl_frame_field<SceneWord>(tree, 0);
    count = count - 1u;
}
} // namespace nr::graphics
