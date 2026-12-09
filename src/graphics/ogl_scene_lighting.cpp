#include "ogl_scene_lighting.h"
#include <windows.h>
#include <GL/gl.h>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace nr::graphics {

// 10051C3B..10051CA3: twelve words shared with the instance light passes.
alignas(4) std::uint8_t ogl_scene_light_state_1017a8c8[48];
alignas(4) const std::uint8_t ogl_scene_light_view_10067144[4]{0xe1, 0x2e, 0x65, 0x42};

namespace {

inline float clamp_unit_light(float value) {
    return (value > ogl_upload_one_100653d0) ? 1.0f : value;
}

}

// rend_ogl.dll 10051A70..10051CEF.
void __fastcall update_ogl_directional_light_10051a70(
    void* scene_ptr,
    void*,
    void* out_dir_ptr,
    void* out_diffuse_ptr,
    void* out_ambient_ptr) {
    auto* scene = static_cast<std::uint8_t*>(scene_ptr);
    auto* light_slot = *reinterpret_cast<const float* const* const*>(scene + 0x2BF45);
    const float* light = *light_slot;

    const float diffuse[4] = {
        clamp_unit_light(light[3]),
        clamp_unit_light(light[4]),
        clamp_unit_light(light[5]),
        1.0f,
    };
    const float ambient[4] = {
        clamp_unit_light(light[6]),
        clamp_unit_light(light[7]),
        clamp_unit_light(light[8]),
        1.0f,
    };

    auto* out_dir = static_cast<float*>(out_dir_ptr);
    out_dir[0] = -light[9];
    out_dir[1] = -light[10];
    out_dir[2] = -light[11];
    out_dir[3] = 0.0f;

    glLightfv(GL_LIGHT0, GL_POSITION, out_dir);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, diffuse);

    auto* state = reinterpret_cast<float*>(ogl_scene_light_state_1017a8c8);
    state[0] = diffuse[0];
    state[1] = diffuse[1];
    state[2] = diffuse[2];
    state[3] = diffuse[3];
    state[4] = ambient[0];
    state[5] = ambient[1];
    state[6] = ambient[2];
    state[7] = ambient[3];
    state[8] = out_dir[0];
    state[9] = out_dir[1];
    state[10] = out_dir[2];
    state[11] = out_dir[3];

    if (out_ambient_ptr != nullptr) {
        std::memcpy(out_ambient_ptr, ambient, sizeof(ambient));
    }
    if (out_diffuse_ptr != nullptr) {
        std::memcpy(out_diffuse_ptr, diffuse, sizeof(diffuse));
    }
}

// rend_ogl.dll 10054D50..10054E31.
void __fastcall update_ogl_attached_lights_10054d50(void* scene_ptr, void*) {
    auto* scene = static_cast<std::uint8_t*>(scene_ptr);
    auto* node = *reinterpret_cast<std::uint8_t**>(scene + 0x2C04A);

    using GetTransformFn = void(__thiscall*)(void*, float*, float*);
    using SetPositionFn = void(__thiscall*)(void*, float, float, float);

    float rad_to_deg = 0.0f;
    std::memcpy(&rad_to_deg, ogl_scene_light_view_10067144, sizeof(rad_to_deg));

    while (node != nullptr) {
        auto* owner = *reinterpret_cast<std::uint8_t**>(node);
        void* filter = reinterpret_cast<void*>(static_cast<std::uintptr_t>(read_ogl_resource_filter_1001e490(owner)));
        if (filter != nullptr) {
            float pos[3];
            float rot[9];
            auto* filter_vtbl = *reinterpret_cast<void***>(filter);
            reinterpret_cast<GetTransformFn>(filter_vtbl[5])(filter, pos, rot);

            auto* target = *reinterpret_cast<std::uint8_t**>(owner + 0x30);
            if (target != nullptr) {
                auto* pos_iface = target + 0x2C;
                auto* pos_vtbl = *reinterpret_cast<void***>(pos_iface);
                reinterpret_cast<SetPositionFn>(pos_vtbl[0])(pos_iface, pos[0], pos[1], pos[2]);

                std::memcpy(target + 0x60, rot, sizeof(rot));

                float yaw = 0.0f;
                float pitch = 0.0f;
                float roll = 0.0f;
                extract_ogl_light_angles_100588a0(&yaw, &pitch, &roll, rot);

                float quat[4];
                make_ogl_light_quaternion_100585e0(quat, yaw, pitch, roll);

                const double half_angle = std::acos(static_cast<double>(quat[3]));
                auto* axis = reinterpret_cast<float*>(target + 0x54);
                axis[0] = quat[0];
                axis[1] = quat[1];
                axis[2] = quat[2];
                *reinterpret_cast<float*>(target + 0x50) =
                    static_cast<float>((half_angle + half_angle) * static_cast<double>(rad_to_deg));
                normalize_ogl_vector_10057e50(axis);
            }
        }
        node = *reinterpret_cast<std::uint8_t**>(node + 0x04);
    }
}

}
