#include "../platform/msvc_alias.h"
#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"

#include <cstddef>
#include <cstdint>
#include <intrin.h>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {
void destroy_ogl_plain_vertex_storage(void*);
std::uint32_t __fastcall update_ogl_plain_vertex_stage(void*);
void* __fastcall vertex_identity_10016d00(void*);
float* copy_ogl_vertex_planes(std::uint32_t, const double* const (&)[4], void*);
extern std::uint8_t ogl_scene_cache_1007a560[0x48];
extern std::uint8_t ogl_scene_cache_1007a5f8[0x48];

namespace {
using Word = std::uint32_t;
using Count = std::int32_t;
using Byte = std::uint8_t;
using Table = const void* const*;

#pragma pack(push, 1)
struct OutputPlane {
    float* volatile output;
    Word width;
};
struct MorphVertices {
    Table volatile methods;
    Word references;
    Table volatile archive;
    Word flags;
    Word bounds[6];
    Byte valid_bounds;
    Byte padding[3];
    Word vertices;
    Word position_width;
    float* volatile positions;
    Word normal_width;
    float* volatile normals;
    Word stage;
    Byte changed_stage;
    OutputPlane coordinates[9];
    volatile Count frames;
    float* volatile thresholds;
    float** volatile position_frames;
    float** volatile normal_frames;
    float** volatile coordinate_frames[9];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(MorphVertices) == 0xc1 && offsetof(MorphVertices, vertices) == 0x2c &&
    offsetof(MorphVertices, coordinates) == 0x45 && offsetof(MorphVertices, frames) == 0x8d &&
    offsetof(MorphVertices, coordinate_frames) == 0x9d && sizeof(long double) > sizeof(double)), "");

extern const void* const lod_archive_10066a60[2], *const lod_methods_10066a68[21];
extern const void* const state_archive_10066abc[3], *const state_methods_10066ac8[21];
extern const void* const base_archive_10066b1c[3], *const base_methods_10066b28[21];
constexpr float zero = 0.0f, one = 1.0f;
constexpr double normal_minimum = __builtin_bit_cast(double, std::uint64_t{0x3ddb7cdfd9d7bdbb}); // 10066A50

std::uint16_t compare(long double left, const float& right) {
    const long double rhs = static_cast<long double>(right);
    if (left > rhs) return 0x0000u;
    if (left < rhs) return 0x0100u;
    if (left == rhs) return 0x4000u;
    return 0x4500u;
}

bool normal_length_is_large(long double length) {
    return length > static_cast<long double>(normal_minimum);
}

template<class T> T* allocate_words(Word count) {
    void* storage;
    return ogl_mem_allocate_10057d0e(&storage, count * 4u) ? static_cast<T*>(storage) : nullptr;
}

// 1002CFD0. Publish the zeroed frame-pointer array in its owning field.
bool allocate_frames(float** volatile& output, Word count) {
    auto** frames = allocate_words<float*>(count);
    output = frames;
    if (!frames) return false;
    __stosd(reinterpret_cast<unsigned long*>(frames), 0, (count * 4u) / 4);
    return true;
}

const double* plane_at(void* source, Word offset, Count frame) {
    const auto* planes = ogl_frame_field<const double* const*>(source, offset);
    return planes[frame];
}

// 1002CC60. Frame choices compare the incoming double before rounding it to float.
bool initialize_frames_1002cc60(MorphVertices& self, void* source, const double* choices) {
    self.vertices = ogl_frame_field<Word>(source, 0xc);
    self.frames = ogl_frame_field<Count>(source, 0x10);
    self.thresholds = allocate_words<float>(static_cast<Word>(self.frames));
    if (!self.thresholds) return false;
    auto* thresholds = self.thresholds;
    const auto frames = self.frames;
    for (Count frame = 0; frame < frames; ++frame) {
        const auto raw = static_cast<long double>(choices[frame]);
        thresholds[frame] = static_cast<float>(raw);
        if (frame == 0) continue;
        const auto order = compare(raw, thresholds[frame - 1]) & 0x4100u;
        if (order == 0x0100u || order == 0x4000u || (compare(raw, zero) & 0x0500u) == 0x0100u ||
            !(compare(raw, one) & 0x4100u)) return false;
    }
    if (ogl_frame_field<const void*>(source, 0x14) && !allocate_frames(self.position_frames, frames)) return false;
    if (ogl_frame_field<const void*>(source, 0x24) && !allocate_frames(self.normal_frames, self.frames)) return false;

    // 1002CFB0 maps texture stages to their two descriptor offsets.
    constexpr Byte texture_offsets[]{0x60, 0, 0x30, 0x50, 0x70, 0x80, 0, 0x40, 0};
    for (Count frame = 0; frame < self.frames; ++frame) {
        if (ogl_frame_field<const void*>(source, 0x14)) {
            const double* planes[]{plane_at(source, 0x14, frame), plane_at(source, 0x18, frame),
                plane_at(source, 0x1c, frame), ogl_frame_field<const void*>(source, 0x20) ? plane_at(source, 0x20, frame) : nullptr};
            auto* values = copy_ogl_vertex_planes(ogl_frame_field<Word>(source, 0xc), planes, &self.position_width);
            self.position_frames[frame] = values;
            if (!values) return false;
            if (!self.positions) {
                self.positions = allocate_words<float>(self.position_width * ogl_frame_field<Word>(source, 0xc));
                if (!self.positions) return false;
            }
        }
        if (ogl_frame_field<const void*>(source, 0x24)) {
            const double* planes[]{plane_at(source, 0x24, frame), plane_at(source, 0x28, frame), plane_at(source, 0x2c, frame), nullptr};
            auto* values = copy_ogl_vertex_planes(ogl_frame_field<Word>(source, 0xc), planes, &self.normal_width);
            self.normal_frames[frame] = values;
            if (!values) return false;
            if (!self.normals) {
                self.normals = allocate_words<float>(self.normal_width * ogl_frame_field<Word>(source, 0xc));
                if (!self.normals) return false;
            }
        }
        for (unsigned stage = 0; stage != 9; ++stage) {
            const auto offset = texture_offsets[stage];
            if (!offset) continue;
            const auto* s = ogl_frame_field<const double* const*>(source, offset);
            const auto* t = ogl_frame_field<const double* const*>(source, offset + 4u);
            if (!s && !t) continue;
            if (!s || !t) return false;
            auto& rows = self.coordinate_frames[stage];
            if (!rows && !allocate_frames(rows, self.frames)) return false;
            auto& channel = self.coordinates[stage];
            const double* planes[]{s[frame], t[frame], nullptr, nullptr};
            rows[frame] = copy_ogl_vertex_planes(ogl_frame_field<Word>(source, 0xc), planes, &channel.width);
            if (!channel.output) {
                channel.output = allocate_words<float>(channel.width * ogl_frame_field<Word>(source, 0xc));
                if (!channel.output) return false;
            }
            if (!rows[frame]) return false;
        }
    }
    return true;
}

void mix_plane(float* output, float* const* frames, Count frame, Count count, long double ratio) {
    const auto* from = frames[frame];
    const auto* to = frames[frame + 1];
    for (Count i = 0; i < count; ++i)
        output[i] = static_cast<float>((static_cast<long double>(to[i]) - from[i]) * ratio + from[i]);
}

void mix_normals(float* output, float* const* frames, Count frame, Word vertices, long double ratio) {
    auto* from = frames[frame];
    auto* to = frames[frame + 1];
    for (Word vertex = 0; vertex < vertices; ++vertex, output += 3, from += 3, to += 3) {
        const auto x = (static_cast<long double>(from[0]) - to[0]) * ratio + from[0];
        const auto y = static_cast<float>((static_cast<long double>(from[1]) - to[1]) * ratio + from[1]);
        const auto z = (static_cast<long double>(from[2]) - to[2]) * ratio + from[2];
        const auto length = __builtin_sqrtl((z * z + static_cast<long double>(y) * y) + x * x);
        if (normal_length_is_large(length)) {
            const auto inverse = 1.0L / length;
            output[0] = static_cast<float>(inverse * x);
            output[1] = static_cast<float>(static_cast<long double>(y) * inverse);
            output[2] = static_cast<float>(z * inverse);
        } else {
            output[0] = 1;
            output[1] = output[2] = 0;
        }
    }
}

// 1002CA60. Normals use the native reverse delta before normalization.
void update_morph_1002ca60(MorphVertices& self, float progress) {
    Count frame = 0;
    const auto* thresholds = self.thresholds;
    for (const Count end = self.frames - 2; frame < end; ++frame)
        if (compare(progress, thresholds[frame + 1]) & 0x4100u) break;
    const auto first = static_cast<long double>(thresholds[frame]);
    auto ratio = (static_cast<long double>(progress) - first) /
                 (static_cast<long double>(thresholds[frame + 1]) - first);
    if ((compare(ratio, zero) & 0x0500u) == 0x0100u) ratio = 0;
    else if (!(compare(ratio, one) & 0x4100u)) ratio = 1;

    const auto vertices = self.vertices;
    const auto words = static_cast<Count>(self.position_width * vertices);
    if (words > 0) mix_plane(self.positions, self.position_frames, frame, words, ratio);
    if (auto** normals = self.normal_frames; normals && vertices)
        mix_normals(self.normals, normals, frame, vertices, ratio);
    const auto coordinates = static_cast<Count>(vertices * 2u);
    if (coordinates > 0) {
        for (unsigned stage = 0; stage != 9; ++stage)
            if (auto* output = self.coordinates[stage].output)
                mix_plane(output, self.coordinate_frames[stage], frame, coordinates, ratio);
    }
}

void call_bind(MorphVertices* self, void* weights) {
    using Ready = Byte (__fastcall*)(MorphVertices*);
    if (reinterpret_cast<Ready>(const_cast<void*>(self->methods[20]))(self)) {
        const auto depth = ogl_frame_field<Word>(weights, 0x44);
        update_morph_1002ca60(*self, ogl_frame_field<float>(weights, depth * 4u));
    }
    bind_ogl_plain_vertices_10026cc0(self);
}

void __fastcall bind_lod_morph_1002e130(MorphVertices* self) { call_bind(self, ogl_scene_cache_1007a560); }
void __fastcall bind_state_morph_1002e1b0(MorphVertices* self) { call_bind(self, ogl_scene_cache_1007a5f8); }
const char* __cdecl lod_morph_name_1002e160() { return "CompiledLODMorphVertexList"; }
const char* __cdecl state_morph_name_1002e1a0() { return "CompiledStateMorphVertexList"; }

void free_if_allocated(void* memory) { if (memory) ogl_mem_free_10057d08(memory); }

// 1002D020. Free the frame rows before the shared working streams.
void destroy_morph_1002d020(MorphVertices& self) {
    self.methods = base_methods_10066b28;
    self.archive = base_archive_10066b1c;
    free_if_allocated(self.thresholds);
    for (Count frame = 0; frame < self.frames; ++frame) {
        if (auto** rows = self.position_frames) free_if_allocated(rows[frame]);
        if (auto** rows = self.normal_frames) free_if_allocated(rows[frame]);
        for (auto& slot : self.coordinate_frames)
            if (auto** rows = slot) free_if_allocated(rows[frame]);
    }
    free_if_allocated(self.position_frames);
    free_if_allocated(self.normal_frames);
    self.position_frames = self.normal_frames = nullptr;
    for (auto& slot : self.coordinate_frames) { free_if_allocated(slot); slot = nullptr; }
    self.frames = 0;
    destroy_ogl_plain_vertex_storage(&self);
}

MorphVertices* delete_morph(MorphVertices* self, Word flags, Table primary, Table secondary) {
    if (primary) { self->methods = primary; self->archive = secondary; }
    destroy_morph_1002d020(*self);
    if (flags & 1u) ogl_mem_free_10057d08(self);
    return self;
}
MorphVertices* __fastcall delete_lod_morph_1002e170(MorphVertices* self, void*, Word flags) {
    return delete_morph(self, flags, lod_methods_10066a68, lod_archive_10066a60);
}
MorphVertices* __fastcall delete_state_morph_1002e1e0(MorphVertices* self, void*, Word flags) {
    return delete_morph(self, flags, state_methods_10066ac8, state_archive_10066abc);
}
MorphVertices* __fastcall delete_base_morph_1002e210(MorphVertices* self, void*, Word flags) {
    return delete_morph(self, flags, nullptr, nullptr);
}

#define SLOT(fn) reinterpret_cast<const void*>(fn)
#define MORPH_METHODS(name, destroy, bind) \
    SLOT(name), SLOT(destroy), SLOT(vertex_identity_10016d00), SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_shared_exit_callback_10057a30), \
    SLOT(ogl_default_false_10005b00), SLOT(ogl_empty_one_word_10005bf0), SLOT(ogl_default_true_10005a30), \
    SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_empty_three_words_10005bd0), \
    SLOT(ogl_empty_three_words_10005bd0), SLOT(ogl_empty_two_words_10005c80), SLOT(ogl_shared_exit_callback_10057a30), \
    SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_default_true_10005a30), SLOT(ogl_shared_exit_callback_10057a30), \
    SLOT(bind), SLOT(bind_ogl_plain_coordinates_100271d0), SLOT(capture_ogl_plain_coordinates_10027380), SLOT(update_ogl_plain_vertex_stage)
const void* const lod_archive_10066a60[]{SLOT(add_reference_ogl_archive_10023040), SLOT(release_ogl_archive_10023050)};
const void* const state_archive_10066abc[]{SLOT(add_reference_ogl_archive_10023040), SLOT(release_ogl_archive_10023050), nullptr};
const void* const base_archive_10066b1c[]{SLOT(add_reference_ogl_archive_10023040), SLOT(release_ogl_archive_10023050), nullptr};
const void* const lod_methods_10066a68[]{MORPH_METHODS(lod_morph_name_1002e160, delete_lod_morph_1002e170, bind_lod_morph_1002e130)};
const void* const state_methods_10066ac8[]{MORPH_METHODS(state_morph_name_1002e1a0, delete_state_morph_1002e1e0, bind_state_morph_1002e1b0)};
const void* const base_methods_10066b28[]{MORPH_METHODS(ogl_purecall_1005954c, delete_base_morph_1002e210, bind_ogl_plain_vertices_10026cc0)};
#undef MORPH_METHODS
#undef SLOT

void* make_morph(void* source, Table primary, Table archive) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(MorphVertices)) || !storage) return nullptr;
    auto& morph = *static_cast<MorphVertices*>(storage);
    morph.references = 1;
    morph.archive = ogl_pool_table_1006597c;
    morph.flags = 0;
    for (auto& word : morph.bounds) word = 0;
    morph.valid_bounds = 0;
    morph.position_width = morph.normal_width = 0;
    morph.positions = morph.normals = nullptr;
    morph.stage = 1;
    morph.changed_stage = 0;
    for (auto& channel : morph.coordinates) { channel.output = nullptr; channel.width = 0; }
    morph.frames = 0;
    morph.thresholds = nullptr;
    morph.position_frames = morph.normal_frames = nullptr;
    for (auto& slot : morph.coordinate_frames) slot = nullptr;
    morph.methods = primary;
    morph.archive = archive;
    if (initialize_frames_1002cc60(morph, source, ogl_frame_field<const double*>(source, 0x90))) return &morph;
    release_ogl_object_100060a0(&morph);
    return nullptr;
}
}

// 1002DAA0 -> 1002C860 and 1002DAE0 -> 1002C960.
void* __cdecl create_ogl_lod_morph_vertex_list_descriptor_1002daa0(void* source, Word, Word) {
    return make_morph(source, lod_methods_10066a68, lod_archive_10066a60);
}
void* __cdecl create_ogl_state_morph_vertex_list_descriptor_1002dae0(void* source, Word, Word) {
    return make_morph(source, state_methods_10066ac8, state_archive_10066abc);
}
}
