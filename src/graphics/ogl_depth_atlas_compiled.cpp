#include "ogl_depth_atlas.h"
#include <intrin.h>

namespace nr::graphics {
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
    if (ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_10079ef6, 0)) return;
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
    static_assert(sizeof(Key) == 36);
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
}
