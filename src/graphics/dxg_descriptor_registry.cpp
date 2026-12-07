#include "../platform/msvc_alias.h"
#include "dxg_descriptor_registry.h"
#include "dxg_renderer_dispatch.h"
#include "dxg_scene_effect.h"
#include "core/x87_trig.h"
#include "runtime/rts_startup.h"

#include <cstring>
#include <new>
#include <type_traits>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

class RBNodeBase {
public:
    __declspec(dllimport) void __thiscall Remove(RBNodeBase*);
};

namespace nr::graphics {
using Word = std::uint32_t;

DxgDescriptorRegistration* volatile dxg_descriptor_registry_100b58cc;

// 100073C0. The engine reads the current head through this cell.
DxgDescriptorRegistration* volatile* __cdecl get_dxg_descriptor_registry_100073c0() {
    return &dxg_descriptor_registry_100b58cc;
}

namespace {
void prepend_descriptor(DxgDescriptorRegistration& row, const char* name,
                        DxgDescriptorCreate primary, DxgDescriptorCreateAlternate alternate) {
    row.name = name;
    row.create = primary;
    row.create_alternate = alternate;
    auto* head = get_dxg_descriptor_registry_100073c0();
    auto* previous = *head;
    *head = &row;
    row.next = previous;
}

template<unsigned Adjustment>
void* descriptor_view(void* result) {
    if constexpr (Adjustment != 0) return result ? static_cast<std::uint8_t*>(result) + Adjustment : nullptr;
    return result;
}

template<class T>
T read_field(const void* record, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const std::uint8_t*>(record) + offset, sizeof value);
    return value;
}

template<class Method>
Method read_method(const void* receiver, unsigned offset) {
    // Load the vtable pointer through a volatile glvalue so Clang/LLVM cannot
    // constant-fold a freshly initialized vtable slot and devirtualize a
    // __thiscall dispatch onto a local __fastcall definition (which LLVM
    // treats as a calling-convention mismatch / unreachable UB).
    const void* const table = *reinterpret_cast<const void* const volatile*>(receiver);
    return read_field<Method>(table, offset);
}
}

// Each row names the initializer, record, and two native entry/body pairs.
#define DXG_DESCRIPTOR(initializer, record, name, create, build, alternate, build_alt, adjustment) \
    void* __cdecl build_dxg_descriptor_##build(void*, Word, Word); \
    void* __cdecl build_dxg_alternate_##build_alt(void*, Word); \
    DxgDescriptorRegistration dxg_descriptor_registration_##record; \
    namespace { \
    void* __cdecl create_dxg_descriptor_##create(void* source, Word first, Word second) { \
        return descriptor_view<adjustment>(build_dxg_descriptor_##build(source, first, second)); \
    } \
    void* __cdecl create_dxg_alternate_##alternate(void* source, Word first) { \
        return descriptor_view<adjustment>(build_dxg_alternate_##build_alt(source, first)); \
    } \
    } \
    void __cdecl dxg_cpp_init_##initializer() { \
        prepend_descriptor(dxg_descriptor_registration_##record, name, \
                           create_dxg_descriptor_##create, create_dxg_alternate_##alternate); \
    }

// Both alternate light factories reject the request in the original DLL.
void* __cdecl build_dxg_alternate_10017100(void*, Word) { return nullptr; }
void* __cdecl build_dxg_alternate_100173d0(void*, Word) { return nullptr; }

// 10021D40. The renderer returns the archive view, eight bytes past the root.
void* __cdecl build_dxg_descriptor_10021d40(void* source, Word first, Word second) {
    void* descriptor;
    std::memcpy(&descriptor, static_cast<const std::uint8_t*>(source) + 0x15, sizeof descriptor);
    auto* const renderer = dxg_active_renderer_100b5aa0;
    using Compile = Word (__thiscall*)(DxgRenderer*, void*, void**, Word, Word, Word);
    Compile compile;
    const std::uint8_t* methods;
    std::memcpy(&methods, renderer, sizeof methods);
    std::memcpy(&compile, methods + 0x120, sizeof compile);
    void* archive = nullptr;
    if (compile(renderer, descriptor, &archive, 0, first, second) != 1 || !archive) return nullptr;
    return static_cast<std::uint8_t*>(archive) - 8;
}

// 10021D90 rejects the alternate source format.
void* __cdecl build_dxg_alternate_10021d90(void*, Word) { return nullptr; }

Word __fastcall dxg_upload_scene_texture_1003c0b0(void*, void*, const void*, std::uint8_t);
Word __cdecl reduce_dxg_texture_budget_1003d4c0();

// 1003DC50. Reuse the retained texture or ask the active renderer to build it.
void* __cdecl build_dxg_descriptor_1003dc50(void* source, Word requested, Word) {
    auto* renderer = dxg_active_renderer_100b5aa0;
    using SupportsDeferredUpload = std::uint8_t (__thiscall*)(DxgRenderer*);
    if (!read_method<SupportsDeferredUpload>(renderer, 0x104)(renderer)) requested = (requested & ~0xffu) | 1;

    const auto* descriptor = read_field<const void*>(source, 0x0c);
    const auto existing = read_field<std::uintptr_t>(descriptor, 0x18);
    if (existing && existing != 0x34) {
        auto* texture = reinterpret_cast<std::uint8_t*>(existing - 0x34);
        auto* archive = texture + 8;
        using Retain = void (__thiscall*)(void*);
        read_method<Retain>(archive, 0)(archive);
        if (static_cast<std::uint8_t>(requested) && !texture[0x8b]) {
            const auto levels = read_field<std::int32_t>(texture, 0x74);
            texture[0x8b] = 1;
            texture[0x8a] = 1;
            if (levels <= 0 && dxg_upload_scene_texture_1003c0b0(texture, nullptr, descriptor, 1) == 1 &&
                !read_field<std::uint8_t>(dxg_active_renderer_100b5aa0, 0x31))
                reduce_dxg_texture_budget_1003d4c0();
        }
        return texture;
    }
    using Create = Word (__thiscall*)(DxgRenderer*, void**, const void*, Word);
    auto* view = reinterpret_cast<void*>(requested);
    renderer = dxg_active_renderer_100b5aa0;
    if (read_method<Create>(renderer, 0xf4)(renderer, &view, descriptor, requested) != 1 || !view) return nullptr;
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(view) - 0x34);
}

// 1003DD10. The alternate route clears both context words.
void* __cdecl build_dxg_alternate_1003dd10(void* source, Word) {
    return build_dxg_descriptor_1003dc50(source, 0, 0);
}

DXG_DESCRIPTOR(10016f10, 100b5c90, "InfiniteLightDescriptor", 100174c0, 10017040, 100174f0, 10017100, 4)
DXG_DESCRIPTOR(10016f60, 100b5ca0, "PointLightDescriptor", 10017510, 10017210, 10017540, 100173d0, 4)
DXG_DESCRIPTOR(1001ca50, 100b5ce0, "PortalDescriptor", 1001d3c0, 1001d1f0, 1001d3e0, 1001d2f0, 0)
DXG_DESCRIPTOR(10020f60, 100b69f8, "GroupDescriptor", 10027800, 100224b0, 10027820, 10022600, 0)
DXG_DESCRIPTOR(10020fb0, 100b6950, "TransformDescriptor", 10027830, 100244a0, 10027850, 100246a0, 0)
DXG_DESCRIPTOR(10021000, 100b6a18, "LodSwitchDescriptor", 10027860, 10022f00, 10027880, 100230d0, 0)
DXG_DESCRIPTOR(10021050, 100b6a08, "StateSwitchDescriptor", 10027890, 100239c0, 100278b0, 10023bd0, 0)
DXG_DESCRIPTOR(100210a0, 100b69d8, "TSODescriptor", 100278c0, 10021d40, 100278e0, 10021d90, 0)
DXG_DESCRIPTOR(100210f0, 100b6978, "TSOReferenceDescriptor", 100278f0, 10021e30, 10027910, 10022280, 0)
DXG_DESCRIPTOR(10021140, 100b6968, "AnimatedTransformDescriptor", 10027920, 10024e10, 10027940, 100250a0, 0)
DXG_DESCRIPTOR(10021190, 100b69e8, "BillboardDescriptor", 10027950, 100256e0, 10027970, 100258c0, 0)
DXG_DESCRIPTOR(100211e0, 100b6a8c, "SelfLightingDescriptor", 10027980, 10026120, 100279a0, 100262e0, 0)
DXG_DESCRIPTOR(10021230, 100b6a78, "AppNodeDescriptor", 100279b0, 100276c0, 100279d0, 10027790, 0)
DXG_DESCRIPTOR(10029b60, 100b6b3c, "ShapeDescriptor", 10032d40, 1002b4b0, 10032d60, 1002b610, 0)
DXG_DESCRIPTOR(10029bb0, 100b6b1c, "AppearanceDescriptor", 10032d70, 1002b9e0, 10032d90, 1002c030, 0)
DXG_DESCRIPTOR(10029c00, 100b6bac, "PlainVertexListDescriptor", 10032da0, 1002ed90, 10032dc0, 1002f130, 0)
DXG_DESCRIPTOR(10029c50, 100b6b2c, "SpanningVertexListDescriptor", 10032dd0, 1002f560, 10032df0, 1002f7b0, 0)
DXG_DESCRIPTOR(10029ca0, 100b6b04, "RegionMorphVertexListDescriptor", 10032e00, 10031390, 10032e20, 10031840, 0)
DXG_DESCRIPTOR(10029cf0, 100b6b4c, "GeometryDescriptor", 10032e30, 1002b750, 10032e50, 1002b810, 0)
DXG_DESCRIPTOR(10029d40, 100b6b74, "TriStripDescriptor", 10032e60, 10032600, 10032e80, 10032720, 0)
DXG_DESCRIPTOR(10029d90, 100b6b98, "TriFanDescriptor", 10032e90, 10032900, 10032eb0, 10032a20, 0)
DXG_DESCRIPTOR(10029de0, 100b6b84, "TriListDescriptor", 10032ec0, 10032280, 10032ee0, 100323a0, 0)
DXG_DESCRIPTOR(10029e30, 100b6af4, "EmptyDescriptor", 10032ef0, 10032c90, 10032f10, 10032cf0, 0)
DXG_DESCRIPTOR(1003bb30, 100b7c10, "TextureDescriptor", 1003e830, 1003dc50, 1003e850, 1003dd10, 0)
DXG_DESCRIPTOR(1003f8c0, 100b9c98, "TrackDescriptor", 1004a320, 1003fad0, 1004a340, 1003fda0, 0)
DXG_DESCRIPTOR(1003f910, 100b9c80, "SegmentDescriptor", 1004a350, 10045660, 1004a370, 100456b0, 0)
DXG_DESCRIPTOR(1003f960, 100b9cac, "TrackDetailDescriptor", 1004a380, 100496f0, 1004a3a0, 10049b60, 0)
#undef DXG_DESCRIPTOR

using Byte = std::uint8_t;
extern const void* const dxg_compiled_root_table_10097670[2];
extern const void* const dxg_abstract_archive_table_10097730[2];
extern void* volatile dxg_context_device_observers_100b6be8;
extern void* volatile dxg_light_parent_100b6a9c;
extern void* volatile dxg_world_archive_100b6aa0;
void* __fastcall construct_dxg_compiled_node_10017710(void*);
void* __cdecl acquire_dxg_resource_reader_10007060(void*, Word, Word);
void* __cdecl acquire_dxg_alternate_reader_10007180(void*, Word);
void __cdecl remove_dxg_resource_reader_100072a0(const void*);
void __cdecl clear_dxg_world_reader_cache();
void __cdecl clear_dxg_failed_world_reader_cache();
void* __fastcall construct_dxg_scene_10027a70(void*);
Word __fastcall attach_dxg_scene_world_10027550(void*, void*, void*);
Byte __cdecl release_node_100073d0(void*);
void __fastcall retain_node_archive_1004a690(Byte*);
Byte __fastcall release_node_archive_1004a6a0(Byte*);
void __cdecl pure_call_10085c1c();
std::int32_t __cdecl dxg_crt_atexit_10085ca3(void (__cdecl*)());
void __cdecl dxg_empty_exit_callback_10027a00();
Byte __fastcall default_false_10005eb0(void*);
Byte __fastcall default_true_10005ef0(void*);
void __fastcall default_one_word_10027a10(void*, void*, Word);
void __fastcall default_two_words_10033440(void*, void*, Word, Word);
void __fastcall default_three_words_1001d570(void*, void*, Word, Word, Word);
void __fastcall draw_dxg_compiled_portal_1001caa0(void*);

namespace {
using MethodTable = const void* const*;
using ReferenceMethod = void (__thiscall*)(void*);

struct NamedStateLinks {
    Word color;
    NamedStateLinks* parent;
    NamedStateLinks* left;
    NamedStateLinks* right;
};

struct NamedStateValue {
    char name[32];
    void* state;
};

struct NamedStateNode {
    NamedStateLinks links;
    NamedStateValue value;
};

struct NamedStateTree {
    volatile Word count;
    NamedStateLinks end;
};

NR_ASSERT_LAYOUT_32((sizeof(NamedStateLinks) == 0x10 && offsetof(NamedStateLinks, parent) == 4 &&
              offsetof(NamedStateLinks, left) == 8 && offsetof(NamedStateLinks, right) == 0x0c), "");
NR_ASSERT_LAYOUT_32((sizeof(NamedStateNode) == 0x34 && offsetof(NamedStateNode, value) == 0x10 &&
              offsetof(NamedStateValue, state) == 0x20), "");
NR_ASSERT_LAYOUT_32((sizeof(NamedStateTree) == 0x14 && offsetof(NamedStateTree, end) == 4), "");

volatile Byte named_state_pool_guard_100dc375;

// 10028640. The node allocator does not use the pool receiver.
void register_named_state_pool_exit(Byte guard) {
    named_state_pool_guard_100dc375 = static_cast<Byte>(guard | 1u);
    dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
}

void register_named_state_pool_exit() {
    const auto guard = named_state_pool_guard_100dc375;
    if (!(guard & 1u)) register_named_state_pool_exit(guard);
}

// 10028670 compares unsigned bytes. Equal keys go right at insertion.
bool named_state_less(const char* name, const char* other) {
    if (name == other) return true;
    for (unsigned i = 0; i != sizeof(NamedStateValue::name); ++i) {
        const auto a = static_cast<Byte>(name[i]);
        const auto b = static_cast<Byte>(other[i]);
        if (a != b) return a < b;
        if (!a) break;
    }
    return false;
}

void rotate_named_state_left(NamedStateLinks* node) {
    auto* const next = node->right;
    node->right = next->left;
    if (node->right) node->right->parent = node;
    auto* const parent = node->parent;
    next->parent = parent;
    (parent->left == node ? parent->left : parent->right) = next;
    next->left = node;
    node->parent = next;
}

void rotate_named_state_right(NamedStateLinks* node) {
    auto* const next = node->left;
    node->left = next->right;
    if (node->left) node->left->parent = node;
    auto* const parent = node->parent;
    next->parent = parent;
    (parent->left == node ? parent->left : parent->right) = next;
    next->right = node;
    node->parent = next;
}

void restore_named_state_colors(NamedStateLinks* end, NamedStateLinks* node) {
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
                if (on_left) rotate_named_state_left(node); else rotate_named_state_right(node);
                parent = node->parent;
            }
            parent->color = 0;
            grandparent->color = 1;
            if (on_left) rotate_named_state_right(grandparent); else rotate_named_state_left(grandparent);
        }
    }
    end->left->color = 0;
}

// 10028340 returns the end link on allocation failure.
NamedStateLinks* insert_named_state(NamedStateTree* tree, const NamedStateValue& value) {
    register_named_state_pool_exit();
    void* storage = nullptr;
    if (!::_memAlloc(&storage, sizeof(NamedStateNode)) || !storage) return &tree->end;
    auto* const node = ::new (storage) NamedStateNode{{0, nullptr, nullptr, nullptr}, value};
    auto* parent = &tree->end;
    auto** slot = &parent->left;
    while (*slot) {
        parent = *slot;
        const auto* entry = reinterpret_cast<const NamedStateNode*>(parent);
        slot = named_state_less(value.name, entry->value.name) ? &parent->left : &parent->right;
    }
    node->links.parent = parent;
    *slot = &node->links;
    restore_named_state_colors(&tree->end, &node->links);
    tree->count = tree->count + 1u;
    return &node->links;
}
}

// 100264A0 ignores ECX and inserts into the active world's tree.
Word __fastcall register_dxg_named_state_100264a0(void*, void*, const char* name, void* state) {
    NamedStateValue value;
    unsigned length = 0;
    while (length != sizeof(value.name) && name[length]) {
        value.name[length] = name[length];
        ++length;
    }
    std::memset(value.name + length, 0, sizeof(value.name) - length);
    auto* const tree = static_cast<NamedStateTree*>(dxg_world_archive_100b6aa0);
    value.state = state;
    const auto* const result = insert_named_state(tree, value);
    const auto end = reinterpret_cast<std::uintptr_t>(dxg_world_archive_100b6aa0) + offsetof(NamedStateTree, end);
    return reinterpret_cast<std::uintptr_t>(result) != end;
}

extern const void* const world_base_table_10096f50[3];

namespace {
NamedStateTree* __fastcall initialize_named_state_tree_1005fbf0(NamedStateTree* tree) {
    tree->count = 0;
    tree->end = {0, &tree->end, nullptr, nullptr};
    return tree;
}

void __fastcall free_named_state_branch_10028580(NamedStateTree* tree, void*, NamedStateLinks* node);

void free_named_state_children(NamedStateTree* tree, NamedStateLinks* node) {
    if (auto* left = node->left) free_named_state_branch_10028580(tree, nullptr, left);
    auto* const right = node->right;
    node->left = nullptr;
    if (right) free_named_state_branch_10028580(tree, nullptr, right);
}

void __fastcall free_named_state_branch_10028580(NamedStateTree* tree, void*, NamedStateLinks* node) {
    if (!node) return;
    free_named_state_children(tree, node);
    const auto guard = named_state_pool_guard_100dc375;
    node->right = nullptr;
    if (!(guard & 1u)) {
        register_named_state_pool_exit(guard);
        register_named_state_pool_exit();
    }
    ::_memFree(node);
    tree->count = tree->count - 1u;
}

struct WorldLights {
    Word count, capacity, growth;
    void** entries;
};

struct CompiledWorld {
    MethodTable volatile methods;
    Word references;
    void* child;
    NamedStateTree states;
    WorldLights lights;
};
NR_ASSERT_LAYOUT_32((sizeof(CompiledWorld) == 0x30 && offsetof(CompiledWorld, references) == 4 &&
              offsetof(CompiledWorld, child) == 8 &&
              offsetof(CompiledWorld, states) == 0x0c && offsetof(CompiledWorld, lights) == 0x20 &&
              offsetof(WorldLights, entries) == 0x0c), "");

using DeleteMethod = void* (__thiscall*)(void*, Word);
using FinishMethod = void* (__thiscall*)(void*);
using ReleaseMethod = Byte (__thiscall*)(void*);
using DescriptorNameMethod = const char* (__thiscall*)(void*);
extern const void* const world_table_100979ec[4];

void __fastcall destroy_world_base_10007050(CompiledWorld* world) {
    world->methods = world_base_table_10096f50;
}

void __fastcall retain_world_10007020(CompiledWorld* world) { ++world->references; }

Byte __fastcall release_world_10007030(CompiledWorld* world) {
    if (static_cast<std::int32_t>(--world->references) > 0) return 0;
    read_method<DeleteMethod>(world, 8)(world, 1);
    return 1;
}

void* __fastcall delete_world_base_10006000(CompiledWorld* world, void*, Word flags) {
    destroy_world_base_10007050(world);
    if ((flags & 1u) && world) ::_memFree(world);
    return world;
}

void __fastcall destroy_world_10021580(CompiledWorld* world) {
    world->methods = world_table_100979ec;
    release_node_100073d0(world->child);
    world->child = nullptr;

    auto& lights = world->lights;
    while (const auto count = lights.count) {
        auto** const entries = lights.entries;
        auto* const light = entries[0];
        if (count > 1) std::memmove(entries, entries + 1, (count - 1) * sizeof(*entries));
        lights.count = count - 1;
        read_method<ReleaseMethod>(light, 4)(light);
    }
    if (auto** entries = lights.entries) {
        ::_memFree(entries);
        lights.entries = nullptr;
        lights.count = 0;
        lights.capacity = 0;
    }

    auto& tree = world->states;
    if (auto* root = tree.end.left) {
        free_named_state_children(&tree, root);
        root->right = nullptr;
        register_named_state_pool_exit();
        register_named_state_pool_exit();
        ::_memFree(root);
        const auto count = tree.count;
        tree.end.left = nullptr;
        tree.count = count - 1u;
    }
    tree.end.left = nullptr;
    tree.count = 0;
    destroy_world_base_10007050(world);
}

void* __fastcall delete_world_10027a40(CompiledWorld* world, void*, Word flags) {
    destroy_world_10021580(world);
    if ((flags & 1u) && world) ::_memFree(world);
    return world;
}

void __fastcall notify_world_child_10027a30(CompiledWorld* world) {
    auto* child = world->child;
    read_method<ReferenceMethod>(child, 0x44)(child);
}

const void* const world_table_100979ec[]{
    reinterpret_cast<const void*>(retain_world_10007020), reinterpret_cast<const void*>(release_world_10007030),
    reinterpret_cast<const void*>(delete_world_10027a40), reinterpret_cast<const void*>(notify_world_child_10027a30),
};

WorldLights* __fastcall initialize_world_lights_10028280(WorldLights* lights, void*, Word capacity, Word growth) {
    lights->count = 0;
    lights->capacity = capacity;
    lights->growth = growth;
    if (!::_memAlloc(reinterpret_cast<void**>(&lights->entries), capacity * sizeof(void*))) lights->entries = nullptr;
    return lights;
}

CompiledWorld* allocate_world() {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledWorld)) || !storage) return nullptr;
    auto* const world = ::new (storage) CompiledWorld;
    world->references = 1;
    world->methods = world_base_table_10096f50;
    world->child = nullptr;
    initialize_named_state_tree_1005fbf0(&world->states);
    initialize_world_lights_10028280(&world->lights, nullptr, 4, 4);
    return world;
}

void publish_world(CompiledWorld* world) {
    dxg_world_archive_100b6aa0 = &world->states;
    world->methods = world_table_100979ec;
    dxg_light_parent_100b6a9c = world;
}

struct CompiledStaticObject {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    Word flags;
    Word bounds[6];
    Byte bounds_valid;
    CompiledWorld* world;
};
NR_ASSERT_LAYOUT_32((sizeof(CompiledStaticObject) == 0x30 && offsetof(CompiledStaticObject, archive) == 8 &&
              offsetof(CompiledStaticObject, bounds_valid) == 0x28 && offsetof(CompiledStaticObject, world) == 0x2c), "");

extern const void* const static_object_archive_10097a58[2];
extern const void* const static_object_table_10097a60[18];

const char* __fastcall static_object_name_10027c80(void*) { return "CompiledStaticObject"; }
void* __fastcall finish_static_object_10019ef0(void* object) { return object; }

void __fastcall destroy_static_object_10021da0(CompiledStaticObject* object) {
    auto* const world = object->world;
    object->methods = static_object_table_10097a60;
    object->archive = static_object_archive_10097a58;
    read_method<ReleaseMethod>(world, 4)(world);
    object->world = nullptr;
    object->methods = dxg_compiled_root_table_10097670;
}

void* __fastcall delete_static_object_10027c90(CompiledStaticObject* object, void*, Word flags) {
    destroy_static_object_10021da0(object);
    if ((flags & 1u) && object) ::_memFree(object);
    return object;
}

#define DXG_WORLD_SLOT(method) reinterpret_cast<const void*>(method)
const void* const static_object_archive_10097a58[]{
    DXG_WORLD_SLOT(retain_node_archive_1004a690), DXG_WORLD_SLOT(release_node_archive_1004a6a0),
};
const void* const static_object_table_10097a60[]{
    DXG_WORLD_SLOT(static_object_name_10027c80), DXG_WORLD_SLOT(delete_static_object_10027c90),
    DXG_WORLD_SLOT(finish_static_object_10019ef0), DXG_WORLD_SLOT(dxg_empty_exit_callback_10027a00),
    DXG_WORLD_SLOT(dxg_empty_exit_callback_10027a00), DXG_WORLD_SLOT(default_false_10005eb0),
    DXG_WORLD_SLOT(dxg_empty_exit_callback_10027a00), DXG_WORLD_SLOT(dxg_empty_exit_callback_10027a00),
    DXG_WORLD_SLOT(dxg_empty_exit_callback_10027a00), DXG_WORLD_SLOT(default_one_word_10027a10),
    DXG_WORLD_SLOT(default_true_10005ef0), DXG_WORLD_SLOT(default_three_words_1001d570),
    DXG_WORLD_SLOT(default_three_words_1001d570), DXG_WORLD_SLOT(default_two_words_10033440),
    DXG_WORLD_SLOT(dxg_empty_exit_callback_10027a00), DXG_WORLD_SLOT(dxg_empty_exit_callback_10027a00),
    DXG_WORLD_SLOT(default_true_10005ef0), DXG_WORLD_SLOT(dxg_empty_exit_callback_10027a00),
};
#undef DXG_WORLD_SLOT

CompiledStaticObject* __fastcall construct_static_object_10021d00(void* storage) {
    auto* const object = ::new (storage) CompiledStaticObject;
    object->references = 1;
    object->archive = dxg_abstract_archive_table_10097730;
    object->flags = 0;
    for (auto& bound : object->bounds) bound = 0;
    object->bounds_valid = 0;
    object->world = nullptr;
    object->methods = static_object_table_10097a60;
    object->archive = static_object_archive_10097a58;
    return object;
}
}

const void* const world_base_table_10096f50[]{
    reinterpret_cast<const void*>(retain_world_10007020), reinterpret_cast<const void*>(release_world_10007030),
    reinterpret_cast<const void*>(delete_world_base_10006000),
};

// 10028580 also serves the scene's packed tree at offset 0x2411e.
void __fastcall free_dxg_scene_named_state_branch_10028580(Byte* tree, void* unused, Byte* root) {
    free_named_state_branch_10028580(reinterpret_cast<NamedStateTree*>(tree), unused,
                                     reinterpret_cast<NamedStateLinks*>(root));
}

// Renderer slot +0x118. The scene takes ownership of the compiled world.
Word __fastcall create_dxg_scene_10021360(DxgRenderer* renderer, void*, void** result, void* descriptor,
                                         Word first, Word second, Word mode) {
    *result = nullptr;
    read_method<DescriptorNameMethod>(descriptor, 4)(descriptor);
    if (auto* world = allocate_world()) {
        publish_world(world);
        auto* child = static_cast<Byte>(mode)
            ? acquire_dxg_alternate_reader_10007180(descriptor, 0)
            : acquire_dxg_resource_reader_10007060(descriptor, first, second);
        clear_dxg_world_reader_cache();
        dxg_world_archive_100b6aa0 = nullptr;
        if (child) child = read_method<FinishMethod>(child, 8)(child);
        if (child) {
            static_cast<CompiledWorld*>(dxg_light_parent_100b6a9c)->child = child;
            void* storage;
            if (::_memAlloc(&storage, 0x50c) && storage) {
                if (auto* scene = construct_dxg_scene_10027a70(storage)) {
                    if (attach_dxg_scene_world_10027550(scene, nullptr, dxg_light_parent_100b6a9c) == 1) {
                        using SetMode = void (__thiscall*)(void*, Word);
                        const auto set_mode = read_method<SetMode>(scene, 0x3c);
                        static_cast<Byte*>(scene)[0x50a] = static_cast<Byte>(second);
                        set_mode(scene, mode);
                        dxg_light_parent_100b6a9c = nullptr;
                        *result = scene;
                        reset_dxg_renderer_states_10009a30(renderer);
                        return 1;
                    }
                    read_method<ReleaseMethod>(scene, 4)(scene);
                }
            }
        }
        clear_dxg_failed_world_reader_cache();
        auto* const active = dxg_light_parent_100b6a9c;
        dxg_world_archive_100b6aa0 = nullptr;
        read_method<ReleaseMethod>(active, 4)(active);
        dxg_world_archive_100b6aa0 = nullptr;
    }
    dxg_light_parent_100b6a9c = nullptr;
    reset_dxg_renderer_states_10009a30(renderer);
    return 0;
}

// Renderer slot +0x120. Nested traversal registers into the previously active tree.
Word __fastcall compile_dxg_world_100216d0(DxgRenderer* renderer, void*, void* descriptor, void** result,
                                          Word clear_cache, Word first, Word second) {
    read_method<DescriptorNameMethod>(descriptor, 4)(descriptor);
    auto* const previous_tree = dxg_world_archive_100b6aa0;
    if (auto* world = allocate_world()) {
        publish_world(world);
        if (previous_tree) dxg_world_archive_100b6aa0 = previous_tree;
        auto* child = acquire_dxg_resource_reader_10007060(descriptor, first, second);
        if (static_cast<Byte>(clear_cache)) {
            clear_dxg_world_reader_cache();
            dxg_world_archive_100b6aa0 = nullptr;
        }
        if (child) child = read_method<FinishMethod>(child, 8)(child);
        reset_dxg_renderer_states_10009a30(renderer);
        if (child) {
            static_cast<CompiledWorld*>(dxg_light_parent_100b6a9c)->child = child;
            void* storage;
            if (::_memAlloc(&storage, sizeof(CompiledStaticObject)) && storage) {
                auto* const object = construct_static_object_10021d00(storage);
                object->world = static_cast<CompiledWorld*>(dxg_light_parent_100b6a9c);
                *result = reinterpret_cast<Byte*>(object) + offsetof(CompiledStaticObject, archive);
                dxg_light_parent_100b6a9c = nullptr;
                return 1;
            }
        }
        auto* const active = dxg_light_parent_100b6a9c;
        read_method<ReleaseMethod>(active, 4)(active);
    }
    dxg_light_parent_100b6a9c = nullptr;
    *result = nullptr;
    return 0;
}

// 10031C60 truncates each 32-bit index to its low 16 bits.
std::uint16_t* __cdecl copy_dxg_primitive_indices_10031c60(Word count, const void* source) {
    void* storage;
    if (!::_memAlloc(&storage, count * 2u) || !storage) return nullptr;
    auto* const indices = static_cast<std::uint16_t*>(storage);
    auto* read = static_cast<const Byte*>(source);
    for (Word i = 0; i != count; ++i, read += sizeof(Word))
        indices[i] = static_cast<std::uint16_t>(read_field<Word>(read, 0));
    return indices;
}

// 10031FB0 writes the lowest index and the size of the inclusive range.
void __cdecl get_dxg_primitive_index_range_10031fb0(const std::uint16_t* indices, std::int32_t count,
                                                  volatile Word* first, volatile Word* size) {
    *size = 0;
    *first = 0;
    if (count <= 0) return;
    Word low = indices[0], high = low;
    for (std::int32_t i = 1; i < count; ++i) {
        const Word index = indices[i];
        if (index < low) low = index;
        if (index > high) high = index;
    }
    *first = low;
    *size = high - low + 1;
}

namespace {

struct PortalBounds {
    Word coordinates[6];
    volatile Byte valid;
    Byte padding[3];
};

struct PortalObserver {
    MethodTable volatile methods;
    void* volatile next;
    void* volatile previous;
};

struct CompiledPortal {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    volatile Word flags;
    PortalBounds bounds;
    MethodTable volatile named_state;
    Word state_type;
    MethodTable volatile control;
    PortalObserver observer;
    void* child;
    std::int32_t index_count;
    std::uint16_t* indices;
    Word first_index;
    Word index_range;
    PortalBounds draw_bounds;
    Word viewport[4];
    Word mode;
    void* view;
    void* target;
};
NR_ASSERT_LAYOUT_32((sizeof(PortalBounds) == 0x1c && offsetof(PortalBounds, valid) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(PortalObserver) == 0x0c && offsetof(PortalObserver, next) == 4 &&
              offsetof(PortalObserver, previous) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledPortal) == 0x90 && offsetof(CompiledPortal, archive) == 8 &&
              offsetof(CompiledPortal, flags) == 0x0c && offsetof(CompiledPortal, bounds) == 0x10 &&
              offsetof(CompiledPortal, named_state) == 0x2c && offsetof(CompiledPortal, state_type) == 0x30 &&
              offsetof(CompiledPortal, control) == 0x34 && offsetof(CompiledPortal, observer) == 0x38 &&
              offsetof(CompiledPortal, child) == 0x44 && offsetof(CompiledPortal, index_count) == 0x48 &&
              offsetof(CompiledPortal, indices) == 0x4c && offsetof(CompiledPortal, first_index) == 0x50 &&
              offsetof(CompiledPortal, index_range) == 0x54 && offsetof(CompiledPortal, draw_bounds) == 0x58 &&
              offsetof(CompiledPortal, viewport) == 0x74 && offsetof(CompiledPortal, mode) == 0x84 &&
              offsetof(CompiledPortal, view) == 0x88 && offsetof(CompiledPortal, target) == 0x8c), "");

struct PortalTables {
    const void* observer[2], *control[3], *named_state[1], *archive[2], *root[18];
    const void* observer_base[2], *control_base[3], *named_state_base[1];
};
NR_ASSERT_LAYOUT_32((sizeof(PortalTables) == 0x80 && offsetof(PortalTables, root) == 0x20 &&
              offsetof(PortalTables, observer_base) == 0x68), "");
extern const PortalTables portal_tables_100978e0;

void set_portal_tables(CompiledPortal* portal) {
    portal->methods = portal_tables_100978e0.root;
    portal->archive = portal_tables_100978e0.archive;
    portal->named_state = portal_tables_100978e0.named_state;
    portal->control = portal_tables_100978e0.control;
    portal->observer.methods = portal_tables_100978e0.observer;
}

void write_portal_observer_link(void* observer, unsigned offset, void* link) {
    std::memcpy(static_cast<Byte*>(observer) + offset, &link, sizeof link);
}

CompiledPortal* construct_portal_1001d3f0(void* storage) {
    auto* const portal = ::new (storage) CompiledPortal;
    auto* const head = dxg_context_device_observers_100b6be8;
    construct_dxg_compiled_node_10017710(portal);
    portal->state_type = 4;
    portal->named_state = portal_tables_100978e0.named_state_base;
    portal->control = portal_tables_100978e0.control_base;
    auto& observer = portal->observer;
    observer.next = nullptr;
    observer.previous = nullptr;
    observer.methods = portal_tables_100978e0.observer_base;
    if (head) write_portal_observer_link(head, offsetof(PortalObserver, previous), &observer);
    observer.previous = nullptr;
    observer.next = head;
    portal->child = nullptr;
    portal->index_count = 0;
    portal->indices = nullptr;
    portal->first_index = 0;
    portal->index_range = 0;
    for (auto& coordinate : portal->draw_bounds.coordinates) coordinate = 0;
    portal->draw_bounds.valid = 0;
    dxg_context_device_observers_100b6be8 = &observer;
    for (auto& edge : portal->viewport) edge = 0;
    portal->mode = 2;
    portal->view = nullptr;
    portal->target = nullptr;
    set_portal_tables(portal);
    portal->draw_bounds.valid = 0;
    return portal;
}

void destroy_portal_1001d310(CompiledPortal* portal) {
    auto* const view = portal->view;
    set_portal_tables(portal);
    if (view) read_method<ReferenceMethod>(view, 4)(view);
    if (auto* target = portal->target) read_method<ReferenceMethod>(target, 4)(target);
    release_node_100073d0(portal->child);
    if (auto* indices = portal->indices) ::_memFree(indices);
    portal->view = nullptr;
    portal->child = nullptr;
    portal->indices = nullptr;

    auto& observer = portal->observer;
    auto* const next = observer.next;
    observer.methods = portal_tables_100978e0.observer_base;
    if (next) write_portal_observer_link(next, offsetof(PortalObserver, previous), observer.previous);
    if (auto* previous = observer.previous)
        write_portal_observer_link(previous, offsetof(PortalObserver, next), next);
    else
        dxg_context_device_observers_100b6be8 = next;
    observer.next = nullptr;
    observer.previous = nullptr;
    portal->named_state = portal_tables_100978e0.named_state_base;
    portal->methods = dxg_compiled_root_table_10097670;
}

void* __fastcall delete_portal_1001d590(CompiledPortal* portal, void*, Word flags) {
    destroy_portal_1001d310(portal);
    if ((flags & 1u) && portal) ::_memFree(portal);
    return portal;
}

void* __fastcall delete_portal_state_1001d5c0(Byte* state, void*, Word flags) {
    return delete_portal_1001d590(reinterpret_cast<CompiledPortal*>(state - offsetof(CompiledPortal, named_state)),
                                nullptr, flags);
}

void* __fastcall delete_portal_state_base_1001d4e0(MethodTable volatile* state, void*, Word flags) {
    *state = portal_tables_100978e0.named_state_base;
    auto* const storage = const_cast<MethodTable*>(state);
    if (flags & 1u) ::_memFree(storage);
    return storage;
}

void __fastcall reset_portal_device_1001d1d0(void*) {}
Word __fastcall map_portal_device_1001d1e0(void* observer) {
    read_method<ReferenceMethod>(observer, 0)(observer);
    return 1;
}

CompiledPortal* portal_from_control(Byte* control) {
    return reinterpret_cast<CompiledPortal*>(control - offsetof(CompiledPortal, control));
}

void __fastcall set_portal_mode_1001d500(Byte* control, void*, Word mode) {
    portal_from_control(control)->mode = mode;
}

void __fastcall set_portal_views_1001d510(Byte* control, void*, void* view, void* target) {
    auto* const portal = portal_from_control(control);
    if (view) read_method<ReferenceMethod>(view, 0)(view);
    if (target) read_method<ReferenceMethod>(target, 0)(target);
    if (auto* old = portal->view) read_method<ReferenceMethod>(old, 4)(old);
    portal->view = nullptr;
    if (auto* old = portal->target) read_method<ReferenceMethod>(old, 4)(old);
    portal->target = nullptr;
    if (view) portal->view = static_cast<Byte*>(view) + 4;
    if (target) portal->target = target;
}

char compiled_portal_name_100a9e90[] = "CompiledPortal";
const char* __fastcall portal_name_1001d580(void*) { return compiled_portal_name_100a9e90; }
void* __fastcall finish_portal_10019e20(void* portal) { return portal; }

#define DXG_PORTAL_SLOT(method) reinterpret_cast<const void*>(method)
const PortalTables portal_tables_100978e0{
    {DXG_PORTAL_SLOT(reset_portal_device_1001d1d0), DXG_PORTAL_SLOT(map_portal_device_1001d1e0)},
    {DXG_PORTAL_SLOT(set_portal_views_1001d510), DXG_PORTAL_SLOT(set_portal_views_1001d510),
     DXG_PORTAL_SLOT(set_portal_mode_1001d500)},
    {DXG_PORTAL_SLOT(delete_portal_state_1001d5c0)},
    {DXG_PORTAL_SLOT(retain_node_archive_1004a690), DXG_PORTAL_SLOT(release_node_archive_1004a6a0)},
    {DXG_PORTAL_SLOT(portal_name_1001d580), DXG_PORTAL_SLOT(delete_portal_1001d590),
     DXG_PORTAL_SLOT(finish_portal_10019e20), DXG_PORTAL_SLOT(dxg_empty_exit_callback_10027a00),
     DXG_PORTAL_SLOT(dxg_empty_exit_callback_10027a00), DXG_PORTAL_SLOT(default_false_10005eb0),
     DXG_PORTAL_SLOT(dxg_empty_exit_callback_10027a00), DXG_PORTAL_SLOT(dxg_empty_exit_callback_10027a00),
     DXG_PORTAL_SLOT(draw_dxg_compiled_portal_1001caa0), DXG_PORTAL_SLOT(default_one_word_10027a10),
     DXG_PORTAL_SLOT(default_false_10005eb0), DXG_PORTAL_SLOT(default_three_words_1001d570),
     DXG_PORTAL_SLOT(default_three_words_1001d570), DXG_PORTAL_SLOT(default_two_words_10033440),
     DXG_PORTAL_SLOT(dxg_empty_exit_callback_10027a00), DXG_PORTAL_SLOT(dxg_empty_exit_callback_10027a00),
     DXG_PORTAL_SLOT(default_true_10005ef0), DXG_PORTAL_SLOT(dxg_empty_exit_callback_10027a00)},
    {DXG_PORTAL_SLOT(pure_call_10085c1c), DXG_PORTAL_SLOT(pure_call_10085c1c)},
    {DXG_PORTAL_SLOT(pure_call_10085c1c), DXG_PORTAL_SLOT(pure_call_10085c1c), DXG_PORTAL_SLOT(pure_call_10085c1c)},
    {DXG_PORTAL_SLOT(delete_portal_state_base_1001d4e0)},
};
#undef DXG_PORTAL_SLOT
}

extern "C" const char* __fastcall dxg_profile_key_name_10014b90(const void*);
extern const DxgRendererDispatch<2> adapterBaseTable; // 100953C0
void __fastcall retain_basic_adapter_10006210(void*);
Byte __fastcall release_basic_adapter_10006220(void*);
void __fastcall retain_basic_adapter_primary_1005da00(void*);
Byte __fastcall release_basic_adapter_primary_1005da10(void*);
void __cdecl dxg_scene_rotation_matrix_100609c0(float*, float, float, float);
extern const void* const* volatile dxg_startup_methods_100b6960;

// Native transform and draw dependencies of the attachment tables.
void __cdecl dxg_quaternion_matrix_100608e0(float*, const float*);
void __cdecl dxg_matrix_angles_10060f60(float*, float*, float*, const float*);
void __fastcall draw_dxg_attachment_10024d00(void*);
void __fastcall draw_dxg_attachment_100249f0(void*);
Byte __fastcall test_dxg_attachment_10024a70(void*);
void __fastcall draw_dxg_attachment_10024c00(void*);
void __fastcall draw_dxg_attachment_10024c80(void*);
void __fastcall draw_dxg_attachment_10024b80(void*);
void __fastcall draw_dxg_attachment_10024af0(void*, void*, void*);
std::int32_t __fastcall get_dxg_transform_1000bc40(DxgRenderer*, void*, Word, float*);
std::int32_t __fastcall set_dxg_transform_1000bcba(DxgRenderer*, void*, Word, const float*);
std::int32_t __fastcall multiply_dxg_transform_1000bd55(DxgRenderer*, void*, Word, const float*);
extern void* volatile dxg_scene_scope_100c58a4;
void __fastcall push_dxg_scene_scope_100544c0(void*, void*, const float*, const float*);
void __fastcall pop_dxg_scene_scope_10054510(void*);
Byte __fastcall dxg_traversal_test_split_10053cb0(void*, void*, const Byte*, Byte*);
void __fastcall copy_dxg_descriptor_bounds_10026c40(void*, void*, const void*);
void __fastcall merge_dxg_bounds_10026970(void*, void*, const void*);
void* __fastcall finalize_dxg_compiled_group_10019250(void*);
void __cdecl project_dxg_group_bounds_100298a0(void*, const void*);
std::int32_t __cdecl dxg_crt_compare_case_10087be0(const char*, const char*);
Byte __fastcall portal_bounds_visible_10053b60(const void*, void*, const Byte*);
std::int64_t __cdecl truncate_10085ce4(long double);
extern void* volatile dxg_scene_render_state_100aaf3c;
extern void* volatile dxg_active_appearance_100b6bd8;
extern void (__cdecl* volatile dxg_traversal_appearance_callback_100b6bdc)();
extern volatile Word dxg_draw_mask_100b6bd0;
extern volatile Byte dxg_scene_vertex_mode_100b6be0;
extern volatile Byte dxg_traversal_transition_guard_100ab190;
extern volatile Word dxg_traversal_pass_100c58b4;
struct TextureConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
extern void* volatile dxg_scene_view_100c589c;
extern void* volatile dxg_active_scene_100c5894;
extern volatile Word dxg_lod_transition_depth_100b69cc;
extern const void* const inner_base_1009795c[1];
extern volatile Word dxg_traversal_vertex_phase_100b6be4;
extern volatile Word dxg_vertex_packed_color_100aaca0;
extern volatile Byte dxg_related_instance_lighting_100ab158;
extern volatile float dxg_traversal_fog_color_100ab184[3];
extern Byte (__cdecl* volatile dxg_resource_filter_100b6bf4)(Word);
void* __cdecl dxg_material_cache_100b6b5c();
void __cdecl check_dxg_material_pool_exit_10033be0();
std::int32_t __fastcall dxg_supports_four_texture_stages_1000d684(DxgRenderer*);
void __cdecl dxg_traversal_begin_ambient_10054d70();
void __cdecl dxg_traversal_finish_lighting_10054e50();
void __cdecl reset_dxg_texture_binding_1003bd60(int);

volatile float dxg_lod_transition_weights_100b698c[16];

volatile std::int32_t dxg_material_pass_index_100b6bc8;
const Byte* volatile dxg_material_pass_record_100b6bcc;

namespace {
using GroupCount = std::int32_t;
using GroupChild = void*;
using GroupChildren = GroupChild volatile*;

#pragma pack(push, 1)
struct GroupDescriptor {
    Byte prefix[0x0c];
    Byte coordinates[6 * sizeof(double)];
    volatile GroupCount child_count;
    GroupChild const* volatile children;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((offsetof(GroupDescriptor, child_count) == 0x3c &&
              offsetof(GroupDescriptor, children) == 0x40), "");

struct GroupBounds {
    Word coordinates[6];
    Byte valid;
};

struct CompiledGroup {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    Word flags;
    GroupBounds bounds;
    volatile GroupCount draw_count, detail_count, all_count;
    GroupChildren volatile draw, detail, all;
};

NR_ASSERT_LAYOUT_32((sizeof(GroupBounds) == 0x1c && offsetof(GroupBounds, valid) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledGroup) == 0x44 && offsetof(CompiledGroup, archive) == 8 &&
              offsetof(CompiledGroup, flags) == 0x0c && offsetof(CompiledGroup, bounds) == 0x10 &&
              offsetof(CompiledGroup, draw_count) == 0x2c && offsetof(CompiledGroup, detail_count) == 0x30 &&
              offsetof(CompiledGroup, all_count) == 0x34 && offsetof(CompiledGroup, draw) == 0x38 &&
              offsetof(CompiledGroup, detail) == 0x3c && offsetof(CompiledGroup, all) == 0x40), "");

template<class Result, class... Args>
Result call_group_child(GroupChild child, unsigned offset, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    return read_method<Method>(child, offset)(child, args...);
}

template<class T>
T* allocate_group_words(GroupCount count) {
    NR_ASSERT_LAYOUT_32((sizeof(T) == sizeof(Word)), "");
    void* storage;
    if (!::_memAlloc(&storage, static_cast<Word>(count) * sizeof(Word))) return nullptr;
    return static_cast<T*>(storage);
}

GroupChildren allocate_group_children(GroupCount count) {
    return allocate_group_words<GroupChild volatile>(count);
}

void free_group_children(GroupChildren children) {
    if (children) ::_memFree(const_cast<GroupChild*>(children));
}

constexpr Word group_primary_pass = 0x08;
constexpr Word group_detail_pass = 0x10;
constexpr Word group_extra_pass = 0x20;
constexpr Word group_draw_passes = group_primary_pass | group_extra_pass;
Word group_child_flags(const void* child) { return read_field<Word>(child, 0x0c); }

extern const void* const group_root_10097770[18];
const void* const group_archive_10097764[3]{
    reinterpret_cast<const void*>(retain_node_archive_1004a690),
    reinterpret_cast<const void*>(release_node_archive_1004a6a0),
    nullptr,
};

void set_group_tables(CompiledGroup& group) {
    group.methods = group_root_10097770;
    group.archive = group_archive_10097764;
}

void release_group_children(GroupChildren const volatile& children, const volatile GroupCount& count) {
    for (GroupCount i = 0; i < count; ++i) release_node_100073d0(children[i]);
}

void destroy_group_10022e40(CompiledGroup& group) {
    set_group_tables(group);
    release_group_children(group.draw, group.draw_count);
    release_group_children(group.detail, group.detail_count);
    release_group_children(group.all, group.all_count);
    free_group_children(group.draw);
    free_group_children(group.detail);
    free_group_children(group.all);
    group.draw_count = 0;
    group.detail_count = 0;
    group.all_count = 0;
    group.draw = nullptr;
    group.detail = nullptr;
    group.all = nullptr;
    group.methods = dxg_compiled_root_table_10097670;
}

char compiled_group_name_100a9e24[] = "CompiledGroup";
const char* __fastcall group_name_10019ff0(void*) { return compiled_group_name_100a9e24; }

void* __fastcall delete_group_1001a000(CompiledGroup* group, void*, Word flags) {
    destroy_group_10022e40(*group);
    if (flags & 1u) ::_memFree(group);
    return group;
}

bool group_visible(const GroupBounds& bounds, Byte& saved) {
    return dxg_traversal_test_split_10053cb0(dxg_scene_scope_100c58a4, nullptr,
                                            reinterpret_cast<const Byte*>(&bounds), &saved) != 0;
}

void restore_group_visibility(Byte saved) {
    static_cast<Byte*>(dxg_scene_scope_100c58a4)[0x20b0] = saved;
}

template<unsigned Offset, class... Args>
void forward_group_snapshot(GroupChildren children, GroupCount count, Args... args) {
    for (GroupCount i = 0; i < count; ++i) call_group_child<void>(children[i], Offset, args...);
}

void __fastcall visit_group_details_10022bc0(CompiledGroup* group) {
    Byte saved = 0;
    if (!group_visible(group->bounds, saved)) return;
    forward_group_snapshot<0x0c>(group->detail, group->detail_count);
    restore_group_visibility(saved);
}

void __fastcall visit_group_draw_10022910(CompiledGroup* group) {
    Byte saved = 0;
    if (!group_visible(group->bounds, saved)) return;
    forward_group_snapshot<0x10>(group->draw, group->draw_count);
    restore_group_visibility(saved);
}

Byte __fastcall test_group_10022960(CompiledGroup* group) {
    Byte saved = 0;
    if (!group_visible(group->bounds, saved)) return 0;
    const auto children = group->all;
    const auto count = group->all_count;
    Byte result = 0;
    for (GroupCount i = 0; i < count; ++i) result |= call_group_child<Byte>(children[i], 0x14);
    restore_group_visibility(saved);
    return result;
}

void __fastcall visit_group_combined_10022a80(CompiledGroup* group) {
    Byte saved = 0;
    if (!group_visible(group->bounds, saved)) return;
    forward_group_snapshot<0x18>(group->draw, group->draw_count);
    auto* child = group->detail;
    const auto count = group->detail_count;
    for (GroupCount i = 0; i < count; ++i) {
        const auto current = *child;
        if (group_child_flags(current) & group_primary_pass) continue; // Native cursor stays here.
        ++child;
        call_group_child<void>(current, 0x18);
    }
    restore_group_visibility(saved);
}

void __fastcall visit_group_projected_10022b00(CompiledGroup* group) {
    Byte saved = 0;
    GroupBounds projected{};
    project_dxg_group_bounds_100298a0(&projected, &group->bounds);
    if (!group_visible(projected, saved)) return;
    forward_group_snapshot<0x1c>(group->draw, group->draw_count);
    forward_group_snapshot<0x1c>(group->detail, group->detail_count);
    restore_group_visibility(saved);
}

void __fastcall visit_group_extra_10022a20(CompiledGroup* group) {
    Byte saved = 0;
    if (!group_visible(group->bounds, saved)) return;
    const auto children = group->draw;
    const auto count = group->draw_count;
    for (GroupCount i = 0; i < count; ++i) {
        const auto child = children[i];
        if (group_child_flags(child) & group_extra_pass) call_group_child<void>(child, 0x20);
    }
    restore_group_visibility(saved);
}

void __fastcall visit_group_all_100229c0(CompiledGroup* group, void*, Word context) {
    Byte saved = 0;
    if (!group_visible(group->bounds, saved)) return;
    forward_group_snapshot<0x24>(group->all, group->all_count, context);
    restore_group_visibility(saved);
}

// These slots reread the array and count after a child returns.
template<unsigned Offset, class... Args>
void forward_group_filtered(CompiledGroup* group, Args... args) {
    for (GroupCount i = 0; i < group->draw_count; ++i)
        call_group_child<void>(group->draw[i], Offset, args...);
    for (GroupCount i = 0; i < group->detail_count; ++i)
        call_group_child<void>(group->detail[i], Offset, args...);
}

template<unsigned Offset>
void __fastcall forward_group_zero(CompiledGroup* group) {
    forward_group_filtered<Offset>(group);
}

template<unsigned Offset>
void __fastcall forward_group_three(CompiledGroup* group, void*, Word a, Word b, Word c) {
    forward_group_filtered<Offset>(group, a, b, c);
}

void __fastcall forward_group_two_10022d50(CompiledGroup* group, void*, Word a, Word b) {
    forward_group_filtered<0x34>(group, a, b);
}

Byte __fastcall test_group_filtered_10022db0(CompiledGroup* group) {
    for (GroupCount i = 0; i < group->draw_count; ++i)
        if (const auto result = call_group_child<Byte>(group->draw[i], 0x40)) return result;
    for (GroupCount i = 0; i < group->detail_count; ++i)
        if (const auto result = call_group_child<Byte>(group->detail[i], 0x40)) return result;
    return 0;
}

#define DXG_GROUP_SLOT(method) reinterpret_cast<const void*>(method)
const void* const group_root_10097770[18]{
    DXG_GROUP_SLOT(group_name_10019ff0), DXG_GROUP_SLOT(delete_group_1001a000),
    DXG_GROUP_SLOT(finalize_dxg_compiled_group_10019250), DXG_GROUP_SLOT(visit_group_details_10022bc0),
    DXG_GROUP_SLOT(visit_group_draw_10022910), DXG_GROUP_SLOT(test_group_10022960),
    DXG_GROUP_SLOT(visit_group_combined_10022a80), DXG_GROUP_SLOT(visit_group_projected_10022b00),
    DXG_GROUP_SLOT(visit_group_extra_10022a20), DXG_GROUP_SLOT(visit_group_all_100229c0),
    DXG_GROUP_SLOT(default_true_10005ef0), DXG_GROUP_SLOT(forward_group_three<0x2c>),
    DXG_GROUP_SLOT(forward_group_three<0x30>), DXG_GROUP_SLOT(forward_group_two_10022d50),
    DXG_GROUP_SLOT(forward_group_zero<0x38>), DXG_GROUP_SLOT(forward_group_zero<0x3c>),
    DXG_GROUP_SLOT(test_group_filtered_10022db0), DXG_GROUP_SLOT(forward_group_zero<0x44>),
};
#undef DXG_GROUP_SLOT
}

namespace {
bool is_compiled_empty_node(GroupChild child) {
    auto* actual = call_group_child<const char*>(child, 0);
    constexpr char name[] = "CompiledEmptyNode";
    for (const char expected : name)
        if (*actual++ != expected) return false;
    return true;
}
}

void __fastcall derive_dxg_group_bounds_100270e0(void* root, void*, GroupChild const* children, GroupCount count) {
    auto& bounds = *reinterpret_cast<GroupBounds*>(static_cast<Byte*>(root) + 0x10);
    for (GroupCount i = 0; i < count; ++i) {
        const auto child = children[i];
        const auto* input = static_cast<const Byte*>(child) + 0x10;
        if (input[0x18]) {
            merge_dxg_bounds_10026970(&bounds, nullptr, input);
        } else if (!is_compiled_empty_node(child)) {
            bounds.valid = 0;
            return;
        }
    }
}

Word __fastcall install_dxg_group_children_10022740(void* root, void*, GroupChild const* children, GroupCount count) {
    if (count <= 0) return 0;
    auto& group = *static_cast<CompiledGroup*>(root);
    group.all = allocate_group_children(count);
    bool allocated = group.all != nullptr;
    group.all_count = count;
    GroupCount draw_count = 0, detail_count = 0;
    for (GroupCount i = 0; i < count; ++i) {
        const auto child = children[i];
        const auto flags = group_child_flags(child);
        group.flags |= flags;
        if (flags & group_draw_passes) ++draw_count;
        if (flags & group_detail_pass) ++detail_count;
        // The stock code writes the entry even if the all-array allocation failed.
        group.all[i] = child;
        retain_node_archive_1004a690(static_cast<Byte*>(child) + 8);
    }
    if (!group.bounds.valid) derive_dxg_group_bounds_100270e0(&group, nullptr, children, count);
    if (draw_count > 0) {
        group.draw = allocate_group_children(draw_count);
        if (!group.draw) allocated = false;
    }
    if (detail_count > 0) {
        group.detail = allocate_group_children(detail_count);
        if (!group.detail) allocated = false;
    }
    if (!allocated) {
        free_group_children(group.detail);
        free_group_children(group.draw);
        free_group_children(group.all);
        // Stock leaves the all count intact when it clears the arrays.
        group.detail = nullptr;
        group.draw = nullptr;
        group.all = nullptr;
        return 0;
    }
    for (GroupCount i = 0; i < count; ++i) {
        const auto draw_child = children[i];
        if (group_child_flags(draw_child) & group_draw_passes) {
            group.draw[group.draw_count] = draw_child;
            retain_node_archive_1004a690(static_cast<Byte*>(group.draw[group.draw_count]) + 8);
            group.draw_count = group.draw_count + 1;
        }
        const auto detail_child = children[i];
        if (group_child_flags(detail_child) & group_detail_pass) {
            group.detail[group.detail_count] = detail_child;
            retain_node_archive_1004a690(static_cast<Byte*>(group.detail[group.detail_count]) + 8);
            group.detail_count = group.detail_count + 1;
        }
    }
    return 1;
}

namespace {
struct CompiledMaterialReference {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    Word flags;
    GroupBounds bounds;
    GroupChild volatile material, child;
    const float* volatile detail_values;
    volatile Word detail_mode;
};

NR_ASSERT_LAYOUT_32((sizeof(CompiledMaterialReference) == 0x3c &&
              offsetof(CompiledMaterialReference, bounds) == 0x10 &&
              offsetof(CompiledMaterialReference, material) == 0x2c &&
              offsetof(CompiledMaterialReference, child) == 0x30 &&
              offsetof(CompiledMaterialReference, detail_values) == 0x34 &&
              offsetof(CompiledMaterialReference, detail_mode) == 0x38), "");

char material_tag_100a9e0c[] = "CompiledMaterialRef";
const char* volatile material_tag_pointer_100a9e20 = material_tag_100a9e0c;
char material_reference_name_100a9e50[] = "CompiledMaterialRef";

bool is_dxg_material_reference(GroupChild child) {
    const auto* tag = material_tag_pointer_100a9e20;
    return dxg_crt_compare_case_10087be0(tag, call_group_child<const char*>(child, 0)) == 0;
}

void retain_group_archive(GroupChild child) {
    call_group_child<void>(static_cast<Byte*>(child) + 8, 0);
}

void release_group_archive(GroupChild child) {
    call_group_child<Byte>(static_cast<Byte*>(child) + 8, 4);
}

extern const void* const material_reference_root_100977c0[19];
const void* const material_reference_archive_100977b8[2]{
    reinterpret_cast<const void*>(retain_node_archive_1004a690),
    reinterpret_cast<const void*>(release_node_archive_1004a6a0),
};

void set_material_reference_tables(CompiledMaterialReference& reference) {
    reference.methods = material_reference_root_100977c0;
    reference.archive = material_reference_archive_100977b8;
}

const char* __fastcall material_name_1001a110(void*) { return material_reference_name_100a9e50; }
void* __fastcall finalize_material_reference_10019e10(void* self) { return self; }

void* __fastcall delete_material_reference_1001a120(CompiledMaterialReference* reference, void*, Word flags) {
    set_material_reference_tables(*reference);
    if (auto* child = reference->child) release_group_archive(child);
    if (auto* material = reference->material) release_group_archive(material);
    reference->child = nullptr;
    reference->material = nullptr;
    reference->methods = dxg_compiled_root_table_10097670;
    if (flags & 1u) ::_memFree(reference);
    return reference;
}

// 1001A080 and 10032F40.
template<unsigned Offset>
void __fastcall forward_material_child(CompiledMaterialReference* reference, void*, Word a, Word b, Word c) {
    if (auto* child = reference->child) call_group_child<void>(child, Offset, a, b, c);
}

void __fastcall set_material_detail_1001a0a0(CompiledMaterialReference* reference, void*,
                                             const float* values, Word mode) {
    reference->detail_values = values;
    reference->detail_mode = mode;
}

// 1001A0D0 and 1001A0F0.
template<unsigned Offset>
void __fastcall forward_material_then_child(CompiledMaterialReference* reference) {
    if (auto* material = reference->material) call_group_child<void>(material, Offset);
    if (auto* child = reference->child) call_group_child<void>(child, Offset);
}

Byte __fastcall test_material_child_1001a0c0(CompiledMaterialReference* reference) {
    if (auto* child = reference->child) return call_group_child<Byte>(child, 0x40);
    return 1;
}

bool material_visible(const GroupBounds& bounds) {
    return portal_bounds_visible_10053b60(dxg_scene_scope_100c58a4, nullptr,
                                         reinterpret_cast<const Byte*>(&bounds)) != 0;
}

const Byte* material_passes(const CompiledMaterialReference& reference) {
    return read_field<const Byte*>(reference.material, 0x5c);
}

void select_material_pass(const Byte* passes, GroupCount index) {
    dxg_material_pass_record_100b6bcc = passes + 0x24 + 0x1c * index;
}

void bind_material_appearance(const Byte* passes, GroupCount index) {
    auto* appearance = read_field<GroupChild>(passes, 8u + 4u * static_cast<Word>(index));
    if (dxg_active_appearance_100b6bd8 != appearance) {
        call_group_child<void>(appearance, 0x0c);
        dxg_active_appearance_100b6bd8 = appearance;
    }
}

void set_material_render_state(Word state, Word value) {
    call_group_child<std::int32_t>(dxg_scene_render_state_100aaf3c, 8, state, value);
}

void set_material_stage_state(Word stage, Word state, Word value) {
    call_group_child<std::int32_t>(dxg_scene_render_state_100aaf3c, 0x0c, stage, state, value);
}

void apply_material_detail(const CompiledMaterialReference& reference) {
    if (dxg_material_pass_index_100b6bc8 != 0 || !reference.detail_values || !reference.detail_mode) return;
    // The native getter writes a local snapshot. No later call consumes that snapshot.
    Word snapshot[0x44 / sizeof(Word)];
    call_group_child<void>(dxg_scene_render_state_100aaf3c, 0x2c, reinterpret_cast<Byte*>(snapshot));
    if (reference.detail_mode & 1u) {
        const auto alpha = static_cast<Word>(truncate_10085ce4(reference.detail_values[0] * 255.0L));
        set_material_render_state(0x3c, (alpha << 24) | 0x7f7fffu);
        constexpr Word states[]{4, 2, 0, 5, 2, 3};
        for (Word i = 0; i != 6; ++i) set_material_stage_state(0, i + 1, states[i]);
    }
}

// 1002AA40 (detail) and 1002A970 (draw).
template<bool Detail>
void __fastcall draw_material_passes(CompiledMaterialReference* reference) {
    if (!(reference->flags & (Detail ? group_detail_pass : group_primary_pass)) ||
        !material_visible(reference->bounds)) return;
    Word mask = dxg_draw_mask_100b6bd0;
    if constexpr (Detail) dxg_material_pass_index_100b6bc8 = 0;
    const auto count = read_field<GroupCount>(material_passes(*reference), 0x1c);
    if constexpr (!Detail) dxg_material_pass_index_100b6bc8 = 0;
    for (GroupCount i = 0; i < count;) {
        const auto* passes = material_passes(*reference);
        select_material_pass(passes, i);
        bind_material_appearance(passes, i);
        if (auto callback = dxg_traversal_appearance_callback_100b6bdc) callback();
        if constexpr (Detail) apply_material_detail(*reference);
        const auto flags = read_field<Word>(dxg_material_pass_record_100b6bcc, 0);
        if (!(mask & flags)) {
            if (flags & 4u) mask |= 8u;
            call_group_child<void>(reference->child, Detail ? 0x0c : 0x10);
        }
        i = static_cast<GroupCount>(static_cast<Word>(dxg_material_pass_index_100b6bc8) + 1u);
        dxg_material_pass_index_100b6bc8 = i;
    }
}

Byte __fastcall test_material_passes_1002ac10(CompiledMaterialReference* reference) {
    if (!material_visible(reference->bounds)) return 0;
    const auto* passes = material_passes(*reference);
    const Word mask = dxg_draw_mask_100b6bd0;
    dxg_material_pass_index_100b6bc8 = 0;
    const auto count = read_field<GroupCount>(passes, 0x1c);
    Byte result = 0;
    for (GroupCount i = 0; i < count;) {
        select_material_pass(material_passes(*reference), i);
        const auto flags = read_field<Word>(dxg_material_pass_record_100b6bcc, 0);
        if (!(mask & flags) && (flags & 0x31u))
            result |= call_group_child<Byte>(reference->child, 0x14);
        i = static_cast<GroupCount>(static_cast<Word>(dxg_material_pass_index_100b6bc8) + 1u);
        dxg_material_pass_index_100b6bc8 = i;
    }
    return result;
}

} // namespace

void __cdecl disable_material_lighting_10054d30() {
    if (dxg_traversal_transition_guard_100ab190) {
        const Word pass = dxg_traversal_pass_100c58b4;
        if (pass != 1 && pass != 3 && pass != 4) return;
    }
    set_material_render_state(0x89, 0);
    dxg_traversal_pass_100c58b4 = 2;
}

namespace {

#pragma pack(push, 1)
struct AppearanceSource {
    Byte header[8];
    const char* name;
    void* textures[7];
    double ambient[3], diffuse[3], specular[3];
    double shininess;
    double reflectivity;
    double opacity;
    Word flags;
    std::int32_t environment_index;
    float texcoord_scale, normal_scale, luminosity_scale;
};

struct AppearancePass {
    Word flags;
    Word texture_count;
    Byte lit, coordinate_mode;
    std::uint16_t gap;
    Word textures[4];
};

struct AppearanceState {
    MethodTable methods;
    Word references, lighting, textured, use_vertex_color, vertex_color;
    Word depth_write, alpha_test, alpha_reference, depth_function, depth_bias;
    Word blend, source_blend, destination_blend;
    float colors[17];
    Word stage[6];
    Byte custom_fog;
    float fog[4], bump[4], luminosity_scale, luminosity_offset;
};

struct AppearanceTwoStageState {
    AppearanceState base;
    Word stage[6];
};

struct AppearancePassList {
    MethodTable methods;
    Word references;
    AppearanceState* states[5];
    GroupCount pass_count;
    Word texture_mask;
    AppearancePass passes[5];
    float ambient[4], diffuse[4], specular[4];
    float opacity, specular_power;
    Word flags;
    GroupCount alpha_mode, environment_index;
    float normal_scale, luminosity_scale;
    Byte alternate;
    Byte tail[3];
};

struct CompiledAppearance {
    MethodTable methods;
    Word references;
    MethodTable archive;
    Word flags;
    GroupBounds bounds;
    MethodTable named_state;
    Word state_type;
    MethodTable texture;
    void* textures[9];
    AppearancePassList* material;
    Byte environment_replaced;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((offsetof(AppearanceSource, name) == 8 && offsetof(AppearanceSource, textures) == 0x0c &&
              offsetof(AppearanceSource, ambient) == 0x28 &&
              offsetof(AppearanceSource, shininess) == 0x70 &&
              offsetof(AppearanceSource, flags) == 0x88 &&
              offsetof(AppearanceSource, luminosity_scale) == 0x98), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledAppearance) == 0x61 && offsetof(CompiledAppearance, bounds) == 0x10 &&
              offsetof(CompiledAppearance, named_state) == 0x2c &&
              offsetof(CompiledAppearance, texture) == 0x34 && offsetof(CompiledAppearance, textures) == 0x38 &&
              offsetof(CompiledAppearance, material) == 0x5c), "");
NR_ASSERT_LAYOUT_32((sizeof(AppearancePassList) == 0x100 && offsetof(AppearancePassList, pass_count) == 0x1c &&
              offsetof(AppearancePassList, passes) == 0x24 && offsetof(AppearancePassList, ambient) == 0xb0 &&
              offsetof(AppearancePassList, alpha_mode) == 0xec && offsetof(AppearancePassList, alternate) == 0xfc &&
              sizeof(AppearancePass) == 0x1c && offsetof(AppearancePass, textures) == 0x0c), "");
NR_ASSERT_LAYOUT_32((sizeof(AppearanceState) == 0xbd && sizeof(AppearanceTwoStageState) == 0xd5 &&
              offsetof(AppearanceState, colors) == 0x38 && offsetof(AppearanceState, stage) == 0x7c &&
              offsetof(AppearanceState, bump) == 0xa5), "");

struct AppearanceTables {
    const void* const material[3];
    const void* const texture[6];
    const void* const named_state[1];
    const void* const archive[2];
    const void* const root[18];
};
NR_ASSERT_LAYOUT_32((offsetof(AppearanceTables, texture) == 0x0c && offsetof(AppearanceTables, named_state) == 0x24 &&
              offsetof(AppearanceTables, archive) == 0x28 && offsetof(AppearanceTables, root) == 0x30), "");
extern const AppearanceTables appearance_tables_10099f70;
extern const void* const appearance_state_tables_1009a000[4][4];

template<class Material>
void __fastcall retain_appearance_material(Material* material) { ++material->references; }

template<class Material>
Byte __fastcall release_appearance_material(Material* material) {
    if (static_cast<GroupCount>(--material->references) > 0) return 0;
    read_method<DeleteMethod>(material, 8)(material, 1);
    return 1;
}

void* __fastcall delete_appearance_passes_10033160(AppearancePassList* material, void*, Word flags) {
    material->methods = appearance_tables_10099f70.material;
    for (GroupCount i = 0; i < material->pass_count; ++i) {
        if (auto* state = material->states[i]) {
            read_method<ReleaseMethod>(state, 4)(state);
            material->states[i] = nullptr;
        }
    }
    material->pass_count = 0;
    material->methods = world_base_table_10096f50;
    if (flags & 1u) ::_memFree(material);
    return material;
}

void* __fastcall delete_appearance_state_10033290(AppearanceState* state, void*, Word flags) {
    state->methods = appearance_state_tables_1009a000[0];
    state->methods = world_base_table_10096f50;
    if (flags & 1u) ::_memFree(state);
    return state;
}

struct AppearanceCacheNode {
    NamedStateLinks links;
    const AppearancePassList* key;
    AppearancePassList* material;
};
NR_ASSERT_LAYOUT_32((sizeof(AppearanceCacheNode) == 0x18 && offsetof(AppearanceCacheNode, material) == 0x14), "");

int compare_appearance_colors(const AppearancePassList& a, const AppearancePassList& b) {
    constexpr auto offset = offsetof(AppearancePassList, ambient);
    return std::memcmp(reinterpret_cast<const Byte*>(&a) + offset,
                       reinterpret_cast<const Byte*>(&b) + offset, 12 * sizeof(float));
}

int compare_appearance_float(const float& a, const float& b) {
    if (a < b) return -1;
    return a > b ? 1 : 0;
}

// 1002DE20 orders only material state. Texture identity belongs to the root.
bool appearance_material_less(const AppearancePassList& a, const AppearancePassList& b) {
#define DXG_COMPARE_MATERIAL(field) if (a.field < b.field) return true; if (b.field < a.field) return false
    DXG_COMPARE_MATERIAL(alternate);
    if (a.texture_mask != b.texture_mask)
        return static_cast<GroupCount>(a.texture_mask) < static_cast<GroupCount>(b.texture_mask);
    if (const auto order = compare_appearance_float(a.opacity, b.opacity)) return order < 0;
    if (const auto order = compare_appearance_float(a.specular_power, b.specular_power)) return order < 0;
    DXG_COMPARE_MATERIAL(alpha_mode);
    if (a.flags != b.flags) return static_cast<GroupCount>(a.flags) < static_cast<GroupCount>(b.flags);
    DXG_COMPARE_MATERIAL(environment_index);
    if (const auto order = compare_appearance_float(a.normal_scale, b.normal_scale)) return order < 0;
    if (const auto order = compare_appearance_float(a.luminosity_scale, b.luminosity_scale)) return order < 0;
#undef DXG_COMPARE_MATERIAL
    return compare_appearance_colors(a, b) < 0;
}

// 1002DD00 deliberately ignores three texture-presence bits for sharing only pass zero.
bool same_appearance_base_pass(const AppearancePassList& a, const AppearancePassList& b) {
    return a.alternate == b.alternate && !((a.texture_mask ^ b.texture_mask) & 0xffffff5du) &&
           a.flags == b.flags && nr2003::core::binding_equal_float(a.opacity, b.opacity) &&
           nr2003::core::binding_equal_float(a.specular_power, b.specular_power) &&
           a.alpha_mode == b.alpha_mode && compare_appearance_colors(a, b) == 0 &&
           a.environment_index == b.environment_index &&
           nr2003::core::binding_equal_float(a.normal_scale, b.normal_scale) &&
           nr2003::core::binding_equal_float(a.luminosity_scale, b.luminosity_scale);
}

NamedStateTree& appearance_cache() {
    return *static_cast<NamedStateTree*>(dxg_material_cache_100b6b5c());
}

AppearanceCacheNode* appearance_cache_node(NamedStateLinks* link) {
    return reinterpret_cast<AppearanceCacheNode*>(link);
}

// 10033880 and 10033BC0 resolve the same lower bound.
AppearanceCacheNode* find_appearance_material(NamedStateTree& tree, const AppearancePassList& key) {
    if (!tree.count) return nullptr;
    AppearanceCacheNode* candidate = nullptr;
    for (auto* link = tree.end.left; link;) {
        auto* const node = appearance_cache_node(link);
        if (appearance_material_less(*node->key, key)) {
            link = link->right;
        } else {
            candidate = node;
            link = link->left;
        }
    }
    return candidate && !appearance_material_less(key, *candidate->key) ? candidate : nullptr;
}

// 100338E0 does not retain the key or the value.
bool insert_appearance_material(NamedStateTree& tree, AppearancePassList* material) {
    check_dxg_material_pool_exit_10033be0();
    void* storage = nullptr;
    if (!::_memAlloc(&storage, sizeof(AppearanceCacheNode)) || !storage) return false;
    auto* const node = ::new (storage) AppearanceCacheNode{{0, nullptr, nullptr, nullptr}, material, material};
    auto* parent = &tree.end;
    auto** slot = &parent->left;
    while (*slot) {
        parent = *slot;
        slot = appearance_material_less(*material, *appearance_cache_node(parent)->key) ? &parent->left
                                                                                       : &parent->right;
    }
    node->links.parent = parent;
    *slot = &node->links;
    restore_named_state_colors(&tree.end, &node->links);
    tree.count = tree.count + 1u;
    return true;
}

NamedStateLinks* next_appearance_material(NamedStateLinks* link) {
    if (link->right) {
        link = link->right;
        while (link->left) link = link->left;
        return link;
    }
    while (link == link->parent->right) link = link->parent;
    return link->parent;
}

void share_appearance_base_pass(NamedStateTree& tree, AppearancePassList* material) {
    auto* link = tree.end.left;
    if (!link) return;
    while (link->left) link = link->left;
    for (; link != &tree.end; link = next_appearance_material(link)) {
        auto* const other = appearance_cache_node(link)->material;
        if (other == material || !same_appearance_base_pass(*material, *other)) continue;
        auto*& state = material->states[0];
        read_method<ReleaseMethod>(state, 4)(state);
        state = other->states[0];
        read_method<ReferenceMethod>(state, 0)(state);
        break;
    }
}

void set_appearance_tables(CompiledAppearance& self) {
    self.methods = appearance_tables_10099f70.root;
    self.archive = appearance_tables_10099f70.archive;
    self.named_state = appearance_tables_10099f70.named_state;
    self.texture = appearance_tables_10099f70.texture;
}

// 1002C3C0 removes the last material from its non-owning cache before releasing it.
void* __fastcall delete_appearance_10033190(CompiledAppearance* self, void*, Word flags) {
    set_appearance_tables(*self);
    for (auto*& texture : self->textures) {
        release_node_100073d0(texture);
        texture = nullptr;
    }
    if (auto* const material = self->material) {
        auto& tree = appearance_cache();
        if (material->references == 1) {
            if (auto* const node = find_appearance_material(tree, *material)) {
                tree.count = tree.count - 1u;
                reinterpret_cast<RBNodeBase*>(&tree.end)->Remove(reinterpret_cast<RBNodeBase*>(&node->links));
                node->links.left = nullptr;
                node->links.right = nullptr;
                node->links.parent = nullptr;
                check_dxg_material_pool_exit_10033be0();
                check_dxg_material_pool_exit_10033be0();
                ::_memFree(node);
            }
        }
        read_method<ReleaseMethod>(material, 4)(material);
    }
    self->material = nullptr;
    self->named_state = inner_base_1009795c;
    self->methods = dxg_compiled_root_table_10097670;
    if (flags & 1u) ::_memFree(self);
    return self;
}

void* __fastcall delete_appearance_named_10033c40(Byte* view, void*, Word flags) {
    return delete_appearance_10033190(reinterpret_cast<CompiledAppearance*>(view - 0x2c), nullptr, flags);
}

// 100330A0. There are three separate interfaces at +8, +0x2c and +0x34.
CompiledAppearance* construct_appearance_100330a0(void* storage) {
    auto* const self = ::new (storage) CompiledAppearance;
    self->references = 1;
    self->flags = 0;
    for (auto& coordinate : self->bounds.coordinates) coordinate = 0;
    self->bounds.valid = 0;
    self->state_type = 3;
    self->material = nullptr;
    self->environment_replaced = 0;
    set_appearance_tables(*self);
    for (auto*& texture : self->textures) texture = nullptr;
    return self;
}

CompiledAppearance* allocate_appearance(const void* source) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledAppearance)) || !storage) return nullptr;
    auto* const self = construct_appearance_100330a0(storage);
    if (::_memAlloc(&storage, sizeof(AppearancePassList)) && storage) {
        auto* const material = ::new (storage) AppearancePassList;
        material->methods = appearance_tables_10099f70.material;
        material->references = 1;
        material->pass_count = 0;
        material->texture_mask = 0;
        material->flags = 0;
        material->alpha_mode = 0;
        material->environment_index = -1;
        material->normal_scale = 1;
        material->luminosity_scale = 1;
        material->alternate = 0;
        self->material = material;
        for (auto*& state : material->states) state = nullptr;
        const auto* name = read_field<const char*>(source, 8);
        if (!name || register_dxg_named_state_100264a0(dxg_light_parent_100b6a9c, nullptr,
                                                      name, &self->named_state) == 1)
            return self;
    }
    release_node_100073d0(self);
    return nullptr;
}

CompiledAppearance& appearance_from_texture(Byte* view) {
    return *reinterpret_cast<CompiledAppearance*>(view - offsetof(CompiledAppearance, texture));
}

// 1002E040/160 take a Texture view, but store and retain its root.
template<unsigned Index>
Word __fastcall set_appearance_texture(Byte* view, void*, Byte* texture_view) {
    auto*& old = appearance_from_texture(view).textures[Index];
    if (!texture_view || !old) return 0;
    auto* const texture = texture_view - 0x34;
    retain_group_archive(texture);
    if (old) release_group_archive(old);
    old = texture;
    return 1;
}

// 1002E090/130/1B0 retain through the returned view.
template<unsigned Index>
Word __fastcall get_appearance_texture(Byte* view, void*, void** result) {
    auto* const texture = static_cast<Byte*>(appearance_from_texture(view).textures[Index]);
    if (!texture) {
        *result = nullptr;
        return 0;
    }
    auto* const texture_view = texture + 0x34;
    *result = texture_view;
    read_method<ReferenceMethod>(texture_view, 0)(texture_view);
    return 1;
}

using AppearanceFilter = Byte (__cdecl*)(Word);
Word __fastcall set_appearance_environment_1002e0c0(Byte* view, void*, Byte* texture_view, AppearanceFilter filter) {
    auto& self = appearance_from_texture(view);
    auto*& old = self.textures[6];
    if (!texture_view || (!old && self.material->environment_index < 0)) return 0;
    auto* const texture = texture_view - 0x34;
    if (filter && !self.environment_replaced && !filter(read_field<Word>(old, 0x54))) return 1;
    self.environment_replaced = 1;
    retain_group_archive(texture);
    if (old) release_group_archive(old);
    old = texture;
    return 1;
}

void __fastcall set_appearance_environment_view_1002db40(CompiledAppearance* self, void*, Byte* texture,
                                                        AppearanceFilter filter, Word) {
    if (texture && self->textures[6])
        call_group_child<Word>(&self->texture, 8, texture, filter);
}

template<unsigned Offset>
void __fastcall forward_appearance_textures(CompiledAppearance* self) {
    for (auto* texture : self->textures) if (texture) call_group_child<void>(texture, Offset);
}

char compiled_appearance_name_100aadc8[] = "CompiledAppearance";
const char* __fastcall appearance_name_10033110(void*) { return compiled_appearance_name_100aadc8; }

#define DXG_APPEARANCE_SLOT(method) reinterpret_cast<const void*>(method)
const AppearanceTables appearance_tables_10099f70{
    {DXG_APPEARANCE_SLOT(retain_appearance_material<AppearancePassList>),
     DXG_APPEARANCE_SLOT(release_appearance_material<AppearancePassList>),
     DXG_APPEARANCE_SLOT(delete_appearance_passes_10033160)},
    {DXG_APPEARANCE_SLOT(set_appearance_texture<2>), DXG_APPEARANCE_SLOT(get_appearance_texture<2>),
     DXG_APPEARANCE_SLOT(set_appearance_environment_1002e0c0), DXG_APPEARANCE_SLOT(get_appearance_texture<6>),
     DXG_APPEARANCE_SLOT(set_appearance_texture<4>), DXG_APPEARANCE_SLOT(get_appearance_texture<4>)},
    {DXG_APPEARANCE_SLOT(delete_appearance_named_10033c40)},
    {DXG_APPEARANCE_SLOT(retain_node_archive_1004a690), DXG_APPEARANCE_SLOT(release_node_archive_1004a6a0)},
    {DXG_APPEARANCE_SLOT(appearance_name_10033110), DXG_APPEARANCE_SLOT(delete_appearance_10033190),
     DXG_APPEARANCE_SLOT(finalize_material_reference_10019e10),
     DXG_APPEARANCE_SLOT(dxg_empty_exit_callback_10027a00), DXG_APPEARANCE_SLOT(dxg_empty_exit_callback_10027a00),
     DXG_APPEARANCE_SLOT(default_false_10005eb0), DXG_APPEARANCE_SLOT(dxg_empty_exit_callback_10027a00),
     DXG_APPEARANCE_SLOT(dxg_empty_exit_callback_10027a00), DXG_APPEARANCE_SLOT(dxg_empty_exit_callback_10027a00),
     DXG_APPEARANCE_SLOT(default_one_word_10027a10), DXG_APPEARANCE_SLOT(default_true_10005ef0),
     DXG_APPEARANCE_SLOT(set_appearance_environment_view_1002db40), DXG_APPEARANCE_SLOT(default_three_words_1001d570),
     DXG_APPEARANCE_SLOT(default_two_words_10033440), DXG_APPEARANCE_SLOT(forward_appearance_textures<0x38>),
     DXG_APPEARANCE_SLOT(forward_appearance_textures<0x3c>), DXG_APPEARANCE_SLOT(default_true_10005ef0),
     DXG_APPEARANCE_SLOT(dxg_empty_exit_callback_10027a00)},
};
#undef DXG_APPEARANCE_SLOT

template<unsigned Offset, class T = GroupCount>
T appearance_config() {
    const auto* bytes = reinterpret_cast<const volatile Byte*>(&dxg_texture_config_100b5c14);
    struct __attribute__((packed)) Cell { T value; };
    return reinterpret_cast<const volatile Cell*>(bytes + Offset)->value;
}

Word appearance_color_channel(float value) {
    return static_cast<Word>(truncate_10085ce4(static_cast<long double>(value) * 255.0L));
}

Word appearance_vertex_color(const AppearancePassList& material) {
    Word color = appearance_color_channel(material.diffuse[3]);
    for (unsigned i = 0; i != 3; ++i) color = (color << 8) | appearance_color_channel(material.diffuse[i]);
    return color;
}

Word appearance_fog_color(const AppearanceState& state) {
    if (!state.custom_fog) {
        const Word green = appearance_color_channel(dxg_traversal_fog_color_100ab184[1]) & 0xffu;
        const Word red = appearance_color_channel(dxg_traversal_fog_color_100ab184[0]) | 0xffffff00u;
        const Word blue = appearance_color_channel(dxg_traversal_fog_color_100ab184[2]) & 0xffu;
        return (((red << 8) | green) << 8) | blue;
    }
    const Word red = appearance_color_channel(state.fog[0]) & 0xffu;
    const Word alpha = appearance_color_channel(state.fog[3]);
    const Word green = appearance_color_channel(state.fog[1]) & 0xffu;
    const Word blue = appearance_color_channel(state.fog[2]) & 0xffu;
    return (alpha << 24) | (red << 16) | (green << 8) | blue;
}

void apply_appearance_render_states(AppearanceState* state) {
    set_material_render_state(0x22, appearance_fog_color(*state));
    set_material_render_state(0x0f, state->alpha_test);
    set_material_render_state(0x18, state->alpha_reference);
    set_material_render_state(0x0e, state->depth_write);
    set_material_render_state(0x17, state->depth_function);
    set_material_render_state(0x2f, state->depth_bias);
    set_material_render_state(0x1b, state->blend);
    set_material_render_state(0x13, state->source_blend);
    set_material_render_state(0x14, state->destination_blend);
}

void apply_appearance_lighting(const AppearanceState& state, bool dot_product) {
    if (!dxg_related_instance_lighting_100ab158) {
        set_material_render_state(0x89, 0);
    } else if (state.lighting == 0) {
        disable_material_lighting_10054d30();
    } else {
        if (!dot_product) set_material_stage_state(0, 1, 4);
        if (state.lighting == 1) dxg_traversal_begin_ambient_10054d70();
        else dxg_traversal_finish_lighting_10054e50();
    }
}

void apply_appearance_vertex_color(const AppearanceState& state) {
    dxg_scene_vertex_mode_100b6be0 = state.use_vertex_color ||
                                     (dxg_related_instance_lighting_100ab158 && state.lighting);
    dxg_vertex_packed_color_100aaca0 = state.vertex_color;
}

void clear_unused_appearance_stages() {
    for (Word i = 2; i < 4 && static_cast<GroupCount>(i) < appearance_config<0x0c>(); ++i) {
        reset_dxg_texture_binding_1003bd60(i);
        set_material_stage_state(i, 1, 1);
        set_material_stage_state(i, 4, 1);
    }
}

// 10029F60. Dot-product color needs a second stage even in this one-stage packet.
void __fastcall apply_appearance_single_stage_10029f60(AppearanceState* state) {
    const bool dot_product = state->stage[0] == 0x18;
    apply_appearance_render_states(state);
    for (Word i = 0; i != 6; ++i) set_material_stage_state(0, i + 1, state->stage[i]);
    call_group_child<std::int32_t>(dxg_scene_render_state_100aaf3c, 0x10, state->colors);
    apply_appearance_lighting(*state, dot_product);
    if (appearance_config<8>() > 1) set_material_stage_state(1, 1, 1);
    if (dot_product) {
        set_material_render_state(0x3c, 0x8080ff);
        constexpr Word stages[]{4, 1, 0, 2, 1, 1};
        for (Word i = 0; i != 6; ++i) set_material_stage_state(1, i + 1, stages[i]);
        clear_unused_appearance_stages();
    }
    apply_appearance_vertex_color(*state);
    constexpr Word cleared[]{7, 8, 9, 10, 0x16, 0x17};
    for (Word stage : cleared) set_material_stage_state(0, stage, 0);
}

// 1002A360. All four bump coefficients are rounded before the first bump-state call.
void __fastcall apply_appearance_two_stages_1002a360(AppearanceTwoStageState* state) {
    auto& base = state->base;
    apply_appearance_render_states(&base);
    for (Word i = 0; i != 6; ++i) set_material_stage_state(0, i + 1, base.stage[i]);
    for (Word i = 0; i != 6; ++i) set_material_stage_state(1, i + 1, state->stage[i]);
    const auto* renderer = dxg_active_renderer_100b5aa0;
    float bump[4];
    constexpr unsigned order[]{2, 1, 3, 0};
    for (unsigned i : order)
        nr2003::core::binding_store_float(bump + i,
            static_cast<long double>(read_field<float>(renderer, 0x15 + 4 * i)) * base.bump[i]);
    for (Word i = 0; i != 4; ++i) set_material_stage_state(0, i + 7, read_field<Word>(bump, i * 4));
    set_material_stage_state(0, 0x16, read_field<Word>(&base, 0xb5));
    set_material_stage_state(0, 0x17, read_field<Word>(&base, 0xb9));
    apply_appearance_lighting(base, false);
    clear_unused_appearance_stages();
    call_group_child<std::int32_t>(dxg_scene_render_state_100aaf3c, 0x10, base.colors);
    apply_appearance_vertex_color(base);
}

// 1002A7A0 is a native empty alternate callback; 1002A7B0 binds material only.
void __fastcall apply_appearance_four_stages_1002a7b0(AppearanceState* state) {
    apply_appearance_render_states(state);
    call_group_child<std::int32_t>(dxg_scene_render_state_100aaf3c, 0x10, state->colors);
    apply_appearance_vertex_color(*state);
}

enum class AppearanceStateKind { single, two_stage, alternate, four_stage };
#define DXG_APPEARANCE_SLOT(method) reinterpret_cast<const void*>(method)
#define DXG_APPEARANCE_STATE(callback) {DXG_APPEARANCE_SLOT(retain_appearance_material<AppearanceState>), \
    DXG_APPEARANCE_SLOT(release_appearance_material<AppearanceState>), \
    DXG_APPEARANCE_SLOT(delete_appearance_state_10033290), DXG_APPEARANCE_SLOT(callback)}
const void* const appearance_state_tables_1009a000[4][4]{
    DXG_APPEARANCE_STATE(apply_appearance_single_stage_10029f60),
    DXG_APPEARANCE_STATE(apply_appearance_two_stages_1002a360),
    DXG_APPEARANCE_STATE(dxg_empty_exit_callback_10027a00),
    DXG_APPEARANCE_STATE(apply_appearance_four_stages_1002a7b0),
};
#undef DXG_APPEARANCE_STATE
#undef DXG_APPEARANCE_SLOT

// 100331C0, 1002CAD0, 1002CC60, 1002CD60.
AppearanceState* allocate_appearance_state(AppearancePassList& material, AppearanceStateKind kind) {
    const bool two = kind == AppearanceStateKind::two_stage;
    void* storage;
    if (!::_memAlloc(&storage, two ? sizeof(AppearanceTwoStageState) : sizeof(AppearanceState)) || !storage)
        return nullptr;
    AppearanceState* state;
    if (two) {
        auto* extended = ::new (storage) AppearanceTwoStageState;
        constexpr Word defaults[]{1, 2, 0, 1, 2, 0};
        std::memcpy(extended->stage, defaults, sizeof defaults);
        state = &extended->base;
    } else {
        state = ::new (storage) AppearanceState;
    }
    state->methods = appearance_state_tables_1009a000[static_cast<unsigned>(kind)];
    state->references = 1;
    state->lighting = state->textured = state->use_vertex_color = 0;
    state->vertex_color = 0xffffffffu;
    state->depth_write = state->alpha_test = state->alpha_reference = 1;
    state->depth_function = 4;
    state->depth_bias = state->blend = 0;
    state->source_blend = 5;
    state->destination_blend = 6;
    for (unsigned i = 0; i != 17; ++i) state->colors[i] = i < 8 ? 1.0f : 0.0f;
    constexpr Word defaults[]{1, 2, 0, 1, 2, 0};
    std::memcpy(state->stage, defaults, sizeof defaults);
    state->custom_fog = 0;
    for (auto& value : state->bump) value = 0;
    state->luminosity_scale = state->luminosity_offset = 0;
    material.states[material.pass_count] = state;
    return state;
}

// 1002CE60 and 1002CEB0. A one-texture packet keeps the index even when untextured.
Word add_appearance_pass(AppearancePassList& material, Word flags, Byte lit, Word texture) {
    const auto i = material.pass_count;
    auto& pass = material.passes[i];
    pass.flags = flags;
    pass.texture_count = material.states[i]->textured != 0;
    pass.lit = lit;
    pass.coordinate_mode = 0;
    pass.textures[0] = texture;
    ++material.pass_count;
    return 1;
}

void add_appearance_two_texture_pass(AppearancePassList& material, Word flags, Byte lit, Word first, Word second) {
    auto& pass = material.passes[material.pass_count++];
    pass.flags = flags;
    pass.texture_count = 2;
    pass.lit = lit;
    pass.coordinate_mode = 0;
    pass.textures[0] = first;
    pass.textures[1] = second;
}

void set_appearance_stage(AppearanceState& state, Word color_op, Word alpha_op) {
    const Word stage[]{color_op, 2, 0, alpha_op, 2, 0};
    std::memcpy(state.stage, stage, sizeof stage);
}

void set_appearance_draw_fog(AppearanceState& state, float channel) {
    state.custom_fog = 1;
    state.fog[0] = state.fog[1] = state.fog[2] = channel;
    state.fog[3] = 1;
}

void set_appearance_pass_blend(AppearanceState& state, Word src, Word dst) {
    state.blend = 1;
    state.source_blend = src;
    state.destination_blend = dst;
}

Byte set_appearance_pass_lighting(AppearanceState& state, Word flags) {
    state.lighting = (flags & 4u) ? 0 : (flags & 2u) ? 1 : 2;
    return state.lighting == 2;
}

// 1002D390. This pass carries the fixed-function material, or a white textured material.
bool build_appearance_base_pass(CompiledAppearance& self, bool separate_light, bool specular) {
    auto& material = *self.material;
    auto* const state = allocate_appearance_state(material, AppearanceStateKind::single);
    if (!state) return false;
    const auto alpha = material.alpha_mode;
    state->depth_write = alpha != 2;
    state->depth_bias = dxg_traversal_vertex_phase_100b6be4 + material.pass_count;
    const Byte lit = set_appearance_pass_lighting(*state, self.flags);
    set_appearance_stage(*state, (separate_light || (self.flags & 4u)) ? 2 : 4,
                         !separate_light && !(self.flags & 4u) && alpha == 0 ? 3 : 2);
    if (!separate_light) {
        for (auto& value : state->colors) value = 0;
        if (specular) {
            std::memcpy(state->colors + 8, material.specular, sizeof material.specular);
            state->colors[16] = material.specular_power;
        }
        if (self.textures[2]) {
            for (unsigned i = 0; i != 8; ++i) state->colors[i] = i % 4 == 3 ? material.opacity : 1.0f;
        } else {
            std::memcpy(state->colors, material.diffuse, sizeof material.diffuse);
            std::memcpy(state->colors + 4, material.ambient, sizeof material.ambient);
        }
    }
    state->alpha_test = alpha != 0;
    state->alpha_reference = alpha == 0 || (!separate_light && alpha == 2) ? 1 : 0xd2;
    if (alpha) set_appearance_pass_blend(*state, 5, 6);
    state->textured = self.textures[2] != nullptr;
    if (state->lighting != 2 && !state->textured) {
        state->use_vertex_color = 1;
        state->vertex_color = appearance_vertex_color(material);
    }
    return add_appearance_pass(material, 1, lit, 2) != 0;
}

// 1002D6F0. A lit appearance without a base texture uses the light map in pass zero.
bool build_appearance_light_only_pass(CompiledAppearance& self) {
    auto& material = *self.material;
    auto* const state = allocate_appearance_state(material, AppearanceStateKind::single);
    if (!state) return false;
    const Byte lit = set_appearance_pass_lighting(*state, self.flags);
    state->depth_bias = dxg_traversal_vertex_phase_100b6be4 + material.pass_count;
    state->use_vertex_color = 1;
    state->vertex_color = appearance_vertex_color(material);
    state->textured = 1;
    state->alpha_test = 0;
    set_appearance_stage(*state, 4, 2);
    return add_appearance_pass(material, 0x10, lit, 4) != 0;
}

// 1002D810 and 1002D170 use the same white, multiplicative light-map packet.
bool build_appearance_light_pass(CompiledAppearance& self) {
    auto& material = *self.material;
    auto* const state = allocate_appearance_state(material, AppearanceStateKind::single);
    if (!state) return false;
    state->depth_bias = dxg_traversal_vertex_phase_100b6be4 + material.pass_count;
    state->depth_write = state->alpha_test = 0;
    state->textured = 1;
    set_appearance_stage(*state, 2, 2);
    set_appearance_pass_blend(*state, 9, 1);
    set_appearance_draw_fog(*state, 1);
    return add_appearance_pass(material, 2, 0, 4) != 0;
}

// 1002D8D0. A specular map can use the dot-product stage or the device fallback.
bool build_appearance_specular_pass(CompiledAppearance& self) {
    auto& material = *self.material;
    auto* const state = allocate_appearance_state(material, AppearanceStateKind::single);
    if (!state) return false;
    state->depth_bias = dxg_traversal_vertex_phase_100b6be4 + material.pass_count;
    for (auto& value : state->colors) value = 0;
    std::memcpy(state->colors + 8, material.specular, sizeof material.specular);
    state->colors[16] = material.specular_power;
    state->depth_write = state->alpha_test = 0;
    state->lighting = 2;
    set_appearance_pass_blend(*state, 2, 2);
    if ((state->textured = self.textures[5] != nullptr)) {
        if (!appearance_config<0x14, Byte>()) {
            state->stage[0] = 2;
            state->stage[1] = 0;
        } else {
            state->source_blend = 5;
            constexpr Word stages[]{0x18, 3, 2, 2, 1, 1};
            std::memcpy(state->stage, stages, sizeof stages);
        }
    }
    set_appearance_draw_fog(*state, 0);
    return add_appearance_pass(material, 8, 1, 5) != 0;
}

// 1002DA40. Environment-only specular uses a constant color, not a light source.
bool build_appearance_environment_pass(CompiledAppearance& self) {
    auto& material = *self.material;
    auto* const state = allocate_appearance_state(material, AppearanceStateKind::single);
    if (!state) return false;
    state->depth_bias = dxg_traversal_vertex_phase_100b6be4 + material.pass_count;
    state->depth_write = state->alpha_test = 0;
    state->textured = state->use_vertex_color = 1;
    const Word value = static_cast<Word>(truncate_10085ce4(
        static_cast<long double>(material.specular_power) * 1.9921875L));
    const Word channel = value & 0xffu;
    state->vertex_color = ((value | 0xffffff00u) << 16) | (channel << 8) | channel;
    set_appearance_stage(*state, 4, 2);
    set_appearance_pass_blend(*state, 2, 2);
    set_appearance_draw_fog(*state, 0);
    return add_appearance_pass(material, 4, 1, 6) != 0;
}

// 1002CF00 and 1002D000 configure their second stage at packet +0xbd.
bool build_appearance_two_stage_pass(CompiledAppearance& self, bool light_map) {
    auto& material = *self.material;
    auto* const state = allocate_appearance_state(material, AppearanceStateKind::two_stage);
    if (!state) return false;
    auto* const two = reinterpret_cast<AppearanceTwoStageState*>(state);
    state->depth_bias = dxg_traversal_vertex_phase_100b6be4 + material.pass_count;
    state->textured = 1;
    if (light_map) {
        const Byte lit = set_appearance_pass_lighting(*state, self.flags);
        state->alpha_test = material.alpha_mode != 0;
        state->alpha_reference = state->alpha_test ? 0xd2 : 1;
        if (state->alpha_test) set_appearance_pass_blend(*state, 5, 6);
        set_appearance_stage(*state, 2, 2);
        constexpr Word stages[]{4, 2, 1, 3, 2, 1};
        std::memcpy(two->stage, stages, sizeof stages);
        add_appearance_two_texture_pass(material, 0x10, lit, 2, 4);
    } else {
        state->depth_write = state->alpha_test = 0;
        set_appearance_stage(*state, 4, 2);
        state->stage[5] = 1;
        constexpr Word stages[]{4, 2, 1, 2, 2, 0};
        std::memcpy(two->stage, stages, sizeof stages);
        set_appearance_pass_blend(*state, 2, 2);
        set_appearance_draw_fog(*state, 0);
        add_appearance_two_texture_pass(material, 4, 1, 6, 5);
    }
    return true;
}

// 1002D0E0. Four-texture path defers the stage programming to geometry.
bool build_appearance_four_stage_pass(CompiledAppearance& self) {
    auto& material = *self.material;
    auto* const state = allocate_appearance_state(material, AppearanceStateKind::four_stage);
    if (!state) return false;
    state->alpha_test = 0;
    state->textured = 1;
    auto& pass = material.passes[material.pass_count++];
    pass.flags = 0x80;
    pass.texture_count = 4;
    pass.lit = 1;
    pass.coordinate_mode = 0;
    constexpr Word textures[]{6, 5, 2, 8};
    std::memcpy(pass.textures, textures, sizeof textures);
    return true;
}

// 1002C990. The first stage supplies bump coefficients, the second samples the environment.
bool build_appearance_bump_pass(CompiledAppearance& self) {
    auto& material = *self.material;
    auto* const state = allocate_appearance_state(material, AppearanceStateKind::two_stage);
    if (!state) return false;
    auto* const two = reinterpret_cast<AppearanceTwoStageState*>(state);
    state->depth_bias = dxg_traversal_vertex_phase_100b6be4 + material.pass_count * 8;
    state->depth_write = state->alpha_test = 0;
    state->textured = 1;
    state->stage[0] = appearance_config<0x32>() == 1 ? 0x16 : 0x17;
    state->stage[3] = 1;
    for (unsigned i = 0; i != 8; ++i) state->colors[i] = 0;
    set_appearance_pass_blend(*state, 2, 2);
    set_appearance_draw_fog(*state, 0);
    for (auto& value : state->bump) value = material.normal_scale;
    state->luminosity_scale = material.luminosity_scale;
    constexpr Word stages[]{7, 2, 1, 1, 2, 0};
    std::memcpy(two->stage, stages, sizeof stages);
    add_appearance_two_texture_pass(material, 4, 1, 0, 6);
    return true;
}

// 1002C520 / 1002C6E0. The morph overlay builder at 1002DB30 returns zero natively.
bool build_appearance_standard_passes(CompiledAppearance& self, double shininess, bool multi_stage) {
    auto& material = *self.material;
    const bool morph = self.textures[7] != nullptr;
    const bool light_map = self.textures[4] && material.alpha_mode != 2;
    const bool light_only = !self.textures[2] && light_map && !morph;
    const bool environment = self.textures[6] && !self.textures[5];
    const bool local_environment = environment && !self.textures[0];
    const bool shiny = shininess > 0;
    const bool specular_in_base = shiny && !morph && !light_map && !self.textures[5] &&
                                  material.alpha_mode == 0 &&
                                  (multi_stage ? !self.textures[6] && !self.textures[0] : !local_environment);
    const bool extra_specular = shiny && !specular_in_base;
    GroupCount base = -1;

    if (multi_stage) {
        const bool capable = dxg_supports_four_texture_stages_1000d684(dxg_active_renderer_100b5aa0) != 0;
        if (light_only) {
            if (!build_appearance_light_only_pass(self)) return false;
        } else if (morph) {
            if (!build_appearance_base_pass(self, light_map, specular_in_base)) return false;
            return false; // 1002DB30: xor eax,eax; ret 8
        } else if (light_map) {
            if (!build_appearance_two_stage_pass(self, true)) return false;
        } else if (capable && (self.flags & 0x80u) && !(self.flags & 4u) &&
                   extra_specular && material.alpha_mode == 0 && self.textures[2] &&
                   self.textures[5] && self.textures[6]) {
            return build_appearance_four_stage_pass(self);
        } else {
            if (!build_appearance_base_pass(self, false, specular_in_base)) return false;
            base = material.pass_count - 1;
        }
    } else if (light_only) {
        if (!build_appearance_light_only_pass(self)) return false;
    } else {
        if (!build_appearance_base_pass(self, light_map, specular_in_base)) return false;
        base = material.pass_count - 1;
        if (morph) return false; // 1002DB30
        if (light_map && !build_appearance_light_pass(self)) return false;
    }
    if (!extra_specular) return true;
    if (multi_stage && self.textures[6] && self.textures[5]) {
        if (!build_appearance_two_stage_pass(self, false)) return false;
        if (base >= 0) material.passes[base].coordinate_mode = 1;
    } else if (multi_stage ? environment : local_environment) {
        if (!build_appearance_environment_pass(self)) return false;
        if (base >= 0) material.passes[base].coordinate_mode = 2;
    } else if (!build_appearance_specular_pass(self)) {
        return false;
    }
    return true;
}

// 1002C4D0 / 1002D230. The primary caller intentionally ignores this mode's result.
bool build_appearance_override_passes(CompiledAppearance& self, bool bump) {
    auto& material = *self.material;
    auto* const state = allocate_appearance_state(material, AppearanceStateKind::single);
    if (!state) return false;
    state->textured = self.textures[2] != nullptr;
    if (!state->textured) {
        state->use_vertex_color = 1;
        state->vertex_color = appearance_vertex_color(material);
    }
    state->depth_bias = dxg_traversal_vertex_phase_100b6be4 + material.pass_count;
    const Byte lit = set_appearance_pass_lighting(*state, self.flags);
    set_appearance_stage(*state, (self.flags & 4u) ? 2 : 4, 2);
    state->alpha_test = 0;
    state->source_blend = 9;
    state->destination_blend = 1;
    add_appearance_pass(material, 1, lit, 2);
    const bool success = !bump || build_appearance_bump_pass(self);
    if (self.textures[4] && !build_appearance_light_pass(self)) return false;
    return success;
}

void classify_appearance_alpha(CompiledAppearance& self) {
    auto& material = *self.material;
    material.alpha_mode = 0;
    if (material.flags & 1u) return;
    if (auto* texture = self.textures[2]) {
        if (read_field<Byte>(texture, 0x89)) material.alpha_mode = 1;
        else if (read_field<Byte>(texture, 0x88)) material.alpha_mode = 2;
        else if (material.opacity > 0.99f) material.flags |= 1u;
    }
    if (material.opacity < 1.0f) material.alpha_mode = 2;
}

bool reuse_appearance_material(CompiledAppearance& self, NamedStateTree& cache) {
    auto* const node = find_appearance_material(cache, *self.material);
    if (!node) return false;
    read_method<ReleaseMethod>(self.material, 4)(self.material);
    self.material = nullptr;
    auto* const material = node->material;
    read_method<ReferenceMethod>(material, 0)(material);
    self.material = material;
    return true;
}
} // namespace

// 1002B9E0. Seven primary readers are visited in source order.
void* __cdecl build_dxg_descriptor_1002b9e0(void* source, Word first, Word second) {
    const auto& record = *static_cast<const AppearanceSource*>(source);
    double shininess = record.shininess;
    if ((record.flags & 2u) && !record.textures[4] && shininess != 0) shininess = 0;
    auto* const self = allocate_appearance(source);
    if (!self) return nullptr;

    auto& material = *self->material;
    material.flags = record.flags;
    nr2003::core::binding_store_float(&material.specular_power, static_cast<long double>(shininess) * 127.0L + 1.0L);
    nr2003::core::binding_store_float(&material.opacity, record.opacity);
    for (unsigned i = 0; i != 3; ++i) nr2003::core::binding_store_float(material.ambient + i, record.ambient[i]);
    material.ambient[3] = material.opacity;
    for (unsigned i = 0; i != 3; ++i) nr2003::core::binding_store_float(material.diffuse + i, record.diffuse[i]);
    material.diffuse[3] = material.opacity;
    for (unsigned i = 0; i != 3; ++i) nr2003::core::binding_store_float(material.specular + i, record.specular[i]);
    material.specular[3] = 1;
    material.environment_index = record.environment_index;
    material.normal_scale = record.normal_scale;
    material.luminosity_scale = record.luminosity_scale;

    constexpr unsigned destinations[]{2, 3, 4, 0, 6, 5, 7};
    for (unsigned i = 0; i != 7; ++i) {
        if (auto* texture = record.textures[i]) {
            self->textures[destinations[i]] = acquire_dxg_resource_reader_10007060(texture, first, 0);
            if (!self->textures[destinations[i]]) {
                release_node_100073d0(self);
                return nullptr;
            }
        }
    }
    for (unsigned i = 0; i != 9; ++i) {
        if (self->textures[i]) material.texture_mask |= 1u << (i + 1);
    }
    classify_appearance_alpha(*self);
    self->flags = material.alpha_mode == 2 ? 0x10 : 8;
    if (record.flags & 2u) {
        self->flags |= 2u;
        if (record.flags & 0x10u) self->flags |= 4u;
    }
    if (record.textures[2]) self->flags |= 0x40u;
    if (static_cast<Byte>(second)) self->flags |= 0x80u;

    auto& cache = appearance_cache();
    if (reuse_appearance_material(*self, cache)) return self;
    const auto wants_bump = [&] {
        return self->textures[0] && appearance_config<8>() > 1 && appearance_config<0x32>() != 0;
    };
    bool success = true;
    if (record.flags & 4u) {
        build_appearance_override_passes(*self, wants_bump());
    } else {
        success = build_appearance_standard_passes(*self, shininess, appearance_config<8>() > 1 && !(record.flags & 8u));
        if (success && wants_bump()) success = build_appearance_bump_pass(*self);
    }
    if (success) {
        success = insert_appearance_material(cache, &material);
        if (record.flags & 8u) share_appearance_base_pass(cache, &material);
    }
    if (success) return self;
    release_node_100073d0(self);
    return nullptr;
}

// 1002C030. A failed optional texture read is allowed; so is a failed pass allocation
// if the material itself can still be cached.
void* __cdecl build_dxg_alternate_1002c030(void* source, Word first) {
    auto* const self = allocate_appearance(source);
    if (!self) return nullptr;
    auto& material = *self->material;
    material.specular_power = 0;
    material.opacity = 1;
    for (unsigned i = 0; i != 4; ++i) {
        material.ambient[i] = material.diffuse[i] = material.specular[i] = 0;
    }
    material.normal_scale = material.luminosity_scale = 0;
    material.alternate = 1;
    if (auto* texture = read_field<void*>(source, 0x0c))
        self->textures[2] = acquire_dxg_alternate_reader_10007180(texture, first);
    classify_appearance_alpha(*self);
    const auto filter = dxg_resource_filter_100b6bf4;
    if (!filter || (self->textures[2] && filter(read_field<Word>(self->textures[2], 0x54)))) {
        material.alternate |= 2u;
        self->flags |= 0x100u;
    }
    self->flags |= material.alpha_mode != 0 ? 0x10u : 8u;

    auto& cache = appearance_cache();
    if (reuse_appearance_material(*self, cache)) return self;
    if (allocate_appearance_state(material, AppearanceStateKind::alternate) &&
        !add_appearance_pass(material, 1, 1, 2)) return self;
    if (insert_appearance_material(cache, &material)) return self;
    release_node_100073d0(self);
    return nullptr;
}

namespace {

void __fastcall draw_material_override_1002aca0(CompiledMaterialReference* reference, void*, void* view) {
    if (!view || !(reference->flags & 0x80u) || !material_visible(reference->bounds)) return;
    if (read_field<Byte>(view, 0x59) && !(reference->detail_mode & 1u)) {
        if (!reference->material || read_field<Word>(material_passes(*reference), 0xec)) return;
    }
    constexpr Word render[][2]{
        {0x22, 0xffffffffu}, {0x0f, 0}, {0x18, 1}, {0x0e, 0}, {0x17, 4},
        {0x2f, 8}, {0x1b, 1}, {0x13, 9}, {0x14, 1},
    };
    for (const auto& state : render) set_material_render_state(state[0], state[1]);
    constexpr Word stages[]{7, 2, 0, 1};
    for (Word i = 0; i != 4; ++i) set_material_stage_state(0, i + 1, stages[i]);
    disable_material_lighting_10054d30();
    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_texture_config_100b5c14);
    if (static_cast<GroupCount>(*reinterpret_cast<const volatile Word*>(config + 8)) > 1)
        set_material_stage_state(1, 1, 1);
    dxg_scene_vertex_mode_100b6be0 = 0;
    constexpr Word disabled[]{7, 8, 9, 10, 0x16, 0x17};
    for (const Word state : disabled) set_material_stage_state(0, state, 0);
    call_group_child<void>(reference->child, 0x24, view);
}

// 1002AE70 and 1002AF40.
template<unsigned Offset>
void __fastcall draw_visible_material_child(CompiledMaterialReference* reference) {
    if (material_visible(reference->bounds)) call_group_child<void>(reference->child, Offset);
}

void __fastcall draw_projected_material_1002aea0(CompiledMaterialReference* reference) {
    GroupBounds projected{};
    project_dxg_group_bounds_100298a0(&projected, &reference->bounds);
    if (!(reference->flags & 0x100u) || !material_visible(projected)) return;
    bind_material_appearance(material_passes(*reference), 0);
    call_group_child<void>(reference->child, 0x1c);
}

#define DXG_MATERIAL_SLOT(method) reinterpret_cast<const void*>(method)
const void* const material_reference_root_100977c0[19]{
    DXG_MATERIAL_SLOT(material_name_1001a110), DXG_MATERIAL_SLOT(delete_material_reference_1001a120),
    DXG_MATERIAL_SLOT(finalize_material_reference_10019e10), DXG_MATERIAL_SLOT(draw_material_passes<true>),
    DXG_MATERIAL_SLOT(draw_material_passes<false>), DXG_MATERIAL_SLOT(test_material_passes_1002ac10),
    DXG_MATERIAL_SLOT(draw_visible_material_child<0x18>), DXG_MATERIAL_SLOT(draw_projected_material_1002aea0),
    DXG_MATERIAL_SLOT(dxg_empty_exit_callback_10027a00), DXG_MATERIAL_SLOT(draw_material_override_1002aca0),
    DXG_MATERIAL_SLOT(default_true_10005ef0), DXG_MATERIAL_SLOT(forward_material_child<0x2c>),
    DXG_MATERIAL_SLOT(forward_material_child<0x30>), DXG_MATERIAL_SLOT(set_material_detail_1001a0a0),
    DXG_MATERIAL_SLOT(forward_material_then_child<0x38>), DXG_MATERIAL_SLOT(forward_material_then_child<0x3c>),
    DXG_MATERIAL_SLOT(test_material_child_1001a0c0), DXG_MATERIAL_SLOT(dxg_empty_exit_callback_10027a00),
    DXG_MATERIAL_SLOT(draw_visible_material_child<0x20>),
};
#undef DXG_MATERIAL_SLOT

CompiledMaterialReference* construct_material_reference_1001a030(void* storage) {
    auto* reference = ::new (storage) CompiledMaterialReference;
    reference->references = 1;
    reference->flags = 0;
    for (auto& coordinate : reference->bounds.coordinates) coordinate = 0;
    reference->bounds.valid = 0;
    reference->material = nullptr;
    reference->child = nullptr;
    reference->detail_values = nullptr;
    reference->detail_mode = 0;
    set_material_reference_tables(*reference);
    return reference;
}

// 10019960. The all array keeps the old references. Replace only draw and detail.
GroupChild wrap_group_material_10019960(CompiledGroup* group) {
    CompiledMaterialReference* wrapper = nullptr;
    const auto unwrap = [&](GroupChildren const volatile& list, const volatile GroupCount& count, bool draw) {
        for (GroupCount i = 0; i < count; ++i) {
            auto* const reference = list[i];
            list[i] = read_field<GroupChild>(reference, 0x30);
            if (!wrapper) {
                // 10001020 seeds its in/out allocation word with the size and ignores its other arguments.
                void* storage;
                if (draw) storage = reinterpret_cast<void*>(sizeof(CompiledMaterialReference));
                if (!::_memAlloc(&storage, sizeof(CompiledMaterialReference)) || !storage) return false;
                wrapper = construct_material_reference_1001a030(storage);
                auto* const material = read_field<GroupChild>(reference, 0x2c);
                // The native copy includes the three bytes after the validity byte.
                std::memcpy(&wrapper->bounds, &group->bounds, sizeof group->bounds);
                wrapper->flags = group->flags;
                wrapper->child = group;
                wrapper->material = material;
                retain_group_archive(material);
            }
            retain_group_archive(list[i]);
            release_group_archive(reference);
        }
        return true;
    };
    if (!unwrap(group->draw, group->draw_count, true) ||
        !unwrap(group->detail, group->detail_count, false)) return group;
    return wrapper;
}

bool finalize_group_children_100195d0(GroupChildren children, GroupCount count) {
    for (GroupCount i = 0; i < count; ++i) {
        if (auto* const old = children[i]) {
            auto* const child = call_group_child<GroupChild>(old, 8);
            children[i] = child;
            if (!child) return false;
        }
    }
    return true;
}

void release_group_entries(GroupChild const* entries, GroupCount count) {
    for (GroupCount i = 0; i < count; ++i) release_node_100073d0(entries[i]);
}

GroupCount partition_length(GroupCount length) {
    return length < 0 ? static_cast<GroupCount>(0u - static_cast<Word>(length)) : length;
}

bool partition_group_materials_10019610(GroupChild* pending, GroupCount count, GroupChild* collected,
                                        GroupChild** partitions, GroupCount* lengths, GroupCount& partition_count) {
    partition_count = 0;
    const auto save = [&](GroupCount length, GroupCount signed_length) {
        auto* const partition = allocate_group_words<GroupChild>(length);
        if (!partition) {
            // This failure frees buffers but does not release any of their child references.
            for (GroupCount i = 0; i < partition_count; ++i) free_group_children(partitions[i]);
            partition_count = 0;
            return false;
        }
        std::memcpy(partition, collected, static_cast<Word>(length) * sizeof(Word));
        partitions[partition_count] = partition;
        lengths[partition_count++] = signed_length;
        return true;
    };

    for (GroupCount i = 0; i < count; ++i) {
        if (!pending[i] || !is_dxg_material_reference(pending[i])) continue;
        const auto material = read_field<GroupChild>(pending[i], 0x2c);
        GroupCount matches = 0;
        for (GroupCount j = i + 1; j < count; ++j) {
            if (pending[j] && is_dxg_material_reference(pending[j]) &&
                read_field<GroupChild>(pending[j], 0x2c) == material) {
                collected[matches++] = pending[j];
                pending[j] = nullptr;
            }
        }
        if (matches) {
            // Matching successors come before their anchor.
            collected[matches++] = pending[i];
            pending[i] = nullptr;
            if (!save(matches, matches)) return false;
        }
    }
    GroupCount rest = 0;
    for (GroupCount i = 0; i < count; ++i)
        if (pending[i]) collected[rest++] = pending[i];
    return !rest || save(rest, -rest);
}

template<bool Partition = false>
CompiledGroup* allocate_compiled_group() {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledGroup)) || !storage) return nullptr;
    auto* group = ::new (storage) CompiledGroup;
    if constexpr (Partition) {
        // 10019860 inlines the base field writes. It does not call 10017710.
        group->references = 1;
        group->flags = 0;
        for (auto& coordinate : group->bounds.coordinates) coordinate = 0;
        group->bounds.valid = 0;
    } else {
        construct_dxg_compiled_node_10017710(group);
    }
    group->draw_count = 0;
    group->detail_count = 0;
    group->all_count = 0;
    group->draw = nullptr;
    group->detail = nullptr;
    group->all = nullptr;
    set_group_tables(*group);
    return group;
}

bool build_group_partitions_10019860(GroupChild* groups, GroupCount count, GroupChild* const* partitions,
                                     const GroupCount* lengths) {
    for (GroupCount i = 0; i < count; ++i) {
        auto* const group = allocate_compiled_group<true>();
        groups[i] = group;
        if (!group || !install_dxg_group_children_10022740(group, nullptr, partitions[i],
                                                           partition_length(lengths[i]))) {
            release_group_entries(groups, i);
            if (group) release_node_100073d0(group);
            return false;
        }
    }
    return true;
}
}

// 10019250. The result takes the caller's reference only when it replaces the input.
void* __fastcall finalize_dxg_compiled_group_10019250(void* root) {
    auto* const group = static_cast<CompiledGroup*>(root);
    if (!finalize_group_children_100195d0(group->draw, group->draw_count) ||
        !finalize_group_children_100195d0(group->detail, group->detail_count)) {
        release_node_100073d0(group);
        return nullptr;
    }

    const auto detail_count = static_cast<Word>(group->detail_count);
    const auto capacity = static_cast<GroupCount>(detail_count + group->draw_count);
    auto* const pending = allocate_group_words<GroupChild>(capacity);
    auto* const collected = allocate_group_words<GroupChild>(capacity);
    auto* const partitions = allocate_group_words<GroupChild*>(capacity);
    auto* const lengths = allocate_group_words<GroupCount>(capacity);
    GroupCount count = 0;
    GroupChild result = group;
    if (pending && collected && partitions && lengths) {
        GroupCount used = 0;
        for (GroupCount i = 0; i < group->draw_count; ++i) {
            auto* const child = group->draw[i];
            pending[used++] = child;
            retain_group_archive(child);
        }
        for (GroupCount i = 0; i < group->detail_count; ++i) {
            auto* const child = group->detail[i];
            if (!(group_child_flags(child) & group_primary_pass)) {
                pending[used++] = child;
                retain_group_archive(child);
            }
        }
        if (partition_group_materials_10019610(pending, used, collected, partitions, lengths, count)) {
            if (auto* const groups = allocate_group_words<GroupChild>(count)) {
                if (build_group_partitions_10019860(groups, count, partitions, lengths)) {
                    for (GroupCount i = 0; i < count; ++i)
                        if (lengths[i] > 0)
                            groups[i] = wrap_group_material_10019960(static_cast<CompiledGroup*>(groups[i]));
                    if (count == 1) {
                        result = groups[0];
                    } else {
                        auto* const outer = allocate_compiled_group();
                        if (outer && install_dxg_group_children_10022740(outer, nullptr, groups, count))
                            result = outer;
                        else
                            release_node_100073d0(outer);
                        release_group_entries(groups, count);
                    }
                }
                free_group_children(groups);
            }
            for (GroupCount i = 0; i < count; ++i)
                release_group_entries(partitions[i], partition_length(lengths[i]));
        }
    }
    for (GroupCount i = 0; i < count; ++i) free_group_children(partitions[i]);
    if (partitions) ::_memFree(partitions);
    free_group_children(pending);
    free_group_children(collected);
    if (lengths) ::_memFree(lengths);
    if (result != group) release_node_100073d0(group);
    return result;
}

namespace {
template<class Acquire>
void* build_group_descriptor(void* source, Acquire acquire) {
    const auto& descriptor = *static_cast<const GroupDescriptor*>(source);
    if (descriptor.child_count <= 0) return nullptr;
    auto* const group = allocate_compiled_group();
    if (!group) return nullptr;
    copy_dxg_descriptor_bounds_10026c40(&group->bounds, nullptr, descriptor.coordinates);

    // Both factories return without dropping the root if this allocation fails.
    auto* const transient = allocate_group_children(descriptor.child_count);
    if (!transient) return nullptr;
    GroupCount acquired = 0;
    bool complete = true;
    for (; acquired < descriptor.child_count; ++acquired) {
        const auto child = acquire(descriptor.children[acquired]);
        if (!child) {
            complete = false;
            break;
        }
        transient[acquired] = child;
    }
    if (complete)
        complete = install_dxg_group_children_10022740(group, nullptr,
                                                       const_cast<GroupChild const*>(transient), acquired) != 0;
    for (GroupCount i = 0; i < acquired; ++i) release_node_100073d0(transient[i]);
    free_group_children(transient);
    if (complete) return group;
    release_node_100073d0(group);
    return nullptr;
}
}

void* __cdecl build_dxg_descriptor_100224b0(void* source, Word first, Word second) {
    return build_group_descriptor(source, [=](void* child) {
        return acquire_dxg_resource_reader_10007060(child, first, second);
    });
}

void* __cdecl build_dxg_alternate_10022600(void* source, Word first) {
    return build_group_descriptor(source, [=](void* child) {
        return acquire_dxg_alternate_reader_10007180(child, first);
    });
}

namespace {
#pragma pack(push, 1)
struct LodDescriptor {
    Byte prefix[0x0c];
    Byte coordinates[6 * sizeof(double)];
    volatile GroupCount child_count;
    const Byte* volatile distances;
    GroupChild const* volatile children;
    double origin[3];
    Byte scale_mode;
};

struct CompiledLod {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    Word flags;
    GroupBounds bounds;
    float origin[3];
    volatile GroupCount child_count;
    float* volatile distances;
    GroupChildren volatile children;
    Byte scale_mode;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(LodDescriptor) == 0x61 && offsetof(LodDescriptor, child_count) == 0x3c &&
              offsetof(LodDescriptor, distances) == 0x40 && offsetof(LodDescriptor, children) == 0x44 &&
              offsetof(LodDescriptor, origin) == 0x48 && offsetof(LodDescriptor, scale_mode) == 0x60), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledLod) == 0x45 && offsetof(CompiledLod, archive) == 8 &&
              offsetof(CompiledLod, flags) == 0x0c && offsetof(CompiledLod, bounds) == 0x10 &&
              offsetof(CompiledLod, origin) == 0x2c && offsetof(CompiledLod, child_count) == 0x38 &&
              offsetof(CompiledLod, distances) == 0x3c && offsetof(CompiledLod, children) == 0x40 &&
              offsetof(CompiledLod, scale_mode) == 0x44), "");
NR_ASSERT_X87_80();

extern const void* const lod_root_10097b18[18];
const void* const lod_archive_10097b0c[3]{
    reinterpret_cast<const void*>(retain_node_archive_1004a690),
    reinterpret_cast<const void*>(release_node_archive_1004a6a0),
    nullptr,
};

void set_lod_tables(CompiledLod& lod) {
    lod.methods = lod_root_10097b18;
    lod.archive = lod_archive_10097b0c;
}

char compiled_lod_name_100aa97c[] = "CompiledLODSwitch";
const char* __fastcall lod_name_10027d40(void*) { return compiled_lod_name_100aa97c; }

// 10023950, entered by the scalar-deleting slot at 10027D50.
void* __fastcall delete_lod_10027d50(CompiledLod* lod, void*, Word flags) {
    set_lod_tables(*lod);
    release_group_children(lod->children, lod->child_count);
    free_group_children(lod->children);
    if (auto* const distances = lod->distances) ::_memFree(distances);
    lod->children = nullptr;
    lod->distances = nullptr;
    lod->child_count = 0;
    lod->methods = dxg_compiled_root_table_10097670;
    if (flags & 1u) ::_memFree(lod);
    return lod;
}

void* __fastcall finalize_lod_10019ae0(CompiledLod* lod) {
    if (!finalize_group_children_100195d0(lod->children, lod->child_count)) {
        release_node_100073d0(lod);
        return nullptr;
    }

    GroupChild material = nullptr;
    for (GroupCount i = 0; i < lod->child_count; ++i) {
        if (auto* const child = lod->children[i]) {
            if (!is_dxg_material_reference(child)) return lod;
            const auto candidate = read_field<GroupChild>(lod->children[i], 0x2c);
            if (material && material != candidate) return lod;
            material = candidate;
        }
    }
    if (!material) return lod;
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledMaterialReference)) || !storage) return lod;
    auto* const wrapper = construct_material_reference_1001a030(storage);
    std::memcpy(&wrapper->bounds, &lod->bounds, sizeof lod->bounds);
    wrapper->child = lod;
    wrapper->flags = lod->flags;
    wrapper->material = material;
    retain_group_archive(material);
    for (GroupCount i = 0; i < lod->child_count; ++i) {
        // The second native name check does not skip null entries.
        if (!is_dxg_material_reference(lod->children[i])) continue;
        auto* const reference = lod->children[i];
        auto* const child = read_field<GroupChild>(reference, 0x30);
        lod->children[i] = child;
        retain_group_archive(child);
        release_node_100073d0(reference);
    }
    return wrapper;
}

// FCOM reports unordered as well as less/equal, and signals for quiet NaNs.
std::uint16_t compare_lod_distance(long double value, const float& bound) {
    const long double rhs = static_cast<long double>(bound);
    if (value > rhs) return 0x0000u;
    if (value < rhs) return 0x0100u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
}

void sort_lod_children(CompiledLod& lod) {
    for (GroupCount end = lod.child_count - 1; end > 0; --end) {
        bool swapped = false;
        auto* const distances = lod.distances;
        for (GroupCount i = 0; i < end; ++i) {
            if (compare_lod_distance(distances[i], distances[i + 1]) & 0x4100u) continue;
            auto* const children = lod.children;
            auto* const child = children[i];
            const auto distance = static_cast<long double>(distances[i]);
            distances[i] = distances[i + 1];
            children[i] = children[i + 1];
            distances[i + 1] = static_cast<float>(distance);
            children[i + 1] = child;
            swapped = true;
        }
        if (!swapped) break;
    }
}

// 100232A0. The blend uses the unmodified index. The renderer bias affects only the child.
GroupCount select_lod_100232a0(CompiledLod& lod, float distance) {
    const auto count = lod.child_count;
    GroupCount selected = 0;
    if (count > 1) {
        const auto* const distances = lod.distances;
        while (selected < count - 1 &&
               !(compare_lod_distance(distance, distances[selected + 1]) & 0x4100u)) ++selected;
    }

    const auto far_distance = call_group_child<long double>(dxg_scene_view_100c589c, 0x2c);
    lod.distances[lod.child_count] = static_cast<float>(far_distance);
    const auto* const distances = lod.distances;
    const auto low = distances[selected];
    const auto width = static_cast<long double>(distances[selected + 1]) - low;
    constexpr auto minimum_width = __builtin_bit_cast(float, Word{0x2edbe6ff}); // 10097B60
    constexpr float zero = 0.0f, one = 1.0f;
    long double weight = one;
    if (!(compare_lod_distance(width, minimum_width) & 0x4100u)) {
        weight = (static_cast<long double>(distance) - low) / width;
        if ((compare_lod_distance(weight, zero) & 0x0500u) == 0x0100u) weight = zero;
        else if (!(compare_lod_distance(weight, one) & 0x4100u)) weight = one;
    }
    dxg_lod_transition_weights_100b698c[dxg_lod_transition_depth_100b69cc] = static_cast<float>(weight);
    dxg_lod_transition_depth_100b69cc = dxg_lod_transition_depth_100b69cc + 1u;

    const auto bias = call_group_child<GroupCount>(dxg_active_renderer_100b5aa0, 0x154);
    if (bias == 0) return selected;
    const auto live_count = lod.child_count;
    if (bias >= live_count) return selected;
    constexpr auto bias_offset = __builtin_bit_cast(float, Word{0x3e4ccccd}); // 100979B0
    const auto remaining = static_cast<GroupCount>(static_cast<Word>(live_count) - static_cast<Word>(bias));
    const auto scaled = (static_cast<long double>(remaining) / live_count) * selected + bias_offset;
    const auto biased = static_cast<GroupCount>(static_cast<Word>(truncate_10085ce4(scaled)) +
                                                static_cast<Word>(bias));
    return biased <= live_count - 1 ? biased : live_count - 1;
}

// 10053990. Keep the z/y/x order and round the projection before scaling.
float project_lod_origin(const CompiledLod& lod) {
    const auto* const matrix = read_field<const void*>(dxg_scene_scope_100c58a4, 0x2032);
    const auto z = static_cast<long double>(read_field<float>(matrix, 8)) * lod.origin[2];
    const auto y = static_cast<long double>(read_field<float>(matrix, 4)) * lod.origin[1];
    const auto x = static_cast<long double>(read_field<float>(matrix, 0)) * lod.origin[0];
    return static_cast<float>(((z + y) + x) + read_field<float>(matrix, 0x24));
}

template<unsigned Offset, class... Args>
void visit_selected_lod(CompiledLod& lod, Args... args) {
    Byte saved = 0;
    if constexpr (Offset == 0x1c) {
        GroupBounds projected{};
        project_dxg_group_bounds_100298a0(&projected, &lod.bounds);
        if (!group_visible(projected, saved)) return;
    } else {
        if (!group_visible(lod.bounds, saved)) return;
    }

    float distance;
    if constexpr (Offset == 0x18) {
        distance = read_field<float>(dxg_active_scene_100c5894, 0x7c);
    } else {
        distance = project_lod_origin(lod);
    }
    auto* const view = dxg_scene_view_100c589c;
    const auto scale = call_group_child<long double>(view, lod.scale_mode ? 0x28 : 0x24);
    const auto selected = select_lod_100232a0(lod, static_cast<float>(scale * distance));
    if constexpr (Offset == 0x24) {
        if (selected <= read_field<GroupCount>(dxg_active_renderer_100b5aa0, 0x9da7))
            call_group_child<void>(lod.children[selected], Offset, args...);
    } else {
        call_group_child<void>(lod.children[selected], Offset, args...);
    }
    dxg_lod_transition_depth_100b69cc = dxg_lod_transition_depth_100b69cc - 1u;
    restore_group_visibility(saved);
}

template<unsigned Offset>
void __fastcall visit_lod_zero(CompiledLod* lod) {
    visit_selected_lod<Offset>(*lod);
}

void __fastcall visit_lod_capped_100234f0(CompiledLod* lod, void*, Word context) {
    visit_selected_lod<0x24>(*lod, context);
}

Byte __fastcall test_lod_10023470(CompiledLod* lod) {
    Byte saved = 0;
    if (!group_visible(lod->bounds, saved)) return 0;
    auto selected = lod->child_count - 1;
    const auto limit = read_field<GroupCount>(dxg_active_renderer_100b5aa0, 0x9da3);
    if (limit < selected) selected = limit;
    while (selected >= 0 && !call_group_child<Byte>(lod->children[selected], 0x28)) --selected;
    const auto result = selected >= 0 ? call_group_child<Byte>(lod->children[selected], 0x14) : Byte{0};
    restore_group_visibility(saved);
    return result;
}

template<unsigned Offset, class... Args>
void forward_lods(CompiledLod& lod, Args... args) {
    for (GroupCount i = 0; i < lod.child_count; ++i)
        call_group_child<void>(lod.children[i], Offset, args...);
}

template<unsigned Offset>
void __fastcall forward_lod_zero(CompiledLod* lod) { forward_lods<Offset>(*lod); }

template<unsigned Offset>
void __fastcall forward_lod_three(CompiledLod* lod, void*, Word a, Word b, Word c) {
    forward_lods<Offset>(*lod, a, b, c);
}

void __fastcall forward_lod_two_10023910(CompiledLod* lod, void*, Word a, Word b) {
    forward_lods<0x34>(*lod, a, b);
}

#define DXG_LOD_SLOT(method) reinterpret_cast<const void*>(method)
const void* const lod_root_10097b18[18]{
    DXG_LOD_SLOT(lod_name_10027d40), DXG_LOD_SLOT(delete_lod_10027d50),
    DXG_LOD_SLOT(finalize_lod_10019ae0), DXG_LOD_SLOT(visit_lod_zero<0x0c>), // 100237A0
    DXG_LOD_SLOT(visit_lod_zero<0x10>), DXG_LOD_SLOT(test_lod_10023470),    // 100233E0
    DXG_LOD_SLOT(visit_lod_zero<0x18>), DXG_LOD_SLOT(visit_lod_zero<0x1c>), // 10023630, 100236C0
    DXG_LOD_SLOT(visit_lod_zero<0x20>), DXG_LOD_SLOT(visit_lod_capped_100234f0), // 100235A0
    DXG_LOD_SLOT(default_true_10005ef0), DXG_LOD_SLOT(forward_lod_three<0x2c>), // 10023890
    DXG_LOD_SLOT(forward_lod_three<0x30>), DXG_LOD_SLOT(forward_lod_two_10023910), // 100238D0
    DXG_LOD_SLOT(forward_lod_zero<0x38>), DXG_LOD_SLOT(forward_lod_zero<0x3c>), // 10023830, 10023860
    DXG_LOD_SLOT(default_true_10005ef0), DXG_LOD_SLOT(dxg_empty_exit_callback_10027a00),
};
#undef DXG_LOD_SLOT

template<class Acquire>
void* build_lod_descriptor(void* source, Acquire acquire) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledLod)) || !storage) return nullptr;
    auto* const lod = ::new (storage) CompiledLod;
    construct_dxg_compiled_node_10017710(lod);
    lod->child_count = 0;
    lod->distances = nullptr;
    lod->children = nullptr;
    lod->scale_mode = 0;
    set_lod_tables(*lod);
    for (auto& coordinate : lod->origin) coordinate = 0.0f;

    const auto& descriptor = *static_cast<const LodDescriptor*>(source);
    const auto count = descriptor.child_count;
    lod->scale_mode = descriptor.scale_mode;
    lod->children = allocate_group_children(count);
    const auto distance_count = static_cast<GroupCount>(static_cast<Word>(descriptor.child_count) + 1u);
    lod->distances = allocate_group_words<float>(distance_count);
    for (unsigned i = 0; i < 3; ++i) lod->origin[i] = static_cast<float>(descriptor.origin[i]);
    if (!lod->children || !lod->distances) {
        release_node_100073d0(lod);
        return nullptr;
    }
    for (GroupCount i = 0; i < descriptor.child_count; ++i) {
        auto* const child = acquire(descriptor.children[i]);
        if (!child) {
            release_node_100073d0(lod);
            return nullptr;
        }
        lod->flags |= group_child_flags(child);
        lod->distances[lod->child_count] = static_cast<float>(read_field<double>(descriptor.distances, 8u * Word(i)));
        lod->children[lod->child_count] = child;
        lod->child_count = lod->child_count + 1;
    }
    sort_lod_children(*lod);
    copy_dxg_descriptor_bounds_10026c40(&lod->bounds, nullptr, descriptor.coordinates);
    if (!lod->bounds.valid)
        derive_dxg_group_bounds_100270e0(lod, nullptr, const_cast<GroupChild const*>(lod->children), lod->child_count);
    return lod;
}
}

void* __cdecl build_dxg_descriptor_10022f00(void* source, Word first, Word second) {
    return build_lod_descriptor(source, [=](void* child) {
        return acquire_dxg_resource_reader_10007060(child, first, second);
    });
}

void* __cdecl build_dxg_alternate_100230d0(void* source, Word first) {
    return build_lod_descriptor(source, [=](void* child) {
        return acquire_dxg_alternate_reader_10007180(child, first);
    });
}

namespace dxg_clock { struct Clock; }
dxg_clock::Clock* __cdecl allocate_dxg_state_variable_10027058(void**);
extern dxg_clock::Clock* volatile dxg_hour_100b6aa4;
extern dxg_clock::Clock* volatile dxg_minute_100b6aa8;
extern dxg_clock::Clock* volatile dxg_second_100b6aac;
extern void* volatile dxg_startup_state_100b6a74;

// 1008691A takes ST0=period and ST1=value and returns ST0. This is its C++ ABI adapter.
float __cdecl reduce_dxg_switch_state_1008691a(float value, float period);

namespace {
#pragma pack(push, 1)
struct StateSwitchDescriptor {
    Byte prefix[0x0c];
    Byte coordinates[6 * sizeof(double)];
    Byte selected_only;
    const char* name;
    volatile GroupCount child_count;
    double period;
    const Byte* volatile edges;
    GroupChild const* volatile children;
};

struct CompiledStateSwitch {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    Word flags;
    GroupBounds bounds;
    volatile Byte selected_only;
    Byte* state;
    float period;
    volatile GroupCount child_count;
    float* volatile edges;
    GroupChildren volatile children;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(StateSwitchDescriptor) == 0x55 && offsetof(StateSwitchDescriptor, selected_only) == 0x3c &&
              offsetof(StateSwitchDescriptor, name) == 0x3d && offsetof(StateSwitchDescriptor, child_count) == 0x41 &&
              offsetof(StateSwitchDescriptor, period) == 0x45 && offsetof(StateSwitchDescriptor, edges) == 0x4d &&
              offsetof(StateSwitchDescriptor, children) == 0x51), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledStateSwitch) == 0x41 && offsetof(CompiledStateSwitch, archive) == 8 &&
              offsetof(CompiledStateSwitch, bounds) == 0x10 && offsetof(CompiledStateSwitch, selected_only) == 0x2c &&
              offsetof(CompiledStateSwitch, state) == 0x2d && offsetof(CompiledStateSwitch, period) == 0x31 &&
              offsetof(CompiledStateSwitch, child_count) == 0x35 && offsetof(CompiledStateSwitch, edges) == 0x39 &&
              offsetof(CompiledStateSwitch, children) == 0x3d), "");

// 10026510 / 100282D0. Lower bound selects the first equal entry, not an arbitrary duplicate.
void* find_switch_state_10026510(void* parent, const char* name) {
    char key[sizeof(NamedStateValue::name)];
    unsigned length = 0;
    while (length != sizeof key && name[length]) {
        key[length] = name[length];
        ++length;
    }
    std::memset(key + length, 0, sizeof key - length);
    auto* tree = static_cast<NamedStateTree*>(dxg_world_archive_100b6aa0);
    if (!tree) tree = &static_cast<CompiledWorld*>(parent)->states;
    if (!tree->count) return nullptr;
    const NamedStateNode* candidate = nullptr;
    for (auto* node = tree->end.left; node;) {
        const auto* entry = reinterpret_cast<const NamedStateNode*>(node);
        if (named_state_less(entry->value.name, key)) {
            node = node->right;
        } else {
            candidate = entry;
            node = node->left;
        }
    }
    if (!candidate || named_state_less(key, candidate->value.name)) return nullptr;
    return candidate->value.state;
}

Byte* acquire_switch_state_10026f90(const char* name) {
    if (auto* view = static_cast<Byte*>(find_switch_state_10026510(dxg_light_parent_100b6a9c, name))) {
        if (read_field<Word>(view, 4) != 1) return nullptr;
        auto* root = view - 0x2c;
        retain_node_archive_1004a690(root + 8); // Direct retain, not an archive dispatch.
        return root;
    }
    const auto retain_clock = [](dxg_clock::Clock* volatile& slot) {
        retain_node_archive_1004a690(reinterpret_cast<Byte*>(slot) + 8);
        return reinterpret_cast<Byte*>(slot);
    };
    if (!dxg_crt_compare_case_10087be0(name, "hour")) return retain_clock(dxg_hour_100b6aa4);
    if (!dxg_crt_compare_case_10087be0(name, "minute")) return retain_clock(dxg_minute_100b6aa8);
    if (!dxg_crt_compare_case_10087be0(name, "second")) return retain_clock(dxg_second_100b6aac);

    void* storage;
    auto* const root = reinterpret_cast<Byte*>(allocate_dxg_state_variable_10027058(&storage));
    if (!root) return nullptr;
    if (register_dxg_named_state_100264a0(dxg_light_parent_100b6a9c, nullptr, name, root + 0x2c) == 1) return root;
    release_node_100073d0(root);
    return nullptr;
}

extern const void* const state_switch_root_10097b70[18];
const void* const state_switch_archive_10097b64[3]{
    reinterpret_cast<const void*>(retain_node_archive_1004a690),
    reinterpret_cast<const void*>(release_node_archive_1004a6a0),
    nullptr,
};

void set_switch_tables(CompiledStateSwitch& object) {
    object.methods = state_switch_root_10097b70;
    object.archive = state_switch_archive_10097b64;
}

char compiled_state_switch_name_100aa990[] = "CompiledStateSwitch";
const char* __fastcall switch_name_10027d80(void*) { return compiled_state_switch_name_100aa990; }

// 10024370 restores the tables before releasing the state and the acquired children.
void* __fastcall delete_switch_10027d90(CompiledStateSwitch* object, void*, Word flags) {
    set_switch_tables(*object);
    release_node_100073d0(object->state);
    release_group_children(object->children, object->child_count);
    free_group_children(object->children);
    if (auto* edges = object->edges) ::_memFree(edges);
    object->state = nullptr;
    object->edges = nullptr;
    object->children = nullptr;
    object->child_count = 0;
    object->methods = dxg_compiled_root_table_10097670;
    if (flags & 1u) ::_memFree(object);
    return object;
}

void* __fastcall finalize_switch_10019c40(CompiledStateSwitch* object) {
    if (!finalize_group_children_100195d0(object->children, object->child_count)) {
        release_node_100073d0(object);
        return nullptr;
    }
    if (object->child_count == 1) return object;
    GroupChild material = nullptr;
    for (GroupCount i = 0; i < object->child_count; ++i) {
        if (auto* child = object->children[i]) {
            if (!is_dxg_material_reference(child)) return object;
            const auto candidate = read_field<GroupChild>(object->children[i], 0x2c);
            if (material && material != candidate) return object;
            material = candidate;
        }
    }
    if (!material) return object;
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledMaterialReference)) || !storage) return object;
    auto* const wrapper = construct_material_reference_1001a030(storage);
    std::memcpy(&wrapper->bounds, &object->bounds, sizeof object->bounds);
    wrapper->child = object;
    wrapper->flags = object->flags;
    wrapper->material = material;
    retain_group_archive(material);
    for (GroupCount i = 0; i < object->child_count; ++i) {
        if (!is_dxg_material_reference(object->children[i])) continue;
        auto* const reference = object->children[i];
        auto* const child = read_field<GroupChild>(reference, 0x30);
        object->children[i] = child;
        retain_group_archive(child);
        release_node_100073d0(reference);
    }
    return wrapper;
}

volatile float switch_weights_100b6a34[16];

Word switch_depth() { return reinterpret_cast<Word>(dxg_startup_state_100b6a74); }
void set_switch_depth(Word depth) { dxg_startup_state_100b6a74 = reinterpret_cast<void*>(depth); }
void leave_switch() { set_switch_depth(switch_depth() - 1); }

GroupCount select_switch_10023dd0(CompiledStateSwitch& object) {
    constexpr float zero = 0.0f;
    constexpr float upper_weight = __builtin_bit_cast(float, Word{0x3f800347});
    const auto period = object.period;
    const auto period_status = compare_lod_distance(period, zero) & 0x4400u;
    auto value = read_field<float>(object.state, 0x38);
    if (period_status != 0x4000u) value = reduce_dxg_switch_state_1008691a(value, period);
    const auto* edges = object.edges;
    GroupCount index = -1;
    long double weight = 1.0L;
    if ((compare_lod_distance(value, edges[0]) & 0x0500u) != 0x0100u) {
        const auto count = object.child_count;
        if (compare_lod_distance(value, edges[count]) & 0x4100u) {
            index = 0;
            while (index + 1 < count && !(compare_lod_distance(value, edges[index + 1]) & 0x0100u)) ++index;
            const auto low = edges[index];
            const auto fraction = (static_cast<long double>(value) - low) /
                                  (static_cast<long double>(edges[index + 1]) - low);
            if ((compare_lod_distance(fraction, zero) & 0x0500u) != 0x0100u &&
                (compare_lod_distance(fraction, upper_weight) & 0x4100u))
                weight = fraction;
        }
    }
    switch_weights_100b6a34[switch_depth()] = static_cast<float>(weight);
    set_switch_depth(switch_depth() + 1);
    return index;
}

template<unsigned Slot>
bool switch_visible(const CompiledStateSwitch& object, Byte& saved) {
    if constexpr (Slot == 0x1c) {
        GroupBounds projected;
        for (auto& coordinate : projected.coordinates) coordinate = 0;
        projected.valid = 0;
        project_dxg_group_bounds_100298a0(&projected, &object.bounds);
        return group_visible(projected, saved);
    } else {
        return group_visible(object.bounds, saved);
    }
}

template<unsigned Slot, class Result = void, class... Args>
Result visit_switch(CompiledStateSwitch& object, Args... args) {
    Byte saved = 0;
    if (!switch_visible<Slot>(object, saved)) {
        if constexpr (std::is_void_v<Result>) return;
        else return Result{};
    }
    const auto index = select_switch_10023dd0(object);
    if constexpr (std::is_void_v<Result>) {
        if (index >= 0) call_group_child<void>(object.children[index], Slot, args...);
        leave_switch();
        restore_group_visibility(saved);
    } else {
        const auto result = index >= 0 ? call_group_child<Result>(object.children[index], Slot, args...) : Result{};
        leave_switch();
        restore_group_visibility(saved);
        return result;
    }
}

template<unsigned Slot>
void __fastcall visit_switch_zero(CompiledStateSwitch* object) { visit_switch<Slot>(*object); }
Byte __fastcall test_switch_10023f30(CompiledStateSwitch* object) { return visit_switch<0x14, Byte>(*object); }
void __fastcall visit_switch_10023f90(CompiledStateSwitch* object, void*, Word arg) {
    visit_switch<0x24>(*object, arg);
}

template<unsigned Slot, class... Args>
void forward_switch(CompiledStateSwitch& object, Args... args) {
    for (GroupCount i = 0; i < object.child_count; ++i)
        call_group_child<void>(object.children[i], Slot, args...);
}

void __fastcall forward_switch_100241b0(CompiledStateSwitch* object) { forward_switch<0x38>(*object); }
void __fastcall forward_switch_100241e0(CompiledStateSwitch* object) {
    if (!object->selected_only) {
        forward_switch<0x3c>(*object);
        return;
    }
    const auto index = select_switch_10023dd0(*object);
    if (index >= 0) call_group_child<void>(object->children[index], 0x3c);
    leave_switch();
}
void __fastcall forward_switch_10024230(CompiledStateSwitch* object, void*, Word a, Word b, Word c) {
    forward_switch<0x2c>(*object, a, b, c);
}
void __fastcall forward_switch_10024270(CompiledStateSwitch* object, void*, void* rate, Word a, Word b) {
    const auto* root = rate ? static_cast<const Byte*>(rate) - 0x34 : nullptr;
    if (object->state == root) call_group_child<void>(object, 0x34, a, b);
    forward_switch<0x30>(*object, rate, a, b);
}
void __fastcall forward_switch_100242d0(CompiledStateSwitch* object, void*, Word a, Word b) {
    forward_switch<0x34>(*object, a, b);
}
Byte __fastcall test_switch_10024310(CompiledStateSwitch* object) {
    const auto index = select_switch_10023dd0(*object);
    leave_switch();
    return index >= 0 ? call_group_child<Byte>(object->children[index], 0x40) : Byte{0};
}
void __fastcall forward_switch_10024340(CompiledStateSwitch* object) {
    const auto index = select_switch_10023dd0(*object);
    if (index >= 0) call_group_child<void>(object->children[index], 0x44);
    leave_switch();
}

#define DXG_SWITCH_SLOT(method) reinterpret_cast<const void*>(method)
const void* const state_switch_root_10097b70[18]{
    DXG_SWITCH_SLOT(switch_name_10027d80), DXG_SWITCH_SLOT(delete_switch_10027d90),
    DXG_SWITCH_SLOT(finalize_switch_10019c40), DXG_SWITCH_SLOT(visit_switch_zero<0x0c>), // 10024150
    DXG_SWITCH_SLOT(visit_switch_zero<0x10>), DXG_SWITCH_SLOT(test_switch_10023f30), // 10023ED0
    DXG_SWITCH_SLOT(visit_switch_zero<0x18>), DXG_SWITCH_SLOT(visit_switch_zero<0x1c>), // 10024050, 100240B0
    DXG_SWITCH_SLOT(visit_switch_zero<0x20>), DXG_SWITCH_SLOT(visit_switch_10023f90), // 10023FF0
    DXG_SWITCH_SLOT(default_true_10005ef0), DXG_SWITCH_SLOT(forward_switch_10024230),
    DXG_SWITCH_SLOT(forward_switch_10024270), DXG_SWITCH_SLOT(forward_switch_100242d0),
    DXG_SWITCH_SLOT(forward_switch_100241b0), DXG_SWITCH_SLOT(forward_switch_100241e0),
    DXG_SWITCH_SLOT(test_switch_10024310), DXG_SWITCH_SLOT(forward_switch_10024340),
};
#undef DXG_SWITCH_SLOT

void sort_switch_children(CompiledStateSwitch& object) {
    // Stock includes the terminal edge in the first pass, even if a swap overruns the child array.
    for (auto end = object.child_count; end > 0; --end) {
        bool swapped = false;
        auto* const edges = object.edges;
        for (GroupCount i = 0; i < end; ++i) {
            if (compare_lod_distance(edges[i], edges[i + 1]) & 0x4100u) continue;
            auto* children = object.children;
            auto* child = children[i];
            const auto edge = static_cast<long double>(edges[i]);
            edges[i] = edges[i + 1];
            children[i] = children[i + 1];
            edges[i + 1] = static_cast<float>(edge);
            children[i + 1] = child;
            swapped = true;
        }
        if (!swapped) break;
    }
}

template<class Acquire>
void* build_state_switch(void* source, Acquire acquire) {
    const auto& descriptor = *static_cast<const StateSwitchDescriptor*>(source);
    auto* const state = acquire_switch_state_10026f90(descriptor.name);
    if (!state) return nullptr;
    void* storage;
    // Failure here leaves the state acquired, just as both native factories do.
    if (!::_memAlloc(&storage, sizeof(CompiledStateSwitch)) || !storage) return nullptr;
    auto* const object = ::new (storage) CompiledStateSwitch;
    construct_dxg_compiled_node_10017710(object);
    const auto child_count = descriptor.child_count;
    const auto selected_only = descriptor.selected_only;
    const auto period = static_cast<long double>(descriptor.period);
    object->selected_only = 0;
    object->state = nullptr;
    object->period = 0;
    object->child_count = 0;
    object->edges = nullptr;
    object->children = nullptr;
    set_switch_tables(*object);
    object->period = static_cast<float>(period);
    object->selected_only = selected_only;
    object->state = state;

    object->children = allocate_group_children(child_count);
    const auto edge_count = static_cast<GroupCount>(static_cast<Word>(descriptor.child_count) + 1u);
    object->edges = allocate_group_words<float>(edge_count);
    if (!object->children || !object->edges) {
        release_node_100073d0(object);
        return nullptr;
    }
    bool complete = true;
    for (GroupCount i = 0; i < descriptor.child_count; ++i) {
        auto* const child = acquire(*object, descriptor, i);
        if (!child) {
            complete = false;
            break;
        }
        object->flags |= group_child_flags(child);
        object->edges[object->child_count] = static_cast<float>(read_field<double>(descriptor.edges, 8u * Word(i)));
        object->children[object->child_count] = child;
        object->child_count = object->child_count + 1;
    }
    const auto count = descriptor.child_count;
    object->edges[count] = static_cast<float>(read_field<double>(descriptor.edges, 8u * Word(count)));
    if (!complete) {
        release_node_100073d0(object);
        return nullptr;
    }
    sort_switch_children(*object);
    copy_dxg_descriptor_bounds_10026c40(&object->bounds, nullptr, descriptor.coordinates);
    if (!object->bounds.valid)
        derive_dxg_group_bounds_100270e0(object, nullptr, const_cast<GroupChild const*>(object->children),
                                        object->child_count);
    return object;
}
}

Byte* __cdecl acquire_dxg_switch_state_10026f90(const char* name) {
    return acquire_switch_state_10026f90(name);
}

void* __cdecl build_dxg_descriptor_100239c0(void* source, Word first, Word second) {
    return build_state_switch(source, [&](CompiledStateSwitch& object, const StateSwitchDescriptor& descriptor,
                                          GroupCount i) {
        if (object.selected_only) first &= ~0xffu;
        return acquire_dxg_resource_reader_10007060(descriptor.children[i], first, second);
    });
}

void* __cdecl build_dxg_alternate_10023bd0(void* source, Word first) {
    return build_state_switch(source, [=](CompiledStateSwitch&, const StateSwitchDescriptor& descriptor,
                                          GroupCount i) {
        return acquire_dxg_alternate_reader_10007180(descriptor.children[i], first);
    });
}


namespace {
void* default_scene_shared() { return const_cast<MethodTable*>(&dxg_startup_methods_100b6960); }

struct SceneAttachment {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    Word flags;
    Word bounds[6];
    Byte bounds_valid;
    MethodTable volatile control;
    MethodTable volatile named_state;
    Word state_type;
    Word variant, variant_flags;
    void* volatile child;
    float translation[3];
    float rotation[9];
    float transform[16];
};
NR_ASSERT_LAYOUT_32((sizeof(SceneAttachment) == 0xb4 && offsetof(SceneAttachment, references) == 4 &&
              offsetof(SceneAttachment, archive) == 8 && offsetof(SceneAttachment, flags) == 0xc &&
              offsetof(SceneAttachment, bounds_valid) == 0x28 && offsetof(SceneAttachment, control) == 0x2c &&
              offsetof(SceneAttachment, named_state) == 0x30 && offsetof(SceneAttachment, state_type) == 0x34 &&
              offsetof(SceneAttachment, variant) == 0x38 && offsetof(SceneAttachment, child) == 0x40 &&
              offsetof(SceneAttachment, translation) == 0x44 && offsetof(SceneAttachment, rotation) == 0x50 &&
              offsetof(SceneAttachment, transform) == 0x74), "");

struct CompiledScene {
    MethodTable volatile methods;
    MethodTable volatile reference_methods;
    Word references;
    void* first_resource;
    void* second_resource;
    Word state[26];
    Byte untouched_07c[0x10];
    Word notification_id;
    Byte untouched_090[0x410];
    Word prepared;
    CompiledWorld* world;
    void* shared;
    SceneAttachment* attachment;
    Word pending;
    Byte untouched_4b4[0x54];
    Byte active, untouched_509, option, mode;
};
NR_ASSERT_LAYOUT_32((sizeof(CompiledScene) == 0x50c && offsetof(CompiledScene, reference_methods) == 4 &&
              offsetof(CompiledScene, references) == 8 && offsetof(CompiledScene, first_resource) == 0xc &&
              offsetof(CompiledScene, second_resource) == 0x10 && offsetof(CompiledScene, state) == 0x14 &&
              offsetof(CompiledScene, notification_id) == 0x8c && offsetof(CompiledScene, prepared) == 0x4a0 &&
              offsetof(CompiledScene, world) == 0x4a4 && offsetof(CompiledScene, shared) == 0x4a8 &&
              offsetof(CompiledScene, attachment) == 0x4ac && offsetof(CompiledScene, pending) == 0x4b0 &&
              offsetof(CompiledScene, active) == 0x508 && offsetof(CompiledScene, option) == 0x50a &&
              offsetof(CompiledScene, mode) == 0x50b), "");

struct SceneTables {
    const void* reference[3];
    const void* root[20];
};
NR_ASSERT_LAYOUT_32((sizeof(SceneTables) == 0x5c && offsetof(SceneTables, root) == 0xc), "");
extern const SceneTables scene_tables_100979fc;

struct AttachmentTables {
    const void* named_state[1];
    const void* control[8];
    const void* archive[2];
    const void* root[18];
    const void* abstract_control[8];
};
NR_ASSERT_LAYOUT_32((sizeof(AttachmentTables) == 0x94 && offsetof(AttachmentTables, control) == 4 &&
              offsetof(AttachmentTables, archive) == 0x24 && offsetof(AttachmentTables, root) == 0x2c &&
              offsetof(AttachmentTables, abstract_control) == 0x74), "");
extern const AttachmentTables attachment_tables_10097bbc;

template<unsigned Slot, class Result = void, class... Args>
Result call_scene_method(void* receiver, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    return read_method<Method>(receiver, Slot)(receiver, args...);
}

template<unsigned Slot, Word Flag = 0, class Result = void, class... Args>
Result with_attachment_transform(void* receiver, Args... args) {
    const auto* const attachment = static_cast<const SceneAttachment*>(receiver);
    if constexpr (Flag != 0) {
        if (!(attachment->flags & Flag)) return;
    }

    constexpr Word world_transform = 0x100;
    float saved[16];
    if (get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, world_transform, saved) < 0) {
        if constexpr (std::is_void_v<Result>) return;
        else return 0;
    }

    push_dxg_scene_scope_100544c0(dxg_scene_scope_100c58a4, nullptr, attachment->translation,
                                 attachment->rotation);
    multiply_dxg_transform_1000bd55(dxg_active_renderer_100b5aa0, nullptr, world_transform,
                                    attachment->transform);
    const auto restore = [&] {
        // The child can replace either active object.
        pop_dxg_scene_scope_10054510(dxg_scene_scope_100c58a4);
        set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, world_transform, saved);
    };
    if constexpr (std::is_void_v<Result>) {
        call_scene_method<Slot>(attachment->child, args...);
        restore();
    } else {
        const auto result = call_scene_method<Slot, Result>(attachment->child, args...);
        restore();
        return result;
    }
}

void set_attachment_tables(SceneAttachment* attachment) {
    attachment->methods = attachment_tables_10097bbc.root;
    attachment->archive = attachment_tables_10097bbc.archive;
    attachment->control = attachment_tables_10097bbc.control;
    attachment->named_state = attachment_tables_10097bbc.named_state;
}

SceneAttachment* attachment_from_control(Byte* control) {
    return reinterpret_cast<SceneAttachment*>(control - offsetof(SceneAttachment, control));
}

void __fastcall set_attachment_translation_100248a0(Byte* control, void*, float x, float y, float z) {
    auto* const attachment = attachment_from_control(control);
    attachment->translation[0] = x;
    attachment->translation[1] = y;
    attachment->translation[2] = z;
    attachment->transform[12] = x;
    attachment->transform[13] = y;
    attachment->transform[14] = z;
    attachment->transform[15] = 1.0f;
}

void __fastcall set_attachment_variant_10027dc0(Byte* control, void*, Word variant, Word flags) {
    auto* const attachment = attachment_from_control(control);
    attachment->variant = variant;
    attachment->variant_flags = flags;
}

void update_attachment_rotation(SceneAttachment* attachment) {
    for (unsigned row = 0; row != 3; ++row) {
        for (unsigned column = 0; column != 3; ++column)
            attachment->transform[4 * row + column] = attachment->rotation[3 * column + row];
        attachment->transform[4 * row + 3] = 0.0f;
    }
}

void __fastcall set_attachment_angles_100248e0(Byte* control, void*, float x, float y, float z) {
    auto* const attachment = attachment_from_control(control);
    dxg_scene_rotation_matrix_100609c0(attachment->rotation, x, y, z);
    update_attachment_rotation(attachment);
}

void __fastcall set_attachment_quaternion_10024970(Byte* control, void*, float first, float second,
                                                   float third, float fourth) {
    auto* const attachment = attachment_from_control(control);
    const float quaternion[]{second, third, fourth, first};
    dxg_quaternion_matrix_100608e0(attachment->rotation, quaternion);
    update_attachment_rotation(attachment);
}

void __fastcall get_attachment_angles_10024950(Byte* control, void*, float* x, float* y, float* z) {
    dxg_matrix_angles_10060f60(x, y, z, attachment_from_control(control)->rotation);
}

void __fastcall get_attachment_translation_10027de0(Byte* control, void*, float* output) {
    const auto* const attachment = attachment_from_control(control);
    for (unsigned i = 0; i != 3; ++i) output[i] = attachment->translation[i];
}

Byte* __fastcall get_attachment_archive_10027e00(Byte* control) {
    auto* const attachment = attachment_from_control(control);
    call_scene_method<0>(static_cast<Byte*>(attachment->child) + 8);
    auto* const child = static_cast<Byte*>(attachment->child);
    return child ? child + 8 : nullptr;
}

void __fastcall set_attachment_archive_10027e20(Byte* control, void*, Byte* archive) {
    auto* const attachment = attachment_from_control(control);
    auto* const new_child = archive ? archive - 8 : nullptr;
    call_scene_method<0>(archive);
    call_scene_method<4>(static_cast<Byte*>(attachment->child) + 8);
    attachment->child = new_child;
}

char compiled_transform_name_100aa9a4[] = "CompiledTransform";
const char* __fastcall attachment_name_10027e70(void*) { return compiled_transform_name_100aa9a4; }

void* __fastcall delete_attachment_10027e80(SceneAttachment* attachment, void*, Word flags) {
    auto* const child = attachment->child;
    set_attachment_tables(attachment);
    release_node_100073d0(child);
    attachment->child = nullptr;
    attachment->named_state = portal_tables_100978e0.named_state_base;
    attachment->methods = dxg_compiled_root_table_10097670;
    if ((flags & 1u) && attachment) ::_memFree(attachment);
    return attachment;
}

void* __fastcall delete_attachment_named_state_100286b0(Byte* state, void*, Word flags) {
    return delete_attachment_10027e80(reinterpret_cast<SceneAttachment*>(state - offsetof(SceneAttachment, named_state)),
                                      nullptr, flags);
}

void* __fastcall finish_attachment_10019e30(SceneAttachment* attachment) {
    if (auto* child = attachment->child) {
        child = call_scene_method<8, void*>(child);
        attachment->child = child;
        if (!child) {
            release_node_100073d0(attachment);
            return nullptr;
        }
    }
    return attachment;
}

void __fastcall dispatch_attachment_10024d80(SceneAttachment* attachment, void*, Word first, Word second, Word third) {
    if (auto* child = attachment->child) call_scene_method<0x2c>(child, first, second, third);
}

void __fastcall dispatch_attachment_10024da0(SceneAttachment* attachment, void*, Word first, Word second, Word third) {
    if (auto* child = attachment->child) call_scene_method<0x30>(child, first, second, third);
}

void __fastcall dispatch_attachment_10024db0(SceneAttachment* attachment, void*, Word first, Word second) {
    if (auto* child = attachment->child) call_scene_method<0x34>(child, first, second);
}

void __fastcall dispatch_attachment_10027e50(SceneAttachment* attachment) { call_scene_method<0x38>(attachment->child); }
void __fastcall dispatch_attachment_10027e60(SceneAttachment* attachment) { call_scene_method<0x3c>(attachment->child); }
Byte __fastcall dispatch_attachment_10024dc0(SceneAttachment* attachment) {
    if (auto* child = attachment->child) return call_scene_method<0x40, Byte>(child);
    return 1;
}

#define DXG_SCENE_SLOT(method) reinterpret_cast<const void*>(method)
const AttachmentTables attachment_tables_10097bbc{
    {DXG_SCENE_SLOT(delete_attachment_named_state_100286b0)},
    {DXG_SCENE_SLOT(set_attachment_translation_100248a0), DXG_SCENE_SLOT(set_attachment_variant_10027dc0),
     DXG_SCENE_SLOT(set_attachment_angles_100248e0), DXG_SCENE_SLOT(set_attachment_quaternion_10024970),
     DXG_SCENE_SLOT(get_attachment_angles_10024950), DXG_SCENE_SLOT(get_attachment_translation_10027de0),
     DXG_SCENE_SLOT(get_attachment_archive_10027e00), DXG_SCENE_SLOT(set_attachment_archive_10027e20)},
    {DXG_SCENE_SLOT(retain_node_archive_1004a690), DXG_SCENE_SLOT(release_node_archive_1004a6a0)},
    {DXG_SCENE_SLOT(attachment_name_10027e70), DXG_SCENE_SLOT(delete_attachment_10027e80),
     DXG_SCENE_SLOT(finish_attachment_10019e30), DXG_SCENE_SLOT(draw_dxg_attachment_10024d00),
     DXG_SCENE_SLOT(draw_dxg_attachment_100249f0), DXG_SCENE_SLOT(test_dxg_attachment_10024a70),
     DXG_SCENE_SLOT(draw_dxg_attachment_10024c00), DXG_SCENE_SLOT(draw_dxg_attachment_10024c80),
     DXG_SCENE_SLOT(draw_dxg_attachment_10024b80), DXG_SCENE_SLOT(draw_dxg_attachment_10024af0),
     DXG_SCENE_SLOT(default_true_10005ef0), DXG_SCENE_SLOT(dispatch_attachment_10024d80),
     DXG_SCENE_SLOT(dispatch_attachment_10024da0), DXG_SCENE_SLOT(dispatch_attachment_10024db0),
     DXG_SCENE_SLOT(dispatch_attachment_10027e50), DXG_SCENE_SLOT(dispatch_attachment_10027e60),
     DXG_SCENE_SLOT(dispatch_attachment_10024dc0), DXG_SCENE_SLOT(dxg_empty_exit_callback_10027a00)},
    {DXG_SCENE_SLOT(pure_call_10085c1c), DXG_SCENE_SLOT(pure_call_10085c1c), DXG_SCENE_SLOT(pure_call_10085c1c),
     DXG_SCENE_SLOT(pure_call_10085c1c), DXG_SCENE_SLOT(pure_call_10085c1c), DXG_SCENE_SLOT(pure_call_10085c1c),
     DXG_SCENE_SLOT(pure_call_10085c1c), DXG_SCENE_SLOT(pure_call_10085c1c)},
};

void set_scene_tables(CompiledScene* scene) {
    scene->methods = scene_tables_100979fc.root;
    scene->reference_methods = scene_tables_100979fc.reference;
}

CompiledScene* initialize_scene(CompiledScene* scene) {
    scene->references = 1;
    scene->reference_methods = world_base_table_10096f50;
    scene->first_resource = nullptr;
    scene->second_resource = nullptr;
    scene->notification_id = 0xffffffffu;
    scene->prepared = 0;
    scene->world = nullptr;
    scene->shared = default_scene_shared();
    scene->attachment = nullptr;
    scene->option = 0;
    scene->mode = 0;
    set_scene_tables(scene);
    for (auto& word : scene->state) word = 0;
    scene->active = 0;
    scene->pending = 0;
    return scene;
}

void replace_scene_resource(void*& old, void* next) {
    if (next) call_scene_method<0>(next);
    if (old) call_scene_method<4>(old);
    old = next;
}

void __fastcall set_scene_shared_10027af0(CompiledScene* scene, void*, void* shared) {
    if (!shared) shared = default_scene_shared();
    call_scene_method<0>(shared);
    call_scene_method<4>(scene->shared);
    scene->shared = shared;
}

void __fastcall set_scene_first_resource_10027b20(CompiledScene* scene, void*, void* resource) {
    replace_scene_resource(scene->first_resource, resource);
}

void __fastcall set_scene_second_resource_10027b70(CompiledScene* scene, void*, void* resource) {
    replace_scene_resource(scene->second_resource, resource);
}

void __fastcall set_scene_mode_10027b50(CompiledScene* scene, void*, Word mode) {
    scene->mode = static_cast<Byte>(mode);
}

Byte __fastcall get_scene_mode_10027b60(CompiledScene* scene) { return scene->mode; }

// 10021650 receives the reference view, four bytes past the allocation.
void destroy_scene_10021650(CompiledScene* scene) {
    auto* const shared = scene->shared;
    set_scene_tables(scene);
    call_scene_method<4>(shared);
    scene->shared = nullptr;
    if (auto* resource = scene->first_resource) call_scene_method<4>(resource);
    scene->first_resource = nullptr;
    if (auto* resource = scene->second_resource) call_scene_method<4>(resource);
    scene->second_resource = nullptr;
    if (auto* world = scene->world) call_scene_method<4>(world);
    scene->world = nullptr;
    release_node_100073d0(scene->attachment);
    scene->attachment = nullptr;
    scene->reference_methods = world_base_table_10096f50;
}

void* __fastcall delete_scene_10027c50(Byte* reference, void*, Word flags) {
    auto* const scene = reinterpret_cast<CompiledScene*>(reference - offsetof(CompiledScene, reference_methods));
    destroy_scene_10021650(scene);
    if ((flags & 1u) && scene) ::_memFree(scene);
    return scene;
}

Word __fastcall clone_scene_10027430(CompiledScene* source, void*, void** result) {
    void* storage;
    if (::_memAlloc(&storage, sizeof(CompiledScene)) && storage) {
        auto* const scene = ::new (storage) CompiledScene;
        scene->methods = reinterpret_cast<MethodTable>(adapterBaseTable.slots);
        initialize_scene(scene);
        if (attach_dxg_scene_world_10027550(scene, nullptr, source->world) == 1) {
            call_scene_method<0xc>(scene, source->shared);
            call_scene_method<0x10>(scene, source->first_resource);
            scene->mode = source->mode;
            call_scene_method<0x18>(scene, source->second_resource);
            scene->option = source->option;
            call_scene_method<0>(source->world);
            *result = scene;
            return 1;
        }
        call_scene_method<4>(scene);
    }
    *result = nullptr;
    return 0;
}

// 100282D0 finds the first equal name in the active tree or the scene world.
const NamedStateValue* find_scene_named_state(CompiledWorld* world, const char* name) {
    char key[sizeof(NamedStateValue::name)];
    unsigned length = 0;
    while (length != sizeof key && name[length]) {
        key[length] = name[length];
        ++length;
    }
    std::memset(key + length, 0, sizeof key - length);
    const auto* tree = static_cast<NamedStateTree*>(dxg_world_archive_100b6aa0);
    if (!tree) tree = &world->states;
    if (!tree->count) return nullptr;

    const NamedStateValue* candidate = nullptr;
    for (auto* link = tree->end.left; link;) {
        const auto& value = reinterpret_cast<const NamedStateNode*>(link)->value;
        if (named_state_less(value.name, key)) {
            link = link->right;
        } else {
            candidate = &value;
            link = link->left;
        }
    }
    return candidate && !named_state_less(key, candidate->name) ? candidate : nullptr;
}

template<Word Type, int ViewOffset>
Word lookup_world_named_state(CompiledWorld* world, const char* name, void** result) {
    const auto* candidate = find_scene_named_state(world, name);
    if (!candidate || read_field<Word>(candidate->state, 4) != Type) {
        *result = nullptr;
        return 0;
    }
    const auto address = reinterpret_cast<std::uintptr_t>(candidate->state);
    auto* const view = address == (Type == 0 ? 0x30 : 0x2c)
        ? nullptr : reinterpret_cast<void*>(address + static_cast<std::uintptr_t>(ViewOffset));
    *result = view;
    if constexpr (Type == 2) call_scene_method<0>(view);
    return 1;
}

Word __fastcall get_scene_transform_10027ba0(CompiledScene* scene, void*, const char* name, void** result) {
    if (name) return lookup_world_named_state<0, -4>(scene->world, name, result);
    auto* const attachment = reinterpret_cast<Byte*>(scene->attachment);
    *result = attachment ? attachment + offsetof(SceneAttachment, control) : nullptr;
    return 1;
}

Word __fastcall get_scene_state_10027bf0(CompiledScene* scene, void*, const char* name, void** result) {
    return lookup_world_named_state<2, 8>(scene->world, name, result);
}

Word __fastcall get_scene_switch_10027c00(CompiledScene* scene, void*, const char* name, void** result) {
    return lookup_world_named_state<1, 8>(scene->world, name, result);
}

Word __fastcall get_scene_animation_10027c10(CompiledScene* scene, void*, const char* name, void** result) {
    return lookup_world_named_state<3, 8>(scene->world, name, result);
}

Word __fastcall get_scene_portal_10027c20(CompiledScene* scene, void*, const char* name, void** result) {
    return lookup_world_named_state<4, 8>(scene->world, name, result);
}

void __fastcall dispatch_scene_world_10027c30(CompiledScene* scene) { call_scene_method<0xc>(scene->world); }

void __fastcall dispatch_scene_100275e0(CompiledScene* scene, void*, Word first, Word second, Word third) {
    if (auto* attachment = scene->attachment) call_scene_method<0x30>(attachment, first, second, third);
}

void __fastcall dispatch_scene_10027600(CompiledScene* scene, void*, Word first, Word second) {
    if (auto* attachment = scene->attachment) call_scene_method<0x34>(attachment, first, second);
}

void __fastcall dispatch_scene_100275c0(CompiledScene* scene, void*, Word first, Word second, Word third) {
    if (auto* attachment = scene->attachment) call_scene_method<0x2c>(attachment, first, second, third);
}

void __fastcall notify_scene_100272f0(CompiledScene* scene, void*, void* argument) {
    if (auto* attachment = scene->attachment; attachment && scene->shared && argument && (attachment->flags & 0x80)) {
        call_scene_method<8>(scene->shared, scene);
        call_scene_method<0x24>(scene->attachment, argument);
    }
}

const char* __fastcall scene_name_10027c40(void*) { return "CompiledGfxObject"; }

const SceneTables scene_tables_100979fc{
    {DXG_SCENE_SLOT(retain_basic_adapter_10006210), DXG_SCENE_SLOT(release_basic_adapter_10006220),
     DXG_SCENE_SLOT(delete_scene_10027c50)},
    {DXG_SCENE_SLOT(retain_basic_adapter_primary_1005da00), DXG_SCENE_SLOT(release_basic_adapter_primary_1005da10),
     DXG_SCENE_SLOT(clone_scene_10027430), DXG_SCENE_SLOT(set_scene_shared_10027af0),
     DXG_SCENE_SLOT(set_scene_first_resource_10027b20), DXG_SCENE_SLOT(dxg_profile_key_name_10014b90),
     DXG_SCENE_SLOT(set_scene_second_resource_10027b70), DXG_SCENE_SLOT(get_scene_transform_10027ba0),
     DXG_SCENE_SLOT(get_scene_state_10027bf0), DXG_SCENE_SLOT(get_scene_switch_10027c00),
     DXG_SCENE_SLOT(get_scene_animation_10027c10), DXG_SCENE_SLOT(get_scene_portal_10027c20),
     DXG_SCENE_SLOT(dispatch_scene_world_10027c30), DXG_SCENE_SLOT(dispatch_scene_100275e0),
     DXG_SCENE_SLOT(dispatch_scene_10027600), DXG_SCENE_SLOT(set_scene_mode_10027b50),
     DXG_SCENE_SLOT(get_scene_mode_10027b60), DXG_SCENE_SLOT(dispatch_scene_100275c0),
     DXG_SCENE_SLOT(notify_scene_100272f0), DXG_SCENE_SLOT(scene_name_10027c40)},
};
#undef DXG_SCENE_SLOT
}

void __fastcall draw_dxg_attachment_100249f0(void* attachment) {
    with_attachment_transform<0x10, 0x08>(attachment);
}

Byte __fastcall test_dxg_attachment_10024a70(void* attachment) {
    return with_attachment_transform<0x14, 0, Byte>(attachment);
}

void __fastcall draw_dxg_attachment_10024af0(void* attachment, void*, void* argument) {
    with_attachment_transform<0x24, 0x80>(attachment, argument);
}

void __fastcall draw_dxg_attachment_10024b80(void* attachment) {
    with_attachment_transform<0x20, 0x20>(attachment);
}

void __fastcall draw_dxg_attachment_10024c00(void* attachment) {
    with_attachment_transform<0x18>(attachment);
}

void __fastcall draw_dxg_attachment_10024c80(void* attachment) {
    with_attachment_transform<0x1c, 0x100>(attachment);
}

void __fastcall draw_dxg_attachment_10024d00(void* attachment) {
    with_attachment_transform<0x0c, 0x10>(attachment);
}

// 10026660. TSO references query the same named switches as the scene interface.
Word __fastcall lookup_dxg_world_switch_10026660(void* world, void*, const char* name, void** result) {
    return lookup_world_named_state<1, 8>(static_cast<CompiledWorld*>(world), name, result);
}

void* __fastcall construct_dxg_scene_10027a70(void* storage) {
    return initialize_scene(::new (storage) CompiledScene);
}

void* __fastcall construct_dxg_scene_attachment_100243f0(void* storage) {
    auto* const attachment = ::new (storage) SceneAttachment;
    attachment->references = 1;
    attachment->archive = dxg_abstract_archive_table_10097730;
    attachment->flags = 0;
    for (auto& coordinate : attachment->bounds) coordinate = 0;
    attachment->bounds_valid = 0;
    attachment->control = attachment_tables_10097bbc.abstract_control;
    attachment->state_type = 0;
    attachment->named_state = portal_tables_100978e0.named_state_base;
    attachment->variant = 0;
    attachment->variant_flags = 0;
    attachment->child = nullptr;
    for (auto& axis : attachment->translation) axis = 0.0f;
    set_attachment_tables(attachment);
    dxg_scene_rotation_matrix_100609c0(attachment->rotation, 0.0f, 0.0f, 0.0f);
    for (auto& value : attachment->transform) value = 0.0f;
    for (unsigned i = 0; i < 16; i += 5) attachment->transform[i] = 1.0f;
    return attachment;
}

extern volatile Word dxg_descriptor_depth_100aa81c;

namespace {
#pragma pack(push, 1)
struct TransformDescriptor {
    Byte prefix[8];
    const char* name;
    Byte coordinates[6 * sizeof(double)];
    double translation[3];
    double angles[3];
    void* volatile child;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(TransformDescriptor) == 0x70 && offsetof(TransformDescriptor, name) == 8 &&
              offsetof(TransformDescriptor, coordinates) == 0x0c && offsetof(TransformDescriptor, translation) == 0x3c &&
              offsetof(TransformDescriptor, angles) == 0x54 && offsetof(TransformDescriptor, child) == 0x6c), "");

// Both Transform factories and Billboard use this comparison, including the authored Z spill.
bool billboard_bounds_smaller_10025828(const GroupBounds&, const void*);

template<class Acquire>
void* build_transform(void* source, Acquire acquire) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(SceneAttachment)) || !storage) return nullptr;
    auto* const attachment = static_cast<SceneAttachment*>(construct_dxg_scene_attachment_100243f0(storage));
    auto* const root = reinterpret_cast<Byte*>(attachment);
    const auto& descriptor = *static_cast<const TransformDescriptor*>(source);
    const auto fail = [attachment]() -> void* {
        release_node_100073d0(attachment);
        return nullptr;
    };
    // Registration precedes child validation; failure below does not undo insertion.
    if (const auto* name = descriptor.name;
        name && register_dxg_named_state_100264a0(dxg_light_parent_100b6a9c, nullptr, name,
                                                  root + offsetof(SceneAttachment, named_state)) != 1) return fail();
    if (!descriptor.child) return fail();

    auto* const control = root + offsetof(SceneAttachment, control);
    using nr2003::core::binding_store_float;
    float x, y, z;
    binding_store_float(&z, descriptor.translation[2]);
    binding_store_float(&y, descriptor.translation[1]);
    binding_store_float(&x, descriptor.translation[0]);
    call_scene_method<0>(control, x, y, z);

    float yaw, pitch, roll;
    binding_store_float(&yaw, descriptor.angles[0]);
    binding_store_float(&pitch, descriptor.angles[1]);
    binding_store_float(&roll, descriptor.angles[2]);
    call_scene_method<8>(control, yaw, pitch, roll);
    dxg_scene_rotation_matrix_100609c0(attachment->rotation, yaw, pitch, roll);

    const Word depth = dxg_descriptor_depth_100aa81c + 1u;
    if (static_cast<std::int32_t>(depth) >= 32) return fail();
    dxg_descriptor_depth_100aa81c = depth;
    auto* const child = acquire(descriptor.child);
    const Word current_depth = dxg_descriptor_depth_100aa81c;
    attachment->child = child;
    dxg_descriptor_depth_100aa81c = current_depth - 1u;
    if (!child) return fail();

    attachment->flags |= read_field<Word>(child, 0x0c);
    GroupBounds proposed;
    for (auto& coordinate : proposed.coordinates) coordinate = 0;
    proposed.valid = 0;
    copy_dxg_descriptor_bounds_10026c40(&proposed, nullptr, descriptor.coordinates);
    if (proposed.valid) {
        // Authored bounds may replace the child's bounds, never the transform's own.
        auto* const bounds = static_cast<Byte*>(attachment->child) + 0x10;
        if (!bounds[0x18] || billboard_bounds_smaller_10025828(proposed, bounds))
            std::memcpy(bounds, &proposed, sizeof proposed);
    }
    static_cast<volatile Byte&>(attachment->bounds_valid) = 0;
    return attachment;
}
}

void* __cdecl build_dxg_descriptor_100244a0(void* source, Word first, Word second) {
    return build_transform(source, [=](void* child) {
        return acquire_dxg_resource_reader_10007060(child, first, second);
    });
}

void* __cdecl build_dxg_alternate_100246a0(void* source, Word first) {
    return build_transform(source, [=](void* child) {
        return acquire_dxg_alternate_reader_10007180(child, first);
    });
}

namespace {
using nr2003::core::binding_store_float;

struct AnimationPose {
    float rotation[4];
    float translation[3];
};
struct SourceAnimationKey {
    GroupCount time;
    AnimationPose pose;
};
struct AnimationKey {
    float time;
    AnimationPose pose;
};
struct AnimatedAttachment {
    SceneAttachment base;
    Byte* volatile state;
    volatile GroupCount key_count;
    AnimationKey* volatile keys;
};

#pragma pack(push, 1)
struct AnimatedDescriptor {
    TransformDescriptor base;
    const char* state_name;
    GroupCount key_count;
    const SourceAnimationKey* keys;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(AnimationKey) == 0x20 && sizeof(SourceAnimationKey) == 0x20), "");
NR_ASSERT_LAYOUT_32((sizeof(AnimatedDescriptor) == 0x7c && offsetof(AnimatedDescriptor, keys) == 0x78), "");
NR_ASSERT_LAYOUT_32((sizeof(AnimatedAttachment) == 0xc0 && offsetof(AnimatedAttachment, state) == 0xb4 &&
              offsetof(AnimatedAttachment, keys) == 0xbc), "");

struct AnimatedAttachmentTables {
    const void* named_state[1];
    const void* control[8];
    const void* archive[3];
    const void* root[18];
};
NR_ASSERT_LAYOUT_32((sizeof(AnimatedAttachmentTables) == 0x78 &&
              offsetof(AnimatedAttachmentTables, root) == 0x30), "");
extern const AnimatedAttachmentTables animated_attachment_tables_10097c50;

void set_animated_attachment_tables(AnimatedAttachment& object) {
    object.base.methods = animated_attachment_tables_10097c50.root;
    object.base.archive = animated_attachment_tables_10097c50.archive;
    object.base.control = animated_attachment_tables_10097c50.control;
    object.base.named_state = animated_attachment_tables_10097c50.named_state;
}

char compiled_animated_transform_name_100aa9b8[] = "CompiledAnimatedTransform";
const char* __fastcall animated_attachment_name_10027ef0(void*) {
    return compiled_animated_transform_name_100aa9b8;
}

void* __fastcall delete_animated_attachment_10027f00(AnimatedAttachment* object, void*, Word flags) {
    set_animated_attachment_tables(*object);
    object->key_count = 0;
    release_node_100073d0(object->state);
    object->state = nullptr;
    if (auto* keys = object->keys) ::_memFree(keys);
    object->keys = nullptr;
    return delete_attachment_10027e80(&object->base, nullptr, flags);
}

void* __fastcall delete_animated_named_state_100286c0(Byte* state, void*, Word flags) {
    return delete_animated_attachment_10027f00(
        reinterpret_cast<AnimatedAttachment*>(state - offsetof(SceneAttachment, named_state)), nullptr, flags);
}

// 10025510 chooses the quaternion sign by squared distance.
void blend_animated_rotation_10025510(float (&result)[4], const float (&lower)[4],
                                     const float (&upper)[4], float fraction) {
    const auto x = static_cast<long double>(upper[0]) - lower[0];
    const auto y = static_cast<long double>(upper[1]) - lower[1];
    const auto z = static_cast<long double>(upper[2]) - lower[2];
    const auto w = static_cast<long double>(upper[3]) - lower[3];
    const auto distance = ((z * z + x * x) + y * y) + w * w;
    const bool add = (compare_lod_distance(distance, 1.0f) & 0x0100u) != 0;
    const auto remaining = 1.0L - fraction;
    for (unsigned i = 0; i != 4; ++i) {
        const auto left = remaining * lower[i];
        const auto right = static_cast<long double>(fraction) * upper[i];
        binding_store_float(result + i, add ? left + right : left - right);
    }

    const long double qx = result[0], qy = result[1], qz = result[2], qw = result[3];
    const auto inverse = 1.0L / __builtin_sqrtl(((qx * qx + qy * qy) + qz * qz) + qw * qw);
    for (float& component : result) binding_store_float(&component, inverse * component);
}

void sample_animated_attachment_10025330(AnimatedAttachment& object) {
    const auto time = read_field<float>(object.state, 0x38);
    const auto* const keys = object.keys;
    float fraction = 0;
    GroupCount next = 1;
    if (!(compare_lod_distance(time, keys[0].time) & 0x4100u)) {
        const auto count = object.key_count;
        while (next < count && (compare_lod_distance(time, keys[next].time) & 0x0500u) != 0x0100u)
            ++next;
        if (next < count) {
            const auto previous = keys[next - 1].time;
            binding_store_float(&fraction, (static_cast<long double>(time) - previous) /
                                           (static_cast<long double>(keys[next].time) - previous));
        } else {
            fraction = 1;
            next = count - 1;
        }
    }

    const auto& lower = keys[next - 1].pose;
    const auto& upper = keys[next].pose;
    auto& base = object.base;
    for (unsigned i = 0; i != 3; ++i) {
        binding_store_float(base.translation + i, (static_cast<long double>(upper.translation[i]) -
            lower.translation[i]) * fraction + lower.translation[i]);
    }

    const auto low_status = compare_lod_distance(fraction, 0.0f) & 0x4100u;
    float blended[4];
    const float* rotation = lower.rotation;
    if (low_status != 0x0100u && low_status != 0x4000u) {
        if (compare_lod_distance(fraction, 1.0f) & 0x0100u) {
            blend_animated_rotation_10025510(blended, lower.rotation, upper.rotation, fraction);
            rotation = blended;
        } else {
            rotation = upper.rotation;
        }
    }
    dxg_quaternion_matrix_100608e0(base.rotation, rotation);
    update_attachment_rotation(&base);
    std::memcpy(base.transform + 12, base.translation, sizeof base.translation);
    base.transform[15] = 1;
}

// 100255F0..1002566F sample before dispatch, including rejected draws.
template<auto Draw>
auto __fastcall draw_animated_attachment(void* object) {
    sample_animated_attachment_10025330(*static_cast<AnimatedAttachment*>(object));
    return Draw(object);
}

void __fastcall capture_animated_attachment_10025620(void* object, void*, void* packet) {
    sample_animated_attachment_10025330(*static_cast<AnimatedAttachment*>(object));
    draw_dxg_attachment_10024af0(object, nullptr, packet);
}

#define DXG_ANIM_SLOT(method) reinterpret_cast<const void*>(method)
const AnimatedAttachmentTables animated_attachment_tables_10097c50{
    {DXG_ANIM_SLOT(delete_animated_named_state_100286c0)},
    {DXG_ANIM_SLOT(set_attachment_translation_100248a0), DXG_ANIM_SLOT(set_attachment_variant_10027dc0),
     DXG_ANIM_SLOT(set_attachment_angles_100248e0), DXG_ANIM_SLOT(set_attachment_quaternion_10024970),
     DXG_ANIM_SLOT(get_attachment_angles_10024950), DXG_ANIM_SLOT(get_attachment_translation_10027de0),
     DXG_ANIM_SLOT(get_attachment_archive_10027e00), DXG_ANIM_SLOT(set_attachment_archive_10027e20)},
    {DXG_ANIM_SLOT(retain_node_archive_1004a690), DXG_ANIM_SLOT(release_node_archive_1004a6a0), nullptr},
    {DXG_ANIM_SLOT(animated_attachment_name_10027ef0), DXG_ANIM_SLOT(delete_animated_attachment_10027f00),
     DXG_ANIM_SLOT(finish_attachment_10019e30), DXG_ANIM_SLOT(draw_animated_attachment<draw_dxg_attachment_10024d00>),
     DXG_ANIM_SLOT(draw_animated_attachment<draw_dxg_attachment_100249f0>),
     DXG_ANIM_SLOT(draw_animated_attachment<test_dxg_attachment_10024a70>),
     DXG_ANIM_SLOT(draw_animated_attachment<draw_dxg_attachment_10024c00>),
     DXG_ANIM_SLOT(draw_animated_attachment<draw_dxg_attachment_10024c80>),
     DXG_ANIM_SLOT(draw_animated_attachment<draw_dxg_attachment_10024b80>),
     DXG_ANIM_SLOT(capture_animated_attachment_10025620), DXG_ANIM_SLOT(default_true_10005ef0),
     DXG_ANIM_SLOT(default_three_words_1001d570), DXG_ANIM_SLOT(dispatch_attachment_10024da0),
     DXG_ANIM_SLOT(dispatch_attachment_10024db0), DXG_ANIM_SLOT(dispatch_attachment_10027e50),
     DXG_ANIM_SLOT(dispatch_attachment_10027e60), DXG_ANIM_SLOT(dispatch_attachment_10024dc0),
     DXG_ANIM_SLOT(dxg_empty_exit_callback_10027a00)},
};
#undef DXG_ANIM_SLOT

template<class Acquire>
void* build_animated_attachment(void* source, Acquire acquire) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(AnimatedAttachment)) || !storage) return nullptr;
    auto* const object = ::new (storage) AnimatedAttachment;
    construct_dxg_scene_attachment_100243f0(&object->base);
    object->state = nullptr;
    object->key_count = 0;
    object->keys = nullptr;
    set_animated_attachment_tables(*object);
    auto& base = object->base;
    const auto& descriptor = *static_cast<const AnimatedDescriptor*>(source);
    const auto fail = [object]() -> void* {
        release_node_100073d0(object);
        return nullptr;
    };
    if (!descriptor.base.child) return fail();

    for (unsigned i = 0; i != 3; ++i)
        binding_store_float(base.translation + i, descriptor.base.translation[i]);
    float angles[3];
    for (unsigned i = 0; i != 3; ++i) binding_store_float(angles + i, descriptor.base.angles[i]);
    auto* const control = reinterpret_cast<Byte*>(&base) + offsetof(SceneAttachment, control);
    call_scene_method<8>(control, angles[0], angles[1], angles[2]);
    dxg_scene_rotation_matrix_100609c0(base.rotation, angles[0], angles[1], angles[2]);

    const Word depth = dxg_descriptor_depth_100aa81c + 1u;
    if (static_cast<GroupCount>(depth) >= 32) return fail();
    dxg_descriptor_depth_100aa81c = depth;
    auto* const child = acquire(descriptor.base.child);
    const Word current_depth = dxg_descriptor_depth_100aa81c;
    base.child = child;
    dxg_descriptor_depth_100aa81c = current_depth - 1u;
    if (!child) return fail();

    base.flags |= read_field<Word>(child, 0x0c);
    GroupBounds proposed;
    for (auto& coordinate : proposed.coordinates) coordinate = 0;
    proposed.valid = 0;
    copy_dxg_descriptor_bounds_10026c40(&proposed, nullptr, descriptor.base.coordinates);
    if (proposed.valid) {
        auto* const bounds = static_cast<Byte*>(base.child) + 0x10;
        if (!bounds[0x18] || billboard_bounds_smaller_10025828(proposed, bounds))
            std::memcpy(bounds, &proposed, sizeof proposed);
    }

    const auto count = descriptor.key_count;
    object->key_count = count;
    base.bounds_valid = 0;
    void* key_storage;
    auto* const keys = ::_memAlloc(&key_storage, static_cast<Word>(count) << 5)
        ? static_cast<AnimationKey*>(key_storage) : nullptr;
    object->keys = keys;
    if (!keys) return fail();

    if (const auto rows = object->key_count; rows > 0) {
        const auto* const input = descriptor.keys;
        for (GroupCount i = 0; i < rows; ++i) {
            auto& key = *::new (keys + i) AnimationKey;
            std::memcpy(&key.pose, &input[i].pose, sizeof key.pose);
            binding_store_float(&key.time, input[i].time);
        }
    }
    auto* const state = acquire_switch_state_10026f90(descriptor.state_name);
    if (!state) return fail();
    object->state = state;
    return object;
}
}

void* __cdecl build_dxg_descriptor_10024e10(void* source, Word first, Word second) {
    return build_animated_attachment(source, [=](void* child) {
        return acquire_dxg_resource_reader_10007060(child, first, second);
    });
}

void* __cdecl build_dxg_alternate_100250a0(void* source, Word first) {
    return build_animated_attachment(source, [=](void* child) {
        return acquire_dxg_alternate_reader_10007180(child, first);
    });
}

Word __fastcall attach_dxg_scene_world_10027550(void* receiver, void*, void* world) {
    auto* const scene = static_cast<CompiledScene*>(receiver);
    auto* const compiled = static_cast<CompiledWorld*>(world);
    // Store the adopted world even when the attachment allocation fails.
    scene->world = compiled;
    void* storage;
    SceneAttachment* attachment = nullptr;
    if (::_memAlloc(&storage, sizeof(SceneAttachment)) && storage)
        attachment = static_cast<SceneAttachment*>(construct_dxg_scene_attachment_100243f0(storage));
    scene->attachment = attachment;
    if (!attachment) return 0;

    auto* const child = static_cast<Byte*>(compiled->child);
    attachment->child = child;
    retain_node_archive_1004a690(child + 8); // 10007400 increments the root count.
    scene->attachment->flags = read_field<Word>(child, 0xc);
    return 1;
}

// 1001D1F0. Finish the child and index setup before publishing its bounds.
void* __cdecl build_dxg_descriptor_1001d1f0(void* source, Word first, Word second) {
    if (read_field<std::int32_t>(source, 0x0c) <= 0 || !read_field<void*>(source, 0x14)) return nullptr;
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledPortal)) || !storage) return nullptr;
    auto* const portal = construct_portal_1001d3f0(storage);
    const auto* state = read_field<const char*>(source, 8);
    auto* const state_view = reinterpret_cast<Byte*>(portal) + offsetof(CompiledPortal, named_state);
    if (!state || register_dxg_named_state_100264a0(dxg_light_parent_100b6a9c, nullptr, state, state_view) == 1) {
        portal->child = acquire_dxg_resource_reader_10007060(read_field<void*>(source, 0x14), first, second);
        if (portal->child) {
            const auto* indices = read_field<const void*>(source, 0x10);
            portal->index_count = read_field<std::int32_t>(source, 0x0c);
            portal->indices = copy_dxg_primitive_indices_10031c60(static_cast<Word>(portal->index_count), indices);
            if (portal->indices) {
                get_dxg_primitive_index_range_10031fb0(portal->indices, portal->index_count,
                                                      &portal->first_index, &portal->index_range);
                using Map = Word (__thiscall*)(void*);
                read_method<Map>(&portal->observer, 4)(&portal->observer);
                const Word flags = portal->flags;
                const auto* bounds = static_cast<const Byte*>(portal->child) + 0x10;
                std::memcpy(&portal->draw_bounds, bounds, sizeof(PortalBounds));
                const auto valid = portal->draw_bounds.valid;
                portal->flags = flags | 0x20;
                if (valid) return portal;
            }
        }
    }
    release_node_100073d0(portal);
    return nullptr;
}

namespace {
struct CompiledGeometry {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    Word flags;
    GroupBounds bounds;
    void* volatile primitive;
    void* volatile vertices;
};
NR_ASSERT_LAYOUT_32((sizeof(CompiledGeometry) == 0x34 && offsetof(CompiledGeometry, bounds) == 0x10 &&
              offsetof(CompiledGeometry, primitive) == 0x2c && offsetof(CompiledGeometry, vertices) == 0x30), "");

extern const void* const geometry_root_10099f18[19];
const void* const geometry_archive_10099f0c[3]{
    reinterpret_cast<const void*>(retain_node_archive_1004a690),
    reinterpret_cast<const void*>(release_node_archive_1004a6a0), nullptr,
};

void publish_geometry_tables(CompiledGeometry& object) {
    object.methods = geometry_root_10099f18;
    object.archive = geometry_archive_10099f0c;
}

char compiled_geometry_name_100aadb4[] = "CompiledGeometry";
const char* __fastcall geometry_name_10033010(void*) { return compiled_geometry_name_100aadb4; }
void* __fastcall finalize_geometry_10019f20(CompiledGeometry* geometry) { return geometry; }
void __fastcall draw_geometry_10033020(CompiledGeometry* geometry) {
    call_group_child<void>(geometry->vertices, 0x50);
}

// 1002B9A0 and 10033030. Read the second child after releasing the first.
void* __fastcall delete_geometry_10033030(CompiledGeometry* geometry, void*, Word flags) {
    auto* const primitive = geometry->primitive;
    publish_geometry_tables(*geometry);
    release_node_100073d0(primitive);
    release_node_100073d0(geometry->vertices);
    geometry->primitive = nullptr;
    geometry->vertices = nullptr;
    geometry->methods = dxg_compiled_root_table_10097670;
    if (flags & 1u) ::_memFree(geometry);
    return geometry;
}

#define DXG_GEOMETRY_SLOT(method) reinterpret_cast<const void*>(method)
const void* const geometry_root_10099f18[19]{
    DXG_GEOMETRY_SLOT(geometry_name_10033010), DXG_GEOMETRY_SLOT(delete_geometry_10033030),
    DXG_GEOMETRY_SLOT(finalize_geometry_10019f20), DXG_GEOMETRY_SLOT(dxg_empty_exit_callback_10027a00),
    DXG_GEOMETRY_SLOT(dxg_empty_exit_callback_10027a00), DXG_GEOMETRY_SLOT(default_false_10005eb0),
    DXG_GEOMETRY_SLOT(dxg_empty_exit_callback_10027a00), DXG_GEOMETRY_SLOT(dxg_empty_exit_callback_10027a00),
    DXG_GEOMETRY_SLOT(dxg_empty_exit_callback_10027a00), DXG_GEOMETRY_SLOT(default_one_word_10027a10),
    DXG_GEOMETRY_SLOT(default_true_10005ef0), DXG_GEOMETRY_SLOT(default_three_words_1001d570),
    DXG_GEOMETRY_SLOT(default_three_words_1001d570), DXG_GEOMETRY_SLOT(default_two_words_10033440),
    DXG_GEOMETRY_SLOT(dxg_empty_exit_callback_10027a00), DXG_GEOMETRY_SLOT(dxg_empty_exit_callback_10027a00),
    DXG_GEOMETRY_SLOT(default_true_10005ef0), DXG_GEOMETRY_SLOT(dxg_empty_exit_callback_10027a00),
    DXG_GEOMETRY_SLOT(draw_geometry_10033020),
};
#undef DXG_GEOMETRY_SLOT

template<bool Alternate>
CompiledGeometry* allocate_geometry() {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledGeometry)) || !storage) return nullptr;
    auto* const object = ::new (storage) CompiledGeometry;
    if constexpr (Alternate) { // 10033060 inlines the base fields.
        object->references = 1;
        object->archive = dxg_abstract_archive_table_10097730;
        object->flags = 0;
        for (auto& coordinate : object->bounds.coordinates) coordinate = 0;
        object->bounds.valid = 0;
    } else {
        construct_dxg_compiled_node_10017710(object);
    }
    object->primitive = nullptr;
    object->vertices = nullptr;
    publish_geometry_tables(*object);
    return object;
}

void set_geometry_vertex_bounds(CompiledGeometry& object, const void* vertices) {
    object.flags |= read_field<Word>(vertices, 0x0c);
    object.bounds.valid = 0;
    std::memcpy(&object.bounds, static_cast<const Byte*>(vertices) + 0x10, sizeof object.bounds);
}

// 1000D6C6 and 1000D6F7 use separate renderer callbacks.
void* clone_geometry_input_1000d6c6(void* source, void* builder) {
    using Clone = void* (__cdecl*)(void*, void*);
    const auto clone = read_field<Clone>(dxg_active_renderer_100b5aa0, 0x9dc6);
    return clone ? clone(source, builder) : nullptr;
}

void release_geometry_input_1000d6f7(void* source) {
    using Release = void (__cdecl*)(void*);
    if (const auto release = read_field<Release>(dxg_active_renderer_100b5aa0, 0x9dca)) release(source);
}

void remove_geometry_primitive_readers(const void* source) {
    for (auto* primitive = read_field<void*>(source, 0x10); primitive;) {
        auto* const next = read_field<void*>(primitive, 0x0c);
        remove_dxg_resource_reader_100072a0(primitive);
        primitive = next;
    }
}
} // namespace

// Geometry flags and bounds come only from the vertex list.
void* __cdecl build_dxg_descriptor_1002b750(void* source, Word first, Word second) {
    auto* const object = allocate_geometry<false>();
    if (!object) return nullptr;
    if (auto* const vertices = acquire_dxg_resource_reader_10007060(read_field<void*>(source, 0x0c), first, second)) {
        set_geometry_vertex_bounds(*object, vertices);
        object->vertices = vertices;
        if (auto* const primitive = acquire_dxg_resource_reader_10007060(read_field<void*>(source, 0x10), first, second)) {
            object->primitive = primitive;
            return object;
        }
    }
    release_node_100073d0(object);
    return nullptr;
}

void* __cdecl build_dxg_alternate_1002b810(void* source, Word context) {
    auto* const object = allocate_geometry<true>();
    if (!object) return nullptr;
    auto* builder = reinterpret_cast<void*>(context);
    if (!builder) builder = read_field<void*>(dxg_active_renderer_100b5aa0, 0x9dce);
    if (!builder) return nullptr; // Stock leaves the allocated object alone on this branch.

    call_group_child<void>(builder, 0x1c, Word{1});
    using Prepare = void (__thiscall*)(void*, Word);
    const auto prepare = read_method<Prepare>(builder, 0);
    const auto count = call_group_child<Word>(read_field<void*>(source, 0x0c), 0x20);
    prepare(builder, count);
    auto* const clone = clone_geometry_input_1000d6c6(source, builder);

    bool ready = true;
    const auto cloned_count = call_group_child<Word>(read_field<void*>(clone, 0x0c), 0x20);
    if (cloned_count) {
        const auto word = reinterpret_cast<Word>(builder);
        auto* const vertices = acquire_dxg_alternate_reader_10007180(read_field<void*>(clone, 0x0c), word);
        ready = false;
        if (vertices) {
            object->vertices = vertices;
            set_geometry_vertex_bounds(*object, vertices);
            if (auto* const primitive = acquire_dxg_alternate_reader_10007180(read_field<void*>(clone, 0x10), word)) {
                object->primitive = primitive;
                ready = true;
            }
        }
    }
    call_group_child<void>(builder, 4);
    remove_geometry_primitive_readers(clone);
    if (ready) remove_dxg_resource_reader_100072a0(read_field<void*>(clone, 0x0c));
    release_geometry_input_1000d6f7(clone);
    if (ready) return object;
    release_node_100073d0(object);
    return nullptr;
}

void __cdecl push_dxg_self_lighting_1005ce90(const void*, const void*, const void*);
void __cdecl pop_dxg_self_lighting_1005cff0();

volatile Word dxg_descriptor_depth_100aa81c = 1;

void __fastcall get_dxg_scope_camera_direction_10053a20(void*, void*, float*);

namespace {
using BillboardVector = float[3];
using nr2003::core::binding_store_float;

struct CompiledBillboard {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    Word flags;
    GroupBounds bounds;
    BillboardVector translation, axis;
    Byte has_axis;
    void* volatile child;
};

#pragma pack(push, 1)
struct BillboardDescriptor {
    Byte prefix[0x0c], coordinates[6 * sizeof(double)];
    double translation[3], axis[3];
    void* volatile child;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(CompiledBillboard) == 0x4c && offsetof(CompiledBillboard, references) == 4 &&
              offsetof(CompiledBillboard, archive) == 8 && offsetof(CompiledBillboard, flags) == 0x0c &&
              offsetof(CompiledBillboard, bounds) == 0x10 && offsetof(CompiledBillboard, translation) == 0x2c &&
              offsetof(CompiledBillboard, axis) == 0x38 && offsetof(CompiledBillboard, has_axis) == 0x44 &&
              offsetof(CompiledBillboard, child) == 0x48), "");
NR_ASSERT_LAYOUT_32((sizeof(BillboardDescriptor) == 0x70 && offsetof(BillboardDescriptor, coordinates) == 0x0c &&
              offsetof(BillboardDescriptor, translation) == 0x3c && offsetof(BillboardDescriptor, axis) == 0x54 &&
              offsetof(BillboardDescriptor, child) == 0x6c), "");

struct BillboardTables {
    const void* archive[3];
    const void* root[18];
};
NR_ASSERT_LAYOUT_32((offsetof(BillboardTables, root) == 0x0c), "");
extern const BillboardTables billboard_tables_10097ccc;

void publish_billboard_tables(CompiledBillboard& object) {
    object.methods = billboard_tables_10097ccc.root;
    object.archive = billboard_tables_10097ccc.archive;
}

__declspec(noinline) CompiledBillboard* __fastcall construct_billboard_10027f30(void* storage) {
    auto* const object = ::new (storage) CompiledBillboard;
    object->references = 1;
    object->archive = dxg_abstract_archive_table_10097730;
    object->flags = 0;
    for (auto& coordinate : object->bounds.coordinates) coordinate = 0;
    static_cast<volatile Byte&>(object->bounds.valid) = 0;
    static_cast<volatile Byte&>(object->has_axis) = 0;
    publish_billboard_tables(*object);
    for (auto& lane : object->translation) lane = 0;
    for (auto& lane : object->axis) lane = 0;
    // The constructor does not initialize either padding region or the child word.
    return object;
}

void destroy_billboard_100260f0(CompiledBillboard& object) {
    auto* const child = object.child;
    publish_billboard_tables(object);
    release_node_100073d0(child);
    object.child = nullptr;
    object.methods = dxg_compiled_root_table_10097670;
}

void* __fastcall delete_billboard_10027fd0(CompiledBillboard* object, void*, Word flags) {
    destroy_billboard_100260f0(*object);
    if (flags & 1u) ::_memFree(object);
    return object;
}

char compiled_billboard_name_100aa9d4[] = "CompiledBillboard";
const char* __fastcall billboard_name_10027fc0(void*) { return compiled_billboard_name_100aa9d4; }

void* __fastcall finalize_billboard_10019e70(CompiledBillboard* object) {
    if (auto* const child = object->child) {
        auto* const finalized = call_group_child<void*>(child, 8);
        object->child = finalized;
        if (!finalized) {
            release_node_100073d0(object);
            return nullptr;
        }
    }
    return object;
}

std::uint16_t billboard_compare(long double left, const float& right) {
    const long double rhs = static_cast<long double>(right);
    if (left > rhs) return 0x0000u;
    if (left < rhs) return 0x0100u;
    if (left == rhs) return 0x4000u;
    return 0x4500u;
}

std::uint16_t billboard_compare(long double left, const double& right) {
    const long double rhs = static_cast<long double>(right);
    if (left > rhs) return 0x0000u;
    if (left < rhs) return 0x0100u;
    if (left == rhs) return 0x4000u;
    return 0x4500u;
}

bool billboard_less(std::uint16_t status) { return (status & 0x0500u) == 0x0100u; }
bool billboard_greater(std::uint16_t status) { return (status & 0x4100u) == 0; }
long double billboard_product(float a, float b) { return static_cast<long double>(a) * b; }

long double billboard_dot(const BillboardVector& a, const BillboardVector& b) {
    return (billboard_product(a[2], b[2]) + billboard_product(a[1], b[1])) + billboard_product(a[0], b[0]);
}

void billboard_cross(BillboardVector& out, const BillboardVector& a, const BillboardVector& b) {
    binding_store_float(out + 2, billboard_product(a[0], b[1]) - billboard_product(a[1], b[0]));
    binding_store_float(out, billboard_product(a[1], b[2]) - billboard_product(a[2], b[1]));
    binding_store_float(out + 1, billboard_product(a[2], b[0]) - billboard_product(a[0], b[2]));
}

void normalize_billboard_10060510(BillboardVector& vector) {
    const auto x = static_cast<long double>(vector[0]);
    const auto y = static_cast<long double>(vector[1]);
    const auto z = static_cast<long double>(vector[2]);
    const auto length = __builtin_sqrtl((x * x + y * y) + z * z);
    constexpr long double minimum_length_1009adc4 = 0x1.79ca1p-67f;
    const auto magnitude = __builtin_fabsl(length);
    if (static_cast<long double>(minimum_length_1009adc4) > magnitude) {
        vector[0] = 1;
        vector[1] = vector[2] = 0;
    } else {
        const auto reciprocal = 1.0L / length;
        for (auto& lane : vector) binding_store_float(&lane, reciprocal * lane);
    }
}

// 10053AE0 and 10053B00 return raw basis words from the current scope tile.
void read_billboard_basis(BillboardVector& out, unsigned offset) {
    const auto* const basis = read_field<const Byte*>(dxg_scene_scope_100c58a4, 0x2032);
    std::memcpy(out, basis + offset, sizeof out);
}

void project_billboard_basis(BillboardVector& vector, const BillboardVector& forward, long double projection) {
    for (unsigned i = 0; i != 3; ++i)
        binding_store_float(vector + i, static_cast<long double>(vector[i]) - projection * forward[i]);
    normalize_billboard_10060510(vector);
}

bool face_billboard_camera_100258d0(CompiledBillboard* object) {
    BillboardVector origin, forward, right, up;
    get_dxg_scope_camera_direction_10053a20(dxg_scene_scope_100c58a4, nullptr, origin);
    const auto& translation = object->translation;
    binding_store_float(forward, static_cast<long double>(translation[0]) - origin[0]);
    binding_store_float(forward + 1, static_cast<long double>(translation[1]) - origin[1]);
    const auto dz = static_cast<long double>(translation[2]) - origin[2];
    binding_store_float(forward + 2, dz);
    const auto distance = (dz * forward[2] + billboard_product(forward[1], forward[1])) +
                          billboard_product(forward[0], forward[0]);
    constexpr float minimum_distance_squared_10097b60 = 0x1.b7cdfep-34f;
    if (billboard_less(billboard_compare(distance, minimum_distance_squared_10097b60))) return false;

    if (object->has_axis) {
        normalize_billboard_10060510(forward);
        const auto& axis = object->axis;
        constexpr double axis_alignment_limit_10097d28 = 0x1.ffffdep-1;
        if (billboard_greater(billboard_compare(__builtin_fabsl(billboard_dot(forward, axis)),
                                                axis_alignment_limit_10097d28))) return false;
        billboard_cross(right, axis, forward);
        normalize_billboard_10060510(right);
        billboard_cross(forward, right, axis);
        std::memcpy(up, axis, sizeof up);
    } else {
        read_billboard_basis(up, 0x18);
        normalize_billboard_10060510(forward);
        float projection;
        binding_store_float(&projection, billboard_dot(up, forward));
        const auto magnitude = __builtin_bit_cast(float, __builtin_bit_cast(Word, projection) & 0x7fffffffu);
        constexpr float up_alignment_limit_10097d20 = 0x1.ccccccp-1f;
        if (billboard_less(billboard_compare(magnitude, up_alignment_limit_10097d20))) {
            project_billboard_basis(up, forward, projection);
            billboard_cross(right, up, forward);
        } else {
            read_billboard_basis(right, 0x0c);
            project_billboard_basis(right, forward, billboard_dot(right, forward));
            billboard_cross(up, forward, right);
        }
    }

    const float basis[9]{forward[0], right[0], up[0], forward[1], right[1], up[1], forward[2], right[2], up[2]};
    push_dxg_scene_scope_100544c0(dxg_scene_scope_100c58a4, nullptr, translation, basis);
    const float world[16]{basis[0], basis[3], basis[6], 0, basis[1], basis[4], basis[7], 0,
                          basis[2], basis[5], basis[8], 0, translation[0], translation[1], translation[2], 1};
    const auto* const context = read_field<const void*>(dxg_active_renderer_100b5aa0, 0x96a4);
    auto* const device = context ? read_field<void*>(context, 0x32) : nullptr;
    using Multiply = std::int32_t (__stdcall*)(void*, Word, const float*);
    read_method<Multiply>(device, 0x9c)(device, 0x100, world);
    return true; // The device HRESULT does not gate the child.
}

bool begin_billboard_draw(CompiledBillboard* object, float* saved_world) {
    return get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 0x100, saved_world) == 0 &&
           face_billboard_camera_100258d0(object);
}

void end_billboard_draw(const float* saved_world) {
    pop_dxg_scene_scope_10054510(dxg_scene_scope_100c58a4);
    set_dxg_transform_1000bcba(dxg_active_renderer_100b5aa0, nullptr, 0x100, saved_world);
}

template<Word Flag, unsigned Slot>
void draw_billboard(CompiledBillboard* object) {
    if constexpr (Flag != 0) {
        if (!(object->flags & Flag)) return;
    }
    float saved_world[16];
    if (!begin_billboard_draw(object, saved_world)) return;
    call_group_child<void>(object->child, Slot);
    end_billboard_draw(saved_world);
}

void __fastcall draw_billboard_10026070(CompiledBillboard* object) { draw_billboard<0x10, 0x0c>(object); }
void __fastcall draw_billboard_10025de0(CompiledBillboard* object) { draw_billboard<0x08, 0x10>(object); }
void __fastcall draw_billboard_10025fa0(CompiledBillboard* object) { draw_billboard<0, 0x18>(object); }
void __fastcall draw_billboard_10026000(CompiledBillboard* object) { draw_billboard<0x100, 0x1c>(object); }
void __fastcall draw_billboard_10025f30(CompiledBillboard* object) { draw_billboard<0x20, 0x20>(object); }

Byte __fastcall test_billboard_10025e50(CompiledBillboard* object) {
    float saved_world[16];
    if (!begin_billboard_draw(object, saved_world)) return 0;
    const auto result = call_group_child<Byte>(object->child, 0x14);
    end_billboard_draw(saved_world);
    return result;
}

void __fastcall capture_billboard_10025ec0(CompiledBillboard* object, void*, Word packet) {
    if (!(object->flags & 0x80u)) return;
    float saved_world[16];
    if (!begin_billboard_draw(object, saved_world)) return;
    call_group_child<void>(object->child, 0x24, packet);
    end_billboard_draw(saved_world);
}

void __attribute__((thiscall)) forward_billboard_10027f80(void* root, Word a, Word b, Word c) {
    auto* const child = static_cast<CompiledBillboard*>(root)->child;
    if (!child) return;
    using Method = void (__thiscall*)(void*, Word, Word, Word);
    [[clang::musttail]] return read_method<Method>(child, 0x2c)(child, a, b, c);
}

void __fastcall forward_billboard_10027fa0(CompiledBillboard* object) { call_group_child<void>(object->child, 0x38); }
void __fastcall forward_billboard_10027fb0(CompiledBillboard* object) { call_group_child<void>(object->child, 0x3c); }
Byte __fastcall test_billboard_100260e0(CompiledBillboard* object) {
    if (auto* const child = object->child) return call_group_child<Byte>(child, 0x40);
    return 1;
}

#define DXG_BILLBOARD_SLOT(method) reinterpret_cast<const void*>(method)
const BillboardTables billboard_tables_10097ccc{
    {DXG_BILLBOARD_SLOT(retain_node_archive_1004a690), DXG_BILLBOARD_SLOT(release_node_archive_1004a6a0), nullptr},
    {DXG_BILLBOARD_SLOT(billboard_name_10027fc0), DXG_BILLBOARD_SLOT(delete_billboard_10027fd0),
     DXG_BILLBOARD_SLOT(finalize_billboard_10019e70), DXG_BILLBOARD_SLOT(draw_billboard_10026070),
     DXG_BILLBOARD_SLOT(draw_billboard_10025de0), DXG_BILLBOARD_SLOT(test_billboard_10025e50),
     DXG_BILLBOARD_SLOT(draw_billboard_10025fa0), DXG_BILLBOARD_SLOT(draw_billboard_10026000),
     DXG_BILLBOARD_SLOT(draw_billboard_10025f30), DXG_BILLBOARD_SLOT(capture_billboard_10025ec0),
     DXG_BILLBOARD_SLOT(default_true_10005ef0), DXG_BILLBOARD_SLOT(forward_billboard_10027f80),
     DXG_BILLBOARD_SLOT(default_three_words_1001d570), DXG_BILLBOARD_SLOT(default_two_words_10033440),
     DXG_BILLBOARD_SLOT(forward_billboard_10027fa0), DXG_BILLBOARD_SLOT(forward_billboard_10027fb0),
     DXG_BILLBOARD_SLOT(test_billboard_100260e0), DXG_BILLBOARD_SLOT(dxg_empty_exit_callback_10027a00)},
};
#undef DXG_BILLBOARD_SLOT

bool billboard_bounds_smaller_10025828(const GroupBounds& source, const void* child) {
    const auto extent = [](const void* bounds, unsigned axis) {
        return static_cast<long double>(read_field<float>(bounds, 12 + 4 * axis)) -
               read_field<float>(bounds, 4 * axis);
    };
    const auto cx = extent(child, 0), cy = extent(child, 1), cz = extent(child, 2);
    const auto sx = extent(&source, 0), sy = extent(&source, 1);
    float sz;
    binding_store_float(&sz, extent(&source, 2)); // Only the proposed Z extent spills to binary32.
    const auto child_area = (cz * cy + cz * cx) + cy * cx;
    const auto source_area = (sz * sy + sz * sx) + sy * sx;
    return source_area < child_area;
}
} // namespace

void* __cdecl build_dxg_descriptor_100256e0(void* source, Word first, Word second) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledBillboard)) || !storage) return nullptr;
    auto* const object = construct_billboard_10027f30(storage);
    const auto& descriptor = *static_cast<const BillboardDescriptor*>(source);
    if (descriptor.child) {
        object->has_axis = 0;
        for (unsigned i = 0; i != 3; ++i) binding_store_float(object->translation + i, descriptor.translation[i]);
        for (unsigned i = 0; i != 3; ++i) binding_store_float(object->axis + i, descriptor.axis[i]);
        constexpr float minimum_axis_squared_10097cc8 = 0x1.4f8b58p-17f;
        if (billboard_greater(billboard_compare(billboard_dot(object->axis, object->axis), minimum_axis_squared_10097cc8))) {
            normalize_billboard_10060510(object->axis);
            object->has_axis = 1;
        }
        const auto depth = dxg_descriptor_depth_100aa81c + 1u;
        if (static_cast<std::int32_t>(depth) < 32) {
            dxg_descriptor_depth_100aa81c = depth;
            auto* const child = static_cast<Byte*>(acquire_dxg_resource_reader_10007060(descriptor.child, first, second));
            const auto after_acquire = dxg_descriptor_depth_100aa81c;
            object->child = child;
            dxg_descriptor_depth_100aa81c = after_acquire - 1u;
            if (child) {
                object->flags |= group_child_flags(child);
                GroupBounds proposed;
                for (auto& coordinate : proposed.coordinates) coordinate = 0;
                proposed.valid = 0;
                copy_dxg_descriptor_bounds_10026c40(&proposed, nullptr, descriptor.coordinates);
                auto* const child_bounds = static_cast<Byte*>(object->child) + 0x10;
                if (proposed.valid && (!child_bounds[0x18] || billboard_bounds_smaller_10025828(proposed, child_bounds)))
                    std::memcpy(child_bounds, &proposed, sizeof proposed);
                static_cast<volatile Byte&>(object->bounds.valid) = 0;
                return object;
            }
        }
    }
    release_node_100073d0(object);
    return nullptr;
}

namespace {
#pragma pack(push, 1)
struct CompiledSelfLighting {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    Word flags;
    GroupBounds bounds;
    Byte enabled[3];
    float colors[9];
    void* child;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(CompiledSelfLighting) == 0x57 &&
              offsetof(CompiledSelfLighting, archive) == 8 &&
              offsetof(CompiledSelfLighting, bounds) == 0x10 &&
              offsetof(CompiledSelfLighting, enabled) == 0x2c &&
              offsetof(CompiledSelfLighting, colors) == 0x2f &&
              offsetof(CompiledSelfLighting, child) == 0x53), "");

extern const void* const self_lighting_methods_10097d38[18];
const void* const self_lighting_archive_10097d30[2]{
    reinterpret_cast<const void*>(retain_node_archive_1004a690),
    reinterpret_cast<const void*>(release_node_archive_1004a6a0),
};

void set_self_lighting_tables(CompiledSelfLighting& object) {
    object.methods = self_lighting_methods_10097d38;
    object.archive = self_lighting_archive_10097d30;
}

CompiledSelfLighting* __fastcall construct_self_lighting_10028000(void* storage) {
    auto* const object = ::new (storage) CompiledSelfLighting;
    object->references = 1;
    object->archive = dxg_abstract_archive_table_10097730;
    object->flags = 0;
    for (auto& coordinate : object->bounds.coordinates) coordinate = 0;
    object->bounds.valid = 0;
    for (auto& enabled : object->enabled) enabled = 0;
    set_self_lighting_tables(*object);
    for (auto& color : object->colors) color = 1.0f;
    // The native constructor leaves the child word and bounds padding untouched.
    return object;
}

void destroy_self_lighting_10026470(CompiledSelfLighting& object) {
    set_self_lighting_tables(object);
    release_node_100073d0(object.child);
    object.child = nullptr;
    object.methods = dxg_compiled_root_table_10097670;
}

char compiled_self_lighting_name_100aa9e8[] = "CompiledSelfLighting";
const char* __fastcall self_lighting_name_100280b0(void*) { return compiled_self_lighting_name_100aa9e8; }

void* __fastcall delete_self_lighting_100280c0(CompiledSelfLighting* object, void*, Word flags) {
    destroy_self_lighting_10026470(*object);
    if (flags & 1u) ::_memFree(object);
    return object;
}

void* __fastcall finalize_self_lighting_10019ea0(CompiledSelfLighting* object) {
    if (auto* child = object->child) {
        object->child = call_group_child<void*>(child, 8);
        if (!object->child) {
            release_node_100073d0(object);
            return nullptr;
        }
    }
    return object;
}

void draw_self_lighting(CompiledSelfLighting* object, Word flag, unsigned slot) {
    if (!(object->flags & flag)) return;
    const auto* const bytes = reinterpret_cast<const Byte*>(object);
    push_dxg_self_lighting_1005ce90(object->enabled[0] ? bytes + 0x2f : nullptr,
                                   object->enabled[1] ? bytes + 0x3b : nullptr,
                                   object->enabled[2] ? bytes + 0x47 : nullptr);
    call_group_child<void>(object->child, slot);
    pop_dxg_self_lighting_1005cff0();
}

void __fastcall draw_self_lighting_10026400(CompiledSelfLighting* object) {
    draw_self_lighting(object, 0x10, 0x0c);
}
void __fastcall draw_self_lighting_10026300(CompiledSelfLighting* object) {
    draw_self_lighting(object, 0x08, 0x10);
}
void __fastcall draw_self_lighting_10026380(CompiledSelfLighting* object) {
    draw_self_lighting(object, 0x20, 0x20);
}
Byte __fastcall self_lighting_false_10026360(void*) { return 0; }
void __fastcall self_lighting_noop_100263f0(void*) {}
void __fastcall self_lighting_noop_10026370(void*, void*, Word) {}

void __fastcall forward_self_lighting_100263e0(CompiledSelfLighting* object) {
    call_group_child<void>(object->child, 0x18);
}
void __fastcall forward_self_lighting_10028070(CompiledSelfLighting* object, void*, Word a, Word b, Word c) {
    if (auto* child = object->child) call_group_child<void>(child, 0x2c, a, b, c);
}
void __fastcall forward_self_lighting_10028090(CompiledSelfLighting* object) {
    if (auto* child = object->child) call_group_child<void>(child, 0x38);
}
void __fastcall forward_self_lighting_100280a0(CompiledSelfLighting* object) {
    if (auto* child = object->child) call_group_child<void>(child, 0x3c);
}
Byte __fastcall forward_self_lighting_10026460(CompiledSelfLighting* object) {
    if (auto* child = object->child) return call_group_child<Byte>(child, 0x40);
    return 1;
}

#define DXG_SELF_LIGHTING_SLOT(method) reinterpret_cast<const void*>(method)
const void* const self_lighting_methods_10097d38[18]{
    DXG_SELF_LIGHTING_SLOT(self_lighting_name_100280b0), DXG_SELF_LIGHTING_SLOT(delete_self_lighting_100280c0),
    DXG_SELF_LIGHTING_SLOT(finalize_self_lighting_10019ea0), DXG_SELF_LIGHTING_SLOT(draw_self_lighting_10026400),
    DXG_SELF_LIGHTING_SLOT(draw_self_lighting_10026300), DXG_SELF_LIGHTING_SLOT(self_lighting_false_10026360),
    DXG_SELF_LIGHTING_SLOT(forward_self_lighting_100263e0), DXG_SELF_LIGHTING_SLOT(self_lighting_noop_100263f0),
    DXG_SELF_LIGHTING_SLOT(draw_self_lighting_10026380), DXG_SELF_LIGHTING_SLOT(self_lighting_noop_10026370),
    DXG_SELF_LIGHTING_SLOT(default_true_10005ef0), DXG_SELF_LIGHTING_SLOT(forward_self_lighting_10028070),
    DXG_SELF_LIGHTING_SLOT(default_three_words_1001d570), DXG_SELF_LIGHTING_SLOT(default_two_words_10033440),
    DXG_SELF_LIGHTING_SLOT(forward_self_lighting_10028090), DXG_SELF_LIGHTING_SLOT(forward_self_lighting_100280a0),
    DXG_SELF_LIGHTING_SLOT(forward_self_lighting_10026460), DXG_SELF_LIGHTING_SLOT(dxg_empty_exit_callback_10027a00),
};
#undef DXG_SELF_LIGHTING_SLOT

long double self_lighting_extent(const void* bounds, unsigned axis) {
    return static_cast<long double>(read_field<float>(bounds, 12 + 4 * axis))
        - read_field<float>(bounds, 4 * axis);
}

bool self_lighting_bounds_smaller(const GroupBounds& source, const Byte* child) {
    const auto cx = self_lighting_extent(child, 0);
    const auto cy = self_lighting_extent(child, 1);
    const auto cz = self_lighting_extent(child, 2);
    const auto sx = self_lighting_extent(&source, 0);
    const auto sy = self_lighting_extent(&source, 1);
    // 1002627C spills only the source Z extent to binary32.
    const volatile float sz = static_cast<float>(self_lighting_extent(&source, 2));
    const auto child_area = (cz * cy + cz * cx) + cy * cx;
    const auto source_area = (static_cast<long double>(sz) * sy + static_cast<long double>(sz) * sx) + sy * sx;
    return source_area < child_area;
}
}

void* __cdecl build_dxg_descriptor_10026120(void* source, Word first, Word second) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledSelfLighting)) || !storage) return nullptr;
    auto* const object = construct_self_lighting_10028000(storage);
    if (auto* const child_descriptor = read_field<void*>(source, 0x87)) {
        for (unsigned i = 0; i != 3; ++i) object->enabled[i] = read_field<Byte>(source, 0x3c + i);
        for (unsigned i = 0; i != 9; ++i)
            object->colors[i] = static_cast<float>(read_field<double>(source, 0x3f + 8 * i));
        const Word depth = dxg_descriptor_depth_100aa81c + 1u;
        if (static_cast<std::int32_t>(depth) < 32) {
            dxg_descriptor_depth_100aa81c = depth;
            object->child = acquire_dxg_resource_reader_10007060(child_descriptor, first, second);
            dxg_descriptor_depth_100aa81c = dxg_descriptor_depth_100aa81c - 1u;
            if (auto* const child = static_cast<Byte*>(object->child)) {
                object->flags |= read_field<Word>(child, 0x0c);
                GroupBounds bounds;
                for (auto& coordinate : bounds.coordinates) coordinate = 0;
                bounds.valid = 0;
                copy_dxg_descriptor_bounds_10026c40(&bounds, nullptr, static_cast<const Byte*>(source) + 0x0c);
                auto* const child_bounds = child + 0x10;
                if (bounds.valid && (!child_bounds[0x18] || self_lighting_bounds_smaller(bounds, child_bounds)))
                    std::memcpy(child_bounds, &bounds, sizeof bounds);
                object->bounds.valid = 0;
                return object;
            }
        }
    }
    release_node_100073d0(object);
    return nullptr;
}

// Retail alternates for these source formats have no factory.
void* __cdecl build_dxg_alternate_10022280(void*, Word) { return nullptr; }
void* __cdecl build_dxg_alternate_100258c0(void*, Word) { return nullptr; }
void* __cdecl build_dxg_alternate_1003fda0(void*, Word) { return nullptr; }
void* __cdecl build_dxg_alternate_100456b0(void*, Word) { return nullptr; }
void* __cdecl build_dxg_alternate_10049b60(void*, Word) { return nullptr; }

// Portal and self-lighting reuse the primary input format without context.
void* __cdecl build_dxg_alternate_1001d2f0(void* source, Word) {
    return build_dxg_descriptor_1001d1f0(source, 0, 0);
}
void* __cdecl build_dxg_alternate_100262e0(void* source, Word) {
    return build_dxg_descriptor_10026120(source, 0, 0);
}

volatile Word dxg_vertex_packed_color_100aaca0 = 0xffffffffu;
volatile Word dxg_vertex_count_100b6bc0;
volatile Word dxg_vertex_format_100b6bc4;
volatile Word dxg_static_vertex_bytes_100b6bec;

extern Byte* dxg_device_cache_head_100c56ac;
extern Byte* dxg_batch_vertex_data_100c4e84;
extern Word dxg_batch_vertex_count_100c3270;
Byte __cdecl lock_dxg_batch_vertices_10052e90(Word, Word, Byte, Word);
Byte __cdecl select_dxg_static_vertices_100531c0(Word, Word, Word);
Byte __cdecl upload_dxg_static_vertices_10053240(const Byte*, Word);
Byte __cdecl capture_dxg_static_vertices_100532d0(void*);
Byte __cdecl bind_dxg_static_vertices_10053430(const void*, Byte);
long double __fastcall measure_dxg_plain_vertex_projection_1002ea20(const void*, void*, float*, float*);
extern void* volatile dxg_device_buffers_100b6ac4[4];
volatile Byte dxg_vertex_projection_override_100b6bbc;
void __cdecl dxg_scene_transform_direction_100607c0(DxgSceneVector*, const float*, const DxgSceneVector*);
void __cdecl project_dxg_plain_vertex_surface_1002e770(const void*, Byte*, Word, std::int32_t, Word);

namespace {
// 100605F0 stores each element in binary32, summing the z and y terms first.
void compose_plain_vertex_basis(float* output, const void* left, const void* right) {
    for (unsigned row = 0; row < 36; row += 12) {
        for (unsigned column = 0; column < 12; column += 4) {
            const long double z = static_cast<long double>(read_field<float>(left, row + 8)) *
                                  read_field<float>(right, 24 + column);
            const long double y = static_cast<long double>(read_field<float>(left, row + 4)) *
                                  read_field<float>(right, 12 + column);
            const long double x = static_cast<long double>(read_field<float>(left, row)) *
                                  read_field<float>(right, column);
            static_cast<volatile float*>(output)[(row + column) / 4] = static_cast<float>((z + y) + x);
        }
    }
}

// 1002E60F rounds z for one square operand. Only normalized x is spilled
// before the reflection; normalized y and z stay in the x87 calculation.
DxgSceneVector reflect_plain_vertex(const Byte* source, const float (&camera)[3]) {
    const long double x = static_cast<long double>(read_field<float>(source, 0)) - camera[0];
    const long double y = static_cast<long double>(read_field<float>(source, 4)) - camera[1];
    const long double z = static_cast<long double>(read_field<float>(source, 8)) - camera[2];
    const volatile float z32 = static_cast<float>(z);
    const volatile float square = static_cast<float>(((z * z32 + y * y) + x * x) + 1e-7f);
    const auto seed_bits = (0xbe7ffffdu - __builtin_bit_cast(Word, static_cast<float>(square))) >> 1;
    const long double seed = __builtin_bit_cast(float, seed_bits);
    const long double half_square = static_cast<long double>(square) * 0.5f;
    const long double step = (1.5f - (seed * seed) * half_square) * seed;
    const volatile float inverse = static_cast<float>((1.5f - (step * step) * half_square) * step);
    const volatile float unit_x = static_cast<float>(static_cast<long double>(inverse) * x);
    const long double unit_y = static_cast<long double>(inverse) * y;
    const long double unit_z = static_cast<long double>(inverse) * z32;
    const long double nz = read_field<float>(source, 0x14);
    const long double ny = read_field<float>(source, 0x10);
    const long double nx = read_field<float>(source, 0x0c);
    const long double scale = ((unit_z * nz + unit_y * ny) + unit_x * nx) * -2.0f;
    return {static_cast<float>(scale * nx + unit_x),
            static_cast<float>(scale * ny + unit_y),
            static_cast<float>(scale * nz + unit_z)};
}
}

void __cdecl project_dxg_plain_vertex_coordinates_1002e3f0(
    const Byte* source, Byte* destination, Word stride, std::int32_t lane, Word count,
    Byte fixed_direction, const float* direction, float reciprocal_length) {
    if (dxg_device_buffers_100b6ac4[0] && !dxg_vertex_projection_override_100b6bbc &&
        read_field<Word>(dxg_active_renderer_100b5aa0, 0x25) != 1)
        return;

    const auto* const scope_basis = read_field<const void*>(dxg_scene_scope_100c58a4, 0x2032);
    auto* const view = dxg_scene_view_100c589c;
    const auto* const view_basis = read_method<const void* (__thiscall*)(void*)>(view, 0x10)(view);
    float view_scope[9];
    compose_plain_vertex_basis(view_scope, view_basis, scope_basis);
    float camera[3];
    get_dxg_scope_camera_direction_10053a20(dxg_scene_scope_100c58a4, nullptr, camera);
    float yaw[9];
    dxg_scene_rotation_matrix_100609c0(yaw, read_field<float>(dxg_active_renderer_100b5aa0, 0x11), 0.f, 0.f);
    float basis[9];
    compose_plain_vertex_basis(basis, yaw, view_scope);

    // The fixed direction is read even for an empty batch; the other path
    // never reads it. Neither path copies the input vertex or its other lanes.
    volatile float incident[3];
    if (fixed_direction) {
        for (unsigned i = 0; i < 3; ++i)
            incident[i] = static_cast<float>(-static_cast<long double>(direction[i]) * reciprocal_length);
    }
    if (!count) return;
    destination += __builtin_bit_cast(std::int32_t, 0x1cu + 8u * static_cast<Word>(lane));
    do {
        DxgSceneVector reflection;
        if (fixed_direction) {
            const long double nz = read_field<float>(source, 0x14);
            const long double ny = read_field<float>(source, 0x10);
            const long double nx = read_field<float>(source, 0x0c);
            const long double scale = ((incident[2] * nz + incident[1] * ny) + incident[0] * nx) * -2.0f;
            reflection = {static_cast<float>(scale * nx + incident[0]),
                          static_cast<float>(scale * ny + incident[1]),
                          static_cast<float>(scale * nz + incident[2])};
        } else {
            reflection = reflect_plain_vertex(source, camera);
        }
        DxgSceneVector rotated;
        dxg_scene_transform_direction_100607c0(&rotated, basis, &reflection);
        const long double reciprocal = 1.0f / (static_cast<long double>(rotated.z) + 1.01f);
        const long double center = (static_cast<long double>(rotated.z) + 1.0f) * 0.5f;
        const float u = static_cast<float>((static_cast<long double>(rotated.x) * 0.4f + center) * reciprocal);
        std::memcpy(destination, &u, sizeof u);
        const float v = static_cast<float>((static_cast<long double>(rotated.y) * 0.4f + center) * reciprocal);
        std::memcpy(destination + 4, &v, sizeof v);
        if (!--count) break;
        source += stride;
        destination += stride;
    } while (true);
}

namespace {
using PointBounds = DxgVertexBounds;

struct PlainVertexList {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    Word flags;
    PointBounds bounds;
    Word count;
    Word static_bytes;
    std::int32_t coordinates[9];
    PortalObserver observer;
    std::uint16_t static_first, static_count;
    void* static_buffer;
    Byte* vertices;
    Byte* working_vertices;
    Word format;
    Word stride;
    Word coordinate_count;
    Word color;
};
NR_ASSERT_LAYOUT_32((sizeof(PlainVertexList) == 0x84 && offsetof(PlainVertexList, bounds) == 0x10 &&
              offsetof(PointBounds, valid) == 0x18 && offsetof(PlainVertexList, count) == 0x2c &&
              offsetof(PlainVertexList, static_bytes) == 0x30 && offsetof(PlainVertexList, coordinates) == 0x34 &&
              offsetof(PlainVertexList, observer) == 0x58 && offsetof(PlainVertexList, static_first) == 0x64 &&
              offsetof(PlainVertexList, static_buffer) == 0x68 && offsetof(PlainVertexList, vertices) == 0x6c &&
              offsetof(PlainVertexList, working_vertices) == 0x70 && offsetof(PlainVertexList, format) == 0x74 &&
              offsetof(PlainVertexList, stride) == 0x78 && offsetof(PlainVertexList, coordinate_count) == 0x7c &&
              offsetof(PlainVertexList, color) == 0x80), "");

struct PlainVertexTables {
    const void* archive[2], *root[22], *observer[2];
};
NR_ASSERT_LAYOUT_32((sizeof(PlainVertexTables) == 0x68 && offsetof(PlainVertexTables, root) == 8 &&
              offsetof(PlainVertexTables, observer) == 0x60), "");
extern const PlainVertexTables plain_vertex_tables_1009a060;
extern const void* const plain_vertex_base_archive_1009a044[2];
extern const void* const plain_vertex_base_root_1009a0c8[22];

void set_plain_vertex_tables(PlainVertexList* self) {
    self->methods = plain_vertex_tables_1009a060.root;
    self->archive = plain_vertex_tables_1009a060.archive;
    self->observer.methods = plain_vertex_tables_1009a060.observer;
}

PlainVertexList* plain_vertex_from_observer(void* observer) {
    return reinterpret_cast<PlainVertexList*>(static_cast<Byte*>(observer) - offsetof(PlainVertexList, observer));
}

void __fastcall reset_plain_vertex_device_1002f470(void* observer) {
    auto* const self = plain_vertex_from_observer(observer);
    const auto remaining = dxg_static_vertex_bytes_100b6bec - self->static_bytes;
    self->static_bytes = 0;
    dxg_static_vertex_bytes_100b6bec = remaining;
}

Word __fastcall map_plain_vertex_device_1002f490(void* observer) {
    read_method<ReferenceMethod>(observer, 0)(observer);
    auto* const self = plain_vertex_from_observer(observer);
    const Word count = self->count;
    const Word stride = self->stride;
    const Word format = self->format;
    const auto* const vertices = self->vertices;
    self->color = 0;
    return upload_dxg_static_vertex_list_1002e9b0(self, nullptr, &self->static_first,
                                                 vertices, format, stride, count) == 1;
}

void* __fastcall delete_plain_vertex_base_100332c0(PlainVertexList* self, void*, Word flags) {
    destroy_dxg_vertex_base_1002e1e0(self);
    if ((flags & 1u) && self) ::_memFree(self);
    return self;
}

void* __fastcall delete_plain_vertex_10033300(PlainVertexList* self, void*, Word flags) {
    set_plain_vertex_tables(self);
    auto& observer = self->observer;
    reset_plain_vertex_device_1002f470(&observer);
    if (self->vertices) ::_memFree(self->vertices);
    self->vertices = nullptr;
    if (self->working_vertices) ::_memFree(self->working_vertices);
    self->working_vertices = nullptr;
    observer.methods = portal_tables_100978e0.observer_base;
    const auto next = observer.next;
    if (next) write_portal_observer_link(next, offsetof(PortalObserver, previous), observer.previous);
    if (const auto previous = observer.previous)
        write_portal_observer_link(previous, offsetof(PortalObserver, next), next);
    else
        dxg_context_device_observers_100b6be8 = next;
    observer.next = nullptr;
    observer.previous = nullptr;
    destroy_dxg_vertex_base_1002e1e0(self);
    if (flags & 1u) ::_memFree(self);
    return self;
}

char plain_vertex_name_100aaddc[] = "CompiledPlainVertexList";
const char* __fastcall get_plain_vertex_name_100332f0(void*) { return plain_vertex_name_100aaddc; }
void* __fastcall finish_plain_vertex_10019f30(void* self) { return self; }

void publish_plain_vertex_batch(const PlainVertexList& self) {
    dxg_vertex_format_100b6bc4 = self.format;
    dxg_vertex_count_100b6bc0 = self.count;
}

void append_plain_vertex_batch(const PlainVertexList& self) {
    auto* const row = dxg_device_cache_head_100c56ac;
    const Word stride = read_field<Word>(row, 0);
    const Word count = self.count;
    const Word first = dxg_batch_vertex_count_100c3270;
    const Word bytes = stride * count;
    if (bytes) std::memcpy(dxg_batch_vertex_data_100c4e84 + stride * first, self.working_vertices, bytes);
    Word total = read_field<Word>(row, 0x0c) + count;
    std::memcpy(row + 0x0c, &total, sizeof total);
    dxg_batch_vertex_count_100c3270 = first + count;
}

void __fastcall draw_plain_vertex_1002eaf0(PlainVertexList* self, void*, Byte project, Byte bind_format) {
    publish_plain_vertex_batch(*self);
    if (!dxg_scene_vertex_mode_100b6be0 && !project) {
        bind_dxg_static_vertices_10053430(&self->static_first, bind_format);
        return;
    }
    const Word color = dxg_vertex_packed_color_100aaca0;
    if (color != self->color) {
        self->color = color;
        auto* vertex = self->working_vertices;
        for (std::int32_t i = 0, count = static_cast<std::int32_t>(self->count); i < count;
             ++i, vertex += self->stride)
            std::memcpy(vertex + 0x18, &color, sizeof color);
    }
    if (project) {
        float length;
        float direction[3];
        const auto ratio = measure_dxg_plain_vertex_projection_1002ea20(self, nullptr, &length, direction);
        const volatile float inverse = static_cast<long double>(length) < static_cast<long double>(1e-5)
            ? 1000000.0f : static_cast<float>(1.0L / length);
        project_dxg_plain_vertex_coordinates_1002e3f0(
            self->working_vertices, self->working_vertices, self->stride, self->coordinates[6],
            self->count, ratio < static_cast<long double>(0.1f), direction, inverse);
    }
    const Word reserve = self->count > 0x800u ? self->count : 0x800u;
    if (lock_dxg_batch_vertices_10052e90(self->stride, self->format, bind_format, reserve))
        append_plain_vertex_batch(*self);
    else
        dxg_batch_vertex_count_100c3270 = 0;
}

void __fastcall draw_projected_plain_vertex_1002ec50(PlainVertexList* self, void*, const void* projection,
                                                     Byte bind_format) {
    publish_plain_vertex_batch(*self);
    if (bind_format)
        project_dxg_plain_vertex_surface_1002e770(projection, self->working_vertices, self->stride,
                                                 self->coordinates[8], self->count);
    const Word reserve = self->count > 0x800u ? self->count : 0x800u;
    const auto locked = lock_dxg_batch_vertices_10052e90(self->stride, self->format, bind_format, reserve);
    self->color = 0;
    if (locked) append_plain_vertex_batch(*self);
    else dxg_batch_vertex_count_100c3270 = 0;
}

void __fastcall draw_uncolored_plain_vertex_1002ed00(PlainVertexList* self) {
    publish_plain_vertex_batch(*self);
    const Word reserve = self->count > 0x800u ? self->count : 0x800u;
    const auto locked = lock_dxg_batch_vertices_10052e90(self->stride, self->format, 0, reserve);
    self->color = 0;
    if (locked) append_plain_vertex_batch(*self);
    else dxg_batch_vertex_count_100c3270 = 0;
}

Byte* allocate_plain_vertex_bytes(Word bytes) {
    void* storage;
    return ::_memAlloc(&storage, bytes) ? static_cast<Byte*>(storage) : nullptr;
}

Byte* insert_plain_vertex_coordinates_1002e300(const Byte* source, Word stride, Word count, std::int32_t offset) {
    const Word expanded = stride + 8;
    const Word bytes = expanded * count;
    auto* const result = allocate_plain_vertex_bytes(bytes);
    if (!result) return nullptr;
    if (bytes) std::memset(result, 0, bytes);
    auto* destination = result;
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(count); ++i) {
        if (offset < 0) {
            std::memcpy(destination, source, stride);
        } else {
            std::memcpy(destination, source, offset);
            std::memcpy(destination + offset + 8, source + offset, stride - static_cast<Word>(offset));
        }
        source += stride;
        destination += expanded;
    }
    return result;
}

Word __fastcall add_plain_vertex_coordinates_1002f320(PlainVertexList* self, void*, Word channel, Byte alternate) {
    std::int32_t insert = -1;
    if (channel == 6) {
        if (self->coordinates[0] >= 0) {
            insert = 1;
        } else if (self->coordinates[8] != 0) {
            insert = 0;
        } else {
            self->coordinates[6] = 0;
            if (!alternate) return 1;
            channel = 8;
        }
    }
    auto* const vertices = insert_plain_vertex_coordinates_1002e300(
        self->vertices, self->stride, self->count, insert < 0 ? -1 : 0x1c + 8 * insert);
    if (!vertices) return 0;
    if (self->vertices) ::_memFree(self->vertices);
    self->vertices = vertices;
    const Word count = self->coordinate_count;
    if (insert >= 0) {
        for (auto& coordinate : self->coordinates)
            if (coordinate >= insert) ++coordinate;
        self->coordinates[channel] = insert;
    } else {
        self->coordinates[channel] = static_cast<std::int32_t>(count);
    }
    const Word previous_format_bits = static_cast<std::int32_t>(count) > 0 ? count << 8 : 0;
    self->coordinate_count = count + 1;
    self->format = (self->format & ~previous_format_bits) | (self->coordinate_count << 8);
    self->stride += 8;
    if (self->working_vertices) ::_memFree(self->working_vertices);
    const Word bytes = self->stride * self->count;
    self->working_vertices = allocate_plain_vertex_bytes(bytes);
    if (bytes) std::memcpy(self->working_vertices, vertices, bytes);
    auto* const observer = &self->observer;
    return read_method<Word (__thiscall*)(void*)>(observer, 4)(observer) != 0;
}

#define DXG_VERTEX_SLOT(method) reinterpret_cast<const void*>(method)
#define DXG_VERTEX_ARCHIVE DXG_VERTEX_SLOT(retain_node_archive_1004a690), DXG_VERTEX_SLOT(release_node_archive_1004a6a0)
#define DXG_VERTEX_PURE DXG_VERTEX_SLOT(pure_call_10085c1c)
#define DXG_VERTEX_EMPTY DXG_VERTEX_SLOT(dxg_empty_exit_callback_10027a00)
#define DXG_VERTEX_ROOT_COMMON \
    DXG_VERTEX_EMPTY, DXG_VERTEX_EMPTY, DXG_VERTEX_SLOT(default_false_10005eb0), \
    DXG_VERTEX_EMPTY, DXG_VERTEX_EMPTY, DXG_VERTEX_EMPTY, DXG_VERTEX_SLOT(default_one_word_10027a10), \
    DXG_VERTEX_SLOT(default_true_10005ef0), DXG_VERTEX_SLOT(default_three_words_1001d570), \
    DXG_VERTEX_SLOT(default_three_words_1001d570), DXG_VERTEX_SLOT(default_two_words_10033440), \
    DXG_VERTEX_EMPTY, DXG_VERTEX_EMPTY, DXG_VERTEX_SLOT(default_true_10005ef0), DXG_VERTEX_EMPTY
const void* const plain_vertex_base_archive_1009a044[2]{DXG_VERTEX_ARCHIVE};
const void* const plain_vertex_base_root_1009a0c8[22]{
    DXG_VERTEX_PURE, DXG_VERTEX_SLOT(delete_plain_vertex_base_100332c0), DXG_VERTEX_PURE, DXG_VERTEX_ROOT_COMMON,
    DXG_VERTEX_PURE, DXG_VERTEX_PURE, DXG_VERTEX_PURE, DXG_VERTEX_PURE,
};
const PlainVertexTables plain_vertex_tables_1009a060{
    {DXG_VERTEX_ARCHIVE},
    {DXG_VERTEX_SLOT(get_plain_vertex_name_100332f0), DXG_VERTEX_SLOT(delete_plain_vertex_10033300),
     DXG_VERTEX_SLOT(finish_plain_vertex_10019f30), DXG_VERTEX_ROOT_COMMON,
     DXG_VERTEX_SLOT(draw_plain_vertex_1002eaf0), DXG_VERTEX_SLOT(draw_projected_plain_vertex_1002ec50),
     DXG_VERTEX_SLOT(draw_uncolored_plain_vertex_1002ed00), DXG_VERTEX_SLOT(add_plain_vertex_coordinates_1002f320)},
    {DXG_VERTEX_SLOT(reset_plain_vertex_device_1002f470), DXG_VERTEX_SLOT(map_plain_vertex_device_1002f490)},
};
#undef DXG_VERTEX_ROOT_COMMON
#undef DXG_VERTEX_EMPTY
#undef DXG_VERTEX_PURE
#undef DXG_VERTEX_ARCHIVE
#undef DXG_VERTEX_SLOT

PlainVertexList* construct_plain_vertex_list(void* storage, bool alternate) {
    auto* const self = ::new (storage) PlainVertexList;
    self->references = 1;
    if (!alternate) self->methods = dxg_compiled_root_table_10097670;
    self->archive = dxg_abstract_archive_table_10097730;
    self->flags = 0;
    for (auto& component : self->bounds.minimum) component = 0;
    for (auto& component : self->bounds.maximum) component = 0;
    self->bounds.valid = 0;
    self->count = 0;
    self->static_bytes = 0;
    self->methods = plain_vertex_base_root_1009a0c8;
    self->archive = plain_vertex_base_archive_1009a044;
    auto& observer = self->observer;
    auto* const head = dxg_context_device_observers_100b6be8;
    observer.next = nullptr;
    observer.previous = nullptr;
    observer.methods = portal_tables_100978e0.observer_base;
    if (head) write_portal_observer_link(head, offsetof(PortalObserver, previous), &observer);
    observer.previous = nullptr;
    observer.next = head;
    dxg_context_device_observers_100b6be8 = &observer;
    observer.methods = plain_vertex_tables_1009a060.observer;
    self->vertices = nullptr;
    self->format = 0;
    self->stride = 0;
    self->coordinate_count = 0;
    self->color = 0;
    self->methods = plain_vertex_tables_1009a060.root;
    self->archive = plain_vertex_tables_1009a060.archive;
    return self;
}

void include_point_bound_10026a40(PointBounds& bounds, const float (&position)[3]) {
    if (!bounds.valid) {
        bounds.valid = 1;
        std::memcpy(bounds.maximum, position, sizeof position);
        std::memcpy(bounds.minimum, position, sizeof position);
        return;
    }
    for (unsigned i = 0; i != 3; ++i) {
        const auto value = static_cast<long double>(position[i]);
        if (value > bounds.maximum[i]) std::memcpy(bounds.maximum + i, position + i, sizeof(float));
        if (value < bounds.minimum[i]) std::memcpy(bounds.minimum + i, position + i, sizeof(float));
    }
}

const volatile double* plain_vertex_plane(const void* descriptor, unsigned offset) {
    return read_field<const volatile double*>(descriptor, offset);
}

void write_plain_vertex_component(Byte* destination, const volatile double* plane, Word i) {
    *reinterpret_cast<volatile float*>(destination) = static_cast<float>(static_cast<long double>(plane[i]));
}

void write_plain_vertex_pair(Byte* destination, const void* descriptor, unsigned offset,
                             std::int32_t lane, Word i) {
    const auto* const first = plain_vertex_plane(descriptor, offset);
    if (!first) return;
    auto* const output = destination + 8 * lane;
    write_plain_vertex_component(output, first, i);
    write_plain_vertex_component(output + 4, plain_vertex_plane(descriptor, offset + 4), i);
}

void* build_plain_vertex_list(void* descriptor, bool alternate, Byte reserve_surface) {
    auto* const storage = allocate_plain_vertex_bytes(sizeof(PlainVertexList));
    if (!storage) return nullptr;
    auto* const self = construct_plain_vertex_list(storage, alternate);
    self->count = read_field<Word>(descriptor, 0x70);
    Word channels = 0;
    if (!alternate) {
        for (auto& coordinate : self->coordinates) coordinate = -1;
        if (reserve_surface) self->coordinates[8] = channels++;
        if (plain_vertex_plane(descriptor, 0x60))
            self->coordinates[5] = channels++;
        else if (plain_vertex_plane(descriptor, 0x40))
            self->coordinates[0] = channels++;
        if (plain_vertex_plane(descriptor, 0x10)) self->coordinates[2] = channels++;
        if (plain_vertex_plane(descriptor, 0x50)) self->coordinates[4] = channels++;
        if (plain_vertex_plane(descriptor, 0x20)) self->coordinates[7] = channels++;
        if (plain_vertex_plane(descriptor, 0x30)) self->coordinates[3] = channels++;
    }
    self->stride = 0x1c + 8 * channels;
    self->coordinate_count = channels;
    self->format = 0x52 | (channels << 8);
    auto* const vertices = allocate_plain_vertex_bytes(self->count * self->stride);
    if (vertices) {
        self->bounds.valid = 0;
        auto* destination = vertices;
        for (std::int32_t i = 0; i < read_field<std::int32_t>(descriptor, 0x70); ++i, destination += self->stride) {
            const volatile float x = static_cast<float>(static_cast<long double>(plain_vertex_plane(descriptor, 0x74)[i]));
            const volatile float y = static_cast<float>(static_cast<long double>(plain_vertex_plane(descriptor, 0x78)[i]));
            const volatile float z = static_cast<float>(static_cast<long double>(plain_vertex_plane(descriptor, 0x7c)[i]));
            const float position[]{x, y, z};
            include_point_bound_10026a40(self->bounds, position);
            std::memcpy(destination, position, sizeof position);
            if (const auto* const normal_x = plain_vertex_plane(descriptor, 0x84)) {
                write_plain_vertex_component(destination + 0x0c, normal_x, i);
                write_plain_vertex_component(destination + 0x10, plain_vertex_plane(descriptor, 0x88), i);
                write_plain_vertex_component(destination + 0x14, plain_vertex_plane(descriptor, 0x8c), i);
            } else {
                constexpr float normal[]{1, 0, 0};
                std::memcpy(destination + 0x0c, normal, sizeof normal);
            }
            std::memcpy(destination + 0x18, &self->color, sizeof self->color);
            if (channels) {
                auto* const coordinates = destination + 0x1c;
                write_plain_vertex_pair(coordinates, descriptor, 0x10, self->coordinates[2], i);
                write_plain_vertex_pair(coordinates, descriptor, 0x50, self->coordinates[4], i);
                write_plain_vertex_pair(coordinates, descriptor, 0x20, self->coordinates[7], i);
                write_plain_vertex_pair(coordinates, descriptor, 0x30, self->coordinates[3], i);
                if (plain_vertex_plane(descriptor, 0x60))
                    write_plain_vertex_pair(coordinates, descriptor, 0x60, self->coordinates[5], i);
                else
                    write_plain_vertex_pair(coordinates, descriptor, 0x40, self->coordinates[0], i);
            }
        }
        if (!alternate && plain_vertex_plane(descriptor, 0x84)) self->flags |= 1;
        self->vertices = vertices;
        const Word bytes = read_field<Word>(descriptor, 0x70) * self->stride;
        // The native second allocation goes straight to the copy, without an unwind.
        self->working_vertices = allocate_plain_vertex_bytes(bytes);
        const Word copy_bytes = read_field<Word>(descriptor, 0x70) * self->stride;
        if (copy_bytes) std::memcpy(self->working_vertices, vertices, copy_bytes);
        auto* const observer = &self->observer;
        if (read_method<Word (__thiscall*)(void*)>(observer, 4)(observer) == 1) return self;
    }
    release_node_100073d0(self);
    return nullptr;
}
}

Byte* __cdecl expand_dxg_vertex_coordinates_1002e300(const Byte* source, Word stride, Word count,
                                                     std::int32_t offset) {
    return insert_plain_vertex_coordinates_1002e300(source, stride, count, offset);
}

void __cdecl include_dxg_vertex_bound_10026a40(void* bounds, const float (&position)[3]) {
    include_point_bound_10026a40(*static_cast<PointBounds*>(bounds), position);
}

void __fastcall destroy_dxg_vertex_base_1002e1e0(void* object) {
    auto* const bytes = static_cast<Byte*>(object);
    auto& static_bytes = *reinterpret_cast<Word*>(bytes + offsetof(PlainVertexList, static_bytes));
    const auto remaining = dxg_static_vertex_bytes_100b6bec - static_bytes;
    *reinterpret_cast<MethodTable volatile*>(bytes + offsetof(PlainVertexList, archive)) = plain_vertex_base_archive_1009a044;
    dxg_static_vertex_bytes_100b6bec = remaining;
    static_bytes = 0;
    *reinterpret_cast<MethodTable volatile*>(bytes + offsetof(PlainVertexList, methods)) = dxg_compiled_root_table_10097670;
}

Word __fastcall upload_dxg_static_vertex_list_1002e9b0(
    void* root, void*, void* capture, const Byte* vertices, Word format, Word stride, Word count) {
    const Word bytes = stride * count;
    if (!select_dxg_static_vertices_100531c0(stride, format, 0x800)) return 0;
    upload_dxg_static_vertices_10053240(vertices, count);
    capture_dxg_static_vertices_100532d0(capture);
    auto& static_bytes = *reinterpret_cast<Word*>(static_cast<Byte*>(root) + offsetof(PlainVertexList, static_bytes));
    const auto total = dxg_static_vertex_bytes_100b6bec;
    static_bytes += bytes;
    dxg_static_vertex_bytes_100b6bec = total + bytes;
    return 1;
}

void* __fastcall construct_dxg_vertex_base_10033360(void* root) {
    auto* const bytes = static_cast<Byte*>(root);
    auto& archive = *reinterpret_cast<MethodTable volatile*>(bytes + offsetof(PlainVertexList, archive));
    *reinterpret_cast<Word*>(bytes + offsetof(PlainVertexList, references)) = 1;
    archive = dxg_abstract_archive_table_10097730;
    std::memset(bytes + offsetof(PlainVertexList, flags), 0, sizeof(Word) + 6 * sizeof(float));
    bytes[offsetof(PlainVertexList, bounds) + offsetof(PointBounds, valid)] = 0;
    *reinterpret_cast<Word*>(bytes + offsetof(PlainVertexList, count)) = 0;
    *reinterpret_cast<Word*>(bytes + offsetof(PlainVertexList, static_bytes)) = 0;
    *reinterpret_cast<MethodTable volatile*>(bytes + offsetof(PlainVertexList, methods)) = plain_vertex_base_root_1009a0c8;
    archive = plain_vertex_base_archive_1009a044;
    return root;
}

void* __cdecl build_dxg_descriptor_1002ed90(void* source, Word, Word reserve_surface) {
    return build_plain_vertex_list(source, false, static_cast<Byte>(reserve_surface));
}

void* __cdecl build_dxg_alternate_1002f130(void* source, Word) {
    return build_plain_vertex_list(source, true, 0);
}

namespace {
using TrackDetailPoint = float[3];

struct TrackDetailSample {
    Byte prefix[0x20];
    float height;
    Byte suffix[0x34];
};

struct TrackDetailVertex {
    TrackDetailPoint position;
    TrackDetailPoint normal;
    Word color;
    float u, v;
};

struct CompiledTrackDetail {
    MethodTable volatile methods;
    Word references;
    MethodTable volatile archive;
    PointBounds bounds;
    void* texture;
    TrackDetailVertex* vertices;
    Word count;
};

NR_ASSERT_LAYOUT_32((sizeof(TrackDetailSample) == 0x58 && offsetof(TrackDetailSample, height) == 0x20), "");
NR_ASSERT_LAYOUT_32((sizeof(TrackDetailVertex) == 0x24 && offsetof(TrackDetailVertex, normal) == 0x0c &&
              offsetof(TrackDetailVertex, color) == 0x18 && offsetof(TrackDetailVertex, u) == 0x1c), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledTrackDetail) == 0x34 && offsetof(CompiledTrackDetail, archive) == 8 &&
              offsetof(CompiledTrackDetail, bounds) == 0x0c && offsetof(CompiledTrackDetail, texture) == 0x28 &&
              offsetof(CompiledTrackDetail, vertices) == 0x2c && offsetof(CompiledTrackDetail, count) == 0x30), "");

struct TrackDetailTables {
    const void* archive[2];
    const void* root[2];
};
NR_ASSERT_LAYOUT_32((sizeof(TrackDetailTables) == 0x10 && offsetof(TrackDetailTables, root) == 8), "");
extern const TrackDetailTables track_detail_tables_1009aac8;

const char* __fastcall get_track_detail_name_1004a680() { return "CompiledTSD"; }

// 1004A6B0 invokes 100496A0 before testing the scalar-delete flag.
CompiledTrackDetail* __fastcall delete_track_detail_1004a6b0(CompiledTrackDetail* self, void*, Word flags) {
    auto* const texture = self->texture;
    self->methods = track_detail_tables_1009aac8.root;
    self->archive = track_detail_tables_1009aac8.archive;
    if (texture) release_node_100073d0(texture);
    if (self->vertices) ::_memFree(self->vertices);
    self->texture = nullptr;
    self->vertices = nullptr;
    self->count = 0;
    self->methods = dxg_compiled_root_table_10097670;
    if (flags & 1u) ::_memFree(self);
    return self;
}

const TrackDetailTables track_detail_tables_1009aac8{
    {reinterpret_cast<const void*>(retain_node_archive_1004a690),
     reinterpret_cast<const void*>(release_node_archive_1004a6a0)},
    {reinterpret_cast<const void*>(get_track_detail_name_1004a680),
     reinterpret_cast<const void*>(delete_track_detail_1004a6b0)},
};

CompiledTrackDetail* construct_track_detail_10049660(void* storage) {
    auto* const self = ::new (storage) CompiledTrackDetail;
    self->references = 1;
    self->archive = dxg_abstract_archive_table_10097730;
    for (auto& value : self->bounds.minimum) value = 0;
    for (auto& value : self->bounds.maximum) value = 0;
    self->bounds.valid = 0;
    self->texture = nullptr;
    self->vertices = nullptr;
    self->count = 0;
    self->methods = track_detail_tables_1009aac8.root;
    self->archive = track_detail_tables_1009aac8.archive;
    return self;
}

// The three cdecl surface callbacks are direct fields installed by 1000DA40.
using TrackDetailProject = void (__cdecl*)(TrackDetailSample*, const TrackDetailPoint*);
using TrackDetailCenter = Word (__cdecl*)(float*, float*, float*, float*, float*, float*, float*,
                                          float*, float*, float*, float*, float, float, Word);
using TrackDetailNormal = Word (__cdecl*)(float*, float*, float*, float*, float*, float*, float*,
                                          float*, float*, float*, float*, float*, float*, float, float, float, Word);

void project_track_detail_corners(const void* source, PointBounds& bounds, TrackDetailPoint (&corners)[4],
                                  float& scratch) {
    using nr2003::core::binding_store_float;
    float lateral, station;
    binding_store_float(&lateral, read_field<double>(source, 0x18));
    binding_store_float(&station, read_field<double>(source, 0x10));
    TrackDetailPoint center;
    read_field<TrackDetailCenter>(dxg_active_renderer_100b5aa0, 8)(
        &center[0], &center[1], &center[2], &scratch, &scratch, &scratch, &scratch, &scratch, &scratch, &scratch,
        &scratch, station, lateral, 0);

    float left, bottom, right, top;
    binding_store_float(&left, static_cast<long double>(read_field<double>(source, 0x28)) * -0.5L);
    binding_store_float(&bottom, static_cast<long double>(read_field<double>(source, 0x20)) * -0.5L);
    binding_store_float(&right, static_cast<long double>(read_field<double>(source, 0x28)) * 0.5L);
    binding_store_float(&top, static_cast<long double>(read_field<double>(source, 0x20)) * 0.5L);
    const auto cosine = nr2003::core::binding_cos(read_field<double>(source, 0x30));
    const auto sine = nr2003::core::binding_sin(read_field<double>(source, 0x30));
    for (unsigned i = 0; i != 4; ++i) {
        const float x = (i == 0 || i == 3) ? left : right;
        const float y = i < 2 ? bottom : top;
        const auto rotated_y = sine * x + cosine * y;
        const auto rotated_x = cosine * x - sine * y;
        auto& corner = corners[i];
        binding_store_float(&corner[0], rotated_x + center[0]);
        binding_store_float(&corner[1], rotated_y + center[1]);
        std::memcpy(&corner[2], &center[2], sizeof(float));
    }

    TrackDetailSample sample;
    for (auto& corner : corners) {
        read_field<TrackDetailProject>(dxg_active_renderer_100b5aa0, 4)(&sample, &corner);
        std::memcpy(&corner[2], &sample.height, sizeof(float));
        include_point_bound_10026a40(bounds, corner);
    }
}
}

// 100496F0. Drape four corners, then pack the strip and take its texture reference.
void* __cdecl build_dxg_descriptor_100496f0(void* source, Word, Word) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledTrackDetail)) || !storage) return nullptr;
    auto* const self = construct_track_detail_10049660(storage);
    if (read_field<void*>(source, 0x0c) && read_field<const double*>(source, 0x38) &&
        read_field<const double*>(source, 0x3c)) {
        TrackDetailPoint corners[4];
        float scratch;
        project_track_detail_corners(source, self->bounds, corners, scratch);

        void* vertices;
        if (::_memAlloc(&vertices, 4 * sizeof(TrackDetailVertex)) && vertices) {
            self->vertices = static_cast<TrackDetailVertex*>(vertices);
            constexpr unsigned strip_order[]{0, 1, 3, 2};
            for (unsigned row = 0; row != 4; ++row) {
                auto& vertex = self->vertices[row];
                std::memcpy(vertex.position, corners[strip_order[row]], sizeof(TrackDetailPoint));
                read_field<TrackDetailNormal>(dxg_active_renderer_100b5aa0, 0x0c)(
                    &scratch, &scratch, &scratch, &scratch, &scratch, &scratch,
                    &vertex.normal[0], &vertex.normal[1], &vertex.normal[2], &scratch, &scratch, &scratch, &scratch,
                    vertex.position[0], vertex.position[1], vertex.position[2], 0);
            }

            const auto* const u = read_field<const double*>(source, 0x38);
            self->count = 4;
            for (unsigned corner = 0; corner != 4; ++corner) {
                auto& vertex = self->vertices[strip_order[corner]];
                nr2003::core::binding_store_float(&vertex.u, u[corner]);
                const auto* const v = read_field<const double*>(source, 0x3c);
                nr2003::core::binding_store_float(&vertex.v, v[corner]);
                vertex.color = 0xffffffffu;
            }

            if (auto* const appearance = acquire_dxg_resource_reader_10007060(read_field<void*>(source, 0x0c), 1, 0)) {
                auto* const view = static_cast<Byte*>(appearance) + 0x34;
                using GetTexture = Word (__thiscall*)(void*, void**);
                read_method<GetTexture>(view, 4)(view, &storage);
                release_node_100073d0(appearance);
                self->texture = storage ? reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(storage) - 0x34)
                                        : nullptr;
                if (self->texture) return self;
            }
        }
    }
    release_node_100073d0(self);
    return nullptr;
}
void* __fastcall construct_dxg_shape_material_reference_1001a030(void* storage) {
    return construct_material_reference_1001a030(storage);
}
}
