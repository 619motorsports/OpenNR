#include "../platform/msvc_alias.h"
#include "rendserv_descriptor_registry.h"
#include "rendserv_renderer_state.h"
#include "../core/x87_trig.h"
#include "../runtime/rts_startup.h"

#include <cstring>
#include <new>

NR_ASSERT_X87_80();

class RBNodeBase {
public:
    __declspec(dllimport) void __thiscall Remove(RBNodeBase*);
};

namespace nr::graphics {

using SceneExitCallback = void (__cdecl*)();
extern "C" SceneExitCallback __cdecl rendserv_append_exit_10029169(SceneExitCallback);
extern "C" void __cdecl rendserv_noop_10004e10();
extern "C" void __cdecl rendserv_pure_call_10029160();
extern "C" void __fastcall rendserv_ignore_word_10026f50(void*, void*, std::uint32_t);
extern "C" void __fastcall rendserv_control_retain_secondary_10014280(void*);
extern "C" bool __fastcall rendserv_control_release_secondary_10014290(void*);
extern "C" std::uint32_t __fastcall rendserv_publish_scene_name_10012f70(void*, void*, const char*, void*);
extern "C" void* volatile rendserv_active_scene_bundle_10042ad4;
extern "C" RendservRefCounted* __cdecl rendserv_compile_appearance_100150d0(void*);

namespace {

using Word = std::uint32_t;
using Table = const void* const*;

struct CompiledRoot {
    RendservRefCounted ref;
    Table volatile archive;
    Word flags;
    Word bounds[6];
    std::uint8_t bounds_valid;
    std::byte padding[3];
};

struct CompiledShape {
    CompiledRoot common;
    RendservRefCounted* child;
    RendservRefCounted* source;
};

struct CompiledTriangles {
    CompiledRoot common;
    Word state[5];
};

struct VertexListLink {
    Table volatile table;
    VertexListLink* volatile older;
    VertexListLink* volatile newer;
};

struct CompiledVertexList {
    CompiledRoot common;
    Word state_2c;
    Word byte_count;
    std::byte untouched[0x20];
    VertexListLink link;
};

template<std::size_t N>
struct VertexListStorage {
    CompiledVertexList object;
    Word data[N];
};

NR_ASSERT_LAYOUT_32((sizeof(CompiledRoot) == 0x2c && offsetof(CompiledRoot, archive) == 8 &&
              offsetof(CompiledRoot, flags) == 0xc && offsetof(CompiledRoot, bounds) == 0x10 &&
              offsetof(CompiledRoot, bounds_valid) == 0x28), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledShape) == 0x34 && offsetof(CompiledShape, child) == 0x2c &&
              offsetof(CompiledShape, source) == 0x30), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledTriangles) == 0x40 && offsetof(CompiledTriangles, state) == 0x2c), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledVertexList) == 0x60 && offsetof(CompiledVertexList, byte_count) == 0x30 &&
              offsetof(CompiledVertexList, link) == 0x54 && sizeof(VertexListLink) == 0x0c), "");
NR_ASSERT_LAYOUT_32((sizeof(VertexListStorage<5>) == 0x74 && sizeof(VertexListStorage<8>) == 0x80 &&
              sizeof(VertexListStorage<9>) == 0x84), "");

template<class T>
T* allocate_compiled() {
    void* storage = nullptr;
    if (static_cast<int>(::_memAlloc(&storage, sizeof(T))) == 0 || !storage) return nullptr;
    return ::new (storage) T;
}

void initialize_root(CompiledRoot& root, Table tables) {
    root.ref.references = 1;
    root.flags = 0;
    for (auto& word : root.bounds) word = 0;
    root.bounds_valid = 0;
    root.ref.table = tables + 2;
    root.archive = tables;
}

#define ENTRY(fn) reinterpret_cast<const void*>(fn)
#define ARCHIVE_ENTRIES ENTRY(rendserv_control_retain_secondary_10014280), \
                        ENTRY(rendserv_control_release_secondary_10014290)
#define INERT_DRAW_ENTRIES ENTRY(rendserv_noop_10004e10), ENTRY(rendserv_noop_10004e10), \
                           ENTRY(rendserv_noop_10004e10), ENTRY(rendserv_noop_10004e10)

void* __fastcall return_self(void* self) { return self; }
Word __fastcall accept_word(void*, void*, Word) { return 1; }
Word __fastcall accept_link() { return 1; }

using ArchiveMethod = void (__thiscall*)(void*);
void call_archive(RendservRefCounted* object, unsigned slot) {
    auto* const view = reinterpret_cast<std::byte*>(object) + offsetof(CompiledRoot, archive);
    auto const table = *reinterpret_cast<Table volatile*>(view);
    reinterpret_cast<ArchiveMethod>(const_cast<void*>(table[slot]))(view);
}

void call_setup(RendservRefCounted* object, Word argument) {
    using Setup = void (__thiscall*)(RendservRefCounted*, Word);
    reinterpret_cast<Setup>(const_cast<void*>(object->table[7]))(object, argument);
}

const char* __fastcall shape_name() { return "CompiledShape"; } // 10016D80
const char* __fastcall material_ref_name() { return "CompiledMaterialRef"; } // 1000F490

extern const void* const shape_tables_10034e84[10];
extern const void* const material_ref_tables_10034ad0[11];

CompiledShape* __fastcall delete_shape_10016d90(CompiledShape* shape, void*, Word flags) {
    auto* const child = shape->child;
    shape->common.ref.table = shape_tables_10034e84 + 2;
    shape->common.archive = shape_tables_10034e84;
    rendserv_ref_release_10005260(child);
    shape->child = nullptr;
    shape->source = nullptr;
    shape->common.ref.table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(shape);
    return shape;
}

CompiledShape* __fastcall delete_material_ref_1000f4a0(CompiledShape* ref, void*, Word flags) {
    ref->common.ref.table = material_ref_tables_10034ad0 + 2;
    ref->common.archive = material_ref_tables_10034ad0;
    if (auto* const source = ref->source) call_archive(source, 1);
    if (auto* const child = ref->child) call_archive(child, 1);
    ref->source = nullptr;
    ref->child = nullptr;
    ref->common.ref.table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(ref);
    return ref;
}

CompiledShape* allocate_material_ref_1000f440() {
    auto* const ref = allocate_compiled<CompiledShape>();
    if (!ref) return nullptr;
    initialize_root(ref->common, material_ref_tables_10034ad0);
    ref->child = nullptr;
    ref->source = nullptr;
    return ref;
}

void copy_material_bounds(CompiledShape& ref, const void* bounds) {
    // The seventh word includes the valid byte and its padding.
    std::memcpy(reinterpret_cast<std::byte*>(&ref.common) + offsetof(CompiledRoot, bounds), bounds, 0x1c);
}

CompiledShape* __fastcall make_material_ref_1000f1a0(CompiledShape* shape) {
    auto* const ref = allocate_material_ref_1000f440();
    if (!ref) {
        // A null finalizer result must consume the transferred reference.
        rendserv_ref_release_10005260(&shape->common.ref);
        return nullptr;
    }
    ref->source = &shape->common.ref;
    copy_material_bounds(*ref, reinterpret_cast<const std::byte*>(&shape->common) + offsetof(CompiledRoot, bounds));
    ref->common.flags = shape->common.flags;
    ref->child = shape->child;
    call_archive(ref->child, 0);
    return ref;
}

void __fastcall shape_setup_10016d70(CompiledShape* shape, void*, Word argument) {
    if (auto* const child = shape->child) call_setup(child, argument);
}

void __fastcall material_ref_setup_1000f480(CompiledShape* ref, void*, Word argument) {
    if (auto* const source = ref->source) call_setup(source, argument);
}

const void* const shape_tables_10034e84[]{
    ARCHIVE_ENTRIES, ENTRY(shape_name), ENTRY(delete_shape_10016d90), ENTRY(make_material_ref_1000f1a0),
    INERT_DRAW_ENTRIES, ENTRY(shape_setup_10016d70),
};

const void* const material_ref_tables_10034ad0[]{
    ARCHIVE_ENTRIES, ENTRY(material_ref_name), ENTRY(delete_material_ref_1000f4a0), ENTRY(return_self),
    INERT_DRAW_ENTRIES, ENTRY(material_ref_setup_1000f480), ENTRY(rendserv_noop_10004e10),
};

RendservRefCounted* __cdecl compile_shape_10014fe0(void* descriptor) {
    void* child_descriptor;
    std::memcpy(&child_descriptor, static_cast<std::byte*>(descriptor) + 0xc, sizeof child_descriptor);
    auto* const child = rendserv_compile_descriptor_10005130(child_descriptor);
    if (!child) return nullptr;
    auto* const shape = allocate_compiled<CompiledShape>();
    if (!shape) {
        rendserv_ref_release_10005260(child);
        return nullptr;
    }
    Word flags;
    std::memcpy(&flags, reinterpret_cast<const std::byte*>(child) + offsetof(CompiledRoot, flags),
                sizeof flags);
    initialize_root(shape->common, shape_tables_10034e84);
    shape->child = child;
    shape->source = nullptr;
    shape->common.flags = flags;
    return &shape->common.ref;
}

// 10016D20 jumps to 100150B0, which unconditionally returns null.
RendservRefCounted* __cdecl compile_geometry_100150b0(void*) { return nullptr; }

const char* __fastcall tri_list_name() { return "CompiledTriList"; } // 10017070
const char* __fastcall tri_strip_name() { return "CompiledTriStrip"; } // 100170B0
const char* __fastcall tri_fan_name() { return "CompiledTriFan"; } // 100170F0

extern const void* const tri_list_tables_10035094[11];
extern const void* const tri_strip_tables_100350c0[11];
extern const void* const tri_fan_tables_100350ec[11];

template<const void* const* Tables>
CompiledTriangles* __fastcall delete_triangles(CompiledTriangles* triangles, void*, Word flags) {
    // The native deleting entries restore their own archive table, then the base root table.
    triangles->common.archive = Tables;
    triangles->common.ref.table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(triangles);
    return triangles;
}

#define TRIANGLE_ENTRIES(name, tables) ARCHIVE_ENTRIES, ENTRY(name), ENTRY(delete_triangles<tables>), \
    ENTRY(return_self), INERT_DRAW_ENTRIES, ENTRY(rendserv_ignore_word_10026f50), ENTRY(rendserv_noop_10004e10)
const void* const tri_list_tables_10035094[]{TRIANGLE_ENTRIES(tri_list_name, tri_list_tables_10035094)};
const void* const tri_strip_tables_100350c0[]{TRIANGLE_ENTRIES(tri_strip_name, tri_strip_tables_100350c0)};
const void* const tri_fan_tables_100350ec[]{TRIANGLE_ENTRIES(tri_fan_name, tri_fan_tables_100350ec)};
#undef TRIANGLE_ENTRIES

template<const void* const* Tables>
RendservRefCounted* __cdecl compile_triangles(void*) {
    auto* const triangles = allocate_compiled<CompiledTriangles>();
    if (!triangles) return nullptr;
    initialize_root(triangles->common, Tables);
    for (auto& word : triangles->state) word = 0;
    return &triangles->common.ref;
}

const char* __fastcall plain_vertex_name() { return "CompiledPlainVertexList"; } // 10016F30
const char* __fastcall spanning_vertex_name() { return "OptimizedSpanningVertexList"; } // 10016F70
const char* __fastcall region_morph_vertex_name() { return "CompiledRegionMorphVertexList"; } // 10017030

VertexListLink* volatile vertex_list_head_10042bb4;
volatile Word vertex_list_bytes_10042bb8;

const void* const vertex_base_archive_10034f50[]{ARCHIVE_ENTRIES};
const void* const vertex_base_link_10034f8c[]{ENTRY(rendserv_pure_call_10029160)};

CompiledVertexList* __fastcall delete_vertex_list(CompiledVertexList* list, void*, Word flags) {
    auto& link = list->link;
    auto* const older = link.older;
    link.table = vertex_base_link_10034f8c;
    if (older) older->newer = link.newer;
    if (auto* const newer = link.newer) newer->older = older;
    else vertex_list_head_10042bb4 = older;
    link.older = nullptr;
    link.newer = nullptr;

    const auto remaining = vertex_list_bytes_10042bb8 - list->byte_count;
    list->common.archive = vertex_base_archive_10034f50;
    vertex_list_bytes_10042bb8 = remaining;
    list->byte_count = 0;
    list->common.ref.table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(list);
    return list;
}

#define VERTEX_ENTRIES(name) ENTRY(accept_link), ARCHIVE_ENTRIES, ENTRY(name), ENTRY(delete_vertex_list), \
    ENTRY(return_self), INERT_DRAW_ENTRIES, ENTRY(rendserv_ignore_word_10026f50), \
    ENTRY(rendserv_ignore_word_10026f50), ENTRY(accept_word)
const void* const plain_vertex_tables_10034f58[]{VERTEX_ENTRIES(plain_vertex_name)};
const void* const spanning_vertex_tables_10034fb8[]{VERTEX_ENTRIES(spanning_vertex_name), ENTRY(accept_word)};
const void* const region_morph_vertex_tables_10035060[]{VERTEX_ENTRIES(region_morph_vertex_name)};
#undef VERTEX_ENTRIES
#undef INERT_DRAW_ENTRIES
#undef ARCHIVE_ENTRIES
#undef ENTRY

template<std::size_t N, const void* const* Tables>
RendservRefCounted* __cdecl compile_vertex_list(void*) {
    auto* const storage = allocate_compiled<VertexListStorage<N>>();
    if (!storage) return nullptr;
    auto& list = storage->object;
    initialize_root(list.common, Tables + 1);
    list.state_2c = 0;
    list.byte_count = 0;
    auto& link = list.link;
    link.table = vertex_base_link_10034f8c;
    link.older = nullptr;
    link.newer = nullptr;
    if (auto* const older = vertex_list_head_10042bb4) older->newer = &link;
    link.older = vertex_list_head_10042bb4;
    vertex_list_head_10042bb4 = &link;
    for (auto& word : storage->data) word = 0;
    link.table = Tables;
    return &list.common.ref;
}

struct AppearanceDescriptor {
    std::byte prefix[8];
    const char* name;
    void* textures[7];
    double colors[3][3];
    double gloss;
    std::byte unused_78[8];
    double opacity;
    Word flags;
};

#pragma pack(push, 1)
struct AppearancePass {
    ServiceRef refs;
    std::uint16_t state_08;
    Word words_0a[9];
    std::byte untouched_2e[0x18];
    std::uint8_t state_46;
    std::byte untouched_47[0x40];
    std::uint8_t state_87;
};

struct AppearanceDualPass {
    AppearancePass common;
    std::byte untouched_88[0x18];
};

struct AppearancePassState {
    Word flags;
    Word stages;
    std::uint8_t additive;
    std::byte untouched_09[3];
    Word first;
    Word second;
};

struct AppearanceMaterial {
    ServiceRef refs;
    AppearancePass* passes[5];
    Word pass_count;
    Word texture_mask;
    AppearancePassState states[5];
    float colors[3][4];
    float opacity;
    float gloss;
    Word flags;
    Word blend;
    std::byte untouched_c8[3];
};
#pragma pack(pop)

struct CompiledAppearance {
    CompiledRoot common;
    Table volatile named;
    Word kind;
    Table volatile texture_view;
    RendservRefCounted* volatile textures[8];
    AppearanceMaterial* volatile material;
};

NR_ASSERT_LAYOUT_32((offsetof(AppearanceDescriptor, textures) == 0xc &&
              offsetof(AppearanceDescriptor, colors) == 0x28 &&
              offsetof(AppearanceDescriptor, gloss) == 0x70 &&
              offsetof(AppearanceDescriptor, opacity) == 0x80 &&
              offsetof(AppearanceDescriptor, flags) == 0x88), "");
NR_ASSERT_LAYOUT_32((sizeof(AppearancePass) == 0x88 && sizeof(AppearanceDualPass) == 0xa0 &&
              offsetof(AppearancePass, words_0a) == 0xa && offsetof(AppearancePass, state_46) == 0x46), "");
NR_ASSERT_LAYOUT_32((sizeof(AppearancePassState) == 0x14 && offsetof(AppearancePassState, first) == 0xc), "");
NR_ASSERT_LAYOUT_32((sizeof(AppearanceMaterial) == 0xcb && offsetof(AppearanceMaterial, passes) == 8 &&
              offsetof(AppearanceMaterial, pass_count) == 0x1c &&
              offsetof(AppearanceMaterial, states) == 0x24 && offsetof(AppearanceMaterial, colors) == 0x88 &&
              offsetof(AppearanceMaterial, opacity) == 0xb8 && offsetof(AppearanceMaterial, blend) == 0xc4), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledAppearance) == 0x5c && offsetof(CompiledAppearance, named) == 0x2c &&
              offsetof(CompiledAppearance, texture_view) == 0x34 &&
              offsetof(CompiledAppearance, textures) == 0x38 && offsetof(CompiledAppearance, material) == 0x58), "");

struct AppearanceLinks {
    Word color;
    AppearanceLinks* parent;
    AppearanceLinks* left;
    AppearanceLinks* right;
};

struct AppearanceNode {
    AppearanceLinks links;
    AppearanceMaterial* key;
    AppearanceMaterial* material;
};

struct AppearanceCache {
    Word count;
    AppearanceLinks end;
};

NR_ASSERT_LAYOUT_32((sizeof(AppearanceLinks) == 0x10 && offsetof(AppearanceLinks, left) == 8 &&
              sizeof(AppearanceCache) == 0x14 && offsetof(AppearanceCache, end) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(AppearanceNode) == 0x18 && offsetof(AppearanceNode, key) == 0x10), "");

AppearanceCache appearance_cache_10042b3c;
volatile std::uint8_t appearance_exit_guard_10042ae8;
volatile std::uint8_t appearance_node_guard_100573ba;
RendservDescriptorRegistration appearance_descriptor_10042b0c;

AppearanceNode& appearance_node(AppearanceLinks& links) { return reinterpret_cast<AppearanceNode&>(links); }

// 100160B0. The cache ignores texture identity, but not which slots are present.
bool material_less(const AppearanceMaterial& a, const AppearanceMaterial& b) {
    if (a.texture_mask != b.texture_mask) return a.texture_mask < b.texture_mask;
    if (a.opacity < b.opacity) return true;
    if (a.opacity > b.opacity) return false;
    if (a.gloss < b.gloss) return true;
    if (a.gloss > b.gloss) return false;
    if (a.blend != b.blend) return a.blend < b.blend;
    if (a.flags != b.flags) return static_cast<std::int32_t>(a.flags) < static_cast<std::int32_t>(b.flags);
    return std::memcmp(a.colors, b.colors, sizeof a.colors) < 0;
}

AppearanceLinks* find_appearance_material(const AppearanceMaterial& key) {
    auto& cache = appearance_cache_10042b3c;
    if (!cache.count) return &cache.end;
    auto* bound = &cache.end;
    for (auto* next = cache.end.left; next;) {
        if (material_less(*appearance_node(*next).key, key)) {
            next = next->right;
        } else {
            bound = next;
            next = next->left;
        }
    }
    return bound != &cache.end && !material_less(key, *appearance_node(*bound).key) ? bound : &cache.end;
}

void rotate_appearance(AppearanceLinks& node, bool left) {
    auto* const pivot = left ? node.right : node.left;
    auto*& child = left ? node.right : node.left;
    auto*& inner = left ? pivot->left : pivot->right;
    child = inner;
    if (child) child->parent = &node;
    auto* const parent = node.parent;
    pivot->parent = parent;
    (parent->left == &node ? parent->left : parent->right) = pivot;
    inner = &node;
    node.parent = pivot;
}

void fix_appearance_insert(AppearanceLinks& end, AppearanceLinks* node) {
    while (node->parent != &end && node->parent->color == 1) {
        auto* parent = node->parent;
        auto* const grand = parent->parent;
        const bool left = parent == grand->left;
        auto* const uncle = left ? grand->right : grand->left;
        if (uncle && uncle->color == 1) {
            parent->color = 0;
            uncle->color = 0;
            grand->color = 1;
            node = grand;
        } else {
            if (node == (left ? parent->right : parent->left)) {
                node = parent;
                rotate_appearance(*node, left);
                parent = node->parent;
            }
            parent->color = 0;
            grand->color = 1;
            rotate_appearance(*grand, !left);
        }
    }
    end.left->color = 0;
}

void register_appearance_node_exit_once() {
    const auto guard = appearance_node_guard_100573ba;
    if (guard & 1u) return;
    appearance_node_guard_100573ba = static_cast<std::uint8_t>(guard | 1u);
    rendserv_append_exit_10029169(rendserv_noop_10004e10);
}

void free_appearance_nodes_10017430(AppearanceLinks* node, bool count_node) {
    if (auto* const left = node->left) free_appearance_nodes_10017430(left, true);
    auto* const right = node->right;
    node->left = nullptr;
    if (right) free_appearance_nodes_10017430(right, true);
    node->right = nullptr;
    register_appearance_node_exit_once();
    register_appearance_node_exit_once();
    ::_memFree(node); // The cached material is borrowed, not released by the tree.
    if (count_node) --appearance_cache_10042b3c.count;
}

void __cdecl clear_appearance_cache_10014e90() {
    const auto guard = appearance_exit_guard_10042ae8;
    if (guard & 1u) return;
    auto& cache = appearance_cache_10042b3c;
    auto* const root = cache.end.left;
    appearance_exit_guard_10042ae8 = static_cast<std::uint8_t>(guard | 1u);
    if (root) free_appearance_nodes_10017430(root, false);
    cache.end.left = nullptr;
    cache.count = 0;
}

bool insert_appearance_material(AppearanceMaterial& material) {
    register_appearance_node_exit_once();
    auto* const entry = allocate_compiled<AppearanceNode>();
    if (!entry) return false;
    auto& cache = appearance_cache_10042b3c;
    auto* parent = &cache.end;
    auto** link = &parent->left;
    while (*link) {
        parent = *link;
        link = material_less(material, *appearance_node(*parent).key) ? &parent->left : &parent->right;
    }
    entry->links = {1, parent, nullptr, nullptr};
    entry->key = &material;
    entry->material = &material;
    *link = &entry->links;
    fix_appearance_insert(cache.end, &entry->links);
    ++cache.count;
    return true;
}

void erase_appearance_material(const AppearanceMaterial& material) {
    // 10015722 looks up by value, even if the material failed before insertion.
    auto& cache = appearance_cache_10042b3c;
    if (auto* const node = find_appearance_material(material); node != &cache.end) {
        --cache.count;
        reinterpret_cast<RBNodeBase*>(&cache.end)->Remove(reinterpret_cast<RBNodeBase*>(node));
        node->left = nullptr;
        node->right = nullptr;
        node->parent = nullptr;
        register_appearance_node_exit_once();
        ::_memFree(node);
    }
}

AppearanceLinks* first_appearance_node(AppearanceLinks* node) {
    while (node->left) node = node->left;
    return node;
}

AppearanceLinks* next_appearance_node(AppearanceLinks* node) {
    if (node->right) return first_appearance_node(node->right);
    auto* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

extern const void* const appearance_tables_10034ed4[17];
extern const void* const appearance_material_table_10034ec8[3];
extern const void* const appearance_pass_table_10034f30[4];
extern const void* const appearance_dual_pass_table_10034f40[4];

void call_appearance_ref(ServiceRef& object, unsigned slot) {
    using Method = void (__thiscall*)(ServiceRef*);
    reinterpret_cast<Method>(const_cast<void*>(object.table[slot]))(&object);
}

AppearanceMaterial* __fastcall delete_appearance_material_10016e40(AppearanceMaterial* material, void*, Word flags) {
    material->refs.table = appearance_material_table_10034ec8;
    for (Word i = 0; i < material->pass_count; ++i) {
        if (auto* const pass = material->passes[i]) {
            call_appearance_ref(pass->refs, 1);
            material->passes[i] = nullptr;
        }
    }
    material->pass_count = 0;
    material->refs.table = rendserv_ref_base_10034430;
    if (flags & 1u) ::_memFree(material);
    return material;
}

AppearancePass* __fastcall delete_appearance_pass_10016ed0(AppearancePass* pass, void*, Word flags) {
    pass->refs.table = appearance_pass_table_10034f30;
    pass->refs.table = rendserv_ref_base_10034430;
    if (flags & 1u) ::_memFree(pass);
    return pass;
}

void set_appearance_tables(CompiledAppearance& appearance) {
    appearance.common.ref.table = appearance_tables_10034ed4 + 9;
    appearance.common.archive = appearance_tables_10034ed4 + 7;
    appearance.named = appearance_tables_10034ed4 + 6;
    appearance.texture_view = appearance_tables_10034ed4;
}

CompiledAppearance* __fastcall delete_appearance_10016e70(CompiledAppearance* appearance, void*, Word flags) {
    set_appearance_tables(*appearance);
    for (auto& texture : appearance->textures) {
        rendserv_ref_release_10005260(texture);
        texture = nullptr;
    }
    if (auto* const material = appearance->material) {
        if (material->refs.count == 1) erase_appearance_material(*material);
        call_appearance_ref(material->refs, 1);
    }
    appearance->material = nullptr;
    appearance->named = rendserv_control_table_10034b54;
    appearance->common.ref.table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(appearance);
    return appearance;
}

CompiledAppearance& appearance_from_texture_view(void* view) {
    return *reinterpret_cast<CompiledAppearance*>(static_cast<std::byte*>(view) -
                                                  offsetof(CompiledAppearance, texture_view));
}

Word replace_appearance_texture(RendservRefCounted* volatile& slot, void* view) {
    if (!view || !slot) return 0;
    auto* const texture = reinterpret_cast<RendservRefCounted*>(reinterpret_cast<std::uintptr_t>(view) - 0x34);
    call_archive(texture, 0);
    if (auto* const previous = slot) call_archive(previous, 1);
    slot = texture;
    return 1;
}

template<unsigned Index>
Word __fastcall set_appearance_texture(void* view, void*, void* texture) {
    return replace_appearance_texture(appearance_from_texture_view(view).textures[Index], texture);
}

Word __fastcall setup_appearance_texture_100162a0(void* view, void*, void* texture, Word) {
    return replace_appearance_texture(appearance_from_texture_view(view).textures[6], texture);
}

template<unsigned Index>
Word __fastcall get_appearance_texture(void* view, void*, void** output) {
    auto* const root = appearance_from_texture_view(view).textures[Index];
    auto* const image = root ? reinterpret_cast<std::byte*>(root) + 0x34 : nullptr;
    *output = image;
    if (!image) return 0;
    auto const table = *reinterpret_cast<Table volatile*>(image);
    reinterpret_cast<ArchiveMethod>(const_cast<void*>(table[0]))(image);
    return 1;
}

void __fastcall setup_appearance_10015ec0(CompiledAppearance* appearance, void*, Word argument) {
    if (!argument || !appearance->textures[6]) return;
    using Setup = Word (__thiscall*)(void*, Word, Word);
    reinterpret_cast<Setup>(const_cast<void*>(appearance->texture_view[2]))(
        const_cast<Table*>(&appearance->texture_view), argument, 0);
}

CompiledAppearance* __fastcall delete_named_appearance_10017510(void* named, void*, Word flags) {
    auto* const root = static_cast<std::byte*>(named) - offsetof(CompiledAppearance, named);
    return delete_appearance_10016e70(reinterpret_cast<CompiledAppearance*>(root), nullptr, flags);
}

const char* __fastcall appearance_name_10016e30() { return "CompiledAppearance"; }

#define APPEARANCE_ENTRY(fn) reinterpret_cast<const void*>(fn)
const void* const appearance_tables_10034ed4[]{
    APPEARANCE_ENTRY(set_appearance_texture<2>), APPEARANCE_ENTRY(get_appearance_texture<2>),
    APPEARANCE_ENTRY(setup_appearance_texture_100162a0), APPEARANCE_ENTRY(get_appearance_texture<6>),
    APPEARANCE_ENTRY(set_appearance_texture<4>), APPEARANCE_ENTRY(get_appearance_texture<4>),
    APPEARANCE_ENTRY(delete_named_appearance_10017510),
    APPEARANCE_ENTRY(rendserv_control_retain_secondary_10014280),
    APPEARANCE_ENTRY(rendserv_control_release_secondary_10014290),
    APPEARANCE_ENTRY(appearance_name_10016e30), APPEARANCE_ENTRY(delete_appearance_10016e70),
    APPEARANCE_ENTRY(return_self), APPEARANCE_ENTRY(rendserv_noop_10004e10),
    APPEARANCE_ENTRY(rendserv_noop_10004e10), APPEARANCE_ENTRY(rendserv_noop_10004e10),
    APPEARANCE_ENTRY(rendserv_noop_10004e10), APPEARANCE_ENTRY(setup_appearance_10015ec0),
};

const void* const appearance_material_table_10034ec8[]{
    APPEARANCE_ENTRY(rendserv_service_ref_retain_100050f0), APPEARANCE_ENTRY(rendserv_service_ref_release_10005100),
    APPEARANCE_ENTRY(delete_appearance_material_10016e40),
};

const void* const appearance_abstract_texture_table_10034f18[]{
    APPEARANCE_ENTRY(rendserv_pure_call_10029160), APPEARANCE_ENTRY(rendserv_pure_call_10029160),
    APPEARANCE_ENTRY(rendserv_pure_call_10029160), APPEARANCE_ENTRY(rendserv_pure_call_10029160),
    APPEARANCE_ENTRY(rendserv_pure_call_10029160), APPEARANCE_ENTRY(rendserv_pure_call_10029160),
};

const void* const appearance_pass_table_10034f30[]{
    APPEARANCE_ENTRY(rendserv_service_ref_retain_100050f0), APPEARANCE_ENTRY(rendserv_service_ref_release_10005100),
    APPEARANCE_ENTRY(delete_appearance_pass_10016ed0), appearance_abstract_texture_table_10034f18 + 2,
};

const void* const appearance_dual_pass_table_10034f40[]{
    APPEARANCE_ENTRY(rendserv_service_ref_retain_100050f0), APPEARANCE_ENTRY(rendserv_service_ref_release_10005100),
    APPEARANCE_ENTRY(delete_appearance_pass_10016ed0), appearance_dual_pass_table_10034f40,
};
#undef APPEARANCE_ENTRY

// 10015B80, 10015C70 and 10015CC0. These builders allocate and record a pass.
bool add_appearance_pass(AppearanceMaterial& material, Word first, Word flags, bool additive, Word second = 0) {
    AppearancePass* pass;
    if (second) {
        auto* const dual = allocate_compiled<AppearanceDualPass>();
        pass = dual ? &dual->common : nullptr;
    } else {
        pass = allocate_compiled<AppearancePass>();
    }
    if (!pass) return false;
    pass->refs.count = 1;
    pass->state_08 = 0;
    constexpr Word initial_words[]{0, 0, 0, 0xffffffffu, 1, 1, 1, 0, 0};
    std::memcpy(pass->words_0a, initial_words, sizeof initial_words);
    pass->state_46 = 0;
    pass->state_87 = 0;
    pass->refs.table = second ? appearance_dual_pass_table_10034f40 : appearance_pass_table_10034f30;
    auto& state = material.states[material.pass_count];
    material.passes[material.pass_count] = pass;
    state.flags = flags;
    state.stages = second ? 2 : 0;
    state.additive = additive;
    state.first = first;
    if (second) state.second = second;
    ++material.pass_count;
    return true;
}

void finish_appearance_passes(AppearanceMaterial& material) {
    auto& first = *material.passes[0];
    if (!first.words_0a[0]) first.state_08 = 1;
}

// 100157B0. The factory deliberately ignores this builder's failure.
void build_fixed_appearance_passes(CompiledAppearance& appearance, AppearanceMaterial& material) {
    if (!add_appearance_pass(material, 2, 1, false)) return;
    if (appearance.textures[4] && !add_appearance_pass(material, 4, 2, false)) return;
    finish_appearance_passes(material);
}

// 10015800 and 100159A0 differ only in the paired texture paths.
bool build_appearance_passes(CompiledAppearance& appearance, AppearanceMaterial& material, double gloss,
                             bool dual) {
    const bool extra = appearance.textures[7] != nullptr;
    const bool overlay = appearance.textures[4] && material.blend != 2;
    const bool texture_4c = appearance.textures[5] != nullptr;
    const bool texture_50 = appearance.textures[6] != nullptr;
    const bool add_highlight = gloss > 0.0 && (extra || overlay || texture_50 || texture_4c || material.blend != 0);

    if (overlay && !appearance.textures[2] && !extra) {
        if (!add_appearance_pass(material, 4, 0x10, false)) return false;
    } else if (dual && overlay && !extra) {
        if (!add_appearance_pass(material, 2, 0x10, false, 4)) return false;
    } else {
        if (!add_appearance_pass(material, 2, 1, false)) return false;
        if (extra) return false; // 10015EB0 unconditionally returns zero.
        if (overlay && !add_appearance_pass(material, 4, 2, false)) return false;
    }

    if (add_highlight) {
        if (texture_50 && !texture_4c) {
            if (!add_appearance_pass(material, 6, 4, true)) return false;
        } else if (dual && texture_50 && texture_4c) {
            if (!add_appearance_pass(material, 5, 4, true, 6)) return false;
        } else if (!add_appearance_pass(material, 5, 8, true)) {
            return false;
        }
    }
    finish_appearance_passes(material);
    return true;
}

// 10015FF0. A difference in slot 0x48 does not stop first-pass sharing.
bool shares_appearance_pass(const AppearanceMaterial& a, const AppearanceMaterial& b) {
    return ((a.texture_mask ^ b.texture_mask) & ~0x20u) == 0 && a.flags == b.flags &&
           a.opacity == b.opacity && a.gloss == b.gloss && a.blend == b.blend &&
           std::memcmp(a.colors, b.colors, sizeof a.colors) == 0;
}

void share_first_appearance_pass(AppearanceMaterial& material) {
    auto& cache = appearance_cache_10042b3c;
    if (!cache.end.left) return;
    for (auto* node = first_appearance_node(cache.end.left); node != &cache.end; node = next_appearance_node(node)) {
        auto& other = *appearance_node(*node).material;
        if (&other == &material || !shares_appearance_pass(material, other)) continue;
        call_appearance_ref(material.passes[0]->refs, 1);
        material.passes[0] = other.passes[0];
        call_appearance_ref(material.passes[0]->refs, 0);
        return;
    }
}

bool populate_appearance(CompiledAppearance& appearance, const AppearanceDescriptor& input, double gloss) {
    auto* const material = allocate_compiled<AppearanceMaterial>();
    if (!material) return false;
    material->refs.table = appearance_material_table_10034ec8;
    material->refs.count = 1;
    for (auto& pass : material->passes) pass = nullptr;
    material->pass_count = 0;
    material->texture_mask = 0;
    material->flags = 0;
    material->blend = 0;
    appearance.material = material;
    if (input.name && rendserv_publish_scene_name_10012f70(rendserv_active_scene_bundle_10042ad4, nullptr, input.name,
                                                          const_cast<Table*>(&appearance.named)) != 1) return false;

    material->flags = input.flags;
    using nr2003::core::binding_store_float;
    binding_store_float(&material->gloss, static_cast<long double>(gloss) * 127.0L + 1.0L);
    binding_store_float(&material->opacity, input.opacity);
    for (unsigned group = 0; group != 3; ++group) {
        for (unsigned i = 0; i != 3; ++i) binding_store_float(&material->colors[group][i], input.colors[group][i]);
        material->colors[group][3] = group == 2 ? 1.0f : material->opacity;
    }

    constexpr unsigned texture_slots[]{2, 3, 4, 0, 6, 5, 7};
    for (unsigned i = 0; i != 7; ++i) {
        if (auto* const descriptor = input.textures[i]) {
            auto* const texture = rendserv_compile_descriptor_10005130(descriptor);
            appearance.textures[texture_slots[i]] = texture;
            if (!texture) return false;
        }
    }
    for (unsigned i = 0; i != 8; ++i) {
        if (appearance.textures[i]) material->texture_mask |= 1u << (i + 1);
    }
    if ((material->flags & 1u) == 0) {
        if (appearance.textures[2] && material->opacity > 0.99f) material->flags |= 1u;
        if (material->opacity < 1.0f) material->blend = 2;
    }
    appearance.common.flags |= material->blend == 2 ? 0x10u : 0x8u;
    if (input.textures[2] || (input.flags & 2u)) appearance.common.flags |= 2u;
    if (input.textures[2]) appearance.common.flags |= 0x40u;

    if (auto* const node = find_appearance_material(*material); node != &appearance_cache_10042b3c.end) {
        call_appearance_ref(material->refs, 1);
        appearance.material = nullptr;
        auto* const cached = appearance_node(*node).material;
        call_appearance_ref(cached->refs, 0);
        appearance.material = cached;
        return true;
    }
    if (input.flags & 4u) {
        build_fixed_appearance_passes(appearance, *material);
    } else {
        const bool dual = static_cast<std::int32_t>(rendserv_mode_word_100422b4) > 1 && (input.flags & 8u) == 0;
        if (!build_appearance_passes(appearance, *material, gloss, dual)) return false;
    }
    const bool inserted = insert_appearance_material(*material);
    if (input.flags & 8u) share_first_appearance_pass(*material);
    return inserted;
}

RendservRefCounted* __cdecl appearance_factory_10016ce0(void* descriptor) {
    return rendserv_compile_appearance_100150d0(descriptor);
}

RendservDescriptorRegistration shape_descriptor_10042b24;
RendservDescriptorRegistration plain_vertex_descriptor_10042b80;
RendservDescriptorRegistration spanning_vertex_descriptor_10042b18;
RendservDescriptorRegistration region_morph_vertex_descriptor_10042af8;
RendservDescriptorRegistration geometry_descriptor_10042b30;
RendservDescriptorRegistration tri_strip_descriptor_10042b54;
RendservDescriptorRegistration tri_fan_descriptor_10042b70;
RendservDescriptorRegistration tri_list_descriptor_10042b60;

struct PortalDescriptor {
    std::byte prefix[8];
    const char* name;
    std::int32_t point_count;
    std::byte word_10[4];
    const void* points;
};

struct CompiledPortal {
    CompiledRoot common;
    Table volatile delete_view;
    Word kind;
    Table volatile view;
    RendservRefCounted* volatile child;
    Word word_3c;
    void* volatile allocation;
    Word words_44[2];
    RendservControlEmbedded fields;
    Word words_68[5];
    void* volatile linked_first;
    void* volatile linked_second;
};

NR_ASSERT_LAYOUT_32((offsetof(PortalDescriptor, point_count) == 0xc && offsetof(PortalDescriptor, points) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledPortal) == 0x84 && offsetof(CompiledPortal, delete_view) == 0x2c &&
              offsetof(CompiledPortal, view) == 0x34 && offsetof(CompiledPortal, fields) == 0x4c &&
              offsetof(CompiledPortal, linked_first) == 0x7c), "");

extern const void* const portal_tables_10034b10[14];
RendservDescriptorRegistration portal_descriptor_1004234c;

CompiledPortal& portal_from_view(void* view) {
    return *reinterpret_cast<CompiledPortal*>(static_cast<std::byte*>(view) - offsetof(CompiledPortal, view));
}

void call_portal_link(void* link, unsigned slot) {
    using Method = void (__thiscall*)(void*);
    const auto* const table = *static_cast<Table volatile*>(link);
    reinterpret_cast<Method>(const_cast<void*>(table[slot]))(link);
}

void __fastcall set_portal_links_1000f840(void* view, void*, void* first, void* second) {
    auto& portal = portal_from_view(view);
    if (first) call_portal_link(first, 0);
    if (second) call_portal_link(second, 0);
    if (auto* const old = portal.linked_first) call_portal_link(old, 1);
    portal.linked_first = nullptr;
    if (auto* const old = portal.linked_second) call_portal_link(old, 1);
    portal.linked_second = nullptr;
    if (first) portal.linked_first = static_cast<std::byte*>(first) + 4;
    if (second) portal.linked_second = second;
}

void __fastcall set_portal_value_1000f830(void* view, void*, Word value) {
    portal_from_view(view).words_68[4] = value;
}

const char* __fastcall portal_name_1000f8a0() { return "CompiledPortal"; }

void set_portal_tables(CompiledPortal& portal) {
    portal.common.ref.table = portal_tables_10034b10 + 6;
    portal.common.archive = portal_tables_10034b10 + 4;
    portal.delete_view = portal_tables_10034b10 + 3;
    portal.view = portal_tables_10034b10;
}

CompiledPortal* __fastcall delete_portal_1000f8b0(CompiledPortal* portal, void*, Word flags) {
    set_portal_tables(*portal);
    if (auto* const link = portal->linked_first) call_portal_link(link, 1);
    if (auto* const link = portal->linked_second) call_portal_link(link, 1);
    rendserv_ref_release_10005260(portal->child);
    if (auto* const allocation = portal->allocation) ::_memFree(allocation);
    portal->linked_first = nullptr;
    portal->child = nullptr;
    portal->allocation = nullptr;
    portal->delete_view = rendserv_control_table_10034b54;
    portal->common.ref.table = rendserv_control_table_10034a00;
    if (flags & 1u) ::_memFree(portal);
    return portal;
}

CompiledPortal* __fastcall delete_portal_view_1000f8e0(void* view, void*, Word flags) {
    auto* const root = static_cast<std::byte*>(view) - offsetof(CompiledPortal, delete_view);
    return delete_portal_1000f8b0(reinterpret_cast<CompiledPortal*>(root), nullptr, flags);
}

const void* const portal_tables_10034b10[]{
    reinterpret_cast<const void*>(set_portal_links_1000f840),
    reinterpret_cast<const void*>(set_portal_links_1000f840),
    reinterpret_cast<const void*>(set_portal_value_1000f830),
    reinterpret_cast<const void*>(delete_portal_view_1000f8e0),
    reinterpret_cast<const void*>(rendserv_control_retain_secondary_10014280),
    reinterpret_cast<const void*>(rendserv_control_release_secondary_10014290),
    reinterpret_cast<const void*>(portal_name_1000f8a0),
    reinterpret_cast<const void*>(delete_portal_1000f8b0),
    reinterpret_cast<const void*>(return_self),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10), // 1000F630
    reinterpret_cast<const void*>(rendserv_ignore_word_10026f50),
};

RendservRefCounted* __cdecl compile_portal_1000f680(void* descriptor) {
    const auto& input = *static_cast<const PortalDescriptor*>(descriptor);
    if (input.point_count <= 0 || !input.points) return nullptr;
    auto* const portal = allocate_compiled<CompiledPortal>();
    if (!portal) return nullptr;
    initialize_root(portal->common, portal_tables_10034b10 + 4);
    portal->kind = 4;
    portal->child = nullptr;
    portal->word_3c = 0;
    portal->allocation = nullptr;
    portal->words_44[0] = 0;
    portal->words_44[1] = 0;
    rendserv_control_embedded_init_1000f810(&portal->fields);
    for (unsigned i = 0; i != 4; ++i) portal->words_68[i] = 0;
    portal->words_68[4] = 2;
    portal->linked_first = nullptr;
    portal->linked_second = nullptr;
    set_portal_tables(*portal);
    if (input.name && rendserv_publish_scene_name_10012f70(nullptr, nullptr, input.name,
                                                          const_cast<Table*>(&portal->delete_view)) != 1) {
        rendserv_ref_release_10005260(&portal->common.ref);
        return nullptr;
    }
    return &portal->common.ref;
}

} // namespace

extern "C" RendservRefCounted* __cdecl rendserv_compile_appearance_100150d0(void* descriptor) {
    const auto& input = *static_cast<const AppearanceDescriptor*>(descriptor);
    const double gloss = (input.flags & 2u) && input.gloss != 0.0 ? 0.0 : input.gloss;
    auto* const appearance = allocate_compiled<CompiledAppearance>();
    if (!appearance) return nullptr;
    initialize_root(appearance->common, appearance_tables_10034ed4 + 7);
    appearance->named = appearance_tables_10034ed4 + 6;
    appearance->kind = 3;
    appearance->texture_view = appearance_tables_10034ed4;
    for (auto& texture : appearance->textures) texture = nullptr;
    appearance->material = nullptr;
    if (populate_appearance(*appearance, input, gloss)) return &appearance->common.ref;
    rendserv_ref_release_10005260(&appearance->common.ref);
    return nullptr;
}

extern "C" RendservRefCounted* __cdecl rendserv_allocate_material_ref_1000f440(
    const void* bounds, Word flags, RendservRefCounted* child, RendservRefCounted* source) {
    auto* const ref = allocate_material_ref_1000f440();
    if (!ref) return nullptr;
    copy_material_bounds(*ref, bounds);
    ref->common.flags = flags;
    ref->source = source;
    ref->child = child;
    call_archive(child, 0);
    return &ref->common.ref;
}

extern "C" void __cdecl rendserv_register_shape_descriptor_10014bc0() {
    rendserv_register_descriptor(&shape_descriptor_10042b24, "ShapeDescriptor", compile_shape_10014fe0);
}

extern "C" void __cdecl rendserv_register_appearance_descriptor_10014c00() {
    rendserv_register_descriptor(&appearance_descriptor_10042b0c, "AppearanceDescriptor", appearance_factory_10016ce0);
}

extern "C" void __cdecl rendserv_register_portal_descriptor_1000f5f0() {
    rendserv_register_descriptor(&portal_descriptor_1004234c, "PortalDescriptor", compile_portal_1000f680);
}

extern "C" void __cdecl rendserv_register_plain_vertex_list_descriptor_10014c40() {
    rendserv_register_descriptor(&plain_vertex_descriptor_10042b80, "PlainVertexListDescriptor",
                                 compile_vertex_list<5, plain_vertex_tables_10034f58>);
}

extern "C" void __cdecl rendserv_register_spanning_vertex_list_descriptor_10014c80() {
    rendserv_register_descriptor(&spanning_vertex_descriptor_10042b18, "SpanningVertexListDescriptor",
                                 compile_vertex_list<8, spanning_vertex_tables_10034fb8>);
}

extern "C" void __cdecl rendserv_register_region_morph_vertex_list_descriptor_10014cc0() {
    rendserv_register_descriptor(&region_morph_vertex_descriptor_10042af8, "RegionMorphVertexListDescriptor",
                                 compile_vertex_list<9, region_morph_vertex_tables_10035060>);
}

extern "C" void __cdecl rendserv_register_geometry_descriptor_10014d00() {
    rendserv_register_descriptor(&geometry_descriptor_10042b30, "GeometryDescriptor", compile_geometry_100150b0);
}

extern "C" void __cdecl rendserv_register_tri_strip_descriptor_10014d40() {
    rendserv_register_descriptor(&tri_strip_descriptor_10042b54, "TriStripDescriptor",
                                 compile_triangles<tri_strip_tables_100350c0>);
}

extern "C" void __cdecl rendserv_register_tri_fan_descriptor_10014d80() {
    rendserv_register_descriptor(&tri_fan_descriptor_10042b70, "TriFanDescriptor",
                                 compile_triangles<tri_fan_tables_100350ec>);
}

extern "C" void __cdecl rendserv_register_tri_list_descriptor_10014dc0() {
    rendserv_register_descriptor(&tri_list_descriptor_10042b60, "TriListDescriptor",
                                 compile_triangles<tri_list_tables_10035094>);
}

extern "C" void __cdecl rendserv_appearance_cache_init_10014e40() {
    auto& cache = appearance_cache_10042b3c;
    cache.end.parent = &cache.end;
    cache.count = 0;
    cache.end.color = 0;
    cache.end.left = nullptr;
    cache.end.right = nullptr;
    rendserv_append_exit_10029169(clear_appearance_cache_10014e90);
}

} // namespace nr::graphics
