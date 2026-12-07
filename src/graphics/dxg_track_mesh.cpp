#include "../platform/msvc_alias.h"
#include "dxg_descriptor_registry.h"
#include "dxg_renderer_dispatch.h"
#include "core/x87_trig.h"
#include "runtime/rts_startup.h"

#include <cstdint>
#include <cstring>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Count = std::int32_t;
using Wide = long double;
using nr2003::core::binding_atan;
using nr2003::core::binding_cos;
using nr2003::core::binding_sin;
using nr2003::core::binding_store_float;
}

void* __fastcall construct_dxg_track_sections_10045f50(void*, void*, void*, const void*, void**, Count, void**, Count);
Word __fastcall build_dxg_track_sections_10046110(void*);
void* __fastcall construct_dxg_track_overlay_10046d80(void*, void*, void*, const void*, void**, Count, void**, Count);
Word __fastcall build_dxg_track_overlay_10047770(void*);
void __fastcall destroy_dxg_track_overlay_10047030(void*);
void __fastcall release_dxg_track_event_tree_1004a9b0(void*, void*, void*);
void __fastcall clear_component_10045ea0(void*);
std::int64_t __cdecl truncate_10085ce4(Wide);

namespace {

template<class T> T load(const void* source, unsigned offset = 0) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(source) + offset, sizeof value);
    return value;
}

template<class T> void store(void* destination, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(destination) + offset, &value, sizeof value);
}

void* allocate(Word size) {
    void* result;
    return ::_memAlloc(&result, size) ? result : nullptr;
}

struct TrackListNode { TrackListNode* previous; TrackListNode* next; Byte* item; };
struct TrackList { TrackListNode* previous; TrackListNode* next; Word count; };
NR_ASSERT_LAYOUT_32((sizeof(TrackListNode) == 0xc && sizeof(TrackList) == 0xc), "");

TrackList& list(Byte* builder, unsigned offset) { return *reinterpret_cast<TrackList*>(builder + offset); }
TrackListNode* end(TrackList& list) { return reinterpret_cast<TrackListNode*>(&list); }

bool allocate_mesh_bank(Byte* mesh, unsigned field, Word count) {
    auto* const bank = allocate(count * 4);
    store(mesh, field + 4, bank);
    return bank != nullptr;
}

void publish_mesh_bank(Byte* mesh, unsigned field, TrackList& list, unsigned item_index) {
    for (auto* node = list.next; node != end(list); node = node->next) {
        const auto used = load<Word>(mesh, field);
        load<Byte**>(mesh, field + 4)[used] = node->item;
        if (item_index == 0x176) {
            store(node->item, item_index, static_cast<std::uint16_t>(used));
        } else if (item_index == 0xc) {
            const auto ordinal = static_cast<Byte>(load<Byte>(mesh, 0x24) + load<Byte>(mesh, 0x2c) + load<Byte>(mesh, 0x1c));
            store(node->item, item_index, static_cast<std::uint16_t>(ordinal));
        }
        store(mesh, field, used + 1);
    }
}

// 10044A00..10044E20. The first bank joins both sample lists.
bool publish_mesh(Byte* mesh, Byte* sections, Byte* overlay) {
    store(mesh, 0x14, Word{0});
    if (!allocate_mesh_bank(mesh, 0x14, list(sections, 4).count + list(overlay, 4).count)) return false;
    publish_mesh_bank(mesh, 0x14, list(sections, 4), 0x176);
    publish_mesh_bank(mesh, 0x14, list(overlay, 4), 0x176);
    for (unsigned field = 0x1c; field <= 0x3c; field += 8) store(mesh, field, Word{0});
    if (!allocate_mesh_bank(mesh, 0x1c, list(sections, 0x14).count)) return false;
    publish_mesh_bank(mesh, 0x1c, list(sections, 0x14), 0xc);
    for (unsigned i = 0; i != 4; ++i) allocate_mesh_bank(mesh, 0x24 + i * 8, list(overlay, 0x14 + i * 0x10).count);
    for (unsigned field = 0x28; field <= 0x40; field += 8)
        if (!load<void*>(mesh, field)) return false;
    for (unsigned i = 0; i != 4; ++i)
        publish_mesh_bank(mesh, 0x24 + i * 8, list(overlay, 0x14 + i * 0x10), i < 2 ? 0xc : 0);
    return true;
}

void discard_payloads(TrackList& list, bool component) {
    for (auto* node = list.next; node != end(list); node = node->next) {
        auto* const item = node->item;
        if (!item) continue;
        if (component) clear_component_10045ea0(item);
        ::_memFree(item);
    }
}

void clear_list(TrackList& list) {
    for (auto* node = list.next; node != end(list);) {
        if (!list.count) return;
        auto* const next = node->next;
        node->previous->next = next;
        next->previous = node->previous;
        node->next = node->previous = nullptr;
        ::_memFree(node);
        --list.count;
        node = next;
    }
}

void destroy_sections(Byte* sections) {
    auto* const root = load<void*>(sections, 0x30);
    if (root) release_dxg_track_event_tree_1004a9b0(sections + 0x24, nullptr, root);
    store(sections, 0x30, static_cast<void*>(nullptr));
    store(sections, 0x24, Word{0});
    clear_list(list(sections, 0x14));
    clear_list(list(sections, 4));
}

float round_float(Wide value) {
    float result;
    binding_store_float(&result, value);
    return result;
}

void include_endpoints(Byte* mesh, const void* source) {
    for (unsigned offset = 0x10; offset <= 0x28; offset += 0x18) {
        const float position[]{round_float(load<double>(source, offset)), round_float(load<double>(source, offset + 8)), 0.f};
        include_dxg_vertex_bound_10026a40(mesh + 0x44, position);
    }
}

// 10044E20..10044FC6. The radius uses the rounded X and Z deltas.
void finish_bounds(Byte* mesh) {
    for (Count i = 0; i < load<Count>(mesh, 0x14); ++i) {
        const auto* point = load<const Byte* const*>(mesh, 0x18)[i] + 0x178;
        for (unsigned corner = 0; corner != 4; ++corner, point += 16) {
            const auto reciprocal = 1.L / load<float>(point, 0xc);
            float position[3];
            for (unsigned axis = 0; axis != 3; ++axis)
                binding_store_float(position + axis, reciprocal * load<float>(point, 4 * axis));
            include_dxg_vertex_bound_10026a40(mesh + 0x44, position);
        }
    }
    Wide centers[3];
    for (unsigned axis = 0; axis != 3; ++axis) {
        const auto low = load<float>(mesh, 0x44 + axis * 4);
        centers[axis] = (static_cast<Wide>(load<float>(mesh, 0x50 + axis * 4)) + low) * 0.5L;
        binding_store_float(mesh + 0x1c1 + axis * 4, centers[axis]);
    }
    const auto dx = round_float(centers[0] - load<float>(mesh, 0x44));
    const auto dy = centers[1] - load<float>(mesh, 0x48);
    const auto dz = static_cast<Wide>(load<float>(mesh, 0x1c9)) - load<float>(mesh, 0x4c);
    binding_store_float(mesh + 0x70, __builtin_sqrtl((dz * dz + dy * dy) + static_cast<Wide>(dx) * dx));
}

Wide quartic(const Byte* coefficients, Wide t) {
    auto value = static_cast<Wide>(load<float>(coefficients)) * t;
    for (unsigned i = 4; i != 16; i += 4) value = (value + load<float>(coefficients, i)) * t;
    return value + load<float>(coefficients, 16);
}

// 10045900. The last quarter's error stays extended through the comparison.
Count subdivide_height(float first, float last, const Byte* numerator, const Byte* denominator, float& largest) {
    constexpr float tolerance = 0.0125f;
    const auto begin_top = quartic(numerator, first);
    const auto begin_bottom = quartic(denominator, first);
    const auto end_top = round_float(quartic(numerator, last));
    const auto end_bottom = round_float(quartic(denominator, last));
    const auto width = static_cast<Wide>(last) - first;
    const auto begin_height = (1.L / begin_bottom) * begin_top;
    const auto change = (1.L / end_bottom) * end_top - begin_height;
    const auto error_at = [&](float ratio) {
        const auto t = width * ratio + first;
        const auto top = round_float(quartic(numerator, t));
        const auto bottom = round_float(quartic(denominator, t));
        return __builtin_fabsl((change * ratio + begin_height) - (1.L / bottom) * top);
    };
    const auto quarter = round_float(error_at(0.25f));
    const auto half = round_float(error_at(0.5f));
    const auto last_quarter = error_at(0.75f);
    auto peak = half > last_quarter ? static_cast<Wide>(half) : last_quarter;
    if (quarter > peak) peak = quarter;
    largest = round_float(peak < largest ? largest : peak);
    if (quarter <= tolerance && half <= tolerance && last_quarter <= tolerance) return 1;
    const auto midpoint = round_float((static_cast<Wide>(first) + last) * 0.5L);
    const auto left = subdivide_height(first, midpoint, numerator, denominator, largest);
    return left + subdivide_height(midpoint, last, numerator, denominator, largest);
}

// 10045C30 only reads the last two coefficient banks.
Count surface_steps(const Byte* surface, float& peak) {
    const auto steps = subdivide_height(0.f, 1.f, surface + 0x2c, surface + 0x40, peak);
    return steps >= 63 ? 62 : steps;
}

Count truncate_count(Wide value) { return static_cast<Count>(truncate_10085ce4(value)); }

// 100457B0. Measure changes in the bank angle at five paired samples.
Count slope_steps(const Byte* mesh) {
    Count largest = 0;
    using Sample = void (__thiscall*)(Byte*, Word, float, float*, Word*);
    for (Count i = 0; i < load<Count>(mesh, 0x1c); ++i) {
        auto* const component = load<Byte* const*>(mesh, 0x20)[i];
        auto* const first = load<Byte*>(component, 8);
        auto* const second = load<Byte*>(component, 4);
        if (!first[0x175]) continue;
        float a[5][3]{}, b[5][3]{};
        Word weights[5];
        load<Sample>(load<void*>(second))(second, 4, 0.25f, a[0], weights);
        load<Sample>(load<void*>(first))(first, 4, 0.25f, b[0], weights);
        float slope[5];
        for (unsigned j = 0; j != 5; ++j) {
            const auto x = static_cast<Wide>(a[j][0]) - b[j][0];
            const auto y = static_cast<Wide>(a[j][1]) - b[j][1];
            const auto z = static_cast<Wide>(a[j][2]) - b[j][2];
            slope[j] = round_float(binding_atan(z / __builtin_sqrtl(y * y + x * x), 1.L));
        }
        Wide peak = 0.L;
        for (unsigned j = 0; j != 4; ++j) {
            const auto delta = round_float(__builtin_fabsl(static_cast<Wide>(slope[j + 1]) - slope[j]));
            if (!(peak > delta)) peak = delta;
        }
        const auto steps = truncate_count(800.L * peak);
        if (steps >= largest) largest = steps;
    }
    return largest;
}

Wide wrapped_angle(Wide difference) {
    constexpr double half_turn = 0x1.921fb54441c5fp+1;
    const auto turn = __builtin_fabsl(difference);
    return turn > half_turn ? 2 * half_turn - turn : turn;
}

// 10044FC6..1004527D. Estimate curvature before applying the length and device limits.
void finish_sampling(Byte* mesh, const void* source, Count extra) {
    constexpr float sagitta_limit = 0.1f;
    constexpr double minimum_sine = 0.0001;
    const auto x = static_cast<Wide>(load<double>(source, 0x10)) - load<double>(source, 0x28);
    const auto y = static_cast<Wide>(load<double>(source, 0x18)) - load<double>(source, 0x30);
    auto length = round_float(__builtin_sqrtl(y * y + x * x));
    float height_error = 0.f;
    const auto rows = load<Count>(source, 0x42);
    if (rows > 0) {
        auto* const strips = load<const Byte* const*>(source, 0x4e);
        for (Count i = 0; i != rows; ++i) {
            const auto* row = strips[i];
            const auto slope = binding_atan(static_cast<Wide>(load<double>(row, 0x25)) - load<double>(row, 0x15), length);
            const auto turn = wrapped_angle((static_cast<Wide>(load<float>(row, 0x1d)) - slope) -
                                             (static_cast<Wide>(load<float>(row, 0x2d)) - slope));
            const auto sine = __builtin_fabsl(binding_sin(turn * 0.5L));
            if (sine > minimum_sine) {
                const auto radius = length / (sine + sine);
                const auto error = radius - binding_cos(turn * 0.5L) * radius;
                if (!(height_error > error)) height_error = round_float(error);
            }
        }
    }
    Count sample_count = 0;
    for (Count i = 0; i < load<Count>(mesh, 0x14); ++i) {
        const auto* sample = load<const Byte* const*>(mesh, 0x18)[i];
        if (surface_steps(sample, height_error) >= sample_count) sample_count = surface_steps(sample, height_error);
    }
    height_error = round_float(2.L * height_error);
    auto steps = truncate_count(static_cast<Wide>(sample_count - 1) * 2.L) + 1;
    const auto turn = wrapped_angle(static_cast<Wide>(load<double>(source, 0x20)) - load<double>(source, 0x38));
    const auto sine = __builtin_fabsl(binding_sin(turn * 0.5L));
    float arc_error = 0.f;
    Count arc_steps = 1;
    if (sine > minimum_sine) {
        const auto radius = length / (sine + sine);
        const auto rounded_radius = round_float(radius);
        length = round_float(radius * turn);
        arc_error = round_float(rounded_radius - binding_cos(turn * 0.5L) * rounded_radius);
        auto error = static_cast<Wide>(arc_error);
        for (int denominator = 2; error > sagitta_limit && denominator < 128; denominator += 2) {
            ++arc_steps;
            error = rounded_radius - binding_cos(turn / denominator) * rounded_radius;
        }
    }
    if (steps <= arc_steps) steps = arc_steps;
    const auto limit = truncate_count(length);
    if (steps >= limit) steps = limit;
    store(mesh, 0x7c, steps);
    if (extra) {
        const auto cap = [&](Count base) {
            const auto limited = static_cast<Count>(static_cast<Word>(base) + static_cast<Word>(extra));
            return limited < slope_steps(mesh) ? limited : slope_steps(mesh);
        };
        const auto candidate = cap(steps);
        const auto baseline = load<Count>(mesh, 0x7c);
        steps = baseline > candidate ? baseline : cap(baseline);
        store(mesh, 0x7c, steps);
    }
    if (steps < 1) steps = 1;
    store(mesh, 0x7c, steps);
    if (steps > 62) store(mesh, 0x7c, Count{62});
    const auto weight = static_cast<Wide>(arc_error > height_error ? arc_error : height_error) / 0.015f;
    const auto divisor = round_float(weight < 2.L ? 2.L : weight);
    store(mesh, 0x78, Word{0});
    binding_store_float(mesh + 0x74, 1.L / __builtin_sqrtl(static_cast<Wide>(divisor)));
}

} // namespace

// 10044970. The builder nodes are temporary. On success only their payloads move into the mesh.
Word __fastcall compile_dxg_track_mesh_10044970(void* receiver, void*, void* source) {
    auto* const mesh = static_cast<Byte*>(receiver);
    const auto extra = load<Count>(dxg_active_renderer_100b5aa0, 0x2b);
    alignas(8) Byte sections[0x50], overlay[0xa4];
    construct_dxg_track_sections_10045f50(sections, nullptr, load<void*>(mesh, 0x10), source,
        load<void**>(source, 0x4e), load<Count>(source, 0x42), load<void**>(source, 0x52), load<Count>(source, 0x46));
    if (!build_dxg_track_sections_10046110(sections)) {
        include_endpoints(mesh, source);
        destroy_sections(sections);
        return 0;
    }
    construct_dxg_track_overlay_10046d80(overlay, nullptr, load<void*>(mesh, 0x10), source,
        load<void**>(source, 0x4e), load<Count>(source, 0x42), load<void**>(source, 0x56), load<Count>(source, 0x4a));
    if (build_dxg_track_overlay_10047770(overlay)) {
        if (publish_mesh(mesh, sections, overlay)) {
            finish_bounds(mesh);
            finish_sampling(mesh, source, extra);
            destroy_dxg_track_overlay_10047030(overlay);
            destroy_sections(sections);
            return 1;
        }
        if (auto* const bank = load<void*>(mesh, 0x18)) ::_memFree(bank);
        store(mesh, 0x18, static_cast<void*>(nullptr));
        store(mesh, 0x14, Word{0});
        discard_payloads(list(overlay, 0x14), true);
        // 1004538E starts with the previous sentinel, then advances through the second list.
        if (auto* const previous_count = reinterpret_cast<void*>(list(overlay, 0x14).count)) {
            clear_component_10045ea0(previous_count);
            ::_memFree(previous_count);
        }
        auto& second = list(overlay, 0x24);
        for (auto* node = second.next; node->next != end(second);) {
            node = node->next;
            if (auto* const item = node->item) {
                clear_component_10045ea0(item);
                ::_memFree(item);
            }
        }
        discard_payloads(list(overlay, 4), false);
    }
    discard_payloads(list(sections, 0x14), true);
    discard_payloads(list(sections, 4), false);
    destroy_dxg_track_overlay_10047030(overlay);
    destroy_sections(sections);
    return 0;
}

} // namespace nr::graphics
