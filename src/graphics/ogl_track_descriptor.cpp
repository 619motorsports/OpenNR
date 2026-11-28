#include "ogl_depth_atlas.h"
#include "ogl_first_context.h"
#include "ogl_point_light.h"
#include "ogl_renderer_frame_slots.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_track_mesh.h"

#include <algorithm>
#include <cstddef>
#include <new>

namespace nr::graphics {

std::uint32_t __fastcall compile_ogl_track_detail_list_100377f0(void*, void*, void*);
std::uint32_t __fastcall stitch_ogl_track_segment_10038780(void* current, void*, void* previous, void* next);
std::uint32_t __fastcall rebuild_ogl_track_strip_index_10053990(void* scene);
std::uint32_t __fastcall rebuild_ogl_track_strip_index_10053cb0(void* scene);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Count = std::int32_t;

struct Point { float x, y, z; };

struct CompiledTrack {
    const void* primary;
    Word references;
    const void* archive;
    Point origin;
    void** segments;
    Count segment_count;
    void** resources;
    Count resource_count;
    void** details;
    Count detail_count;
    Byte* associations;
    float length;
    float half_length;
    float negative_half_length;
    Word descriptor_word;
};
static_assert(sizeof(CompiledTrack) == 0x44 && offsetof(CompiledTrack, associations) == 0x30);
static_assert(offsetof(CompiledTrack, details) == 0x28 && offsetof(CompiledTrack, detail_count) == 0x2c);

const char* __fastcall compiled_track_name_10042790(void*) { return "CompiledTrack"; }
void* __fastcall delete_ogl_track_100427a0(void*, void*, Word);

struct TrackTables {
    const void* archive[2];
    const void* primary[2];
};
static_assert(sizeof(TrackTables) == 0x10 && offsetof(TrackTables, primary) == 8);
const TrackTables track_tables_10066f18 = {
    {reinterpret_cast<const void*>(&add_reference_ogl_archive_10023040),
     reinterpret_cast<const void*>(&release_ogl_archive_10023050)},
    {reinterpret_cast<const void*>(&compiled_track_name_10042790),
     reinterpret_cast<const void*>(&delete_ogl_track_100427a0)},
};

CompiledTrack* __fastcall construct_ogl_track_10037400(void* storage) {
    auto* track = ::new (storage) CompiledTrack;
    track->primary = track_tables_10066f18.primary;
    track->references = 1;
    track->archive = track_tables_10066f18.archive;
    track->origin = {};
    track->segments = nullptr;
    track->segment_count = 0;
    track->resources = nullptr;
    track->resource_count = 0;
    track->details = nullptr;
    track->detail_count = 0;
    track->descriptor_word = 0;
    return track;
}

void release_forward(void** readers, Count count) {
    if (readers)
        for (Count i = 0; i < count; ++i) release_ogl_object_100060a0(readers[i]);
}

void release_reverse(void** readers, Count count) {
    while (count > 0) release_ogl_object_100060a0(readers[--count]);
}

void free_if_present(void* storage) {
    if (storage) ogl_mem_free_10057d08(storage);
}

void __fastcall destroy_ogl_track_10037440(CompiledTrack* track) {
    track->primary = track_tables_10066f18.primary;
    track->archive = track_tables_10066f18.archive;
    release_forward(track->segments, track->segment_count);
    free_if_present(track->segments);
    track->segments = nullptr;
    track->segment_count = 0;
    release_forward(track->resources, track->resource_count);
    release_forward(track->details, track->detail_count);
    free_if_present(track->resources);
    free_if_present(track->details);
    track->resources = nullptr;
    track->resource_count = 0;
    track->details = nullptr;
    track->detail_count = 0;
    ogl_mem_free_10057d08(track->associations);
    track->primary = ogl_pool_table_100658bc;
}

void* __fastcall delete_ogl_track_100427a0(void* storage, void*, Word flags) {
    destroy_ogl_track_10037440(static_cast<CompiledTrack*>(storage));
    if (flags & 1) ogl_mem_free_10057d08(storage);
    return storage;
}

template<class T>
T* allocate(Word count, void* seed = nullptr) {
    return ogl_mem_allocate_10057d0e(&seed, count * sizeof(T)) ? static_cast<T*>(seed) : nullptr;
}

// Renderer virtual slot +0x148 produces one 0x4d0-byte association per source segment.
std::uint32_t __fastcall associate_ogl_track_10041f80(CompiledTrack* track, void*, const void* source) {
    constexpr Word association_size = 0x4d0;
    const auto count = ogl_module_field<Count>(source, 0x10);
    void* storage = nullptr;
    const auto allocated = ogl_mem_allocate_10057d0e(&storage, static_cast<Word>(count) * association_size);
    if (!allocated || !storage) return 0;
    track->associations = static_cast<Byte*>(storage);
    track->length = 0;
    for (Count i = 0; i < ogl_module_field<Count>(source, 0x10); ++i) {
        auto* const renderer = static_cast<void* volatile&>(ogl_renderer_interface_10079e64);
        const auto table = ogl_module_field<const void*>(renderer, 0);
        const auto build = ogl_module_field<decltype(&ogl_frame_10013b40)>(table, 0x148);
        const auto segments = ogl_module_field<void* const*>(source, 0x0c);
        track->length = static_cast<float>(build(static_cast<OglRendererStorage*>(renderer), nullptr,
            segments[i], ogl_module_field<Word>(&track->length, 0), track->associations + i * association_size));
    }
    track->half_length = track->length * 0.5f;
    track->negative_half_length = -track->half_length;
    return 1;
}

Word __fastcall stitch_ogl_track_neighbors_100383f0(CompiledTrack* track) {
    for (Count i = 0; i < track->segment_count; ++i) {
        const auto count = track->segment_count;
        auto** const segments = track->segments;
        if (stitch_ogl_track_segment_10038780(segments[i], nullptr,
                segments[i > 0 ? i - 1 : count - 1], segments[i + 1 < count ? i + 1 : 0]) != 1)
            return 0;
    }
    return 1;
}

struct StripBounds { Point lower, upper; Byte present; };
struct StripColor { Byte red, green, blue, alpha; };
struct StripUv { float u, v; };
struct Strip {
    const void* table;
    StripBounds bounds;
    Word count;
    Point* positions;
    StripColor* colors;
    StripUv* uv;
    Strip* next;
    void* reader;
};
static_assert(sizeof(Point) == 0x0c && sizeof(StripColor) == 4 && sizeof(StripUv) == 8);
static_assert(sizeof(StripBounds) == 0x1c && offsetof(StripBounds, present) == 0x18);
static_assert(sizeof(Strip) == 0x38 && offsetof(Strip, count) == 0x20 && offsetof(Strip, reader) == 0x34);

using StripDelete = Strip* (__fastcall*)(Strip*, void*, Word);
Strip* __fastcall delete_ogl_track_first_strip_100427d0(Strip*, void*, Word);
Strip* __fastcall delete_ogl_track_second_strip_10042850(Strip*, void*, Word);
const StripDelete strip_table_10066f28[] = {&delete_ogl_track_first_strip_100427d0};
const StripDelete strip_table_10066f2c[] = {&delete_ogl_track_second_strip_10042850};

struct StripReaderTable {
    decltype(&add_reference_ogl_archive_10023040) retain;
    decltype(&release_ogl_archive_10023050) release;
};

// Both secondary calls receive the interface at reader + 8, not the object.
void retain_strip_reader(void* reader) {
    auto* archive = static_cast<Byte*>(reader) + 8;
    ogl_module_field<const StripReaderTable*>(archive, 0)->retain(archive);
}

void release_strip_reader(void* reader) {
    auto* archive = static_cast<Byte*>(reader) + 8;
    ogl_module_field<const StripReaderTable*>(archive, 0)->release(archive);
}

void delete_strip(Strip* strip) {
    const auto remove = ogl_module_field<StripDelete>(strip->table, 0);
    remove(strip, nullptr, 1);
}

Strip* destroy_strip(Strip* strip, Word flags, const StripDelete* table) {
    strip->table = table;
    if (strip->next) delete_strip(strip->next);
    strip->next = nullptr;
    free_if_present(strip->positions);
    free_if_present(strip->colors);
    free_if_present(strip->uv);
    if (strip->reader) release_strip_reader(strip->reader);
    strip->positions = nullptr;
    strip->colors = nullptr;
    strip->uv = nullptr;
    if (flags & 1) ogl_mem_free_10057d08(strip);
    return strip;
}

Strip* __fastcall delete_ogl_track_first_strip_100427d0(Strip* strip, void*, Word flags) {
    return destroy_strip(strip, flags, strip_table_10066f28);
}

Strip* __fastcall delete_ogl_track_second_strip_10042850(Strip* strip, void*, Word flags) {
    return destroy_strip(strip, flags, strip_table_10066f2c);
}

void include_point(StripBounds& bounds, const Point& point) {
    if (!bounds.present) {
        bounds.lower = point;
        bounds.upper = point;
        bounds.present = 1;
        return;
    }
    if (bounds.upper.x < point.x) bounds.upper.x = point.x;
    if (point.x < bounds.lower.x) bounds.lower.x = point.x;
    if (bounds.upper.y < point.y) bounds.upper.y = point.y;
    if (point.y < bounds.lower.y) bounds.lower.y = point.y;
    if (bounds.upper.z < point.z) bounds.upper.z = point.z;
    if (point.z < bounds.lower.z) bounds.lower.z = point.z;
}

Count truncation_bits(long double value) {
    Count low;
    Word high;
    __asm__ volatile("call *%2" : "=&a"(low), "=&d"(high)
                     : "r"(&truncate_ogl_x87_10059614), "t"(value) : "ecx", "cc", "memory", "st");
    return low;
}

using Position = Word (__cdecl*)(float*, float*, float*, float*, float*, float*, float*,
    float*, float*, float*, float*, float, float, Word);

Word place_strip_point(Point& point, float& scratch, float* extra, float station, float lateral, Word token) {
    auto* renderer = static_cast<void* volatile&>(ogl_renderer_interface_10079e64);
    const auto callback = ogl_module_field<Position>(renderer, 8);
    return callback(&point.x, &point.y, &point.z, &scratch,
        extra ? &extra[0] : &scratch, extra ? &extra[1] : &scratch, extra ? &extra[2] : &scratch,
        &scratch, &scratch, &scratch, &scratch, station, lateral, token);
}

long double sqrt_x87(long double value) {
    __asm__ volatile("fsqrt" : "+t"(value));
    return value;
}

double sample_value(const void* source, unsigned field, Count row) {
    return ogl_module_field<const double*>(source, field)[row];
}

// 100378B0 and 10037E00 differ in appearance, coordinates and the scene slot they publish.
template<bool second>
Word build_track_strips(const void* source) {
    if (!source) return 1;
    auto* const appearance = ogl_module_field<void*>(source, 0x10);
    if (!appearance) return 0;
    auto* const reader = acquire_ogl_resource_reader_10005f70(appearance, 1, 0);
    if (!reader) return 0;

    const Count total = ogl_module_field<Count>(source, 0x0c) - 2;
    const Count limit = (std::max)(Count{1}, truncation_bits(100.0L / ogl_module_field<double>(source, 0x14)));
    Count sample = 0;
    Word token = 0;
    Strip* head = nullptr;
    for (Count remaining = total; remaining > 0;) {
        Count steps = (std::min)(limit, remaining);
        remaining -= steps;
        if (remaining < 4) {
            steps += remaining;
            remaining = 0;
        }
        const auto rows = static_cast<Word>(steps) + 1;
        auto* const positions = allocate<Point>(rows * 2);
        auto* const colors = allocate<StripColor>(rows * 2);
        auto* const uv = allocate<StripUv>(rows * 2);
        if (!positions || !colors || !uv) {
            release_strip_reader(reader);
            if (head) delete_strip(head);
            free_if_present(positions);
            free_if_present(colors);
            free_if_present(uv);
            return 0;
        }

        StripBounds bounds{};
        float scratch;
        float projected[2][3];
        float running_v = 0;
        float v_step = 0;
        if constexpr (second) {
            const auto turns = floor_ogl_atlas_value_1005a15a(steps * 0.25 + 0.5);
            v_step = static_cast<float>(((std::max)(turns, 1.0)) / static_cast<float>(steps));
        }
        for (Word row = 0; row != rows; ++row) {
            float v;
            float left;
            float right;
            StripColor color;
            if constexpr (second) {
                const long double green = sample_value(source, 0x20, sample);
                const auto red = 1.0L - green;
                const auto inverse_length = 1.0L / sqrt_x87(red * red + green * green);
                const auto red_component = static_cast<float>(red * inverse_length);
                color = {static_cast<Byte>(truncation_bits(red_component * 255.0L)),
                         static_cast<Byte>(truncation_bits(green * inverse_length * 255.0L)), 0, 255};
                v = running_v;
                running_v += v_step;
                const long double center = sample_value(source, 0x1c, sample);
                left = static_cast<float>(center + ogl_module_field<double>(source, 0x24));
                right = static_cast<float>(center - ogl_module_field<double>(source, 0x2c));
            } else {
                color = {0, 0, 0, static_cast<Byte>(truncation_bits(sample_value(source, 0x28, sample) * 255.0L))};
                v = static_cast<float>(sample_value(source, 0x2c, sample));
                const long double center = sample_value(source, 0x1c, sample);
                left = static_cast<float>(center + sample_value(source, 0x20, sample));
                right = static_cast<float>(center - sample_value(source, 0x24, sample));
            }
            const auto vertex = row * 2;
            colors[vertex] = colors[vertex + 1] = color;
            uv[vertex] = {0, v};
            uv[vertex + 1] = {1, v};
            const auto station = static_cast<float>(static_cast<long double>(ogl_module_field<double>(source, 0x14)) * sample);
            Point first;
            Point last;
            token = place_strip_point(first, scratch, second ? nullptr : projected[0], station, left, token);
            token = place_strip_point(last, scratch, second ? nullptr : projected[1], station, right, token);
            include_point(bounds, first);
            include_point(bounds, last);
            positions[vertex] = first;
            positions[vertex + 1] = last;
            if (++sample >= total) sample = 0;
        }
        --sample;
        auto* strip = allocate<Strip>(1);
        if (!strip) {
            release_strip_reader(reader);
            if (head) delete_strip(head);
            free_if_present(positions);
            free_if_present(colors);
            free_if_present(uv);
            return 0;
        }
        ::new (strip) Strip{second ? strip_table_10066f2c : strip_table_10066f28,
            bounds, rows * 2, positions, colors, uv, head, reader};
        retain_strip_reader(reader);
        head = strip;
    }
    release_strip_reader(reader);
    auto* const scene = ogl_module_field<void*>(ogl_light_registry_1017a910, 0);
    if constexpr (second) {
        ogl_module_store(scene, 0x2bee5, head);
        rebuild_ogl_track_strip_index_10053cb0(scene);
    } else {
        ogl_module_store(scene, 0x2bee1, head);
        rebuild_ogl_track_strip_index_10053990(scene);
    }
    return 1;
}

Word __fastcall compile_ogl_track_first_strips_100378b0(CompiledTrack*, void*, const void* source) {
    return build_track_strips<false>(source);
}

Word __fastcall compile_ogl_track_second_strips_10037e00(CompiledTrack*, void*, const void* source) {
    return build_track_strips<true>(source);
}

bool acquire_readers(void** output, Count& acquired, const void* source, unsigned count, unsigned readers) {
    while (acquired < ogl_module_field<Count>(source, count)) {
        auto* const input = ogl_module_field<void* const*>(source, readers);
        auto* const reader = acquire_ogl_resource_reader_10005f70(input[acquired], 1, 0);
        output[acquired++] = reader;
        if (!reader) return false;
    }
    return true;
}

// Failure uses reverse acquisition order within each bank. Normal destruction uses forward order.
void rollback_track(CompiledTrack* track, Count segments, Count resources) {
    track->segment_count = 0;
    track->resource_count = 0;
    release_reverse(track->segments, segments);
    free_if_present(track->segments);
    track->segments = nullptr;
    release_reverse(track->resources, resources);
    release_reverse(track->details, track->detail_count);
    free_if_present(track->resources);
    track->resources = nullptr;
    free_if_present(track->details);
    track->details = nullptr;
    release_ogl_object_100060a0(track);
}

void* __cdecl compile_ogl_track_10037520(void* source, Word, Word) {
    if (ogl_module_field<Count>(source, 0x10) < 1 || ogl_module_field<Count>(source, 0x14) < 0)
        return nullptr;
    void* const storage = allocate<CompiledTrack>(1);
    if (!storage) return nullptr;
    auto* const track = construct_ogl_track_10037400(storage);
    track->associations = nullptr;
    track->descriptor_word = ogl_module_field<Word>(source, 0x2c);
    if (ogl_module_field<Byte>(source, 0x30)) {
        track->origin.x = static_cast<float>(ogl_module_field<double>(source, 0x31));
        track->origin.y = static_cast<float>(ogl_module_field<double>(source, 0x39));
        track->origin.z = static_cast<float>(ogl_module_field<double>(source, 0x41));
    }

    track->resources = allocate<void*>(ogl_module_field<Word>(source, 0x14), source);
    if (!track->resources) {
        release_ogl_object_100060a0(track);
        return nullptr;
    }
    Count resources = 0;
    Count segments = 0;
    if (acquire_readers(track->resources, resources, source, 0x14, 0x18)) {
        track->segments = allocate<void*>(ogl_module_field<Word>(source, 0x10));
        if (track->segments && acquire_readers(track->segments, segments, source, 0x10, 0x0c)) {
            track->segment_count = ogl_module_field<Count>(source, 0x10);
            track->resource_count = ogl_module_field<Count>(source, 0x14);
            if (associate_ogl_track_10041f80(track, nullptr, source)) {
                Count i = 0;
                for (; i < track->segment_count; ++i) {
                    auto* const segment = track->segments[i];
                    const auto input = ogl_module_field<void* const*>(source, 0x0c);
                    ogl_module_store(segment, 0x10, track->associations + i * 0x4d0);
                    if (compile_ogl_track_mesh_1003c960(segment, nullptr, input[i]) != 1) break;
                }
                if (i == track->segment_count) {
                    stitch_ogl_track_neighbors_100383f0(track);
                    if (compile_ogl_track_detail_list_100377f0(track, nullptr, source) &&
                        compile_ogl_track_first_strips_100378b0(track, nullptr, ogl_module_field<void*>(source, 0x24)) &&
                        compile_ogl_track_second_strips_10037e00(track, nullptr, ogl_module_field<void*>(source, 0x28)))
                        return track;
                }
            }
        }
    }
    rollback_track(track, segments, resources);
    return nullptr;
}
} // namespace

void* __cdecl create_ogl_track_descriptor_10042730(void* source, Word first, Word second) {
    [[clang::musttail]] return compile_ogl_track_10037520(source, first, second);
}

} // namespace nr::graphics
