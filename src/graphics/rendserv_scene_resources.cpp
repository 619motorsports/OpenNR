#include "rendserv_descriptor_registry.h"
#include "rendserv_renderer_state.h"
#include "renderer_euler.h"
#include "../runtime/rts_startup.h"

#include <cstring>
#include <new>

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr::graphics {

// 10042AD8. A null override selects the load bundle's own name tree.
extern "C" {
void* volatile rendserv_scene_names_10042ad8 = nullptr;
void* volatile rendserv_active_scene_bundle_10042ad4;
volatile std::int32_t rendserv_descriptor_depth_1003e4fc = 1;
}

using SceneExitCallback = void (__cdecl*)();
extern "C" SceneExitCallback __cdecl rendserv_append_exit_10029169(SceneExitCallback);
extern "C" void __cdecl rendserv_noop_10004e10();
extern "C" void __cdecl rendserv_pure_call_10029160();
extern "C" void __fastcall rendserv_ignore_word_10026f50(void*, void*, std::uint32_t);
extern "C" void __fastcall rendserv_control_retain_secondary_10014280(void*);
extern "C" bool __fastcall rendserv_control_release_secondary_10014290(void*);
extern "C" void* volatile rendserv_scene_light_sink_10042dc8;
extern "C" void* __cdecl rendserv_copy_tso_point_light_10011010(const void*);

namespace {

using Word = std::uint32_t;
using Table = const void* const*;

#pragma pack(push, 1)
struct SceneLink {
    SceneLink* volatile previous;
    SceneLink* volatile next;
};

struct SceneListNode {
    SceneLink link;
    RendservRefCounted* object;
};

struct SceneList {
    SceneLink end;
    volatile Word count;
};

// The owner is the 0x24042-byte allocation at 10025440, not RendservRenderer.
struct Scene {
    std::byte prefix[0x23f76];
    SceneList tsos;
    std::byte between_lists[0x14];
    SceneList details;
    std::byte tail[0xa0];
};

struct Bounds {
    float lower[3];
    float upper[3];
    std::uint8_t valid;
    std::byte padding[3];
};

struct ArchiveBounds {
    double lower[3];
    double upper[3];
};

struct TransformDescriptor {
    std::byte prefix[8];
    const char* name;
    ArchiveBounds bounds;
    double translation[3];
    double angles[3];
    void* child;
};

static_assert(offsetof(TransformDescriptor, bounds) == 0xc && offsetof(TransformDescriptor, translation) == 0x3c &&
              offsetof(TransformDescriptor, angles) == 0x54 && offsetof(TransformDescriptor, child) == 0x6c);

struct BoundedObject {
    std::byte prefix[0x10];
    Bounds bounds;
};

struct CompiledEmpty {
    RendservRefCounted root;
    Table volatile archive;
    volatile Word type;
    volatile Bounds bounds;
};

static_assert(sizeof(CompiledEmpty) == 0x2c && offsetof(CompiledEmpty, archive) == 8 &&
              offsetof(CompiledEmpty, type) == 0xc && offsetof(CompiledEmpty, bounds) == 0x10);

// CompiledTransform, tables 10034D14, 10034D0C, 10034CEC and 10034CE8.
struct CompiledTransform {
    RendservRefCounted root;
    Table volatile archive;
    volatile Word type;
    volatile Bounds bounds;
    Table volatile transform_view;
    Table volatile delete_view;
    volatile Word word_34, word_38, word_3c;
    BoundedObject* volatile child;
    volatile Word translation[3];
    volatile float matrix[3][3];
};

struct CompiledStaticObject;

// CompiledTSO, tables 10034C70 and 10034C68.
struct CompiledTso {
    RendservRefCounted root;
    Table volatile archive;
    volatile Word type;
    volatile Bounds bounds;
    CompiledTransform* volatile transform;
    CompiledStaticObject* volatile source;
    std::byte tail[4];
};

struct TsoReferenceDescriptor {
    std::byte prefix[0x0c];
    double translation[3];
    double angles[3];
    std::byte unused[0x14];
    void* source;
};
static_assert(offsetof(TsoReferenceDescriptor, angles) == 0x24 &&
              offsetof(TsoReferenceDescriptor, source) == 0x50);

struct SceneNameLinks {
    volatile Word color;
    SceneNameLinks* volatile parent;
    SceneNameLinks* volatile left;
    SceneNameLinks* volatile right;
};

struct SceneNameTree {
    volatile Word count;
    SceneNameLinks end;
};

struct SceneLightList {
    volatile std::int32_t count, capacity, growth;
    void* memory;
};

// 100107F0 installs table 10034C34 and places the local tree at +0x0C.
struct SceneLoadBundle {
    ServiceRef refs;
    RendservRefCounted* volatile compiled;
    SceneNameTree names;
    SceneLightList lights;
};

// CompiledStaticObject, tables 10034C48 and 10034C40. Its +0x2C field
// holds the load bundle, not the CompiledTransform stored by CompiledTSO.
struct CompiledStaticObject {
    RendservRefCounted root;
    Table volatile interface_table;
    volatile Word type;
    volatile Bounds bounds;
    SceneLoadBundle* volatile bundle;
};

// CompiledGfxObject, tables 10034BF0 and 10034BE0.
struct CompiledGfxObject {
    Table volatile table;
    ServiceRef refs;
    void* volatile callback_0c;
    void* volatile callback_10;
    std::byte storage[0x420];
    volatile Word state_434;
    SceneLoadBundle* volatile bundle;
    void* volatile provider;
    CompiledTransform* volatile transform;
};

// 10013130 tests the type word at the embedded named entry, not the root refcount.
struct NamedSceneEntry {
    Table table;
    Word type;
};

struct SceneNameNode {
    SceneNameLinks links;
    char key[0x20];
    NamedSceneEntry* item;
};
#pragma pack(pop)

static_assert(sizeof(SceneLink) == 8 && offsetof(SceneLink, next) == 4);
static_assert(sizeof(SceneListNode) == 0x0c && offsetof(SceneListNode, object) == 8);
static_assert(sizeof(SceneList) == 0x0c && offsetof(SceneList, count) == 8);
static_assert(sizeof(Scene) == 0x24042 && offsetof(Scene, tsos) == 0x23f76 &&
              offsetof(Scene, details) == 0x23f96);
static_assert(sizeof(SceneNameTree) == 0x14 && offsetof(SceneNameTree, end) == 4);
static_assert(sizeof(SceneNameLinks) == 0x10 && sizeof(SceneLightList) == 0x10);
static_assert(sizeof(SceneLoadBundle) == 0x30 && offsetof(SceneLoadBundle, names) == 0x0c &&
              offsetof(SceneLoadBundle, lights) == 0x20);
static_assert(sizeof(CompiledStaticObject) == 0x30 && offsetof(CompiledStaticObject, interface_table) == 8 &&
              offsetof(CompiledStaticObject, bounds) == 0x10 && offsetof(CompiledStaticObject, bundle) == 0x2c);
static_assert(sizeof(CompiledGfxObject) == 0x444 &&
              offsetof(CompiledGfxObject, refs) == 4 && offsetof(CompiledGfxObject, callback_0c) == 0xc &&
              offsetof(CompiledGfxObject, callback_10) == 0x10 && offsetof(CompiledGfxObject, state_434) == 0x434 &&
              offsetof(CompiledGfxObject, bundle) == 0x438 && offsetof(CompiledGfxObject, provider) == 0x43c &&
              offsetof(CompiledGfxObject, transform) == 0x440);
static_assert(sizeof(Bounds) == 0x1c && offsetof(Bounds, valid) == 0x18 &&
              offsetof(BoundedObject, bounds) == 0x10);
static_assert(sizeof(CompiledTransform) == 0x74 && offsetof(CompiledTransform, transform_view) == 0x2c &&
              offsetof(CompiledTransform, delete_view) == 0x30 && offsetof(CompiledTransform, word_38) == 0x38 &&
              offsetof(CompiledTransform, child) == 0x40 && offsetof(CompiledTransform, translation) == 0x44 &&
              offsetof(CompiledTransform, matrix) == 0x50);
static_assert(sizeof(CompiledTso) == 0x38 && offsetof(CompiledTso, archive) == 8 &&
              offsetof(CompiledTso, transform) == 0x2c && offsetof(CompiledTso, source) == 0x30);
static_assert(sizeof(NamedSceneEntry) == 8 && offsetof(NamedSceneEntry, type) == 4);
static_assert(sizeof(SceneNameNode) == 0x34 && offsetof(SceneNameNode, key) == 0x10 &&
              offsetof(SceneNameNode, item) == 0x30);

std::uintptr_t address(const void* pointer) { return reinterpret_cast<std::uintptr_t>(pointer); }

constexpr auto scene_interface_offset = offsetof(CompiledTso, archive);

RendservRefCounted* root_from_view(void* view) {
    return view ? reinterpret_cast<RendservRefCounted*>(address(view) - scene_interface_offset) : nullptr;
}

CompiledTso* tso_from_view(void* view) {
    return reinterpret_cast<CompiledTso*>(root_from_view(view));
}

// 10025F00 / 10026000. A matched node releases its object even when count is zero.
Word remove_from_scene_list(SceneList& list, RendservRefCounted* object) {
    for (auto* link = list.end.next; link != &list.end; link = link->next) {
        auto* const node = reinterpret_cast<SceneListNode*>(link);
        if (node->object != object) continue;
        if (list.count != 0) {
            auto* const previous = link->previous;
            auto* const next = link->next;
            link->next = nullptr;
            previous->next = next;
            next->previous = previous;
            link->previous = nullptr;
            ::_memFree(node);
            list.count = list.count - 1u;
        }
        rendserv_ref_release_10005260(object);
        return 1;
    }
    return 0;
}

// 10025F80 / 10005590 / 10027570. Save the insertion position before the RTS call.
Word add_to_scene_list(SceneList& list, RendservRefCounted* object) {
    auto* const position = list.end.next;
    void* allocation = nullptr;
    if (static_cast<int>(::_memAlloc(&allocation, sizeof(SceneListNode))) == 0 || !allocation) return 0;
    auto* const node = ::new (allocation) SceneListNode{{nullptr, nullptr}, object};
    node->link.next = position;
    auto* const previous = position->previous;
    node->link.previous = previous;
    previous->next = &node->link;
    const auto count = list.count;
    position->previous = &node->link;
    list.count = count + 1u;
    rendserv_ref_retain_10005290(object);
    return 1;
}

// 100281C9..1002820F (the distinct-input branch of 10028170).
void rotate_corner(const volatile float (&matrix)[3][3], float x, float y, float z,
                   volatile float (&result)[3]) {
    result[0] = static_cast<float>((static_cast<long double>(matrix[0][1]) * y +
                                    static_cast<long double>(matrix[0][2]) * z) +
                                   static_cast<long double>(matrix[0][0]) * x);
    result[1] = static_cast<float>((static_cast<long double>(matrix[1][1]) * y +
                                    static_cast<long double>(matrix[1][0]) * x) +
                                   static_cast<long double>(matrix[1][2]) * z);
    result[2] = static_cast<float>((static_cast<long double>(matrix[2][1]) * y +
                                    static_cast<long double>(matrix[2][0]) * x) +
                                   static_cast<long double>(matrix[2][2]) * z);
}

RendservDescriptorRegistration empty_descriptor_10042aec;
volatile std::uint8_t empty_exit_guard_10057396;

const void* const empty_archive_table_10035118[]{
    reinterpret_cast<const void*>(rendserv_control_retain_secondary_10014280),
    reinterpret_cast<const void*>(rendserv_control_release_secondary_10014290),
};

const char* __fastcall empty_name_10017140() { return "CompiledShape"; }
CompiledEmpty* __fastcall empty_self_10017130(CompiledEmpty* shape) { return shape; }

CompiledEmpty* __fastcall delete_empty_10017150(CompiledEmpty* shape, void*, Word flags) {
    shape->archive = empty_archive_table_10035118;
    shape->root.table = rendserv_control_table_10034a00;
    if (flags & 1) ::_memFree(shape);
    return shape;
}

const void* const empty_shape_table_10035120[]{
    reinterpret_cast<const void*>(empty_name_10017140),
    reinterpret_cast<const void*>(delete_empty_10017150),
    reinterpret_cast<const void*>(empty_self_10017130),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_ignore_word_10026f50),
};

RendservRefCounted* __cdecl compile_empty_10016d60(void*) {
    void* storage = nullptr;
    if (static_cast<int>(::_memAlloc(&storage, sizeof(CompiledEmpty))) == 0 || !storage)
        return nullptr;
    auto* const shape = ::new (storage) CompiledEmpty;
    shape->root.references = 1;
    shape->archive = rendserv_control_table_10034a70;
    shape->type = 0;
    for (auto& value : shape->bounds.lower) value = 0.0f;
    for (auto& value : shape->bounds.upper) value = 0.0f;
    shape->bounds.valid = 0;
    shape->root.table = empty_shape_table_10035120;
    shape->archive = empty_archive_table_10035118;
    shape->type = 8;
    return &shape->root;
}

SceneLoadBundle* active_bundle() {
    return static_cast<SceneLoadBundle*>(rendserv_active_scene_bundle_10042ad4);
}

template<class Result, class... Args>
Result call_scene_method(void* object, unsigned slot, Args... args) {
    const auto* table = *static_cast<Table volatile*>(object);
    return reinterpret_cast<Result (__thiscall*)(void*, Args...)>(const_cast<void*>(table[slot]))(object, args...);
}

volatile std::uint8_t scene_name_node_guard_100573f5;
volatile std::uint8_t scene_heap_node_guard_100521f0;

void rotate_scene_name(SceneNameLinks& node, bool left) {
    auto* const replacement = left ? node.right : node.left;
    auto* const crossed = left ? replacement->left : replacement->right;
    (left ? node.right : node.left) = crossed;
    if (crossed) crossed->parent = &node;
    auto* const parent = node.parent;
    replacement->parent = parent;
    (parent->left == &node ? parent->left : parent->right) = replacement;
    (left ? replacement->left : replacement->right) = &node;
    node.parent = replacement;
}

void repair_scene_name_tree(SceneNameLinks& end, SceneNameLinks* node) {
    node->color = 1;
    while (node->parent != &end && node->parent->color == 1) {
        auto* parent = node->parent;
        auto* const grandparent = parent->parent;
        const bool on_left = grandparent->left == parent;
        auto* const uncle = on_left ? grandparent->right : grandparent->left;
        if (uncle && uncle->color == 1) {
            parent->color = 0;
            uncle->color = 0;
            grandparent->color = 1;
            node = grandparent;
            continue;
        }
        if (node == (on_left ? parent->right : parent->left)) {
            node = parent;
            rotate_scene_name(*node, on_left);
            parent = node->parent;
        }
        parent->color = 0;
        grandparent->color = 1;
        rotate_scene_name(*grandparent, !on_left);
    }
    end.left->color = 0;
}

// 10014740. An equal key goes right; the tree does not own the item.
SceneNameLinks* insert_scene_name(SceneNameTree& tree, const char* key, NamedSceneEntry* item) {
    const auto saved = scene_name_node_guard_100573f5;
    if (!(saved & 1)) {
        scene_name_node_guard_100573f5 = static_cast<std::uint8_t>(saved | 1);
        rendserv_append_exit_10029169(rendserv_noop_10004e10);
    }
    void* allocation = nullptr;
    if (static_cast<int>(::_memAlloc(&allocation, sizeof(SceneNameNode))) == 0 || !allocation) return &tree.end;
    auto* const node = ::new (allocation) SceneNameNode;
    node->links = {0, nullptr, nullptr, nullptr};
    rendserv_copy_cache_key_10029540(node->key, key);
    node->item = item;
    auto* parent = &tree.end;
    bool left = true;
    for (auto* current = tree.end.left; current;) {
        parent = current;
        const auto* const entry = reinterpret_cast<SceneNameNode*>(current);
        left = std::strncmp(key, entry->key, sizeof entry->key) < 0;
        current = left ? current->left : current->right;
    }
    node->links.parent = parent;
    (left ? parent->left : parent->right) = &node->links;
    repair_scene_name_tree(tree.end, &node->links);
    tree.count = tree.count + 1;
    return &node->links;
}

void release_scene_tree_nodes(SceneNameTree& names, SceneNameLinks* node, volatile std::uint8_t& guard) {
    if (auto* left = node->left) release_scene_tree_nodes(names, left, guard);
    auto* const right = node->right;
    node->left = nullptr;
    if (right) release_scene_tree_nodes(names, right, guard);
    const auto saved = guard;
    node->right = nullptr;
    if (!(saved & 1)) {
        guard = static_cast<std::uint8_t>(saved | 1);
        rendserv_append_exit_10029169(rendserv_noop_10004e10);
        if (!(guard & 1)) {
            guard = static_cast<std::uint8_t>(guard | 1);
            rendserv_append_exit_10029169(rendserv_noop_10004e10);
        }
    }
    ::_memFree(node);
    names.count = names.count - 1;
}

void clear_scene_tree(SceneNameTree& tree, volatile std::uint8_t& guard) {
    if (auto* root = tree.end.left) release_scene_tree_nodes(tree, root, guard);
    tree.end.left = nullptr;
    tree.count = 0;
}

extern const void* const scene_bundle_table_10034c34[3];
extern const void* const compiled_static_archive_table_10034c40[2];
extern const void* const compiled_static_table_10034c48[8];

SceneLoadBundle* __fastcall delete_bundle_100140b0(SceneLoadBundle* bundle, void*, Word flags) {
    bundle->refs.table = scene_bundle_table_10034c34;
    rendserv_ref_release_10005260(bundle->compiled);
    bundle->compiled = nullptr;
    auto& lights = bundle->lights;
    while (lights.count != 0) {
        auto** objects = static_cast<void**>(lights.memory);
        auto* const light = objects[0];
        const auto remaining = lights.count - 1;
        if (remaining > 0) std::memmove(objects, objects + 1, static_cast<Word>(remaining) * sizeof(void*));
        lights.count = remaining;
        call_scene_method<void>(light, 1);
    }
    if (lights.memory) {
        ::_memFree(lights.memory);
        lights.memory = nullptr;
        lights.count = 0;
        lights.capacity = 0;
    }
    clear_scene_tree(bundle->names, scene_name_node_guard_100573f5);
    bundle->refs.table = rendserv_ref_base_10034430;
    if (flags & 1) ::_memFree(bundle);
    return bundle;
}

const void* const scene_bundle_table_10034c34[]{
    reinterpret_cast<const void*>(rendserv_service_ref_retain_100050f0),
    reinterpret_cast<const void*>(rendserv_service_ref_release_10005100),
    reinterpret_cast<const void*>(delete_bundle_100140b0),
};

const char* __fastcall static_name_10014240() { return "CompiledStaticObject"; }
CompiledStaticObject* __fastcall static_self_1000f2e0(CompiledStaticObject* object) { return object; }

CompiledStaticObject* __fastcall delete_static_10014250(CompiledStaticObject* object, void*, Word flags) {
    auto* const bundle = object->bundle;
    object->root.table = compiled_static_table_10034c48;
    object->interface_table = compiled_static_archive_table_10034c40;
    call_scene_method<void>(bundle, 1);
    object->bundle = nullptr;
    object->root.table = rendserv_control_table_10034a00;
    if (flags & 1) ::_memFree(object);
    return object;
}

const void* const compiled_static_archive_table_10034c40[]{
    reinterpret_cast<const void*>(rendserv_control_retain_secondary_10014280),
    reinterpret_cast<const void*>(rendserv_control_release_secondary_10014290),
};

const void* const compiled_static_table_10034c48[]{
    reinterpret_cast<const void*>(static_name_10014240),
    reinterpret_cast<const void*>(delete_static_10014250),
    reinterpret_cast<const void*>(static_self_1000f2e0),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_ignore_word_10026f50),
};

CompiledStaticObject* initialize_static_10010df0(void* storage) {
    auto* const object = ::new (storage) CompiledStaticObject;
    object->root.references = 1;
    object->interface_table = rendserv_control_table_10034a70;
    object->type = 0;
    for (auto& value : object->bounds.lower) value = 0.0f;
    for (auto& value : object->bounds.upper) value = 0.0f;
    object->bounds.valid = 0;
    object->bundle = nullptr;
    object->root.table = compiled_static_table_10034c48;
    object->interface_table = compiled_static_archive_table_10034c40;
    return object;
}

SceneLoadBundle* initialize_bundle_10010831(void* storage) {
    auto* const bundle = ::new (storage) SceneLoadBundle;
    bundle->refs.count = 1;
    bundle->refs.table = rendserv_ref_base_10034430;
    bundle->compiled = nullptr;
    bundle->names.count = 0;
    auto& end = bundle->names.end;
    end.color = 0;
    end.parent = nullptr;
    end.left = nullptr;
    end.right = nullptr;
    end.parent = &end;
    bundle->lights.count = 0;
    bundle->lights.capacity = 4;
    bundle->lights.growth = 4;
    if (static_cast<int>(::_memAlloc(&bundle->lights.memory, 4 * sizeof(void*))) == 0)
        bundle->lights.memory = nullptr;
    return bundle;
}

} // namespace

extern "C" void __fastcall rendserv_clear_scene_named_tree_10014980(void* tree) {
    clear_scene_tree(*static_cast<SceneNameTree*>(tree), scene_name_node_guard_100573f5);
}

// 10012F70 inserts into the active load bundle's selected name tree.
extern "C" Word __fastcall rendserv_publish_scene_name_10012f70(void*, void*, const char* name, void* item) {
    char key[0x20];
    rendserv_copy_cache_key_10029540(key, name);
    auto& tree = *static_cast<SceneNameTree*>(rendserv_scene_names_10042ad8);
    auto* const inserted = insert_scene_name(tree, key, static_cast<NamedSceneEntry*>(item));
    return inserted != &static_cast<SceneNameTree*>(rendserv_scene_names_10042ad8)->end;
}

extern "C" void* __fastcall rendserv_find_scene_name_10012fe0(void* bundle, void*, const char* name) {
    char key[0x20];
    rendserv_copy_cache_key_10029540(key, name);
    auto* tree = static_cast<SceneNameTree*>(rendserv_scene_names_10042ad8);
    if (!tree) tree = &static_cast<SceneLoadBundle*>(bundle)->names;
    if (!tree->count) return nullptr;
    const auto* const node = rendserv_find_cache_node_1001b660(tree, key);
    return node == &tree->end ? nullptr : static_cast<const SceneNameNode*>(node)->item;
}

extern "C" void __fastcall rendserv_clear_scene_heap_tree_100273b0(void* tree) {
    clear_scene_tree(*static_cast<SceneNameTree*>(tree), scene_heap_node_guard_100521f0);
}

namespace {

bool has_archive_bound(const volatile double& value) {
    constexpr double zero = 0.0;
    std::uint16_t status;
    __asm__ volatile("fldl %1; fcompl %2; fnstsw %%ax"
                     : "=a"(status) : "m"(value), "m"(zero) : "st");
    return (status & 0x4400u) != 0x4000u;
}

bool lower_exceeds_upper(long double lower, float upper) {
    std::uint16_t status;
    __asm__ volatile("fcoms %2; fnstsw %%ax" : "=a"(status) : "t"(lower), "m"(upper));
    return (status & 0x4100u) == 0;
}

} // namespace

// 10013710. All six zero words mean no bounds. Compare each low value before rounding it.
extern "C" void __fastcall rendserv_copy_archive_bounds_10013710(
    void* destination, void*, const void* source) {
    auto& output = *static_cast<Bounds*>(destination);
    const auto& input = *static_cast<const volatile ArchiveBounds*>(source);
    output.valid = 0;
    bool valid = false;
    for (unsigned axis = 0; axis != 3 && !valid; ++axis) valid = has_archive_bound(input.lower[axis]);
    for (unsigned axis = 0; axis != 3 && !valid; ++axis) valid = has_archive_bound(input.upper[axis]);
    if (!valid) return;
    output.valid = 1;
    using nr2003::core::binding_store_float;
    for (unsigned axis = 0; axis != 3; ++axis) {
        const auto lower = static_cast<long double>(input.lower[axis]);
        binding_store_float(&output.lower[axis], lower);
        float upper;
        binding_store_float(&upper, input.upper[axis]);
        const bool swap_ends = lower_exceeds_upper(lower, upper);
        output.upper[axis] = upper;
        if (swap_ends) {
            binding_store_float(&output.upper[axis], lower);
            output.lower[axis] = upper;
        }
    }
}

extern "C" void __cdecl rendserv_register_empty_descriptor_10014e00() {
    rendserv_register_descriptor(&empty_descriptor_10042aec, "EmptyDescriptor", compile_empty_10016d60);
}

extern "C" void __cdecl rendserv_empty_descriptor_init_10016ca0() {
    const auto guard = empty_exit_guard_10057396;
    if (!(guard & 1)) empty_exit_guard_10057396 = static_cast<std::uint8_t>(guard | 1);
    rendserv_append_exit_10029169(rendserv_noop_10004e10);
}

// The point-light compiler retains before growing the active load list.
extern "C" bool __cdecl rendserv_scene_attach_point_light(void* light) {
    if (!active_bundle()) return false;
    call_scene_method<void>(light, 0);
    auto& lights = active_bundle()->lights;
    if (lights.count >= lights.capacity) {
        const Word capacity = static_cast<Word>(lights.capacity) + static_cast<Word>(lights.growth);
        void* replacement = nullptr;
        if (static_cast<int>(::_memAlloc(&replacement, capacity * sizeof(void*))) == 0) return true;
        lights.capacity = static_cast<std::int32_t>(static_cast<Word>(lights.capacity) + static_cast<Word>(lights.growth));
        if (lights.count > 0)
            std::memcpy(replacement, lights.memory, static_cast<Word>(lights.count) * sizeof(void*));
        if (lights.memory) ::_memFree(lights.memory);
        lights.memory = replacement;
    }
    const auto index = static_cast<Word>(lights.count);
    const auto slot = address(lights.memory) + index * sizeof(void*);
    if (slot) *reinterpret_cast<void**>(slot) = light;
    lights.count = static_cast<std::int32_t>(index + 1u);
    return true;
}

extern "C" Word __fastcall rendserv_compile_static_object_100107f0(
    RendservRenderer* renderer, void*, void* descriptor, void** output, Word, Word, Word reset) {
    call_scene_method<const char*>(descriptor, 1);
    auto* const previous_names = rendserv_scene_names_10042ad8;
    void* volatile* const published = output;
    void* storage = nullptr;
    if (static_cast<int>(::_memAlloc(&storage, sizeof(SceneLoadBundle))) != 0 && storage) {
        auto* const bundle = initialize_bundle_10010831(storage);
        rendserv_scene_names_10042ad8 = &bundle->names;
        bundle->refs.table = scene_bundle_table_10034c34;
        rendserv_active_scene_bundle_10042ad4 = bundle;
        if (previous_names) rendserv_scene_names_10042ad8 = previous_names;

        auto* compiled = rendserv_compile_descriptor_10005130(descriptor);
        if (static_cast<std::uint8_t>(reset)) {
            rendserv_descriptor_cache_reset_100108a7();
            rendserv_scene_names_10042ad8 = nullptr;
        }
        if (compiled) compiled = call_scene_method<RendservRefCounted*>(compiled, 2);
        rendserv_notify_active_100061c0(renderer);
        if (compiled) {
            active_bundle()->compiled = compiled;
            if (static_cast<int>(::_memAlloc(&storage, sizeof(CompiledStaticObject))) != 0 && storage) {
                auto* const object = initialize_static_10010df0(storage);
                object->bundle = active_bundle();
                *published = const_cast<Table*>(&object->interface_table);
                rendserv_active_scene_bundle_10042ad4 = nullptr;
                return 1;
            }
        }
        call_scene_method<void>(active_bundle(), 1);
    }
    rendserv_active_scene_bundle_10042ad4 = nullptr;
    *published = nullptr;
    return 0;
}

extern "C" Word __fastcall rendserv_compile_track_detail_10010a50(
    RendservRenderer* renderer, void*, void* descriptor, void** output, Word reset) {
    constexpr char name[] = "TrackDetailDescriptor"; // 1003E5D4
    if (std::memcmp(call_scene_method<const char*>(descriptor, 1), name, sizeof name) != 0) return 0;
    auto* const compiled = rendserv_compile_descriptor_10005130(descriptor);
    if (static_cast<std::uint8_t>(reset)) rendserv_descriptor_cache_reset_10010a90();
    rendserv_notify_active_100061c0(renderer);
    *output = compiled ? reinterpret_cast<std::byte*>(compiled) + 8 : nullptr;
    return compiled != nullptr;
}

namespace {

RendservDescriptorRegistration tso_descriptor_10042a28;

RendservRefCounted* __cdecl compile_tso_descriptor_10014020(void* descriptor) {
    void* child;
    std::memcpy(&child, static_cast<std::byte*>(descriptor) + 0x15, sizeof child);
    auto* const renderer = rendserv_active_renderer_10042244;
    using Compile = Word (__thiscall*)(RendservRenderer*, void*, void**, Word, Word, Word);
    const auto compile = reinterpret_cast<Compile>(const_cast<void*>(renderer->table[72]));
    void* view = nullptr;
    if (compile(renderer, child, &view, 0, 1, 0) != 1) return nullptr;
    return root_from_view(view);
}

} // namespace

extern "C" void __cdecl rendserv_register_tso_descriptor_10010260() {
    rendserv_register_descriptor(&tso_descriptor_10042a28, "TSODescriptor", compile_tso_descriptor_10014020);
}

extern "C" volatile float* __cdecl rendserv_quaternion_matrix_10028290(
    volatile float* matrix, const volatile float* quaternion) {
    set_renderer_quaternion_matrix(matrix, quaternion);
    return matrix;
}

extern "C" volatile float* __cdecl rendserv_normalize_quaternion_10028440(volatile float* quaternion) {
    const long double w = quaternion[3], z = quaternion[2], y = quaternion[1], x = quaternion[0];
    const auto norm = __builtin_elementwise_sqrt(((x * x + y * y) + z * z) + w * w);
    const auto inverse = 1.0L / norm;
    for (unsigned i = 0; i < 4; ++i) quaternion[i] = static_cast<float>(inverse * quaternion[i]);
    return quaternion;
}

extern "C" Word __cdecl rendserv_multiply_quaternion_100284a0(
    volatile float* output, const volatile float* a, const volatile float* b) {
    const auto real_product = static_cast<long double>(b[3]) * a[3];
    const auto zz = static_cast<long double>(a[2]) * b[2];
    const auto yy = static_cast<long double>(b[1]) * a[1];
    const auto xx = static_cast<long double>(a[0]) * b[0];
    const float real = static_cast<float>(real_product - ((zz + yy) + xx));
    const long double bw = b[3];
    const volatile float scaled_a[3]{static_cast<float>(bw * a[0]), static_cast<float>(bw * a[1]),
                                     static_cast<float>(bw * a[2])};
    volatile float cross[3];
    const auto z_ab = static_cast<long double>(b[1]) * a[0];
    const auto z_ba = static_cast<long double>(a[1]) * b[0];
    cross[2] = static_cast<float>(z_ab - z_ba);
    const auto x_ab = static_cast<long double>(a[1]) * b[2];
    const auto x_ba = static_cast<long double>(a[2]) * b[1];
    cross[0] = static_cast<float>(x_ab - x_ba);
    const auto y_ab = static_cast<long double>(a[2]) * b[0];
    const auto y_ba = static_cast<long double>(a[0]) * b[2];
    cross[1] = static_cast<float>(y_ab - y_ba);

    const long double aw = a[3];
    for (unsigned i = 0; i < 3; ++i) output[i] = static_cast<float>(aw * b[i]);
    auto accumulate = [output](const volatile float (&part)[3]) {
        const auto x = static_cast<long double>(output[0]) + part[0];
        const auto y = static_cast<long double>(output[1]) + part[1];
        const auto z = static_cast<long double>(output[2]) + part[2];
        output[0] = static_cast<float>(x);
        output[1] = static_cast<float>(y);
        output[2] = static_cast<float>(z);
    };
    accumulate(scaled_a);
    accumulate(cross);
    output[3] = real;
    Word bits;
    std::memcpy(&bits, &real, sizeof bits);
    return bits;
}

extern "C" volatile float* __fastcall rendserv_set_transform_quaternion_100124c0(
    void* view, void*, float w, float x, float y, float z) {
    const float quaternion[4]{x, y, z, w};
    return rendserv_quaternion_matrix_10028290(
        reinterpret_cast<volatile float*>(address(view) + 0x24), quaternion);
}

extern "C" void __cdecl rendserv_matrix_to_angles_10028910(
    volatile float* yaw, volatile float* pitch, volatile float* roll, const volatile float* matrix) {
    get_renderer_matrix_angles(yaw, pitch, roll, matrix);
}

extern "C" void __fastcall rendserv_get_transform_angles_100124a0(
    const void* view, void*, float* yaw, float* pitch, float* roll) {
    rendserv_matrix_to_angles_10028910(
        yaw, pitch, roll, reinterpret_cast<const volatile float*>(address(view) + 0x24));
}

extern "C" void* __cdecl rendserv_euler_matrix_10028370(void* output, float yaw, float pitch, float roll) {
    return set_renderer_euler_matrix(output, yaw, pitch, roll);
}

extern "C" void* __fastcall rendserv_set_transform_angles_10012480(
    void* view, void*, float yaw, float pitch, float roll) {
    return rendserv_euler_matrix_10028370(
        reinterpret_cast<void*>(address(view) + 0x24), yaw, pitch, roll);
}

namespace {

constexpr auto transform_view_offset = offsetof(CompiledTransform, transform_view);

CompiledTransform* transform_from_view(void* view) {
    return reinterpret_cast<CompiledTransform*>(address(view) - transform_view_offset);
}

void* child_archive(BoundedObject* child) {
    return reinterpret_cast<void*>(address(child) + scene_interface_offset);
}

RendservRefCounted* child_root(BoundedObject* child) {
    return reinterpret_cast<RendservRefCounted*>(child);
}

} // namespace

extern "C" void __fastcall rendserv_set_transform_translation_10012460(void* view, void*, Word x, Word y, Word z) {
    auto& words = transform_from_view(view)->translation;
    words[0] = x;
    words[1] = y;
    words[2] = z;
}

extern "C" void __fastcall rendserv_set_transform_words_10014370(void* view, void*, Word first, Word second) {
    auto* const transform = transform_from_view(view);
    transform->word_38 = first;
    transform->word_3c = second;
}

extern "C" void __fastcall rendserv_get_transform_translation_10014390(void* view, void*, volatile Word* output) {
    const auto& words = transform_from_view(view)->translation;
    output[0] = words[0];
    output[1] = words[1];
    output[2] = words[2];
}

extern "C" void* __fastcall rendserv_retain_transform_child_100143b0(void* view) {
    auto* const transform = transform_from_view(view);
    call_scene_method<void>(child_archive(transform->child), 0);
    auto* const child = transform->child;
    return child ? child_archive(child) : nullptr;
}

extern "C" void __fastcall rendserv_set_transform_child_100143d0(void* view, void*, void* child) {
    auto* const transform = transform_from_view(view);
    auto* const root = reinterpret_cast<BoundedObject*>(root_from_view(child));
    call_scene_method<void>(child, 0);
    call_scene_method<void>(child_archive(transform->child), 1);
    transform->child = root;
}

namespace {

const char* __fastcall transform_name_10014400() { return "CompiledTransform"; }

CompiledTransform* __fastcall finalize_transform_1000f220(CompiledTransform* transform) {
    if (auto* const child = transform->child) {
        auto* const finalized = call_scene_method<BoundedObject*>(child, 2);
        transform->child = finalized;
        if (!finalized) {
            rendserv_ref_release_10005260(&transform->root);
            return nullptr;
        }
    }
    return transform;
}

void __fastcall forward_transform_word_10012540(CompiledTransform* transform, void*, Word word) {
    if (auto* const child = transform->child) call_scene_method<void>(child, 7, word);
}

extern const void* const transform_root_table_10034d14[8];
extern const void* const transform_delete_table_10034ce8[1];

const void* const transform_archive_table_10034d0c[]{
    reinterpret_cast<const void*>(rendserv_control_retain_secondary_10014280),
    reinterpret_cast<const void*>(rendserv_control_release_secondary_10014290),
};

const void* const transform_view_table_10034cec[]{
    reinterpret_cast<const void*>(rendserv_set_transform_translation_10012460),
    reinterpret_cast<const void*>(rendserv_set_transform_words_10014370),
    reinterpret_cast<const void*>(rendserv_set_transform_angles_10012480),
    reinterpret_cast<const void*>(rendserv_set_transform_quaternion_100124c0),
    reinterpret_cast<const void*>(rendserv_get_transform_angles_100124a0),
    reinterpret_cast<const void*>(rendserv_get_transform_translation_10014390),
    reinterpret_cast<const void*>(rendserv_retain_transform_child_100143b0),
    reinterpret_cast<const void*>(rendserv_set_transform_child_100143d0),
};

void set_transform_tables(CompiledTransform& transform) {
    transform.root.table = transform_root_table_10034d14;
    transform.archive = transform_archive_table_10034d0c;
    transform.transform_view = transform_view_table_10034cec;
    transform.delete_view = transform_delete_table_10034ce8;
}

// 10014410 calls the destructor at 10012550 before testing the delete flag.
CompiledTransform* __fastcall delete_transform_10014410(CompiledTransform* transform, void*, Word flags) {
    auto* const child = transform->child;
    set_transform_tables(*transform);
    rendserv_ref_release_10005260(child_root(child));
    transform->child = nullptr;
    transform->delete_view = rendserv_control_table_10034b54;
    transform->root.table = rendserv_control_table_10034a00;
    if (flags & 1) ::_memFree(transform);
    return transform;
}

CompiledTransform* __fastcall delete_transform_view_10014aa0(void* view, void*, Word flags) {
    return delete_transform_10014410(reinterpret_cast<CompiledTransform*>(
        address(view) - offsetof(CompiledTransform, delete_view)), nullptr, flags);
}

const void* const transform_delete_table_10034ce8[]{reinterpret_cast<const void*>(delete_transform_view_10014aa0)};
const void* const transform_root_table_10034d14[]{
    reinterpret_cast<const void*>(transform_name_10014400),
    reinterpret_cast<const void*>(delete_transform_10014410),
    reinterpret_cast<const void*>(finalize_transform_1000f220),
    reinterpret_cast<const void*>(rendserv_noop_10004e10), // 10012530
    reinterpret_cast<const void*>(rendserv_noop_10004e10), // 10012500
    reinterpret_cast<const void*>(rendserv_noop_10004e10), // 10012520
    reinterpret_cast<const void*>(rendserv_noop_10004e10), // 10012510
    reinterpret_cast<const void*>(forward_transform_word_10012540),
};

const void* const transform_base_table_10034d34[]{
    reinterpret_cast<const void*>(rendserv_pure_call_10029160), reinterpret_cast<const void*>(rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(rendserv_pure_call_10029160), reinterpret_cast<const void*>(rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(rendserv_pure_call_10029160), reinterpret_cast<const void*>(rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(rendserv_pure_call_10029160), reinterpret_cast<const void*>(rendserv_pure_call_10029160),
};

template<class Object>
void initialize_compiled_bounds(Object& object) {
    object.root.references = 1;
    object.archive = rendserv_control_table_10034a70;
    object.type = 0;
    for (auto& value : object.bounds.lower) value = 0.0f;
    for (auto& value : object.bounds.upper) value = 0.0f;
    object.bounds.valid = 0;
}

CompiledTransform* initialize_transform_100121f0(void* storage) {
    auto* const transform = ::new (storage) CompiledTransform;
    initialize_compiled_bounds(*transform);
    transform->transform_view = transform_base_table_10034d34;
    transform->word_34 = 0;
    transform->delete_view = rendserv_control_table_10034b54;
    transform->word_38 = 0;
    transform->word_3c = 0;
    transform->child = nullptr;
    for (auto& value : transform->translation) value = 0;
    set_transform_tables(*transform);
    rendserv_euler_matrix_10028370(reinterpret_cast<void*>(
        address(transform) + offsetof(CompiledTransform, matrix)), 0, 0, 0);
    return transform;
}

RendservDescriptorRegistration transform_descriptor_100429a8;

long double box_surface(const volatile Bounds& bounds, bool round_z) {
    const auto x = static_cast<long double>(bounds.upper[0]) - bounds.lower[0];
    const auto y = static_cast<long double>(bounds.upper[1]) - bounds.lower[1];
    auto z = static_cast<long double>(bounds.upper[2]) - bounds.lower[2];
    if (round_z) {
        float rounded;
        nr2003::core::binding_store_float(&rounded, z);
        z = rounded;
    }
    return (z * y + z * x) + y * x;
}

bool smaller_transform_bounds(const Bounds& bounds, const volatile Bounds& child) {
    if (!child.valid) return true;
    const auto child_surface = box_surface(child, false);
    const auto proposed_surface = box_surface(bounds, true);
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status)
                     : "t"(proposed_surface), "u"(child_surface) : "st", "st(1)");
    return (status & 0x0500u) == 0x0100u;
}

// 10013FF0 -> 10012270. The child owns the best available bounds.
RendservRefCounted* __cdecl compile_transform_descriptor_10012270(void* descriptor) {
    auto& input = *static_cast<const volatile TransformDescriptor*>(descriptor);
    void* storage = nullptr;
    if (static_cast<int>(::_memAlloc(&storage, sizeof(CompiledTransform))) == 0 || !storage) return nullptr;
    auto* const transform = initialize_transform_100121f0(storage);
    if (const auto* name = input.name) {
        auto* const named = reinterpret_cast<std::byte*>(transform) + offsetof(CompiledTransform, delete_view);
        if (rendserv_publish_scene_name_10012f70(active_bundle(), nullptr, name, named) != 1) {
            rendserv_ref_release_10005260(&transform->root);
            return nullptr;
        }
    }
    if (!input.child) {
        rendserv_ref_release_10005260(&transform->root);
        return nullptr;
    }
    using nr2003::core::binding_store_float;
    float x, y, z;
    binding_store_float(&z, input.translation[2]);
    binding_store_float(&y, input.translation[1]);
    binding_store_float(&x, input.translation[0]);
    auto* const view = reinterpret_cast<std::byte*>(transform) + transform_view_offset;
    call_scene_method<void>(view, 0, __builtin_bit_cast(Word, x), __builtin_bit_cast(Word, y), __builtin_bit_cast(Word, z));
    float yaw, pitch, roll;
    binding_store_float(&yaw, input.angles[0]);
    binding_store_float(&pitch, input.angles[1]);
    binding_store_float(&roll, input.angles[2]);
    call_scene_method<void*>(view, 2, yaw, pitch, roll);
    rendserv_euler_matrix_10028370(const_cast<float*>(transform->matrix[0]), yaw, pitch, roll);
    const auto depth = rendserv_descriptor_depth_1003e4fc + 1;
    if (depth >= 32) {
        rendserv_ref_release_10005260(&transform->root);
        return nullptr;
    }
    rendserv_descriptor_depth_1003e4fc = depth;
    auto* const child = rendserv_compile_descriptor_10005130(input.child);
    transform->child = reinterpret_cast<BoundedObject*>(child);
    rendserv_descriptor_depth_1003e4fc = rendserv_descriptor_depth_1003e4fc - 1;
    if (!child) {
        rendserv_ref_release_10005260(&transform->root);
        return nullptr;
    }
    transform->type = transform->type | *reinterpret_cast<const volatile Word*>(address(child) + 0xc);
    Bounds bounds{};
    rendserv_copy_archive_bounds_10013710(&bounds, nullptr, const_cast<const ArchiveBounds*>(&input.bounds));
    auto& child_bounds = transform->child->bounds;
    if (bounds.valid && smaller_transform_bounds(bounds, child_bounds)) {
        std::memcpy(&child_bounds, &bounds, offsetof(Bounds, valid));
        child_bounds.valid = 1;
    }
    transform->bounds.valid = 0;
    return &transform->root;
}

template<Word Type>
Word find_scene_entry(SceneLoadBundle* bundle, const char* name, void** output) {
    constexpr std::uintptr_t root_offset = Type == 0 ? 0x30 : 0x2c;
    constexpr std::uintptr_t view_offset = Type == 0 ? 0x2c : 0x34;
    const auto* const item = static_cast<NamedSceneEntry*>(rendserv_find_scene_name_10012fe0(bundle, nullptr, name));
    void* volatile* const published = output;
    if (item && item->type == Type) {
        const auto root = address(item) - root_offset;
        auto* const view = root ? reinterpret_cast<void*>(root + view_offset) : nullptr;
        *published = view;
        if constexpr (Type == 2) call_scene_method<void>(view, 0);
        return 1;
    }
    *published = nullptr;
    return 0;
}

bool __fastcall default_provider_release_10004df0(void*) { return false; }
bool __fastcall default_provider_accept_100140a0(void*, void*, Word) { return true; }

const void* const default_provider_table_10034bcc[]{
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(default_provider_release_10004df0),
    reinterpret_cast<const void*>(rendserv_ignore_word_10026f50),
    reinterpret_cast<const void*>(default_provider_accept_100140a0),
    reinterpret_cast<const void*>(default_provider_accept_100140a0),
};

Table volatile default_provider_100429b4;

extern const void* const gfx_object_table_10034bf0[17];
extern const void* const gfx_object_lifetime_10034be0[3];

void release_scene_interface(void* object) {
    if (object) call_scene_method<void>(object, 1);
}

CompiledGfxObject* __fastcall delete_gfx_object_10014210(ServiceRef* refs, void*, Word flags) {
    auto* const object = reinterpret_cast<CompiledGfxObject*>(address(refs) - offsetof(CompiledGfxObject, refs));
    object->table = gfx_object_table_10034bf0;
    refs->table = gfx_object_lifetime_10034be0;
    call_scene_method<void>(object->provider, 1);
    object->provider = nullptr;
    release_scene_interface(object->callback_0c);
    object->callback_0c = nullptr;
    release_scene_interface(object->callback_10);
    object->callback_10 = nullptr;
    release_scene_interface(object->bundle);
    object->bundle = nullptr;
    auto* const transform = object->transform;
    rendserv_ref_release_10005260(transform ? &transform->root : nullptr);
    object->transform = nullptr;
    refs->table = rendserv_ref_base_10034430;
    if (flags & 1) ::_memFree(object);
    return object;
}

void replace_scene_interface(void* volatile& field, void* replacement) {
    if (replacement) call_scene_method<void>(replacement, 0);
    release_scene_interface(field);
    field = replacement;
}

void __fastcall set_gfx_provider_100140e0(CompiledGfxObject* object, void*, void* provider) {
    replace_scene_interface(object->provider, provider ? provider : const_cast<Table*>(&default_provider_100429b4));
}

void __fastcall set_gfx_callback_10014110(CompiledGfxObject* object, void*, void* callback) {
    replace_scene_interface(object->callback_0c, callback);
}

void* __fastcall get_gfx_callback_10005c20(CompiledGfxObject* object) { return object->callback_0c; }

void __fastcall set_gfx_callback_10014140(CompiledGfxObject* object, void*, void* callback) {
    replace_scene_interface(object->callback_10, callback);
}

Word __fastcall find_gfx_transform_10014170(CompiledGfxObject* object, void*, const char* name, void** output) {
    if (name) return find_scene_entry<0>(object->bundle, name, output);
    auto* const transform = object->transform;
    *output = transform ? const_cast<Table*>(&transform->transform_view) : nullptr;
    return 1;
}

template<Word Type>
Word __fastcall find_gfx_entry(CompiledGfxObject* object, void*, const char* name, void** output) {
    return find_scene_entry<Type>(object->bundle, name, output);
}

void __fastcall gfx_ignore_three_10026f40(void*, void*, Word, Word, Word) {}
void __fastcall gfx_ignore_two_10026f70(void*, void*, Word, Word) {}

void __fastcall forward_gfx_word_10013e10(CompiledGfxObject* object, void*, Word word) {
    if (auto* transform = object->transform) call_scene_method<void>(transform, 7, word);
}

const char* __fastcall gfx_name_10014200() { return "CompiledGfxObject"; }

CompiledGfxObject* allocate_gfx_object() {
    void* storage = nullptr;
    if (static_cast<int>(::_memAlloc(&storage, sizeof(CompiledGfxObject))) == 0 || !storage) return nullptr;
    auto* const object = ::new (storage) CompiledGfxObject;
    object->table = rendserv_service_base_10034370;
    object->refs.count = 1;
    object->refs.table = rendserv_ref_base_10034430;
    object->callback_0c = nullptr;
    object->callback_10 = nullptr;
    object->state_434 = 0;
    object->bundle = nullptr;
    object->provider = const_cast<Table*>(&default_provider_100429b4);
    object->transform = nullptr;
    object->table = gfx_object_table_10034bf0;
    object->refs.table = gfx_object_lifetime_10034be0;
    return object;
}

bool initialize_gfx_transform_10013da0(CompiledGfxObject* object, SceneLoadBundle* bundle) {
    object->bundle = bundle;
    void* storage = nullptr;
    auto* const transform = static_cast<int>(::_memAlloc(&storage, sizeof(CompiledTransform))) != 0 && storage
        ? initialize_transform_100121f0(storage) : nullptr;
    object->transform = transform;
    if (!transform) return false;
    auto* const child = bundle->compiled;
    transform->child = reinterpret_cast<BoundedObject*>(child);
    rendserv_ref_retain_10005290(child);
    object->transform->type = *reinterpret_cast<const volatile Word*>(address(child) + offsetof(CompiledEmpty, type));
    return true;
}

Word __fastcall clone_gfx_object_10013cc0(CompiledGfxObject* source, void*, void** output) {
    if (auto* copy = allocate_gfx_object()) {
        if (initialize_gfx_transform_10013da0(copy, source->bundle)) {
            call_scene_method<void>(copy, 3, source->provider);
            call_scene_method<void>(copy, 4, source->callback_0c);
            call_scene_method<void>(copy, 6, source->callback_10);
            call_scene_method<void>(source->bundle, 0);
            *output = copy;
            return 1;
        }
        // A failed clone never acquired its own bundle reference.
        copy->bundle = nullptr;
        call_scene_method<void>(copy, 1);
    }
    *output = nullptr;
    return 0;
}

const void* const gfx_object_table_10034bf0[]{
    reinterpret_cast<const void*>(add_service_ref_10004c60),
    reinterpret_cast<const void*>(release_service_ref_10004c70),
    reinterpret_cast<const void*>(clone_gfx_object_10013cc0),
    reinterpret_cast<const void*>(set_gfx_provider_100140e0),
    reinterpret_cast<const void*>(set_gfx_callback_10014110),
    reinterpret_cast<const void*>(get_gfx_callback_10005c20),
    reinterpret_cast<const void*>(set_gfx_callback_10014140),
    reinterpret_cast<const void*>(find_gfx_transform_10014170),
    reinterpret_cast<const void*>(find_gfx_entry<2>), // 100141C0
    reinterpret_cast<const void*>(find_gfx_entry<1>), // 100141D0
    reinterpret_cast<const void*>(find_gfx_entry<3>), // 100141E0
    reinterpret_cast<const void*>(find_gfx_entry<4>), // 100141F0
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(gfx_ignore_three_10026f40),
    reinterpret_cast<const void*>(gfx_ignore_two_10026f70),
    reinterpret_cast<const void*>(forward_gfx_word_10013e10),
    reinterpret_cast<const void*>(gfx_name_10014200),
};

const void* const gfx_object_lifetime_10034be0[]{
    reinterpret_cast<const void*>(add_gdi_ref_10027d90),
    reinterpret_cast<const void*>(release_gdi_ref_10027da0),
    reinterpret_cast<const void*>(delete_gfx_object_10014210),
};

extern const void* const tso_root_table_10034c70[8];

const void* const tso_archive_table_10034c68[]{
    reinterpret_cast<const void*>(rendserv_control_retain_secondary_10014280),
    reinterpret_cast<const void*>(rendserv_control_release_secondary_10014290),
};

const char* __fastcall tso_name_100142b0() { return "CompiledTSO"; }
CompiledTso* __fastcall tso_self_1000f2f0(CompiledTso* tso) { return tso; }
void __fastcall forward_tso_word_100142a0(CompiledTso* tso, void*, Word word) {
    call_scene_method<void>(tso->transform, 7, word);
}

// 100142C0 calls the destructor at 100111B0.
CompiledTso* __fastcall delete_tso_100142c0(CompiledTso* tso, void*, Word flags) {
    auto* const transform = tso->transform;
    tso->root.table = tso_root_table_10034c70;
    tso->archive = tso_archive_table_10034c68;
    rendserv_ref_release_10005260(reinterpret_cast<RendservRefCounted*>(transform));
    rendserv_ref_release_10005260(reinterpret_cast<RendservRefCounted*>(tso->source));
    tso->transform = nullptr;
    tso->source = nullptr;
    tso->root.table = rendserv_control_table_10034a00;
    if (flags & 1) ::_memFree(tso);
    return tso;
}

const void* const tso_root_table_10034c70[]{
    reinterpret_cast<const void*>(tso_name_100142b0),
    reinterpret_cast<const void*>(delete_tso_100142c0),
    reinterpret_cast<const void*>(tso_self_1000f2f0),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(forward_tso_word_100142a0),
};

CompiledTso* initialize_tso_10010ea0(void* storage) {
    auto* const tso = ::new (storage) CompiledTso;
    initialize_compiled_bounds(*tso);
    tso->transform = nullptr;
    tso->source = nullptr;
    tso->root.table = tso_root_table_10034c70;
    tso->archive = tso_archive_table_10034c68;
    return tso;
}

RendservDescriptorRegistration tso_reference_descriptor_100429c8;

bool place_reference_lights_10011010(const CompiledTransform& transform, const SceneLoadBundle& bundle) {
    const auto count = bundle.lights.count;
    auto* const* const lights = static_cast<void* const*>(bundle.lights.memory);
    bool complete = true;
    for (std::int32_t i = 0; i < count; ++i) {
        auto* const light = rendserv_copy_tso_point_light_10011010(lights[i]);
        if (!light) {
            complete = false;
            continue;
        }
        float position[3];
        call_scene_method<float*>(light, 5, position);
        volatile float rotated[3];
        rotate_corner(transform.matrix, position[0], position[1], position[2], rotated);
        for (unsigned axis = 0; axis < 3; ++axis) {
            nr2003::core::binding_store_float(position + axis, static_cast<long double>(rotated[axis]) +
                __builtin_bit_cast(float, static_cast<Word>(transform.translation[axis])));
        }
        call_scene_method<void>(light, 2, position[0], position[1], position[2]);
        call_scene_method<void>(rendserv_scene_light_sink_10042dc8, 57, light);
    }
    return complete;
}

RendservRefCounted* __cdecl compile_tso_reference_10010ee0(void* descriptor) {
    const auto& input = *static_cast<const TsoReferenceDescriptor*>(descriptor);
    auto* const source_root = rendserv_compile_descriptor_10005130(input.source);
    if (!source_root) return nullptr;
    void* storage = nullptr;
    if (!::_memAlloc(&storage, sizeof(CompiledTso)) || !storage) {
        rendserv_ref_release_10005260(source_root);
        return nullptr;
    }
    auto* const tso = initialize_tso_10010ea0(storage);
    auto* const source = reinterpret_cast<CompiledStaticObject*>(source_root);
    tso->source = source;
    if (!::_memAlloc(&storage, sizeof(CompiledTransform)) || !storage) {
        rendserv_ref_release_10005260(&tso->root);
        return nullptr;
    }
    auto* const transform = initialize_transform_100121f0(storage);
    tso->transform = transform;
    auto* const child = source->bundle->compiled;
    transform->child = reinterpret_cast<BoundedObject*>(child);
    rendserv_ref_retain_10005290(child);
    transform->type = *reinterpret_cast<const volatile Word*>(address(child) + offsetof(CompiledEmpty, type));

    auto* const view = reinterpret_cast<std::byte*>(transform) + transform_view_offset;
    using nr2003::core::binding_store_float;
    float x, y, z;
    binding_store_float(&z, input.translation[2]);
    binding_store_float(&y, input.translation[1]);
    binding_store_float(&x, input.translation[0]);
    call_scene_method<void>(view, 0, x, y, z);
    binding_store_float(&z, input.angles[2]);
    binding_store_float(&y, input.angles[1]);
    binding_store_float(&x, input.angles[0]);
    call_scene_method<void*>(view, 2, x, y, z);

    if (!rendserv_scene_light_sink_10042dc8 || place_reference_lights_10011010(*transform, *source->bundle))
        return &tso->root;
    rendserv_ref_release_10005260(&tso->root);
    return nullptr;
}

} // namespace

extern "C" void* __fastcall rendserv_initialize_transform_100121f0(void* storage) {
    return initialize_transform_100121f0(storage);
}

extern "C" void __fastcall rendserv_destroy_transform_10012550(void* storage) {
    delete_transform_10014410(static_cast<CompiledTransform*>(storage), nullptr, 0);
}

extern "C" void __cdecl rendserv_register_transform_descriptor_100101a0() {
    rendserv_register_descriptor(&transform_descriptor_100429a8, "TransformDescriptor",
                                 compile_transform_descriptor_10012270);
}

extern "C" void __cdecl rendserv_register_tso_reference_descriptor_100102a0() {
    rendserv_register_descriptor(&tso_reference_descriptor_100429c8, "TSOReferenceDescriptor",
                                 compile_tso_reference_10010ee0);
}

extern "C" void __cdecl rendserv_default_provider_init_100104a0() {
    default_provider_100429b4 = default_provider_table_10034bcc;
}

extern "C" Word __fastcall rendserv_compile_gfx_object_100104c0(
    RendservRenderer* renderer, void*, void** output, void* descriptor, Word, Word, Word) {
    void* volatile* const published = output;
    *published = nullptr;
    call_scene_method<const char*>(descriptor, 1);
    void* storage = nullptr;
    if (static_cast<int>(::_memAlloc(&storage, sizeof(SceneLoadBundle))) != 0 && storage) {
        auto* const bundle = initialize_bundle_10010831(storage);
        bundle->refs.table = scene_bundle_table_10034c34;
        rendserv_scene_names_10042ad8 = &bundle->names;
        rendserv_active_scene_bundle_10042ad4 = bundle;

        auto* compiled = rendserv_compile_descriptor_10005130(descriptor);
        rendserv_descriptor_cache_reset_100108a7();
        rendserv_scene_names_10042ad8 = nullptr;
        if (compiled) compiled = call_scene_method<RendservRefCounted*>(compiled, 2);
        if (compiled) {
            active_bundle()->compiled = compiled;
            if (auto* object = allocate_gfx_object()) {
                if (initialize_gfx_transform_10013da0(object, active_bundle())) {
                    rendserv_active_scene_bundle_10042ad4 = nullptr;
                    *published = object;
                    rendserv_notify_active_100061c0(renderer);
                    return 1;
                }
                // The owner releases this bundle. Do not release it again through the global.
                if (active_bundle() == object->bundle) rendserv_active_scene_bundle_10042ad4 = nullptr;
                call_scene_method<void>(object, 1);
            }
        }
        release_scene_interface(active_bundle());
        rendserv_scene_names_10042ad8 = nullptr;
    }
    rendserv_active_scene_bundle_10042ad4 = nullptr;
    rendserv_notify_active_100061c0(renderer);
    return 0;
}

extern "C" Word __fastcall rendserv_scene_add_tso_10010950(
    RendservRenderer*, void*, void* scene, void* view, void** output) {
    auto* const source = reinterpret_cast<CompiledStaticObject*>(root_from_view(view));
    void* storage = nullptr;
    if (static_cast<int>(::_memAlloc(&storage, sizeof(CompiledTso))) != 0 && storage) {
        auto* const tso = initialize_tso_10010ea0(storage);
        if (static_cast<int>(::_memAlloc(&storage, sizeof(CompiledTransform))) != 0 && storage) {
            auto* const transform = initialize_transform_100121f0(storage);
            auto* const compiled = source->bundle->compiled;
            transform->child = reinterpret_cast<BoundedObject*>(compiled);
            rendserv_ref_retain_10005290(compiled);
            auto* const bundle = source->bundle;
            tso->transform = transform;
            tso->source = source;
            transform->type = *reinterpret_cast<const volatile Word*>(
                address(bundle->compiled) + offsetof(CompiledEmpty, type));
            rendserv_ref_retain_10005290(&source->root);
            if (add_to_scene_list(static_cast<Scene*>(scene)->tsos, &tso->root) == 1) {
                *output = const_cast<Table*>(&tso->archive);
                return 1;
            }
        }
        rendserv_ref_release_10005260(&tso->root);
    }
    *output = nullptr;
    return 0;
}

// 10010A20. The first stack argument is the scene; the second is the TSO's +8 view.
extern "C" Word __fastcall rendserv_scene_remove_tso_10010a20(RendservRenderer*, void*, void* scene, void* view) {
    return remove_from_scene_list(static_cast<Scene*>(scene)->tsos, root_from_view(view));
}

// 10010B60. The result is the transform's +0x2C view, without a retain.
extern "C" void* __fastcall rendserv_scene_get_transform_10010b60(RendservRenderer*, void*, void* view) {
    const auto* const tso = tso_from_view(view);
    if (!tso) return nullptr;
    auto* const transform = tso->transform;
    return transform ? reinterpret_cast<void*>(address(transform) + offsetof(CompiledTransform, transform_view)) : nullptr;
}

// 10010B90 / 10013130. Invalid outer views leave the output alone; a lookup miss clears it.
extern "C" Word __fastcall rendserv_scene_find_tso_10010b90(
    RendservRenderer*, void*, void* view, const char* name, void** output) {
    const auto* const object = reinterpret_cast<CompiledStaticObject*>(root_from_view(view));
    if (!object) return 0;
    return find_scene_entry<1>(object->bundle, name, output);
}

// 10010BC0. Capture the bounds before any output writes, then rotate, translate and widen.
extern "C" Word __fastcall rendserv_scene_get_corners_10010bc0(
    RendservRenderer*, void*, void* view, double* const* output) {
    const auto* const tso = tso_from_view(view);
    if (!tso) return 0;
    const auto* const transform = tso->transform;
    Bounds bounds;
    std::memcpy(&bounds, &transform->child->bounds, sizeof bounds);
    if (!bounds.valid || !transform) return 0;

    for (unsigned corner = 0; corner < 8; ++corner) {
        const auto i = corner & 3u;
        const auto x = i >= 2 ? bounds.upper[0] : bounds.lower[0];
        const auto y = i == 1 || i == 2 ? bounds.upper[1] : bounds.lower[1];
        const auto z = corner >= 4 ? bounds.upper[2] : bounds.lower[2];
        volatile float rotated[3];
        rotate_corner(transform->matrix, x, y, z, rotated);
        const volatile float translated[3]{
            static_cast<float>(static_cast<long double>(rotated[0]) + __builtin_bit_cast(float, transform->translation[0])),
            static_cast<float>(static_cast<long double>(rotated[1]) + __builtin_bit_cast(float, transform->translation[1])),
            static_cast<float>(static_cast<long double>(rotated[2]) + __builtin_bit_cast(float, transform->translation[2])),
        };
        auto* const point = output[corner];
        point[0] = translated[0];
        point[1] = translated[1];
        point[2] = translated[2];
    }
    return 1;
}

// 10010D90 / 10010DC0. CompiledTSD is the +8 reference interface published by slot 78.
extern "C" Word __fastcall rendserv_scene_add_detail_10010d90(RendservRenderer*, void*, void* scene, void* view) {
    return add_to_scene_list(static_cast<Scene*>(scene)->details, root_from_view(view));
}

extern "C" Word __fastcall rendserv_scene_remove_detail_10010dc0(RendservRenderer*, void*, void* scene, void* view) {
    return remove_from_scene_list(static_cast<Scene*>(scene)->details, root_from_view(view));
}

} // namespace nr::graphics
