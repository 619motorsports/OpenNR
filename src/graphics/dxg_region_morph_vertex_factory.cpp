#include "../platform/msvc_alias.h"
#include "dxg_descriptor_registry.h"
#include "core/x87_trig.h"
#include "runtime/rts_startup.h"

#include <cmath>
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
extern void* volatile dxg_context_device_observers_100b6be8;
extern volatile std::uint32_t dxg_static_vertex_bytes_100b6bec;
extern volatile std::uint8_t dxg_scene_vertex_mode_100b6be0;
extern volatile std::uint32_t dxg_vertex_packed_color_100aaca0;
extern volatile std::uint32_t dxg_vertex_count_100b6bc0;
extern volatile std::uint32_t dxg_vertex_format_100b6bc4;
extern std::uint8_t* dxg_device_cache_head_100c56ac;
extern std::uint8_t* dxg_batch_vertex_data_100c4e84;
extern std::uint32_t dxg_batch_vertex_count_100c3270;
std::uint8_t __cdecl lock_dxg_batch_vertices_10052e90(std::uint32_t, std::uint32_t, std::uint8_t, std::uint32_t);
std::uint8_t __cdecl bind_dxg_static_vertices_10053430(const void*, std::uint8_t);
long double __fastcall measure_dxg_plain_vertex_projection_1002ea20(const void*, void*, float*, float*);
void __cdecl project_dxg_plain_vertex_coordinates_1002e3f0(
    const std::uint8_t*, std::uint8_t*, std::uint32_t, std::int32_t, std::uint32_t, std::uint8_t, const float*, float);
void __cdecl project_dxg_plain_vertex_surface_1002e770(
    const void*, std::uint8_t*, std::uint32_t, std::int32_t, std::uint32_t);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Count = std::int32_t;
using Slot = const void*;
using Table = Slot const*;
using nr2003::core::binding_equal_float;
using nr2003::core::binding_store_float;

using PointBounds = DxgVertexBounds;
struct Observer {
    Table volatile methods;
    void* next;
    void* previous;
};

struct VertexCapture {
    std::uint16_t first, count;
    void* row;
};

struct RegionSource {
    const char* state_name;
    Count bit_count;
    Word first_bit;
    Count count;
    const Word* indices;
    const volatile double* positions[4];
    const volatile double* normals[3];
    const double* alpha;
};

struct Region {
    Byte* state;
    float weight, applied_weight;
    Word mask, first_bit;
    float bit_scale;
    Count count;
    Word* indices;
    Word position_width;
    float* positions;
    float* normals;
};

struct RegionVertices {
    Table volatile methods;
    Word references;
    Table volatile archive;
    Word flags;
    PointBounds bounds;
    Word count, static_bytes;
    Count coordinates[9];
    Observer observer;
    VertexCapture capture;
    Byte* base;
    Byte* working;
    Word format, stride, coordinate_count;
    Word base_color, working_color;
    Word shared_mask;
    Count loaded_regions;
    Region* regions;
};

NR_ASSERT_LAYOUT_32((sizeof(RegionSource) == 0x34 && offsetof(RegionSource, positions) == 0x14 &&
              offsetof(RegionSource, normals) == 0x24), "");
NR_ASSERT_LAYOUT_32((sizeof(Region) == 0x2c && offsetof(Region, mask) == 0x0c &&
              offsetof(Region, indices) == 0x1c && offsetof(Region, normals) == 0x28), "");
NR_ASSERT_LAYOUT_32((sizeof(RegionVertices) == 0x94 && offsetof(RegionVertices, archive) == 8 &&
              offsetof(RegionVertices, bounds) == 0x10 && offsetof(PointBounds, valid) == 0x18 &&
              offsetof(RegionVertices, count) == 0x2c && offsetof(RegionVertices, coordinates) == 0x34 &&
              offsetof(RegionVertices, observer) == 0x58 && offsetof(RegionVertices, capture) == 0x64 &&
              offsetof(RegionVertices, base) == 0x6c && offsetof(RegionVertices, working) == 0x70 &&
              offsetof(RegionVertices, format) == 0x74 && offsetof(RegionVertices, working_color) == 0x84 &&
              offsetof(RegionVertices, shared_mask) == 0x88 && offsetof(RegionVertices, regions) == 0x90), "");

struct RegionTables { Slot observer[2], archive[2], root[22]; };
NR_ASSERT_LAYOUT_32((sizeof(RegionTables) == 0x68 && offsetof(RegionTables, archive) == 8 && offsetof(RegionTables, root) == 0x10), "");

char region_name_100aae48[] = "CompiledRegionMorphVertexList";
const char* __fastcall get_region_name_10033520(void*) { return region_name_100aae48; }
void* __fastcall finish_region_10019f70(void* self) { return self; }
void* __fastcall delete_region_list_10033530(RegionVertices*, void*, Word);
void __fastcall reset_region_observer_10030760(Observer*);
Word __fastcall upload_region_observer_10030780(Observer*);
void __fastcall draw_region_100307c0(RegionVertices*, void*, Byte project, Byte bind_format);
void __fastcall draw_projected_region_10030bb0(RegionVertices*, void*, const void* projection, Byte bind_format);
void __fastcall draw_uncolored_region_10030e00(RegionVertices*);
Word __fastcall add_region_coordinates_10030610(RegionVertices*, void*, Word channel, Byte alternate);

#define SLOT(method) reinterpret_cast<Slot>(method)
const Slot observer_base_10097948[]{SLOT(pure_call_10085c1c), SLOT(pure_call_10085c1c)};
const RegionTables region_tables_1009a278{
    {SLOT(reset_region_observer_10030760), SLOT(upload_region_observer_10030780)},
    {SLOT(retain_node_archive_1004a690), SLOT(release_node_archive_1004a6a0)},
    {SLOT(get_region_name_10033520), SLOT(delete_region_list_10033530), SLOT(finish_region_10019f70),
     SLOT(dxg_empty_exit_callback_10027a00), SLOT(dxg_empty_exit_callback_10027a00), SLOT(default_false_10005eb0),
     SLOT(dxg_empty_exit_callback_10027a00), SLOT(dxg_empty_exit_callback_10027a00), SLOT(dxg_empty_exit_callback_10027a00),
     SLOT(default_one_word_10027a10), SLOT(default_true_10005ef0), SLOT(default_three_words_1001d570),
     SLOT(default_three_words_1001d570), SLOT(default_two_words_10033440), SLOT(dxg_empty_exit_callback_10027a00),
     SLOT(dxg_empty_exit_callback_10027a00), SLOT(default_true_10005ef0), SLOT(dxg_empty_exit_callback_10027a00),
     SLOT(draw_region_100307c0), SLOT(draw_projected_region_10030bb0), SLOT(draw_uncolored_region_10030e00),
     SLOT(add_region_coordinates_10030610)},
};
#undef SLOT

template<class T>
T read_field(const void* data, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(data) + offset, sizeof value);
    return value;
}

template<class T>
void write_field(void* data, unsigned offset, const T& value) {
    std::memcpy(static_cast<Byte*>(data) + offset, &value, sizeof value);
}

void* allocate(Word bytes) {
    void* storage;
    return ::_memAlloc(&storage, bytes) ? storage : nullptr;
}

void free_storage(void* storage) {
    if (storage) ::_memFree(storage);
}

void copy_storage(void* to, const void* from, Word bytes) {
    if (bytes) std::memcpy(to, from, bytes);
}

void set_region_tables(RegionVertices& self) {
    self.methods = region_tables_1009a278.root;
    self.archive = region_tables_1009a278.archive;
    self.observer.methods = region_tables_1009a278.observer;
}

// 10031080. The device observer is an embedded view at +0x58, not a second allocation.
RegionVertices* construct_region_list_10031080(void* storage) {
    auto* self = ::new (storage) RegionVertices;
    void* const head = dxg_context_device_observers_100b6be8;
    construct_dxg_vertex_base_10033360(self);
    auto& observer = self->observer;
    observer.next = nullptr;
    observer.previous = nullptr;
    observer.methods = observer_base_10097948;
    if (head) write_field(head, offsetof(Observer, previous), static_cast<void*>(&observer));
    observer.previous = nullptr;
    observer.next = head;
    dxg_context_device_observers_100b6be8 = &observer;

    // 100310E6 leaves the working pointer and capture untouched.
    self->base = nullptr;
    self->format = self->stride = self->coordinate_count = 0;
    self->base_color = self->working_color = self->shared_mask = 0;
    self->loaded_regions = 0;
    self->regions = nullptr;
    set_region_tables(*self);
    return self;
}

RegionVertices& root_from_observer(Observer* observer) {
    return *reinterpret_cast<RegionVertices*>(reinterpret_cast<Byte*>(observer) - offsetof(RegionVertices, observer));
}

void __fastcall reset_region_observer_10030760(Observer* observer) {
    auto& self = root_from_observer(observer);
    const Word remaining = dxg_static_vertex_bytes_100b6bec - self.static_bytes;
    self.static_bytes = 0;
    dxg_static_vertex_bytes_100b6bec = remaining;
}

// 10030780 calls the reset slot before uploading the current base vertices.
Word __fastcall upload_region_observer_10030780(Observer* observer) {
    reinterpret_cast<void (__thiscall*)(Observer*)>(const_cast<void*>(observer->methods[0]))(observer);
    auto& self = root_from_observer(observer);
    self.base_color = self.working_color;
    return upload_dxg_static_vertex_list_1002e9b0(&self, nullptr, &self.capture, self.base,
                                                 self.format, self.stride, self.count) == 1;
}

Word upload_region(Observer& observer) {
    return reinterpret_cast<Word (__thiscall*)(Observer*)>(const_cast<void*>(observer.methods[1]))(&observer);
}

void destroy_region_10033560(Region& region) {
    free_storage(region.positions);
    free_storage(region.normals);
    free_storage(region.indices);
    if (auto* const state = region.state) {
        auto* const archive = state + 8;
        const auto* const table = read_field<Table>(archive, 0);
        reinterpret_cast<Byte (__thiscall*)(void*)>(const_cast<void*>(table[1]))(archive);
    }
    region.state = nullptr;
    region.indices = nullptr;
    region.positions = region.normals = nullptr;
    region.count = 0;
}

// 10031B70 restores the tables, releases every allocated row in reverse order,
// and unlinks the observer before entering the common vertex destructor.
void* __fastcall delete_region_list_10033530(RegionVertices* self, void*, Word flags) {
    set_region_tables(*self);
    if (auto* const regions = self->regions) {
        auto* const cookie = reinterpret_cast<Word*>(regions) - 1;
        auto count = *cookie;
        if (static_cast<Count>(count - 1u) >= 0)
            while (count) destroy_region_10033560(regions[--count]);
        ::_memFree(cookie);
    }
    self->regions = nullptr;
    auto& observer = self->observer;
    reset_region_observer_10030760(&observer);
    free_storage(self->base);
    self->base = nullptr;
    free_storage(self->working);
    self->base = nullptr; // The native destructor clears +0x6c again, not +0x70.
    self->shared_mask = 0;
    self->loaded_regions = 0;
    observer.methods = observer_base_10097948;
    const auto next = observer.next;
    const auto previous = observer.previous;
    if (next) write_field(next, offsetof(Observer, previous), previous);
    if (previous) write_field(previous, offsetof(Observer, next), next);
    observer.next = observer.previous = nullptr;
    if (!previous) dxg_context_device_observers_100b6be8 = next;
    destroy_dxg_vertex_base_1002e1e0(self);
    if (flags & 1u) ::_memFree(self);
    return self;
}

// 1002E210 counts the plane pointers, then interleaves that many consecutive planes.
float* copy_delta_planes_1002e210(Word count, const volatile double* const (&planes)[4], Word& width) {
    width = 1u + (planes[1] != nullptr) + (planes[2] != nullptr) + (planes[3] != nullptr);
    auto* const output = static_cast<float*>(allocate(count * width * sizeof(float)));
    if (output) {
        for (Word component = 0; component != width; ++component) {
            auto* const source = planes[component];
            for (Word i = 0; i != count; ++i)
                binding_store_float(output + i * width + component, source[i]);
        }
    }
    return output;
}

bool load_region_10031130(Region& region, const RegionSource& source) {
    region.state = acquire_dxg_switch_state_10026f90(source.state_name);
    if (!region.state) return false;
    if (source.bit_count > 0) {
        const Word bits = static_cast<Word>(source.bit_count);
        const Word low_mask = (1u << (bits & 31u)) - 1u;
        const Word shift = source.first_bit & 31u;
        region.first_bit = source.first_bit;
        binding_store_float(&region.bit_scale, 1.0L / low_mask);
        region.mask |= bits >= 32u ? ~Word{0} : (low_mask << shift) | (low_mask >> ((0u - shift) & 31u));
    } else {
        region.mask = region.first_bit = 0;
        region.bit_scale = 0;
    }
    const Word bytes = static_cast<Word>(source.count) * sizeof(Word);
    region.indices = static_cast<Word*>(allocate(bytes));
    if (!region.indices) return false;
    copy_storage(region.indices, source.indices, bytes);
    region.count = source.count;
    if (source.positions[0]) {
        region.positions = copy_delta_planes_1002e210(source.count, source.positions, region.position_width);
        if (!region.positions) return false;
    }
    if (source.normals[0]) {
        const volatile double* const planes[]{source.normals[0], source.normals[1], source.normals[2], nullptr};
        Word normal_width;
        region.normals = copy_delta_planes_1002e210(source.count, planes, normal_width);
        if (!region.normals) return false;
    }
    return true;
}

Region* allocate_regions(Word count) {
    auto* const cookie = static_cast<Word*>(allocate(sizeof(Word) + count * sizeof(Region)));
    if (!cookie) return nullptr;
    *cookie = count;
    auto* const regions = reinterpret_cast<Region*>(cookie + 1);
    if (static_cast<Count>(count - 1u) >= 0)
        for (Word i = 0; i != count; ++i) ::new (regions + i) Region{};
    return regions;
}

bool load_regions(RegionVertices& self, const void* source) {
    const auto count = read_field<Count>(source, 0x94);
    self.regions = allocate_regions(count);
    if (!self.regions) return false;
    if (count > 0) {
        const auto* inputs = read_field<const RegionSource*>(source, 0x98);
        for (Count i = 0; i < count; ++i) {
            if (!load_region_10031130(self.regions[i], inputs[i])) return false;
            ++self.loaded_regions;
        }
        // A shared state and nonzero masks let all three drawing slots skip morphing.
        const auto* const state = self.regions[0].state;
        for (Count i = 0; i < count; ++i) {
            const auto& region = self.regions[i];
            if (!region.mask || region.state != state) {
                self.shared_mask = 0;
                break;
            }
            self.shared_mask |= region.mask;
        }
    }
    return true;
}

const volatile double* plane(const void* source, unsigned offset) {
    return read_field<const volatile double*>(source, offset);
}

struct CoordinatePair { unsigned source_offset, channel; };
constexpr CoordinatePair coordinate_pairs[]{{0x10, 2}, {0x50, 4}, {0x20, 7}, {0x30, 3}};

void write_coordinate_pair(Byte* output, const void* source, unsigned offset, Count lane, Word i) {
    const auto* const u = plane(source, offset);
    if (!u) return;
    auto* const destination = output + 8 * lane;
    binding_store_float(destination, u[i]);
    binding_store_float(destination + sizeof(float), plane(source, offset + 4)[i]);
}

template<bool Alternate>
void pack_base_vertices(RegionVertices& self, Byte* output, const void* source) {
    self.bounds.valid = 0;
    const auto count = static_cast<Count>(self.count);
    for (Count i = 0; i < count; ++i, output += self.stride) {
        float position[3];
        for (unsigned component = 0; component != 3; ++component)
            binding_store_float(position + component, plane(source, 0x74 + sizeof(void*) * component)[i]);
        include_dxg_vertex_bound_10026a40(&self.bounds, position);
        std::memcpy(output, position, sizeof position);
        if (const auto* const normal_x = plane(source, 0x84)) {
            binding_store_float(output + 0x0c, normal_x[i]);
            binding_store_float(output + 0x10, plane(source, 0x88)[i]);
            binding_store_float(output + 0x14, plane(source, 0x8c)[i]);
        } else {
            constexpr float normal[]{1, 0, 0};
            std::memcpy(output + 0x0c, normal, sizeof normal);
        }
        write_field(output, 0x18, self.base_color);
        if constexpr (!Alternate) {
            if (self.coordinate_count) {
                auto* const coordinates = output + 0x1c;
                for (const auto pair : coordinate_pairs)
                    write_coordinate_pair(coordinates, source, pair.source_offset, self.coordinates[pair.channel], i);
                if (plane(source, 0x60))
                    write_coordinate_pair(coordinates, source, 0x60, self.coordinates[5], i);
                else
                    write_coordinate_pair(coordinates, source, 0x40, self.coordinates[0], i);
            }
        }
    }
    if constexpr (!Alternate) {
        if (plane(source, 0x84)) self.flags |= 1u;
    }
}

template<bool Alternate>
RegionVertices* build_region_list(void* source, bool reserve_surface) {
    auto* const storage = allocate(sizeof(RegionVertices));
    if (!storage) return nullptr;
    auto* const self = construct_region_list_10031080(storage);
    self->count = read_field<Word>(source, 0x70);
    Word channels = 0;
    if constexpr (!Alternate) {
        for (auto& lane : self->coordinates) lane = -1;
        if (reserve_surface) self->coordinates[8] = channels++;
        if (plane(source, 0x60)) self->coordinates[5] = channels++;
        else if (plane(source, 0x40)) self->coordinates[0] = channels++;
        for (const auto pair : coordinate_pairs)
            if (plane(source, pair.source_offset)) self->coordinates[pair.channel] = channels++;
        self->coordinate_count = channels;
    }
    self->format = 0x52u | (channels << 8);
    self->stride = 0x1cu + 8u * channels;
    const Word bytes = self->count * self->stride;
    if (auto* const vertices = static_cast<Byte*>(allocate(bytes))) {
        pack_base_vertices<Alternate>(*self, vertices, source);
        if (load_regions(*self, source)) {
            self->base = vertices;
            self->working = static_cast<Byte*>(allocate(bytes));
            // The native second vertex allocation goes straight to the copy.
            copy_storage(self->working, vertices, bytes);
            if (upload_region(self->observer) == 1) return self;
        }
        // The late upload failure also takes this free before the root release.
        ::_memFree(vertices);
    }
    release_node_100073d0(self);
    return nullptr;
}

// 10030610 shares the vertex expansion with the plain list, then rebuilds its working copy.
Word __fastcall add_region_coordinates_10030610(RegionVertices* self, void*, Word channel, Byte alternate) {
    Count insert = -1;
    if (channel == 6) {
        if (self->coordinates[0] >= 0) {
            insert = 1;
        } else if (self->coordinates[8] != 0) {
            insert = 0;
        } else {
            self->coordinates[6] = 0;
            if (!alternate) return 1;
            channel = 8;
        }
    }
    auto* const vertices = expand_dxg_vertex_coordinates_1002e300(
        self->base, self->stride, self->count, insert < 0 ? -1 : 0x1c + 8 * insert);
    if (!vertices) return 0;
    free_storage(self->base);
    self->base = vertices;
    const auto count = self->coordinate_count;
    if (insert >= 0) {
        for (auto& coordinate : self->coordinates)
            if (coordinate >= insert) ++coordinate;
        self->coordinates[channel] = insert;
    } else {
        self->coordinates[channel] = static_cast<Count>(count);
    }
    const Word old_format_bits = static_cast<Count>(count) > 0 ? count << 8 : 0;
    self->coordinate_count = count + 1u;
    self->format = (self->format & ~old_format_bits) | (self->coordinate_count << 8);
    self->stride += 8;
    free_storage(self->working);
    const Word bytes = self->count * self->stride;
    self->working = static_cast<Byte*>(allocate(bytes));
    copy_storage(self->working, self->base, bytes);
    return upload_region(self->observer) != 0;
}

void publish_batch(const RegionVertices& self) {
    dxg_vertex_format_100b6bc4 = self.format;
    dxg_vertex_count_100b6bc0 = self.count;
}

void append_batch(const RegionVertices& self, const Byte* vertices, Byte bind_format) {
    const Word reserve = self.count > 0x800u ? self.count : 0x800u;
    if (!lock_dxg_batch_vertices_10052e90(self.stride, self.format, bind_format, reserve)) {
        dxg_batch_vertex_count_100c3270 = 0;
        return;
    }
    auto* const row = dxg_device_cache_head_100c56ac;
    const Word stride = read_field<Word>(row, 0);
    const Word first = dxg_batch_vertex_count_100c3270;
    const Word bytes = stride * self.count;
    if (bytes) std::memcpy(dxg_batch_vertex_data_100c4e84 + stride * first, vertices, bytes);
    write_field(row, 0x0c, read_field<Word>(row, 0x0c) + self.count);
    dxg_batch_vertex_count_100c3270 = first + self.count;
}

bool use_base_vertices(const RegionVertices& self) {
    return self.shared_mask && !(read_field<Word>(self.regions[0].state, 0x3c) & self.shared_mask);
}

long double region_weight(const Region& region) {
    if (!region.mask) {
        const float w = read_field<float>(region.state, 0x38);
        return std::isfinite(w) ? static_cast<long double>(w) : 0.0L;
    }
    const auto bits = (read_field<Word>(region.state, 0x3c) & region.mask) >> (region.first_bit & 31u);
    return static_cast<long double>(bits) * region.bit_scale;
}

void update_vertex_color(RegionVertices& self, Byte* vertices, Word& cache) {
    const auto color = dxg_vertex_packed_color_100aaca0;
    if (color == cache) return;
    cache = color;
    for (Count i = 0, count = static_cast<Count>(self.count); i < count; ++i, vertices += self.stride)
        write_field(vertices, 0x18, color);
}

void project_reflection(const RegionVertices& self, Byte* vertices) {
    float length;
    float direction[3];
    const auto ratio = measure_dxg_plain_vertex_projection_1002ea20(&self, nullptr, &length, direction);
    float inverse = 1000000.0f;
    if (!(static_cast<long double>(length) < static_cast<long double>(1e-5)))
        binding_store_float(&inverse, 1.0L / length);
    project_dxg_plain_vertex_coordinates_1002e3f0(
        vertices, vertices, self.stride, self.coordinates[6], self.count, ratio < 0.1f, direction, inverse);
}

void apply_deltas(Byte* output, const Byte* input, const float* delta, long double weight) {
    for (unsigned component = 0; component != 3; ++component) {
        const auto offset = sizeof(float) * component;
        binding_store_float(output + offset, weight * delta[component] + read_field<float>(input, offset));
    }
}

// 10030F53 uses the rounded square sum for the inverse-root seed. The new
// normal's Z component stays extended until its square has been added.
void apply_and_normalize_normal(Byte* output, const Byte* input, const float* delta, long double weight) {
    binding_store_float(output, weight * delta[0] + read_field<float>(input, 0));
    binding_store_float(output + 4, weight * delta[1] + read_field<float>(input, 4));
    const long double z = weight * delta[2] + read_field<float>(input, 8);
    binding_store_float(output + 8, z);
    const long double x = read_field<float>(output, 0);
    const long double y = read_field<float>(output, 4);
    float squared;
    binding_store_float(&squared, (x * x + y * y) + z * z);
    if (!std::isfinite(squared) || !(squared > 1e-12f)) return;
    const auto seed_bits = (0xbe7ffffdu - __builtin_bit_cast(Word, squared)) >> 1;
    const long double seed = __builtin_bit_cast(float, seed_bits);
    const long double half = static_cast<long double>(squared) * 0.5f;
    const long double step = (1.5f - (seed * seed) * half) * seed;
    const long double inverse = (1.5f - half * (step * step)) * step;
    for (unsigned offset = 0; offset != 12; offset += sizeof(float))
        binding_store_float(output + offset, inverse * read_field<float>(output, offset));
}

template<bool Accumulate, bool Normalize = false>
void apply_region(const RegionVertices& self, const Region& region, long double weight) {
    const auto* positions = region.positions;
    const auto* normals = region.normals;
    for (Count i = 0; i < region.count; ++i) {
        const Word offset = self.stride * region.indices[i];
        auto* const output = self.working + offset;
        const auto* const input = Accumulate ? output : self.base + offset;
        apply_deltas(output, input, positions, weight);
        // The native draw loops take three floats per row, even for four source planes.
        positions += 3;
        if (normals) {
            if constexpr (Normalize)
                apply_and_normalize_normal(output + 0x0c, input + 0x0c, normals, weight);
            else
                apply_deltas(output + 0x0c, input + 0x0c, normals, weight);
            normals += 3;
        }
    }
}

constexpr float weight_threshold = 0.001f; // 100979BC, bits 0x3a83126f.

void update_accumulated_regions(RegionVertices& self) {
    bool changed = false;
    for (Count i = 0; i < self.loaded_regions; ++i) {
        auto& region = self.regions[i];
        binding_store_float(&region.weight, region_weight(region));
        if (!binding_equal_float(region.weight, region.applied_weight)) changed = true;
    }
    if (!changed) return;
    copy_storage(self.working, self.base, self.count * self.stride);
    self.working_color = self.base_color;
    for (Count i = 0; i < self.loaded_regions; ++i) {
        auto& region = self.regions[i];
        if (region.weight > weight_threshold || region.applied_weight > weight_threshold)
            apply_region<true>(self, region, region.weight);
        region.applied_weight = region.weight;
    }
}

template<bool Normalize>
void apply_regions_from_base(RegionVertices& self) {
    for (Count i = 0; i < self.loaded_regions; ++i) {
        const auto& region = self.regions[i];
        const auto weight = region_weight(region);
        if (weight > weight_threshold) {
            apply_region<false, Normalize>(self, region, weight);
            self.working_color = 0;
        }
    }
}

void __fastcall draw_region_100307c0(RegionVertices* self, void*, Byte project, Byte bind_format) {
    publish_batch(*self);
    auto* vertices = self->working;
    if (use_base_vertices(*self)) {
        if (!dxg_scene_vertex_mode_100b6be0 && !project) {
            bind_dxg_static_vertices_10053430(&self->capture, bind_format);
            return;
        }
        vertices = self->base;
        if (dxg_scene_vertex_mode_100b6be0) update_vertex_color(*self, vertices, self->base_color);
    } else {
        update_accumulated_regions(*self);
        if (dxg_scene_vertex_mode_100b6be0) update_vertex_color(*self, vertices, self->working_color);
    }
    if (project) project_reflection(*self, vertices);
    append_batch(*self, vertices, bind_format);
}

void __fastcall draw_projected_region_10030bb0(RegionVertices* self, void*, const void* projection, Byte bind_format) {
    publish_batch(*self);
    auto* vertices = self->base;
    if (!use_base_vertices(*self)) {
        apply_regions_from_base<false>(*self);
        vertices = self->working;
    }
    if (bind_format)
        project_dxg_plain_vertex_surface_1002e770(projection, vertices, self->stride, self->coordinates[8], self->count);
    append_batch(*self, vertices, bind_format);
}

void __fastcall draw_uncolored_region_10030e00(RegionVertices* self) {
    dxg_vertex_count_100b6bc0 = self->count;
    dxg_vertex_format_100b6bc4 = self->format;
    if (use_base_vertices(*self)) {
        append_batch(*self, self->base, 0);
    } else {
        apply_regions_from_base<true>(*self);
        append_batch(*self, self->working, 0);
    }
}
} // namespace

// 10032E00/10032E20 return the complete root, not the view at +8 or +0x58.
void* __cdecl build_dxg_descriptor_10031390(void* source, Word, Word reserve_surface) {
    return build_region_list<false>(source, static_cast<Byte>(reserve_surface) != 0);
}

void* __cdecl build_dxg_alternate_10031840(void* source, Word) {
    return build_region_list<true>(source, false);
}
} // namespace nr::graphics
