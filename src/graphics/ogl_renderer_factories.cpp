#include "ogl_renderer_factories.h"

#include "ogl_drawable.h"
#include "ogl_effect_textures.h"
#include "ogl_material_factory.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_perspective_view.h"
#include "ogl_point_light.h"
#include "ogl_renderer_module.h"
#include "ogl_resource_hierarchy.h"
#include "ogl_resource_factory_lists.h"
#include "ogl_resource_partition_rebuild.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_shader_cache.h"
#include "ogl_white_resource.h"
#include <initializer_list>

namespace nr::graphics {

void* __fastcall construct_ogl_resource_adapter_1001dd30(void*);
void* __fastcall construct_ogl_resource_transform_10022a20(void*);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

auto* at(void* object, std::size_t offset) {
    return static_cast<Byte*>(object) + offset;
}

template<class T> T get(const void* object, std::size_t offset) {
    return ogl_module_field<T>(object, offset);
}

template<class T> void put(void* object, std::size_t offset, T value) {
    ogl_module_store(object, offset, value);
}

void clear_pointer(void* object, std::size_t offset) {
    put<void*>(object, offset, nullptr);
}

void* recover_owner(void* reference, std::uintptr_t offset) {
    const auto address = reinterpret_cast<std::uintptr_t>(reference);
    return reinterpret_cast<void*>(address ? address - offset : 0u);
}

template<class Result> Result call_method(void* object, std::size_t slot) {
    using Method = Result (__thiscall*)(void*);
    return get<Method>(get<void*>(object, 0), slot)(object);
}

void* allocate(unsigned long size) {
    void* allocation;
    return ogl_mem_allocate_10057d0e(&allocation, size) ? allocation : nullptr;
}

void* make_archive_owner() {
    auto* owner = allocate(0x30);
    if (!owner) return nullptr;
    put(owner, 4, 1u);
    put<void*>(owner, 0, ogl_named_resource_table_100656d8);
    clear_pointer(owner, 8);
    auto* registry = construct_ogl_resource_chain_10055350(at(owner, 0x0c));
    put(owner, 0x20, 0u);
    put(owner, 0x24, 4u);
    put(owner, 0x28, 4u);
    auto** const array = reinterpret_cast<void**>(at(owner, 0x2c));
    if (!ogl_mem_allocate_10057d0e(array, 0x10)) clear_pointer(owner, 0x2c);
    put(ogl_shader_registry_1007a660, 0, registry);
    put<void*>(owner, 0, ogl_archive_owner_table_10066240);
    put(ogl_point_light_registry_1007a65c, 0, owner);
    return owner;
}

void clear_reader_subtree(void* cache, void* node, std::size_t offset) {
    if (auto* const child = get<void*>(node, offset))
        clear_ogl_resource_reader_subtree_10006420(cache, nullptr, child);
    clear_pointer(node, offset);
}

// This reader specialization has a separate guard from the shader allocator.
volatile Byte reader_root_guard_1018efd6;

void register_tree_allocator(volatile Byte& guard) {
    if ((guard & 1) == 0) {
        guard = static_cast<Byte>(guard | 1);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
}

} // namespace

void __fastcall clear_ogl_archive_subtree_10023400(void* tree, void*, void* node) {
    if (!node) return;
    if (auto* const left = get<void*>(node, 8)) clear_ogl_archive_subtree_10023400(tree, nullptr, left);
    auto* const right = get<void*>(node, 12);
    clear_pointer(node, 8);
    if (right) clear_ogl_archive_subtree_10023400(tree, nullptr, right);
    auto& guard = ogl_frame_field<Byte>(ogl_shader_allocator_1018efa0, ogl_shader_allocator_guard_offset);
    const auto observed = guard;
    clear_pointer(node, 12);
    if ((observed & 1u) == 0) {
        guard = observed | 1u;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        register_tree_allocator(guard);
    }
    ogl_mem_free_10057d08(node);
    put(tree, 0, get<Word>(tree, 0) - 1u);
}

namespace {

void clear_reader_cache_root() {
    auto* const cache = ogl_resource_reader_cache_10075c44;
    clear_ogl_resource_reader_subtree_10006420(cache, nullptr, get<void*>(cache, 0x0c));
    clear_pointer(cache, 0x0c);
    clear_pointer(ogl_shader_registry_1007a660, 0);
}

void free_reader_cache_root(bool register_exit) {
    auto* const cache = ogl_resource_reader_cache_10075c44;
    if (auto* const root = get<void*>(cache, 0x0c)) {
        clear_reader_subtree(cache, root, 8);
        clear_reader_subtree(cache, root, 12);
        if (register_exit) {
            if ((reader_root_guard_1018efd6 & 1) == 0) {
                register_tree_allocator(reader_root_guard_1018efd6);
                register_tree_allocator(reader_root_guard_1018efd6);
            }
        } else {
            get_ogl_resource_reader_allocator_100064b0();
            get_ogl_resource_reader_allocator_100064b0();
        }
        ogl_mem_free_10057d08(root);
        put(cache, 0, get<Word>(cache, 0) - 1u);
    }
    clear_pointer(cache, 0x0c);
}

}

std::uint32_t bind_scene_transform_10022240(void* scene, void* owner) {
    put(scene, 0x46c, owner);
    auto* const allocation = allocate(0x84);
    auto* const transform = allocation ? construct_ogl_resource_transform_10022a20(allocation) : nullptr;
    put(scene, 0x474, transform);
    if (!transform) return 0;
    auto* const resource = get<void*>(owner, 8);
    put(transform, 0x40, resource);
    add_reference_ogl_object_100060d0(resource);
    put(get<void*>(scene, 0x474), 0x0c, get<Word>(resource, 0x0c));
    return 1;
}

namespace {

void* find_list_resource(void* list, void* resource) {
    auto* node = get<void*>(list, 4);
    while (node != list && get<void*>(node, 8) != resource) node = get<void*>(node, 4);
    return node;
}

void erase_list_resource(void* list, void* node) {
    if (get<Word>(list, 8) == 0) return;
    auto* const backwards = get<void*>(node, 0);
    auto* const forwards = get<void*>(node, 4);
    clear_pointer(node, 4);
    put(backwards, 4, forwards);
    put(forwards, 0, backwards);
    clear_pointer(node, 0);
    ogl_mem_free_10057d08(node);
    put(list, 8, get<Word>(list, 8) - 1u);
}

bool remove_list_reference(void* list, void* resource) {
    auto* const node = find_list_resource(list, resource);
    if (node == list) return false;
    erase_list_resource(list, node);
    release_ogl_object_100060a0(resource);
    return true;
}

bool insert_list_reference(void* list, void** resource) {
    auto* position = get<void*>(list, 4);
    void* inserted;
    insert_ogl_resource_list_10042fc0(list, nullptr, &inserted, &position, resource);
    if (inserted == list) return false;
    add_reference_ogl_object_100060d0(*resource);
    return true;
}

void delete_partition(void* node) {
    using Delete = void* (__thiscall*)(void*, Word);
    get<Delete>(get<void*>(node, 0), 0)(node, 1);
}

void* make_partition(bool root) {
    auto* const node = allocate(0x48);
    if (!node) return nullptr;
    if (root) initialize_ogl_pool_state_10015920(reinterpret_cast<OglPoolInitialState*>(at(node, 4)));
    else std::memset(at(node, 4), 0, 25);
    initialize_ogl_pool_state_10015920(reinterpret_cast<OglPoolInitialState*>(at(node, 0x20)));
    put<Byte>(node, 0x3c, 1);
    put<Byte>(node, 0x3d, 1);
    put<void*>(node, 0, ogl_scene_partition_table_100673a8);
    clear_pointer(node, 0x40);
    clear_pointer(node, 0x44);
    return node;
}

// 10056750: this scene partition uses a different destructor anchor from 10055AB0.
bool build_scene_partition(void* node, int count, void** resources, void** bounds, Word depth) {
    put<Byte>(node, 0x1c, 0);
    put<Byte>(node, 0x38, 0);
    auto** const split_resources = static_cast<void**>(allocate(4u * count));
    auto** const split_bounds = static_cast<void**>(allocate(4u * count));
    if (!split_resources || !split_bounds) {
        if (split_resources) ogl_mem_free_10057d08(split_resources);
        if (split_bounds) ogl_mem_free_10057d08(split_bounds);
        return false;
    }
    const auto axis = (depth & 1) ? 0u : 4u;
    const auto half = count >> 1;
    int score = -1;
    float pivot = 0;
    for (int i = 0; i < count; ++i) {
        const auto candidate = get<float>(bounds[i], axis);
        int rank = 0;
        for (int j = 0; j < count; ++j) if (get<float>(bounds[j], axis) <= candidate) ++rank;
        const auto difference = rank > half ? rank - half : half - rank;
        if (score < 0 || difference < score) {
            score = difference;
            pivot = candidate;
        }
    }
    int split = 0;
    for (int i = 0; i < count; ++i) {
        if (get<float>(bounds[i], axis) <= pivot) {
            split_bounds[split] = bounds[i];
            split_resources[split++] = resources[i];
        }
    }
    int next = split;
    for (int i = 0; i < count; ++i) {
        if (get<float>(bounds[i], axis) > pivot) {
            split_bounds[next] = bounds[i];
            split_resources[next++] = resources[i];
        }
    }
    if (split == count && count > 1) split = half;
    if (!split) split = 1;
    bool success = true;
    for (unsigned side = 0; side < 2; ++side) {
        const auto child_offset = 0x40 + 4 * side;
        const auto leaf_offset = 0x3c + side;
        const auto box_offset = 4 + 0x1c * side;
        const auto begin = side ? split : 0;
        const auto size = side ? count - split : split;
        if (size > 1) {
            put<Byte>(node, leaf_offset, 0);
            auto* const child = make_partition(false);
            put(node, child_offset, child);
            if (!child || !build_scene_partition(child, size, split_resources + begin, split_bounds + begin, depth + 1)) {
                success = false;
                break;
            }
            merge_ogl_resource_bounds_100218b0(at(node, box_offset), nullptr, at(child, 4));
            merge_ogl_resource_bounds_100218b0(at(node, box_offset), nullptr, at(child, 0x20));
        } else {
            if (!side) put<Byte>(node, leaf_offset, 1);
            if (size == 1) {
                std::memcpy(at(node, box_offset), split_bounds[begin], 0x1c);
                put(node, child_offset, split_resources[begin]);
            } else {
                clear_pointer(node, child_offset);
            }
            if (side) put<Byte>(node, leaf_offset, 1);
        }
    }
    ogl_mem_free_10057d08(split_resources);
    ogl_mem_free_10057d08(split_bounds);
    return success;
}

using ReadPosition = void (__thiscall*)(void*, float*);
void read_position(void* resource, float* position) {
    get<ReadPosition>(get<void*>(resource, 0), 0x14)(resource, position);
}

// 10052E50: the second scene partition uses padded point bounds.
void rebuild_scene_position_partition(void* scene) {
    if (auto* const old = get<void*>(scene, 0x2c042)) delete_partition(old);
    clear_pointer(scene, 0x2c042);
    const auto count = get<int>(scene, 0x2bf29);
    if (count <= 0) return;
    auto* const tree = make_partition(true);
    put(scene, 0x2c042, tree);
    if (!tree) return;

    auto** const payloads = static_cast<void**>(allocate(4u * count));
    auto* const records = static_cast<Byte*>(allocate(0x1cu * count));
    if (records) {
        for (int i = 0; i < count; ++i)
            initialize_ogl_pool_state_10015920(reinterpret_cast<OglPoolInitialState*>(at(records, 0x1cu * i)));
    }
    auto** const bounds = static_cast<void**>(allocate(4u * count));
    bool success = false;
    if (payloads && records && bounds) {
        auto** const source = get<void**>(scene, 0x2bf35);
        for (int i = 0; i < count; ++i) {
            auto* const item = source[i];
            auto* const record = at(records, 0x1cu * i);
            float position[3];
            read_position(item, position);
            put<Byte>(record, 0x18, 0);
            for (unsigned axis = 0; axis < 3; ++axis) {
                const auto low = static_cast<float>(position[axis] - 8.0);
                const auto high = position[axis] + 8.0;
                put(record, axis * 4, low);
                put(record, 0xc + axis * 4, high > low ? static_cast<float>(high) : low);
            }
            put<Byte>(record, 0x18, 1);
            bounds[i] = record;
            payloads[i] = item;
        }
        success = build_scene_partition(tree, count, payloads, bounds, 0);
    }
    if (payloads) ogl_mem_free_10057d08(payloads);
    if (bounds) ogl_mem_free_10057d08(bounds);
    if (records) ogl_mem_free_10057d08(records);
    if (!success) {
        if (auto* const live = get<void*>(scene, 0x2c042)) delete_partition(live);
        clear_pointer(scene, 0x2c042);
    }
}

volatile Byte scene_order_allocator_guard_1017acf8;
Byte scene_order_allocator_1017ad00[0x15];

void* tree_parent(void* node) { return get<void*>(node, 4); }
bool tree_red(void* node) { return node && get<Word>(node, 0) == 1; }

void rotate_order_tree(void* node, bool left) {
    const auto down = left ? 0x0cu : 0x08u;
    const auto up = left ? 0x08u : 0x0cu;
    auto* const child = get<void*>(node, down);
    auto* const inner = get<void*>(child, up);
    put(node, down, inner);
    if (inner) put(inner, 4, node);
    auto* const parent = tree_parent(node);
    put(child, 4, parent);
    put(parent, get<void*>(parent, 8) == node ? 8 : 12, child);
    put(child, up, node);
    put(node, 4, child);
}

// 10056BA0 inserts by ascending squared distance. Equal keys take the right branch.
void insert_scene_order(void* tree, void* resource) {
    register_tree_allocator(scene_order_allocator_guard_1017acf8);
    auto* const node = allocate_ogl_texture_node_100063e0(
        at(scene_order_allocator_1017ad00, 0x14), nullptr, 0x14, 1, ogl_node_label_1006a434);
    if (!node) return;
    initialize_ogl_texture_node_10006410(node);
    put(node, 0x10, resource);
    auto* const sentinel = at(tree, 4);
    auto* parent = static_cast<void*>(sentinel);
    auto* cursor = get<void*>(tree, 0x0c);
    bool left = true;
    if (cursor) {
        const auto distance = get<float>(resource, 0x54);
        do {
            parent = cursor;
            left = get<float>(get<void*>(cursor, 0x10), 0x54) > distance;
            cursor = get<void*>(cursor, left ? 8 : 12);
        } while (cursor);
    }
    put(node, 4, parent);
    put(parent, left ? 8 : 12, node);
    put(node, 0, 1u);
    cursor = node;
    while ((parent = tree_parent(cursor)) != sentinel && tree_red(parent)) {
        auto* const grand = tree_parent(parent);
        const bool parent_left = parent == get<void*>(grand, 8);
        auto* const uncle = get<void*>(grand, parent_left ? 12 : 8);
        if (tree_red(uncle)) {
            put(parent, 0, 0u);
            put(uncle, 0, 0u);
            put(grand, 0, 1u);
            cursor = grand;
        } else {
            if (cursor == get<void*>(parent, parent_left ? 12 : 8)) {
                cursor = parent;
                rotate_order_tree(cursor, parent_left);
                parent = tree_parent(cursor);
            }
            put(parent, 0, 0u);
            put(grand, 0, 1u);
            rotate_order_tree(grand, !parent_left);
        }
    }
    put(tree, 0, get<Word>(tree, 0) + 1u);
    put(get<void*>(tree, 0x0c), 0, 0u);
}

void clear_scene_order(void* tree, void* node) {
    if (!node) return;
    for (const auto offset : {8u, 12u}) {
        clear_scene_order(tree, get<void*>(node, offset));
        clear_pointer(node, offset);
    }
    register_tree_allocator(scene_order_allocator_guard_1017acf8);
    register_tree_allocator(scene_order_allocator_guard_1017acf8);
    ogl_mem_free_10057d08(node);
    put(tree, 0, get<Word>(tree, 0) - 1u);
}

bool append_scene_order(void* vector, void* resource) {
    const auto count = get<Word>(vector, 0);
    const auto capacity = get<Word>(vector, 4);
    if (static_cast<int>(count) >= static_cast<int>(capacity)) {
        auto** replacement = static_cast<void**>(allocate(4 * (capacity + get<Word>(vector, 8))));
        if (!replacement) return false;
        put(vector, 4, capacity + get<Word>(vector, 8));
        auto** const old = get<void**>(vector, 0x0c);
        for (Word i = 0; static_cast<int>(i) < static_cast<int>(count); ++i) replacement[i] = old[i];
        if (old) ogl_mem_free_10057d08(old);
        put(vector, 0x0c, replacement);
    }
    const auto slot = reinterpret_cast<std::uintptr_t>(get<void*>(vector, 0x0c)) + count * 4u;
    if (slot) put(reinterpret_cast<void*>(slot), 0, resource);
    put(vector, 0, count + 1);
    return true;
}

const float scene_order_radius_scale = 0.6f;
const float scene_order_radius_base = 150.0f;

float scene_order_cutoff(float radius) {
    float result;
    __asm {
        fld dword ptr radius
        fmul dword ptr scene_order_radius_scale
        fadd dword ptr scene_order_radius_base
        fmul st(0), st(0)
        fstp dword ptr result
    }
    return result;
}

float scene_order_distance(float x, float y, float center_x, float center_y) {
    float result;
    __asm {
        fld dword ptr x
        fsub dword ptr center_x
        fld dword ptr y
        fsub dword ptr center_y
        fmul st(0), st(0)
        fxch st(1)
        fmul st(0), st(0)
        faddp st(1), st(0)
        fstp dword ptr result
    }
    return result;
}

} // namespace

// 10052C10: build each resource's ordered candidate array, then the position tree.
void finalize_ogl_scene_resource_10052c10(void* scene) {
    auto* const list = at(scene, 0x2bf56);
    auto* entry = get<void*>(list, 4);
    while (entry != list) {
        auto* const next_entry = get<void*>(entry, 4);
        auto* const center = get<void*>(entry, 8);
        auto* const vector = at(center, 0x60);
        if (auto* const old = get<void*>(vector, 0x0c)) {
            ogl_empty_two_words_10005c80(reinterpret_cast<Word>(old), get<Word>(vector, 0));
            ogl_mem_free_10057d08(get<void*>(vector, 0x0c));
            clear_pointer(vector, 0x0c);
            put(vector, 0, 0u);
            put(vector, 4, 0u);
        }
        auto** resource = get<void**>(scene, 0x2bf35);
        auto** const end = resource + get<Word>(scene, 0x2bf29);
        const auto radius = get<float>(center, 0x70);
        Word tree[5];
        construct_ogl_resource_chain_10055350(tree);
        while (resource != end) {
            auto* const item = *resource++;
            float position[3];
            read_position(item, position);
            put(item, 0x54, scene_order_distance(position[0], position[1],
                get<float>(center, 0x1ad), get<float>(center, 0x1b1)));
            insert_scene_order(tree, item);
        }
        const auto limit = scene_order_cutoff(radius);
        auto* const root = get<void*>(tree, 0x0c);
        auto* const sentinel = at(tree, 4);
        auto* sorted = root ? leftmost_ogl_node_10011cc0(root) : sentinel;
        int index = 0;
        while (sorted != sentinel) {
            auto* const item = get<void*>(sorted, 0x10);
            sorted = next_ogl_named_node_1002ddc0(sorted);
            if ((index >= 5 && get<float>(item, 0x54) > limit) || index > 90) break;
            append_scene_order(vector, item);
            ++index;
        }
        clear_scene_order(tree, root);
        entry = next_entry;
    }
    rebuild_scene_position_partition(scene);
}

void* __fastcall delete_ogl_scene_partition_10056f50(void* node, void*, volatile Word flags) {
    const auto left_leaf = get<Byte>(node, 0x3c);
    put<void*>(node, 0, ogl_scene_partition_table_100673a8);
    if (!left_leaf) {
        if (auto* const left = get<void*>(node, 0x40)) delete_partition(left);
    }
    const auto right_leaf = get<Byte>(node, 0x3d);
    put<Byte>(node, 0x3c, 1);
    clear_pointer(node, 0x40);
    if (!right_leaf) {
        if (auto* const right = get<void*>(node, 0x44)) delete_partition(right);
    }
    const auto free_node = flags & 1u;
    put<Byte>(node, 0x3d, 1);
    clear_pointer(node, 0x44);
    if (free_node) ogl_mem_free_10057d08(node);
    return node;
}

__declspec(naked) float __fastcall get_ogl_scene_shared_value_10031c90(void*) {
    __asm {
        fld dword ptr [ecx + 35h]
        ret
    }
}

// The first reference tail-calls the virtual getter, including its x87 result.
__declspec(naked) void __fastcall retain_ogl_scene_shared_10031b80(void*) {
    __asm {
        mov edx, dword ptr [ecx + 59h]
        inc edx
        mov eax, edx
        mov dword ptr [ecx + 59h], edx
        cmp eax, 1
        jne done
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 48h]
    done:
        ret
    }
}

void* __fastcall delete_ogl_archive_owner_10022870(void* owner, void*, volatile Word flags) {
    destroy_ogl_archive_owner_1001d5b0(owner);
    if ((flags & 1u) && owner) ogl_mem_free_10057d08(owner);
    return owner;
}

void* __fastcall delete_ogl_scene_reference_100229f0(void* reference, void*, volatile Word flags) {
    destroy_ogl_scene_reference_1001d680(reference);
    auto* const object = recover_owner(reference, 4);
    if ((flags & 1u) && object) ogl_mem_free_10057d08(object);
    return object;
}

void __fastcall set_ogl_orthographic_orientation_100054f0(void* object, void*, float x, float y, float z) {
    put(object, 0x56, 1u);
    put(object, 0xbe, x * ogl_perspective_angle_scale_100653f4);
    put(object, 0xc2, y * ogl_perspective_angle_scale_100653f4);
    put(object, 0xc6, z * ogl_perspective_angle_scale_100653f4);
    set_ogl_resource_rotation_10058300(at(object, 0x5a), x, y, z);
}

void __fastcall set_ogl_orthographic_rectangle_100055d0(void* object, void*, Word x, Word y, Word width, Word height) {
    put(object, 0x1a, x);
    put(object, 0x22, x + width);
    put(object, 0x1e, y);
    put(object, 0x26, y + height);
}

void __fastcall set_ogl_orthographic_frustum_10005600(void* object, void*, float near_clip, float far_clip,
    float left, float right, float bottom, float top) {
    put(object, 0xea, near_clip);
    put(object, 0xee, far_clip);
    put(object, 0xf2, left);
    put(object, 0xf6, right);
    put<Byte>(object, 0x19, 0);
    put(object, 0xfa, bottom);
    put(object, 0xfe, top);
}

std::uint32_t __stdcall create_ogl_orthographic_view_10004f10(void** output) {
    auto* const object = allocate(0x10b);
    if (object) {
        put<void*>(object, 0, ogl_named_resource_table_10065550);
        put<void*>(object, 0, ogl_orthographic_base_table_10065600);
        put(object, 8, 1u);
        put<const void*>(object, 4, ogl_resource_view_table_100654a8);
        put(object, 0x10, 1.0f);
        put<std::uint16_t>(object, 0x18, 0);
        for (const auto offset : {0x26u, 0x1au, 0x1eu, 0x22u}) put(object, offset, 0u);
        initialize_ogl_perspective_matrix_10058a70(at(object, 0x7e));
        put(object, 0xca, 0u);
        put<Byte>(object, 0x102, 0);
        put(object, 0x103, 0.25f);
        put(object, 0x107, 2500.0f);
        put<void*>(object, 0, ogl_orthographic_table_100655dc);
        put<void*>(object, 4, ogl_orthographic_reference_table_10065578);
        for (const auto offset : {0xceu, 0xd2u, 0xd6u}) put(object, offset, 1.0f);
        for (const auto offset : {0x4au, 0x4eu, 0x52u}) put(object, offset, 0u);
        set_ogl_orthographic_orientation_100054f0(object, nullptr, 0, 0, 0);
        set_ogl_orthographic_rectangle_100055d0(object, nullptr, 0, 0, 10, 10);
        set_ogl_orthographic_frustum_10005600(object, nullptr, 0.25f, 100000.0f, -200, 200, -200, 200);
        set_ogl_resource_rotation_10058300(at(object, 0x5a), 0, 0, 0);
    }
    *output = object;
    return object != nullptr;
}

float __cdecl get_ogl_texture_priority_100341d0() {
    return ogl_frame_field<float>(ogl_texture_accounting_1016fa1c, 8);
}

std::uint32_t __fastcall load_ogl_named_resource_1002eb60(OglRendererStorage* renderer, void*, void** output, void* source) {
    *output = acquire_ogl_named_resource_1002eb90(source, 1);
    initialize_ogl_draw_state_100133b0(renderer);
    return *output != nullptr;
}

void __fastcall destroy_ogl_archive_owner_1001d5b0(void* owner) {
    put<void*>(owner, 0, ogl_archive_owner_table_10066240);
    release_ogl_object_100060a0(get<void*>(owner, 8));
    clear_pointer(owner, 8);
    for (;;) {
        auto** const array = get<void**>(owner, 0x2c);
        const auto count = get<Word>(owner, 0x20);
        if (count == 0) break;
        auto* const child = array[0];
        for (Word i = 1; i < count; ++i) array[i - 1] = array[i];
        put(owner, 0x20, count - 1);
        call_method<void>(child, 4);
    }
    if (auto* const array = get<void*>(owner, 0x2c)) {
        ogl_mem_free_10057d08(array);
        clear_pointer(owner, 0x2c);
        put(owner, 0x20, 0u);
        put(owner, 0x24, 0u);
    }
    auto* const tree = at(owner, 0x0c);
    if (auto* const root = get<void*>(tree, 0x0c)) {
        for (const auto offset : {8u, 12u}) {
            clear_ogl_archive_subtree_10023400(tree, nullptr, get<void*>(root, offset));
            clear_pointer(root, offset);
        }
        get_ogl_shader_allocator_100234c0();
        get_ogl_shader_allocator_100234c0();
        ogl_mem_free_10057d08(root);
        clear_pointer(tree, 0x0c);
        put(tree, 0, get<Word>(tree, 0) - 1u);
    }
    clear_pointer(tree, 0x0c);
    put(tree, 0, 0u);
    destroy_ogl_named_base_10005f60(owner);
}

void __fastcall destroy_ogl_scene_reference_1001d680(void* reference) {
    auto* const scene = recover_owner(reference, 4);
    auto* const owner = get<void*>(reference, 0x46c);
    put<void*>(scene, 0, ogl_scene_table_100661f8);
    put<void*>(reference, 0, ogl_scene_reference_table_100661e8);
    call_method<void>(owner, 4);
    clear_pointer(reference, 0x46c);
    for (const auto offset : {8u, 12u, 0x468u}) {
        if (auto* const child = get<void*>(reference, offset)) call_method<void>(child, 4);
        clear_pointer(reference, offset);
    }
    release_ogl_object_100060a0(get<void*>(reference, 0x470));
    clear_pointer(reference, 0x470);
    destroy_ogl_named_base_10005f60(scene ? reference : nullptr);
}

std::uint32_t __fastcall create_ogl_scene_1001d3b0(OglRendererStorage* renderer, void*, void** output,
    void* archive, Word first, Word second, Word) {
    *output = nullptr;
    call_method<void>(archive, 4);
    if (make_archive_owner()) {
        auto* const reader = acquire_ogl_resource_reader_10005f70(archive, first, second);
        clear_reader_cache_root();
        if (auto* const resource = reader ? call_method<void*>(reader, 8) : nullptr) {
            put(get<void*>(ogl_point_light_registry_1007a65c, 0), 8, resource);
            if (auto* const scene = allocate(0x4d3)) {
                put<void*>(scene, 0, ogl_named_resource_table_10065550);
                put(scene, 8, 1u);
                put<void*>(scene, 4, ogl_named_resource_table_100656d8);
                clear_pointer(scene, 0x0c);
                clear_pointer(scene, 0x10);
                put(scene, 0x54, 0xffffffffu);
                clear_pointer(scene, 0x468);
                clear_pointer(scene, 0x46c);
                put<void*>(scene, 0x470, ogl_scene_default_object_1007a540);
                clear_pointer(scene, 0x474);
                put<Byte>(scene, 0x4d2, 0);
                put<void*>(scene, 0, ogl_scene_table_100661f8);
                put<void*>(scene, 4, ogl_scene_reference_table_100661e8);
                std::memset(at(scene, 0x14), 0, 0x30);
                auto* const owner = get<void*>(ogl_point_light_registry_1007a65c, 0);
                put<Byte>(scene, 0x4d0, 0);
                if (bind_scene_transform_10022240(scene, owner) == 1) {
                    put(scene, 0x4d2, static_cast<Byte>(second));
                    *output = scene;
                    clear_pointer(ogl_point_light_registry_1007a65c, 0);
                    initialize_ogl_draw_state_100133b0(renderer);
                    if (!consume_ogl_error_100143b3("C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\scene.cpp", 0xb0, 1))
                        return 1;
                }
                call_method<void>(scene, 4);
            }
        }
        call_method<void>(get<void*>(ogl_point_light_registry_1007a65c, 0), 4);
        clear_pointer(ogl_shader_registry_1007a660, 0);
    }
    clear_pointer(ogl_point_light_registry_1007a65c, 0);
    initialize_ogl_draw_state_100133b0(renderer);
    return 0;
}

std::uint32_t __fastcall create_ogl_resource_adapter_1001d700(OglRendererStorage* renderer, void*,
    void* archive, void** output, Word cleanup, Word first, Word second) {
    call_method<void>(archive, 4);
    auto* const old_registry = get<void*>(ogl_shader_registry_1007a660, 0);
    if (make_archive_owner()) {
        if (old_registry) put(ogl_shader_registry_1007a660, 0, old_registry);
        auto* reader = acquire_ogl_resource_reader_10005f70(archive, first, second);
        if (static_cast<Byte>(cleanup)) clear_reader_cache_root();
        if (reader) reader = call_method<void*>(reader, 8);
        initialize_ogl_draw_state_100133b0(renderer);
        if (reader) {
            put(get<void*>(ogl_point_light_registry_1007a65c, 0), 8, reader);
            if (auto* const allocation = allocate(0x30)) {
                if (auto* const adapter = construct_ogl_resource_adapter_1001dd30(allocation)) {
                    put(adapter, 0x2c, get<void*>(ogl_point_light_registry_1007a65c, 0));
                    *output = at(adapter, 8);
                    clear_pointer(ogl_point_light_registry_1007a65c, 0);
                    return 1;
                }
            }
        }
        call_method<void>(get<void*>(ogl_point_light_registry_1007a65c, 0), 4);
    }
    clear_pointer(ogl_point_light_registry_1007a65c, 0);
    *output = nullptr;
    return 0;
}

std::uint32_t __fastcall open_ogl_track_detail_1001d980(OglRendererStorage* renderer, void*,
    void* archive, void** output, Word cleanup) {
    const auto* const name = call_method<const char*>(archive, 4);
    constexpr char descriptor[] = "TrackDetailDescriptor";
    for (std::size_t i = 0; i < sizeof descriptor; ++i)
        if (name[i] != descriptor[i]) return 0;
    auto* const reader = acquire_ogl_resource_reader_10005f70(archive, 1, 0);
    if (static_cast<Byte>(cleanup)) free_reader_cache_root(true);
    initialize_ogl_draw_state_100133b0(renderer);
    *output = reader ? at(reader, 8) : nullptr;
    return reader != nullptr;
}

std::uint32_t __stdcall get_ogl_resource_bounds_1001db00(void* reference, double* const* output) {
    auto* const object = recover_owner(reference, 8);
    if (!object) return 0;
    auto* const child = get<void*>(object, 0x30);
    const auto* const resource = get<void*>(child, 0x40);
    struct Bounds { float low[3]; float high[3]; Word valid; } bounds;
    std::memcpy(&bounds, static_cast<const Byte*>(resource) + 0x10, sizeof bounds);
    if (!(bounds.valid & 0xff) || !child) return 0;
    const auto* const rotation = at(child, 0x60);
    const auto* const translation = at(child, 0x44);
    constexpr Byte y_select[] = {0, 1, 1, 0};
    for (unsigned i = 0; i != 8; ++i) {
        const float corner[] = {
            (i & 2 ? bounds.high : bounds.low)[0],
            (y_select[i & 3] ? bounds.high : bounds.low)[1],
            (i & 4 ? bounds.high : bounds.low)[2],
        };
        float point[3];
        transform_ogl_vector_10058100(point, rotation, corner);
        volatile float translated[3];
        for (unsigned axis = 0; axis != 3; ++axis)
            translated[axis] = point[axis] + get<float>(translation, 4 * axis);
        auto* const destination = output[i];
        for (unsigned axis = 0; axis != 3; ++axis) destination[axis] = translated[axis];
    }
    return 1;
}

std::uint32_t __fastcall detach_ogl_resource_instance_100529f0(void* scene, void*, void* resource) {
    return remove_list_reference(at(scene, 0x2bf66), resource);
}

std::uint32_t __fastcall attach_ogl_scene_resource_10052a70(void* scene, void*, void* resource) {
    if (!insert_list_reference(at(scene, 0x2bf86), &resource)) return 0;
    if (read_ogl_resource_list_flag_1004ac10(resource) != 0)
        return insert_list_reference(at(scene, 0x2bf96), &resource);
    return 1;
}

std::uint32_t __fastcall detach_ogl_scene_resource_10052b10(void* scene, void*, void* resource) {
    if (!remove_list_reference(at(scene, 0x2bf86), resource)) return 0;
    remove_list_reference(at(scene, 0x2bf96), resource);
    return 1;
}

std::uint32_t __stdcall detach_ogl_resource_instance_1001d950(void* scene, void* reference) {
    return detach_ogl_resource_instance_100529f0(scene, nullptr, recover_owner(reference, 8));
}

std::uint32_t __stdcall attach_ogl_scene_resource_1001dcd0(void* scene, void* reference) {
    return attach_ogl_scene_resource_10052a70(scene, nullptr, recover_owner(reference, 8));
}

std::uint32_t __stdcall detach_ogl_scene_resource_1001dd00(void* scene, void* reference) {
    return detach_ogl_scene_resource_10052b10(scene, nullptr, recover_owner(reference, 8));
}

std::uint32_t __fastcall create_ogl_scene_resource_10050270(OglRendererStorage* renderer, void*, void** output, void* archive) {
    *output = nullptr;
    GLint stack_depth;
    glGetIntegerv(GL_MAX_MODELVIEW_STACK_DEPTH, &stack_depth);
    if (stack_depth < 32) return 0;
    auto* const allocation = allocate(0x2c081);
    auto* const scene = allocation ? construct_ogl_resource_10050410(allocation) : nullptr;
    if (scene) {
        if (!archive) {
            *output = scene;
            initialize_ogl_draw_state_100133b0(renderer);
            return 1;
        }
        put<void*>(ogl_shader_registry_1007a660, 0, at(scene, 0x2c02e));
        put(ogl_light_registry_1017a910, 0, scene);
        auto* const reader = acquire_ogl_resource_reader_10005f70(archive, 1, 0);
        clear_pointer(ogl_light_registry_1017a910, 0);
        free_reader_cache_root(false);
        clear_pointer(ogl_shader_registry_1007a660, 0);
        if (reader) {
            std::memcpy(at(scene, 0x2bf4a), at(reader, 0x0c), 12);
            const auto populated = populate_ogl_resource_factory_lists_100525d0(scene, nullptr, reader);
            finalize_ogl_scene_resource_10052c10(scene);
            if (populated == 1) {
                *output = scene;
                load_ogl_effect_textures_1000c9a0(at(scene, 0x38));
                load_ogl_skidmark_texture_1000df80(at(scene, 0x30cd));
                put<Byte>(scene, 0x2c080, 1);
                retain_ogl_scene_shared_10031b80(ogl_scene_shared_object_1017a788);
                initialize_ogl_draw_state_100133b0(renderer);
                return 1;
            }
        }
        call_method<void>(scene, 4);
    }
    initialize_ogl_draw_state_100133b0(renderer);
    return 0;
}

}
