#include "../platform/msvc_alias.h"
#include "dxg_descriptor_registry.h"
#include "dxg_renderer_dispatch.h"
#include "core/x87_trig.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {

extern void* volatile dxg_light_scene_100c58a0;
void* __cdecl acquire_dxg_resource_reader_10007060(void*, std::uint32_t, std::uint32_t);
void __fastcall merge_dxg_bounds_10026970(void*, void*, const void*);
std::int64_t __cdecl truncate_10085ce4(long double);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Count = std::int32_t;
using Delete = void* (__fastcall*)(void*, void*, Word);

enum class StripKind { first, second };

#pragma pack(push, 4)
struct StripSource {
    Byte descriptor[0x0c];
    Count sample_count;
    void* appearance;
    double sample_spacing;
    const double* center;
};

struct FirstStripSource {
    StripSource common;
    const double* left_width;
    const double* right_width;
    const double* alpha;
    const double* v;
};

struct SecondStripSource {
    StripSource common;
    const double* blend;
    double left_width;
    double right_width;
};
#pragma pack(pop)

struct StripVertex {
    float position[3];
    Word diffuse;
    float u, v;
};

struct StripPiece {
    const Delete* table;
    DxgVertexBounds bounds;
    Word vertex_count;
    StripVertex* vertices;
    StripPiece* next;
    void* reader;
};

struct StripIndexNode {
    const Delete* table;
    DxgVertexBounds bounds[2];
    Byte is_leaf[2];
    Byte padding[2];
    void* children[2];
};

NR_ASSERT_LAYOUT_32((sizeof(StripSource) == 0x20 && offsetof(StripSource, sample_count) == 0x0c &&
              offsetof(StripSource, appearance) == 0x10 && offsetof(StripSource, sample_spacing) == 0x14 &&
              offsetof(StripSource, center) == 0x1c), "");
NR_ASSERT_LAYOUT_32((sizeof(FirstStripSource) == 0x30 && offsetof(FirstStripSource, alpha) == 0x28), "");
NR_ASSERT_LAYOUT_32((sizeof(SecondStripSource) == 0x34 && offsetof(SecondStripSource, left_width) == 0x24 &&
              offsetof(SecondStripSource, right_width) == 0x2c), "");
NR_ASSERT_LAYOUT_32((sizeof(StripVertex) == 0x18 && offsetof(StripVertex, diffuse) == 0x0c &&
              offsetof(StripVertex, u) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(DxgVertexBounds) == 0x1c && offsetof(DxgVertexBounds, valid) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(StripPiece) == 0x30 && offsetof(StripPiece, bounds) == 4 &&
              offsetof(StripPiece, vertex_count) == 0x20 && offsetof(StripPiece, vertices) == 0x24 &&
              offsetof(StripPiece, next) == 0x28 && offsetof(StripPiece, reader) == 0x2c), "");
NR_ASSERT_LAYOUT_32((sizeof(StripIndexNode) == 0x48 && offsetof(StripIndexNode, bounds) == 4 &&
              offsetof(StripIndexNode, is_leaf) == 0x3c && offsetof(StripIndexNode, children) == 0x40), "");

template<class T>
T read_field(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof value);
    return value;
}

template<class T>
void write_field(void* object, std::size_t offset, T value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof value);
}

template<class T>
T* allocate(Word count = 1, Word seed = 0) {
    auto* storage = reinterpret_cast<void*>(static_cast<std::uintptr_t>(seed));
    return _memAlloc(&storage, count * sizeof(T)) ? static_cast<T*>(storage) : nullptr;
}

void delete_scene_object(void* object) {
    if (object) read_field<const Delete*>(object, 0)[0](object, nullptr, 1);
}

struct ArchiveTable {
    void (__fastcall* retain)(Byte*);
    Byte (__fastcall* release)(Byte*);
};

Byte* archive_interface(void* reader) { return static_cast<Byte*>(reader) + 8; }

void retain_reader(void* reader) {
    auto* const archive = archive_interface(reader);
    read_field<const ArchiveTable*>(archive, 0)->retain(archive);
}

void release_reader(void* reader) {
    auto* const archive = archive_interface(reader);
    read_field<const ArchiveTable*>(archive, 0)->release(archive);
}

// 1004A3F0 / 1004A460: pieces own their next piece, vertex bank, and reader reference.
void* __fastcall delete_first_piece_1004a3f0(void*, void*, Word);
void* __fastcall delete_second_piece_1004a460(void*, void*, Word);
const Delete first_piece_table_1009a924[]{delete_first_piece_1004a3f0};
const Delete second_piece_table_1009a930[]{delete_second_piece_1004a460};

void* delete_piece(StripPiece* piece, Word flags, const Delete* table) {
    piece->table = table;
    delete_scene_object(piece->next);
    piece->next = nullptr;
    if (piece->vertices) _memFree(piece->vertices);
    piece->vertices = nullptr;
    if (piece->reader) release_reader(piece->reader);
    piece->reader = nullptr;
    if (flags & 1) _memFree(piece);
    return piece;
}

void* __fastcall delete_first_piece_1004a3f0(void* piece, void*, Word flags) {
    return delete_piece(static_cast<StripPiece*>(piece), flags, first_piece_table_1009a924);
}

void* __fastcall delete_second_piece_1004a460(void* piece, void*, Word flags) {
    return delete_piece(static_cast<StripPiece*>(piece), flags, second_piece_table_1009a930);
}

// 1005F510 / 1005F570: only internal nodes own their children. Leaves borrow pieces.
void* __fastcall delete_first_index_1005f510(void*, void*, Word);
void* __fastcall delete_second_index_1005f570(void*, void*, Word);
const Delete first_index_table_1009adbc[]{delete_first_index_1005f510};
const Delete second_index_table_1009adc0[]{delete_second_index_1005f570};

void* delete_index_node(StripIndexNode* node, Word flags, const Delete* table) {
    node->table = table;
    for (unsigned side = 0; side < 2; ++side) {
        if (!node->is_leaf[side]) delete_scene_object(node->children[side]);
        node->is_leaf[side] = 1;
        node->children[side] = nullptr;
    }
    if (flags & 1) _memFree(node);
    return node;
}

void* __fastcall delete_first_index_1005f510(void* node, void*, Word flags) {
    return delete_index_node(static_cast<StripIndexNode*>(node), flags, first_index_table_1009adbc);
}

void* __fastcall delete_second_index_1005f570(void* node, void*, Word flags) {
    return delete_index_node(static_cast<StripIndexNode*>(node), flags, second_index_table_1009adc0);
}

struct StripSceneSlots {
    std::size_t chain;
    std::size_t index;
    const Delete* piece_table;
    const Delete* index_table;
};

constexpr StripSceneSlots first_slots{0x23fd1, 0x2409a, first_piece_table_1009a924, first_index_table_1009adbc};
constexpr StripSceneSlots second_slots{0x23fd5, 0x2409e, second_piece_table_1009a930, second_index_table_1009adc0};

// 1005E8D0 / 1005EB50. The padding after the validity and leaf bytes is untouched.
StripIndexNode* allocate_index_node(const Delete* table, Word seed = 0) {
    auto* const storage = allocate<StripIndexNode>(1, seed);
    if (!storage) return nullptr;
    auto* const node = ::new (storage) StripIndexNode;
    for (auto& bounds : node->bounds) {
        for (auto& axis : bounds.minimum) axis = 0;
        for (auto& axis : bounds.maximum) axis = 0;
        bounds.valid = 0;
    }
    node->is_leaf[0] = node->is_leaf[1] = 1;
    node->table = table;
    node->children[0] = node->children[1] = nullptr;
    return node;
}

// 1005E920 / 1005EBA0 and the inlined root split. No spatial sort occurs.
bool split_index(StripIndexNode& node, Count count, StripPiece* const* pieces,
                 const DxgVertexBounds* const* bounds, bool root) {
    const Count left_count = count / 2;
    node.bounds[0].valid = node.bounds[1].valid = 0;
    for (unsigned side = 0; side < 2; ++side) {
        if (side && count == 1) {
            node.children[side] = nullptr;
            node.is_leaf[side] = 1;
            break;
        }
        const Count start = side ? left_count : 0;
        const Count child_count = side ? count - left_count : left_count;
        if (child_count <= 1) {
            node.is_leaf[side] = 1;
            std::memcpy(&node.bounds[side], bounds[start], sizeof(DxgVertexBounds));
            node.children[side] = pieces[start];
            continue;
        }

        node.is_leaf[side] = 0;
        // 10001020 seeds the root's child allocations with the requested size.
        // The recursive right split uses the original count word as its output slot.
        const auto seed = root ? static_cast<Word>(sizeof(StripIndexNode)) : (side ? static_cast<Word>(count) : 0u);
        auto* const child = allocate_index_node(node.table, seed);
        node.children[side] = child;
        if (!child || !split_index(*child, child_count, pieces + start, bounds + start, false)) return false;
        merge_dxg_bounds_10026970(&node.bounds[side], nullptr, &child->bounds[0]);
        merge_dxg_bounds_10026970(&node.bounds[side], nullptr, &child->bounds[1]);
    }
    return true;
}

Word rebuild_strip_index(void* scene, const StripSceneSlots& slots) {
    delete_scene_object(read_field<StripIndexNode*>(scene, slots.index));
    auto* piece = read_field<StripPiece*>(scene, slots.chain);
    write_field<StripIndexNode*>(scene, slots.index, nullptr);
    Count count = 0;
    for (; piece; piece = piece->next) ++count;
    if (count <= 0) return 1;

    auto* const root = allocate_index_node(slots.index_table);
    write_field(scene, slots.index, root);
    if (!root) return 0;

    auto** const pieces = allocate<StripPiece*>(static_cast<Word>(count));
    auto** const bounds = allocate<const DxgVertexBounds*>(static_cast<Word>(count));
    bool built = false;
    if (pieces && bounds) {
        piece = read_field<StripPiece*>(scene, slots.chain);
        for (Count i = 0; i < count; ++i) {
            pieces[i] = piece;
            bounds[i] = &piece->bounds;
            piece = piece->next;
        }
        built = split_index(*root, count, pieces, bounds, true);
    }
    if (pieces) _memFree(pieces);
    if (bounds) _memFree(bounds);
    if (built) return 1;

    delete_scene_object(root);
    write_field<StripIndexNode*>(scene, slots.index, nullptr);
    return 0;
}

using PlacePoint = Word (__cdecl*)(float*, float*, float*, float*, float*, float*, float*,
                                  float*, float*, float*, float*, float, float, Word);

Word place_point(float (&point)[3], float& scratch, float* extra, float station, float lateral, Word token) {
    const auto place = read_field<PlacePoint>(dxg_active_renderer_100b5aa0, 8);
    return place(&point[0], &point[1], &point[2], &scratch,
                 extra ? &extra[0] : &scratch, extra ? &extra[1] : &scratch, extra ? &extra[2] : &scratch,
                 &scratch, &scratch, &scratch, &scratch, station, lateral, token);
}

float spill_float(long double value) {
    float result;
    nr2003::core::binding_store_float(&result, value);
    return result;
}

Word color_byte(long double value) {
    return static_cast<Word>(truncate_10085ce4(value * 255.0L)) & 0xffu;
}

float second_v_step(Count steps) {
    const auto width = spill_float(steps);
    // Both floor calls at 1004036B/10040392 have positive, bounded inputs.
    // The second floors the rounded input, so keep that float store.
    const auto turns = static_cast<Count>(spill_float(static_cast<long double>(steps) * 0.25f + 0.5f));
    return spill_float(static_cast<long double>(turns > 1 ? turns : 1) / width);
}

Word second_diffuse(long double green) {
    const auto red = 1.0L - green;
    const auto green_single = spill_float(green);
    const auto length = __builtin_sqrtl(red * red + green * green_single);
    const auto inverse = 1.0L / length;
    const auto inverse_single = spill_float(inverse);
    const auto red_byte = color_byte(inverse * red);
    const auto green_byte = color_byte(static_cast<long double>(inverse_single) * green_single);
    return 0xff000000u | (red_byte << 16) | (green_byte << 8);
}
} // namespace

// 1005BB70 / 1005BE90 rebuild the two scene indexes from the published chains.
Word __fastcall rebuild_dxg_track_first_strip_index_1005bb70(void* scene) {
    return rebuild_strip_index(scene, first_slots);
}

Word __fastcall rebuild_dxg_track_second_strip_index_1005be90(void* scene) {
    return rebuild_strip_index(scene, second_slots);
}

namespace {
// The two providers do not access the compiled track passed in ECX.
template<StripKind Kind, class Source>
Word compile_strips(const Source* source) {
    if (!source) return 1;
    const auto& common = source->common;
    if (!common.appearance) return 0;
    auto* const reader = acquire_dxg_resource_reader_10007060(common.appearance, 1, 0);
    const auto total = static_cast<Count>(static_cast<Word>(common.sample_count) - 2u);
    if (!reader) return 0;

    constexpr bool second = Kind == StripKind::second;
    const auto& slots = second ? second_slots : first_slots;
    const auto limit_word = static_cast<Count>(static_cast<Word>(truncate_10085ce4(100.0L / common.sample_spacing)));
    const Count limit = limit_word < 1 ? 1 : limit_word;
    Count sample = 0;
    Word token = 0;
    StripPiece* head = nullptr;
    DxgVertexBounds bounds;
    for (auto& axis : bounds.minimum) axis = 0;
    for (auto& axis : bounds.maximum) axis = 0;
    float scratch;
    float extra[2][3];
    for (Count remaining = total; remaining > 0;) {
        Count steps = limit < remaining ? limit : remaining;
        remaining -= steps;
        if (remaining < 4) {
            steps += remaining;
            remaining = 0;
        }
        const auto rows = static_cast<Count>(static_cast<Word>(steps) + 1u);
        const auto vertex_count = static_cast<Word>(rows) * 2u;
        auto* const vertices = allocate<StripVertex>(vertex_count);
        // 1003FF6F / 10040320 return directly here, without releasing reader or head.
        if (!vertices) return 0;
        bounds.valid = 0;

        float v = 0;
        float v_step = 0;
        if constexpr (second) v_step = second_v_step(steps);
        for (Count row = 0; row < rows; ++row) {
            const auto station = spill_float(static_cast<long double>(common.sample_spacing) * sample);
            auto& left = vertices[static_cast<Word>(row) * 2u];
            auto& right = vertices[static_cast<Word>(row) * 2u + 1u];
            float left_lateral;
            float right_lateral;
            if constexpr (second) {
                left.diffuse = right.diffuse = second_diffuse(source->blend[sample]);
                left.v = right.v = v;
                v = spill_float(static_cast<long double>(v_step) + v);
                left_lateral = spill_float(static_cast<long double>(common.center[sample]) + source->left_width);
                right_lateral = spill_float(static_cast<long double>(common.center[sample]) - source->right_width);
            } else {
                left.diffuse = right.diffuse = color_byte(source->alpha[sample]) << 24;
                left.v = right.v = spill_float(source->v[sample]);
                left_lateral = spill_float(static_cast<long double>(source->left_width[sample]) + common.center[sample]);
                right_lateral = spill_float(static_cast<long double>(common.center[sample]) - source->right_width[sample]);
            }
            left.u = 0;
            right.u = 1;
            float positions[2][3];
            token = place_point(positions[0], scratch, second ? nullptr : extra[0], station, left_lateral, token);
            token = place_point(positions[1], scratch, second ? nullptr : extra[1], station, right_lateral, token);
            include_dxg_vertex_bound_10026a40(&bounds, positions[0]);
            include_dxg_vertex_bound_10026a40(&bounds, positions[1]);
            std::memcpy(left.position, positions[0], sizeof left.position);
            std::memcpy(right.position, positions[1], sizeof right.position);
            if (++sample >= total) sample = 0;
        }
        --sample; // Adjacent pieces share their boundary row.

        auto* const storage = allocate<StripPiece>();
        if (!storage) {
            // 100401DB / 1004063C discard the built chain, but not this unadopted bank.
            release_reader(reader);
            delete_scene_object(head);
            return 0;
        }
        auto* const piece = ::new (storage) StripPiece;
        std::memcpy(&piece->bounds, &bounds, sizeof bounds);
        piece->vertex_count = vertex_count;
        piece->next = head;
        piece->reader = reader;
        piece->vertices = vertices;
        piece->table = slots.piece_table;
        retain_reader(reader);
        head = piece;
    }

    release_reader(reader);
    auto* const scene = dxg_light_scene_100c58a0;
    write_field(scene, slots.chain, head);
    // A failed index allocation clears the index but does not undo the published chain.
    if constexpr (second) rebuild_dxg_track_second_strip_index_1005be90(scene);
    else rebuild_dxg_track_first_strip_index_1005bb70(scene);
    return 1;
}
} // namespace

Word __fastcall compile_dxg_track_first_strips_1003fe70(void*, void*, void* source) {
    return compile_strips<StripKind::first>(static_cast<const FirstStripSource*>(source));
}

Word __fastcall compile_dxg_track_second_strips_10040230(void*, void*, void* source) {
    return compile_strips<StripKind::second>(static_cast<const SecondStripSource*>(source));
}

} // namespace nr::graphics
