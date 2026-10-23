#include "ogl_depth_atlas.h"

namespace nr::graphics {
// rend_ogl.dll 10015522, 20 bytes.
float __fastcall read_ogl_renderer_projection_10015522(void* object) {
    return ogl_frame_field<float>(object, 0x6F3);
}
// rend_ogl.dll 100157D0, 10 bytes.
std::uint32_t __fastcall set_ogl_renderer_atlas_100157d0(void* object, void*, std::uint32_t value) {
    ogl_frame_field<std::uint32_t>(object, 0x6F) = value;
    return value;
}
// rend_ogl.dll 10015BE0, 10 bytes.
void* __fastcall read_ogl_instance_bounds_10015be0(void* object) {
    return static_cast<std::uint8_t*>(ogl_frame_field<void*>(object, 0x474)) + 0x44;
}
// rend_ogl.dll 10015BF0, 3 bytes.
float __fastcall read_ogl_instance_x_10015bf0(void* object) { return ogl_frame_field<float>(object, 0); }
// rend_ogl.dll 10015C00, 4 bytes.
float __fastcall read_ogl_instance_y_10015c00(void* object) { return ogl_frame_field<float>(object, 4); }
// rend_ogl.dll 10015C10, 4 bytes.
float __fastcall read_ogl_instance_z_10015c10(void* object) { return ogl_frame_field<float>(object, 8); }
// rend_ogl.dll 10015C20, 4 bytes.
float __fastcall read_ogl_instance_height_10015c20(void* object) { return ogl_frame_field<float>(object, 0x14); }
// rend_ogl.dll 10015C30, 4 bytes.
void* __fastcall read_ogl_instance_matrix_10015c30(void* object) { return static_cast<std::uint8_t*>(object) + 0x60; }
// rend_ogl.dll 10015C40, 13 bytes.
void* __fastcall read_ogl_instance_geometry_bounds_10015c40(void* object) {
    auto* state = ogl_frame_field<void*>(object, 0x474);
    return static_cast<std::uint8_t*>(ogl_frame_field<void*>(state, 0x40)) + 0x10;
}
// rend_ogl.dll 10015C50, 7 bytes.
void* __fastcall read_ogl_instance_state_10015c50(void* object) { return ogl_frame_field<void*>(object, 0x474); }

namespace {
template<class Method> Method method_at(void* object, std::size_t slot) {
    auto* table = ogl_frame_field<const std::uint8_t*>(object, 0);
    return *reinterpret_cast<Method const volatile*>(table + slot);
}
inline void push_instance_transform(void* object) {
    auto* bytes = static_cast<std::uint8_t*>(object);
    push_ogl_frustum_frame_1004c020(ogl_frustum_plane_manager_1017a914, nullptr, bytes + 0x44, bytes + 0x60);
    glPushMatrix();
    const auto z = ogl_frame_field<std::uint32_t>(object, 0x4C);
    const auto y = ogl_frame_field<std::uint32_t>(object, 0x48);
    const auto x = ogl_frame_field<std::uint32_t>(object, 0x44);
    // Pass raw float words without an extra x87 load/store.
    using Translate = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Translate>(&glTranslatef)(x, y, z);
    const auto rz = ogl_frame_field<std::uint32_t>(object, 0x5C);
    const auto ry = ogl_frame_field<std::uint32_t>(object, 0x58);
    const auto rx = ogl_frame_field<std::uint32_t>(object, 0x54);
    const auto angle = ogl_frame_field<std::uint32_t>(object, 0x50);
    using Rotate = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Rotate>(&glRotatef)(angle, rx, ry, rz);
}
inline void pop_instance_transform() {
    glPopMatrix();
    pop_ogl_frustum_frame_1004c070(ogl_frustum_plane_manager_1017a914);
}
}
// rend_ogl.dll 1001FFA0, 107 bytes.
void __fastcall draw_ogl_compiled_pass8_1001ffa0(void* object) {
    if (!(ogl_frame_field<std::uint32_t>(object, 0xC) & 8)) return;
    push_instance_transform(object);
    auto* resource = ogl_frame_field<void*>(object, 0x40);
    method_at<void (__thiscall*)(void*)>(resource, 0x10)(resource);
    pop_instance_transform();
}
// rend_ogl.dll 100201C0, 107 bytes.
void __fastcall draw_ogl_compiled_pass16_100201c0(void* object) {
    if (!(ogl_frame_field<std::uint32_t>(object, 0xC) & 0x10)) return;
    push_instance_transform(object);
    auto* resource = ogl_frame_field<void*>(object, 0x40);
    method_at<void (__thiscall*)(void*)>(resource, 0xC)(resource);
    pop_instance_transform();
}
// rend_ogl.dll 10020010, 102 bytes.
bool __fastcall draw_ogl_compiled_instance_10020010(void* object) {
    push_instance_transform(object);
    auto* resource = ogl_frame_field<void*>(object, 0x40);
    const auto result = method_at<bool (__thiscall*)(void*)>(resource, 0x14)(resource);
    pop_instance_transform();
    return result;
}
// rend_ogl.dll 10020080, 103 bytes. Read the public rectangle after the GL callbacks.
__declspec(noinline) void __fastcall capture_ogl_compiled_instance_10020080(void* object, void*, void* volatile rectangle) {
    push_instance_transform(object);
    auto* resource = ogl_frame_field<void*>(object, 0x40);
    auto* input = rectangle;
    method_at<void (__thiscall*)(void*, void*)>(resource, 0x18)(resource, input);
    pop_instance_transform();
}
// rend_ogl.dll 100224B0, 27 bytes. The hook can replace the state pointer.
bool __fastcall draw_ogl_instance_100224b0(void* object) {
    auto* hook = ogl_frame_field<void*>(object, 0x470);
    method_at<void (__thiscall*)(void*, void*)>(hook, 8)(hook, object);
    auto* state = ogl_frame_field<void*>(object, 0x474);
    return method_at<bool (__thiscall*)(void*)>(state, 0x14)(state);
}
// rend_ogl.dll 100224D0, 65 bytes. Keep the checked rectangle across the hook.
void __fastcall capture_ogl_instance_100224d0(void* object, void*, void* rectangle) {
    auto* state = ogl_frame_field<void*>(object, 0x474);
    if (!state) return;
    auto* hook = ogl_frame_field<void*>(object, 0x470);
    if (!hook || !rectangle) return;
    if (!(ogl_frame_field<std::uint32_t>(state, 0xC) & 0x80)) return;
    method_at<void (__thiscall*)(void*, void*)>(hook, 8)(hook, object);
    state = ogl_frame_field<void*>(object, 0x474);
    method_at<void (__thiscall*)(void*, void*)>(state, 0x18)(state, rectangle);
}
// rend_ogl.dll 100220F0, 55 bytes.
std::uint32_t __fastcall select_ogl_instance_samples_100220f0(
    void* object, void*, void* selector, std::uint32_t before, std::uint32_t after, void* output) {
    if (!selector) return 0;
    auto* state = ogl_frame_field<void*>(object, 0x474);
    if (!state) return 0;
    return select_ogl_atlas_samples_100425e0(selector, nullptr, reinterpret_cast<std::uintptr_t>(state), before, after, static_cast<std::uint8_t*>(object) + 0x54, static_cast<void**>(output));
}
// rend_ogl.dll 1001E3C0, 58 bytes. Scalar callbacks can replace the list and its count.
void __fastcall reset_ogl_instance_scalars_1001e3c0(void* object) {
    if (!ogl_frame_field<void*>(object, 0x3C)) return;
    if (ogl_frame_field<std::int32_t>(object, 0x40) <= 0) return;
    std::uint32_t index = 0;
    std::uint32_t offset = 0;
    do {
        auto* rows = ogl_frame_field<void*>(object, 0x3C);
        auto* scalar = ogl_frame_field<void*>(rows, offset);
        if (scalar) method_at<void (__thiscall*)(void*, std::uint32_t)>(scalar, 0)(scalar, 0);
        const auto count = ogl_frame_field<std::int32_t>(object, 0x40);
        ++index;
        offset += 12;
        if (static_cast<std::int32_t>(index) >= count) break;
    } while (true);
}
// rend_ogl.dll 1001E330, 130 bytes. Keep the unrounded x87 product and native IDIV.
__declspec(noinline) void __fastcall update_ogl_instance_scalars_1001e330(void* object, void*, const double* volatile timer) {
    if (!timer || !ogl_frame_field<void*>(object, 0x3C)) return;
    if (ogl_frame_field<std::int32_t>(object, 0x40) <= 0) return;
    std::uint32_t index = 0;
    std::uint32_t offset = 0;
    do {
        auto* row = static_cast<std::uint8_t*>(ogl_frame_field<void*>(object, 0x3C)) + offset;
        auto* scalar = ogl_frame_field<void*>(row, 0);
        if (scalar) {
            const auto setter = method_at<void (__thiscall*)(void*, std::uint32_t)>(scalar, 0);
            const auto stamp = timer;
            std::int32_t remainder;
            __asm {
                mov esi, row
                mov edx, stamp
                fld dword ptr [esi + 8]
                fmul qword ptr [edx]
                call truncate_ogl_x87_10059614
                cdq
                idiv dword ptr [esi + 4]
                mov remainder, edx
                push ecx
                mov ecx, scalar
                fild remainder
                fstp dword ptr [esp]
                call setter
            }
        }
        const auto count = ogl_frame_field<std::int32_t>(object, 0x40);
        ++index;
        offset += 12;
        if (static_cast<std::int32_t>(index) >= count) break;
    } while (true);
}
}
