#include "../platform/msvc_alias.h"
#include "ogl_compiled_state.h"
#include "ogl_crt_input.h"
#include "ogl_crt_error.h"
#include "ogl_renderer_module.h"
#include "ogl_named_resource.h"
#include "ogl_point_light.h"
#include "ogl_pow.h"
#include "ogl_resource_constructor.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_resource_partition_rebuild.h"
#include "ogl_scene_lighting.h"
#include "core/x87_trig.h"
#include "runtime/rts.h"

#include <cfloat>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

namespace nr::graphics {

void* __fastcall construct_ogl_resource_instance_1001ddf0(void*);
void* __fastcall construct_ogl_resource_transform_10022a20(void*);
long double __cdecl ogl_remainder_1005a23a(long double, long double);

namespace {

using Word = std::uint32_t;
using Byte = std::uint8_t;

struct InstanceScalar {
    void* target;
    Word period;
    Word rate;
};
NR_ASSERT_LAYOUT_32((sizeof(InstanceScalar) == 0x0c), "");

template<class Method>
Method method_at(void* object, unsigned slot) {
    return ogl_frame_field<Method>(ogl_frame_field<void*>(object, 0), slot);
}

template<unsigned HeadOffset>
void prepend_instance(void* scene, void* instance) {
    if (!instance) return;
    void* node = instance;
    if (!ogl_mem_allocate_10057d0e(&node, 8) || !node) return;
    const auto head = ogl_frame_field<void*>(scene, HeadOffset);
    ogl_frame_field<void*>(node, 0) = instance;
    ogl_frame_field<void*>(node, 4) = head;
    ogl_frame_field<void*>(scene, HeadOffset) = node;
}

void copy_light_words(void* light, void* source, unsigned offset) {
    const auto x = ogl_frame_field<Word>(source, offset);
    ogl_frame_field<Word>(light, offset) = x;
    const auto y = ogl_frame_field<Word>(source, offset + 4);
    const auto z = ogl_frame_field<Word>(source, offset + 8);
    ogl_frame_field<Word>(light, offset + 4) = y;
    ogl_frame_field<Word>(light, offset + 8) = z;
}

// 1001E124..1001E1BB. This copies the five final words, not the source bounds or flags.
void initialize_reference_light(void* light, void* source) {
    const auto x = ogl_frame_field<Word>(source, 0x48);
    const auto y = ogl_frame_field<Word>(source, 0x4c);
    const auto z = ogl_frame_field<Word>(source, 0x50);
    ogl_frame_field<const void*>(light, 0) = ogl_named_resource_table_10065550;
    ogl_frame_field<Word>(light, 8) = 1;
    ogl_frame_field<const void*>(light, 0x0c) = ogl_pool_table_1006597c;
    for (unsigned offset = 0x10; offset <= 0x28; offset += 4)
        ogl_frame_field<Word>(light, offset) = 0;
    ogl_frame_field<Byte>(light, 0x2c) = 0;
    ogl_frame_field<const void*>(light, 4) = ogl_light_reference_base_table_10065938;
    ogl_frame_field<const void*>(light, 0x0c) = ogl_light_archive_base_table_1006592c;
    ogl_frame_field<Word>(light, 0x48) = x;
    const auto next = ogl_frame_field<Word>(source, 0x54);
    ogl_frame_field<Word>(light, 0x4c) = y;
    const auto last = ogl_frame_field<Word>(source, 0x58);
    ogl_frame_field<Word>(light, 0x50) = z;
    ogl_frame_field<Word>(light, 0x54) = next;
    ogl_frame_field<Word>(light, 0x58) = last;
    const auto first = ogl_frame_field<Word>(source, 0x30);
    ogl_frame_field<const void*>(light, 0) = ogl_point_light_table_10065914;
    ogl_frame_field<Word>(light, 0x30) = first;
    const auto second = ogl_frame_field<Word>(source, 0x34);
    ogl_frame_field<const void*>(light, 4) = ogl_point_light_reference_table_100658d0;
    ogl_frame_field<const void*>(light, 0x0c) = ogl_point_light_archive_table_100658c4;
    const auto third = ogl_frame_field<Word>(source, 0x38);
    ogl_frame_field<Word>(light, 0x34) = second;
    ogl_frame_field<Word>(light, 0x38) = third;
    copy_light_words(light, source, 0x3c);
}

// 1001E1F5..1001E218. Use the x87 control word for all three native rounding stores.
void translate_reference_light(Word* output, const Word* rotated, const void* translation) {
    const auto* shifted = static_cast<const volatile float*>(translation);
    const auto* axis = reinterpret_cast<const volatile float*>(rotated);
    const auto x = static_cast<long double>(axis[0]) + shifted[0];
    const auto y = static_cast<long double>(axis[1]) + shifted[1];
    const auto z = static_cast<long double>(axis[2]) + shifted[2];
    ogl_frame_field<float>(output, 0) = static_cast<float>(x);
    ogl_frame_field<float>(output, 4) = static_cast<float>(y);
    ogl_frame_field<float>(output, 8) = static_cast<float>(z);
}

} // namespace

// 1001E2A0. The timer and count remain published even if storage allocation fails.
std::uintptr_t __fastcall allocate_ogl_instance_scalars_1001e2a0(
    void* instance, void*, std::int32_t count, const double* timer) {
    if (count <= 0) {
        ogl_frame_field<const double*>(instance, 0x44) = nullptr;
        ogl_frame_field<InstanceScalar*>(instance, 0x3c) = nullptr;
        ogl_frame_field<std::int32_t>(instance, 0x40) = 0;
        return static_cast<Word>(count);
    }
    ogl_frame_field<std::int32_t>(instance, 0x40) = count;
    ogl_frame_field<const double*>(instance, 0x44) = timer;
    void* storage = reinterpret_cast<void*>(static_cast<Word>(count));
    if (!ogl_mem_allocate_10057d0e(&storage, static_cast<Word>(count) * sizeof(InstanceScalar))) storage = nullptr;
    ogl_frame_field<void*>(instance, 0x3c) = storage;
    return reinterpret_cast<std::uintptr_t>(storage);
}

// 1001E2F0. The target is borrowed and no row is touched on a rejected index.
void __fastcall set_ogl_instance_scalar_1001e2f0(
    void* instance, void*, std::int32_t index, void* target, Word period, Word rate) {
    auto* rows = ogl_frame_field<InstanceScalar*>(instance, 0x3c);
    if (!rows) return;
    if (index < 0 || index >= ogl_frame_field<std::int32_t>(instance, 0x40)) return;
    auto& row = static_cast<volatile InstanceScalar*>(rows)[index];
    row.target = target;
    row.period = period;
    row.rate = rate;
}

// 1001E460.
void __fastcall replace_ogl_instance_auxiliary_1001e460(void* instance, void*, void* replacement) {
    if (auto* old = ogl_frame_field<void*>(instance, 0x38)) {
        using Release = void (__thiscall*)(void*);
        method_at<Release>(old, 4)(old);
    }
    ogl_frame_field<void*>(instance, 0x38) = replacement;
}

// 10054CA0 and 10054E90: scene-owned list records, not extra instance references.
void __fastcall track_ogl_instance_auxiliary_10054ca0(void* scene, void*, void* instance) {
    prepend_instance<0x2c04a>(scene, instance);
}

void __fastcall track_ogl_instance_scalars_10054e90(void* scene, void*, void* instance) {
    prepend_instance<0x2c056>(scene, instance);
}

// 10055010. Unlike the instance pointer, the looked-up target may be null.
void __fastcall track_ogl_instance_wind_10055010(void* scene, void*, void* instance, void* target) {
    if (!instance) return;
    void* node = instance;
    if (!ogl_mem_allocate_10057d0e(&node, 0x0c) || !node) return;
    const auto head = ogl_frame_field<void*>(scene, 0x2c06a);
    ogl_frame_field<void*>(node, 0) = instance;
    ogl_frame_field<void*>(node, 4) = target;
    ogl_frame_field<void*>(node, 8) = head;
    ogl_frame_field<void*>(scene, 0x2c06a) = node;
}

// 10055060. The dispatcher, not this append method, checks for an empty name.
void __fastcall track_ogl_instance_name_10055060(void* scene, void*, void* instance, const char* name) {
    void* record = scene;
    if (!ogl_mem_allocate_10057d0e(&record, 0x28) || !record) return;
    ogl_frame_field<void*>(record, 0) = instance;
    ogl_strncpy_10059c00(static_cast<char*>(record) + 4, name, 0x20);
    const auto head = ogl_frame_field<void*>(scene, 0x2c07b);
    ogl_frame_field<Byte>(record, 0x23) = 0;
    ogl_frame_field<void*>(record, 0x24) = head;
    ogl_frame_field<void*>(scene, 0x2c07b) = record;
}

// 10054470. The scene takes the caller's reference only when it inserts the pointer.
Word __fastcall accept_ogl_tso_reference_light_10054470(void* scene, void*, void* light) {
    constexpr unsigned count_offset = 0x2bf29;
    constexpr unsigned capacity_offset = 0x2bf2d;
    constexpr unsigned growth_offset = 0x2bf31;
    constexpr unsigned storage_offset = 0x2bf35;
    const auto capacity = ogl_frame_field<Word>(scene, capacity_offset);
    const auto count_at_entry = ogl_frame_field<Word>(scene, count_offset);
    bool append = true;
    if (static_cast<std::int32_t>(count_at_entry) >= static_cast<std::int32_t>(capacity)) {
        void* storage = nullptr;
        const auto growth = ogl_frame_field<Word>(scene, growth_offset);
        append = ogl_mem_allocate_10057d0e(&storage, (capacity + growth) * sizeof(void*)) != 0;
        if (append) {
            const auto current_growth = ogl_frame_field<Word>(scene, growth_offset);
            const auto current_capacity = ogl_frame_field<Word>(scene, capacity_offset);
            ogl_frame_field<Word>(scene, capacity_offset) = current_capacity + current_growth;
            const auto count = ogl_frame_field<std::int32_t>(scene, count_offset);
            for (std::int32_t i = 0; i < count; ++i) {
                const auto destination = reinterpret_cast<std::uintptr_t>(storage) + sizeof(void*) * i;
                if (destination) {
                    auto* original = ogl_frame_field<void*>(scene, storage_offset);
                    ogl_frame_field<void*>(reinterpret_cast<void*>(destination), 0) =
                        ogl_frame_field<void*>(original, sizeof(void*) * i);
                }
            }
            if (auto* original = ogl_frame_field<void*>(scene, storage_offset)) ogl_mem_free_10057d08(original);
            ogl_frame_field<void*>(scene, storage_offset) = storage;
        }
    }
    const auto count = ogl_frame_field<Word>(scene, count_offset);
    const auto base = ogl_frame_field<std::uintptr_t>(scene, storage_offset);
    const auto inserted = base + count * sizeof(void*);
    if (append) {
        if (inserted) ogl_frame_field<void*>(reinterpret_cast<void*>(inserted), 0) = light;
        ogl_frame_field<Word>(scene, count_offset) = count + 1;
    }
    const auto fresh_count = ogl_frame_field<Word>(scene, count_offset);
    const auto fresh_base = ogl_frame_field<std::uintptr_t>(scene, storage_offset);
    if (inserted == fresh_base + fresh_count * sizeof(void*)) return 0;
    ogl_frame_field<Byte>(scene, 0x2bf49) = 0;
    return 1;
}

// Bounded factory block 1001E0C5..1001E25E, not a standalone native entry.
// Continue past failed allocations; dispatch successful copies without inspecting the sink result.
bool copy_ogl_tso_reference_lights_1001e0c5(void* source, void* transform) {
    if (!ogl_frame_field<void*>(ogl_light_registry_1017a910, 0)) return true;
    auto* bundle = ogl_frame_field<void*>(source, 0x2c);
    if (!bundle) return true;
    auto cursor = reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(bundle, 0x2c));
    const auto end = cursor + sizeof(void*) * ogl_frame_field<Word>(bundle, 0x20);
    auto* const matrix = static_cast<Byte*>(transform) + 0x60;
    auto* const translation = static_cast<Byte*>(transform) + 0x44;
    bool complete = true;
    void* light = transform;
    while (cursor != end) {
        auto* original = ogl_frame_field<void*>(reinterpret_cast<void*>(cursor), 0);
        cursor += sizeof(void*);
        if (!ogl_mem_allocate_10057d0e(&light, 0x5c) || !light) {
            complete = false;
            continue;
        }
        initialize_reference_light(light, original);
        using Getter = void* (__thiscall*)(void*, void*);
        using Setter = void (__thiscall*)(void*, Word, Word, Word);
        using Register = Word (__thiscall*)(void*, void*);
        Word position[3];
        Word rotated[3];
        method_at<Getter>(light, 0x14)(light, position);
        transform_ogl_vector_10058100(rotated, matrix, position);
        translate_reference_light(position, rotated, translation);
        method_at<Setter>(light, 8)(light, position[0], position[1], position[2]);
        auto* scene = ogl_frame_field<void*>(ogl_light_registry_1017a910, 0);
        method_at<Register>(scene, 0xe4)(scene, light);
    }
    return complete;
}

namespace {

struct AuxiliaryKey {
    float coordinate[3];
    float pause;
    float radius;
};
struct AuxiliarySource {
    std::int32_t count;
    AuxiliaryKey* keys;
};
NR_ASSERT_LAYOUT_32((sizeof(AuxiliaryKey) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(AuxiliarySource) == 8), "");

Byte* bytes_at(void* object, unsigned offset) {
    return static_cast<Byte*>(object) + offset;
}

// 10019360. A minus sign also starts a record. The scanner starts here,
// not in a copy of the line: a numeric conversion can cross a newline.
char* next_auxiliary_record(char* text, std::int32_t& cursor, std::int32_t size) {
    while (cursor < size) {
        const int code = static_cast<std::int8_t>(text[cursor]);
        const auto kind = ogl_multibyte_width_10072bac > 1
            ? classify_ogl_character_1005d34b(code, 0x107)
            : ogl_character_types_100729a0[code] & 0x107u;
        if (kind || text[cursor] == '-') break;
        ++cursor;
    }
    if (cursor >= size) return nullptr;
    auto* const start = text + cursor;
    const auto newline = [](char c) { return c == '\n' || c == '\r'; };
    while (cursor < size && !newline(text[cursor])) ++cursor;
    while (cursor < size && newline(text[cursor])) ++cursor;
    return start;
}

// 10059EA7's string-stream fields, bounded to the bytes owned by the parser.
// Keep the preceding NUL search across forward scans rather than rescan the suffix.
class AuxiliaryText {
    char* const text_;
    char* const end_;
    char* nul_;
    std::int32_t cursor_ = 0;

public:
    AuxiliaryText(char* text, std::int32_t size)
        : text_(text), end_(text + size), nul_(text) {}

    char* next() { return next_auxiliary_record(text_, cursor_, end_ - text_); }

    std::int32_t scan(char* start, const char* format, void* const* args) {
        if (start >= nul_ && nul_ != end_) {
            nul_ = start;
            while (nul_ != end_ && *nul_ != '\0') ++nul_;
        }
        OglCrtStream stream;
        stream.flags = 0x49;
        stream.base = stream.cursor = start;
        stream.count = nul_ - start;
        return ogl_scan_stream_1005c814(&stream, format, args);
    }
};

// 10019240, 10019280, 100192B0. A valid index alone does not imply storage.
AuxiliaryKey* auxiliary_key(AuxiliarySource* source, std::int32_t index) {
    return source->keys && index >= 0 && index < source->count ? source->keys + index : nullptr;
}

} // namespace

// 100191E0 -> 100192C0. Scene teardown separately frees the source record.
void __fastcall clear_ogl_tso_auxiliary_source_100191e0(void* object) {
    auto* const source = static_cast<AuxiliarySource*>(object);
    if (source->keys) {
        ogl_mem_free_10057d08(source->keys);
        source->keys = nullptr;
    }
    source->count = 0;
}

// 100193F0. This reads a file. AnimatedTransform has its own inline key reader.
Word __fastcall parse_ogl_tso_auxiliary_100193f0(void* object, void*, PapyFile* file) {
    const auto size = fileSize(file);
    if (!size) return 0;
    void* storage = file;
    if (!ogl_mem_allocate_10057d0e(&storage, size) || !storage) return 0;
    auto* const data = static_cast<char*>(storage);
    _fileReadExact(file, data, size);

    Word parsed = 0;
    if (static_cast<std::int32_t>(size) > 0) {
        AuxiliaryText text(data, static_cast<std::int32_t>(size));
        if (auto* const version_line = text.next()) {
            std::int32_t version = 0;
            void* version_arg[]{&version};
            text.scan(version_line, "%d", version_arg); // Native ignores the version and scan result.
            if (auto* const count_line = text.next()) {
                std::int32_t count = 0;
                void* count_arg[]{&count};
                text.scan(count_line, "%d", count_arg);
                if (count > 1000) count = 1000;

                // 100191F0: clear old rows even if the requested count is invalid.
                clear_ogl_tso_auxiliary_source_100191e0(object);
                void* rows = reinterpret_cast<void*>(static_cast<Word>(count));
                if (count > 0 &&
                    ogl_mem_allocate_10057d0e(&rows, static_cast<Word>(count) * sizeof(AuxiliaryKey)) && rows) {
                    auto* const source = static_cast<AuxiliarySource*>(object);
                    source->keys = static_cast<AuxiliaryKey*>(rows);
                    source->count = count;
                    parsed = 1;
                    for (std::int32_t index = 0; index < count; ++index) {
                        auto* const line = text.next();
                        if (!line) break; // A missing line does not change the result.
                        AuxiliaryKey row{};
                        void* args[]{&row.coordinate[0], &row.coordinate[1], &row.coordinate[2],
                                     &row.radius, &row.pause};
                        if (text.scan(line, "%f %f %f %f %f", args) == 5) {
                            if (auto* const destination = auxiliary_key(source, index)) {
                                std::memcpy(destination, &row, sizeof(row));
                                continue;
                            }
                        }
                        parsed = 0; // A bad row does not prevent scanning later rows.
                    }
                }
            }
        }
    }
    ogl_mem_free_10057d08(data);
    return parsed;
}

// 10054B70. The cache owns the parsed keys, independent of either variant.
void* __fastcall cache_ogl_tso_auxiliary_10054b70(void* scene, void*, const char* name) {
    if (!name) return nullptr;
    auto& head = ogl_frame_field<void*>(scene, 0x2c046);
    for (auto* node = head; node; node = ogl_frame_field<void*>(node, 0x24))
        if (!compare_ogl_name_100641f0(static_cast<const char*>(node), name))
            return ogl_frame_field<void*>(node, 0x20);

    PapyFile* file;
    if (!libfileOpenRead(&file, name)) return nullptr;
    void* node;
    if (!ogl_mem_allocate_10057d0e(&node, 0x28) || !node) {
        fileClose(file);
        return nullptr;
    }
    void* source;
    if (!ogl_mem_allocate_10057d0e(&source, sizeof(AuxiliarySource)) || !source) {
        ogl_mem_free_10057d08(node);
        fileClose(file);
        return nullptr;
    }
    *static_cast<AuxiliarySource*>(source) = {0, nullptr};
    if (!parse_ogl_tso_auxiliary_100193f0(source, nullptr, file)) {
        clear_ogl_tso_auxiliary_source_100191e0(source);
        ogl_mem_free_10057d08(source);
        ogl_mem_free_10057d08(node);
        fileClose(file);
        return nullptr;
    }
    ogl_strncpy_10059c00(static_cast<char*>(node), name, 0x20);
    ogl_frame_field<void*>(node, 0x20) = source;
    ogl_frame_field<void*>(node, 0x24) = head;
    head = node;
    fileClose(file);
    return ogl_frame_field<void*>(node, 0x20);
}

namespace {

using Wide = long double;
using Vec = float[3];
using nr2003::core::binding_atan;
using nr2003::core::binding_cos;
using nr2003::core::binding_store_float;

float rounded(Wide value) {
    float result;
    binding_store_float(&result, value);
    return result;
}

Wide square(Wide value) { return value * value; }

Wide square_root(Wide value) {
    return __builtin_sqrtl(value);
}

// Both variants share the first 0x5C bytes of an unaligned segment.
#pragma pack(push, 1)
struct AuxiliarySegment {
    AuxiliaryKey key;
    Vec inbound;
    Vec outbound;
    Vec backward;
    Vec arriving_heading;
    Vec departing_heading;
    float straight_end;
    float end;
    float acceleration;
};

struct PlanarSegment {
    AuxiliarySegment leg;
    float acceleration_time;
    float start;
    Byte pauses;
};

struct BankingSegment {
    AuxiliarySegment leg;
    float horizontal_acceleration;
    float acceleration_time;
    float horizontal_outbound;
    float start;
    Byte pauses;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(PlanarSegment) == 0x65 && offsetof(PlanarSegment, start) == 0x60), "");
NR_ASSERT_LAYOUT_32((sizeof(BankingSegment) == 0x6d && offsetof(BankingSegment, start) == 0x68), "");
NR_ASSERT_LAYOUT_32((offsetof(AuxiliarySegment, straight_end) == 0x50), "");

void copy_words(void* output, const void* input, unsigned words) {
    for (unsigned i = 0; i < 4 * words; i += 4)
        ogl_frame_field<Word>(output, i) = ogl_module_field<Word>(input, i);
}

template<class Segment>
Segment* segments(void* object) {
    return ogl_frame_field<Segment*>(object, 0x8c);
}

void subtract_points(Vec& result, const float* a, const float* b) {
    for (unsigned i = 0; i < 3; ++i) binding_store_float(result + i, static_cast<Wide>(a[i]) - b[i]);
}

bool has_horizontal_direction(const Vec& direction) {
    return !(__builtin_fabsl(direction[0]) < 0.001) || !(__builtin_fabsl(direction[1]) < 0.001);
}

void normalize_horizontal(Vec& vector) {
    vector[2] = 0.0f;
    normalize_ogl_vector_10057e50(vector);
}

// 10017130 / 100180B0: compile one cyclic leg from the neighboring file rows.
template<class Segment>
void compile_segment(void* object, int index, float start) {
    constexpr bool banking = sizeof(Segment) == sizeof(BankingSegment);
    auto* const rows = segments<Segment>(object);
    const auto count = ogl_frame_field<int>(object, 0x90);
    auto& row = rows[index];
    auto& leg = row.leg;
    const auto previous = [count](int i) { return (count - 1 + i) % count; };
    const auto next = [count](int i) { return (i + 1) % count; };
    const auto& before = rows[previous(index)].leg.key;
    const auto& after = rows[next(index)].leg.key;
    const auto& point = leg.key.coordinate;
    row.start = start;

    subtract_points(leg.inbound, point, before.coordinate);
    normalize_ogl_vector_10057e50(leg.inbound);
    subtract_points(leg.outbound, after.coordinate, point);
    normalize_ogl_vector_10057e50(leg.outbound);
    if constexpr (banking)
        row.horizontal_outbound = rounded(square_root(square(leg.outbound[1]) + square(leg.outbound[0])));
    subtract_points(leg.backward, before.coordinate, point);
    normalize_ogl_vector_10057e50(leg.backward);

    bool back_heading_found = false;
    for (int from = index, to = previous(index);; from = to, to = previous(to)) {
        subtract_points(leg.arriving_heading, rows[from].leg.key.coordinate, rows[to].leg.key.coordinate);
        if (has_horizontal_direction(leg.arriving_heading)) {
            normalize_horizontal(leg.arriving_heading);
            back_heading_found = true;
            break;
        }
        if (previous(to) == previous(index)) {
            leg.arriving_heading[0] = 1.0f;
            leg.arriving_heading[1] = leg.arriving_heading[2] = 0.0f;
            break;
        }
    }
    for (int from = index, to = next(index);; from = to, to = next(to)) {
        subtract_points(leg.departing_heading, rows[to].leg.key.coordinate, rows[from].leg.key.coordinate);
        if (has_horizontal_direction(leg.departing_heading)) {
            normalize_horizontal(leg.departing_heading);
            break;
        }
        // The forward search does not advance if the backward search found a heading.
        if (back_heading_found) break;
        if (next(to) == next(index)) {
            leg.departing_heading[0] = 1.0f;
            leg.departing_heading[1] = leg.departing_heading[2] = 0.0f;
            break;
        }
    }

    const Wide speed = ogl_frame_field<float>(object, 4);
    row.pauses = !(leg.key.pause < 0.001);
    if (row.pauses) {
        const Wide duration = (static_cast<Wide>(leg.key.radius) + leg.key.radius) / speed;
        row.acceleration_time = rounded(duration);
        const Wide acceleration = speed / duration;
        leg.acceleration = rounded(acceleration);
        if constexpr (banking)
            row.horizontal_acceleration = rounded(
                square_root(square(leg.outbound[1]) + square(leg.outbound[0])) * acceleration);
    } else if constexpr (banking) {
        row.horizontal_acceleration = 0.0f;
    }

    Vec difference;
    subtract_points(difference, point, after.coordinate);
    const Wide reciprocal = 1.0L / speed;
    if (row.pauses) {
        const Wide sum = banking ? square(difference[2]) + square(difference[1])
                                 : square(difference[2]) + square(difference[0]);
        const Wide length = square_root(sum + square(difference[banking ? 0 : 1]));
        leg.straight_end = rounded((length - leg.key.radius - after.radius) * reciprocal +
                                   row.acceleration_time + leg.key.pause);
    } else {
        const Wide length = square_root(square(difference[2]) + square(difference[1]) + square(difference[0]));
        leg.straight_end = rounded((length - after.radius) * reciprocal);
    }
    const Wide arrival_distance = static_cast<Wide>(after.radius) * (after.pause < 0.001 ? 1 : 2);
    leg.end = rounded(reciprocal * arrival_distance + leg.straight_end);
}

// 10017020 / 10017FA0: the instance owns this derived copy, not the file keys.
template<class Segment>
void compile_auxiliary(void* object, AuxiliarySource* source) {
    if (!source || source->count <= 0) return;
    auto& count = ogl_frame_field<int>(object, 0x90);
    count = source->count;
    void* allocation = object;
    const bool allocated = ogl_mem_allocate_10057d0e(&allocation, static_cast<Word>(count) * sizeof(Segment)) != 0;
    auto* rows = static_cast<Segment*>(allocated ? allocation : nullptr);
    ogl_frame_field<Segment*>(object, 0x8c) = rows;
    // Both stock setup paths proceed after a failed derived-row allocation.
    for (int i = 0; i < count; ++i) {
        if (const auto* key = auxiliary_key(source, i)) {
            auto& row = rows[i].leg.key;
            copy_words(&row, key, 5);
            if (row.radius < 0.01f) row.radius = 0.01f;
        }
    }
    auto& duration = ogl_frame_field<float>(object, 0x94);
    duration = 0.0f;
    for (int i = 0; i < count; ++i) {
        compile_segment<Segment>(object, i, duration);
        duration = rounded(static_cast<Wide>(segments<Segment>(object)[i].leg.end) + duration);
    }
}

void __attribute__((thiscall)) release_auxiliary(void* object) {
    if (object) method_at<void* (__thiscall*)(void*, Word)>(object, 0)(object, 1);
}

template<class Segment>
void __attribute__((thiscall)) set_auxiliary_start(void* object, int index) {
    if (index <= 0 || index >= ogl_frame_field<int>(object, 0x90)) return;
    constexpr auto index_offset = sizeof(Segment) == sizeof(BankingSegment) ? 0x7c : 0x3c;
    ogl_frame_field<int>(object, index_offset) = index;
    const auto* const row = segments<Segment>(object) + index;
    ogl_frame_field<Word>(object, 8) = ogl_module_field<Word>(row, offsetof(Segment, start));
}

template<unsigned Offset>
void* __attribute__((thiscall)) get_auxiliary_pose(void* object, void* position, void* matrix) {
    if (position) copy_words(position, bytes_at(object, Offset), 3);
    if (matrix) copy_words(matrix, bytes_at(object, Offset + 0x0c), 9);
    return position;
}

template<unsigned Offset>
void* __attribute__((thiscall)) get_auxiliary_velocity(void* object, void* velocity) {
    if (velocity) copy_words(velocity, bytes_at(object, Offset), 3);
    return velocity;
}

void __attribute__((thiscall)) publish_auxiliary_pose(void* object) {
    copy_words(bytes_at(object, 0x4c), bytes_at(object, 0x0c), 12);
    copy_words(bytes_at(object, 0x80), bytes_at(object, 0x40), 3);
    ogl_frame_field<Word>(object, 0x7c) = ogl_frame_field<Word>(object, 0x3c);
}

extern const void* const auxiliary_base_table[9];
extern const void* const auxiliary_planar_table[9];
extern const void* const auxiliary_banking_table[9];

void* __attribute__((thiscall)) delete_base_auxiliary(void* object, Word flags) {
    ogl_frame_field<const void*>(object, 0) = auxiliary_base_table;
    if (flags & 1) ogl_mem_free_10057d08(object);
    return object;
}

template<class Segment>
const void* auxiliary_table() {
    if constexpr (sizeof(Segment) == sizeof(BankingSegment)) return auxiliary_banking_table;
    else return auxiliary_planar_table;
}

template<class Segment>
void* __attribute__((thiscall)) delete_auxiliary(void* object, Word flags) {
    ogl_frame_field<const void*>(object, 0) = auxiliary_table<Segment>();
    if (auto* const rows = segments<Segment>(object)) {
        ogl_mem_free_10057d08(rows);
        ogl_frame_field<Segment*>(object, 0x8c) = nullptr;
    }
    ogl_frame_field<const void*>(object, 0) = auxiliary_base_table;
    if ((flags & 1) && object) ogl_mem_free_10057d08(object);
    return object;
}

template<class Segment>
void* construct_auxiliary(void* object, AuxiliarySource* source, Word speed) {
    ogl_frame_field<Word>(object, 4) = speed;
    ogl_frame_field<Word>(object, 8) = 0;
    ogl_frame_field<Word>(object, 0x3c) = 0;
    ogl_frame_field<Word>(object, 0x7c) = 0;
    ogl_frame_field<Segment*>(object, 0x8c) = nullptr;
    ogl_frame_field<Word>(object, 0x94) = 0;
    ogl_frame_field<const void*>(object, 0) = auxiliary_table<Segment>();
    if (source) {
        if (const auto* const first = auxiliary_key(source, 0)) {
            copy_words(bytes_at(object, 0x4c), first, 3);
            copy_words(bytes_at(object, 0x0c), first, 3);
        }
    }
    compile_auxiliary<Segment>(object, source);
    for (unsigned component = 12; component; component -= 4)
        ogl_frame_field<Word>(object, 0x7c + component) = 0;
    for (unsigned component = 12; component; component -= 4)
        ogl_frame_field<Word>(object, 0x3c + component) = 0;
    return object;
}

struct AuxiliaryMathError {
    Word code;
    const char* name;
    double argument;
    double second_argument;
    double result;
};
NR_ASSERT_LAYOUT_32((offsetof(AuxiliaryMathError, result) == 0x18), "");

std::uint16_t auxiliary_control_word() {
    const unsigned cw = _control87(0u, 0u);
    std::uint16_t word = 0;
    if (cw & _EM_INVALID) word |= 0x0001u;
    if (cw & _EM_DENORMAL) word |= 0x0002u;
    if (cw & _EM_ZERODIVIDE) word |= 0x0004u;
    if (cw & _EM_OVERFLOW) word |= 0x0008u;
    if (cw & _EM_UNDERFLOW) word |= 0x0010u;
    if (cw & _EM_INEXACT) word |= 0x0020u;
    switch (cw & _MCW_PC) {
    case _PC_24: break;
    case _PC_53: word |= 0x0200u; break;
    default: word |= 0x0300u; break;
    }
    switch (cw & _MCW_RC) {
    case _RC_DOWN: word |= 0x0400u; break;
    case _RC_UP: word |= 0x0800u; break;
    case _RC_CHOP: word |= 0x0c00u; break;
    default: break;
    }
    return word;
}

void auxiliary_set_control(std::uint16_t control) {
    unsigned cw = 0;
    if (control & 0x0001u) cw |= _EM_INVALID;
    if (control & 0x0002u) cw |= _EM_DENORMAL;
    if (control & 0x0004u) cw |= _EM_ZERODIVIDE;
    if (control & 0x0008u) cw |= _EM_OVERFLOW;
    if (control & 0x0010u) cw |= _EM_UNDERFLOW;
    if (control & 0x0020u) cw |= _EM_INEXACT;
    switch (control & 0x0300u) {
    case 0x0000u: cw |= _PC_24; break;
    case 0x0200u: cw |= _PC_53; break;
    default: cw |= _PC_64; break;
    }
    switch (control & 0x0c00u) {
    case 0x0400u: cw |= _RC_DOWN; break;
    case 0x0800u: cw |= _RC_UP; break;
    case 0x0c00u: cw |= _RC_CHOP; break;
    default: cw |= _RC_NEAR; break;
    }
    _control87(cw, _MCW_EM | _MCW_PC | _MCW_RC);
}

std::uint16_t auxiliary_status_word() {
    const unsigned sw = _status87();
    std::uint16_t word = 0;
    if (sw & _SW_INVALID) word |= 0x0001u;
    if (sw & _SW_DENORMAL) word |= 0x0002u;
    if (sw & _SW_ZERODIVIDE) word |= 0x0004u;
    if (sw & _SW_OVERFLOW) word |= 0x0008u;
    if (sw & _SW_UNDERFLOW) word |= 0x0010u;
    if (sw & _SW_INEXACT) word |= 0x0020u;
    return word;
}

Wide auxiliary_math_nan() {
    Wide result;
    std::memcpy(&result, ogl_pow_nan_10072870, 10);
    return result;
}

Word auxiliary_precision_error(std::uint16_t control) {
    return !(control & 0x20u) && (auxiliary_status_word() & 0x20u) ? 8 : 0;
}

// 1005A270: the bank angle uses asin, not atan or a linear approximation.
Wide auxiliary_asin(float input) {
    const volatile double argument = input;
    auto control = auxiliary_control_word();
    constexpr std::uint16_t default_control = 0x027f;
    const auto magnitude = __builtin_fabsl(input);
    Wide result;
    Word error = 0;
    if (__builtin_isnan(input)) {
        result = static_cast<Wide>(input) + 0.0L;
        error = (__builtin_bit_cast(Word, input) & 0x00400000u) ? 7 : 1;
    } else {
        if (!__builtin_isinf(input) && control != default_control)
            auxiliary_set_control(static_cast<std::uint16_t>((control & 0x0300u) | 0x7fu));
        if (magnitude < 1.0L) {
            result = binding_atan(input, square_root((1.0L + input) * (1.0L - input)));
        } else if (magnitude == 1.0L) {
            constexpr Wide half_pi = 0x1.921fb54442d1846ap+0L;
            result = input < 0.0f ? -half_pi : half_pi;
        } else {
            result = auxiliary_math_nan();
            error = 1;
        }
    }
    if (!ogl_frame_field<Word>(ogl_pow_fast_mode_1017a978, 0)) {
        if (!error && control != default_control) error = auxiliary_precision_error(control);
        if (error) {
            AuxiliaryMathError record{error, "asin", argument, 0.0, static_cast<double>(result)};
            ogl_pow_error_dispatch_10061b80(14, &record, &control);
            result = record.result;
        }
    }
    if (control != default_control) auxiliary_set_control(control);
    return result;
}

inline bool not_above(Wide first, Wide second) { return !(first > second); }

template<class Segment>
int select_auxiliary_segment(void* object, const Segment* rows, int count, Wide phase) {
    auto& selected = ogl_frame_field<int>(object, 0x3c);
    const auto end = [&](int index) {
        return index + 1 < count ? rows[index + 1].start : ogl_frame_field<float>(object, 0x94);
    };
    // The first two tests treat unordered comparisons like "too early".
    const auto in_range = [&](int index) {
        return phase >= rows[index].start && phase <= end(index);
    };
    if (in_range(selected)) return selected;
    selected = selected + 1 < count ? selected + 1 : 0;
    if (in_range(selected)) return selected;

    for (int lower = 0, upper = count - 1; lower <= upper;) {
        const int middle = (lower + upper) / 2;
        selected = middle;
        if (middle < 0 || middle >= ogl_frame_field<int>(object, 0x90)) break;
        const auto end_time = end(middle);
        if (!(phase >= rows[middle].start)) {
            if (phase > end_time) lower = middle + 1;
            else upper = middle - 1;
        } else {
            if (phase <= end_time) return middle;
            lower = middle + 1;
        }
    }
    selected = 0;
    return 0;
}

void update_auxiliary_vector(void* destination, const Vec& direction, Wide scale) {
    for (unsigned i = 0; i != 3; ++i)
        binding_store_float(bytes_at(destination, i * 4), scale * direction[i]);
}

void update_auxiliary_position(void* object, const AuxiliarySegment& leg, const Vec& direction, Wide distance) {
    for (unsigned i = 0; i != 3; ++i)
        binding_store_float(bytes_at(object, 0x0c + i * 4), distance * direction[i] + leg.key.coordinate[i]);
}

void blend_auxiliary_heading(Vec& heading, const AuxiliarySegment& leg, float distance) {
    const Wide remaining = 1.0L - static_cast<Wide>(distance) / leg.key.radius;
    const Wide outgoing = 1.0L - square(remaining);
    const Wide incoming = 1.0L - outgoing;
    for (unsigned i = 0; i != 3; ++i) {
        const auto before = rounded(leg.arriving_heading[i] * incoming);
        const auto after = rounded(leg.departing_heading[i] * outgoing);
        heading[i] = rounded(static_cast<Wide>(before) + after);
    }
    normalize_ogl_vector_10057e50(heading);
}

// Smooth a turn through the current or next control point. Stock tests the
// Y component twice, so a turn with a tiny Y tangent uses the fallback.
template<bool Banking, bool Entering>
bool curve_auxiliary_turn(void* object, const AuxiliarySegment& corner,
                          const AuxiliarySegment& current, float fraction, Vec& heading) {
    Vec tangent;
    const Wide t = fraction;
    const Wide u = 1.0L - t;
    const Wide tt = square(t);
    const float middle_weight = rounded(1.0L - (t + t));
    const Wide first_weight = t - 1.0L;
    const float stored_first_weight = rounded(first_weight);
    for (unsigned i = 0; i != 3; ++i) {
        const Wide center = corner.key.coordinate[i];
        const auto a = corner.key.radius * static_cast<Wide>(corner.backward[i]) + center;
        const auto b = corner.key.radius * static_cast<Wide>(corner.outbound[i]) + center;
        // Inbound Z and outbound Y/Z spill to binary32. The other endpoints stay wide.
        const Wide first = i == 2 ? rounded(a) : a;
        const Wide last = i != 0 ? rounded(b) : b;
        const auto weighted_center = center * t;
        binding_store_float(bytes_at(object, 0x0c + i * 4),
                            (first * u + (weighted_center + weighted_center)) * u + tt * last);
        const Wide center_term = static_cast<Wide>(middle_weight) * center;
        const Wide last_term = t * last;
        const Wide first_term = (Banking && !Entering && i == 0 ? first_weight : stored_first_weight) * first;
        const Wide d = Banking && !Entering ? (first_term + last_term) + center_term
                                             : (center_term + first_term) + last_term;
        tangent[i] = rounded(d + d);
    }
    normalize_ogl_vector_10057e50(tangent);
    const bool curved = !(__builtin_fabsl(tangent[1]) < 1e-5);
    if (curved) {
        std::memcpy(heading, tangent, 2 * sizeof(float));
        normalize_horizontal(heading);
    } else {
        std::memcpy(heading, current.departing_heading, sizeof(Vec));
    }
    update_auxiliary_vector(bytes_at(object, 0x40), curved ? tangent : current.outbound,
                            ogl_frame_field<float>(object, 4));
    return curved;
}

float auxiliary_bank(const AuxiliarySegment& corner, float speed, float fraction, bool entering) {
    const Wide doubled_time = (2.0L / speed) * corner.key.radius;
    float roll = 0.0f;
    if (not_above(doubled_time, 20.0f)) {
        Vec cross;
        cross[0] = rounded(static_cast<Wide>(corner.outbound[1]) * corner.inbound[2] -
                           static_cast<Wide>(corner.inbound[1]) * corner.outbound[2]);
        cross[1] = rounded(static_cast<Wide>(corner.inbound[0]) * corner.outbound[2] -
                           static_cast<Wide>(corner.outbound[0]) * corner.inbound[2]);
        cross[2] = rounded(static_cast<Wide>(corner.inbound[1]) * corner.outbound[0] -
                           static_cast<Wide>(corner.inbound[0]) * corner.outbound[1]);
        const Wide dot = static_cast<Wide>(corner.inbound[2]) * corner.outbound[2] +
                         static_cast<Wide>(corner.inbound[1]) * corner.outbound[1] +
                         static_cast<Wide>(corner.inbound[0]) * corner.outbound[0];
        if (dot < 0) normalize_ogl_vector_10057e50(cross);
        const auto time = rounded(doubled_time);
        roll = rounded((1.0L - static_cast<Wide>(time) * 0.05f) * auxiliary_asin(cross[2]));
    }
    if (entering && fraction < 0.3f)
        roll = rounded((1.0L - square(1.0L - static_cast<Wide>(fraction) * 3.33333325f)) * roll);
    else if (!entering && fraction > 0.7f)
        roll = rounded(square(1.0L - (static_cast<Wide>(fraction) - 0.7f) * 3.33333325f) * roll);
    return roll;
}

// 100174B0 / 10018490: sample the cyclic path, including dwell and turn intervals.
template<class Segment>
void __attribute__((thiscall)) update_auxiliary(void* object, float time) {
    constexpr bool banking = sizeof(Segment) == sizeof(BankingSegment);
    const auto* const rows = segments<Segment>(object);
    const int count = ogl_frame_field<int>(object, 0x90);
    if (!rows || count < 1) return;

    const auto speed = ogl_frame_field<float>(object, 4);
    const auto phase = ogl_remainder_1005a23a(static_cast<Wide>(time) + ogl_frame_field<float>(object, 8),
                                             ogl_frame_field<float>(object, 0x94));
    const int current = select_auxiliary_segment(object, rows, count, phase);
    const auto& segment = rows[current];
    const auto& next = rows[(current + 1) % count];
    const auto& leg = segment.leg;
    auto* const velocity = bytes_at(object, 0x40);
    const float elapsed = rounded(phase - segment.start);
    Vec heading;
    float roll = 0.0f;
    float pitch = 0.0f;
    if (elapsed > leg.straight_end) {
        const Wide remaining = static_cast<Wide>(leg.end) - elapsed;
        if (next.pauses) {
            const Wide distance = square(remaining) * next.leg.acceleration * 0.5L;
            std::memcpy(heading, leg.departing_heading, sizeof(Vec));
            update_auxiliary_position(object, next.leg, next.leg.backward, distance);
            update_auxiliary_vector(velocity, leg.outbound, remaining * next.leg.acceleration);
            if constexpr (banking) {
                const Wide progress = distance / next.leg.key.radius;
                const auto ratio = rounded(not_above(progress, 1.0L) ? progress : 1.0L);
                const Wide amplitude = not_above(next.horizontal_acceleration, 25.0f)
                    ? static_cast<Wide>(next.horizontal_acceleration) * 0.04f * -0.523598790f
                    : -0.523598790f;
                const Wide envelope = not_above(ratio, 0.7f)
                    ? (0.7f - static_cast<Wide>(ratio)) * 1.42857146f
                    : (static_cast<Wide>(ratio) - 0.7f) * 3.33333325f;
                pitch = rounded((binding_cos((2.0L - envelope) * 3.14159265) + 1.0L) * 0.5L * amplitude);
            }
        } else {
            const float fraction = rounded((1.0L - remaining * speed / next.leg.key.radius) * 0.5L);
            const bool curved = curve_auxiliary_turn<banking, true>(object, next.leg, leg, fraction, heading);
            if constexpr (banking) {
                if (curved) roll = auxiliary_bank(next.leg, speed, fraction, true);
            } else {
                (void)curved;
            }
        }
    } else if (segment.pauses) {
        if (elapsed < leg.key.pause) {
            copy_words(bytes_at(object, 0x0c), leg.key.coordinate, 3);
            std::memcpy(heading, leg.arriving_heading, sizeof(Vec));
            for (unsigned i = 0; i != 12; i += 4) ogl_frame_field<Word>(velocity, i) = 0;
        } else {
            const Wide active = static_cast<Wide>(elapsed) - leg.key.pause;
            const float active_time = rounded(active);
            const Wide traveled = active * leg.acceleration * active_time * 0.5L;
            const auto distance = rounded(traveled);
            if (traveled < leg.key.radius) {
                blend_auxiliary_heading(heading, leg, distance);
                update_auxiliary_vector(velocity, leg.outbound, static_cast<Wide>(active_time) * leg.acceleration);
                update_auxiliary_position(object, leg, leg.outbound, distance);
                if constexpr (banking) {
                    const Wide amplitude = not_above(segment.horizontal_acceleration, 25.0f)
                        ? static_cast<Wide>(segment.horizontal_acceleration) * 0.04f * 0.523598790f
                        : 0.523598790f;
                    // The forward acceleration branch keeps its initial ratio at 1.
                    pitch = rounded((binding_cos(3.14159265) + 1.0L) * 0.5L * amplitude);
                }
            } else {
                std::memcpy(heading, leg.departing_heading, sizeof(Vec));
                update_auxiliary_vector(velocity, leg.outbound, speed);
                const Wide offset = (static_cast<Wide>(active_time) - segment.acceleration_time) * speed + leg.key.radius;
                update_auxiliary_position(object, leg, leg.outbound, offset);
            }
        }
    } else {
        const Wide traveled = static_cast<Wide>(elapsed) * speed;
        if (traveled < leg.key.radius) {
            const float fraction = rounded(static_cast<Wide>(rounded(traveled)) /
                                           (static_cast<Wide>(leg.key.radius) + leg.key.radius) + 0.5L);
            const bool curved = curve_auxiliary_turn<banking, false>(object, leg, leg, fraction, heading);
            if constexpr (banking) {
                if (curved) roll = auxiliary_bank(leg, speed, fraction, false);
            } else {
                (void)curved;
            }
        } else {
            std::memcpy(heading, leg.departing_heading, sizeof(Vec));
            update_auxiliary_position(object, leg, leg.outbound, traveled);
            update_auxiliary_vector(velocity, leg.outbound, speed);
        }
    }

    auto* const matrix = bytes_at(object, 0x18);
    if constexpr (banking) {
        set_ogl_resource_rotation_10058300(matrix, rounded(binding_atan(heading[1], heading[0])), pitch, roll);
    } else {
        ogl_frame_field<Word>(matrix, 0) = __builtin_bit_cast(Word, heading[0]);
        ogl_frame_field<Word>(matrix, 0x0c) = __builtin_bit_cast(Word, heading[1]);
        ogl_frame_field<Word>(matrix, 0x18) = __builtin_bit_cast(Word, heading[2]);
        ogl_frame_field<Word>(matrix, 0x08) = ogl_frame_field<Word>(matrix, 0x14) = 0;
        ogl_frame_field<Word>(matrix, 0x20) = 0x3f800000;
        binding_store_float(matrix + 4, static_cast<Wide>(heading[2]) * 0.0L - heading[1]);
        binding_store_float(matrix + 0x10, static_cast<Wide>(heading[0]) - rounded(static_cast<Wide>(heading[2]) * 0.0L));
        binding_store_float(matrix + 0x1c, static_cast<Wide>(heading[1]) * 0.0L -
                                           static_cast<Wide>(heading[0]) * 0.0L);
    }
}

const void* const auxiliary_base_table[9] = { // 1006602C
    reinterpret_cast<const void*>(&delete_base_auxiliary),
    reinterpret_cast<const void*>(&ogl_purecall_1005954c), reinterpret_cast<const void*>(&ogl_purecall_1005954c),
    reinterpret_cast<const void*>(&ogl_purecall_1005954c), reinterpret_cast<const void*>(&ogl_purecall_1005954c),
    reinterpret_cast<const void*>(&ogl_purecall_1005954c), reinterpret_cast<const void*>(&ogl_purecall_1005954c),
    reinterpret_cast<const void*>(&ogl_purecall_1005954c), reinterpret_cast<const void*>(&ogl_purecall_1005954c),
};
const void* const auxiliary_planar_table[9] = { // 10066008
    reinterpret_cast<const void*>(&delete_auxiliary<PlanarSegment>),
    reinterpret_cast<const void*>(&release_auxiliary),
    reinterpret_cast<const void*>(&set_auxiliary_start<PlanarSegment>),
    reinterpret_cast<const void*>(&update_auxiliary<PlanarSegment>),
    reinterpret_cast<const void*>(&publish_auxiliary_pose),
    reinterpret_cast<const void*>(&get_auxiliary_pose<0x4c>),
    reinterpret_cast<const void*>(&get_auxiliary_velocity<0x80>),
    reinterpret_cast<const void*>(&get_auxiliary_pose<0x0c>),
    reinterpret_cast<const void*>(&get_auxiliary_velocity<0x40>),
};
const void* const auxiliary_banking_table[9] = { // 10066060
    reinterpret_cast<const void*>(&delete_auxiliary<BankingSegment>),
    reinterpret_cast<const void*>(&release_auxiliary),
    reinterpret_cast<const void*>(&set_auxiliary_start<BankingSegment>),
    reinterpret_cast<const void*>(&update_auxiliary<BankingSegment>),
    reinterpret_cast<const void*>(&publish_auxiliary_pose),
    reinterpret_cast<const void*>(&get_auxiliary_pose<0x4c>),
    reinterpret_cast<const void*>(&get_auxiliary_velocity<0x80>),
    reinterpret_cast<const void*>(&get_auxiliary_pose<0x0c>),
    reinterpret_cast<const void*>(&get_auxiliary_velocity<0x40>),
};

} // namespace

// 100192F0: the allocation output starts with the selector word.
void* __fastcall create_ogl_tso_auxiliary_100192f0(void* source, void*, Word speed, Word selector) {
    if (selector > 1) return nullptr;
    void* allocation = reinterpret_cast<void*>(selector);
    if (!ogl_mem_allocate_10057d0e(&allocation, 0x98) || !allocation) return nullptr;
    auto* const path = static_cast<AuxiliarySource*>(source);
    return selector == 0 ? construct_auxiliary<PlanarSegment>(allocation, path, speed)
                         : construct_auxiliary<BankingSegment>(allocation, path, speed);
}

// 1001DE50: retain the transform child separately from the acquired TSO.
void* __cdecl build_ogl_tso_reference_1001de50(void* descriptor, Word first_context, Word second_context) {
    auto* const source = acquire_ogl_resource_reader_10005f70(
        ogl_frame_field<void*>(descriptor, 0x50), first_context, second_context);
    if (!source) return nullptr;

    void* output = reinterpret_cast<void*>(first_context);
    if (!ogl_mem_allocate_10057d0e(&output, 0x4c) || !output) {
        release_ogl_object_100060a0(source);
        return nullptr;
    }
    auto* const instance = construct_ogl_resource_instance_1001ddf0(output);
    if (!instance) {
        release_ogl_object_100060a0(source);
        return nullptr;
    }

    void* allocation;
    void* transform = nullptr;
    if (ogl_mem_allocate_10057d0e(&allocation, 0x84) && allocation)
        transform = construct_ogl_resource_transform_10022a20(allocation);
    if (!transform) {
        release_ogl_object_100060a0(instance);
        release_ogl_object_100060a0(source);
        return nullptr;
    }

    const auto source_bundle = [](void* tso) { return ogl_frame_field<void*>(tso, 0x2c); };
    const auto bundle_child = [](void* bundle) { return ogl_frame_field<void*>(bundle, 8); };
    auto* const child = bundle_child(source_bundle(source));
    ogl_frame_field<void*>(transform, 0x40) = child;
    add_reference_ogl_object_100060d0(child);
    using SetVector = void (__thiscall*)(void*, float, float, float);
    auto* const transform_view = bytes_at(transform, 0x2c);
    const auto z = rounded(ogl_frame_field<double>(descriptor, 0x1c));
    auto* const fresh_child = bundle_child(source_bundle(source));
    const auto set_translation = method_at<SetVector>(transform_view, 0);
    const auto y = rounded(ogl_frame_field<double>(descriptor, 0x14));
    const auto flags = ogl_frame_field<Word>(fresh_child, 0x0c);
    const auto x = rounded(ogl_frame_field<double>(descriptor, 0x0c));
    ogl_frame_field<Word>(transform, 0x0c) = flags;
    set_translation(transform_view, x, y, z);
    const auto set_rotation = method_at<SetVector>(transform_view, 8);
    const auto rz = rounded(ogl_frame_field<double>(descriptor, 0x34));
    const auto ry = rounded(ogl_frame_field<double>(descriptor, 0x2c));
    const auto rx = rounded(ogl_frame_field<double>(descriptor, 0x24));
    set_rotation(transform_view, rx, ry, rz);

    const auto live_scene = [] { return ogl_frame_field<void*>(ogl_light_registry_1017a910, 0); };
    auto* scene = live_scene();
    ogl_frame_field<void*>(instance, 0x30) = transform;
    ogl_frame_field<void*>(instance, 0x34) = source;
    if (scene) {
        const auto read_record = [descriptor] { return ogl_frame_field<char*>(descriptor, 0x3c); };
        const auto* const name = read_record();
        if (name && *name) {
            if (auto* const path = cache_ogl_tso_auxiliary_10054b70(scene, nullptr, name)) {
                auto* const record = read_record();
                const auto selector = ogl_frame_field<Word>(record, 0x28);
                const auto speed = ogl_frame_field<Word>(record, 0x24);
                if (auto* const auxiliary = create_ogl_tso_auxiliary_100192f0(path, nullptr, speed, selector)) {
                    const auto start = ogl_frame_field<Word>(read_record(), 0x20);
                    method_at<void (__thiscall*)(void*, Word)>(auxiliary, 8)(auxiliary, start);
                    replace_ogl_instance_auxiliary_1001e460(instance, nullptr, auxiliary);
                    track_ogl_instance_auxiliary_10054ca0(live_scene(), nullptr, instance);
                }
            }
            scene = live_scene();
        }
    }

    using Lookup = Word (__thiscall*)(void*, const char*, void**);
    const auto count = [&] { return ogl_frame_field<std::int32_t>(descriptor, 0x48); };
    const auto scalar_rows = [&] { return ogl_frame_field<char*>(descriptor, 0x44); };
    if (scene && source_bundle(source) && scalar_rows()) {
        const auto row_count = count();
        if (row_count > 0) {
            allocate_ogl_instance_scalars_1001e2a0(
                instance, nullptr, row_count, reinterpret_cast<const double*>(bytes_at(scene, 0x2c062)));
            for (std::int32_t index = 0; index < count(); ++index) {
                const auto offset = static_cast<Word>(index) * 0x28u;
                auto* const bundle = source_bundle(source);
                output = nullptr;
                if (method_at<Lookup>(bundle, 0x0c)(bundle, scalar_rows() + offset, &output) == 1) {
                    auto* const row = scalar_rows() + offset;
                    const auto rate = ogl_frame_field<Word>(row, 0x24);
                    const auto period = ogl_frame_field<Word>(row, 0x20);
                    set_ogl_instance_scalar_1001e2f0(instance, nullptr, index, output, period, rate);
                } else {
                    set_ogl_instance_scalar_1001e2f0(instance, nullptr, index, nullptr, 0, 0);
                }
            }
            track_ogl_instance_scalars_10054e90(live_scene(), nullptr, instance);
            scene = live_scene();
        }
    }

    if (scene && ogl_frame_field<Word>(descriptor, 0x40) == 1) {
        output = nullptr;
        auto* const bundle = source_bundle(source);
        method_at<Lookup>(bundle, 0x0c)(bundle, "wind_speed", &output);
        track_ogl_instance_wind_10055010(live_scene(), nullptr, instance, output);
        scene = live_scene();
    }
    if (scene) {
        const auto* const name = ogl_frame_field<const char*>(descriptor, 0x4c);
        if (name && *name) track_ogl_instance_name_10055060(scene, nullptr, instance, name);
    }
    if (copy_ogl_tso_reference_lights_1001e0c5(source, transform)) return instance;

    release_ogl_object_100060a0(instance);
    release_ogl_object_100060a0(source);
    return nullptr;
}

void* __cdecl create_ogl_tsoreference_descriptor_100227f0(void* descriptor, Word first, Word second) {
    [[clang::musttail]] return build_ogl_tso_reference_1001de50(descriptor, first, second);
}

// 10054D00: sample the scene's borrowed auxiliary list at its current timer.
void __fastcall update_ogl_tso_auxiliary_list_10054d00(void* scene) {
    const Word clock_words[]{ogl_frame_field<Word>(scene, 0x2c04e),
                             ogl_frame_field<Word>(scene, 0x2c052)};
    auto* node = ogl_frame_field<void*>(scene, 0x2c04a);
    for (; node; node = ogl_frame_field<void*>(node, 4)) {
        const auto address = read_ogl_resource_filter_1001e490(ogl_frame_field<void*>(node, 0));
        if (auto* const auxiliary = reinterpret_cast<void*>(address)) {
            const auto update = method_at<void (__thiscall*)(void*, float)>(auxiliary, 0x0c);
            update(auxiliary, rounded(__builtin_bit_cast(double, clock_words)));
        }
    }
}

// 10054CE0: store both binary64 timer words before starting the update pass.
void __fastcall set_ogl_tso_auxiliary_time_10054ce0(void* scene, void*, Word low, Word high) {
    ogl_frame_field<Word>(scene, 0x2c04e) = low;
    ogl_frame_field<Word>(scene, 0x2c052) = high;
    update_ogl_tso_auxiliary_list_10054d00(scene);
}

void __fastcall publish_ogl_tso_auxiliary_list_10054e40(void* scene) {
    for (auto* node = ogl_frame_field<void*>(scene, 0x2c04a); node; node = ogl_frame_field<void*>(node, 4)) {
        const auto address = read_ogl_resource_filter_1001e490(ogl_frame_field<void*>(node, 0));
        if (auto* const auxiliary = reinterpret_cast<void*>(address))
            method_at<void (__thiscall*)(void*)>(auxiliary, 0x10)(auxiliary);
    }
}

// 10054F40: publish one wind heading and speed to the borrowed instance list.
void __fastcall update_ogl_wind_lights_10054f40(void* scene, void*) {
    auto& dirty = ogl_frame_field<Byte>(scene, 0x2c07a);
    if (!dirty) return;
    const auto horizontal = [scene](unsigned offset) -> Wide { return ogl_frame_field<float>(scene, offset); };
    const auto differs_from_zero = [](Wide value) {
        return value != 0.0L;
    };
    const bool x_nonzero = differs_from_zero(horizontal(0x2c06e));
    dirty = 0;
    float heading = 0.0f;
    if (x_nonzero || differs_from_zero(horizontal(0x2c072))) {
        const auto y = horizontal(0x2c072);
        heading = rounded(binding_atan(y, horizontal(0x2c06e)));
    }
    const Wide z = horizontal(0x2c076);
    const Wide y = horizontal(0x2c072);
    const Wide x = horizontal(0x2c06e);
    auto* node = ogl_frame_field<void*>(scene, 0x2c06a);
    const float speed = rounded(square_root((square(x) + square(y)) + square(z)));
    for (; node; node = ogl_frame_field<void*>(node, 8)) {
        auto* const instance = ogl_frame_field<void*>(node, 0);
        if (!instance) continue;
        if (auto* transform = ogl_frame_field<void*>(instance, 0x30)) {
            auto* view = bytes_at(transform, 0x2c);
            method_at<void (__thiscall*)(void*, float, float, float)>(view, 8)(view, heading, 0.0f, 0.0f);
        }
        if (auto* target = ogl_frame_field<void*>(node, 4))
            method_at<void (__thiscall*)(void*, float)>(target, 0)(target, speed);
    }
}

// 100508AE..100508E8 is an inline block. This boundary takes the primary
// scene pointer, unlike the native destructor's adjusted scene+4 receiver.
void clear_ogl_tso_auxiliary_cache_100508ae(void* scene) {
    auto& head = ogl_frame_field<void*>(scene, 0x2c046);
    auto* node = head;
    if (!node) return;
    do {
        auto* const source = ogl_frame_field<void*>(node, 0x20);
        auto* const next = ogl_frame_field<void*>(node, 0x24);
        if (source) {
            clear_ogl_tso_auxiliary_source_100191e0(source);
            ogl_mem_free_10057d08(source);
        }
        ogl_mem_free_10057d08(node);
        node = next;
    } while (node);
    head = nullptr;
}

} // namespace nr::graphics
