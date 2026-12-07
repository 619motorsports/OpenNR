#include "../platform/msvc_alias.h"
#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_point_light.h"
#include "ogl_renderer_module.h"

#include <cstddef>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {

extern volatile std::int32_t ogl_material_ref_stage_1016d970;
const char* __cdecl ogl_compiled_name_1002df00();
extern const char ogl_shape_diagnostic_source_10071c08[] =
    R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\shape.cpp)";

// 10016D50 leaves the three bytes after 0x28 untouched.
void __fastcall construct_ogl_vertex_base_10016d50(void* object) {
    ogl_frame_field<std::uint32_t>(object, 4) = 1;
    ogl_frame_field<const void*>(object, 8) = ogl_pool_table_1006597c;
    for (unsigned offset = 0x0c; offset < 0x28; offset += 4)
        ogl_frame_field<std::uint32_t>(object, offset) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x28) = 0;
    ogl_frame_field<const void*>(object, 0) = ogl_light_reference_base_table_10065938;
    ogl_frame_field<const void*>(object, 8) = ogl_light_archive_base_table_1006592c;
}

void* __fastcall vertex_identity_10016d00(void* self) { return self; }
namespace {
using Word = std::uint32_t;
using Slot = const void*;
using Table = Slot const*;

#pragma pack(push, 1)
struct VertexStream {
    float* values;
    Word width;
};

struct PlainVertexList {
    Table volatile primary;
    Word references;
    Table volatile secondary;
    Word flags;
    float minimum[3];
    float maximum[3];
    std::uint8_t has_bounds;
    std::uint8_t untouched[3];
    Word count;
    Word position_width;
    float* positions;
    Word normal_width;
    float* normals;
    std::int32_t stage;
    std::uint8_t changed_stage;
    VertexStream coordinates[9];
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(PlainVertexList) == 0x8D), "");
NR_ASSERT_LAYOUT_32((offsetof(PlainVertexList, secondary) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(PlainVertexList, minimum) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(PlainVertexList, maximum) == 0x1C), "");
NR_ASSERT_LAYOUT_32((offsetof(PlainVertexList, has_bounds) == 0x28), "");
NR_ASSERT_LAYOUT_32((offsetof(PlainVertexList, count) == 0x2C), "");
NR_ASSERT_LAYOUT_32((offsetof(PlainVertexList, positions) == 0x34), "");
NR_ASSERT_LAYOUT_32((offsetof(PlainVertexList, normals) == 0x3C), "");
NR_ASSERT_LAYOUT_32((offsetof(PlainVertexList, stage) == 0x40), "");
NR_ASSERT_LAYOUT_32((offsetof(PlainVertexList, coordinates) == 0x45), "");

PlainVertexList* __fastcall delete_plain_vertices_1002ded0(PlainVertexList*, void*, Word);
PlainVertexList* __fastcall delete_concrete_plain_vertices_1002df10(PlainVertexList*, void*, Word);

void* __fastcall vertex_identity_10016c60(void* self) { return self; }

Word __fastcall update_plain_stage_1002dea0(PlainVertexList* self) {
    const auto stage = ogl_material_ref_stage_1016d970;
    auto& current = ogl_frame_field<Word>(self, 0x40);
    auto& marker = ogl_frame_field<std::uint8_t>(self, 0x44);
    if (!stage) {
        const auto previous = current;
        current = 0;
        marker = previous != 0;
        return (previous & ~0xffu) | 1u;
    }
    current = static_cast<Word>(stage);
    return (static_cast<Word>(stage) & ~0xffu) | marker;
}

#define VERTEX_SLOT(name) reinterpret_cast<Slot>(&name)
#define VERTEX_SECONDARY \
    VERTEX_SLOT(add_reference_ogl_archive_10023040), \
    VERTEX_SLOT(release_ogl_archive_10023050), nullptr
#define VERTEX_COMMON \
    VERTEX_SLOT(ogl_shared_exit_callback_10057a30), \
    VERTEX_SLOT(ogl_shared_exit_callback_10057a30), \
    VERTEX_SLOT(ogl_default_false_10005b00), \
    VERTEX_SLOT(ogl_empty_one_word_10005bf0), \
    VERTEX_SLOT(ogl_default_true_10005a30), \
    VERTEX_SLOT(ogl_shared_exit_callback_10057a30), \
    VERTEX_SLOT(ogl_shared_exit_callback_10057a30), \
    VERTEX_SLOT(ogl_empty_three_words_10005bd0), \
    VERTEX_SLOT(ogl_empty_three_words_10005bd0), \
    VERTEX_SLOT(ogl_empty_two_words_10005c80), \
    VERTEX_SLOT(ogl_shared_exit_callback_10057a30), \
    VERTEX_SLOT(ogl_shared_exit_callback_10057a30), \
    VERTEX_SLOT(ogl_default_true_10005a30), \
    VERTEX_SLOT(ogl_shared_exit_callback_10057a30), \
    VERTEX_SLOT(bind_ogl_plain_vertices_10026cc0), \
    VERTEX_SLOT(bind_ogl_plain_coordinates_100271d0), \
    VERTEX_SLOT(capture_ogl_plain_coordinates_10027380), \
    VERTEX_SLOT(update_plain_stage_1002dea0)

Slot const plain_base_secondary_10066804[] = { VERTEX_SECONDARY };
Slot const plain_secondary_10066864[] = { VERTEX_SECONDARY };
Slot const plain_base_primary_10066810[] = {
    VERTEX_SLOT(ogl_purecall_1005954c), VERTEX_SLOT(delete_plain_vertices_1002ded0),
    VERTEX_SLOT(vertex_identity_10016d00), VERTEX_COMMON
};
Slot const plain_primary_10066870[] = {
    VERTEX_SLOT(ogl_compiled_name_1002df00), VERTEX_SLOT(delete_concrete_plain_vertices_1002df10),
    VERTEX_SLOT(vertex_identity_10016c60), VERTEX_COMMON
};
NR_ASSERT_LAYOUT_32((sizeof(plain_base_primary_10066810) == 0x54), "");
NR_ASSERT_LAYOUT_32((sizeof(plain_primary_10066870) == 0x54), "");
#undef VERTEX_COMMON
#undef VERTEX_SECONDARY
#undef VERTEX_SLOT

void destroy_plain_vertices_1002b520(PlainVertexList* self) {
    self->primary = plain_base_primary_10066810;
    self->secondary = plain_base_secondary_10066804;
    for (auto& stream : self->coordinates) {
        if (stream.values) ogl_mem_free_10057d08(stream.values);
        stream.values = nullptr;
    }
    if (self->positions) ogl_mem_free_10057d08(self->positions);
    if (self->normals) ogl_mem_free_10057d08(self->normals);
    self->positions = nullptr;
    self->normals = nullptr;
    self->primary = ogl_pool_table_100658bc;
}

PlainVertexList* __fastcall delete_plain_vertices_1002ded0(PlainVertexList* self, void*, Word flags) {
    destroy_plain_vertices_1002b520(self);
    if (flags & 1) ogl_mem_free_10057d08(self);
    return self;
}

// 1002DF10 enters the concrete teardown at 1002B790 before base teardown.
PlainVertexList* __fastcall delete_concrete_plain_vertices_1002df10(PlainVertexList* self, void* edx, Word flags) {
    self->primary = plain_primary_10066870;
    self->secondary = plain_secondary_10066864;
    return delete_plain_vertices_1002ded0(self, edx, flags);
}

// 1002B430 counts non-null trailing planes but copies the selected prefix in order.
float* copy_vertex_planes_1002b430(
    Word count, const double* const (&planes)[4], void* width) {
    const Word components = 1u + (planes[1] != nullptr) + (planes[2] != nullptr) + (planes[3] != nullptr);
    void* allocation;
    float* values = nullptr;
    if (ogl_mem_allocate_10057d0e(&allocation, count * components * 4u))
        values = static_cast<float*>(allocation);
    if (values && count) {
        for (Word channel = 0; channel != components; ++channel) {
            auto* input = static_cast<const volatile double*>(planes[channel]);
            auto* output = static_cast<volatile float*>(values + channel);
            for (Word i = 0; i != count; ++i, output += components)
                *output = static_cast<float>(static_cast<long double>(input[i]));
        }
    }
    ogl_frame_field<Word>(width, 0) = components;
    return values;
}

const double* vertex_plane(void* descriptor, Word offset) {
    return ogl_frame_field<const double*>(descriptor, offset);
}

float* copy_descriptor_stream(
    Word count, void* descriptor, Word offset, const double* first, bool fourth, void* width) {
    const double* const planes[] = {
        first, vertex_plane(descriptor, offset + 4),
        vertex_plane(descriptor, offset + 8), fourth ? vertex_plane(descriptor, offset + 12) : nullptr
    };
    return copy_vertex_planes_1002b430(count, planes, width);
}

// 1002B2E0 copies five optional streams in native failure order.
bool copy_plain_coordinates_1002b2e0(PlainVertexList* self, void* descriptor, bool marked) {
    constexpr Word offset[] = {4, 0x14, 0x44, 0x54, 0x34};
    constexpr Word index[] = {2, 7, 4, 5, 0};
    for (Word i = 0; i != 5; ++i) {
        const auto* first = vertex_plane(descriptor, offset[i]);
        if (!first) continue;
        auto& stream = self->coordinates[index[i]];
        stream.values = copy_descriptor_stream(self->count, descriptor, offset[i], first, true, &stream.width);
        if (!stream.values) return false;
    }
    if (vertex_plane(descriptor, 0x44)) self->flags |= 2;
    if (self->normals) self->flags |= 1;
    else if (!(self->flags & 2)) self->flags |= 4;
    if (marked) self->flags |= 0x80;
    return true;
}

std::uint16_t compare_vertex_axis(long double value, const volatile float& limit) {
    const long double rhs = static_cast<long double>(limit);
    if (value > rhs) return 0x0000u;
    if (value < rhs) return 0x0100u;
    if (value == rhs) return 0x4000u;
    return 0x4500u;
}

bool below_vertex_limit(std::uint16_t status) {
    const auto order = status & 0x0500u;
    return order == 0x0100u || order == 0x0400u;
}

// 1002B647. Compare as floats but keep the raw Y and Z words when setting bounds.
void bound_plain_vertices(void* self, const float* values, Word count) {
    auto& present = ogl_frame_field<std::uint8_t>(self, 0x28);
    present = 0;
    for (Word i = 0; i != count; ++i, values += 3) {
        const auto* point = static_cast<const volatile float*>(values);
        const auto x = static_cast<long double>(point[0]);
        if (!present) {
            present = 1;
            ogl_frame_field<float>(self, 0x1c) = static_cast<float>(x);
            ogl_frame_field<float>(self, 0x10) = static_cast<float>(x);
            for (Word axis = 1; axis != 3; ++axis) {
                const auto bits = reinterpret_cast<const volatile Word*>(point)[axis];
                ogl_frame_field<Word>(self, 0x1c + 4 * axis) = bits;
                ogl_frame_field<Word>(self, 0x10 + 4 * axis) = bits;
            }
        } else {
            auto& max_x = ogl_frame_field<float>(self, 0x1c);
            auto& min_x = ogl_frame_field<float>(self, 0x10);
            if (!(compare_vertex_axis(x, max_x) & 0x4100u)) max_x = static_cast<float>(x);
            if (below_vertex_limit(compare_vertex_axis(x, min_x))) min_x = static_cast<float>(x);
            for (Word axis = 1; axis != 3; ++axis) {
                const auto maximum = 0x1c + 4 * axis;
                const auto minimum = 0x10 + 4 * axis;
                if (!(compare_vertex_axis(point[axis], ogl_frame_field<float>(self, maximum)) & 0x4100u))
                    ogl_frame_field<Word>(self, maximum) = reinterpret_cast<const volatile Word*>(point)[axis];
                if (below_vertex_limit(compare_vertex_axis(point[axis], ogl_frame_field<float>(self, minimum))))
                    ogl_frame_field<Word>(self, minimum) = reinterpret_cast<const volatile Word*>(point)[axis];
            }
        }
    }
}

// 1002B590 is the cdecl body entered by the descriptor adapter at 1002DA60.
void* create_plain_vertices_1002b590(void* descriptor, bool marked) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(PlainVertexList)) || !storage) return nullptr;
    auto* self = static_cast<PlainVertexList*>(storage);
    construct_ogl_vertex_base_10016d50(self);
    self->position_width = 0;
    self->positions = nullptr;
    self->normal_width = 0;
    self->normals = nullptr;
    self->stage = 1;
    self->changed_stage = 0;
    for (auto& stream : self->coordinates) stream = {};
    self->primary = plain_primary_10066870;
    self->secondary = plain_secondary_10066864;
    self->count = ogl_frame_field<Word>(descriptor, 0x70);

    if (const auto* first = vertex_plane(descriptor, 0x74)) {
        self->positions = copy_descriptor_stream(self->count, descriptor, 0x74, first, true, &self->position_width);
        if (!self->positions) {
            release_ogl_object_100060a0(self);
            return nullptr;
        }
        if (self->position_width == 3) {
            const auto count = ogl_frame_field<Word>(descriptor, 0x70);
            if (static_cast<std::int32_t>(count) > 0) bound_plain_vertices(self, self->positions, count);
        }
    }
    if (const auto* first = vertex_plane(descriptor, 0x84)) {
        self->normals = copy_descriptor_stream(ogl_frame_field<Word>(descriptor, 0x70),
            descriptor, 0x84, first, false, &self->normal_width);
        if (!self->normals) {
            release_ogl_object_100060a0(self);
            return nullptr;
        }
    }
    if (copy_plain_coordinates_1002b2e0(self, static_cast<std::uint8_t*>(descriptor) + 0xC, marked) &&
        !consume_ogl_error_100143b3(ogl_shape_diagnostic_source_10071c08, 0x1665, 1))
        return self;

    release_ogl_object_100060a0(self);
    return nullptr;
}
}

void destroy_ogl_plain_vertex_storage(void* object) {
    destroy_plain_vertices_1002b520(static_cast<PlainVertexList*>(object));
}

std::uint32_t __fastcall update_ogl_plain_vertex_stage(void* object) {
    return update_plain_stage_1002dea0(static_cast<PlainVertexList*>(object));
}

float* copy_ogl_vertex_planes(std::uint32_t count, const double* const (&planes)[4], void* width) {
    return copy_vertex_planes_1002b430(count, planes, width);
}

bool copy_ogl_vertex_coordinates(void* object, void* descriptor, bool marked) {
    return copy_plain_coordinates_1002b2e0(static_cast<PlainVertexList*>(object), descriptor, marked);
}

void bound_ogl_plain_vertices(void* object, const float* values, Word count) {
    bound_plain_vertices(object, values, count);
}

void* __cdecl create_ogl_plain_vertex_list_descriptor_1002da60(void* descriptor, Word, Word marked) {
    return create_plain_vertices_1002b590(descriptor, (marked & 0xFFu) != 0);
}
}
