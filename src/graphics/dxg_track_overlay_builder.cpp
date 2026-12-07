#include "../platform/msvc_alias.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {

void** __fastcall insert_dxg_track_event_1004a780(void*, void*, void**, const void*);
void __fastcall release_dxg_track_event_tree_1004a9b0(void*, void*, void*);
void* __cdecl dxg_track_sample_list_allocator_100dc190();
void* __cdecl dxg_track_component_list_allocator_100dc1a0();
void __cdecl dxg_empty_exit_callback_10027a00();
int __cdecl dxg_crt_atexit_10085ca3(void (__cdecl*)());
void __fastcall retain_node_archive_1004a690(std::uint8_t*);
void* __cdecl acquire_dxg_resource_reader_10007060(void*, std::uint32_t, std::uint32_t);
std::uint8_t __cdecl release_node_100073d0(void*);
void* __fastcall construct_dxg_track_component_10045c70(void*, void*, void*, void*, void*);
void __fastcall clear_component_10045ea0(void*);
void __fastcall clear_resource_row_10044680(void*);

// These sample-record constructors own the rendering tables and their interpolation state.
void* __fastcall construct_dxg_overlay_sample_100437f0(void*, void*, std::uint8_t, double, double,
    const void*, void*, void*, void*, void*, void*, std::int32_t, std::int32_t, double, double, void*);
void* __fastcall construct_dxg_overlay_sample_10043b50(void*, void*, std::uint8_t, double, double,
    const void*, void*, void*, void*, void*, void*, std::int32_t, std::int32_t, double, double, void*);
void* __fastcall construct_dxg_overlay_sample_10044210(void*, void*, double, double, std::uint8_t, double,
    double, const void*, void*, void*, void*, void*, void*, std::int32_t, std::int32_t, double, double, void*);
void* __fastcall construct_dxg_overlay_sample_100442a0(void*, void*, double, double, std::uint8_t, double,
    double, const void*, void*, void*, void*, void*, void*, std::int32_t, std::int32_t, double, double, void*);

namespace {

using Byte = std::uint8_t;
using Count = std::int32_t;
using Word = std::uint32_t;
using Real = long double;

struct ListLinks { ListLinks* previous; ListLinks* next; };
struct ListNode { ListLinks links; void* value; };
struct List { ListLinks sentinel; Count count; void* allocator; };
struct TreeLinks { Word color; TreeLinks* parent; TreeLinks* left; TreeLinks* right; };
struct Tree { Count count; TreeLinks sentinel; };
struct ProfilePoint { float x, y, distance; };
struct Builder;
struct ProfileMix { const void* const* table; Builder* owner; };

constexpr Count left = 0;
constexpr Count center = 1;
constexpr Count right = 2;
constexpr Count done = 5;
constexpr int piece_size = 0x53a;

struct Builder {
    const void* source;
    List samples, low_components, high_components, low_edges, high_edges;
    Count piece_index, piece_count;
    Tree events;
    TreeLinks* current;
    ListLinks* previous_sample;
    ListLinks* current_sample;
    Count lane;
    ProfilePoint* points;
    float* low_mix;
    float* high_mix;
    Count profile_index;
    float low_boundary, high_boundary;
    ProfileMix mix;
    void* association;
};

NR_ASSERT_LAYOUT_32((sizeof(List) == 0x10 && sizeof(ListNode) == 0xc), "");
NR_ASSERT_LAYOUT_32((offsetof(List, count) == 8 && offsetof(ListNode, value) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(Tree) == 0x14 && sizeof(ProfilePoint) == 0xc), "");
NR_ASSERT_LAYOUT_32((offsetof(Builder, samples) == 0x04 && offsetof(Builder, low_components) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(Builder, high_components) == 0x24 && offsetof(Builder, low_edges) == 0x34), "");
NR_ASSERT_LAYOUT_32((offsetof(Builder, high_edges) == 0x44 && offsetof(Builder, piece_index) == 0x54), "");
NR_ASSERT_LAYOUT_32((offsetof(Builder, events) == 0x5c && offsetof(Builder, current) == 0x70), "");
NR_ASSERT_LAYOUT_32((offsetof(Builder, lane) == 0x7c && offsetof(Builder, points) == 0x80), "");
NR_ASSERT_LAYOUT_32((offsetof(Builder, profile_index) == 0x8c && offsetof(Builder, mix) == 0x98), "");
NR_ASSERT_LAYOUT_32((offsetof(Builder, association) == 0xa0 && sizeof(Builder) == 0xa4), "");

#pragma pack(push, 4)
struct EventPayload { double station; void* descriptor; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(EventPayload) == 0xc), "");

Byte* bytes(void* p) { return static_cast<Byte*>(p); }
template<class T> T get(const void* p, int offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(p) + offset, sizeof value);
    return value;
}
template<class T> void store(void* p, int offset, T value) {
    std::memcpy(bytes(p) + offset, &value, sizeof value);
}
void* pointer(const void* p, int offset) { return get<void*>(p, offset); }
double wide(const void* p, int offset) { return get<double>(p, offset); }
float scalar(const void* p, int offset) { return get<float>(p, offset); }
Count number(const void* p, int offset) { return get<Count>(p, offset); }

void* allocate(Word size) {
    void* storage;
    return ::_memAlloc(&storage, size) != 0 ? storage : nullptr;
}

Byte edge_allocator_initialized_100dc171;
alignas(4) Byte edge_allocator_100dc180[12];
void* edge_allocator() {
    if ((edge_allocator_initialized_100dc171 & 1) == 0) {
        edge_allocator_initialized_100dc171 |= 1;
        dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
    }
    return edge_allocator_100dc180;
}

void initialize_list(List& list, void* (*allocator)()) {
    list.sentinel = {&list.sentinel, &list.sentinel};
    list.count = 0;
    list.allocator = allocator();
}

// 1005F870 / 1005E080: the sentinel is embedded; only 12-byte link/payload nodes are freed.
ListLinks* insert(List& list, ListLinks* position, void* value) {
    auto* storage = allocate(sizeof(ListNode));
    if (!storage) return &list.sentinel;
    auto* node = ::new (storage) ListNode{{position->previous, position}, value};
    position->previous->next = &node->links;
    position->previous = &node->links;
    ++list.count;
    return &node->links;
}

ListLinks* erase(List& count_owner, ListLinks* node) {
    if (node == &count_owner.sentinel || count_owner.count == 0) return node;
    auto* next = node->next;
    node->previous->next = next;
    next->previous = node->previous;
    node->next = nullptr;
    node->previous = nullptr;
    ::_memFree(node);
    --count_owner.count;
    return next;
}

void* payload(ListLinks* node) { return reinterpret_cast<ListNode*>(node)->value; }

using DestroyPayload = void (__fastcall*)(void*);
void clear_list(List& list, List& count_owner, bool free_payload, DestroyPayload destroy = nullptr) {
    for (auto* node = list.sentinel.next; node != &list.sentinel; node = erase(count_owner, node)) {
        if (free_payload) {
            if (auto* value = payload(node)) {
                if (destroy) destroy(value);
                ::_memFree(value);
            }
        }
    }
}

TreeLinks* extreme(TreeLinks* node, bool forward) {
    while (auto* child = forward ? node->left : node->right) node = child;
    return node;
}

TreeLinks* step(TreeLinks* node, bool forward) {
    if (auto* child = forward ? node->right : node->left) return extreme(child, forward);
    auto* parent = node->parent;
    while (node == (forward ? parent->right : parent->left)) {
        node = parent;
        parent = node->parent;
    }
    return parent;
}

void* descriptor_value(TreeLinks* node, int slot) {
    using Getter = void* (__fastcall*)(void*);
    auto* descriptor = pointer(node, 0x18);
    return get<Getter>(pointer(descriptor, 0), slot)(descriptor);
}

void* current_overlay(Builder& builder) { return descriptor_value(builder.current, 0x20); }

// 10049260; constructor seeds the iterator to begin(), and build advances before testing.
bool next_overlay(Builder& builder) {
    auto* end = &builder.events.sentinel;
    if (builder.current != end) builder.current = step(builder.current, true);
    while (builder.current != end && descriptor_value(builder.current, 0x18))
        builder.current = step(builder.current, true);
    return builder.current != end;
}

// 10049390 / 100492F0: search one direction first, then fall back to the other.
TreeLinks* neighboring_section(Builder& builder, bool forward) {
    auto* end = &builder.events.sentinel;
    for (auto* node = builder.current; node != end; node = step(node, forward))
        if (descriptor_value(node, 0x18)) return node;
    for (auto* node = builder.current; node != end; node = step(node, !forward))
        if (descriptor_value(node, 0x18)) return node;
    return end;
}

Byte* pieces(void* overlay) { return get<Byte*>(overlay, 0x5d); }
Byte* current_piece(Builder& builder, void* overlay) { return pieces(overlay) + builder.piece_index * piece_size; }
Count profile_count(const void* overlay) {
    const auto* profile = pointer(overlay, 0x4d);
    return profile ? number(profile, 4) : 0;
}

// 10049430
Count advance_lane(Builder& builder, Count& index) {
    auto* overlay = current_overlay(builder);
    auto* piece = current_piece(builder, overlay);
    switch (builder.lane) {
    case done:
        if (pointer(piece, 0)) { index = -1; return left; }
        [[fallthrough]];
    case left:
        if (const auto count = profile_count(overlay); count && index < count - 1) {
            ++index;
            return left;
        }
        if (pointer(piece, 4)) { index = 0; return center; }
        [[fallthrough]];
    case center:
        if (pointer(piece, 8)) {
            if (const auto count = profile_count(overlay)) index = count - 1;
            return right;
        }
        [[fallthrough]];
    case right:
        if (profile_count(overlay) && index >= -1) { --index; return right; }
        [[fallthrough]];
    default:
        return done;
    }
}

// 100471B0, slot zero of the two-entry profile callback at 1009AAC4.
void __fastcall write_profile_mix(ProfileMix* mix, void*, void* sample, Count, Count) {
    if (!mix->owner) return;
    if (auto* overlay = current_overlay(*mix->owner)) {
        auto& builder = *mix->owner;
        const auto index = builder.profile_index;
        if (index >= number(pointer(overlay, 0x4d), 4)) return;
        if (index >= 0) {
            const auto first = builder.low_mix[index];
            store(sample, 0xc, builder.high_mix[index] - first);
            store(sample, 8, first);
        } else {
            store(sample, 8, builder.low_boundary);
            store(sample, 0xc, builder.high_boundary - builder.low_boundary);
        }
    }
}

const void* const profile_table_1009aac4[] = {
    reinterpret_cast<const void*>(write_profile_mix),
    reinterpret_cast<const void*>(retain_node_archive_1004a690),
};

// 10047230 is only called for the two outer lanes.
void set_profile_controls(void* controls, bool reverse, float low, float high) {
    const float forward_values[] = {1.0f, 1.0f, high, low};
    const float reverse_values[] = {low, high, 1.0f, 1.0f};
    const auto* values = reverse ? reverse_values : forward_values;
    double* rows[] = {get<double*>(controls, 0x08), get<double*>(controls, 0x18),
        get<double*>(controls, 0x28), get<double*>(controls, 0x38),
        get<double*>(controls, 0x48), get<double*>(controls, 0x58)};
    for (int i = 0; i != 4; ++i)
        for (auto* row : rows)
            if (row) row[i] = values[i];
}

template<class T> void resize_profile(T*& data, Word count) {
    if (data) ::_memFree(data);
    data = static_cast<T*>(allocate(count * sizeof(T)));
}

// 10047350: evaluate the cubic profile and normalize its two sets of blend coefficients.
void prepare_profile(Builder& builder, void* overlay) {
    auto* profile = pointer(overlay, 0x4d);
    if (!profile || number(profile, 4) <= 0) return;
    resize_profile(builder.points, static_cast<Word>(number(pointer(overlay, 0x4d), 4)));
    resize_profile(builder.low_mix, static_cast<Word>(number(pointer(overlay, 0x4d), 4)));
    resize_profile(builder.high_mix, static_cast<Word>(number(pointer(overlay, 0x4d), 4)));
    auto* points = builder.points;
    if (!points) return;
    profile = pointer(overlay, 0x4d);
    const Count count = number(profile, 4);
    float maximum = 0.0f;
    for (Count i = 0; i < count; ++i) {
        const float phase = static_cast<float>(static_cast<Real>(i + 1) / static_cast<float>(count));
        const Real t = phase;
        const Real s = 1.0L - t;
        const float b0 = static_cast<float>(s * s * s);
        const Real b1 = s * s * t * 3.0L;
        const Real b2 = s * t * t * 3.0L;
        const Real b3 = t * t * t;
        points[i].x = static_cast<float>(-(b3 * scalar(profile, 0x14) + b2 * scalar(profile, 0x10) +
            b1 * scalar(profile, 0x0c) + static_cast<Real>(b0) * scalar(profile, 0x08)));
        points[i].y = static_cast<float>(b3 * scalar(profile, 0x24) + b2 * scalar(profile, 0x20) +
            b1 * scalar(profile, 0x1c) + static_cast<Real>(b0) * scalar(profile, 0x18));
        if (maximum < points[i].y) maximum = points[i].y;
    }
    float height = maximum;
    if (const auto requested = scalar(profile, 0); requested > 0.0f) {
        height = requested;
        if (maximum > 0.0f) {
            const auto scale = static_cast<float>(static_cast<Real>(requested) / maximum);
            for (Count i = 0; i < count; ++i) {
                points[i].x *= scale;
                points[i].y *= scale;
            }
        }
    }
    const Real low_remainder = static_cast<Real>(wide(overlay, 0x15)) - height;
    const Real high_remainder = static_cast<Real>(wide(overlay, 0x1d)) - height;
    const double low = low_remainder < 0 ? 0.0 : static_cast<double>(low_remainder);
    const double high = high_remainder < 0 ? 0.0 : static_cast<double>(high_remainder);
    store(overlay, 0x15, low);
    store(overlay, 0x1d, high);
    {
        const Real x = points[0].x, y = points[0].y;
        points[0].distance = static_cast<float>(__builtin_sqrtl(x * x + y * y));
    }
    for (Count i = 1; i < count; ++i) {
        const Real x = static_cast<Real>(points[i].x) - points[i - 1].x;
        const Real y = static_cast<Real>(points[i].y) - points[i - 1].y;
        points[i].distance = static_cast<float>(__builtin_sqrtl(x * x + y * y) + points[i - 1].distance);
    }
    const Real total = points[count - 1].distance;
    const auto normalize = [&](float* output, double remainder) {
        if (!output) return;
        const double length = static_cast<double>(total + remainder);
        for (Count i = 0; i < count; ++i)
            output[i] = static_cast<float>(1.0L - (static_cast<Real>(points[i].distance) + remainder) / length);
    };
    normalize(builder.low_mix, low);
    normalize(builder.high_mix, high);
    if (!builder.low_mix || !builder.high_mix) return;
    builder.low_boundary = static_cast<float>(1.0L - low / (total + low));
    builder.high_boundary = static_cast<float>(1.0L - high / (total + high));
    for (Count i = 0; i < number(overlay, 0x59); ++i) {
        auto* piece = pieces(overlay) + i * piece_size;
        if (auto* side = pointer(piece, 0x14))
            set_profile_controls(bytes(side) + 0xc, false, builder.low_boundary, builder.high_boundary);
        if (auto* side = pointer(piece, 0x1c))
            set_profile_controls(bytes(side) + 0xc, true, builder.low_boundary, builder.high_boundary);
    }
}

struct SampleRequest {
    void* overlay;
    void* first_controls;
    void* second_controls;
    void* first_section;
    void* second_section;
    Count first_side;
    Count second_side;
    Real station_a, station_b;
    double height_a, height_b;
    ProfileMix* mix;
};

void* make_sample(Builder& builder, const SampleRequest& request, bool extend_right_profile = false) {
    const bool clipped = builder.piece_count > 1;
    const bool simple = pointer(request.overlay, 0x45) != nullptr;
    const auto size = clipped ? (simple ? 0x1f3u : 0x221u) : (simple ? 0x1ebu : 0x219u);
    auto* storage = allocate(size);
    if (!storage) return nullptr;
    auto station_a = request.station_a;
    auto station_b = request.station_b;
    auto height_a = request.height_a;
    auto height_b = request.height_b;
    if (extend_right_profile) {
        const auto& point = builder.points[builder.profile_index];
        station_a += point.x;
        station_b += point.x;
        height_a = static_cast<double>(static_cast<Real>(height_a) + point.y);
        height_b = static_cast<double>(static_cast<Real>(height_b) + point.y);
    }
    const auto kind = get<Byte>(request.overlay, 0x14);
    if (!clipped) {
        const auto construct = simple ? construct_dxg_overlay_sample_100437f0 : construct_dxg_overlay_sample_10043b50;
        return construct(storage, nullptr, kind, static_cast<double>(station_a), static_cast<double>(station_b),
            builder.source, builder.association, request.first_controls, request.second_controls, request.first_section,
            request.second_section, request.first_side, request.second_side, height_a, height_b, request.mix);
    }
    auto* piece = current_piece(builder, request.overlay);
    const float start = static_cast<float>(wide(piece, 0x28));
    const float finish = builder.piece_index < builder.piece_count - 1
        ? static_cast<float>(wide(piece, piece_size + 0x28)) : 1.0f;
    const auto construct = simple ? construct_dxg_overlay_sample_100442a0 : construct_dxg_overlay_sample_10044210;
    return construct(storage, nullptr, start, finish, kind, static_cast<double>(station_a),
        static_cast<double>(station_b), builder.source, builder.association, request.first_controls,
        request.second_controls, request.first_section, request.second_section, request.first_side,
        request.second_side, height_a, height_b, request.mix);
}

// 10047F70: seed the next sweep from the first present lane of this piece.
void* initial_sample(Builder& builder, void* first, void* last) {
    auto* overlay = current_overlay(builder);
    auto* piece = current_piece(builder, overlay);
    Count side;
    Real offset_a = wide(overlay, 0x25), offset_b = wide(overlay, 0x2d);
    double height_a = 0.0, height_b = 0.0;
    ProfileMix* mix = nullptr;
    bool extend_right_profile = false;
    if (pointer(piece, 0)) {
        side = left;
        offset_a = -offset_a;
        offset_b = -offset_b;
    } else if (pointer(piece, 4)) {
        side = center;
        offset_a = -offset_a;
        offset_b = -offset_b;
        height_a = wide(overlay, 0x15);
        height_b = wide(overlay, 0x1d);
    } else if (pointer(piece, 8)) {
        side = right;
        height_a = wide(overlay, 0x15);
        height_b = wide(overlay, 0x1d);
        if (const auto count = profile_count(overlay); count > 0) {
            builder.profile_index = count - 1;
            if (pointer(piece, 0x1c) && builder.low_mix && builder.high_mix) mix = &builder.mix;
            extend_right_profile = true;
        }
    } else {
        return nullptr;
    }
    auto* controls = pointer(piece, 0x14 + side * 4);
    auto* sample = make_sample(builder, {overlay, controls, controls, first, last, side, side,
        scalar(overlay, 0x0c) + offset_a, scalar(overlay, 0x10) + offset_b, height_a, height_b, mix},
        extend_right_profile);
    builder.lane = side;
    if (side == left) builder.profile_index = -1;
    return sample;
}

// 10048B40: form a swept sample spanning this lane and the next lane.
void* following_sample(Builder& builder, void* first, void* last) {
    auto* overlay = current_overlay(builder);
    auto* piece = current_piece(builder, overlay);
    double offset_a = 0.0, offset_b = 0.0, height_a = 0.0, height_b = 0.0;
    Count first_side = center, second_side = center;
    ProfileMix* mix = nullptr;
    auto side = builder.lane;
    const auto position = [&](bool negative) {
        offset_a = wide(overlay, 0x25);
        offset_b = wide(overlay, 0x2d);
        if (negative) { offset_a = -offset_a; offset_b = -offset_b; }
    };
    const auto heights = [&] {
        height_a = wide(overlay, 0x15);
        height_b = wide(overlay, 0x1d);
    };
    const auto apply_profile = [&] {
        const auto count = profile_count(overlay);
        const auto index = builder.profile_index;
        if (!count || index < -1 || index >= count) return false;
        heights();
        if (pointer(piece, 0x14 + side * 4)) mix = &builder.mix;
        if (index < 0 || !builder.low_mix || !builder.high_mix) return false;
        const auto& point = builder.points[index];
        offset_a = static_cast<double>(static_cast<Real>(offset_a) + point.x);
        offset_b = static_cast<double>(static_cast<Real>(offset_b) + point.x);
        height_a = static_cast<double>(static_cast<Real>(height_a) + point.y);
        height_b = static_cast<double>(static_cast<Real>(height_b) + point.y);
        return true;
    };
    switch (side) {
    case left:
        position(true);
        heights();
        second_side = left;
        first_side = apply_profile() ? left : center;
        break;
    case center:
        position(false);
        heights();
        second_side = center;
        first_side = right;
        break;
    case right:
        position(false);
        first_side = second_side = right;
        apply_profile();
        break;
    case done:
        position(true);
        first_side = second_side = left;
        break;
    }
    // The index is ignored when there is no profile; the native constructor does not initialize it.
    auto next_index = profile_count(overlay) ? builder.profile_index : 0;
    auto next = advance_lane(builder, next_index);
    if (side == left && next == right) first_side = right;
    if (side == done) side = next;
    if (next == done) next = side;
    if (side == done || next == done) return nullptr;
    return make_sample(builder, {overlay, pointer(piece, 0x14 + side * 4), pointer(piece, 0x14 + next * 4),
        first, last, first_side, second_side,
        static_cast<double>(static_cast<Real>(scalar(overlay, 0x0c)) + offset_a),
        static_cast<double>(static_cast<Real>(scalar(overlay, 0x10)) + offset_b), height_a, height_b, mix});
}

// 10047CA0 / 10047D50
bool emit_sample(Builder& builder, bool initial) {
    if (!initial && builder.lane == done) return false;
    auto* first = neighboring_section(builder, false);
    auto* last = neighboring_section(builder, true);
    if (first == &builder.events.sentinel || last == &builder.events.sentinel) return false;
    auto* first_section = descriptor_value(first, 0x18);
    auto* last_section = descriptor_value(last, 0x18);
    auto* sample = initial ? initial_sample(builder, first_section, last_section)
                           : following_sample(builder, first_section, last_section);
    if (!sample) return false;
    if (!initial) builder.previous_sample = builder.current_sample;
    auto& list = builder.samples;
    builder.current_sample = insert(list, list.sentinel.next, sample);
    if (builder.current_sample != &list.sentinel) return true;
    ::_memFree(sample);
    return false;
}

void* acquire_flagged(void* descriptor) {
    store(descriptor, 0x88, get<Word>(descriptor, 0x88) | 8u);
    return acquire_dxg_resource_reader_10007060(descriptor, 1, 0);
}
void clear_acquire_flag(void* descriptor) {
    store(descriptor, 0x88, get<Word>(descriptor, 0x88) & ~8u);
}

// 10047E10, with the current piece/lane lookup from 10049230.
bool emit_component(Builder& builder) {
    auto* descriptor = pointer(current_piece(builder, current_overlay(builder)), builder.lane * 4);
    if (!descriptor) return false;
    auto* reader = acquire_flagged(descriptor);
    clear_acquire_flag(descriptor);
    if (!reader) return false;
    if (auto* storage = allocate(0x54)) {
        auto* component = construct_dxg_track_component_10045c70(storage, nullptr, reader,
            payload(builder.previous_sample), payload(builder.current_sample));
        if (component) {
            auto insert_component = [&](List& list) { return insert(list, &list.sentinel, component) != &list.sentinel; };
            if (((get<Word>(reader, 0xc) & 0x10) && insert_component(builder.high_components)) ||
                ((get<Word>(reader, 0xc) & 0x08) && insert_component(builder.low_components))) {
                builder.lane = advance_lane(builder, builder.profile_index);
                return true;
            }
            clear_component_10045ea0(component);
            ::_memFree(component);
        }
    }
    release_node_100073d0(reader);
    return false;
}

// 10044430; the initial six words are the two readers and four borrowed samples.
void construct_edge(void* edge, void* first_reader, void* last_reader, void** samples, Count sample_count,
                    const void* first_controls, const void* last_controls) {
    store(edge, 0x00, first_reader);
    store(edge, 0x04, last_reader);
    store(edge, 0x08, samples[0]);
    store(edge, 0x0c, samples[1]);
    store(edge, 0x10, samples[sample_count - 2]);
    store(edge, 0x14, samples[sample_count - 1]);
    constexpr int columns[] = {0x10, 0x14, 0x50, 0x54, 0x60, 0x64, 0x30, 0x34};
    constexpr int destinations[] = {0x58, 0x178, 0x98, 0x1b8, 0xb8, 0x1d8, 0x78, 0x198};
    const auto copy_controls = [&](const void* controls, int offset) {
        for (int column = 0; column != 8; ++column)
            if (auto* row = pointer(controls, columns[column]))
                for (int i = 0; i != 4; ++i)
                    store(edge, destinations[column] + offset + i * 4, static_cast<float>(wide(row, i * 8)));
    };
    if (first_reader && first_controls) copy_controls(first_controls, 0);
    if (last_reader && last_controls) copy_controls(last_controls, 0x10);
}

bool emit_edge(Builder& builder, void* overlay, Count piece_count, void** samples, Count sample_count) {
    const auto last_piece = [&] { return pieces(overlay) + (piece_count - 1) * piece_size; };
    void* first_reader = nullptr;
    void* last_reader = nullptr;
    bool ready = true;
    if (auto* descriptor = pointer(pieces(overlay), 0x0c)) {
        first_reader = acquire_flagged(descriptor);
        clear_acquire_flag(pointer(pieces(overlay), 0x0c));
        ready = first_reader != nullptr;
    }
    if (auto* descriptor = pointer(last_piece(), 0x10)) {
        last_reader = acquire_flagged(descriptor);
        clear_acquire_flag(pointer(last_piece(), 0x10));
        ready = ready && last_reader != nullptr;
    }
    if (!ready) {
        release_node_100073d0(first_reader);
        release_node_100073d0(last_reader);
        return false;
    }
    auto* edge = allocate(0x258);
    if (!edge) return false;
    construct_edge(edge, first_reader, last_reader, samples, sample_count,
        pointer(last_piece(), 0x20), pointer(last_piece(), 0x24));
    const bool high = (first_reader && (get<Word>(first_reader, 0x0c) & 0x10)) ||
                      (last_reader && (get<Word>(last_reader, 0x0c) & 0x10));
    auto& list = high ? builder.high_edges : builder.low_edges;
    return insert(list, list.sentinel.next, edge) != &list.sentinel;
}

} // namespace

// 10046D80. The supplied arrays are borrowed; only the event-tree entries are owned here.
void* __fastcall construct_dxg_track_overlay_10046d80(void* storage, void*, void* association,
    const void* source, void** first, std::int32_t first_count, void** second, std::int32_t second_count) {
    auto& builder = *::new (storage) Builder;
    builder.source = source;
    initialize_list(builder.samples, dxg_track_sample_list_allocator_100dc190);
    initialize_list(builder.low_components, dxg_track_component_list_allocator_100dc1a0);
    initialize_list(builder.high_components, dxg_track_component_list_allocator_100dc1a0);
    initialize_list(builder.low_edges, edge_allocator);
    initialize_list(builder.high_edges, edge_allocator);
    builder.piece_index = 0;
    builder.piece_count = 1;
    auto& tree = builder.events;
    auto* end = &tree.sentinel;
    tree = {0, {0, end, nullptr, nullptr}};
    builder.current = end;
    builder.previous_sample = builder.current_sample = &builder.samples.sentinel;
    builder.lane = done;
    builder.mix = {profile_table_1009aac4, &builder};
    builder.association = association;
    bool complete = true;
    const auto insert_events = [&](void** descriptors, Count count) {
        for (Count i = 0; i < count; ++i) {
            auto* descriptor = descriptors[i];
            const EventPayload entry{static_cast<double>(static_cast<Real>(scalar(descriptor, 0x10)) +
                scalar(descriptor, 0x0c)), descriptor};
            void* result;
            insert_dxg_track_event_1004a780(&tree, nullptr, &result, &entry);
            if (result == end) complete = false;
        }
    };
    insert_events(first, first_count);
    insert_events(second, second_count);
    if (complete) {
        if (end->left) builder.current = extreme(end->left, true);
    } else {
        release_dxg_track_event_tree_1004a9b0(&tree, nullptr, end->left);
        end->left = nullptr;
    }
    builder.points = nullptr;
    builder.low_mix = nullptr;
    builder.high_mix = nullptr;
    return &builder;
}

std::uint32_t __fastcall build_dxg_track_overlay_10047770(void* storage) {
    auto& builder = *static_cast<Builder*>(storage);
    bool success = true;
    do {
        if (!next_overlay(builder)) {
            if (success) return 1;
            break;
        }
        auto* overlay = current_overlay(builder);
        const auto piece_count = number(overlay, 0x59);
        prepare_profile(builder, overlay);
        const auto size = static_cast<Word>(profile_count(overlay)) * 8u + 0x10u;
        auto** samples = static_cast<void**>(allocate(size));
        if (!samples) continue;
        std::memset(samples, 0, size);
        Count sample_count = 0;
        builder.piece_index = 0;
        builder.piece_count = piece_count;
        for (; builder.piece_index < piece_count; ++builder.piece_index) {
            if (!emit_sample(builder, true)) continue;
            samples[0] = payload(builder.current_sample);
            sample_count = 1;
            while (success && emit_sample(builder, false)) {
                samples[sample_count++] = payload(builder.current_sample);
                success = emit_component(builder);
            }
            success = true;
        }
        if (success && !pointer(overlay, 0x4d)) {
            auto* cap_overlay = current_overlay(builder);
            if (sample_count >= 3) success = emit_edge(builder, cap_overlay, piece_count, samples, sample_count);
        }
        ::_memFree(samples);
    } while (success);

    clear_list(builder.low_edges, builder.low_edges, true, clear_resource_row_10044680);
    // 10047B0B uses the low-edge count even though this walk starts at the high-edge head.
    clear_list(builder.high_edges, builder.low_edges, true, clear_resource_row_10044680);
    clear_list(builder.low_components, builder.low_components, true, clear_component_10045ea0);
    clear_list(builder.high_components, builder.high_components, true, clear_component_10045ea0);
    clear_list(builder.samples, builder.samples, true);
    return 0;
}

void __fastcall destroy_dxg_track_overlay_10047030(void* storage) {
    auto& builder = *static_cast<Builder*>(storage);
    if (builder.points) { ::_memFree(builder.points); builder.points = nullptr; }
    if (builder.low_mix) { ::_memFree(builder.low_mix); builder.low_mix = nullptr; }
    if (builder.high_mix) { ::_memFree(builder.high_mix); builder.high_mix = nullptr; }
    auto& tree = builder.events;
    if (tree.sentinel.left) release_dxg_track_event_tree_1004a9b0(&tree, nullptr, tree.sentinel.left);
    tree.sentinel.left = nullptr;
    tree.count = 0;
    // The caller has taken or cleaned the payloads; this destructor only erases the links.
    clear_list(builder.high_edges, builder.high_edges, false);
    clear_list(builder.low_edges, builder.low_edges, false);
    clear_list(builder.high_components, builder.high_components, false);
    clear_list(builder.low_components, builder.low_components, false);
    clear_list(builder.samples, builder.samples, false);
}

} // namespace nr::graphics
