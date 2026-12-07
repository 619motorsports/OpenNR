#include "../platform/msvc_alias.h"
#include "core/x87_integer.h"
#include "dxg_descriptor_registry.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {

extern const void* const dxg_compiled_root_table_10097670[2];
extern const void* const dxg_abstract_archive_table_10097730[2];
extern std::uint8_t* volatile dxg_view_cache_slots_100ba320[2048];
extern volatile std::int32_t dxg_view_cache_count_100bc320;

void __cdecl pure_call_10085c1c();
void* __fastcall delete_compiled_base_100335f0(void*, void*, std::uint32_t);
void __fastcall retain_node_archive_1004a690(std::uint8_t*);
std::uint8_t __fastcall release_node_archive_1004a6a0(std::uint8_t*);
std::uint8_t __cdecl release_node_100073d0(void*);

namespace {

using Byte = std::uint8_t;
using Count = std::int32_t;
using Word = std::uint32_t;
using Table = const void* const*;
using ReferenceRelease = Byte (__thiscall*)(void*);

#pragma pack(push, 1)
struct OwnedRows {
    Count count;
    void** items;
};

// The scene's shared view cache operates on these records in place.
struct ViewCache {
    void* allocation;
    Byte reserved_04[0x10];
    std::uint16_t generation;
    Byte used;
    Byte padding;
};

struct Segment {
    Table primary;
    Word references;
    Table archive;
    Table secondary;
    Word field_10;
    OwnedRows raw_rows;
    OwnedRows components[3];
    OwnedRows resource_rows[2];
    Word bounds[6];
    Byte bounds_valid;
    Byte reserved_5d[3];
    Word used;
    Word capacity;
    Word growth;
    void* buffer;
    Byte reserved_70[0x10];
    Word field_80;
    Byte reserved_84[0x10d];
    ViewCache view_cache[2];
    Byte reserved_1c1[0x10];
};

struct ComponentBuffers {
    Word field_00;
    void* first;
    void* second;
    Byte reserved_0c[8];
    void* layers[9];
};

struct ComponentRow {
    void* material;
    Word field_04;
    Word field_08;
    Byte reserved_0c[0x24];
    ComponentBuffers* buffers[2];
};

struct ResourceRow {
    void* first;
    void* second;
    Word fields[4];
};

struct OffsetSection {
    Byte reserved_00[0x10];
    double* first[2];
    Byte reserved_18[0x28];
    double* third[2];
    Byte reserved_48[8];
    double* second[2];
};

struct Piece {
    Byte reserved_00[0x21];
    OffsetSection* section;
};

struct StripRow {
    Byte reserved_00[0x14];
    OffsetSection* sections[5];
    Byte reserved_28[0x512];
};

struct Strip {
    Byte reserved_00[0x59];
    Count count;
    StripRow* rows;
};

struct SegmentSource {
    Byte reserved_00[0x46];
    Count piece_count;
    Count strip_count;
    Byte reserved_4e[4];
    Piece* const* pieces;
    Strip* const* strips;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(Segment) == 0x1d1 && offsetof(Segment, archive) == 8 &&
    offsetof(Segment, secondary) == 0xc && offsetof(Segment, raw_rows) == 0x14 &&
    offsetof(Segment, components) == 0x1c && offsetof(Segment, resource_rows) == 0x34 &&
    offsetof(Segment, bounds_valid) == 0x5c && offsetof(Segment, buffer) == 0x6c &&
    offsetof(Segment, field_80) == 0x80 && offsetof(Segment, view_cache) == 0x191), "");
NR_ASSERT_LAYOUT_32((sizeof(ViewCache) == 0x18 && offsetof(ViewCache, generation) == 0x14 &&
    offsetof(ViewCache, used) == 0x16), "");
NR_ASSERT_LAYOUT_32((offsetof(ComponentRow, buffers) == 0x30 && offsetof(ComponentBuffers, layers) == 0x14 &&
    sizeof(ResourceRow) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(OffsetSection, first) == 0x10 && offsetof(OffsetSection, third) == 0x40 &&
    offsetof(OffsetSection, second) == 0x50 && offsetof(Piece, section) == 0x21), "");
NR_ASSERT_LAYOUT_32((sizeof(StripRow) == 0x53a && offsetof(StripRow, sections) == 0x14 &&
    offsetof(Strip, count) == 0x59 && offsetof(Strip, rows) == 0x5d), "");
NR_ASSERT_LAYOUT_32((offsetof(SegmentSource, piece_count) == 0x46 && offsetof(SegmentSource, strip_count) == 0x4a &&
    offsetof(SegmentSource, pieces) == 0x52 && offsetof(SegmentSource, strips) == 0x56), "");

char compiled_segment_name_100ab118[] = "CompiledSegment";
const char* __cdecl segment_name_1004a4d0() { return compiled_segment_name_100ab118; }
void* __fastcall delete_segment_1004a4e0(Segment*, void*, Word);

void __fastcall retain_secondary_1004aa70(Byte* secondary) {
    retain_node_archive_1004a690(secondary - 4);
}

Byte __fastcall release_secondary_1004aa80(Byte* secondary) {
    return release_node_archive_1004a6a0(secondary - 4);
}

struct SegmentTables {
    const void* secondary[2];
    const void* archive[2];
    const void* primary[2];
    const void* base_secondary[2];
    const void* base_archive[2];
    const void* base_primary[2];
};

// Six two-slot tables in the order stored in the original image.
#define DXG_SLOT(method) reinterpret_cast<const void*>(method)
const SegmentTables segment_tables_1009a934{
    {DXG_SLOT(retain_secondary_1004aa70), DXG_SLOT(release_secondary_1004aa80)},
    {DXG_SLOT(retain_node_archive_1004a690), DXG_SLOT(release_node_archive_1004a6a0)},
    {DXG_SLOT(segment_name_1004a4d0), DXG_SLOT(delete_segment_1004a4e0)},
    {DXG_SLOT(pure_call_10085c1c), DXG_SLOT(pure_call_10085c1c)},
    {DXG_SLOT(retain_node_archive_1004a690), DXG_SLOT(release_node_archive_1004a6a0)},
    {DXG_SLOT(pure_call_10085c1c), DXG_SLOT(delete_compiled_base_100335f0)},
};
#undef DXG_SLOT
NR_ASSERT_LAYOUT_32((sizeof(SegmentTables) == 0x30), "");

void publish_tables(volatile Segment& segment) {
    segment.primary = segment_tables_1009a934.primary;
    segment.archive = segment_tables_1009a934.archive;
    segment.secondary = segment_tables_1009a934.secondary;
}

// 10040700. Only the observed fields are initialized, even if scratch allocation fails.
Segment* construct_segment_10040700(void* storage) {
    auto* const object = ::new (storage) Segment;
    volatile auto& segment = *object;
    segment.references = 1;
    segment.archive = dxg_abstract_archive_table_10097730;
    segment.primary = segment_tables_1009a934.base_primary;
    segment.archive = segment_tables_1009a934.base_archive;
    segment.secondary = segment_tables_1009a934.base_secondary;
    segment.field_10 = 0;
    const auto clear_rows = [](volatile OwnedRows& rows) { rows.count = 0; rows.items = nullptr; };
    clear_rows(segment.raw_rows);
    for (auto& rows : segment.components) clear_rows(rows);
    for (auto& rows : segment.resource_rows) clear_rows(rows);
    for (auto& coordinate : segment.bounds) coordinate = 0;
    segment.bounds_valid = 0;
    segment.used = 0;
    segment.capacity = 4;
    segment.growth = 4;
    if (!::_memAlloc(&object->buffer, 0x10)) segment.buffer = nullptr;
    segment.field_80 = 1;
    for (auto& view : segment.view_cache) {
        view.allocation = nullptr;
        view.generation = 0;
        view.used = 0;
    }
    publish_tables(segment);
    return object;
}

void free_present(void* allocation) {
    if (allocation) ::_memFree(allocation);
}

} // namespace

// 10045C70. The first sample's last reciprocal rounds and is reused for the next point.
void* __fastcall construct_dxg_track_component_10045c70(
        void* storage, void*, void* material, void* first_sample, void* second_sample) {
    auto* const row = static_cast<Byte*>(storage);
    auto* const bounds = row + 0x38;
    const auto put = [row](unsigned offset, auto value) { std::memcpy(row + offset, &value, sizeof value); };
    put(0, material);
    put(4, second_sample);
    put(8, first_sample);
    row[0xe] = 1;
    put(0x10, Word{0});
    put(0x1c, Word{0});
    put(0x20, Word{0});
    std::memset(bounds, 0, 0x19);
    put(0x30, Word{0});
    put(0x34, Word{0});
    float saved_reciprocal;
    for (unsigned sample = 0; sample != 2; ++sample) {
        auto* point = static_cast<const Byte*>(sample == 0 ? first_sample : second_sample) + 0x178;
        for (unsigned i = 0; i != 4; ++i, point += 16) {
            float coordinates[4];
            std::memcpy(coordinates, point, sizeof coordinates);
            long double reciprocal;
            if (sample == 1 && i == 0) {
                reciprocal = saved_reciprocal;
            } else {
                reciprocal = 1.L / coordinates[3];
                if (sample == 0 && i == 3) {
                    saved_reciprocal = static_cast<float>(reciprocal);
                    reciprocal = saved_reciprocal;
                }
            }
            float position[3];
            for (unsigned axis = 0; axis != 3; ++axis)
                position[axis] = static_cast<float>(coordinates[axis] * reciprocal);
            include_dxg_vertex_bound_10026a40(bounds, position);
        }
    }
    return storage;
}

// 10045EA0. The component owns its material reference and both nested buffer sets.
void __fastcall clear_component_10045ea0(void* row) {
    auto& component = *static_cast<volatile ComponentRow*>(row);
    release_node_100073d0(component.material);
    component.material = nullptr;
    component.field_08 = 0;
    component.field_04 = 0;
    for (auto& buffers_slot : component.buffers) {
        if (auto* const storage = buffers_slot) {
            auto& buffers = *static_cast<volatile ComponentBuffers*>(storage);
            free_present(buffers.first);
            free_present(buffers.second);
            for (auto& layer : buffers.layers) {
                free_present(layer);
                layer = nullptr;
            }
            buffers.field_00 = 0;
            buffers.first = nullptr;
            buffers.second = nullptr;
            ::_memFree(storage);
        }
        buffers_slot = nullptr;
    }
}

// 10044680. The second reference is read after releasing the first one.
void __fastcall clear_resource_row_10044680(void* row) {
    auto& resource = *static_cast<volatile ResourceRow*>(row);
    release_node_100073d0(resource.first);
    auto* const second = resource.second;
    resource.first = nullptr;
    release_node_100073d0(second);
    resource.second = nullptr;
    for (auto& field : resource.fields) field = 0;
}

namespace {

template<void (__fastcall* Clear)(void*) = nullptr>
void free_rows(volatile OwnedRows& rows, Count count) {
    for (Count index = 0; index < count; ++index, count = rows.count) {
        if (auto* const item = static_cast<void* volatile*>(rows.items)[index]) {
            if constexpr (Clear != nullptr) Clear(item);
            ::_memFree(item);
        }
    }
    free_present(rows.items);
    rows.items = nullptr;
}

template<bool ReadCountWhenEmpty = false>
void unregister_view_cache(volatile ViewCache& view) {
    if (auto* const buffer = view.allocation) {
        ::_memFree(buffer);
        auto count = dxg_view_cache_count_100bc320;
        view.allocation = nullptr;
        if (count <= 0) return;
        auto* const row = reinterpret_cast<Byte*>(const_cast<ViewCache*>(&view));
        for (Count index = 0; index < count; ++index) {
            if (dxg_view_cache_slots_100ba320[index] == row)
                dxg_view_cache_slots_100ba320[index] = dxg_view_cache_slots_100ba320[--count];
        }
        dxg_view_cache_count_100bc320 = count;
    } else if constexpr (ReadCountWhenEmpty) {
        (void)dxg_view_cache_count_100bc320;
    }
}

// 100407E0. Publish the derived tables during cleanup, then restore the compiled root base.
void destroy_segment_100407e0(volatile Segment& segment) {
    const auto first_count = segment.components[0].count;
    publish_tables(segment);
    free_rows<clear_component_10045ea0>(segment.components[0], first_count);
    free_rows<clear_component_10045ea0>(segment.components[1], segment.components[1].count);
    free_rows<clear_component_10045ea0>(segment.components[2], segment.components[2].count);
    for (auto& rows : segment.resource_rows) free_rows<clear_resource_row_10044680>(rows, rows.count);
    free_rows(segment.raw_rows, segment.raw_rows.count);
    unregister_view_cache<true>(segment.view_cache[1]);
    unregister_view_cache(segment.view_cache[0]);
    if (auto* const buffer = segment.buffer) {
        ::_memFree(buffer);
        segment.buffer = nullptr;
        segment.used = 0;
        segment.capacity = 0;
    }
    segment.primary = dxg_compiled_root_table_10097670;
}

void* __fastcall delete_segment_1004a4e0(Segment* segment, void*, Word flags) {
    destroy_segment_100407e0(*segment);
    if ((flags & 1u) && segment) ::_memFree(segment);
    return segment;
}

void normalize_offsets(volatile double* offsets) {
    // 10085CE4 truncates to 64 bits. The caller reloads only the low signed word.
    const auto whole = static_cast<Count>(nr2003::core::binding_truncate_integer(offsets[0]));
    if (whole >= -2 && whole <= 2) return; // Constants at 10097620 and 1009AAB8.
    for (unsigned index = 4; index-- != 0;)
        offsets[index] = static_cast<double>(static_cast<long double>(offsets[index]) - whole);
}

// 100446B0. The first pointer gates both vectors in each pair.
void normalize_section_100446b0(const volatile OffsetSection* section) {
    if (!section) return;
    const auto normalize_pair = [](double* const volatile* pair) {
        if (auto* const first = pair[0]) {
            normalize_offsets(first);
            normalize_offsets(pair[1]);
        }
    };
    normalize_pair(section->first);
    normalize_pair(section->second);
    normalize_pair(section->third);
}

// 100448B0 only changes source offsets. It does not add any compiled rows.
Word parse_segment_100448b0(const volatile SegmentSource& source) {
    auto* const strips = source.strips;
    auto count = source.piece_count;
    auto* const pieces = source.pieces;
    for (Count index = 0; index < count; ++index, count = source.piece_count)
        normalize_section_100446b0(pieces[index]->section);
    for (Count index = 0; index < source.strip_count; ++index) {
        const volatile auto* const strip = strips[index];
        for (Count row = 0; row < strip->count; ++row) {
            for (unsigned slot = 0; slot != 5; ++slot)
                normalize_section_100446b0(static_cast<volatile StripRow*>(strip->rows)[row].sections[slot]);
        }
    }
    return 1;
}

} // namespace

// The 1004A350 thunk loads the first context word into ECX before 10045660 saves it into the allocation slot.
void* __cdecl build_dxg_descriptor_10045660(void* source, Word first, Word) {
    auto* storage = reinterpret_cast<void*>(first);
    if (!::_memAlloc(&storage, sizeof(Segment)) || !storage) return nullptr;
    auto* const segment = construct_segment_10040700(storage);
    if (!segment) return nullptr;
    if (parse_segment_100448b0(*static_cast<const volatile SegmentSource*>(source)) == 1) return segment;
    reinterpret_cast<ReferenceRelease>(const_cast<void*>(segment->archive[1]))(&segment->archive);
    return nullptr;
}

} // namespace nr::graphics
