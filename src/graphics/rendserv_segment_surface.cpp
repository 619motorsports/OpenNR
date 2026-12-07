#include "../platform/msvc_alias.h"
#include "rendserv_control_services.h"
#include "../runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <new>

namespace nr::graphics {

extern "C" {
RendservRefCounted* __cdecl rendserv_compile_appearance_100150d0(void*);
void* __fastcall rendserv_segment_patch_construct_1001cf60(
    void*, void*, std::uint8_t, double, double, void*, void*, void*, void*, void*, double, double, bool);
void* __fastcall rendserv_segment_curved_patch_construct_1001ce90(
    void*, void*, double, double, std::uint8_t, double, double, void*, void*, void*, void*, void*, double, double, bool);
void* __fastcall rendserv_segment_pair_construct_1001e530(
    void*, void*, RendservRefCounted*, RendservRefCounted*, void*, void*, void*, void*, void*, void*);
void __cdecl rendserv_destroy_segment_pair_1001e780(void*);
void* __cdecl rendserv_init_segment_wall_1001fb80(void*, RendservRefCounted*, void*, void*);
void __cdecl rendserv_destroy_segment_wall_1001fbf0(void*);
void** __fastcall rendserv_segment_list_insert_10023690(void*, void*, void**, void* const*, void* const*);
void __fastcall rendserv_segment_list_clear_10023d70(void*, void*);
void* __fastcall rendserv_segment_tree_initialize_10023c00(void*, void*);
void** __fastcall rendserv_segment_tree_begin_10023780(void*, void*, void**);
void** __fastcall rendserv_segment_tree_insert_10023810(void*, void*, void**, const void*);
void __fastcall rendserv_segment_tree_free_branch_10023c40(void*, void*, void*);
void* __fastcall rendserv_segment_tree_next_10016ea0(void*, void*);
void* __fastcall rendserv_segment_tree_previous_10023150(void*, void*);
}

namespace {

struct ListLink {
    ListLink* previous;
    ListLink* next;
    union {
        void* payload;
        int count;
    };
};

struct List {
    ListLink sentinel;
    const void* allocator;
};

struct TreeNode {
    std::uint32_t color;
    TreeNode* parent;
    TreeNode* left;
    TreeNode* right;
};

struct Tree {
    int count;
    TreeNode sentinel;
};

#pragma pack(push, 4)
struct BankEntry {
    double end;
    void* descriptor;
};
#pragma pack(pop)

struct Surface {
    void* track;
    List banks[5];
    int section;
    int section_count;
    Tree tree;
    TreeNode* cursor;
    ListLink* previous_edge;
    ListLink* edge;
    int lane;
};

NR_ASSERT_LAYOUT_32((sizeof(List) == 0x10 && offsetof(ListLink, next) == 4 && offsetof(ListLink, payload) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(BankEntry) == 0xc && sizeof(Tree) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(Surface) == 0x80 && alignof(Surface) == 4 &&
              offsetof(Surface, banks) == 0x04 && offsetof(Surface, section) == 0x54 &&
              offsetof(Surface, tree) == 0x5c && offsetof(Surface, cursor) == 0x70 &&
              offsetof(Surface, previous_edge) == 0x74 && offsetof(Surface, lane) == 0x7c), "");

constexpr unsigned edges = 0;
constexpr unsigned opaque_walls = 1;
constexpr unsigned blended_walls = 2;
constexpr unsigned opaque_pairs = 3;
constexpr unsigned blended_pairs = 4;
constexpr int no_lane = 5;
constexpr std::size_t section_stride = 0x53a;
const std::byte list_allocator_tokens[3]{};

template<class T>
T load(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof(value));
    return value;
}

void* allocate(std::size_t bytes) {
    void* storage;
    return static_cast<int>(::_memAlloc(&storage, bytes)) != 0 ? storage : nullptr;
}

void* bank_descriptor(const TreeNode* node) {
    return load<void*>(node, 0x18);
}

void* descriptor_view(TreeNode* node, std::size_t offset) {
    using GetView = void* (__thiscall*)(void*);
    auto* descriptor = bank_descriptor(node);
    auto* table = load<const std::byte*>(descriptor, 0);
    return load<GetView>(table, offset)(descriptor);
}

TreeNode* step(TreeNode* node, bool forward) {
    return static_cast<TreeNode*>(forward ? rendserv_segment_tree_next_10016ea0(node, nullptr)
                                          : rendserv_segment_tree_previous_10023150(node, nullptr));
}

void* find_bank_view(Surface& ctx, bool forward) {
    auto* const end = &ctx.tree.sentinel;
    for (auto* node = ctx.cursor; node != end; node = step(node, forward)) {
        if (auto* view = descriptor_view(node, 0x18)) return view;
    }
    for (auto* node = ctx.cursor; node != end; node = step(node, !forward)) {
        if (auto* view = descriptor_view(node, 0x18)) return view;
    }
    return nullptr;
}

bool next_segment(Surface& ctx) {
    auto* const end = &ctx.tree.sentinel;
    if (ctx.cursor != end) ctx.cursor = step(ctx.cursor, true);
    while (ctx.cursor != end && descriptor_view(ctx.cursor, 0x18))
        ctx.cursor = step(ctx.cursor, true);
    return ctx.cursor != end;
}

const std::byte* section_at(const void* segment, int section) {
    return load<const std::byte*>(segment, 0x5d) + section_stride * section;
}

int next_lane(const void* section, int lane) {
    const int first = lane == no_lane ? 0 : lane + 1;
    for (int candidate = first; candidate < 3; ++candidate) {
        if (load<void*>(section, 4 * candidate)) return candidate;
    }
    return no_lane;
}

ListLink* insert(List& list, ListLink* before, void* payload) {
    void* node;
    void* position = before;
    rendserv_segment_list_insert_10023690(&list, nullptr, &node, &position, &payload);
    return node == &list.sentinel ? nullptr : static_cast<ListLink*>(node);
}

// 10021340 starts at the first present lane. 100217b0 advances across its far edge.
bool build_edge(Surface& ctx, const void* segment, const void* section, int lane, bool first,
                void* previous_end, void* next_end) {
    if (lane == no_lane) return false;
    const int adjacent = first ? lane : next_lane(section, lane);
    const int far_lane = adjacent == no_lane ? lane : adjacent;
    const bool positive = first ? lane == 2 : lane != 0;
    const bool project_height = first ? lane != 0 : lane != 2;
    const auto x_offset = static_cast<long double>(load<double>(segment, 0x25));
    const auto y_offset = static_cast<long double>(load<double>(segment, 0x2d));
    const double x = static_cast<long double>(load<float>(segment, 0x0c)) + (positive ? x_offset : -x_offset);
    const double y = static_cast<long double>(load<float>(segment, 0x10)) + (positive ? y_offset : -y_offset);
    const double left_height = project_height ? load<double>(segment, 0x15) : 0.0;
    const double right_height = project_height ? load<double>(segment, 0x1d) : 0.0;
    const bool rotate = (first && lane == 0) || !load<void*>(segment, 0x45);
    const auto flag = load<std::uint8_t>(segment, 0x14);
    auto* const near_uv = load<void*>(section, 0x14 + 4 * lane);
    auto* const far_uv = load<void*>(section, 0x14 + 4 * far_lane);

    const bool curved = ctx.section_count > 1;
    auto* storage = allocate(curved ? 0x1a8 : 0x1a0);
    if (!storage) return false;
    void* edge;
    if (curved) {
        const float start = static_cast<float>(load<double>(section, 0x28));
        const float end = ctx.section < ctx.section_count - 1
            ? static_cast<float>(load<double>(section, section_stride + 0x28)) : 1.0f;
        edge = rendserv_segment_curved_patch_construct_1001ce90(
            storage, nullptr, start, end, flag, x, y, ctx.track, near_uv, far_uv,
            previous_end, next_end, left_height, right_height, rotate);
    } else {
        edge = rendserv_segment_patch_construct_1001cf60(
            storage, nullptr, flag, x, y, ctx.track, near_uv, far_uv,
            previous_end, next_end, left_height, right_height, rotate);
    }
    auto& list = ctx.banks[edges];
    auto* const node = edge ? insert(list, list.sentinel.next, edge) : nullptr;
    if (!node) {
        ::_memFree(storage);
        return false;
    }
    if (first) ctx.lane = lane;
    else ctx.previous_edge = ctx.edge;
    ctx.edge = node;
    return true;
}

RendservRefCounted* compile_material(void* source) {
    auto* flags = static_cast<std::byte*>(source) + 0x88;
    auto value = load<std::uint32_t>(flags, 0) | 8U;
    std::memcpy(flags, &value, sizeof(value));
    auto* material = rendserv_compile_appearance_100150d0(source);
    value = load<std::uint32_t>(flags, 0) & ~8U;
    std::memcpy(flags, &value, sizeof(value));
    return material;
}

bool material_flag(const RendservRefCounted* material, std::uint32_t mask) {
    return material && (load<std::uint32_t>(material, 0xc) & mask) != 0;
}

bool build_wall(Surface& ctx, const void* section) {
    auto* material = compile_material(load<void*>(section, 4 * ctx.lane));
    if (!material) return false;
    auto* storage = allocate(0x24);
    if (!storage) {
        rendserv_ref_release_10005260(material);
        return false;
    }
    auto* wall = rendserv_init_segment_wall_1001fb80(
        storage, material, ctx.previous_edge->payload, ctx.edge->payload);
    if (!wall) {
        ::_memFree(storage);
        rendserv_ref_release_10005260(material);
        return false;
    }
    auto& blended = ctx.banks[blended_walls];
    auto& opaque = ctx.banks[opaque_walls];
    if ((material_flag(material, 0x10) && insert(blended, &blended.sentinel, wall)) ||
        (material_flag(material, 8) && insert(opaque, &opaque.sentinel, wall))) {
        ctx.lane = next_lane(section, ctx.lane);
        return true;
    }
    rendserv_destroy_segment_wall_1001fbf0(wall);
    ::_memFree(wall);
    return false;
}

bool build_pair(Surface& ctx, const void* segment, void* const* edge, int count) {
    const auto* first = section_at(segment, 0);
    const auto* last = section_at(segment, ctx.section_count - 1);
    auto* first_source = load<void*>(first, 0x0c);
    auto* last_source = load<void*>(last, 0x10);
    auto* first_material = first_source ? compile_material(first_source) : nullptr;
    auto* last_material = last_source ? compile_material(last_source) : nullptr;
    void* storage = nullptr;
    if ((!first_source || first_material) && (!last_source || last_material)) storage = allocate(0x218);
    if (!storage) {
        rendserv_ref_release_10005260(first_material);
        rendserv_ref_release_10005260(last_material);
        return false;
    }
    auto* pair = rendserv_segment_pair_construct_1001e530(
        storage, nullptr, first_material, last_material, edge[0], edge[1], edge[count - 2],
        edge[count - 1], load<void*>(last, 0x20), load<void*>(last, 0x24));
    if (!pair) {
        ::_memFree(storage);
        rendserv_ref_release_10005260(first_material);
        rendserv_ref_release_10005260(last_material);
        return false;
    }
    const bool blend = material_flag(first_material, 0x10) || material_flag(last_material, 0x10);
    auto& list = ctx.banks[blend ? blended_pairs : opaque_pairs];
    if (insert(list, list.sentinel.next, pair)) return true;
    rendserv_destroy_segment_pair_1001e780(pair);
    ::_memFree(pair);
    return false;
}

void cleanup(Surface& ctx, bool release_payloads) {
    for (unsigned slot : {opaque_pairs, blended_pairs, opaque_walls, blended_walls, edges}) {
        auto& list = ctx.banks[slot];
        if (release_payloads) {
            for (auto* node = list.sentinel.next; node != &list.sentinel; node = node->next) {
                auto* payload = node->payload;
                if (!payload) continue;
                if (slot == opaque_pairs || slot == blended_pairs) rendserv_destroy_segment_pair_1001e780(payload);
                else if (slot != edges) rendserv_destroy_segment_wall_1001fbf0(payload);
                ::_memFree(payload);
            }
        }
        rendserv_segment_list_clear_10023d70(&list, nullptr);
    }
    if (auto* root = ctx.tree.sentinel.left)
        rendserv_segment_tree_free_branch_10023c40(&ctx.tree, nullptr, root);
    ctx.tree.sentinel.left = nullptr;
    ctx.cursor = &ctx.tree.sentinel;
    ctx.previous_edge = ctx.edge = &ctx.banks[edges].sentinel;
}

bool add_bank(Surface& ctx, void* const* descriptors, int count) {
    bool ok = true;
    for (int i = 0; i < count; ++i) {
        auto* descriptor = descriptors[i];
        const BankEntry entry{
            static_cast<double>(static_cast<long double>(load<float>(descriptor, 0x10)) +
                                static_cast<long double>(load<float>(descriptor, 0x0c))),
            descriptor};
        void* node;
        rendserv_segment_tree_insert_10023810(&ctx.tree, nullptr, &node, &entry);
        if (node == &ctx.tree.sentinel) ok = false;
    }
    return ok;
}

} // namespace

extern "C" void* __cdecl rendserv_init_segment_surface_10020950(
    void* storage, void* track, void* const* first_bank, int first_count,
    void* const* second_bank, int second_count) {
    auto& ctx = *::new (storage) Surface;
    ctx.track = track;
    constexpr unsigned allocator_for_bank[]{0, 1, 1, 2, 2};
    for (unsigned i = 0; i < 5; ++i) {
        auto& list = ctx.banks[i];
        list.sentinel = {&list.sentinel, &list.sentinel, {}};
        list.sentinel.count = 0;
        list.allocator = &list_allocator_tokens[allocator_for_bank[i]];
    }
    ctx.section = 0;
    ctx.section_count = 1;
    rendserv_segment_tree_initialize_10023c00(&ctx.tree, nullptr);
    ctx.cursor = &ctx.tree.sentinel;
    ctx.previous_edge = ctx.edge = &ctx.banks[edges].sentinel;
    ctx.lane = no_lane;
    const bool first_ok = add_bank(ctx, first_bank, first_count);
    const bool second_ok = add_bank(ctx, second_bank, second_count);
    if (!first_ok || !second_ok) {
        cleanup(ctx, false);
        return nullptr;
    }
    void* first;
    rendserv_segment_tree_begin_10023780(&ctx.tree, nullptr, &first);
    ctx.cursor = static_cast<TreeNode*>(first);
    return storage;
}

extern "C" int __cdecl rendserv_build_segment_surface_10020bf0(void* storage) {
    auto& ctx = *static_cast<Surface*>(storage);
    while (next_segment(ctx)) {
        const auto* segment = descriptor_view(ctx.cursor, 0x20);
        ctx.section_count = load<int>(segment, 0x59);
        void* edge[4];
        int count = 0;
        bool ok = true;
        for (ctx.section = 0; ctx.section < ctx.section_count; ++ctx.section) {
            const auto* section = section_at(segment, ctx.section);
            const int initial_lane = next_lane(section, no_lane);
            if (initial_lane == no_lane) continue;
            auto* const previous_end = find_bank_view(ctx, false);
            auto* const next_end = find_bank_view(ctx, true);
            if (!previous_end || !next_end) continue;
            if (!build_edge(ctx, segment, section, initial_lane, true, previous_end, next_end)) {
                ok = false;
                break;
            }
            count = 1;
            edge[0] = ctx.edge->payload;
            while (ctx.lane != no_lane) {
                if (!build_edge(ctx, segment, section, ctx.lane, false, previous_end, next_end) ||
                    !build_wall(ctx, section)) {
                    ok = false;
                    break;
                }
                edge[count++] = ctx.edge->payload;
            }
            if (!ok) break;
        }
        if (!ok || (count >= 3 && !build_pair(ctx, segment, edge, count))) {
            cleanup(ctx, true);
            return 0;
        }
    }
    return 1;
}

extern "C" void __cdecl rendserv_cleanup_segment_surface(void* storage, bool release_payloads) {
    cleanup(*static_cast<Surface*>(storage), release_payloads);
}

extern "C" int __cdecl rendserv_segment_surface_count(void* storage, unsigned slot) {
    return static_cast<Surface*>(storage)->banks[slot].sentinel.count;
}

extern "C" void* __cdecl rendserv_segment_surface_begin(void* storage, unsigned slot) {
    return static_cast<Surface*>(storage)->banks[slot].sentinel.next;
}

extern "C" void* __cdecl rendserv_segment_surface_end(void* storage, unsigned slot) {
    return &static_cast<Surface*>(storage)->banks[slot].sentinel;
}

} // namespace nr::graphics
