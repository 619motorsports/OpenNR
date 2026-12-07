#include "../platform/msvc_alias.h"
#include "ogl_depth_atlas.h"
#include "ogl_compiled_state.h"
#include "ogl_scene_lighting.h"
#include "ogl_renderer_module.h"
#include "ogl_resource_reader_cache.h"
#include <intrin.h>

namespace nr::graphics {
void* __fastcall clone_ogl_shape_10016a80(void*);
void __fastcall forward_ogl_geometry_words_1002dbe0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);

namespace {
template<class Method> Method method_at(void* object, std::size_t slot) {
    auto* table = ogl_frame_field<const std::uint8_t*>(object, 0);
    return *reinterpret_cast<Method const volatile*>(table + slot);
}
inline void* vertices(void* shape) {
    return ogl_frame_field<void*>(ogl_frame_field<void*>(shape, 0x30), 0x30);
}
inline void submit_shape(void* object) {
    auto* vertex = vertices(object);
    method_at<void (__thiscall*)(void*)>(vertex, 0x44)(vertex);
    vertex = vertices(object);
    auto* appearance = static_cast<std::uint8_t*>(ogl_frame_field<void*>(object, 0x2C)) + 0x38;
    const auto coordinates = ogl_frame_field<void*>(ogl_depth_atlas_view_1016d974, 0);
    method_at<void (__thiscall*)(void*, void*, void*)>(vertex, 0x48)(vertex, coordinates, appearance);
    auto* primitive = ogl_frame_field<void*>(ogl_frame_field<void*>(object, 0x30), 0x2C);
    method_at<void (__thiscall*)(void*)>(primitive, 0x44)(primitive);
}
inline void select_depth_unit(std::uint32_t index) {
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        const auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
        if (active) {
            const auto first = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0xC) = index;
            active(first + index);
        }
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
            if (client) client(ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27) + index);
        }
    }
}
}
// rend_ogl.dll 10026A50, 77 bytes.
void __fastcall draw_ogl_shape_10026a50(void* object) {
    auto* coordinates = ogl_frame_field<void*>(ogl_depth_atlas_view_1016d974, 0);
    if (ogl_frame_field<std::uint8_t>(coordinates, 8) && !ogl_frame_field<void*>(vertices(object), 0x3C)) return;
    submit_shape(object);
}
// rend_ogl.dll 10026AC0, 50 bytes.
void __fastcall draw_ogl_shape_unchecked_10026ac0(void* object) { submit_shape(object); }
// rend_ogl.dll 10026BF0, 43 bytes.
void __fastcall draw_ogl_shape_pass8_10026bf0(void* object) {
    if (test_ogl_atlas_bounds_1004b670(ogl_frustum_plane_manager_1017a914, nullptr, static_cast<std::uint8_t*>(object) + 0x10)
        && (ogl_frame_field<std::uint32_t>(object, 0xC) & 8)) draw_ogl_shape_10026a50(object);
}
// rend_ogl.dll 10026C20, 8 bytes.
bool __fastcall draw_ogl_shape_always_10026c20(void* object) {
    draw_ogl_shape_unchecked_10026ac0(object);
    return true;
}
// rend_ogl.dll 10026C30, 53 bytes. The rectangle is read after native culling.
__declspec(noinline) void __fastcall capture_ogl_shape_visible_10026c30(void* object, void*, void* volatile rectangle) {
    if (!test_ogl_atlas_bounds_1004b670(ogl_frustum_plane_manager_1017a914, nullptr, static_cast<std::uint8_t*>(object) + 0x10)) return;
    if (!(ogl_frame_field<std::uint32_t>(object, 0xC) & 0x80)) return;
    auto* input = rectangle;
    if (input) capture_ogl_shape_10026b00(object, nullptr, input);
}
// rend_ogl.dll 10026C90, 43 bytes.
void __fastcall draw_ogl_shape_pass16_10026c90(void* object) {
    if (test_ogl_atlas_bounds_1004b670(ogl_frustum_plane_manager_1017a914, nullptr, static_cast<std::uint8_t*>(object) + 0x10)
        && (ogl_frame_field<std::uint32_t>(object, 0xC) & 0x10)) draw_ogl_shape_10026a50(object);
}
// rend_ogl.dll 10026B00, 240 bytes. Reload each compiled child after the preceding callback.
void __fastcall capture_ogl_shape_10026b00(void* object, void*, void* rectangle) {
    if (ogl_frame_field<std::uint8_t>(ogl_configuration_10079ed0, 0x26)) return;
    if (!ogl_frame_field<void*>(rectangle, 0)) return;
    select_depth_unit(1);
    glDisable(GL_TEXTURE_2D);
    select_depth_unit(0);
    glEnable(GL_TEXTURE_2D);
    auto* texture = ogl_frame_field<void*>(rectangle, 0);
    const auto name = method_at<std::uint32_t (__thiscall*)(void*)>(texture, 0x10)(texture);
    glBindTexture(GL_TEXTURE_2D, name);
    auto* vertex = vertices(object);
    method_at<void (__thiscall*)(void*)>(vertex, 0x44)(vertex);
    vertex = vertices(object);
    method_at<void (__thiscall*)(void*, void*)>(vertex, 0x4C)(vertex, rectangle);
    auto* primitive = ogl_frame_field<void*>(ogl_frame_field<void*>(object, 0x30), 0x2C);
    method_at<void (__thiscall*)(void*)>(primitive, 0x44)(primitive);
}
// rend_ogl.dll 10023150, 112 bytes. Pointer identity takes the native right-child path.
void** __fastcall find_ogl_scalar_registry_10023150(void* tree, void*, void** output, const void* key) {
    auto* node = ogl_frame_field<void*>(tree, 0xC);
    void* candidate = nullptr;
    while (node) {
        auto* stored = static_cast<std::uint8_t*>(node) + 0x10;
        if (stored == key || compare_ogl_selector_prefix_10059db0(
                reinterpret_cast<const char*>(stored), static_cast<const char*>(key), 32) < 0) {
            node = ogl_frame_field<void*>(node, 0xC);
        } else {
            candidate = node;
            node = ogl_frame_field<void*>(node, 8);
        }
    }
    if (candidate) {
        auto* stored = static_cast<std::uint8_t*>(candidate) + 0x10;
        if (stored != key && compare_ogl_selector_prefix_10059db0(
                static_cast<const char*>(key), reinterpret_cast<const char*>(stored), 32) >= 0) {
            *output = candidate;
            return output;
        }
    }
    *output = static_cast<std::uint8_t*>(tree) + 4;
    return output;
}
// rend_ogl.dll 100215A0, 190 bytes. Actual search helpers rewrite the first public home.
__declspec(noinline) std::uint32_t __fastcall read_ogl_scalar_interface_100215a0(
    void* registry, void*, void* volatile name_word, void** volatile output) {
    char name[32];
    struct Key { char name[32]; void* value; } key;
    NR_ASSERT_LAYOUT_32((sizeof(Key) == 36), "");
    ogl_strncpy_10059c00(name, static_cast<const char*>(name_word), 32);
    auto* tree = ogl_frame_field<void*>(ogl_shader_registry_1007a660, 0);
    if (!tree) tree = static_cast<std::uint8_t*>(registry) + 0xC;
    void* iterator;
    auto* home = static_cast<void**>(_AddressOfReturnAddress()) + 1;
    auto* output_home = reinterpret_cast<void** volatile*>(home + 1);
    if (ogl_frame_field<std::uint32_t>(tree, 0)) {
        auto* root = ogl_frame_field<void*>(tree, 0xC);
        ogl_strncpy_10059c00(key.name, name, 32);
        key.value = ogl_frame_field<void*>(root, 0x30);
        iterator = find_ogl_scalar_registry_10023150(tree, nullptr, home, &key);
    } else iterator = end_ogl_texture_cache_10006140(tree, nullptr, home);
    auto* node = ogl_frame_field<void*>(iterator, 0);
    if (node != static_cast<std::uint8_t*>(tree) + 4) {
        auto* typed = ogl_frame_field<void*>(node, 0x30);
        if (ogl_frame_field<std::uint32_t>(typed, 4) == 1) {
            const auto identity = reinterpret_cast<std::uintptr_t>(typed) - 0x2Cu;
            **output_home = identity ? reinterpret_cast<void*>(identity + 0x34u) : nullptr;
            return 1;
        }
    }
    **output_home = nullptr;
    return 0;
}

// These are published interface views, not proved array bounds or storage owners.
extern const std::uint8_t ogl_resource_adapter_reference_table_100662e4[];
extern const std::uint8_t ogl_resource_adapter_table_100662f0[];

// rend_ogl.dll 10016B60, 39 bytes. The returned child replaces the old pointer.
void* __fastcall clone_ogl_resource_transform_10016b60(void* object) {
    auto* child = ogl_frame_field<void*>(object, 0x40);
    if (child) {
        auto* replacement = method_at<void* (__thiscall*)(void*)>(child, 8)(child);
        ogl_frame_field<void*>(object, 0x40) = replacement;
        if (!replacement) {
            release_ogl_object_100060a0(object);
            return nullptr;
        }
    }
    return object;
}

// rend_ogl.dll 10016C20, 3 bytes.
void* __fastcall ogl_resource_adapter_identity_10016c20(void* object) {
    return object;
}

// rend_ogl.dll 10016C30, 3 bytes.
void* __fastcall ogl_resource_instance_identity_10016c30(void* object) {
    return object;
}

// rend_ogl.dll 1001DD30, 59 bytes. Bytes 29..2B are not initialized.
void* __fastcall construct_ogl_resource_adapter_1001dd30(void* object) {
    ogl_frame_field<std::uint32_t>(object, 4) = 1;
    ogl_frame_field<void*>(object, 8) = ogl_pool_table_1006597c;
    for (std::uint32_t offset = 0xC; offset != 0x28; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x28) = 0;
    ogl_frame_field<void*>(object, 0x2C) = nullptr;
    ogl_frame_field<const void*>(object, 0) = ogl_resource_adapter_table_100662f0;
    ogl_frame_field<const void*>(object, 8) = ogl_resource_adapter_reference_table_100662e4;
    return object;
}

// rend_ogl.dll 1001DDC0, 39 bytes. The child is captured before publication.
void __fastcall destroy_ogl_resource_adapter_1001ddc0(void* object) {
    auto* child = ogl_frame_field<void*>(object, 0x2C);
    ogl_frame_field<const void*>(object, 0) = ogl_resource_adapter_table_100662f0;
    ogl_frame_field<const void*>(object, 8) = ogl_resource_adapter_reference_table_100662e4;
    method_at<void (__thiscall*)(void*)>(child, 4)(child);
    ogl_frame_field<void*>(object, 0x2C) = nullptr;
    ogl_frame_field<void*>(object, 0) = ogl_pool_table_100658bc;
}

// rend_ogl.dll 100200F0, 107 bytes. Keep all GL arguments as raw float words.
void __fastcall draw_ogl_compiled_pass32_100200f0(void* object) {
    if (!(ogl_frame_field<std::uint32_t>(object, 0xC) & 0x20)) return;
    auto* bytes = static_cast<std::uint8_t*>(object);
    push_ogl_frustum_frame_1004c020(ogl_frustum_plane_manager_1017a914, nullptr,
        bytes + 0x44, bytes + 0x60);
    glPushMatrix();
    const auto z = ogl_frame_field<std::uint32_t>(object, 0x4C);
    const auto y = ogl_frame_field<std::uint32_t>(object, 0x48);
    const auto x = ogl_frame_field<std::uint32_t>(object, 0x44);
    using Translate = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Translate>(&glTranslatef)(x, y, z);
    const auto rz = ogl_frame_field<std::uint32_t>(object, 0x5C);
    const auto ry = ogl_frame_field<std::uint32_t>(object, 0x58);
    const auto rx = ogl_frame_field<std::uint32_t>(object, 0x54);
    const auto angle = ogl_frame_field<std::uint32_t>(object, 0x50);
    using Rotate = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Rotate>(&glRotatef)(angle, rx, ry, rz);
    auto* child = ogl_frame_field<void*>(object, 0x40);
    method_at<void (__thiscall*)(void*)>(child, 0x24)(child);
    glPopMatrix();
    pop_ogl_frustum_frame_1004c070(ogl_frustum_plane_manager_1017a914);
}

// rend_ogl.dll 10020160, 95 bytes. This pass has no flag gate.
void __fastcall draw_ogl_compiled_pass_10020160(void* object) {
    auto* bytes = static_cast<std::uint8_t*>(object);
    push_ogl_frustum_frame_1004c020(ogl_frustum_plane_manager_1017a914, nullptr,
        bytes + 0x44, bytes + 0x60);
    glPushMatrix();
    const auto z = ogl_frame_field<std::uint32_t>(object, 0x4C);
    const auto y = ogl_frame_field<std::uint32_t>(object, 0x48);
    const auto x = ogl_frame_field<std::uint32_t>(object, 0x44);
    using Translate = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Translate>(&glTranslatef)(x, y, z);
    const auto rz = ogl_frame_field<std::uint32_t>(object, 0x5C);
    const auto ry = ogl_frame_field<std::uint32_t>(object, 0x58);
    const auto rx = ogl_frame_field<std::uint32_t>(object, 0x54);
    const auto angle = ogl_frame_field<std::uint32_t>(object, 0x50);
    using Rotate = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Rotate>(&glRotatef)(angle, rx, ry, rz);
    auto* child = ogl_frame_field<void*>(object, 0x40);
    method_at<void (__thiscall*)(void*)>(child, 0x20)(child);
    glPopMatrix();
    pop_ogl_frustum_frame_1004c070(ogl_frustum_plane_manager_1017a914);
}

// rend_ogl.dll 10020250, 15 bytes; the null path consumes three words.
void __fastcall set_ogl_compiled_child_values_10020250(
    void* object, void*, std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    auto* child = ogl_frame_field<void*>(object, 0x40);
    if (child)
        method_at<void (__thiscall*)(void*, std::uint32_t, std::uint32_t, std::uint32_t)>(
            child, 0x2C)(child, first, second, third);
}

// rend_ogl.dll 10020260, 15 bytes; the null path consumes two words.
void __fastcall set_ogl_compiled_child_pair_10020260(
    void* object, void*, std::uint32_t first, std::uint32_t second) {
    auto* child = ogl_frame_field<void*>(object, 0x40);
    if (child)
        method_at<void (__thiscall*)(void*, std::uint32_t, std::uint32_t)>(
            child, 0x30)(child, first, second);
}

// rend_ogl.dll 10020270, 15 bytes. Only AL is a defined return field.
bool __fastcall test_ogl_compiled_child_10020270(void* object) {
    auto* child = ogl_frame_field<void*>(object, 0x40);
    return !child || method_at<bool (__thiscall*)(void*)>(child, 0x3C)(child);
}

// rend_ogl.dll 10022AD0, 17 bytes. Capture both words before either store.
std::uint32_t __fastcall set_ogl_resource_transform_pair_10022ad0(
    void* object, void*, std::uint32_t first, std::uint32_t second) {
    const auto captured_first = static_cast<volatile std::uint32_t&>(first);
    const auto captured_second = static_cast<volatile std::uint32_t&>(second);
    ogl_frame_field<std::uint32_t>(object, 0xC) = captured_first;
    ogl_frame_field<std::uint32_t>(object, 0x10) = captured_second;
    return captured_first;
}

// rend_ogl.dll 10022AF0, 26 bytes. Reads and writes interleave if views overlap.
void* __fastcall get_ogl_resource_transform_vector_10022af0(
    void* object, void*, void* output) {
    void* const captured_output = static_cast<void* volatile&>(output);
    ogl_frame_field<std::uint32_t>(captured_output, 0) = ogl_frame_field<std::uint32_t>(object, 0x18);
    ogl_frame_field<std::uint32_t>(captured_output, 4) = ogl_frame_field<std::uint32_t>(object, 0x1C);
    ogl_frame_field<std::uint32_t>(captured_output, 8) = ogl_frame_field<std::uint32_t>(object, 0x20);
    return captured_output;
}

// rend_ogl.dll 10022B10, 30 bytes. The callback can replace or clear field14.
void* __fastcall acquire_ogl_resource_transform_child_10022b10(void* object) {
    auto* child = static_cast<std::uint8_t*>(ogl_frame_field<void*>(object, 0x14)) + 8;
    method_at<void (__thiscall*)(void*)>(child, 0)(child);
    auto* current = ogl_frame_field<void*>(object, 0x14);
    return current ? static_cast<std::uint8_t*>(current) + 8 : nullptr;
}

// rend_ogl.dll 10022B30, 43 bytes. Incoming null is not a guarded call path.
void __fastcall replace_ogl_resource_transform_child_10022b30(
    void* object, void*, void* incoming) {
    const auto base = incoming ? reinterpret_cast<std::uintptr_t>(incoming) - 8u : 0u;
    method_at<void (__thiscall*)(void*)>(incoming, 0)(incoming);
    auto* old = static_cast<std::uint8_t*>(ogl_frame_field<void*>(object, 0x14)) + 8;
    method_at<void (__thiscall*)(void*)>(old, 4)(old);
    ogl_frame_field<void*>(object, 0x14) = reinterpret_cast<void*>(base);
}

// rend_ogl.dll 10022BD0, 34 bytes. Read the real flag byte after destruction.
__declspec(noinline) void* __fastcall delete_ogl_resource_adapter_10022bd0(
    void* object, void*, std::uint32_t flags) {
    destroy_ogl_resource_adapter_1001ddc0(object);
    const auto flag = *reinterpret_cast<const volatile std::uint8_t*>(&flags);
    if ((flag & 1u) && object) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 10022C20, 15 bytes. Only AL is a defined return field.
bool __fastcall test_ogl_resource_instance_child_10022c20(void* object) {
    auto* child = ogl_frame_field<void*>(object, 0x30);
    return !child || method_at<bool (__thiscall*)(void*)>(child, 0x3C)(child);
}

// rend_ogl.dll 1001FF10, 30 bytes. Capture the three output pointer words.
__declspec(noinline) void __fastcall get_ogl_resource_transform_angles_1001ff10(
    void* object, void*, void* first, void* second, void* third) {
    void* const captured_third = static_cast<void* volatile&>(third);
    void* const captured_first = static_cast<void* volatile&>(first);
    void* const captured_second = static_cast<void* volatile&>(second);
    extract_ogl_light_angles_100588a0(captured_first, captured_second, captured_third,
        static_cast<std::uint8_t*>(object) + 0x34);
}

namespace {
using ShapeWord = std::uint32_t;
using ShapeTable = const void* const*;
using ShapeDraw = void (__thiscall*)(void*);
using ShapeThreeWords = void (__thiscall*)(void*, ShapeWord, ShapeWord, ShapeWord);

void copy_shape_bounds(void* destination, void* source) {
    __movsd(reinterpret_cast<unsigned long*>(static_cast<std::uint8_t*>(destination) + 0x10),
             reinterpret_cast<const unsigned long*>(static_cast<std::uint8_t*>(source) + 0x10), 7);
}

// rend_ogl.dll 10026AA0 / 10026C70. This path skips coordinate setup and
// reloads the geometry after the vertex callback.
void __fastcall draw_ogl_shape_geometry_10026aa0(void* object) {
    auto* vertex = vertices(object);
    method_at<ShapeDraw>(vertex, 0x44)(vertex);
    auto* geometry = ogl_frame_field<void*>(object, 0x30);
    auto* primitive = ogl_frame_field<void*>(geometry, 0x2C);
    method_at<ShapeDraw>(primitive, 0x44)(primitive);
}

void __fastcall draw_ogl_shape_geometry_visible_10026c70(void* object) {
    if (test_ogl_atlas_bounds_1004b670(ogl_frustum_plane_manager_1017a914, nullptr,
            static_cast<std::uint8_t*>(object) + 0x10))
        draw_ogl_shape_geometry_10026aa0(object);
}

void __fastcall set_ogl_shape_material_words_1002dbc0(
    void* object, void*, ShapeWord first, ShapeWord second, ShapeWord third) {
    if (auto* material = ogl_frame_field<void*>(object, 0x2C))
        method_at<ShapeThreeWords>(material, 0x28)(material, first, second, third);
}

void __fastcall set_ogl_shape_geometry_pair_1002dbf0(
    void* object, void*, ShapeWord first, ShapeWord second) {
    if (auto* geometry = ogl_frame_field<void*>(object, 0x30))
        method_at<void (__thiscall*)(void*, ShapeWord, ShapeWord)>(geometry, 0x30)(geometry, first, second);
}

void __fastcall notify_ogl_shape_material_1002dc00(void* object) {
    if (auto* material = ogl_frame_field<void*>(object, 0x2C))
        method_at<ShapeDraw>(material, 0x34)(material);
}

void __fastcall notify_ogl_shape_material_1002dc10(void* object) {
    if (auto* material = ogl_frame_field<void*>(object, 0x2C))
        method_at<ShapeDraw>(material, 0x38)(material);
}

char shape_name_10071e08[] = "CompiledShape";
char* __fastcall ogl_shape_name_1002dc20(void*) { return shape_name_10071e08; }
void* __fastcall delete_ogl_shape_1002dc30(void*, void*, ShapeWord);

const void* const shape_secondary_10066688[]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040),
    reinterpret_cast<const void*>(release_ogl_archive_10023050),
};
const void* const shape_primary_10066690[]{
    reinterpret_cast<const void*>(ogl_shape_name_1002dc20),
    reinterpret_cast<const void*>(delete_ogl_shape_1002dc30),
    reinterpret_cast<const void*>(clone_ogl_shape_10016a80),
    reinterpret_cast<const void*>(draw_ogl_shape_pass16_10026c90),
    reinterpret_cast<const void*>(draw_ogl_shape_pass8_10026bf0),
    reinterpret_cast<const void*>(draw_ogl_shape_always_10026c20),
    reinterpret_cast<const void*>(capture_ogl_shape_visible_10026c30),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(draw_ogl_shape_geometry_visible_10026c70),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(set_ogl_shape_material_words_1002dbc0),
    reinterpret_cast<const void*>(forward_ogl_geometry_words_1002dbe0),
    reinterpret_cast<const void*>(set_ogl_shape_geometry_pair_1002dbf0),
    reinterpret_cast<const void*>(notify_ogl_shape_material_1002dc00),
    reinterpret_cast<const void*>(notify_ogl_shape_material_1002dc10),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
};
NR_ASSERT_LAYOUT_32((sizeof(shape_secondary_10066688) == 8 && sizeof(shape_primary_10066690) == 0x48), "");

void __fastcall destroy_ogl_shape_10028190(void* object) {
    auto* material = ogl_frame_field<void*>(object, 0x2C);
    ogl_frame_field<ShapeTable>(object, 0) = shape_primary_10066690;
    ogl_frame_field<ShapeTable>(object, 8) = shape_secondary_10066688;
    release_ogl_object_100060a0(material);
    release_ogl_object_100060a0(ogl_frame_field<void*>(object, 0x30));
    ogl_frame_field<void*>(object, 0x2C) = nullptr;
    ogl_frame_field<void*>(object, 0x30) = nullptr;
    ogl_frame_field<const void*>(object, 0) = ogl_pool_table_100658bc;
}

__declspec(noinline) void* __fastcall delete_ogl_shape_1002dc30(
    void* object, void*, ShapeWord flags) {
    destroy_ogl_shape_10028190(object);
    if ((*reinterpret_cast<const volatile std::uint8_t*>(&flags) & 1u) && object)
        ogl_mem_free_10057d08(object);
    return object;
}
}

// rend_ogl.dll 1002DA20 -> 100280A0. Both acquired references transfer on success.
void* __cdecl create_ogl_shape_descriptor_1002da20(
    void* descriptor, ShapeWord first, ShapeWord second) {
    auto* material = acquire_ogl_resource_reader_10005f70(
        ogl_frame_field<void*>(descriptor, 0xC), first, second);
    if (!material) return nullptr;

    auto* geometry = acquire_ogl_resource_reader_10005f70(
        ogl_frame_field<void*>(descriptor, 0x10), first, second);
    if (geometry) {
        if (!(ogl_frame_field<std::uint8_t>(material, 0xC) & 0x40u) ||
              (ogl_frame_field<std::uint8_t>(geometry, 0xC) & 2u)) {
            if (ogl_mem_allocate_10057d0e(&descriptor, 0x34) && descriptor) {
                auto* object = descriptor;
                ogl_frame_field<ShapeWord>(object, 4) = 1;
                ogl_frame_field<const void*>(object, 0) = ogl_pool_table_100658bc;
                ogl_frame_field<const void*>(object, 8) = ogl_pool_table_1006597c;
                ogl_frame_field<ShapeWord>(object, 0xC) = 0;
                initialize_ogl_pool_state_10015920(
                    reinterpret_cast<OglPoolInitialState*>(static_cast<std::uint8_t*>(object) + 0x10));

                const auto geometry_flags = ogl_frame_field<ShapeWord>(geometry, 0xC);
                const auto material_flags = ogl_frame_field<ShapeWord>(material, 0xC);
                ogl_frame_field<ShapeTable>(object, 0) = shape_primary_10066690;
                ogl_frame_field<void*>(object, 0x2C) = nullptr;
                ogl_frame_field<void*>(object, 0x30) = nullptr;
                ogl_frame_field<ShapeTable>(object, 8) = shape_secondary_10066688;
                const auto flags = ogl_frame_field<ShapeWord>(object, 0xC);
                ogl_frame_field<void*>(object, 0x30) = geometry;
                ogl_frame_field<void*>(object, 0x2C) = material;
                copy_shape_bounds(object, geometry);
                ogl_frame_field<ShapeWord>(object, 0xC) = flags | geometry_flags | material_flags;
                return object;
            }
        }
        release_ogl_object_100060a0(geometry);
    }
    release_ogl_object_100060a0(material);
    return nullptr;
}
}
