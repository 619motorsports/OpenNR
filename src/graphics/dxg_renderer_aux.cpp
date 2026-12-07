#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"

#include "runtime/rts_startup.h"

#include <cstring>

namespace nr::graphics {

namespace {

using Byte = std::uint8_t;
using Half = std::uint16_t;
using Word = std::uint32_t;
using Count = std::int32_t;

constexpr std::size_t vertexData = 0x1004;
constexpr std::size_t vertexCapacity = 0x1008;
constexpr std::size_t cornerData = 0x100c;
constexpr std::size_t cornerCount = 0x1010;
constexpr std::size_t buckets = 0x1014;
constexpr std::size_t edgeData = 0x1d14;
constexpr std::size_t edgeCount = 0x1d18;
constexpr std::size_t matrix = 0x1d1c;
constexpr std::size_t flag = 0x1d5c;
constexpr std::size_t vertexStride = 16;
constexpr std::size_t cornerStride = 4;
constexpr std::size_t edgeStride = 13;
constexpr std::size_t bucketCount = 256;
constexpr Half noCorner = 0xffff;
constexpr Word noEdge = 0xffffffffu;

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(float) == 4), "");
static_assert(buckets + bucketCount * edgeStride == edgeData);
NR_ASSERT_LAYOUT_32((matrix + 16 * sizeof(Word) == flag), "");

template<class T>
T load(const void* address) {
    T value;
    std::memcpy(&value, address, sizeof(value));
    return value;
}

template<class T>
void store(void* address, T value) {
    std::memcpy(address, &value, sizeof(value));
}

Byte* __cdecl allocate_bytes(Word size) {
    void* data;
    return ::_memAlloc(&data, size) != 0 ? static_cast<Byte*>(data) : nullptr;
}

// 10010F50. Positive counts require storage from the allocator.
void __fastcall initialize_aux_10010f50(Byte* aux, void*, Word vertices) {
    store(aux + vertexCapacity, vertices);
    store(aux + cornerCount, Word{0});
    store(aux + edgeCount, Word{0});

    auto* vertex = allocate_bytes(vertices * 16u);
    if (vertex && static_cast<Count>(vertices - 1u) >= 0) {
        auto* record = vertex;
        for (Word i = 0; i < vertices; ++i, record += vertexStride) {
            std::memset(record, 0, 3 * sizeof(Word));
        }
    }
    store(aux + vertexData, vertex);
    if (static_cast<Count>(vertices) > 0) {
        auto* record = vertex;
        for (Word i = 0; i < vertices; ++i, record += vertexStride) store(record + 12, noCorner);
    }

    store(aux + cornerData, allocate_bytes(vertices * 36u));
    const Word edges = vertices * 9u;
    auto* edge = allocate_bytes(edges * 13u);
    store(aux + edgeData, edge);
    for (Count remaining = static_cast<Count>(edges); remaining > 0; --remaining, edge += edgeStride) {
        store(edge, noCorner);
        store(edge + 2, noCorner);
        store(edge + 4, noEdge);
        store(edge + 8, noEdge);
        edge[12] = 0;
    }
    auto* bucket = aux + buckets;
    for (std::size_t i = 0; i < bucketCount; ++i, bucket += edgeStride) {
        store(bucket, noEdge);
        store(bucket + 4, noEdge);
    }
}

void __fastcall release_aux_10011050(const Byte* aux) {
    if (auto* vertex = load<Byte*>(aux + vertexData)) ::_memFree(vertex);
    if (auto* corner = load<Byte*>(aux + cornerData)) ::_memFree(corner);
    if (auto* edge = load<Byte*>(aux + edgeData)) ::_memFree(edge);
}

Word __fastcall count_corners_10011090(const Byte* aux) {
    return load<Word>(aux + cornerCount);
}

using VisitCorner = void (__thiscall*)(void*, Word, Word, Word, Word);

void visit_corner(void* receiver, Word corner, const Byte* a, const Byte* b, const Byte* c) {
    const auto* table = load<const Byte*>(receiver);
    load<VisitCorner>(table)(receiver, corner, load<Half>(a), load<Half>(b), load<Half>(c));
}

void __fastcall visit_aux_corners_100110a0(const Byte* aux, void*, void* receiver) {
    auto* corner = load<const Byte*>(aux + cornerData);
    for (Count i = 0; i < load<Count>(aux + cornerCount); i += 3, corner += 3 * cornerStride) {
        const auto* next = corner + cornerStride;
        const auto* last = corner + 2 * cornerStride;
        visit_corner(receiver, i, corner, next, last);
        visit_corner(receiver, i + 1, next, last, corner);
        visit_corner(receiver, i + 2, last, corner, next);
    }
}

Count __fastcall list_vertex_corners_10011130(const Byte* aux, void*, Word vertex, Byte* out, Count limit) {
    const auto* vertices = load<const Byte*>(aux + vertexData);
    auto index = load<Half>(vertices + vertex * vertexStride + 12);
    if (index == noCorner || limit <= 0) return 0;

    const auto* corners = load<const Byte*>(aux + cornerData);
    Count size = 0;
    do {
        store(out + size * sizeof(Word), Word{index});
        ++size;
        index = load<Half>(corners + index * cornerStride + 2);
    } while (index != noCorner && size < limit);
    return size;
}

// 10011310. Link the corner at the head of its vertex list.
Word append_corner(Byte* aux, const Byte* input) {
    auto* vertex = load<Byte*>(aux + vertexData) + load<Word>(input) * vertexStride;
    const auto index = load<Word>(aux + cornerCount);
    auto* link = load<Byte*>(aux + cornerData) + index * cornerStride;
    store(link + 2, load<Half>(vertex + 12));
    store(vertex + 12, static_cast<Half>(index));
    store(link, load<Half>(input));
    store(vertex, load<Word>(input + 4));
    const auto y = load<Word>(input + 8);
    const auto z = load<Word>(input + 12);
    store(vertex + 4, y);
    store(vertex + 8, z);
    store(aux + cornerCount, index + 1u);
    return index;
}

struct CornerPositions {
    const Byte* vertices;
    const Byte* corners;

    const Byte* operator[](Word index) const {
        return vertices + load<Half>(corners + index * cornerStride) * vertexStride;
    }
};

CornerPositions corner_positions(const Byte* aux) {
    return {load<const Byte*>(aux + vertexData), load<const Byte*>(aux + cornerData)};
}

template<class T>
T* edge_head(T* aux, const Byte* first, const Byte* second) {
    Word hash = 0;
    for (std::size_t i = 0; i < 3 * sizeof(Word); i += sizeof(Word)) {
        hash ^= load<Word>(first + i) ^ load<Word>(second + i);
    }
    hash ^= hash >> 16;
    hash ^= hash >> 8;
    return aux + buckets + static_cast<Byte>(hash) * edgeStride + 4;
}

// 10011370. Prepend the edge without sorting or deduplicating the endpoints.
void prepend_edge(Byte* aux, Word first, Word second) {
    const auto positions = corner_positions(aux);
    auto* head = edge_head(aux, positions[first], positions[second]);
    auto* edges = load<Byte*>(aux + edgeData);
    const auto index = load<Word>(aux + edgeCount);
    auto* entry = edges + index * edgeStride;
    store(entry, static_cast<Half>(first));
    store(entry + 2, static_cast<Half>(second));
    const auto oldHead = load<Word>(head);
    if (oldHead != noEdge) store(edges + oldHead * edgeStride + 8, index);
    store(entry + 4, oldHead);
    store(head, index);
    store(aux + edgeCount, index + 1u);
}

bool __fastcall add_aux_triangle_10011180(Byte* aux, void*, Byte* triangle) {
    for (std::size_t i = 0; i < 3; ++i) {
        store(triangle + 0x30 + i * sizeof(Word), append_corner(aux, triangle + 0x10 * i));
    }
    prepend_edge(aux, load<Word>(triangle + 0x30), load<Word>(triangle + 0x34));
    prepend_edge(aux, load<Word>(triangle + 0x34), load<Word>(triangle + 0x38));
    prepend_edge(aux, load<Word>(triangle + 0x38), load<Word>(triangle + 0x30));
    return true;
}

bool equal_position(const Byte* a, const Byte* b) {
    return load<float>(a) == load<float>(b)
        && load<float>(a + 4) == load<float>(b + 4)
        && load<float>(a + 8) == load<float>(b + 8);
}

// 10011430. Ignore the original pair even when it appears in the opposite order.
bool match_other_edge(const CornerPositions& positions, const Byte* entry, Word first, Word second,
                      const Byte* firstPosition, const Byte* secondPosition, bool& reversed) {
    const Word a = load<Half>(entry);
    const Word b = load<Half>(entry + 2);
    if ((a == first && b == second) || (a == second && b == first)) return false;

    const auto* aPosition = positions[a];
    const auto* bPosition = positions[b];
    if (equal_position(aPosition, firstPosition) && equal_position(bPosition, secondPosition)) {
        reversed = false;
        return true;
    }
    if (equal_position(bPosition, firstPosition) && equal_position(aPosition, secondPosition)) {
        reversed = true;
        return true;
    }
    return false;
}

bool __fastcall find_other_edge_100111f0(const Byte* aux, void*, Word first, Word second,
                                         void* outFirst, void* outSecond) {
    const auto positions = corner_positions(aux);
    const auto* firstPosition = positions[first];
    const auto* secondPosition = positions[second];
    auto index = load<Word>(edge_head(aux, firstPosition, secondPosition));
    if (index == noEdge) return false;

    const auto* edges = load<const Byte*>(aux + edgeData);
    do {
        const auto* entry = edges + index * edgeStride;
        bool reversed;
        if (match_other_edge(positions, entry, first, second, firstPosition, secondPosition, reversed)) {
            store(outFirst, Word{load<Half>(entry + (reversed ? 2 : 0))});
            store(outSecond, Word{load<Half>(entry + (reversed ? 0 : 2))});
            return true;
        }
        index = load<Word>(entry + 4);
    } while (index != noEdge);
    return false;
}

void __fastcall set_aux_flag_10010d80(Byte* aux, void*, Byte value) {
    aux[flag] = value;
}

Byte __fastcall get_aux_flag_10010d90(const Byte* aux) {
    return aux[flag];
}

// 10061410. Copy in ascending word order, including when the ranges overlap.
void* assign_matrix(void* destination, const void* source) {
    auto* out = static_cast<Byte*>(destination);
    const auto* in = static_cast<const Byte*>(source);
    for (std::size_t offset = 0; offset < 16 * sizeof(Word); offset += sizeof(Word)) {
        store(out + offset, load<Word>(in + offset));
    }
    return destination;
}

void* __fastcall set_aux_matrix_10010da0(Byte* aux, void*, const void* source) {
    return assign_matrix(aux + matrix, source);
}

void* __fastcall get_aux_matrix_10010db0(const Byte* aux, void*, void* destination) {
    return assign_matrix(destination, aux + matrix);
}

template<class T>
T* find_exact_edge(T* aux, Word first, Word second) {
    const auto positions = corner_positions(aux);
    auto index = load<Word>(edge_head(aux, positions[first], positions[second]));
    if (index == noEdge) return nullptr;

    auto* edges = load<T*>(aux + edgeData);
    do {
        auto* entry = edges + index * edgeStride;
        const Word a = load<Half>(entry);
        const Word b = load<Half>(entry + 2);
        if ((a == first && b == second) || (a == second && b == first)) return entry;
        index = load<Word>(entry + 4);
    } while (index != noEdge);
    return nullptr;
}

Byte __fastcall get_edge_mark_10010dd0(const Byte* aux, void*, Word first, Word second) {
    const auto* entry = find_exact_edge(aux, first, second);
    return entry ? entry[12] : Byte{0};
}

void __fastcall mark_edge_10010e90(Byte* aux, void*, Word first, Word second) {
    if (auto* entry = find_exact_edge(aux, first, second)) entry[12] = 1;
}

} // namespace

#define DXG_SLOT(name) reinterpret_cast<DxgRendererSlot>(name)

const DxgRendererDispatch<13> dxg_renderer_aux_table_100974dc{{
    DXG_SLOT(initialize_aux_10010f50),
    DXG_SLOT(release_aux_10011050),
    DXG_SLOT(count_corners_10011090),
    DXG_SLOT(visit_aux_corners_100110a0),
    DXG_SLOT(list_vertex_corners_10011130),
    DXG_SLOT(add_aux_triangle_10011180),
    DXG_SLOT(find_other_edge_100111f0),
    DXG_SLOT(set_aux_flag_10010d80),
    DXG_SLOT(get_aux_flag_10010d90),
    DXG_SLOT(set_aux_matrix_10010da0),
    DXG_SLOT(get_aux_matrix_10010db0),
    DXG_SLOT(get_edge_mark_10010dd0),
    DXG_SLOT(mark_edge_10010e90),
}};

#undef DXG_SLOT

} // namespace nr::graphics
