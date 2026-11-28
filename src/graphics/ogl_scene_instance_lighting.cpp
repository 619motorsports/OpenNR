#include "ogl_material_light.h"
#include "ogl_scene_lighting.h"
#include "core/x87_trig.h"

#include <GL/gl.h>
#include <cstring>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

static_assert(__LDBL_MANT_DIG__ == 64);

namespace nr::graphics {
extern std::uint8_t ogl_saved_light_vector_1017a8b4[16];
extern std::uint8_t ogl_saved_light_vector_1017a8f8[16];
extern std::uint8_t ogl_scene_light_state_1017a8c8[48];

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Wide = long double;
using nr2003::core::binding_store_float;

constexpr unsigned diffuse = 0x14;
constexpr unsigned ambient = 0x24;
constexpr unsigned position = 0x34;
constexpr unsigned light_mode = 0x2bf49;
constexpr Word one_bits = 0x3f800000;
constexpr float distance_epsilon_10065984 = 0x1.5798eep-27f;

Byte* at(void* object, unsigned offset) {
    return reinterpret_cast<Byte*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

template<class T> volatile T& field(void* object, unsigned offset) {
    return ogl_frame_field<T>(object, offset);
}

std::uint16_t compare_x87(const volatile float& value, const volatile float& limit) {
    std::uint16_t status;
    __asm__ volatile("flds %1; fcomps %2; fnstsw %%ax"
                     : "=a"(status) : "m"(value), "m"(limit) : "st");
    return status;
}

bool within_x87(const volatile float& value, const volatile float& low, const volatile float& high) {
    if (compare_x87(value, low) & 0x0100u) return false;
    const auto upper = compare_x87(value, high) & 0x4100u;
    return upper == 0x0100u || upper == 0x4000u;
}

// 10055590: the two tested axes use inclusive bounds.
bool contains_ogl_light_position_10055590(void* bounds, void* point) {
    return within_x87(field<float>(point, 0), field<float>(bounds, 0), field<float>(bounds, 0xc)) &&
           within_x87(field<float>(point, 4), field<float>(bounds, 4), field<float>(bounds, 0x10));
}

// 10056180: only a failed first-subtree search is subject to the depth cutoff.
void* find_ogl_light_region_10056180(void* node, void* point, unsigned depth) {
    unsigned child_depth = depth + 1;
    for (;;) {
        if (contains_ogl_light_position_10055590(at(node, 4), point)) {
            if (field<Byte>(node, 0x3c)) return field<void*>(node, 0x40);
            auto* region = find_ogl_light_region_10056180(field<void*>(node, 0x40), point, child_depth);
            if (region || static_cast<std::int32_t>(child_depth) >= 3) return region;
        }
        if (!field<Byte>(node, 0x38) || !contains_ogl_light_position_10055590(at(node, 0x20), point))
            return nullptr;
        if (field<Byte>(node, 0x3d)) return field<void*>(node, 0x44);
        node = field<void*>(node, 0x44);
        ++child_depth;
    }
}

void* select_light_region(void* root, void* point) {
    if (!root) return nullptr;
    if (contains_ogl_light_position_10055590(at(root, 4), point)) {
        if (field<Byte>(root, 0x3c)) return field<void*>(root, 0x40);
        if (auto* region = find_ogl_light_region_10056180(field<void*>(root, 0x40), point, 1))
            return region;
    }
    if (!field<Byte>(root, 0x38) || !contains_ogl_light_position_10055590(at(root, 0x20), point))
        return nullptr;
    if (field<Byte>(root, 0x3d)) return field<void*>(root, 0x44);
    return find_ogl_light_region_10056180(field<void*>(root, 0x44), point, 1);
}

bool above_x87(Wide value, const float& limit) {
    std::uint16_t status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(value), "m"(limit) : "st");
    return (status & 0x4100u) == 0;
}

// 10010050: only the first operand of the Z product stays wide.
float accumulate_ogl_point_light_10010050(void* light, float* direction, void* point) {
    float delta[3];
    for (unsigned i = 0; i != 2; ++i)
        binding_store_float(delta + i, static_cast<Wide>(field<float>(point, 4 * i)) - field<float>(light, 0x48 + 4 * i));
    const Wide z = static_cast<Wide>(field<float>(point, 8)) - field<float>(light, 0x50);
    binding_store_float(delta + 2, z);
    const Wide dist_y = static_cast<Wide>(delta[1]) * delta[1];
    const Wide dist_x = static_cast<Wide>(delta[0]) * delta[0];
    float weight;
    binding_store_float(&weight, 1 / (((z * delta[2]) + dist_y) + dist_x + distance_epsilon_10065984));
    normalize_ogl_vector_10057e50(delta);

    Wide brightest = field<float>(light, 0x30);
    const float green = field<float>(light, 0x34);
    if (!above_x87(brightest, green)) brightest = field<float>(light, 0x34);
    const float blue = field<float>(light, 0x38);
    if (!above_x87(brightest, blue)) brightest = field<float>(light, 0x38);
    const Wide scale = brightest * weight;
    for (unsigned i = 0; i != 3; ++i)
        binding_store_float(direction + i, static_cast<Wide>(delta[i]) * scale + direction[i]);
    return weight;
}

void add_point_light_colors(void* instance, void* light, Wide weight) {
    for (unsigned i = 0; i != 12; i += 4) {
        auto& color = field<float>(instance, diffuse + i);
        color = static_cast<float>(weight * field<float>(light, 0x30 + i) + color);
    }
    for (unsigned i = 0; i != 12; i += 4) {
        auto& color = field<float>(instance, ambient + i);
        color = static_cast<float>(weight * field<float>(light, 0x3c + i) + color);
    }
}

void add_binary32(const volatile float& left, const volatile float& right, volatile float& out) {
    out = static_cast<float>(static_cast<Wide>(left) + right);
}

void clamp_color(void* colors, unsigned offset) {
    if ((compare_x87(field<float>(colors, offset), ogl_upload_one_100653d0) & 0x4100u) == 0)
        field<Word>(colors, offset) = one_bits;
}

void negate_binary32(const float& value, volatile float& out) {
    __asm__ volatile("flds %1; fchs; fstps %0" : "=m"(out) : "m"(value) : "st");
}

void copy_light_colors_to_material() {
    auto* const state = ogl_scene_light_state_1017a8c8;
    auto* const input = ogl_lighting_inputs_10072430;
    auto* const a = ogl_stored_ambient_1017a82c;
    auto* const d = ogl_stored_diffuse_1017a804;
    const Wide red = static_cast<Wide>(field<float>(state, 0x10)) + field<float>(state, 0);
    field<Word>(a, 8) = field<Word>(state, 0x18);
    field<Word>(a, 0) = field<Word>(state, 0x10);
    field<float>(input, 4) = static_cast<float>(red);

    const Wide green = static_cast<Wide>(field<float>(state, 4)) + field<float>(state, 0x14);
    field<Word>(a, 4) = field<Word>(state, 0x14);
    field<Word>(d, 4) = field<Word>(state, 4);
    field<Word>(a, 0xc) = field<Word>(state, 0x1c);
    field<float>(input, 8) = static_cast<float>(green);

    const Wide blue = static_cast<Wide>(field<float>(state, 8)) + field<float>(state, 0x18);
    field<Word>(d, 0) = field<Word>(state, 0);
    field<Byte>(input, 0x11) = 1;
    field<Word>(d, 8) = field<Word>(state, 8);
    field<Word>(d, 0xc) = field<Word>(state, 0xc);
    field<float>(input, 0xc) = static_cast<float>(blue);

    // Unlike red and blue, compare green before rounding it to float.
    clamp_color(input, 4);
    if (above_x87(green, ogl_upload_one_100653d0)) field<Word>(input, 8) = one_bits;
    clamp_color(input, 0xc);
}
} // namespace

// rend_ogl.dll 10051CF0..10051FCE.
void __fastcall update_ogl_instance_lighting_10051cf0(void* scene, void*, void* instance) {
    auto* lights = field<void**>(scene, 0x2bf35);
    auto* const point = at(field<void*>(instance, 0x474), 0x44);
    for (unsigned offset = diffuse; offset != position; offset += 0x10) {
        for (unsigned i = 0; i != 12; i += 4) field<Word>(instance, offset + i) = 0;
        field<Word>(instance, offset + 12) = one_bits;
    }
    float direction[3]{0.0f, 0.0f, -2.0f};
    auto count = field<Word>(scene, 0x2bf29);
    if (count) {
        if (auto* region = select_light_region(field<void*>(scene, 0x2bfa6), point)) {
            lights = field<void**>(region, 0x6c);
            count = field<Word>(region, 0x60);
        }
        for (Word i = 0; i != count; ++i) {
            auto* const light = lights[i];
            add_point_light_colors(instance, light, accumulate_ogl_point_light_10010050(light, direction, point));
        }
        for (unsigned i = 0; i != 12; i += 4) {
            auto& dst = field<float>(instance, ambient + i);
            add_binary32(field<float>(scene, 0x2bf4a + i), dst, dst);
        }
    } else {
        lights = field<void**>(scene, 0x2bf45);
        count = field<Word>(scene, 0x2bf39);
        for (Word index = 0; index != count; ++index) {
            auto* const light = lights[index];
            for (unsigned i = 0; i != 3; ++i)
                add_binary32(direction[i], field<float>(light, 0x24 + 4 * i), direction[i]);
            for (unsigned i = 0; i != 12; i += 4) {
                auto& dst = field<float>(instance, diffuse + i);
                add_binary32(field<float>(light, 0x0c + i), dst, dst);
            }
            for (unsigned i = 0; i != 12; i += 4) {
                auto& dst = field<float>(instance, ambient + i);
                add_binary32(field<float>(light, 0x18 + i), dst, dst);
            }
        }
    }
    normalize_ogl_vector_10057e50(direction);
    for (unsigned i = 0; i != 12; i += 4) clamp_color(instance, ambient + i);
    for (unsigned i = 0; i != 12; i += 4) clamp_color(instance, diffuse + i);
    for (unsigned i = 0; i != 3; ++i) negate_binary32(direction[i], field<float>(instance, position + 4 * i));
    field<Word>(instance, position + 12) = 0;
}

// rend_ogl.dll 10051FD0..1005205D.
void __fastcall save_ogl_instance_lighting_10051fd0(void* scene) {
    std::memcpy(ogl_saved_light_vector_1017a8b4, ogl_stored_ambient_1017a82c, 16);
    std::memcpy(ogl_saved_light_vector_1017a8f8, ogl_stored_diffuse_1017a804, 16);
    auto* const input = ogl_lighting_inputs_10072430;
    std::memcpy(input + 0x14, input + 4, 12);
    if (!field<Byte>(scene, light_mode)) glEnable(GL_LIGHT0);
}

// rend_ogl.dll 10052060..1005218C.
void __fastcall apply_ogl_instance_lighting_10052060(void* scene, void*, void* instance) {
    if (field<Byte>(scene, light_mode)) return;
    std::memcpy(ogl_scene_light_state_1017a8c8, at(instance, diffuse), sizeof ogl_scene_light_state_1017a8c8);
    copy_light_colors_to_material();
    glLightfv(GL_LIGHT0, GL_POSITION, reinterpret_cast<const GLfloat*>(ogl_scene_light_state_1017a8c8 + 0x20));
}

// rend_ogl.dll 10052190..10052233.
void __fastcall restore_ogl_instance_lighting_10052190(void* scene) {
    auto* const input = ogl_lighting_inputs_10072430;
    if (!field<Byte>(scene, light_mode)) {
        glDisable(GL_LIGHTING);
        glDisable(GL_LIGHT0);
        field<Byte>(input, 0x11) = 0;
    }
    std::memcpy(ogl_stored_ambient_1017a82c, ogl_saved_light_vector_1017a8b4, 16);
    std::memcpy(ogl_stored_diffuse_1017a804, ogl_saved_light_vector_1017a8f8, 16);
    std::memcpy(input + 4, input + 0x14, 12);
}
} // namespace nr::graphics
