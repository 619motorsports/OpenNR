#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_first_context.h"
#include "ogl_gamma_control.h"

#include <GL/gl.h>
#include <cstddef>
#include <intrin.h>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {
void bound_ogl_plain_vertices(void*, const float*, std::uint32_t);
void destroy_ogl_plain_vertex_storage(void*);
std::uint32_t __fastcall update_ogl_plain_vertex_stage(void*);
float* copy_ogl_vertex_planes(std::uint32_t, const double* const (&)[4], void*);
bool copy_ogl_vertex_coordinates(void*, void*, bool);
const char* __cdecl ogl_compiled_name_1002df40();

namespace {
using Word = std::uint32_t;
using Count = std::int32_t;
using Byte = std::uint8_t;
using Slot = const void*;
using Table = Slot const*;

#pragma pack(push, 1)
struct RegionSource {
    const char* scalar_name;
    Count bit_count;
    Word first_bit;
    Count count;
    const Word* indices;
    const double* positions[4];
    const double* normals[3];
    const double* alpha;
};

struct VertexSource {
    Byte archive_header[0x0c];
    Byte coordinates[0x64];
    Word count;
    const double* positions[4];
    const double* normals[3];
    const double* alpha;
    Count region_count;
    const RegionSource* regions;
};

struct Region {
    OglPoolStorage* scalar;
    Word mask;
    Word first_bit;
    float bit_scale;
    Count count;
    Word* indices;
    Word position_width;
    float* positions;
    float* normals;
    float* alpha;
};

struct CoordinateStream {
    float* values;
    Word width;
};

struct Color {
    Byte red, green, blue, alpha;
};

struct RegionMorphVertices {
    Table volatile methods;
    Word references;
    Table volatile archive;
    Word flags;
    float minimum[3], maximum[3];
    Byte has_bounds;
    Byte padding[3];
    Word count;
    Word position_width;
    float* volatile positions;
    Word normal_width;
    float* volatile normals;
    Word stage;
    Byte changed_stage;
    CoordinateStream coordinates[9];
    Word shared_mask;
    Count loaded_regions;
    Region* regions;
    float* volatile base_positions;
    float* volatile base_normals;
    Color* base_colors;
    Color* colors;
};
#pragma pack(pop)

static_assert(sizeof(RegionSource) == 0x34 && offsetof(RegionSource, alpha) == 0x30);
static_assert(sizeof(VertexSource) == 0x9c && offsetof(VertexSource, count) == 0x70 &&
              offsetof(VertexSource, regions) == 0x98);
static_assert(sizeof(Region) == 0x28 && offsetof(Region, position_width) == 0x18);
static_assert(sizeof(RegionMorphVertices) == 0xa9 && offsetof(RegionMorphVertices, archive) == 8 &&
              offsetof(RegionMorphVertices, count) == 0x2c && offsetof(RegionMorphVertices, stage) == 0x40 &&
              offsetof(RegionMorphVertices, coordinates) == 0x45 && offsetof(RegionMorphVertices, shared_mask) == 0x8d &&
              offsetof(RegionMorphVertices, regions) == 0x95 && offsetof(RegionMorphVertices, colors) == 0xa5);
static_assert(sizeof(Color) == 4 && sizeof(long double) > sizeof(double));

struct MethodTables { Slot archive[3]; Slot primary[21]; };
static_assert(sizeof(MethodTables) == 0x60 && offsetof(MethodTables, primary) == 0x0c);

void* __fastcall delete_region_morph_1002df50(RegionMorphVertices*, void*, Word);
void __fastcall bind_region_morph_10027390(RegionMorphVertices*);
void __fastcall bind_region_coordinates_10027170(RegionMorphVertices*, void*, void*, void*);
void __fastcall capture_region_coordinates_100271c0(void*, void*, void*);
void* __fastcall region_identity_10016ca0(void* self) { return self; }

#define SLOT(fn) reinterpret_cast<Slot>(&fn)
const MethodTables region_tables{
    {SLOT(add_reference_ogl_archive_10023040), SLOT(release_ogl_archive_10023050), nullptr},
    {SLOT(ogl_compiled_name_1002df40), SLOT(delete_region_morph_1002df50), SLOT(region_identity_10016ca0),
     SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_shared_exit_callback_10057a30),
     SLOT(ogl_default_false_10005b00), SLOT(ogl_empty_one_word_10005bf0), SLOT(ogl_default_true_10005a30),
     SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_shared_exit_callback_10057a30),
     SLOT(ogl_empty_three_words_10005bd0), SLOT(ogl_empty_three_words_10005bd0),
     SLOT(ogl_empty_two_words_10005c80), SLOT(ogl_shared_exit_callback_10057a30),
     SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_default_true_10005a30),
     SLOT(ogl_shared_exit_callback_10057a30), SLOT(bind_region_morph_10027390),
     SLOT(bind_region_coordinates_10027170), SLOT(capture_region_coordinates_100271c0),
     SLOT(update_ogl_plain_vertex_stage)}
};
#undef SLOT

void* allocate(Word bytes) {
    void* storage;
    return ogl_mem_allocate_10057d0e(&storage, bytes) ? storage : nullptr;
}

void free_storage(void* storage) {
    if (storage) ogl_mem_free_10057d08(storage);
}

void copy_words(void* to, const void* from, Word bytes) {
    __movsd(static_cast<unsigned long*>(to), static_cast<const unsigned long*>(from), bytes / 4u);
}

void construct_region_morph_1002b7b0(RegionMorphVertices& self) {
    self.references = 1;
    self.archive = ogl_pool_table_1006597c;
    self.flags = 0;
    for (auto& bound : self.minimum) bound = 0;
    for (auto& bound : self.maximum) bound = 0;
    self.has_bounds = 0;
    self.stage = 1;
    self.position_width = self.normal_width = 0;
    self.positions = self.normals = nullptr;
    self.changed_stage = 0;
    for (auto& stream : self.coordinates) stream = {};
    self.shared_mask = 0;
    self.loaded_regions = 0;
    self.regions = nullptr;
    self.base_positions = self.base_normals = nullptr;
    self.base_colors = self.colors = nullptr;
    self.methods = region_tables.primary;
    self.archive = region_tables.archive;
}

// The array stores its allocated count before the first record. Even a
// partly loaded record owns the fields it has already filled in.
Region* allocate_regions(Word count) {
    auto* cookie = static_cast<Word*>(allocate(4u + count * sizeof(Region)));
    if (!cookie) return nullptr;
    *cookie = count;
    auto* regions = reinterpret_cast<Region*>(cookie + 1);
    if (static_cast<Count>(count - 1u) >= 0)
        for (Word i = 0; i < count; ++i) regions[i] = {};
    return regions;
}

void destroy_region_1002df80(Region& region) {
    free_storage(region.positions);
    free_storage(region.normals);
    free_storage(region.indices);
    free_storage(region.alpha);
    if (auto* scalar = region.scalar) {
        using Release = bool (__fastcall*)(void*);
        auto* archive = scalar->bytes + 8;
        reinterpret_cast<Release>(const_cast<void*>(ogl_frame_field<Table>(archive, 0)[1]))(archive);
    }
    region.scalar = nullptr;
    region.indices = nullptr;
    region.positions = region.normals = region.alpha = nullptr;
    region.count = 0;
}

void* __fastcall delete_region_morph_1002df50(RegionMorphVertices* self, void*, Word flags) {
    auto* regions = self->regions;
    self->methods = region_tables.primary;
    self->archive = region_tables.archive;
    self->shared_mask = 0;
    self->loaded_regions = 0;
    if (regions) {
        auto* cookie = reinterpret_cast<Word*>(regions) - 1;
        auto count = *cookie;
        if (static_cast<Count>(count - 1u) >= 0)
            while (count != 0) destroy_region_1002df80(regions[--count]);
        ogl_mem_free_10057d08(cookie);
    }
    free_storage(self->base_positions);
    free_storage(self->base_normals);
    free_storage(self->base_colors);
    free_storage(self->colors);
    self->regions = nullptr;
    self->base_positions = self->base_normals = nullptr;
    self->base_colors = self->colors = nullptr;
    destroy_ogl_plain_vertex_storage(self);
    if (flags & 1u) ogl_mem_free_10057d08(self);
    return self;
}

struct ScalarKey {
    char name[32];
    void* value;
};
static_assert(sizeof(ScalarKey) == 0x24);

// Return the type view from the registry, not its containing reference object.
void* lookup_scalar_10021450(void* registry, const char* name) {
    char copied[32];
    ogl_strncpy_10059c00(copied, name, 32);
    auto* tree = ogl_frame_field<void*>(ogl_shader_registry_1007a660, 0);
    if (!tree) tree = static_cast<Byte*>(registry) + 0x0c;
    if (!ogl_frame_field<Word>(tree, 0)) return nullptr;
    auto* root = ogl_frame_field<void*>(tree, 0x0c);
    ScalarKey key;
    ogl_strncpy_10059c00(key.name, copied, 32);
    key.value = ogl_frame_field<void*>(root, 0x30);
    void* found;
    find_ogl_scalar_registry_10023150(tree, nullptr, &found, &key);
    return found == static_cast<Byte*>(tree) + 4 ? nullptr : ogl_frame_field<void*>(found, 0x30);
}

OglPoolStorage* retain_scalar(OglPoolStorage* scalar) {
    add_reference_ogl_object_100060d0(scalar);
    return scalar;
}

}

OglPoolStorage* __cdecl acquire_ogl_state_variable_10021e90(const char* name) {
    if (auto* typed = lookup_scalar_10021450(ogl_frame_field<void*>(ogl_point_light_registry_1007a65c, 0), name)) {
        if (ogl_frame_field<Word>(typed, 4) != 1) return nullptr;
        return retain_scalar(reinterpret_cast<OglPoolStorage*>(static_cast<Byte*>(typed) - 0x2c));
    }
    if (!compare_ogl_name_100641f0(name, "hour")) return retain_scalar(ogl_pool_1007a664);
    if (!compare_ogl_name_100641f0(name, "minute")) return retain_scalar(ogl_pool_1007a668);
    if (!compare_ogl_name_100641f0(name, "second")) return retain_scalar(ogl_pool_1007a66c);

    auto* scalar = static_cast<OglPoolStorage*>(allocate(sizeof(OglPoolStorage)));
    if (!scalar) return nullptr;
    ogl_frame_field<Word>(scalar, 4) = 1;
    ogl_frame_field<void*>(scalar, 8) = ogl_pool_table_1006597c;
    for (Word offset = 0x0c; offset < 0x28; offset += 4) ogl_frame_field<Word>(scalar, offset) = 0;
    ogl_frame_field<Byte>(scalar, 0x28) = 0;
    ogl_frame_field<Word>(scalar, 0x30) = 1;
    ogl_frame_field<void*>(scalar, 0x2c) = ogl_pool_table_10065ef4;
    ogl_frame_field<void*>(scalar, 0x34) = ogl_pool_table_100665a4;
    ogl_frame_field<Word>(scalar, 0x38) = 0;
    ogl_frame_field<Word>(scalar, 0x3c) = 0;
    ogl_frame_field<void*>(scalar, 0) = ogl_pool_table_10066560;
    ogl_frame_field<void*>(scalar, 8) = ogl_pool_table_10066558;
    ogl_frame_field<void*>(scalar, 0x2c) = ogl_pool_table_10066554;
    auto* property = scalar->bytes + 0x34;
    ogl_frame_field<void*>(property, 0) = ogl_pool_table_1006654c;
    if (find_ogl_shader_100213e0(name, scalar->bytes + 0x2c) == 1) return scalar;
    release_ogl_object_100060a0(scalar);
    return nullptr;
}

namespace {
constexpr char shape_source[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\shape.cpp)";

Word low_bits(Word width) {
    return (1u << (width & 31u)) - 1u;
}

Word region_mask(Word width, Word first_bit) {
    if (width >= 32u) return ~Word{0};
    const auto mask = low_bits(width);
    const auto shift = first_bit & 31u;
    return shift ? (mask << shift) | (mask >> (32u - shift)) : mask;
}

float* copy_normals(Word count, const double* const (&planes)[3], void* width) {
    const double* const xyz[]{planes[0], planes[1], planes[2], nullptr};
    return copy_ogl_vertex_planes(count, xyz, width);
}

bool load_region_1002b840(Region& region, const RegionSource& source) {
    region.scalar = acquire_ogl_state_variable_10021e90(source.scalar_name);
    if (!region.scalar) return false;
    if (source.bit_count > 0) {
        const auto width = static_cast<Word>(source.bit_count);
        region.first_bit = source.first_bit;
        const auto divisor = static_cast<Count>(low_bits(width));
        region.bit_scale = static_cast<float>(1.0L / divisor);
        region.mask |= region_mask(width, region.first_bit);
    } else {
        region.mask = region.first_bit = 0;
        region.bit_scale = 0;
    }

    region.indices = static_cast<Word*>(allocate(static_cast<Word>(source.count) * 4u));
    if (!region.indices) return false;
    copy_words(region.indices, source.indices, static_cast<Word>(source.count) * 4u);
    region.count = source.count;
    if (source.positions[0]) {
        region.positions = copy_ogl_vertex_planes(source.count, source.positions, &region.position_width);
        if (!region.positions) return false;
    }
    if (source.normals[0]) {
        Word normal_width;
        region.normals = copy_normals(source.count, source.normals, &normal_width);
        if (!region.normals) return false;
    }
    if (source.alpha) {
        region.alpha = static_cast<float*>(allocate(static_cast<Word>(source.count) * 4u));
        if (!region.alpha) return false;
        for (Count i = 0; i < source.count; ++i)
            static_cast<volatile float*>(region.alpha)[i] =
                static_cast<float>(static_cast<long double>(static_cast<const volatile double*>(source.alpha)[i]));
    }
    return true;
}

Word truncate_x87(long double value) {
    Word low, high;
    __asm__ volatile("call *%2" : "=&a"(low), "=&d"(high)
                     : "r"(&truncate_ogl_x87_10059614), "t"(value) : "ecx", "cc", "memory", "st");
    return low;
}

bool load_base_streams(RegionMorphVertices& self, const VertexSource& source) {
    if (source.positions[0]) {
        self.positions = copy_ogl_vertex_planes(source.count, source.positions, &self.position_width);
        if (!self.positions) return false;
        self.base_positions = copy_ogl_vertex_planes(source.count, source.positions, &self.position_width);
        if (!self.base_positions) return false;
        if (self.position_width == 3 && static_cast<Count>(source.count) > 0)
            bound_ogl_plain_vertices(&self, self.positions, source.count);
    }
    if (source.normals[0]) {
        self.normals = copy_normals(source.count, source.normals, &self.normal_width);
        if (!self.normals) return false;
        self.base_normals = copy_normals(source.count, source.normals, &self.normal_width);
        if (!self.base_normals) return false;
    }
    if (source.alpha) {
        self.colors = static_cast<Color*>(allocate(source.count * 4u));
        if (!self.colors) return false;
        self.base_colors = static_cast<Color*>(allocate(source.count * 4u));
        if (!self.base_colors) return false;
        const auto* alpha = static_cast<const volatile double*>(source.alpha);
        for (Count i = 0; i < static_cast<Count>(source.count); ++i) {
            const auto byte_value = static_cast<Count>(truncate_x87(
                static_cast<long double>(alpha[i]) * 255.0 + ogl_initial_math_10065560));
            const auto clipped = byte_value < 0 ? 0 : byte_value > 255 ? 255 : byte_value;
            self.base_colors[i] = {255, 255, 255, static_cast<Byte>(clipped)};
        }
    }
    return true;
}

bool color_arrays_available() {
    return ogl_frame_field<Byte>(ogl_capabilities_10075d60, 0x10) != 0;
}

void bind_colors(const Color* colors) {
    if (colors && color_arrays_available()) glColorPointer(4, GL_UNSIGNED_BYTE, 4, colors);
}

void bind_base_streams(const RegionMorphVertices& self) {
    glEnableClientState(GL_VERTEX_ARRAY);
    const auto width = self.position_width;
    glVertexPointer(width, GL_FLOAT, width * 4u, self.base_positions);
    if (self.base_normals) {
        glEnableClientState(GL_NORMAL_ARRAY);
        glNormalPointer(GL_FLOAT, 12, self.base_normals);
    } else {
        glDisableClientState(GL_NORMAL_ARRAY);
    }
    bind_colors(self.base_colors);
    glDisableClientState(GL_COLOR_ARRAY);
}

long double region_weight(const Region& region) {
    if (!region.mask) return ogl_frame_field<float>(region.scalar, 0x38);
    const auto bits = ogl_frame_field<Word>(region.scalar, 0x3c);
    const auto field = (bits & region.mask) >> (region.first_bit & 31u);
    return static_cast<long double>(field) * region.bit_scale;
}

bool above_weight_cutoff(long double weight) {
    std::uint16_t status;
    __asm__ volatile("fcoms %2; fnstsw %%ax" : "=a"(status)
                     : "t"(weight), "m"(ogl_timing_seconds_100661b4));
    return (status & 0x4100u) == 0;
}

void add_region_vectors(float* output, const float* deltas, const Region& region, long double weight) {
    for (Count i = 0; i < region.count; ++i, deltas += 3) {
        auto* vector = output + region.indices[i] * 3u;
        for (Word axis = 0; axis < 3; ++axis)
            vector[axis] = static_cast<float>(weight * deltas[axis] + vector[axis]);
    }
}

void update_working_streams(RegionMorphVertices& self) {
    copy_words(self.positions, self.base_positions, self.count * 12u);
    if (self.base_normals) copy_words(self.normals, self.base_normals, self.count * 12u);
    if (self.base_colors) copy_words(self.colors, self.base_colors, self.count * 4u);

    for (Count i = 0; i < self.loaded_regions; ++i) {
        const auto& region = self.regions[i];
        const auto weight = region_weight(region);
        if (!above_weight_cutoff(weight)) continue;
        add_region_vectors(self.positions, region.positions, region, weight);
        if (region.normals) add_region_vectors(self.normals, region.normals, region, weight);
        if (region.alpha) {
            const volatile float byte_scale = static_cast<float>(weight * __builtin_bit_cast(float, ogl_gamma_divisor_100653d4));
            for (Count j = 0; j < region.count; ++j) {
                auto& alpha = self.colors[region.indices[j]].alpha;
                const auto delta = truncate_x87(static_cast<long double>(byte_scale) * region.alpha[j]);
                alpha = static_cast<Byte>(alpha + delta);
            }
        }
    }
}

void __fastcall bind_region_morph_10027390(RegionMorphVertices* self) {
    if (self->shared_mask && !(ogl_frame_field<Word>(self->regions[0].scalar, 0x3c) & self->shared_mask)) {
        bind_base_streams(*self);
        return;
    }
    using Stage = Word (__fastcall*)(void*);
    const auto update = reinterpret_cast<Stage>(const_cast<void*>(self->methods[20]));
    if (static_cast<Byte>(update(self))) update_working_streams(*self);
    bind_ogl_plain_vertices_10026cc0(self);
    bind_colors(self->colors);
}

void __fastcall bind_region_coordinates_10027170(
    RegionMorphVertices* self, void*, void* coordinates, void* appearances) {
    bind_ogl_plain_coordinates_100271d0(self, nullptr, coordinates, appearances);
    if (ogl_frame_field<Word>(coordinates, 0) == 0x40 && self->colors) {
        if (color_arrays_available()) glEnableClientState(GL_COLOR_ARRAY);
        else glColor4ub(0, 0, 0, 0);
    }
}

void __fastcall capture_region_coordinates_100271c0(void* self, void* edx, void* rectangle) {
    [[clang::musttail]] return capture_ogl_plain_coordinates_10027380(self, edx, rectangle);
}

bool load_region_morph(RegionMorphVertices& self, VertexSource& source, bool marked) {
    self.count = source.count;
    if (!load_base_streams(self, source) || !copy_ogl_vertex_coordinates(&self, source.coordinates, marked))
        return false;

    self.regions = allocate_regions(static_cast<Word>(source.region_count));
    if (!self.regions) return false;
    for (Count i = 0; i < source.region_count; ++i) {
        if (!load_region_1002b840(self.regions[i], source.regions[i])) return false;
        ++self.loaded_regions;
    }
    if (consume_ogl_error_100143b3(shape_source, 0x17eb, 1)) return false;

    self.shared_mask = 0;
    if (source.region_count > 0) {
        const auto* scalar = self.regions[0].scalar;
        for (Count i = 0; i < source.region_count; ++i) {
            const auto& region = self.regions[i];
            if (!region.mask || region.scalar != scalar) {
                self.shared_mask = 0;
                break;
            }
            self.shared_mask |= region.mask;
        }
    }
    return true;
}

void* __cdecl create_region_morph_1002b9c0(void* source, Word, Word marked) {
    auto* self = static_cast<RegionMorphVertices*>(allocate(sizeof(RegionMorphVertices)));
    if (!self) return nullptr;
    construct_region_morph_1002b7b0(*self);
    if (load_region_morph(*self, *static_cast<VertexSource*>(source), (marked & 0xffu) != 0))
        return self;
    release_ogl_object_100060a0(self);
    return nullptr;
}
}

void* __cdecl create_ogl_region_morph_vertex_list_descriptor_1002dac0(void* source, Word flags, Word marked) {
    [[clang::musttail]] return create_region_morph_1002b9c0(source, flags, marked);
}
}
