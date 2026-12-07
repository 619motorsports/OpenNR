#include "../platform/msvc_alias.h"
#include "game_server_track_convert.h"
#include "x87_trig.h"

#if defined(NR2003_SERVER_LINKED_TRACK_SURFACE)
namespace nr2003::server {
extern std::uint8_t* track_segments_00bce7a4;
#else
namespace nr2003::core {
#endif

namespace {
using Word = std::uint32_t;
using Address = std::uintptr_t;
NR_ASSERT_LAYOUT_32((sizeof(Address) == sizeof(Word)), "");
using nr2003::core::binding_load_float;

#if defined(NR2003_SERVER_LINKED_TRACK_SURFACE)
auto* volatile& segment_base = track_segments_00bce7a4;
const float one = 1.0f;          // 006E87D8
const float half = 0.5f;         // 006E944C
const float zero = 0.0f;         // 006E9454
const float three_halves = 1.5f; // 006E9494
#else
auto* volatile& segment_base = nr::physics::track_segments_00bcf734;
const float& one = nr::physics::track_one_006e97d8;
const float& half = nr::physics::track_half_006ea44c;
const float& zero = nr::physics::track_zero_006ea454;
const float& three_halves = nr::physics::track_three_halves_006ea494;
#endif

constexpr Word segment_stride = 0x1550;
constexpr Word boundary_stride = 0x24;
constexpr Word strip_stride = 0x48;
constexpr unsigned c0 = 0x0100;
constexpr unsigned c2 = 0x0400;
constexpr unsigned c3 = 0x4000;

struct Record {
    Address address;

    Record operator+(Word offset) const { return {address + offset}; }
    Word word(Word offset) const {
        return *reinterpret_cast<const volatile Word*>(address + offset);
    }
    const volatile float& real(Word offset) const {
        return *reinterpret_cast<const volatile float*>(address + offset);
    }
};

// Preserve FCOMP's ordered comparison and C0/C2/C3 treatment of NaNs.
__forceinline unsigned compare(long double left, const volatile float& right) {
    const long double rhs = static_cast<long double>(right);
    if (left < rhs) return c0;
    if (left > rhs) return 0u;
    if (left == rhs) return c3;
    return c0 | c2 | c3;
}

__forceinline long double boundary_value(Record boundary, float x, float y, float along, float lateral) {
    if (boundary.word(8) != 0) {
        const long double dx = binding_load_float(x) - boundary.real(0x14);
        const long double x_term = dx * boundary.real(0x20);
        const long double dy = binding_load_float(y) - boundary.real(0x18);
        return x_term - dy * boundary.real(0x1c);
    }
    const long double product = static_cast<long double>(along) * boundary.real(0x10);
    return product + boundary.real(0x0c) - lateral;
}

__forceinline long double strip_edge(Record strip, float along) {
    const long double product = static_cast<long double>(along) * strip.real(4);
    return product + strip.real(0);
}

__forceinline long double strip_cubic(Record strip, Word offset, float along) {
    long double value = static_cast<long double>(along) * strip.real(offset) + strip.real(offset + 4);
    value = value * along + strip.real(offset + 8);
    return value * along + strip.real(offset + 12);
}

__forceinline long double inverse_radius(long double squared_radius) {
    // Only the seed uses the single-precision copy; the refinements use the extended radius.
    const volatile float seed_source = static_cast<float>(squared_radius);
    const Word seed = (0xbe7ffffdu - __builtin_bit_cast(Word, seed_source)) >> 1;
    const long double half_squared = half * squared_radius;
    long double estimate = __builtin_bit_cast(float, seed);
    for (int pass = 0; pass != 4; ++pass)
        estimate *= three_halves - (estimate * estimate) * half_squared;
    return estimate;
}
}

#if defined(NR2003_SERVER_LINKED_TRACK_SURFACE)
// Server 00513C4A..00514008. Only the five data selectors differ from Main.
__declspec(noinline) void __cdecl select_linked_track_surface_00513c4a(
#else
// Main 0051413A..005144F8.
__declspec(noinline) void __cdecl select_linked_track_surface_0051413a(
#endif
    void* row_slot, void* segment_slot, void* along_slot, void* fraction_slot,
    void* inverse_width_slot, void* lateral_slot, void* direction_x_slot, void* direction_y_slot,
    void* strip_slot, void* strip_index_slot, void* boundary_slot, void* boundary_index_slot,
    void* height_slot, void* surface_slot, Word raw_x, Word raw_y, Word raw_z) {
    const Record initial_row{*static_cast<const volatile Word*>(row_slot)};
    auto* const boundary_hint = static_cast<volatile Word*>(boundary_index_slot);
    auto* const strip_hint = static_cast<volatile Word*>(strip_index_slot);
    const auto* const current_height = static_cast<const volatile float*>(height_slot);
    const float x = __builtin_bit_cast(float, raw_x);
    const float y = __builtin_bit_cast(float, raw_y);
    const float z = __builtin_bit_cast(float, raw_z);
    for (Record node{initial_row.word(0x1c)}; node.address != 0; node = {node.word(4)}) {
        const Address base = reinterpret_cast<Address>(segment_base);
        const Word segment_index = node.word(0);
        const Record row{base + segment_index * segment_stride};
        const long double dx = binding_load_float(x) - row.real(0x30);
        const long double dy = binding_load_float(y) - row.real(0x34);
        volatile float along, lateral, direction_y;
        Word direction_x;
        if (row.word(0) == 1) {
            const long double along_y = dy * row.real(0x3c);
            const long double along_x = dx * row.real(0x38);
            direction_x = row.word(0x44);
            along = static_cast<float>(along_y + along_x);
            const long double lateral_y = dy * row.real(0x44);
            const long double lateral_x = dx * row.real(0x40);
            lateral = static_cast<float>(lateral_y + lateral_x);
            direction_y = static_cast<float>(-static_cast<long double>(row.real(0x40)));
        } else {
            const long double dy_squared = dy * dy;
            const long double squared_radius = dy_squared + dx * dx;
            const long double inverse = inverse_radius(squared_radius);
            const long double dy_cross = dy * row.real(0x38);
            const long double cross = dy_cross - dx * row.real(0x3c);
            const long double dy_dot = dy * row.real(0x3c);
            const long double dot = dy_dot + dx * row.real(0x38);
            along = static_cast<float>(nr2003::core::binding_atan(cross, dot) * row.real(0x48));
            lateral = static_cast<float>((row.real(0x40) - squared_radius * inverse) * row.real(0x10));
            const volatile float scale = static_cast<float>(inverse * row.real(0x10));
            const volatile float tangent_x = static_cast<float>(-(dy * scale));
            direction_x = __builtin_bit_cast(Word, tangent_x);
            direction_y = static_cast<float>(dx * scale);
        }

        if ((compare(along, zero) & c0) != 0)
            continue;
        const unsigned end_side = compare(along, row.real(0x14)) & (c0 | c3);
        if (end_side != c0 && end_side != c3)
            continue;

        Word boundary_index = *boundary_hint;
        const Word boundary_limit = row.word(0x58);
        if (static_cast<std::int32_t>(boundary_index) >= static_cast<std::int32_t>(boundary_limit))
            boundary_index = boundary_limit;
        Record boundary = row + (0x578 + boundary_index * boundary_stride);
        while ((compare(boundary_value(boundary, x, y, along, lateral), zero) & c0) != 0) {
            ++boundary_index;
            boundary = boundary + boundary_stride;
        }
        do {
            --boundary_index;
            boundary = boundary + -boundary_stride;
        } while ((compare(boundary_value(boundary, x, y, along, lateral), zero) & c0) == 0);
        if (static_cast<std::int32_t>(boundary_index) <= 0 ||
            static_cast<std::int32_t>(boundary_index) >= static_cast<std::int32_t>(boundary_limit))
            continue;

        Word strip_index = row.word(0x54);
        const Word hint = *strip_hint;
        if (static_cast<std::int32_t>(hint) < static_cast<std::int32_t>(strip_index))
            strip_index = hint;
        Record strip = row + (0x68 + strip_index * strip_stride);
        while ((compare(strip_edge(strip, along), lateral) & (c0 | c2)) == c0) {
            ++strip_index;
            strip = strip + strip_stride;
        }
        do {
            --strip_index;
            strip = strip + -strip_stride;
        } while ((compare(strip_edge(strip, along), lateral) & (c0 | c3)) == 0);

        const long double width_product = static_cast<long double>(along) * strip.real(0x0c);
        const volatile float inverse_width = static_cast<float>(one / (width_product + strip.real(8)));
        const volatile float fraction = static_cast<float>((lateral - strip_edge(strip, along)) * inverse_width);
        const long double delta_height = strip_cubic(strip, 0x30, along) * fraction;
        const volatile float height = static_cast<float>(delta_height + strip_cubic(strip, 0x18, along));
        const unsigned current_side = compare(static_cast<long double>(*current_height) - one, z) & (c0 | c3);
        if (current_side != c0 && current_side != c3) {
            if ((compare(height, *current_height) & (c0 | c2)) != c0)
                continue;
        } else {
            const unsigned candidate_side = compare(static_cast<long double>(height) - one, z) & (c0 | c3);
            if ((candidate_side != c0 && candidate_side != c3) ||
                (compare(height, *current_height) & (c0 | c3)) != 0)
                continue;
        }

        // Callers can point these slots into their own argument words. Keep store order.
        *static_cast<volatile Word*>(row_slot) = row.address;
        *static_cast<volatile Word*>(segment_slot) = segment_index;
        *static_cast<volatile Word*>(along_slot) = __builtin_bit_cast(Word, along);
        *static_cast<volatile Word*>(fraction_slot) = __builtin_bit_cast(Word, fraction);
        *static_cast<volatile Word*>(inverse_width_slot) = __builtin_bit_cast(Word, inverse_width);
        *static_cast<volatile Word*>(lateral_slot) = __builtin_bit_cast(Word, lateral);
        *static_cast<volatile Word*>(direction_x_slot) = direction_x;
        *static_cast<volatile Word*>(direction_y_slot) = __builtin_bit_cast(Word, direction_y);
        *static_cast<volatile Word*>(strip_slot) = strip.address;
        *strip_hint = strip_index;
        *static_cast<volatile Word*>(boundary_slot) = boundary.address;
        *boundary_hint = boundary_index;
        const Word height_bits = __builtin_bit_cast(Word, height);
        *static_cast<volatile Word*>(height_slot) = height_bits;
        *static_cast<volatile Word*>(surface_slot) = height_bits;
        // Read node+4 after the stores, not before; an output can alias the link.
    }
}
}
