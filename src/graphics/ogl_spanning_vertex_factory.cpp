#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_point_light.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_scene_lighting.h"

#include <intrin.h>
#include <cstring>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {
void __fastcall construct_ogl_vertex_base_10016d50(void*);
void destroy_ogl_plain_vertex_storage(void*);
std::uint32_t __fastcall update_ogl_plain_vertex_stage(void*);
float* copy_ogl_vertex_planes(std::uint32_t, const double* const (&)[4], void*);
bool copy_ogl_vertex_coordinates(void*, void*, bool);

namespace {
using Word = std::uint32_t;
using Slot = const void*;
using Table = Slot const*;
constexpr char shape_source[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\shape.cpp)";

// The first 0x8d bytes are the shared plain-vertex layout. The two variants
// interpret the final three unaligned homes differently.
#pragma pack(push, 1)
struct SpanningVertices {
    Table volatile primary;
    Word references;
    Table volatile secondary;
    std::uint8_t base[0x20];
    Word count;
    Word position_width;
    float* positions;
    Word normal_width;
    float* normals;
    Word stage;
    std::uint8_t changed_stage;
    Word coordinates[18];
    std::int32_t compiled;
    void** readers;
    void* weights;
    void* span_positions;
    void* span_normals;
};
#pragma pack(pop)
static_assert(sizeof(SpanningVertices) == 0xa1);
static_assert(offsetof(SpanningVertices, compiled) == 0x8d);
static_assert(offsetof(SpanningVertices, weights) == 0x95);

using Receiver = SpanningVertices*;
using Initialize = Word (__fastcall*)(Receiver, void*, void*, Word, Word);
void* __fastcall delete_spanning_base_1002e010(Receiver, void*, Word);
void* __fastcall delete_normal_spanning_1002e0c0(Receiver, void*, Word);
void* __fastcall delete_optimized_spanning_1002e100(Receiver, void*, Word);
Word __fastcall initialize_normal_spanning_1002c180(Receiver, void*, void*, Word, Word);
Word __fastcall initialize_optimized_spanning_1002c470(Receiver, void*, void*, Word, Word);
void __fastcall bind_normal_spanning_10027680(Receiver);
void __fastcall bind_optimized_spanning_10027a50(Receiver);

const char* __fastcall spanning_name_1002dff0(void*) { return "CompiledSpanningVertexList"; }
const char* __fastcall normal_name_1002e0b0(void*) { return "NormalSpanningVertexList"; }
const char* __fastcall optimized_name_1002e0f0(void*) { return "OptimizedSpanningVertexList"; }
void* __fastcall identity_10016c80(void* self) { return self; }
void* __fastcall identity_10016c90(void* self) { return self; }
void* __fastcall identity_10016c70(void* self) { return self; }
Word __fastcall base_initialize_1002e000(Receiver, void*, void*, Word, Word) { return 0; }

// Each image table is one contiguous pair: two secondary slots, then 22
// primary slots. The secondary receiver is object + 8, not the whole object.
#define SLOT(name) reinterpret_cast<Slot>(&name)
#define SPANNING_TABLE(name, destroy, identity, bind, initialize) \
    SLOT(add_reference_ogl_archive_10023040), SLOT(release_ogl_archive_10023050), \
    SLOT(name), SLOT(destroy), SLOT(identity), \
    SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_shared_exit_callback_10057a30), \
    SLOT(ogl_default_false_10005b00), SLOT(ogl_empty_one_word_10005bf0), SLOT(ogl_default_true_10005a30), \
    SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_shared_exit_callback_10057a30), \
    SLOT(ogl_empty_three_words_10005bd0), SLOT(ogl_empty_three_words_10005bd0), \
    SLOT(ogl_empty_two_words_10005c80), SLOT(ogl_shared_exit_callback_10057a30), \
    SLOT(ogl_shared_exit_callback_10057a30), SLOT(ogl_default_true_10005a30), \
    SLOT(ogl_shared_exit_callback_10057a30), SLOT(bind), SLOT(bind_ogl_plain_coordinates_100271d0), \
    SLOT(capture_ogl_plain_coordinates_10027380), SLOT(update_ogl_plain_vertex_stage), SLOT(initialize)

Slot const base_tables_10066930[] = {SPANNING_TABLE(spanning_name_1002dff0,
    delete_spanning_base_1002e010, identity_10016c80, bind_ogl_plain_vertices_10026cc0, base_initialize_1002e000)};
Slot const normal_tables_10066990[] = {SPANNING_TABLE(normal_name_1002e0b0,
    delete_normal_spanning_1002e0c0, identity_10016c90, bind_normal_spanning_10027680, initialize_normal_spanning_1002c180)};
Slot const optimized_tables_100669f0[] = {SPANNING_TABLE(optimized_name_1002e0f0,
    delete_optimized_spanning_1002e100, identity_10016c70, bind_optimized_spanning_10027a50, initialize_optimized_spanning_1002c470)};
static_assert(sizeof(base_tables_10066930) == 0x60);
static_assert(sizeof(normal_tables_10066990) == 0x60);
static_assert(sizeof(optimized_tables_100669f0) == 0x60);
#undef SPANNING_TABLE
#undef SLOT

void install(Receiver self, Table tables) {
    self->primary = tables + 2;
    self->secondary = tables;
}

template<class T> T* allocate_words(Word count) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, count * 4u)) return nullptr;
    return static_cast<T*>(storage);
}

template<class T> T** allocate_span_array(void* desc) {
    auto* result = allocate_words<T*>(ogl_frame_field<Word>(desc, 0x74));
    if (result) std::memset(result, 0, ogl_frame_field<Word>(desc, 0x74) * 4u);
    return result;
}

void free_span_storage(Receiver self) {
    if (self->readers) ogl_mem_free_10057d08(self->readers);
    self->readers = nullptr;
    self->compiled = 0;
    destroy_ogl_plain_vertex_storage(self);
}

// 1002BEB0: release child readers after the derived buffers, before plain storage.
void destroy_spanning_base(Receiver self) {
    install(self, base_tables_10066930);
    for (std::int32_t i = 0; i < self->compiled; ++i) {
        if (auto* child = self->readers[i]) release_ogl_object_100060a0(child);
    }
    free_span_storage(self);
}

void* finish_delete(Receiver self, Word flags) {
    if (flags & 1) ogl_mem_free_10057d08(self);
    return self;
}

void* __fastcall delete_spanning_base_1002e010(Receiver self, void*, Word flags) {
    destroy_spanning_base(self);
    return finish_delete(self, flags);
}

void* __fastcall delete_normal_spanning_1002e0c0(Receiver self, void*, Word flags) {
    install(self, normal_tables_10066990);
    for (std::int32_t i = 0; i < self->compiled; ++i) {
        if (self->span_positions)
            if (auto* buffer = static_cast<float**>(self->span_positions)[i]) ogl_mem_free_10057d08(buffer);
        if (self->span_normals)
            if (auto* buffer = static_cast<float**>(self->span_normals)[i]) ogl_mem_free_10057d08(buffer);
        if (self->weights)
            if (auto* buffer = static_cast<float**>(self->weights)[i]) ogl_mem_free_10057d08(buffer);
    }
    if (self->span_positions) ogl_mem_free_10057d08(self->span_positions);
    if (self->span_normals) ogl_mem_free_10057d08(self->span_normals);
    if (self->weights) ogl_mem_free_10057d08(self->weights);
    self->span_positions = self->span_normals = self->weights = nullptr;
    destroy_spanning_base(self);
    return finish_delete(self, flags);
}

void* __fastcall delete_optimized_spanning_1002e100(Receiver self, void*, Word flags) {
    install(self, optimized_tables_100669f0);
    if (self->span_normals) ogl_mem_free_10057d08(self->span_normals);
    if (self->span_positions) ogl_mem_free_10057d08(self->span_positions);
    if (self->weights) ogl_mem_free_10057d08(self->weights);
    self->span_normals = self->span_positions = self->weights = nullptr;
    destroy_spanning_base(self);
    return finish_delete(self, flags);
}

const double* plane(void* desc, Word offset, Word span) {
    return ogl_frame_field<const double* const*>(desc, offset)[span];
}

float* copy_span_positions(Receiver self, void* desc, Word span) {
    const double* const planes[] = {plane(desc, 0x80, span), plane(desc, 0x84, span),
        plane(desc, 0x88, span), ogl_frame_field<const void*>(desc, 0x8c) ? plane(desc, 0x8c, span) : nullptr};
    return copy_ogl_vertex_planes(ogl_frame_field<Word>(desc, 0x70), planes, &self->position_width);
}

float* copy_span_normals(Receiver self, void* desc, Word span) {
    const double* const planes[] = {plane(desc, 0x90, span), plane(desc, 0x94, span), plane(desc, 0x98, span), nullptr};
    return copy_ogl_vertex_planes(ogl_frame_field<Word>(desc, 0x70), planes, &self->normal_width);
}

bool acquire_span_reader(Receiver self, void* desc, Word span, Word first, Word marked) {
    auto* entry = ogl_frame_field<void* const*>(desc, 0x78)[span];
    auto* child = entry ? acquire_ogl_resource_reader_10005f70(entry, first, marked) : nullptr;
    self->readers[span] = child;
    if (entry && !child) return false;
    ++self->compiled;
    return true;
}

Word finish_initialize(Receiver self, void* desc, Word marked, Word line) {
    if (!copy_ogl_vertex_coordinates(self, static_cast<char*>(desc) + 0xc, (marked & 0xffu) != 0)) return 0;
    return !consume_ogl_error_100143b3(shape_source, line, 1);
}

// 1002C180..1002C469: separate buffers for every span, plus working outputs.
Word __fastcall initialize_normal_spanning_1002c180(Receiver self, void*, void* desc, Word first, Word marked) {
    self->weights = allocate_span_array<float>(desc);
    if (!self->weights) return 0;
    self->span_positions = allocate_span_array<float>(desc);
    if (!self->span_positions) return 0;
    if (ogl_frame_field<const void*>(desc, 0x90)) {
        self->span_normals = allocate_span_array<float>(desc);
        if (!self->span_normals) return 0;
    }
    for (Word span = 0; span < ogl_frame_field<Word>(desc, 0x74); ++span) {
        if (!acquire_span_reader(self, desc, span, first, marked)) return 0;
        self->positions = copy_span_positions(self, desc, span);
        if (!self->positions) return 0;
        static_cast<float**>(self->span_positions)[span] = self->positions;
        self->positions = nullptr;
        if (ogl_frame_field<const void*>(desc, 0x90)) {
            self->normals = copy_span_normals(self, desc, span);
            if (!self->normals) return 0;
            // The native store clears +34, not +3c. +3c remains published
            // until allocation of the working normal buffer below.
            static_cast<float**>(self->span_normals)[span] = self->normals;
        }
        auto* weights = allocate_words<float>(ogl_frame_field<Word>(desc, 0x70));
        static_cast<float**>(self->weights)[span] = weights;
        if (!weights) return 0;
        const auto count = ogl_frame_field<Word>(desc, 0x70);
        if (count) {
            auto* input = static_cast<const volatile double*>(plane(desc, 0x7c, span));
            auto* output = static_cast<volatile float*>(weights);
            for (Word i = 0; i != count; ++i) output[i] = static_cast<float>(static_cast<long double>(input[i]));
        }
    }
    self->positions = allocate_words<float>(self->position_width * ogl_frame_field<Word>(desc, 0x70));
    if (ogl_frame_field<const void*>(desc, 0x90)) {
        self->normals = allocate_words<float>(self->normal_width * ogl_frame_field<Word>(desc, 0x70));
        if (!self->normals) return 0;
    }
    if (!self->positions) return 0;
    return finish_initialize(self, desc, marked, 0x1993);
}

void merge_span(float* kept, const float* next, const Word* selected, Word count, Word width, Word span) {
    const Word bytes = width * 4u;
    for (Word i = 0; i != count; ++i, kept += width, next += width) {
        if (selected[i] == span)
            __movsd(reinterpret_cast<unsigned long*>(kept), reinterpret_cast<const unsigned long*>(next), bytes / 4);
    }
}

// 1002C470..1002C70C: keep the first stream and patch only vertices selected
// from later spans. The final span's allocation remains the working output.
Word __fastcall initialize_optimized_spanning_1002c470(Receiver self, void*, void* desc, Word first, Word marked) {
    for (Word span = 0; span < ogl_frame_field<Word>(desc, 0x74); ++span) {
        if (!acquire_span_reader(self, desc, span, first, marked)) return 0;
        auto* positions = self->positions = copy_span_positions(self, desc, span);
        if (!positions) return 0;
        if (!span) {
            self->span_positions = positions;
            self->positions = nullptr;
        } else {
            merge_span(static_cast<float*>(self->span_positions), positions,
                static_cast<const Word*>(self->weights), ogl_frame_field<Word>(desc, 0x70), self->position_width, span);
            if (span < ogl_frame_field<Word>(desc, 0x74) - 1u) {
                ogl_mem_free_10057d08(positions);
                self->positions = nullptr;
            }
        }
        if (ogl_frame_field<const void*>(desc, 0x90)) {
            auto* normals = self->normals = copy_span_normals(self, desc, span);
            if (!normals) return 0;
            if (!span) {
                self->span_normals = normals;
                self->normals = nullptr;
            } else {
                merge_span(static_cast<float*>(self->span_normals), normals,
                    static_cast<const Word*>(self->weights), ogl_frame_field<Word>(desc, 0x70), self->normal_width, span);
                if (span < ogl_frame_field<Word>(desc, 0x74) - 1u) {
                    ogl_mem_free_10057d08(normals);
                    self->normals = nullptr;
                }
            }
        }
    }
    return finish_initialize(self, desc, marked, 0x1a6c);
}

void sum_xyz(float* output, const float* left, const float* right) {
    const auto x = static_cast<long double>(left[0]) + right[0];
    const auto y = static_cast<long double>(left[1]) + right[1];
    const auto z = static_cast<long double>(left[2]) + right[2];
    output[0] = static_cast<float>(x);
    output[1] = static_cast<float>(y);
    output[2] = static_cast<float>(z);
}

void transform_span(float* output, void* reader, const float* input, bool normal) {
    auto* bytes = static_cast<const char*>(reader);
    if (normal) {
        transform_ogl_vector_10058100(output, bytes + 0x60, input);
    } else {
        float rotated[3];
        transform_ogl_vector_10058100(rotated, bytes + 0x60, input);
        sum_xyz(output, rotated, reinterpret_cast<const float*>(bytes + 0x44));
    }
}

bool refresh_stage(Receiver self) {
    using Stage = Word (__fastcall*)(void*);
    return (reinterpret_cast<Stage>(const_cast<void*>(self->primary[0x50 / 4]))(self) & 0xffu) != 0;
}

bool active_weight(const float& weight) {
    constexpr float epsilon = __builtin_bit_cast(float, 0x2edbe6ffu);
    std::uint16_t status;
    __asm__ volatile("flds %1; fcomps %2; fnstsw %%ax" : "=a"(status) : "m"(weight), "m"(epsilon) : "st");
    return !(status & 0x4100u);
}

void blend_spans(Receiver self, float* output, Word width, float* const* spans, bool normal) {
    const Word bytes = width * self->count * 4u;
    if (bytes) std::memset(output, 0, bytes);
    for (std::int32_t span = 0; span < self->compiled; ++span) {
        auto* reader = self->readers[span];
        const auto* source = spans[span];
        const auto* weights = static_cast<float**>(self->weights)[span];
        auto* target = output;
        for (std::int32_t i = 0; i < static_cast<std::int32_t>(self->count); ++i, source += 3, target += 3) {
            if (!active_weight(weights[i])) continue;
            float transformed[3];
            if (reader) transform_span(transformed, reader, source, normal);
            const auto* point = reader ? transformed : source;
            const auto weight = static_cast<long double>(weights[i]);
            const float scaled[]{static_cast<float>(weight * point[0]), static_cast<float>(weight * point[1]),
                static_cast<float>(weight * point[2])};
            sum_xyz(target, target, scaled);
        }
    }
    if (normal) {
        for (std::int32_t i = 0; i < static_cast<std::int32_t>(self->count); ++i)
            normalize_ogl_vector_10057e50(output + 3 * i);
    }
}

void __fastcall bind_normal_spanning_10027680(Receiver self) {
    if (refresh_stage(self)) {
        blend_spans(self, self->positions, self->position_width, static_cast<float**>(self->span_positions), false);
        if (self->normals)
            blend_spans(self, self->normals, self->normal_width, static_cast<float**>(self->span_normals), true);
    }
    bind_ogl_plain_vertices_10026cc0(self);
}

void transform_selected(Receiver self, float* output, const float* input, bool normal) {
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(self->count); ++i, input += 3, output += 3) {
        const auto span = static_cast<const Word*>(self->weights)[i];
        if (auto* reader = self->readers[span]) transform_span(output, reader, input, normal);
    }
}

void __fastcall bind_optimized_spanning_10027a50(Receiver self) {
    if (refresh_stage(self)) {
        transform_selected(self, self->positions, static_cast<const float*>(self->span_positions), false);
        if (self->span_normals)
            transform_selected(self, self->normals, static_cast<const float*>(self->span_normals), true);
    }
    bind_ogl_plain_vertices_10026cc0(self);
}

std::uint16_t compare_weight(const double& sample, const double& limit) {
    std::uint16_t status;
    __asm__ volatile("fldl %1; fcompl %2; fnstsw %%ax" : "=a"(status) : "m"(sample), "m"(limit) : "st");
    return status;
}

bool choose_spans(void* desc, Word* selected, Word count) {
    constexpr double high = __builtin_bit_cast(double, 0x3feffffffff24190ull);
    constexpr double low = __builtin_bit_cast(double, 0x3ddb7cdfd9d7bdbbull);
    constexpr double zero = 0.0;
    for (Word i = 0; i != count; ++i) {
        const auto spans = ogl_frame_field<Word>(desc, 0x74);
        Word strong = 0;
        for (Word span = 0; span != spans; ++span) {
            const auto* values = plane(desc, 0x7c, span);
            if (!values) continue;
            const auto& weight = values[i];
            if (__builtin_bit_cast(std::uint64_t, weight) == 0x3ff0000000000000ull ||
                !(compare_weight(weight, high) & 0x4100u)) {
                ++strong;
                selected[i] = span;
            } else if (const auto z = compare_weight(weight, zero) & 0x4400u;
                       (z == 0 || z == 0x4400u) && !(compare_weight(weight, low) & 0x0100u)) {
                return false;
            }
        }
        if (strong != 1) return false;
    }
    return true;
}

void initialize_spanning_storage(Receiver self, bool optimized) {
    if (optimized) {
        // 1002E040 inlines the common fields without the intermediate
        // 10065938/1006592C pair used by the normal constructor.
        self->references = 1;
        self->secondary = ogl_pool_table_1006597c;
        for (Word offset = 0xc; offset != 0x28; offset += 4) ogl_frame_field<Word>(self, offset) = 0;
        ogl_frame_field<std::uint8_t>(self, 0x28) = 0;
    } else {
        construct_ogl_vertex_base_10016d50(self);
    }
    self->position_width = self->normal_width = 0;
    self->positions = self->normals = nullptr;
    self->stage = 1;
    self->changed_stage = 0;
    std::memset(self->coordinates, 0, sizeof(self->coordinates));
    self->compiled = 0;
    self->readers = nullptr;
    if (optimized) install(self, base_tables_10066930);
    self->weights = self->span_positions = self->span_normals = nullptr;
    install(self, optimized ? optimized_tables_100669f0 : normal_tables_10066990);
}
}

// 1002DA80 tail-enters 1002BF20 without changing any of its three arguments.
void* __cdecl create_ogl_spanning_vertex_list_descriptor_1002da80(void* desc, Word first, Word marked) {
    auto* selected = allocate_words<Word>(ogl_frame_field<Word>(desc, 0x70));
    if (!selected) return nullptr;
    const bool optimized = choose_spans(desc, selected, ogl_frame_field<Word>(desc, 0x70));
    if (!optimized) ogl_mem_free_10057d08(selected);

    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, sizeof(SpanningVertices)) || !storage) return nullptr;
    auto* self = static_cast<Receiver>(storage);
    initialize_spanning_storage(self, optimized);
    if (optimized) self->weights = selected;
    self->count = ogl_frame_field<Word>(desc, 0x70);
    self->readers = allocate_words<void*>(ogl_frame_field<Word>(desc, 0x74));
    if (!self->readers) return nullptr;
    const auto initialize = reinterpret_cast<Initialize>(const_cast<void*>(self->primary[0x54 / 4]));
    if (initialize(self, nullptr, desc, first, marked) == 1) return self;
    release_ogl_object_100060a0(self);
    return nullptr;
}
}
