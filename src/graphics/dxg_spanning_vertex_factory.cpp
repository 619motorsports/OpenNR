#include "../platform/msvc_alias.h"
#include "dxg_descriptor_registry.h"
#include "dxg_scene_effect.h"
#include "core/x87_trig.h"
#include "runtime/rts_startup.h"

#include <cstring>
#include <new>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {
void __cdecl pure_call_10085c1c();
void __cdecl dxg_empty_exit_callback_10027a00();
std::uint8_t __fastcall default_false_10005eb0(void*);
std::uint8_t __fastcall default_true_10005ef0(void*);
void __fastcall default_one_word_10027a10(void*, void*, std::uint32_t);
void __fastcall default_two_words_10033440(void*, void*, std::uint32_t, std::uint32_t);
void __fastcall default_three_words_1001d570(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall retain_node_archive_1004a690(std::uint8_t*);
std::uint8_t __fastcall release_node_archive_1004a6a0(std::uint8_t*);
std::uint8_t __cdecl release_node_100073d0(void*);
void* __cdecl acquire_dxg_resource_reader_10007060(void*, std::uint32_t, std::uint32_t);
void* __cdecl acquire_dxg_alternate_reader_10007180(void*, std::uint32_t);
extern void* volatile dxg_context_device_observers_100b6be8;
extern volatile std::uint32_t dxg_static_vertex_bytes_100b6bec;
extern volatile std::uint32_t dxg_vertex_packed_color_100aaca0;
extern volatile std::uint32_t dxg_vertex_count_100b6bc0;
extern volatile std::uint32_t dxg_vertex_format_100b6bc4;
extern volatile std::uint8_t dxg_scene_vertex_mode_100b6be0;
std::uint8_t __cdecl bind_dxg_static_vertices_10053430(const void*, std::uint8_t);
long double __fastcall measure_dxg_plain_vertex_projection_1002ea20(const void*, void*, float*, float*);
void __cdecl project_dxg_plain_vertex_coordinates_1002e3f0(
    const std::uint8_t*, std::uint8_t*, std::uint32_t, std::int32_t, std::uint32_t, std::uint8_t, const float*, float);
void __cdecl project_dxg_plain_vertex_surface_1002e770(
    const void*, std::uint8_t*, std::uint32_t, std::int32_t, std::uint32_t);
void __cdecl dxg_scene_transform_direction_100607c0(DxgSceneVector*, const float*, const DxgSceneVector*);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using SignedWord = std::int32_t;
using Slot = const void*;
using Table = Slot const*;
using Plane = const volatile double*;
using nr2003::core::binding_store_float;

struct SourceCoordinates {
    Plane u, v;
    Byte padding[8];
};

struct SpanningDescriptor {
    Byte prefix[0x10];
    SourceCoordinates coordinates[6];
    Word vertex_count, span_count;
    void* const* children;
    const double* const* weights;
    Plane const* positions[3];
    const void* position_w;
    Plane const* normals[3];
};

struct Observer {
    Table volatile methods;
    void* next;
    void* previous;
};

struct SpanningList {
    Table volatile methods;
    Word references;
    Table volatile archive;
    Word flags;
    float minimum[3], maximum[3];
    Byte bounds_valid;
    Word vertex_count, static_bytes;
    SignedWord coordinates[9];
    Observer observer;
    Word loaded_spans;
    void** children;
};

struct VertexCapture {
    std::uint16_t first, count;
    void* row;
};

struct OptimizedSpanningList {
    SpanningList base;
    Word* selected_spans;
    Byte* vertices;
    VertexCapture capture;
    Word format, stride, coordinate_count, color;
};

struct SpanningVertex {
    DxgSceneVector position, normal;
    Word color;
};

NR_ASSERT_LAYOUT_32((sizeof(SpanningDescriptor) == 0x9c && offsetof(SpanningDescriptor, vertex_count) == 0x70 &&
              offsetof(SpanningDescriptor, weights) == 0x7c && offsetof(SpanningDescriptor, normals) == 0x90), "");
NR_ASSERT_LAYOUT_32((sizeof(SpanningList) == 0x6c && offsetof(SpanningList, archive) == 8 &&
              offsetof(SpanningList, bounds_valid) == 0x28 && offsetof(SpanningList, vertex_count) == 0x2c &&
              offsetof(SpanningList, coordinates) == 0x34 && offsetof(SpanningList, observer) == 0x58 &&
              offsetof(SpanningList, loaded_spans) == 0x64 && offsetof(SpanningList, children) == 0x68), "");
NR_ASSERT_LAYOUT_32((sizeof(VertexCapture) == 8 && offsetof(VertexCapture, row) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(OptimizedSpanningList) == 0x8c && offsetof(OptimizedSpanningList, selected_spans) == 0x6c &&
              offsetof(OptimizedSpanningList, vertices) == 0x70 && offsetof(OptimizedSpanningList, capture) == 0x74 &&
              offsetof(OptimizedSpanningList, format) == 0x7c && offsetof(OptimizedSpanningList, color) == 0x88), "");
NR_ASSERT_LAYOUT_32((sizeof(SpanningVertex) == 0x1c && offsetof(SpanningVertex, color) == 0x18), "");

struct NormalTables { Slot archive[2], root[24], observer[2]; };
struct SpanningTables { Slot observer[2], archive[2], root[24]; };
NR_ASSERT_LAYOUT_32((sizeof(NormalTables) == 0x70 && offsetof(NormalTables, root) == 8 &&
              offsetof(NormalTables, observer) == 0x68), "");
NR_ASSERT_LAYOUT_32((sizeof(SpanningTables) == 0x70 && offsetof(SpanningTables, archive) == 8 &&
              offsetof(SpanningTables, root) == 0x10), "");
extern const NormalTables normal_tables_1009a120;
extern const SpanningTables optimized_tables_1009a190;
extern const SpanningTables base_tables_1009a208;

using ObserverMethod = Word (__thiscall*)(Observer*);
using ObserverReset = void (__thiscall*)(Observer*);

template<class T>
T* allocate(Word count) {
    void* storage;
    return ::_memAlloc(&storage, count * static_cast<Word>(sizeof(T))) ? static_cast<T*>(storage) : nullptr;
}

void free_storage(void* storage) {
    if (storage) ::_memFree(storage);
}

void write_observer_link(void* observer, unsigned offset, void* target) {
    std::memcpy(static_cast<Byte*>(observer) + offset, &target, sizeof target);
}

template<class Tables>
void install_tables(SpanningList& self, const Tables& tables) {
    self.methods = tables.root;
    self.archive = tables.archive;
    self.observer.methods = tables.observer;
}

const Slot observer_base_10097948[]{reinterpret_cast<Slot>(pure_call_10085c1c),
                                    reinterpret_cast<Slot>(pure_call_10085c1c)};

// 10033330, also inlined by 100333A0.
void link_observer(Observer& observer) {
    auto* const head = dxg_context_device_observers_100b6be8;
    observer.next = nullptr;
    observer.previous = nullptr;
    observer.methods = observer_base_10097948;
    if (head) write_observer_link(head, offsetof(Observer, previous), &observer);
    observer.previous = nullptr;
    observer.next = head;
    dxg_context_device_observers_100b6be8 = &observer;
}

// 1002FA00. Child releases run with the spanning base tables installed.
void destroy_spanning_base(SpanningList& self) {
    install_tables(self, base_tables_1009a208);
    for (SignedWord i = 0; i < static_cast<SignedWord>(self.loaded_spans); ++i)
        if (auto* const child = self.children[i]) release_node_100073d0(child);
    free_storage(self.children);
    self.children = nullptr;
    self.loaded_spans = 0;
    auto& observer = self.observer;
    observer.methods = observer_base_10097948;
    auto* const next = observer.next;
    auto* const previous = observer.previous;
    if (next) write_observer_link(next, offsetof(Observer, previous), previous);
    if (previous) write_observer_link(previous, offsetof(Observer, next), next);
    observer.next = observer.previous = nullptr;
    if (!previous) dxg_context_device_observers_100b6be8 = next;
    destroy_dxg_vertex_base_1002e1e0(&self);
}

SpanningList* __fastcall delete_base_10033470(SpanningList* self, void*, Word flags) {
    destroy_spanning_base(*self);
    if (flags & 1u) ::_memFree(self);
    return self;
}

SpanningList* __fastcall delete_normal_100334f0(SpanningList* self, void*, Word flags) {
    install_tables(*self, normal_tables_1009a120);
    return delete_base_10033470(self, nullptr, flags);
}

OptimizedSpanningList* optimized_from_observer(Observer* observer) {
    return reinterpret_cast<OptimizedSpanningList*>(reinterpret_cast<Byte*>(observer) - offsetof(SpanningList, observer));
}

void __fastcall reset_optimized_1002ff50(Observer* observer) {
    auto& base = optimized_from_observer(observer)->base;
    const auto remaining = dxg_static_vertex_bytes_100b6bec - base.static_bytes;
    base.static_bytes = 0;
    dxg_static_vertex_bytes_100b6bec = remaining;
}

Word __fastcall map_optimized_1002ff70(Observer* observer) {
    reinterpret_cast<ObserverReset>(const_cast<void*>(observer->methods[0]))(observer);
    auto* const self = optimized_from_observer(observer);
    self->color = 0;
    return upload_dxg_static_vertex_list_1002e9b0(&self->base, nullptr, &self->capture, self->vertices,
                                                  self->format, self->stride, self->base.vertex_count) == 1;
}

OptimizedSpanningList* __fastcall delete_optimized_100334b0(OptimizedSpanningList* self, void*, Word flags) {
    install_tables(self->base, optimized_tables_1009a190);
    reset_optimized_1002ff50(&self->base.observer);
    free_storage(self->vertices);
    free_storage(self->selected_spans);
    self->vertices = nullptr;
    self->selected_spans = nullptr;
    destroy_spanning_base(self->base);
    if (flags & 1u) ::_memFree(self);
    return self;
}

Word __fastcall add_coordinates_1002ffb0(OptimizedSpanningList* self, void*, Word channel, Byte alternate) {
    auto& base = self->base;
    SignedWord insert = -1;
    if (channel == 6) {
        if (base.coordinates[0] >= 0) {
            insert = 1;
        } else if (base.coordinates[8] != 0) {
            insert = 0;
        } else {
            base.coordinates[6] = 0;
            if (!alternate) return 1;
            channel = 8;
        }
    }
    auto* const vertices = expand_dxg_vertex_coordinates_1002e300(
        self->vertices, self->stride, base.vertex_count, insert < 0 ? -1 : 0x1c + 8 * insert);
    if (!vertices) return 0;
    free_storage(self->vertices);
    self->vertices = vertices;
    const auto count = self->coordinate_count;
    if (insert >= 0) {
        for (auto& coordinate : base.coordinates)
            if (coordinate >= insert) ++coordinate;
        base.coordinates[channel] = insert;
    } else {
        base.coordinates[channel] = static_cast<SignedWord>(count);
    }
    const Word old_bits = static_cast<SignedWord>(count) > 0 ? count << 8 : 0;
    self->coordinate_count = count + 1u;
    self->format = (self->format & ~old_bits) | (self->coordinate_count << 8);
    self->stride += 8;
    auto* const observer = &base.observer;
    return reinterpret_cast<ObserverMethod>(const_cast<void*>(observer->methods[1]))(observer) != 0;
}

struct CoordinateLane { unsigned source, channel; };
constexpr CoordinateLane coordinate_lanes[]{{0, 2}, {4, 4}, {1, 7}, {2, 3}};

void write_coordinate_pair(Byte* output, const SourceCoordinates& source, SignedWord lane, Word i) {
    if (!source.u) return;
    output += 8 * lane;
    binding_store_float(output, source.u[i]);
    binding_store_float(output + 4, source.v[i]);
}

// 1002FAA0 / 1002FDC0. The packed streams use selected spans at each vertex,
// not weighted sums. The native loops leave bounds invalid in both variants.
template<bool Alternate>
Word initialize_optimized(OptimizedSpanningList& self, const SpanningDescriptor& source, Word first, Word second) {
    auto& base = self.base;
    for (Word i = 0; i < source.span_count; ++i) {
        auto* const descriptor = source.children[i];
        void* child = nullptr;
        if (descriptor) {
            if constexpr (Alternate)
                child = acquire_dxg_alternate_reader_10007180(descriptor, first);
            else
                child = acquire_dxg_resource_reader_10007060(descriptor, first, second);
        }
        base.children[i] = child;
        if (descriptor && !child) return 0;
        ++base.loaded_spans;
    }
    base.vertex_count = source.vertex_count;
    Word channels = 0;
    if constexpr (!Alternate) {
        self.coordinate_count = 0;
        for (auto& lane : base.coordinates) lane = -1;
        if (static_cast<Byte>(second)) base.coordinates[8] = channels++;
        if (source.coordinates[5].u) base.coordinates[5] = channels++;
        else if (source.coordinates[3].u) base.coordinates[0] = channels++;
        for (const auto lane : coordinate_lanes)
            if (source.coordinates[lane.source].u) base.coordinates[lane.channel] = channels++;
        self.coordinate_count = channels;
    }
    self.format = 0x52u | (channels << 8);
    self.stride = sizeof(SpanningVertex) + 8 * channels;
    self.vertices = allocate<Byte>(source.vertex_count * self.stride);
    if (!self.vertices) return 0;
    base.bounds_valid = 0;
    auto* output = self.vertices;
    for (Word i = 0; i < source.vertex_count; ++i, output += self.stride) {
        const Word span = self.selected_spans[i];
        for (unsigned axis = 0; axis < 3; ++axis)
            binding_store_float(output + 4 * axis, source.positions[axis][span][i]);
        if (source.normals[0] && source.normals[0][span]) {
            for (unsigned axis = 0; axis < 3; ++axis)
                binding_store_float(output + 0x0c + 4 * axis, source.normals[axis][span][i]);
        } else {
            constexpr DxgSceneVector normal{1.0f, 0.0f, 0.0f};
            std::memcpy(output + 0x0c, &normal, sizeof normal);
        }
        auto& vertex = *reinterpret_cast<SpanningVertex*>(output);
        if constexpr (Alternate) {
            vertex.color = 0;
        } else {
            vertex.color = self.color;
            if (channels) {
                auto* const coordinates = output + sizeof(SpanningVertex);
                for (const auto lane : coordinate_lanes)
                    write_coordinate_pair(coordinates, source.coordinates[lane.source], base.coordinates[lane.channel], i);
                if (source.coordinates[5].u)
                    write_coordinate_pair(coordinates, source.coordinates[5], base.coordinates[5], i);
                else
                    write_coordinate_pair(coordinates, source.coordinates[3], base.coordinates[0], i);
            }
        }
    }
    if constexpr (!Alternate) {
        if (source.normals[0]) base.flags |= 1u;
    }
    auto* const observer = &base.observer;
    return reinterpret_cast<ObserverMethod>(const_cast<void*>(observer->methods[1]))(observer) == 1;
}

Word __fastcall initialize_optimized_1002faa0(OptimizedSpanningList* self, void*, const SpanningDescriptor* source,
                                             Word first, Word second) {
    return initialize_optimized<false>(*self, *source, first, second);
}

Word __fastcall initialize_optimized_1002fdc0(OptimizedSpanningList* self, void*, const SpanningDescriptor* source,
                                             Word first) {
    return initialize_optimized<true>(*self, *source, first, 0);
}

using Lock = SignedWord (__stdcall*)(void*, Word, Word, Byte**, Word);
using Unlock = SignedWord (__stdcall*)(void*);

Table read_table(const void* object) {
    Table methods;
    std::memcpy(&methods, object, sizeof methods);
    return methods;
}

void* captured_buffer(const VertexCapture& capture) {
    void* buffer;
    std::memcpy(&buffer, static_cast<const Byte*>(capture.row) + 8, sizeof buffer);
    return buffer;
}

bool lock_capture(const VertexCapture& capture, Byte*& output) {
    auto* const buffer = captured_buffer(capture);
    return reinterpret_cast<Lock>(const_cast<void*>(read_table(buffer)[0x2c / sizeof(Slot)]))(buffer, 0, 0, &output, 0) >= 0;
}

void unlock_capture(const VertexCapture& capture) {
    auto* const buffer = captured_buffer(capture);
    reinterpret_cast<Unlock>(const_cast<void*>(read_table(buffer)[0x30 / sizeof(Slot)]))(buffer);
}

void publish_capture(const OptimizedSpanningList& self) {
    dxg_vertex_format_100b6bc4 = self.format;
    dxg_vertex_count_100b6bc0 = self.base.vertex_count;
}

template<bool Color>
void transform_captured_vertices(OptimizedSpanningList& self, Byte* output) {
    if constexpr (Color) {
        if (dxg_scene_vertex_mode_100b6be0) {
            const Word color = dxg_vertex_packed_color_100aaca0;
            if (color != self.color) self.color = color;
        }
    }
    const auto* input = self.vertices;
    for (SignedWord i = 0; i < static_cast<SignedWord>(self.base.vertex_count);
         ++i, input += self.stride, output += self.stride) {
        auto& vertex = *reinterpret_cast<SpanningVertex*>(output);
        if (const auto* const child = static_cast<const Byte*>(self.base.children[self.selected_spans[i]])) {
            const auto& source = *reinterpret_cast<const SpanningVertex*>(input);
            const auto* const basis = reinterpret_cast<const float*>(child + 0x50);
            const auto& translation = *reinterpret_cast<const DxgSceneVector*>(child + 0x44);
            DxgSceneVector position;
            dxg_scene_transform_direction_100607c0(&position, basis, &source.position);
            binding_store_float(&vertex.position.x, static_cast<long double>(position.x) + translation.x);
            binding_store_float(&vertex.position.y, static_cast<long double>(position.y) + translation.y);
            binding_store_float(&vertex.position.z, static_cast<long double>(position.z) + translation.z);
            dxg_scene_transform_direction_100607c0(&vertex.normal, basis, &source.normal);
        }
        if constexpr (Color) vertex.color = self.color;
    }
}

void __fastcall draw_optimized_100300c0(OptimizedSpanningList* self, void*, Byte project, Byte bind_format) {
    publish_capture(*self);
    Byte* output;
    if (lock_capture(self->capture, output)) {
        transform_captured_vertices<true>(*self, output);
        if (project) {
            float length;
            float direction[3];
            const auto ratio = measure_dxg_plain_vertex_projection_1002ea20(&self->base, nullptr, &length, direction);
            if (static_cast<long double>(length) < static_cast<long double>(1e-5)) length = 1000000.0f;
            else binding_store_float(&length, 1.0L / length);
            project_dxg_plain_vertex_coordinates_1002e3f0(output, output, self->stride, self->base.coordinates[6],
                                                         self->base.vertex_count, ratio < 0.1f, direction, length);
        }
        unlock_capture(self->capture);
    }
    bind_dxg_static_vertices_10053430(&self->capture, bind_format);
}

void __fastcall draw_projected_optimized_10030280(OptimizedSpanningList* self, void*, const void* projection,
                                                  Byte bind_format) {
    publish_capture(*self);
    Byte* output;
    if (lock_capture(self->capture, output)) {
        transform_captured_vertices<false>(*self, output);
        if (bind_format)
            project_dxg_plain_vertex_surface_1002e770(projection, output, self->stride, self->base.coordinates[8],
                                                      self->base.vertex_count);
        unlock_capture(self->capture);
    }
    bind_dxg_static_vertices_10053430(&self->capture, bind_format);
    self->color = 0;
}

void __fastcall draw_optimized_100303d0(OptimizedSpanningList* self) {
    publish_capture(*self);
    Byte* output;
    if (lock_capture(self->capture, output)) {
        transform_captured_vertices<true>(*self, output);
        unlock_capture(self->capture);
    }
    bind_dxg_static_vertices_10053430(&self->capture, 0);
}

char spanning_name_100aadf4[] = "CompiledSpanningVertexList";
char optimized_name_100aae10[] = "OptimizedSpanningVertexList";
char normal_name_100aae2c[] = "NormalSpanningVertexList";
const char* __fastcall name_base_10033430(void*) { return spanning_name_100aadf4; }
const char* __fastcall name_optimized_100334a0(void*) { return optimized_name_100aae10; }
const char* __fastcall name_normal_100334e0(void*) { return normal_name_100aae2c; }
void* __fastcall identity_10019f40(void* self) { return self; }
void* __fastcall identity_10019f50(void* self) { return self; }
void* __fastcall identity_10019f60(void* self) { return self; }
Word __fastcall base_zero_10006060(void*) { return 0; }
Word __fastcall base_zero_10033450(void*, void*, Word, Word) { return 0; }
Word __fastcall base_zero_10033460(void*, void*, Word, Word, Word) { return 0; }

// The native non-optimized table declines both initialization requests.
Word __fastcall initialize_normal_10030570(void*, void*, const SpanningDescriptor*, Word, Word) { return 0; }
Word __fastcall initialize_normal_10030580(void*, void*, const SpanningDescriptor*, Word) { return 0; }
void __fastcall reset_normal_10030590(Observer*) {}
Word __fastcall map_normal_100305a0(Observer* observer) {
    reinterpret_cast<ObserverReset>(const_cast<void*>(observer->methods[0]))(observer);
    return 0;
}
void __fastcall draw_normal_100305b0(void*, void*, Word, Word) {}
void __fastcall draw_normal_100305c0(void*, void*, Word, Word) {}
void __fastcall draw_normal_100305d0(void*) {}
Word __fastcall add_normal_coordinates_100305e0(void*, void*, Word, Word) { return 0; }

#define SLOT(fn) reinterpret_cast<Slot>(fn)
#define EMPTY SLOT(dxg_empty_exit_callback_10027a00)
#define ARCHIVE SLOT(retain_node_archive_1004a690), SLOT(release_node_archive_1004a6a0)
#define ROOT_COMMON EMPTY, EMPTY, SLOT(default_false_10005eb0), EMPTY, EMPTY, EMPTY, \
    SLOT(default_one_word_10027a10), SLOT(default_true_10005ef0), SLOT(default_three_words_1001d570), \
    SLOT(default_three_words_1001d570), SLOT(default_two_words_10033440), EMPTY, EMPTY, \
    SLOT(default_true_10005ef0), EMPTY
const NormalTables normal_tables_1009a120{
    {ARCHIVE},
    {SLOT(name_normal_100334e0), SLOT(delete_normal_100334f0), SLOT(identity_10019f60), ROOT_COMMON,
     SLOT(draw_normal_100305b0), SLOT(draw_normal_100305c0), SLOT(draw_normal_100305d0),
     SLOT(add_normal_coordinates_100305e0), SLOT(initialize_normal_10030570), SLOT(initialize_normal_10030580)},
    {SLOT(reset_normal_10030590), SLOT(map_normal_100305a0)},
};
const SpanningTables optimized_tables_1009a190{
    {SLOT(reset_optimized_1002ff50), SLOT(map_optimized_1002ff70)},
    {ARCHIVE},
    {SLOT(name_optimized_100334a0), SLOT(delete_optimized_100334b0), SLOT(identity_10019f40), ROOT_COMMON,
     SLOT(draw_optimized_100300c0), SLOT(draw_projected_optimized_10030280), SLOT(draw_optimized_100303d0),
     SLOT(add_coordinates_1002ffb0), SLOT(initialize_optimized_1002faa0), SLOT(initialize_optimized_1002fdc0)},
};
const SpanningTables base_tables_1009a208{
    {EMPTY, SLOT(base_zero_10006060)},
    {ARCHIVE},
    {SLOT(name_base_10033430), SLOT(delete_base_10033470), SLOT(identity_10019f50), ROOT_COMMON,
     SLOT(default_two_words_10033440), SLOT(default_two_words_10033440), EMPTY,
     SLOT(base_zero_10033450), SLOT(base_zero_10033460), SLOT(base_zero_10033450)},
};
#undef ROOT_COMMON
#undef ARCHIVE
#undef EMPTY
#undef SLOT

SpanningList* construct_spanning_base(SpanningList& self) {
    construct_dxg_vertex_base_10033360(&self);
    link_observer(self.observer);
    self.loaded_spans = 0;
    self.children = nullptr;
    return &self;
}

// 1002F5BA / 1002F80A. Only near-one weights select a span.
bool select_spans(const SpanningDescriptor& source, Word* selected) {
    constexpr double near_one = 0.9999999999, minimum = 1e-10;
    for (Word vertex = 0; vertex < source.vertex_count; ++vertex) {
        Word matches = 0;
        for (Word span = 0; span < source.span_count; ++span) {
            const auto* const plane = source.weights[span];
            if (!plane) continue;
            const double& weight = plane[vertex];
            if (__builtin_bit_cast(std::uint64_t, weight) == 0x3ff0000000000000ull ||
                weight > near_one) {
                selected[vertex] = span;
                ++matches;
            } else if (weight >= minimum) {
                return false;
            }
        }
        if (matches != 1) return false;
    }
    return true;
}

// 1002F560 / 1002F7B0 share classification and storage. Only the initializer
// slot and the context arguments differ. The two allocation failures before
// initialization return directly in the native code, without unwinding.
template<bool Alternate>
void* build_spanning(const SpanningDescriptor& source, Word first, Word second) {
    auto* const selected = allocate<Word>(source.vertex_count);
    if (!selected) return nullptr;
    SpanningList* self;
    if (select_spans(source, selected)) {
        auto* const storage = allocate<OptimizedSpanningList>(1);
        if (!storage) return nullptr;
        auto* const optimized = ::new (storage) OptimizedSpanningList;
        self = construct_spanning_base(optimized->base);
        install_tables(*self, base_tables_1009a208);
        optimized->selected_spans = nullptr;
        optimized->vertices = nullptr;
        optimized->format = optimized->stride = optimized->coordinate_count = optimized->color = 0;
        install_tables(*self, optimized_tables_1009a190);
        optimized->selected_spans = selected;
    } else {
        ::_memFree(selected);
        auto* const storage = allocate<SpanningList>(1);
        if (!storage) return nullptr;
        self = construct_spanning_base(*::new (storage) SpanningList);
        self->observer.methods = normal_tables_1009a120.observer;
        self->methods = normal_tables_1009a120.root;
        self->archive = normal_tables_1009a120.archive;
    }
    self->vertex_count = source.vertex_count;
    self->children = allocate<void*>(source.span_count);
    if (!self->children) return nullptr;
    Word initialized;
    if constexpr (Alternate) {
        using Initialize = Word (__thiscall*)(SpanningList*, const SpanningDescriptor*, Word);
        initialized = reinterpret_cast<Initialize>(const_cast<void*>(self->methods[0x5c / sizeof(Slot)]))(self, &source, first);
    } else {
        using Initialize = Word (__thiscall*)(SpanningList*, const SpanningDescriptor*, Word, Word);
        initialized = reinterpret_cast<Initialize>(const_cast<void*>(self->methods[0x58 / sizeof(Slot)]))(
            self, &source, first, second);
    }
    if (initialized == 1) return self;
    release_node_100073d0(self);
    return nullptr;
}
} // namespace

void* __cdecl build_dxg_descriptor_1002f560(void* source, std::uint32_t first, std::uint32_t second) {
    return build_spanning<false>(*static_cast<const SpanningDescriptor*>(source), first, second);
}

void* __cdecl build_dxg_alternate_1002f7b0(void* source, std::uint32_t first) {
    return build_spanning<true>(*static_cast<const SpanningDescriptor*>(source), first, 0);
}
} // namespace nr::graphics
