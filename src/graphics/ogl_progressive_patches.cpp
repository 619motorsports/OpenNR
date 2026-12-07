#include "../platform/msvc_alias.h"
#include "ogl_configuration_filter.h"
#include "ogl_depth_atlas.h"
#include "ogl_first_context.h"
#include "ogl_lod_control.h"

#include <cstddef>
#include <cstdint>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {
namespace {
#pragma pack(push, 1)
struct VertexStreams {
    std::uint8_t prefix[0x30];
    std::uint32_t position_stride;
    volatile float* positions;
    std::uint32_t normal_stride;
    volatile float* normals;
};

struct TextureChannel {
    volatile float* values;
    std::uint32_t stride;
};

struct VertexPatch {
    VertexStreams streams;
    std::uint8_t gap[5];
    TextureChannel channels[9];
};

struct TriangleList {
    std::uint8_t prefix[0x34];
    volatile std::uint32_t* indices;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((offsetof(VertexStreams, position_stride) == 0x30), "");
NR_ASSERT_LAYOUT_32((offsetof(VertexStreams, positions) == 0x34), "");
NR_ASSERT_LAYOUT_32((offsetof(VertexStreams, normal_stride) == 0x38), "");
NR_ASSERT_LAYOUT_32((offsetof(VertexStreams, normals) == 0x3c), "");
NR_ASSERT_LAYOUT_32((offsetof(VertexPatch, channels) == 0x45), "");
NR_ASSERT_LAYOUT_32((sizeof(TextureChannel) == 8 && offsetof(TextureChannel, stride) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(TriangleList, indices) == 0x34), "");

template<bool Add, unsigned Components>
void patch_vertex_stream(volatile float* destination, std::uint32_t stride,
                         const volatile float* delta, const volatile std::uint32_t* indices,
                         std::int32_t count) {
    for (std::int32_t i = 0; i < count; ++i) {
        auto* vertex = destination + stride * indices[i];
        for (unsigned component = 0; component < Components; ++component) {
            if constexpr (Add) {
                const float change = delta[component];
                vertex[component] = static_cast<float>(static_cast<long double>(change) + vertex[component]);
            } else {
                const float value = vertex[component];
                vertex[component] = static_cast<float>(static_cast<long double>(value) - delta[component]);
            }
        }
        delta += Components;
    }
}

template<bool Add>
void patch_vertices(void* receiver, std::int32_t count, const std::uint32_t* indices,
                    const void* data) {
    if (count <= 0) return;

    const auto& mesh = *static_cast<const volatile VertexStreams*>(receiver);
    const auto& patch = *static_cast<const volatile VertexPatch*>(data);
    if (const auto* delta = patch.streams.positions) {
        const auto stride = mesh.position_stride;
        auto* positions = mesh.positions;
        if (stride == 3) {
            patch_vertex_stream<Add, 3>(positions, stride, delta, indices, count);
        } else {
            patch_vertex_stream<Add, 4>(positions, stride, delta, indices, count);
        }
    }
    if (const auto* delta = patch.streams.normals) {
        const auto stride = mesh.normal_stride;
        auto* normals = mesh.normals;
        patch_vertex_stream<Add, 3>(normals, stride, delta, indices, count);
    }

    // 10027C5F / 10027DC0: the packed channel supplies both source and destination.
    for (const auto& channel : patch.channels) {
        if (auto* values = channel.values) {
            patch_vertex_stream<Add, 2>(values, channel.stride, values, indices, count);
        }
    }
}

template<bool Add>
std::uint32_t patch_index(std::uint32_t value, std::uint32_t delta) {
    if constexpr (Add) return value + delta;
    return value - delta;
}

template<bool Add>
void patch_triangles(void* receiver, std::uint32_t count, const volatile std::uint32_t* indices,
                     const volatile std::uint32_t* delta) {
    if (count == 0) return;

    auto* triangles = static_cast<const volatile TriangleList*>(receiver)->indices;
    do {
        auto* triangle = triangles + 3u * *indices++;
        // Read the next delta before the preceding store, even if the arrays overlap.
        const auto first_delta = delta[0];
        const auto first = patch_index<Add>(triangle[0], first_delta);
        const auto second_delta = delta[1];
        triangle[0] = first;
        const auto second = patch_index<Add>(triangle[1], second_delta);
        const auto third_delta = delta[2];
        triangle[1] = second;
        triangle[2] = patch_index<Add>(triangle[2], third_delta);
        delta += 3;
    } while (--count != 0);
}

template<class Method>
Method mesh_method(void* object, std::size_t offset) {
    return ogl_frame_field<Method>(ogl_frame_field<void*>(object, 0), offset);
}
}

// 10027B60..10027CBB: ECX is the receiver; RET 0xC pops the three stack arguments.
void __fastcall add_ogl_progressive_vertex_patch_10027b60(
    void* receiver, void*, std::int32_t count, const std::uint32_t* indices, const void* data) {
    patch_vertices<true>(receiver, count, indices, data);
}

// 10027CC0..10027E1C
void __fastcall subtract_ogl_progressive_vertex_patch_10027cc0(
    void* receiver, void*, std::int32_t count, const std::uint32_t* indices, const void* data) {
    patch_vertices<false>(receiver, count, indices, data);
}

// 10027E20..10027E6D
void __fastcall add_ogl_progressive_triangle_patch_10027e20(
    void* receiver, void*, std::uint32_t count, const std::uint32_t* indices, const std::uint32_t* data) {
    patch_triangles<true>(receiver, count, indices, data);
}

// 10027E70..10027EBD
void __fastcall subtract_ogl_progressive_triangle_patch_10027e70(
    void* receiver, void*, std::uint32_t count, const std::uint32_t* indices, const std::uint32_t* data) {
    patch_triangles<false>(receiver, count, indices, data);
}

namespace {
template<bool Add>
std::int32_t step_mesh(void* mesh) {
    const auto level = ogl_frame_field<std::uint32_t>(mesh, 0x38);
    auto* list = ogl_frame_field<void**>(mesh, 0x48);
    auto* patch = ogl_frame_field<void*>(list, (Add ? level : level - 1u) * 4u);

    const auto vertex_total = ogl_frame_field<std::uint32_t>(mesh, 0x2c);
    const auto triangle_total = ogl_frame_field<std::uint32_t>(mesh, 0x30);
    const auto vertex_change = ogl_frame_field<std::uint32_t>(patch, 0x2c);
    const auto* vertex_indices = ogl_frame_field<const std::uint32_t*>(patch, 0x34);
    ogl_frame_field<std::uint32_t>(mesh, 0x2c) = patch_index<Add>(vertex_total, vertex_change);
    const auto triangle_change = ogl_frame_field<std::uint32_t>(patch, 0x3c);
    const auto vertex_count = ogl_frame_field<std::int32_t>(patch, 0x30);
    ogl_frame_field<std::uint32_t>(mesh, 0x30) = patch_index<Add>(triangle_total, triangle_change);
    const auto* vertex_data = ogl_frame_field<const void*>(patch, 0x38);
    auto* vertices = ogl_frame_field<void*>(mesh, 0x40);
    if constexpr (Add) {
        add_ogl_progressive_vertex_patch_10027b60(vertices, nullptr, vertex_count, vertex_indices, vertex_data);
    } else {
        subtract_ogl_progressive_vertex_patch_10027cc0(vertices, nullptr, vertex_count, vertex_indices, vertex_data);
    }

    const auto* triangle_data = ogl_frame_field<const std::uint32_t*>(patch, 0x48);
    const auto* triangle_indices = ogl_frame_field<const std::uint32_t*>(patch, 0x44);
    const auto triangle_count = ogl_frame_field<std::uint32_t>(patch, 0x40);
    auto* triangles = ogl_frame_field<void*>(mesh, 0x44);
    if constexpr (Add) {
        add_ogl_progressive_triangle_patch_10027e20(triangles, nullptr, triangle_count, triangle_indices, triangle_data);
    } else {
        subtract_ogl_progressive_triangle_patch_10027e70(triangles, nullptr, triangle_count, triangle_indices, triangle_data);
    }

    const auto next = patch_index<Add>(ogl_frame_field<std::uint32_t>(mesh, 0x38), 1);
    ogl_frame_field<std::uint32_t>(mesh, 0x38) = next;
    return static_cast<std::int32_t>(next);
}

// 10027EC0, bias at 10066684.
__declspec(noinline) void __fastcall set_ogl_progressive_mesh_level_10027ec0(void* mesh, void*, float ratio) {
    const auto range = static_cast<std::int32_t>(ogl_frame_field<std::uint32_t>(mesh, 0x34) - 1u);
    const auto value = static_cast<long double>(range) * ratio + 0.49f;
    const auto target = static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::int64_t>(value)));
    const auto previous = ogl_frame_field<std::int32_t>(mesh, 0x38);
    if (previous < target) {
        while (step_mesh<true>(mesh) < target) {}
    } else if (previous > target) {
        while (step_mesh<false>(mesh) > target) {}
    }
    ogl_frame_field<std::int32_t>(mesh, 0x38) = target;
}
}

// 10027FC0. Material and vertex callbacks may replace the mesh's children.
void __fastcall draw_ogl_progressive_mesh_10027fc0(void* mesh) {
    if (!test_ogl_atlas_bounds_1004b670(ogl_frustum_plane_manager_1017a914, nullptr,
                                      static_cast<std::uint8_t*>(mesh) + 0x10)) return;
    const auto ratio = static_cast<float>(1.0L - ogl_lod_value_10070ff8);
    set_ogl_progressive_mesh_level_10027ec0(mesh, nullptr, ratio);

    using NoArguments = void (__thiscall*)(void*);
    using ApplyMaterial = void (__thiscall*)(void*, std::uint32_t);
    using ApplyPacket = void (__thiscall*)(void*, const void*, const void*);
    const auto triangle_count = ogl_frame_field<std::uint32_t>(mesh, 0x30);
    auto* triangles = ogl_frame_field<void*>(mesh, 0x44);
    auto* material_parent = ogl_frame_field<void*>(mesh, 0x3c);
    ogl_frame_field<std::uint32_t>(triangles, 0x30) = triangle_count * 3u;
    auto* materials = ogl_frame_field<void*>(material_parent, 0x5c);
    const auto count = ogl_frame_field<std::int32_t>(materials, 0x1c);
    auto* vertices = ogl_frame_field<void*>(mesh, 0x40);
    mesh_method<NoArguments>(vertices, 0x44)(vertices);

    auto& current_material = ogl_frame_field<void*>(ogl_configuration_masks_1016d960, 8);
    for (std::int32_t i = 0; i < count; ++i) {
        material_parent = ogl_frame_field<void*>(mesh, 0x3c);
        materials = ogl_frame_field<void*>(material_parent, 0x5c);
        auto* previous = current_material;
        auto* material = ogl_frame_field<void*>(materials, 8u + static_cast<std::uint32_t>(i) * 4u);
        if (previous != material) {
            mesh_method<ApplyMaterial>(material, 0x0c)(material, 0);
            current_material = material;
        }

        material_parent = ogl_frame_field<void*>(mesh, 0x3c);
        vertices = ogl_frame_field<void*>(mesh, 0x40);
        const auto apply_packet = mesh_method<ApplyPacket>(vertices, 0x48);
        materials = ogl_frame_field<void*>(material_parent, 0x5c);
        const auto* packet = static_cast<std::uint8_t*>(materials) + 0x24u + static_cast<std::uint32_t>(i) * 28u;
        apply_packet(vertices, packet, static_cast<std::uint8_t*>(material_parent) + 0x38);
        triangles = ogl_frame_field<void*>(mesh, 0x44);
        mesh_method<NoArguments>(triangles, 0x48)(triangles);
    }
}
}
