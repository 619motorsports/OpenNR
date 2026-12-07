#include "../platform/msvc_alias.h"
#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_texture_interface.h"

#include <cstddef>
#include <cstring>
#include <intrin.h>
#include <new>

namespace nr::graphics {

extern char ogl_value_name_10071f6c[];
extern const char ogl_shape_diagnostic_source_10071c08[];
void __fastcall construct_ogl_vertex_base_10016d50(void*);
const char* __cdecl ogl_compiled_name_1002dc60();
const char* __cdecl ogl_compiled_name_10023060();
const char* __cdecl ogl_compiled_name_1002e240();
const char* __cdecl ogl_compiled_name_1002e280();
const char* __cdecl ogl_compiled_name_1002e2c0();
const char* __cdecl ogl_compiled_name_1002e390();
const char* __cdecl ogl_compiled_name_1002e3d0();

namespace {

using EmptyTable = const void* const*;
struct EmptyNode {
    EmptyTable volatile table;
    volatile std::uint32_t references;
    EmptyTable volatile secondary;
    volatile std::uint32_t fields[7];
    volatile std::uint8_t flag;
    std::byte padding[3];
};
NR_ASSERT_LAYOUT_32((offsetof(EmptyNode, fields) == 0xc && offsetof(EmptyNode, flag) == 0x28), "");
NR_ASSERT_LAYOUT_32((sizeof(EmptyNode) == 0x2c), "");

const char* __fastcall name_empty_1002e420(void*) { return ogl_value_name_10071f6c; }
void* __fastcall identity_empty_1002e410(void* object) { return object; }

const void* const empty_secondary_10066d1c[2]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040),
    reinterpret_cast<const void*>(release_ogl_archive_10023050),
};

// 1002E430 restores the base table before a flagged free.
void* __fastcall delete_empty_1002e430(EmptyNode* object, void*, std::uint32_t flags) {
    object->secondary = empty_secondary_10066d1c;
    object->table = ogl_pool_table_100658bc;
    if (flags & 1u) ogl_mem_free_10057d08(object);
    return object;
}

const void* const empty_primary_10066d28[17]{
    reinterpret_cast<const void*>(name_empty_1002e420),
    reinterpret_cast<const void*>(delete_empty_1002e430),
    reinterpret_cast<const void*>(identity_empty_1002e410),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_default_false_10005b00),
    reinterpret_cast<const void*>(ogl_empty_one_word_10005bf0),
    reinterpret_cast<const void*>(ogl_default_false_10005b00),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_empty_three_words_10005bd0),
    reinterpret_cast<const void*>(ogl_empty_three_words_10005bd0),
    reinterpret_cast<const void*>(ogl_empty_two_words_10005c80),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
};

using Word = std::uint32_t;
using AppCallback = void (__cdecl*)(const void*, Word);

// 1017A928: 16 callback slots, followed by unrelated runtime words.
AppCallback volatile app_callbacks_1017a928[16];

struct AppNode {
    EmptyNode base;
    volatile std::int32_t callback;
    void* volatile payload;
    volatile Word payload_size;
    void* volatile child;
};
NR_ASSERT_LAYOUT_32((offsetof(AppNode, child) == 0x38 && sizeof(AppNode) == 0x3c), "");

extern const void* const app_primary_100665c0[17];
const void* const app_reference_100665b4[2]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040),
    reinterpret_cast<const void*>(release_ogl_archive_10023050),
};

template<class Method>
Method app_method(void* child, unsigned slot) {
    return ogl_module_field<Method>(ogl_module_field<void*>(child, 0), slot);
}

template<unsigned Slot, class... Args>
__attribute__((always_inline)) void app_forward(void* receiver, Args... args) {
    if (auto* child = static_cast<AppNode*>(receiver)->child) {
        using Method = void (__thiscall*)(void*, Args...);
        app_method<Method>(child, Slot)(child, args...);
    }
}

// 10022570. A payload free can change the child before its release.
void destroy_app_node_10022570(AppNode* self) {
    auto* const payload = self->payload;
    self->base.table = app_primary_100665c0;
    self->base.secondary = app_reference_100665b4;
    if (payload) {
        ogl_mem_free_10057d08(payload);
        self->payload = nullptr;
    }
    release_ogl_object_100060a0(self->child);
    self->child = nullptr;
    self->base.table = ogl_pool_table_100658bc;
}

void* __attribute__((thiscall)) delete_app_node_10023120(void* receiver, Word) {
    const auto* const flags = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    destroy_app_node_10022570(static_cast<AppNode*>(receiver));
    if ((*flags & 1u) && receiver) ogl_mem_free_10057d08(receiver);
    return receiver;
}

void* __fastcall clone_app_node_child_10016d20(void* receiver) {
    auto* self = static_cast<AppNode*>(receiver);
    if (auto* const child = self->child) {
        const auto clone = app_method<void* (__thiscall*)(void*)>(child, 8)(child);
        self->child = clone;
        if (!clone) {
            release_ogl_object_100060a0(self);
            return nullptr;
        }
    }
    return self;
}

void __fastcall forward_app_phase_10023090(void* self) { app_forward<0x0c>(self); }
void __fastcall forward_app_phase_100230a0(void* self) { app_forward<0x10>(self); }
void __attribute__((thiscall)) forward_app_phase_100230c0(void* self, void* input) { app_forward<0x18>(self, input); }
void __fastcall forward_app_phase_100230d0(void* self) { app_forward<0x20>(self); }
void __fastcall forward_app_phase_100230e0(void* self) { app_forward<0x24>(self); }
void __attribute__((thiscall)) forward_app_phase_10023070(void* self, Word x, Word y, Word z) {
    app_forward<0x28>(self, x, y, z);
}
void __fastcall forward_app_phase_100230f0(void* self) { app_forward<0x34>(self); }
void __fastcall forward_app_phase_10023100(void* self) { app_forward<0x38>(self); }

bool __fastcall draw_app_node_100230b0(void* receiver) {
    auto* child = static_cast<AppNode*>(receiver)->child;
    return child && app_method<bool (__thiscall*)(void*)>(child, 0x14)(child);
}

bool __fastcall test_app_node_10023110(void* receiver) {
    auto* child = static_cast<AppNode*>(receiver)->child;
    return !child || app_method<bool (__thiscall*)(void*)>(child, 0x3c)(child);
}

void dispatch_app_callback_10055180(std::int32_t index, const void* payload, Word size) {
    if (static_cast<Word>(index) >= 16) return;
    if (auto callback = app_callbacks_1017a928[index]) callback(payload, size);
}

void __fastcall deliver_app_payload_10022690(void* receiver) {
    auto* self = static_cast<AppNode*>(receiver);
    const auto size = self->payload_size;
    const auto payload = self->payload;
    dispatch_app_callback_10055180(self->callback, payload, size);
    app_forward<0x40>(self);
}

const void* const app_primary_100665c0[17]{
    reinterpret_cast<const void*>(ogl_compiled_name_10023060),
    reinterpret_cast<const void*>(delete_app_node_10023120),
    reinterpret_cast<const void*>(clone_app_node_child_10016d20),
    reinterpret_cast<const void*>(forward_app_phase_10023090),
    reinterpret_cast<const void*>(forward_app_phase_100230a0),
    reinterpret_cast<const void*>(draw_app_node_100230b0),
    reinterpret_cast<const void*>(forward_app_phase_100230c0),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(forward_app_phase_100230d0),
    reinterpret_cast<const void*>(forward_app_phase_100230e0),
    reinterpret_cast<const void*>(forward_app_phase_10023070),
    reinterpret_cast<const void*>(ogl_empty_three_words_10005bd0),
    reinterpret_cast<const void*>(ogl_empty_two_words_10005c80),
    reinterpret_cast<const void*>(forward_app_phase_100230f0),
    reinterpret_cast<const void*>(forward_app_phase_10023100),
    reinterpret_cast<const void*>(test_app_node_10023110),
    reinterpret_cast<const void*>(deliver_app_payload_10022690),
};

struct TriangleNode {
    EmptyNode base;
    void* volatile child;
    volatile Word count;
    volatile Word* volatile indices;
};
NR_ASSERT_LAYOUT_32((offsetof(TriangleNode, child) == 0x2c && sizeof(TriangleNode) == 0x38), "");

extern const void* const strip_primary_10066b88[18];
extern const void* const fan_primary_10066bd8[18];
extern const void* const list_primary_10066c28[18];
const void* const strip_secondary_10066b7c[2]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040), reinterpret_cast<const void*>(release_ogl_archive_10023050)};
const void* const fan_secondary_10066bd0[2]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040), reinterpret_cast<const void*>(release_ogl_archive_10023050)};
const void* const list_secondary_10066c20[2]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040), reinterpret_cast<const void*>(release_ogl_archive_10023050)};

// 1002D280, 1002D3E0, and 1002D540 release the child before the index array.
template<EmptyTable Primary, EmptyTable Secondary>
void* __fastcall delete_triangle(TriangleNode* object, void*, std::uint32_t flags) {
    auto* const child = object->child;
    object->base.table = Primary;
    object->base.secondary = Secondary;
    if (child) release_ogl_object_100060a0(child);
    auto* const indices = object->indices;
    object->child = nullptr;
    if (indices) ogl_mem_free_10057d08(const_cast<Word*>(indices));
    object->indices = nullptr;
    object->count = 0;
    object->base.table = ogl_pool_table_100658bc;
    if (flags & 1u) ogl_mem_free_10057d08(object);
    return object;
}

void* __fastcall identity_strip_10016cc0(void* object) { return object; }
void* __fastcall identity_fan_10016cd0(void* object) { return object; }
void* __fastcall identity_list_10016cb0(void* object) { return object; }

#define GEOMETRY_METHODS(Name, Delete, Identity) \
    reinterpret_cast<const void*>(Name), reinterpret_cast<const void*>(Delete), \
    reinterpret_cast<const void*>(Identity), reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30), \
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30), reinterpret_cast<const void*>(ogl_default_false_10005b00), \
    reinterpret_cast<const void*>(ogl_empty_one_word_10005bf0), reinterpret_cast<const void*>(ogl_default_true_10005a30), \
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30), reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30), \
    reinterpret_cast<const void*>(ogl_empty_three_words_10005bd0), reinterpret_cast<const void*>(ogl_empty_three_words_10005bd0), \
    reinterpret_cast<const void*>(ogl_empty_two_words_10005c80), reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30), \
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30), reinterpret_cast<const void*>(ogl_default_true_10005a30), \
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30)

const void* const strip_primary_10066b88[18]{
    GEOMETRY_METHODS(ogl_compiled_name_1002e240,
        (delete_triangle<strip_primary_10066b88, strip_secondary_10066b7c>), identity_strip_10016cc0),
    reinterpret_cast<const void*>(draw_ogl_triangle_strip_1002d230),
};
const void* const fan_primary_10066bd8[18]{
    GEOMETRY_METHODS(ogl_compiled_name_1002e280,
        (delete_triangle<fan_primary_10066bd8, fan_secondary_10066bd0>), identity_fan_10016cd0),
    reinterpret_cast<const void*>(draw_ogl_triangle_fan_1002d390),
};
const void* const list_primary_10066c28[18]{
    GEOMETRY_METHODS(ogl_compiled_name_1002e2c0,
        (delete_triangle<list_primary_10066c28, list_secondary_10066c20>), identity_list_10016cb0),
    reinterpret_cast<const void*>(draw_ogl_triangle_list_1002d4f0),
};

struct ProgressiveMesh {
    EmptyNode base;
    volatile Word vertex_count;
    volatile Word triangle_count;
    volatile std::int32_t modification_count;
    volatile Word level;
    void* volatile materials;
    void* volatile vertices;
    void* volatile triangles;
    void* volatile* volatile modifications;
};
NR_ASSERT_LAYOUT_32((offsetof(ProgressiveMesh, modifications) == 0x48 && sizeof(ProgressiveMesh) == 0x4c), "");

extern const void* const progressive_mesh_primary_10066c88[18];
const void* const progressive_mesh_secondary_10066c7c[2]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040), reinterpret_cast<const void*>(release_ogl_archive_10023050)};

// 1002E3A0 and 1002D700. Child releases can update the remaining fields.
void* __fastcall delete_progressive_mesh_1002e3a0(ProgressiveMesh* object, void*, Word flags) {
    const auto* delete_flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    (void)flags;
    auto* materials = object->materials;
    object->base.table = progressive_mesh_primary_10066c88;
    object->base.secondary = progressive_mesh_secondary_10066c7c;
    release_ogl_object_100060a0(materials);
    release_ogl_object_100060a0(object->vertices);
    release_ogl_object_100060a0(object->triangles);
    if (object->modifications) {
        for (std::int32_t i = 0; i < object->modification_count; ++i) {
            release_ogl_object_100060a0(object->modifications[i]);
        }
    }
    if (auto* changes = object->modifications) ogl_mem_free_10057d08(const_cast<void**>(changes));
    object->modifications = nullptr;
    object->vertices = nullptr;
    object->materials = nullptr;
    object->triangles = nullptr;
    object->base.table = ogl_pool_table_100658bc;
    if (*delete_flag & 1u) ogl_mem_free_10057d08(object);
    return object;
}

const void* const progressive_mesh_primary_10066c88[18]{
    reinterpret_cast<const void*>(ogl_compiled_name_1002e390),
    reinterpret_cast<const void*>(delete_progressive_mesh_1002e3a0),
    reinterpret_cast<const void*>(clone_ogl_progressive_mesh_10016ae0),
    reinterpret_cast<const void*>(test_ogl_progressive_bounds_10028090),
    reinterpret_cast<const void*>(draw_ogl_progressive_mesh_10027fc0),
    reinterpret_cast<const void*>(ogl_default_false_10005b00),
    reinterpret_cast<const void*>(ogl_empty_one_word_10005bf0),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(test_ogl_progressive_bounds_10028080),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_empty_three_words_10005bd0),
    reinterpret_cast<const void*>(ogl_empty_three_words_10005bd0),
    reinterpret_cast<const void*>(ogl_empty_two_words_10005c80),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
};

// 1002E340 leaves the three padding bytes at 0x29 untouched.
ProgressiveMesh* initialize_progressive_mesh_1002e340(void* storage) {
    auto* object = ::new (storage) ProgressiveMesh;
    object->base.references = 1;
    object->base.secondary = ogl_pool_table_1006597c;
    for (auto& field : object->base.fields) field = 0;
    object->base.flag = 0;
    object->vertex_count = 0;
    object->triangle_count = 0;
    object->modification_count = 0;
    object->level = 0;
    object->materials = nullptr;
    object->vertices = nullptr;
    object->triangles = nullptr;
    object->modifications = nullptr;
    object->base.table = progressive_mesh_primary_10066c88;
    object->base.secondary = progressive_mesh_secondary_10066c7c;
    return object;
}

bool load_progressive_mesh(void* descriptor, Word first, Word second, ProgressiveMesh* object) {
    const auto count = ogl_module_field<std::int32_t>(descriptor, 0x20);
    const auto vertex_count = ogl_module_field<Word>(descriptor, 0x18);
    const auto triangle_count = ogl_module_field<Word>(descriptor, 0x1c);
    object->modification_count = count;
    auto* material_entry = ogl_module_field<void*>(descriptor, 0x0c);
    object->vertex_count = vertex_count;
    object->triangle_count = triangle_count;
    object->level = 0;

    auto* materials = acquire_ogl_resource_reader_10005f70(material_entry, first, second);
    if (!materials) return false;
    const auto material_flags = ogl_module_field<Word>(materials, 0x0c);
    object->materials = materials;
    object->base.fields[0] |= material_flags;

    auto* vertices = acquire_ogl_resource_reader_10005f70(ogl_module_field<void*>(descriptor, 0x10), first, second);
    if (!vertices) return false;
    const auto vertex_flags = ogl_module_field<Word>(vertices, 0x0c);
    __movsd(reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned char*>(object) + 0x10),
             reinterpret_cast<const unsigned long*>(static_cast<unsigned char*>(vertices) + 0x10), 7);
    const auto flags = object->base.fields[0] | vertex_flags;
    object->vertices = vertices;
    auto* triangle_entry = ogl_module_field<void*>(descriptor, 0x14);
    object->base.fields[0] = flags;
    auto* triangles = acquire_ogl_resource_reader_10005f70(triangle_entry, first, second);
    if (!triangles) return false;
    object->triangles = triangles;

    void* buffer;
    const auto size = static_cast<Word>(object->modification_count) * 4u;
    auto* changes = ogl_mem_allocate_10057d0e(&buffer, size) ? static_cast<void**>(buffer) : nullptr;
    object->modifications = changes;
    if (!changes) return false;
    __stosd(reinterpret_cast<unsigned long*>(changes), 0, static_cast<Word>(object->modification_count) & 0x3fffffffu);
    auto remaining = object->modification_count;
    for (std::int32_t i = 0; i < remaining; ++i, remaining = object->modification_count) {
        const auto output = static_cast<Word>(remaining) - static_cast<Word>(i) - 1u;
        auto* entries = ogl_module_field<void**>(descriptor, 0x24);
        auto* change = acquire_ogl_resource_reader_10005f70(entries[i], first, second);
        object->modifications[output] = change;
        if (!change) return false;
    }
    return true;
}

struct ProgressiveModification {
    EmptyNode base;
    volatile Word first_index;
    volatile std::int32_t first_count;
    void* volatile first;
    void* volatile child;
    volatile Word second_index;
    volatile std::int32_t second_count;
    void* volatile second;
    void* volatile triples;
};
NR_ASSERT_LAYOUT_32((offsetof(ProgressiveModification, triples) == 0x48 && sizeof(ProgressiveModification) == 0x4c), "");

extern const void* const progressive_mod_primary_10066cd8[17];
const void* const progressive_mod_secondary_10066cd0[2]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040), reinterpret_cast<const void*>(release_ogl_archive_10023050)};

// 1002E3E0 calls the destructor at 1002D900 before testing the delete flag.
void* __fastcall delete_progressive_mod_1002e3e0(ProgressiveModification* object, void*, Word flags) {
    auto* first = object->first;
    object->base.table = progressive_mod_primary_10066cd8;
    object->base.secondary = progressive_mod_secondary_10066cd0;
    if (first) ogl_mem_free_10057d08(first);
    if (auto* second = object->second) ogl_mem_free_10057d08(second);
    if (auto* triples = object->triples) ogl_mem_free_10057d08(triples);
    release_ogl_object_100060a0(object->child);
    object->first_index = 0;
    object->first_count = 0;
    object->second_index = 0;
    object->second_count = 0;
    object->first = nullptr;
    object->child = nullptr;
    object->second = nullptr;
    object->triples = nullptr;
    object->base.table = ogl_pool_table_100658bc;
    if (flags & 1u) ogl_mem_free_10057d08(object);
    return object;
}

void* __fastcall identity_progressive_mod_10016cf0(void* object) { return object; }

const void* const progressive_mod_primary_10066cd8[17]{
    GEOMETRY_METHODS(ogl_compiled_name_1002e3d0, delete_progressive_mod_1002e3e0, identity_progressive_mod_10016cf0),
};

struct CompiledGeometry {
    EmptyNode base;
    void* volatile primitive;
    void* volatile vertices;
};
NR_ASSERT_LAYOUT_32((offsetof(CompiledGeometry, vertices) == 0x30 && sizeof(CompiledGeometry) == 0x34), "");

extern const void* const geometry_primary_100666e0[17];
const void* const geometry_secondary_100666d8[2]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040),
    reinterpret_cast<const void*>(release_ogl_archive_10023050),
};

// 1002DC70 runs 100282A0 before reading the delete flag.
void* __fastcall delete_geometry_1002dc70(CompiledGeometry* object, void*, Word flags) {
    const auto* delete_flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    (void)flags;
    auto* primitive = object->primitive;
    object->base.table = geometry_primary_100666e0;
    object->base.secondary = geometry_secondary_100666d8;
    release_ogl_object_100060a0(primitive);
    release_ogl_object_100060a0(object->vertices);
    object->primitive = nullptr;
    object->vertices = nullptr;
    object->base.table = ogl_pool_table_100658bc;
    if (*delete_flag & 1u) ogl_mem_free_10057d08(object);
    return object;
}

void* __fastcall identity_geometry_10016c50(void* object) { return object; }
const void* const geometry_primary_100666e0[17]{
    GEOMETRY_METHODS(ogl_compiled_name_1002dc60, delete_geometry_1002dc70, identity_geometry_10016c50),
};
#undef GEOMETRY_METHODS

// 1002D780 copies the wrapped allocation size, not the original element count.
void* copy_progressive_mod_words(const void* source, Word count) {
    void* storage = reinterpret_cast<void*>(count);
    const Word size = count * sizeof(Word);
    if (!ogl_mem_allocate_10057d0e(&storage, size) || !storage) return nullptr;
    if (size) __movsd(static_cast<unsigned long*>(storage), static_cast<const unsigned long*>(source), size / sizeof(Word));
    return storage;
}

} // namespace

// 1002D120 reuses the incoming count's stack word for allocation.
volatile Word* __cdecl copy_ogl_primitive_indices_1002d120(Word count, const volatile Word* source) {
    void* storage = reinterpret_cast<void*>(count);
    if (!ogl_mem_allocate_10057d0e(&storage, count * sizeof(Word)) || !storage) return nullptr;
    auto* const result = static_cast<volatile Word*>(storage);
    for (Word i = 0; i < count; ++i) result[i] = source[i];
    return result;
}

namespace {

void* create_triangle(void* descriptor, Word first, Word second, EmptyTable primary, EmptyTable secondary) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(TriangleNode)) || !storage) return nullptr;
    auto* const object = ::new (storage) TriangleNode;
    object->base.references = 1;
    object->base.secondary = ogl_pool_table_1006597c;
    object->base.fields[0] = 0;
    const auto* const source = ogl_module_field<const volatile Word*>(descriptor, 0x14);
    const auto count = ogl_module_field<Word>(descriptor, 0x10);
    for (unsigned i = 1; i != 7; ++i) object->base.fields[i] = 0;
    object->base.flag = 0;
    object->child = nullptr;
    object->count = 0;
    object->indices = nullptr;
    object->base.table = primary;
    object->base.secondary = secondary;
    object->count = count;
    object->indices = copy_ogl_primitive_indices_1002d120(count, source);
    if (object->indices) {
        auto* const entry = ogl_module_field<void*>(descriptor, 0xc);
        if (!entry) return object;
        object->child = acquire_ogl_resource_reader_10005f70(entry, first, second);
        if (object->child) return object;
    }
    release_ogl_object_100060a0(object);
    return nullptr;
}
} // namespace

// 1002DBA0 redirects to 1002D970, which does not read the public arguments.
void* __cdecl create_ogl_empty_descriptor_1002dba0(void*, std::uint32_t, std::uint32_t) {
    void* storage;
    if (ogl_mem_allocate_10057d0e(&storage, sizeof(EmptyNode)) == 0 || !storage) return nullptr;
    auto* object = ::new (storage) EmptyNode;
    object->references = 1;
    object->secondary = ogl_pool_table_1006597c;
    for (auto& field : object->fields) field = 0;
    object->flag = 0;
    object->table = empty_primary_10066d28;
    object->secondary = empty_secondary_10066d1c;
    object->fields[0] = 8;
    return object;
}

// 100227D0 redirects to 1001DD70. Slot 0x120 returns a secondary interface.
void* __cdecl create_ogl_tso_descriptor_100227d0(void* descriptor, std::uint32_t first, std::uint32_t second) {
    auto* const renderer = ogl_renderer_interface_10079e64;
    void* result = nullptr;
    using Load = std::uint32_t (__thiscall*)(void*, void*, void**, std::uint32_t, std::uint32_t, std::uint32_t);
    auto* const table = ogl_module_field<void*>(renderer, 0);
    const auto load = ogl_module_field<Load>(table, 0x120);
    auto* const archive = ogl_module_field<void*>(descriptor, 0x15);
    const auto status = load(renderer, archive, &result, 0, first, second);
    if (status != 1 || !result) return nullptr;
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(result) - 8u);
}

// 10055160: resource table 100671C0, slot 0xd0.
void __fastcall set_ogl_app_callback_10055160(void*, void*, std::int32_t index, AppCallback callback) {
    if (static_cast<Word>(index) < 16) app_callbacks_1017a928[index] = callback;
}

// 10022810 redirects to 100225C0.
void* __cdecl create_ogl_app_node_descriptor_10022810(void* descriptor, Word first, Word second) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(AppNode)) || !storage) return nullptr;

    auto* self = ::new (storage) AppNode;
    self->base.references = 1;
    self->base.secondary = ogl_pool_table_1006597c;
    for (auto& field : self->base.fields) field = 0;
    self->base.flag = 0;
    self->callback = -1;
    self->payload = nullptr;
    self->payload_size = 0;
    self->child = nullptr;
    self->base.table = app_primary_100665c0;
    self->base.secondary = app_reference_100665b4;

    if (ogl_module_field<void*>(descriptor, 0x48)) {
        const auto count = ogl_module_field<Word>(descriptor, 0x44);
        self->callback = ogl_module_field<std::int32_t>(descriptor, 0x3c);
        if (count && ogl_module_field<void*>(descriptor, 0x40)) {
            self->payload_size = count;
            void* payload;
            self->payload = ogl_mem_allocate_10057d0e(&payload, count) ? payload : nullptr;
            auto* output = static_cast<std::uint8_t*>(self->payload);
            if (output) {
                auto* input = ogl_module_field<const std::uint8_t*>(descriptor, 0x40);
                auto size = self->payload_size;
                // The native copy moves words first and then the last bytes.
                for (; size >= 4; size -= 4, input += 4, output += 4) {
                    Word word;
                    std::memcpy(&word, input, sizeof(word));
                    std::memcpy(output, &word, sizeof(word));
                }
                while (size--) *output++ = *input++;
            }
        }
        self->child = acquire_ogl_resource_reader_10005f70(ogl_module_field<void*>(descriptor, 0x48), first, second);
        if (auto* const child = self->child) {
            self->base.fields[0] |= ogl_module_field<Word>(child, 0x0c);
            return self;
        }
    }
    release_ogl_object_100060a0(self);
    return nullptr;
}

// 1002DB00, 1002DB20, and 1002DB40 redirect to 1002D170, 1002D2D0, and 1002D430.
void* __cdecl create_ogl_tri_strip_descriptor_1002db00(void* descriptor, Word first, Word second) {
    return create_triangle(descriptor, first, second, strip_primary_10066b88, strip_secondary_10066b7c);
}

void* __cdecl create_ogl_tri_fan_descriptor_1002db20(void* descriptor, Word first, Word second) {
    return create_triangle(descriptor, first, second, fan_primary_10066bd8, fan_secondary_10066bd0);
}

void* __cdecl create_ogl_tri_list_descriptor_1002db40(void* descriptor, Word first, Word second) {
    return create_triangle(descriptor, first, second, list_primary_10066c28, list_secondary_10066c20);
}

// 1002DA40 redirects to 1002D590. Modifications load in reverse order.
void* __cdecl create_ogl_progressive_mesh_descriptor_1002da40(void* descriptor, Word first, Word second) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(ProgressiveMesh)) || !storage) return nullptr;
    auto* object = initialize_progressive_mesh_1002e340(storage);
    if (load_progressive_mesh(descriptor, first, second, object)) return object;
    release_ogl_object_100060a0(object);
    return nullptr;
}

// 1002DB80 redirects to 100281D0. Only the vertex list supplies flags and bounds.
void* __cdecl create_ogl_geometry_descriptor_1002db80(void* descriptor, Word first, Word second) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(CompiledGeometry)) || !storage) return nullptr;
    auto* object = ::new (storage) CompiledGeometry;
    construct_ogl_vertex_base_10016d50(object);
    auto* entry = ogl_module_field<void*>(descriptor, 0x0c);
    object->primitive = nullptr;
    object->vertices = nullptr;
    object->base.table = geometry_primary_100666e0;
    object->base.secondary = geometry_secondary_100666d8;
    if (auto* vertices = acquire_ogl_resource_reader_10005f70(entry, first, second)) {
        const auto vertex_flags = ogl_module_field<Word>(vertices, 0x0c);
        const auto flags = object->base.fields[0] | vertex_flags;
        object->base.flag = 0;
        object->base.fields[0] = flags;
        __movsd(reinterpret_cast<unsigned long*>(reinterpret_cast<unsigned char*>(object) + 0x10),
                 reinterpret_cast<const unsigned long*>(static_cast<unsigned char*>(vertices) + 0x10), 7);
        object->vertices = vertices;
        if (auto* primitive = acquire_ogl_resource_reader_10005f70(ogl_module_field<void*>(descriptor, 0x10), first, second)) {
            object->primitive = primitive;
            if (!consume_ogl_error_100143b3(ogl_shape_diagnostic_source_10071c08, 0xac5, 1)) return object;
        }
    }
    release_ogl_object_100060a0(object);
    return nullptr;
}

// 1002DB60 redirects to 1002D7D0. Failure does not release the allocations.
void* __cdecl create_ogl_progressive_modification_descriptor_1002db60(void* descriptor, Word first, Word second) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(ProgressiveModification)) || !storage) return nullptr;
    auto* const object = ::new (storage) ProgressiveModification;
    object->base.references = 1;
    object->base.secondary = ogl_pool_table_1006597c;
    const auto first_index = ogl_module_field<Word>(descriptor, 0x0c);
    const auto second_index = ogl_module_field<Word>(descriptor, 0x1c);
    for (auto& field : object->base.fields) field = 0;
    object->base.flag = 0;
    object->first_index = 0;
    object->first_count = 0;
    object->first = nullptr;
    object->child = nullptr;
    object->second_index = 0;
    object->second_count = 0;
    object->second = nullptr;
    object->triples = nullptr;
    object->base.table = progressive_mod_primary_10066cd8;
    object->base.secondary = progressive_mod_secondary_10066cd0;

    const auto first_count = ogl_module_field<std::int32_t>(descriptor, 0x10);
    object->first_index = first_index;
    const auto second_count = ogl_module_field<std::int32_t>(descriptor, 0x20);
    object->first_count = first_count;
    object->second_index = second_index;
    object->second_count = second_count;

    bool valid = true;
    if (first_count > 0) {
        object->first = copy_progressive_mod_words(ogl_module_field<const void*>(descriptor, 0x14), first_count);
        valid = object->first != nullptr;
    }
    if (const auto count = object->second_count; count > 0) {
        auto* const values = copy_progressive_mod_words(ogl_module_field<const void*>(descriptor, 0x24), count);
        auto* const triangles = ogl_module_field<const void*>(descriptor, 0x28);
        object->second = values;
        const auto triple_count = static_cast<Word>(object->second_count) * 3u;
        object->triples = copy_progressive_mod_words(ogl_module_field<const void*>(triangles, 0x14), triple_count);
        if (!object->second || !object->triples) return nullptr;
    }
    if (!valid) return nullptr;
    if (object->first_count > 0) {
        object->child = acquire_ogl_resource_reader_10005f70(ogl_module_field<void*>(descriptor, 0x18), first, second);
    }
    return object->child || object->first_count == 0 ? object : nullptr;
}

} // namespace nr::graphics
