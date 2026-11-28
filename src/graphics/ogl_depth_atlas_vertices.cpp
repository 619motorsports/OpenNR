#include "ogl_depth_atlas.h"
#include "ogl_renderer_module.h"

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
namespace nr::graphics {
alignas(4) const std::uint8_t ogl_depth_atlas_view_10065f14[4]{0xcd, 0xcc, 0xcc, 0x3d};
alignas(4) const std::uint8_t ogl_depth_atlas_view_10066674[4]{0xc5, 0x20, 0x80, 0x3f};
alignas(4) const std::uint8_t ogl_depth_atlas_view_10066680[4]{0, 0, 0x20, 0x41};

// Loader-zero scratch ends at the next independently referenced object.
alignas(8) std::uint8_t ogl_depth_atlas_view_100dc3d8[0x40980];
alignas(8) std::uint8_t ogl_depth_atlas_view_1011cd58[0x10260];
alignas(8) std::uint8_t ogl_depth_atlas_view_1012cfe0[0x40980];

// rend_ogl.dll 10026CC0, 106 bytes. Cache each GL pointer at its native sampling point.
void __fastcall bind_ogl_plain_vertices_10026cc0(void* object) {
    auto volatile enable = &glEnableClientState;
    enable(0x8074);
    const auto size = ogl_frame_field<std::uint32_t>(object, 0x30);
    const auto values = ogl_frame_field<void*>(object, 0x34);
    glVertexPointer(size, GL_FLOAT, size * 4u, values);
    const auto present = ogl_frame_field<void*>(object, 0x3C);
    auto volatile disable = &glDisableClientState;
    if (present) {
        enable(0x8075);
        const auto normals = ogl_frame_field<void*>(object, 0x3C);
        glNormalPointer(GL_FLOAT, 12, normals);
    } else disable(0x8075);
    disable(0x8076);
}
namespace {
inline void bind_coordinate_texture(void* appearances, std::uint32_t index) {
    auto* texture = ogl_frame_field<void*>(appearances, index * 4u);
    const auto name_index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
    glBindTexture(GL_TEXTURE_2D, ogl_texture_names_1016d9d0[name_index]);
}
inline void bind_coordinate_array(void* object, std::uint32_t index) {
    const auto size = ogl_frame_field<std::uint32_t>(object, index * 8u + 0x49);
    const auto values = ogl_frame_field<void*>(object, index * 8u + 0x45);
    glTexCoordPointer(size, GL_FLOAT, size * 4u, values);
    glEnableClientState(0x8078);
}
inline void select_coordinate_client(std::uint32_t unit) {
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        const auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
        if (client) client(ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27) + unit);
    }
}
}
// rend_ogl.dll 100271D0, 430 bytes. Publish the count in the original first public home.
__declspec(noinline) void __fastcall bind_ogl_plain_coordinates_100271d0(
    void* object, void*, void* volatile coordinate_word, void* volatile appearances) {
    auto* coordinates = coordinate_word;
    const auto capacity = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
    const auto count = ogl_frame_field<std::uint32_t>(coordinates, 4);
    coordinate_word = reinterpret_cast<void*>(static_cast<std::uintptr_t>(count));
    glDisableClientState(0x8076);
    if (capacity > 1) {
        for (auto unit = count - 1u; static_cast<std::int32_t>(unit) >= 0; --unit) {
            select_coordinate_client(unit);
            if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
                const auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
                if (active) {
                    const auto first = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
                    ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0xC) = unit;
                    active(first + unit);
                }
            }
            const auto index = ogl_frame_field<std::uint32_t>(coordinates, 0xC + unit * 4u);
            bind_coordinate_texture(appearances, index);
            if (index == 6) build_ogl_sphere_coordinates_10026d30(object);
            else bind_coordinate_array(object, index);
        }
        const auto cleanup_count = static_cast<std::int32_t>(count) > 0
            ? static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(coordinate_word)) : count;
        for (auto unit = cleanup_count; static_cast<std::int32_t>(unit) < capacity; ++unit) {
            select_coordinate_client(unit);
            glDisableClientState(0x8078);
        }
        select_coordinate_client(0);
    } else if (static_cast<std::int32_t>(count) > 0) {
        const auto index = ogl_frame_field<std::uint32_t>(coordinates, 0xC);
        bind_coordinate_texture(appearances, index);
        if (index == 6) build_ogl_sphere_coordinates_10026d30(object);
        else bind_coordinate_array(object, index);
    }
}
// rend_ogl.dll 10027380, 5 bytes. A true tail preserves the incoming rectangle home.
__declspec(naked) void __fastcall capture_ogl_plain_coordinates_10027380(void*, void*, void*) {
    __asm {
        jmp build_ogl_depth_coordinates_10026f20
    }
}
namespace {
float atlas_constant(const std::uint8_t* value) {
    return *reinterpret_cast<const float*>(value);
}

long double refine_sphere_inverse(long double value, long double half_square) {
    return (static_cast<long double>(ogl_timing_low_scale_10065818) - value * value * half_square) * value;
}

void sphere_vertex(const volatile float* point, const volatile float* normal,
                   const float* origin, const void* matrix, volatile float* output) {
    const auto x = static_cast<long double>(point[0]) - origin[0];
    const auto y = static_cast<long double>(point[1]) - origin[1];
    const auto z = static_cast<long double>(point[2]) - origin[2];
    const auto rounded_z = static_cast<float>(z);
    const auto square = static_cast<float>(z * rounded_z + y * y + x * x +
        atlas_constant(ogl_material_draw_view_1006667c));
    const auto seed_bits = (0xbe7ffffdu - __builtin_bit_cast(std::uint32_t, square)) >> 1;
    const auto seed = __builtin_bit_cast(float, seed_bits);
    const auto half_square = static_cast<long double>(square) * ogl_region_offset_scale_10065558;
    const auto first = refine_sphere_inverse(seed, half_square);
    const auto inverse = static_cast<float>(refine_sphere_inverse(first, half_square));

    const auto nx = static_cast<float>(static_cast<long double>(inverse) * x);
    const auto ny = static_cast<long double>(inverse) * y;
    const auto nz = static_cast<long double>(inverse) * rounded_z;
    const auto scale = (static_cast<long double>(nx) * normal[0] + ny * normal[1] + nz * normal[2]) *
        atlas_constant(ogl_material_draw_view_10066678);
    const float reflected[]{
        static_cast<float>(scale * normal[0] + nx),
        static_cast<float>(scale * normal[1] + ny),
        static_cast<float>(scale * normal[2] + nz),
    };
    float transformed[3];
    transform_ogl_vector_10058100(transformed, matrix, reflected);
    const auto projection = static_cast<long double>(ogl_upload_one_100653d0) /
        (static_cast<long double>(transformed[2]) + atlas_constant(ogl_depth_atlas_view_10066674));
    const auto center = (static_cast<long double>(transformed[2]) + ogl_upload_one_100653d0) *
        ogl_region_offset_scale_10065558;
    const auto span = __builtin_bit_cast(float, ogl_noise_span_10065e38);
    output[0] = static_cast<float>((static_cast<long double>(transformed[0]) * span + center) * projection);
    output[1] = static_cast<float>((static_cast<long double>(transformed[1]) * span + center) * projection);
}

std::uint8_t depth_color(float value) {
    const auto sign = 0u - (__builtin_bit_cast(std::uint32_t, value) >> 31);
    const auto threshold = static_cast<float>(static_cast<long double>(value) -
        atlas_constant(ogl_depth_atlas_view_10065f14));
    const auto below_threshold = (0u - (__builtin_bit_cast(std::uint32_t, threshold) >> 31)) & 0xffu;
    const auto intensity = (static_cast<long double>(ogl_upload_one_100653d0) -
        static_cast<long double>(value) * atlas_constant(ogl_depth_atlas_view_10066680)) * below_threshold;
    std::uint32_t low, high;
    __asm__ volatile("call *%2" : "=&a"(low), "=&d"(high)
                     : "r"(&truncate_ogl_x87_10059614), "t"(intensity) : "ecx", "cc", "memory", "st");
    return static_cast<std::uint8_t>(low | sign);
}
}

// 10026D30. Round the same intermediates to float as the native sphere path.
void __fastcall build_ogl_sphere_coordinates_10026d30(void* object) {
    auto* frame = ogl_frame_field<void*>(ogl_frustum_plane_manager_1017a914, 0x1804);
    auto* view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    auto* table = ogl_frame_field<const std::uint8_t*>(view, 0);
    const auto read = *reinterpret_cast<const void* (__thiscall* const volatile*)(void*)>(table + 0x10);
    const auto rotation = read(view);
    std::uint32_t matrix[9];
    std::uint32_t extra[9];
    multiply_ogl_matrices3_10057f30(matrix, rotation, frame);
    const auto yaw = static_cast<float>(static_cast<long double>(ogl_frame_field<float>(ogl_renderer_interface_10079e64, 0x10)));
    set_ogl_resource_rotation_10058300(extra, yaw, 0.0f, 0.0f);
    multiply_ogl_matrices3_10057f30(matrix, extra, matrix);
    float origin[3];
    read_ogl_atlas_origin_1004b530(ogl_frustum_plane_manager_1017a914, nullptr, origin);
    auto* normals = ogl_frame_field<const volatile float*>(object, 0x3c);
    auto* points = ogl_frame_field<const volatile float*>(object, 0x34);
    const auto count = ogl_frame_field<std::uint32_t>(object, 0x2c);
    auto* output = reinterpret_cast<volatile float*>(ogl_depth_atlas_view_100dc3d8);
    for (std::uint32_t i = 0; i != count; ++i, points += 3, normals += 3, output += 2)
        sphere_vertex(points, normals, origin, matrix, output);
    glTexCoordPointer(2, GL_FLOAT, 8, ogl_depth_atlas_view_100dc3d8);
    glEnableClientState(0x8078);
}
// 10026F20 converts the atlas rectangle in unsigned coordinates.
void __fastcall build_ogl_depth_coordinates_10026f20(void* object, void*, void* rectangle) {
    auto* rect = static_cast<std::uint8_t*>(rectangle);
    float origin[3];
    float matrix[9];
    transform_ogl_atlas_point_1004b580(ogl_frustum_plane_manager_1017a914, nullptr, origin, rect + 0x28);
    transform_ogl_atlas_matrix_1004b5d0(ogl_frustum_plane_manager_1017a914, nullptr, matrix, rect + 0x34);

    using Word = std::uint32_t;
    auto* renderer = ogl_renderer_interface_10079e64;
    const auto count = ogl_frame_field<Word>(object, 0x2c);
    const auto atlas_width = static_cast<long double>(ogl_frame_field<Word>(renderer, 0x6da));
    const auto atlas_height = static_cast<long double>(ogl_frame_field<Word>(renderer, 0x6de));
    const auto width = ogl_frame_field<Word>(rect, 0x0c) - 1u;
    const auto height = ogl_frame_field<Word>(rect, 0x10) - 1u;
    const auto scale_u = static_cast<float>(static_cast<long double>(width) / atlas_width);
    const auto height_fraction = static_cast<float>(static_cast<long double>(height) / atlas_height);
    const auto left = ogl_frame_field<Word>(rect, 0x04);
    const auto top = ogl_frame_field<Word>(rect, 0x08);
    auto* normals = ogl_frame_field<const volatile float*>(object, 0x3c);
    auto* points = ogl_frame_field<const volatile float*>(object, 0x34);
    const auto base_u = static_cast<float>(static_cast<long double>(left) / atlas_width);
    const auto base_v = static_cast<float>(static_cast<long double>(top) / atlas_height + height_fraction);
    const auto scale_v = -height_fraction;
    const auto inv_x = static_cast<float>(static_cast<long double>(ogl_upload_one_100653d0) /
        ogl_frame_field<float>(rect, 0x14));
    const auto inv_y = static_cast<float>(static_cast<long double>(ogl_upload_one_100653d0) /
        ogl_frame_field<float>(rect, 0x18));

    auto* output = reinterpret_cast<volatile float*>(ogl_depth_atlas_view_1012cfe0);
    auto* colors = static_cast<volatile std::uint8_t*>(ogl_depth_atlas_view_1011cd58);
    for (Word i = 0; i != count; ++i, points += 3, normals += 3, output += 2, colors += 4) {
        const float displaced[]{
            static_cast<float>(static_cast<long double>(points[0]) - origin[0]),
            static_cast<float>(static_cast<long double>(points[1]) - origin[1]),
            static_cast<float>(static_cast<long double>(points[2]) - origin[2]),
        };
        float projected[3];
        transform_ogl_transposed_vector_100581a0(projected, matrix, displaced);
        const auto half = static_cast<long double>(ogl_region_offset_scale_10065558);
        output[0] = static_cast<float>((half - static_cast<long double>(projected[1]) * inv_x) * scale_u + base_u);
        output[1] = static_cast<float>((half - static_cast<long double>(projected[2]) * inv_y) * scale_v + base_v);

        float normal[3];
        transform_ogl_transposed_vector_100581a0(normal, matrix, const_cast<const float*>(normals));
        const auto color = depth_color(normal[0]);
        colors[0] = color;
        colors[1] = color;
        colors[2] = color;
        colors[3] = 0xff;
    }
    glTexCoordPointer(2, GL_FLOAT, 8, ogl_depth_atlas_view_1012cfe0);
    auto volatile enable = &glEnableClientState;
    enable(0x8078);
    glColorPointer(4, GL_UNSIGNED_BYTE, 4, ogl_depth_atlas_view_1011cd58);
    enable(0x8076);
}

}
