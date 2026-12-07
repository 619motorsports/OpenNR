#include "../platform/msvc_alias.h"
#include "ogl_compiled_state.h"
#include "ogl_first_context.h"
#include "ogl_framebuffer.h"
#include "ogl_infinite_light.h"
#include "ogl_track_section_builder.h"

#include <new>

namespace nr::graphics {

const char* __cdecl ogl_compiled_name_100428d0();
// Zero-filled memory up to the separate draw scratch at 101726D0.
void* volatile ogl_frame_transient_entries_101706d0[0x2000 / sizeof(void*)];
volatile std::int32_t ogl_frame_transient_count_101706c8;

void* __fastcall delete_ogl_segment_100428e0(void*, void*, std::uint32_t);

namespace {

using Byte = std::uint8_t;
using Count = std::int32_t;
using Word = std::uint32_t;
using Table = const void* const*;

#pragma pack(push, 1)
struct OwnedRows {
    Count count;
    void** items;
};

struct Transient {
    void* allocation;
    Word state;
    Byte reserved[2];
    Byte flag;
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
    Word bounds[7];
    Word used;
    Word capacity;
    Word field_68;
    void* buffer;
    Byte reserved_70[0x10];
    Word field_80;
    Word field_84;
    Byte reserved_88[0x10d];
    Transient transients[2];
    Byte reserved_1ad[0x10];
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

NR_ASSERT_LAYOUT_32((sizeof(Segment) == 0x1bd && offsetof(Segment, raw_rows) == 0x14 &&
    offsetof(Segment, components) == 0x1c && offsetof(Segment, resource_rows) == 0x34 &&
    offsetof(Segment, bounds) == 0x44 && offsetof(Segment, buffer) == 0x6c &&
    offsetof(Segment, field_80) == 0x80 && offsetof(Segment, transients) == 0x195), "");
NR_ASSERT_LAYOUT_32((sizeof(Transient) == 0xc && offsetof(Transient, flag) == 0xa), "");
NR_ASSERT_LAYOUT_32((offsetof(OffsetSection, first) == 0x10 && offsetof(OffsetSection, third) == 0x40 &&
    offsetof(OffsetSection, second) == 0x50 && offsetof(Piece, section) == 0x21), "");
NR_ASSERT_LAYOUT_32((sizeof(StripRow) == 0x53a && offsetof(StripRow, sections) == 0x14 &&
    offsetof(Strip, count) == 0x59 && offsetof(Strip, rows) == 0x5d), "");
NR_ASSERT_LAYOUT_32((offsetof(SegmentSource, piece_count) == 0x46 && offsetof(SegmentSource, strip_count) == 0x4a &&
    offsetof(SegmentSource, pieces) == 0x52 && offsetof(SegmentSource, strips) == 0x56), "");

void __fastcall retain_segment_secondary_10043080(void* view) {
    add_reference_ogl_archive_10023040(static_cast<Byte*>(view) - 4);
}

bool __fastcall release_segment_secondary_10043090(void* view) {
    return release_ogl_archive_10023050(static_cast<Byte*>(view) - 4);
}

const void* const segment_tables_10066f30[6][2] = {
    {reinterpret_cast<const void*>(&retain_segment_secondary_10043080),
     reinterpret_cast<const void*>(&release_segment_secondary_10043090)},
    {reinterpret_cast<const void*>(&add_reference_ogl_archive_10023040),
     reinterpret_cast<const void*>(&release_ogl_archive_10023050)},
    {reinterpret_cast<const void*>(&ogl_compiled_name_100428d0),
     reinterpret_cast<const void*>(&delete_ogl_segment_100428e0)},
    {reinterpret_cast<const void*>(&ogl_purecall_1005954c),
     reinterpret_cast<const void*>(&ogl_purecall_1005954c)},
    {reinterpret_cast<const void*>(&add_reference_ogl_archive_10023040),
     reinterpret_cast<const void*>(&release_ogl_archive_10023050)},
    {reinterpret_cast<const void*>(&ogl_purecall_1005954c),
     reinterpret_cast<const void*>(&delete_ogl_reference_base_10010240)},
};
NR_ASSERT_LAYOUT_32((sizeof(segment_tables_10066f30) == 0x30), "");

void publish_tables(volatile Segment& segment) {
    segment.primary = segment_tables_10066f30[2];
    segment.archive = segment_tables_10066f30[1];
    segment.secondary = segment_tables_10066f30[0];
}

void __fastcall clear_segment_resource_row_1003c670(void* row) {
    release_ogl_object_100060a0(ogl_frame_field<void*>(row, 0));
    auto* second = ogl_frame_field<void*>(row, 4);
    ogl_frame_field<void*>(row, 0) = nullptr;
    release_ogl_object_100060a0(second);
    for (unsigned offset = 4; offset != 0x18; offset += 4)
        ogl_frame_field<Word>(row, offset) = 0;
}

template<void (__fastcall* clear)(void*) = nullptr>
void free_rows(volatile OwnedRows& rows, Count count) {
    for (Count index = 0; index < count; ++index, count = rows.count) {
        if (auto* item = static_cast<void* volatile*>(rows.items)[index]) {
            if constexpr (clear != nullptr) clear(item);
            ogl_mem_free_10057d08(item);
        }
    }
    if (auto* items = rows.items) ogl_mem_free_10057d08(items);
    rows.items = nullptr;
}

template<bool read_count_when_empty = false>
void unregister_transient(Transient& transient) {
    auto& allocation = static_cast<volatile Transient&>(transient).allocation;
    if (auto* buffer = allocation) {
        ogl_mem_free_10057d08(buffer);
        auto count = ogl_frame_transient_count_101706c8;
        allocation = nullptr;
        if (count <= 0) return;
        for (Count index = 0; index < count; ++index) {
            if (ogl_frame_transient_entries_101706d0[index] == &transient)
                ogl_frame_transient_entries_101706d0[index] = ogl_frame_transient_entries_101706d0[--count];
        }
        ogl_frame_transient_count_101706c8 = count;
    } else if constexpr (read_count_when_empty) {
        (void)ogl_frame_transient_count_101706c8;
    }
}

constexpr int upper_offset = 2;  // 100670B0
constexpr int lower_offset = -2; // 10065730

void normalize_offsets(double* offsets) {
    const auto whole = static_cast<std::int32_t>(static_cast<std::uint32_t>(static_cast<std::int64_t>(offsets[0])));
    // FTOL returns 64 bits. Stock reloads only EAX as a signed 32-bit integer.
    if (whole <= upper_offset && whole >= lower_offset) return;
    auto* const values = static_cast<volatile double*>(offsets);
    for (unsigned i = 4; i-- != 0;)
        values[i] = static_cast<double>(static_cast<long double>(values[i]) - whole);
}

} // namespace

__declspec(noinline) void __fastcall normalize_ogl_segment_1003c6a0(void*, void*, const void* input) {
    if (!input) return;
    const auto* section = static_cast<const volatile OffsetSection*>(input);
    const auto normalize_pair = [](double* const volatile* pair) {
        if (auto* first = pair[0]) {
            normalize_offsets(first);
            normalize_offsets(pair[1]);
        }
    };
    normalize_pair(section->first);
    normalize_pair(section->second);
    normalize_pair(section->third);
}

__declspec(noinline) void* __fastcall construct_ogl_segment_10038450(void* storage) {
    auto& object = *::new (storage) Segment;
    volatile auto& segment = object;
    segment.references = 1;
    segment.archive = ogl_pool_table_1006597c;
    segment.primary = segment_tables_10066f30[5];
    segment.archive = segment_tables_10066f30[4];
    segment.secondary = segment_tables_10066f30[3];
    segment.field_10 = 0;
    auto clear = [](volatile OwnedRows& rows) { rows.count = 0; rows.items = nullptr; };
    clear(segment.raw_rows);
    for (auto& rows : segment.components) clear(rows);
    for (auto& rows : segment.resource_rows) clear(rows);
    for (unsigned i = 0; i != 6; ++i) segment.bounds[i] = 0;
    reinterpret_cast<volatile Byte*>(&segment.bounds[6])[0] = 0;
    segment.used = 0;
    segment.capacity = 4;
    segment.field_68 = 4;
    if (!ogl_mem_allocate_10057d0e(&object.buffer, 0x10)) segment.buffer = nullptr;
    segment.field_80 = 1;
    segment.field_84 = ~Word{0};
    for (auto& transient : segment.transients) {
        transient.allocation = nullptr;
        transient.state = 0;
        transient.flag = 0;
    }
    publish_tables(segment);
    for (auto& word : segment.bounds) word = 0;
    return storage;
}

void __fastcall destroy_ogl_segment_10038540(void* storage) {
    auto& object = *static_cast<Segment*>(storage);
    volatile auto& segment = object;
    auto first_count = segment.components[0].count;
    publish_tables(segment);
    free_rows<clear_ogl_track_component_1003e1d0>(segment.components[0], first_count);
    free_rows<clear_ogl_track_component_1003e1d0>(segment.components[1], segment.components[1].count);
    free_rows<clear_ogl_track_component_1003e1d0>(segment.components[2], segment.components[2].count);
    free_rows<clear_segment_resource_row_1003c670>(segment.resource_rows[0], segment.resource_rows[0].count);
    free_rows<clear_segment_resource_row_1003c670>(segment.resource_rows[1], segment.resource_rows[1].count);
    free_rows(segment.raw_rows, segment.raw_rows.count);
    unregister_transient<true>(object.transients[1]);
    unregister_transient(object.transients[0]);
    if (auto* buffer = segment.buffer) {
        ogl_mem_free_10057d08(buffer);
        segment.buffer = nullptr;
        segment.used = 0;
        segment.capacity = 0;
    }
    segment.primary = ogl_pool_table_100658bc;
}

void* __fastcall delete_ogl_segment_100428e0(void* segment, void*, Word flags) {
    destroy_ogl_segment_10038540(segment);
    if ((flags & 1) && segment) ogl_mem_free_10057d08(segment);
    return segment;
}

__declspec(noinline) Word __fastcall parse_ogl_segment_1003c8a0(void* segment, void*, const void* descriptor) {
    const auto* source = static_cast<const volatile SegmentSource*>(descriptor);
    auto* strips = source->strips;
    auto count = source->piece_count;
    auto* pieces = source->pieces;
    for (Count i = 0; i < count; ++i, count = source->piece_count)
        normalize_ogl_segment_1003c6a0(segment, nullptr, pieces[i]->section);
    for (Count i = 0; i < source->strip_count; ++i) {
        const volatile auto* strip = strips[i];
        for (Count row = 0; row < strip->count; ++row) {
            for (unsigned slot = 0; slot != 5; ++slot)
                normalize_ogl_segment_1003c6a0(segment, nullptr,
                    static_cast<volatile StripRow*>(strip->rows)[row].sections[slot]);
        }
    }
    return 1;
}

namespace {
__declspec(noinline) void* __cdecl compile_ogl_segment_1003d890(void* source, Word seed, Word) {
    void* storage = reinterpret_cast<void*>(seed);
    if (!ogl_mem_allocate_10057d0e(&storage, 0x1bd) || !storage) return nullptr;
    auto* segment = static_cast<Segment*>(construct_ogl_segment_10038450(storage));
    if (!segment) return nullptr;
    if (parse_ogl_segment_1003c8a0(segment, nullptr, source) == 1) return segment;
    auto* archive = reinterpret_cast<Byte*>(segment) + offsetof(Segment, archive);
    using Release = bool (__thiscall*)(void*);
    reinterpret_cast<Release>(const_cast<void*>(segment->archive[1]))(archive);
    return nullptr;
}
} // namespace

void* __cdecl create_ogl_segment_descriptor_10042750(void* source, Word seed, Word third) {
    // The adapter leaves all stack words in place. It also loads the second into ECX.
    [[clang::musttail]] return compile_ogl_segment_1003d890(source, seed, third);
}

} // namespace nr::graphics
