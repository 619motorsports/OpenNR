#include "../platform/msvc_alias.h"
#include "track_edges.h"
#include "core/x87_trig.h"
#include <cstring>

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

namespace nr::physics {

namespace {
using namespace nr2003::core;
using Word = std::uint32_t;
using Signed = std::int32_t;
typedef Word PackedWord __attribute__((aligned(1), may_alias));
#ifdef _WIN32
struct [[gnu::packed, gnu::may_alias]] PackedSingle { float value; };
#else
struct [[gnu::may_alias]] PackedSingle { float value; };
#endif

template<class T>
__forceinline auto at(T* base, Word offset) {
    return reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}

__forceinline Word bits(const void* base, Word offset) {
    return *static_cast<const volatile PackedWord*>(at(base, offset));
}

__forceinline void write_bits(void* base, Word offset, Word value) {
    *static_cast<volatile PackedWord*>(at(base, offset)) = value;
}

__forceinline Word byte(const void* base, Word offset) {
    return *static_cast<const volatile std::uint8_t*>(at(base, offset));
}

__forceinline const void* pointer(const void* base, Word offset) {
    return reinterpret_cast<const void*>(bits(base, offset));
}

__forceinline const volatile float& single(const void* base, Word offset = 0) {
    return static_cast<const volatile PackedSingle*>(at(base, offset))->value;
}

__forceinline long double load(const void* base, Word offset) {
    return binding_load_float(single(base, offset));
}

__forceinline void store(void* base, Word offset, long double value) {
    binding_store_float(at(base, offset), value);
}

__forceinline double spill_double(long double value) {
    double rounded;
    binding_store_double(&rounded, value);
    return rounded;
}

__forceinline double load_unaligned_double(const void* ptr) {
    double value;
    std::memcpy(&value, ptr, sizeof(value));
    return value;
}

__forceinline long double subtract_double(long double left, const void* right) {
    return left - static_cast<long double>(load_unaligned_double(right));
}

__forceinline long double multiply_double(long double left, const void* right) {
    return left * static_cast<long double>(load_unaligned_double(right));
}

__forceinline TrackCurveCoefficients* curve_at(void* base, Word offset) {
    return static_cast<TrackCurveCoefficients*>(at(base, offset));
}

__forceinline long double span_at_zero(const void* base, Word start, Word span) {
    const auto product = binding_multiply_float(load(base, span), track_zero_006ea454);
    return binding_add_float(product, single(base, start));
}

__forceinline long double span_at_one(const void* base, Word start, Word span) {
    return binding_add_float(load(base, start), single(base, span));
}

__forceinline Word direction_mode(Word direction) {
    return static_cast<Signed>(direction) > 0;
}

__forceinline void duplicate_components(const void* input, Word source, void* output, Word first, Word second) {
    for (Word i = 0; i != 0x10; i += 4) {
        const auto value = load(input, source + i);
        binding_copy_float(at(output, first + i), value);
        store(output, second + i, value);
    }
}

__forceinline void edge_defaults(void* row, Word offset) {
    write_bits(row, offset, 0x41200000);
    write_bits(row, offset + 4, 0);
    write_bits(row, offset + 8, 0x49742400);
    write_bits(row, offset + 0xc, 0);
}

__forceinline void clear_curves(void* row, Word first, Word second) {
    for (Word i = 0; i != sizeof(TrackCurveCoefficients); i += 4) {
        write_bits(row, first + i, 0);
        write_bits(row, second + i, 0);
    }
}

__forceinline long double project(const void* band, Word component, const float& fraction) {
    const auto product = binding_multiply_float(binding_load_float(fraction), single(band, 0x30 + component));
    return binding_add_float(product, single(band, 0x18 + component));
}
}

// Main 0x0051193A / Server 0x0051144A.
void __cdecl build_track_field_0051193a(const void* track, void* row) {
    if (byte(track, 0x41) != 0) return;

    write_bits(row, 0x5c, bits(row, 0x5c) + 1);
    write_bits(row, 0x8d8, 0);
    write_bits(row, 0x8dc, 0);

    const auto nominal_end = span_at_one(row, 0x5a8, 0x5ac);
    const auto mode = direction_mode(bits(row, 0x5a4));
    const auto end = spill_double(nominal_end);
    const auto start = spill_double(span_at_zero(row, 0x5a8, 0x5ac));
    build_track_curve_005f65a0(track, start, end, mode, curve_at(row, 0x930), curve_at(row, 0x944));

    const auto inset_mode = direction_mode(bits(row, 0x5a4));
    const auto inset_end = spill_double(binding_subtract_float(span_at_one(row, 0x5a8, 0x5ac),
                                                              single(track_edge_constant_006ecfc8)));
    const auto inset_start = spill_double(binding_subtract_float(span_at_zero(row, 0x5a8, 0x5ac),
                                                                single(track_edge_constant_006ecfc8)));
    build_track_curve_005f65a0(track, inset_start, inset_end, inset_mode,
                             curve_at(row, 0x96c), curve_at(row, 0x980));

    write_bits(row, 0x994, 0);
    write_bits(row, 0x958, 0);
    duplicate_components(row, 0x80, row, 0x998, 0x95c);
    store(row, 0x928, binding_subtract_float(span_at_zero(row, 0x5a8, 0x5ac), single(track_constant_006ea478)));
    const auto boundary_end = span_at_one(row, 0x5a8, 0x5ac);
    edge_defaults(row, 0x9d0);
    store(row, 0x92c, binding_subtract_float(boundary_end, single(track_constant_006ea478)));
    clear_curves(row, 0x9a8, 0x9bc);
}

// Main 0x00511ACA / Server 0x005115DA.
void __cdecl build_track_field_00511aca(const void* track, void* row) {
    if (byte(track, 0x40) != 0) {
        const auto count = bits(row, 0x5c);
        if (static_cast<Signed>(count) > 0) {
            auto* last = at(row, count * 0x108 + 0x7d0);
            if (last) {
                write_bits(last, 0x100, 0x49742400);
                write_bits(last, 0x104, 0);
            }
        }
        return;
    }

    const auto count = bits(row, 0x5c) + 1;
    const auto material_offset = bits(row, 0x58) * 0x24 + 0x578;
    const auto band_offset = bits(row, 0x54) * 0x48 + 0x68;
    write_bits(row, 0x5c, count);
    auto* edge = at(row, count * 0x108);
    auto* previous = static_cast<Signed>(count) > 1 ? at(edge, 0x6c8) : nullptr;
    const auto* material = at(row, material_offset);
    const auto* band = at(row, band_offset);

    write_bits(edge, 0x7d0, 0);
    write_bits(edge, 0x7d4, 0);
    const auto outset_mode = direction_mode(bits(material, 8));
    const auto outset_end = spill_double(binding_add_float(span_at_one(material, 0xc, 0x10),
                                                           single(track_edge_constant_006ecfc8)));
    const auto outset_start = spill_double(binding_add_float(span_at_zero(material, 0xc, 0x10),
                                                             single(track_edge_constant_006ecfc8)));
    build_track_curve_005f65a0(track, outset_start, outset_end, outset_mode,
                             curve_at(edge, 0x828), curve_at(edge, 0x83c));

    const auto nominal_end = span_at_one(material, 0xc, 0x10);
    const auto mode = direction_mode(bits(material, 8));
    const auto end = spill_double(nominal_end);
    const auto start = spill_double(span_at_zero(material, 0xc, 0x10));
    build_track_curve_005f65a0(track, start, end, mode, curve_at(edge, 0x864), curve_at(edge, 0x878));

    write_bits(edge, 0x88c, 0);
    write_bits(edge, 0x850, 0);
    duplicate_components(band, 0x18, edge, 0x890, 0x854);
    store(edge, 0x820, binding_add_float(span_at_zero(material, 0xc, 0x10), single(track_constant_006ea478)));
    const auto boundary_end = span_at_one(material, 0xc, 0x10);
    edge_defaults(edge, 0x8c8);
    store(edge, 0x824, binding_add_float(boundary_end, single(track_constant_006ea478)));
    clear_curves(edge, 0x8a0, 0x8b4);

    if (previous) {
        write_bits(previous, 0x100, 0x49742400);
        write_bits(previous, 0x104, 0);
    }
}

// Main 0x00511C9A / Server 0x005117AA.
void __cdecl build_track_field_00511c9a(const void* track, void* row, Signed index) {
    if (static_cast<Signed>(bits(row, 0x60)) < 0) write_bits(row, 0x60, bits(row, 0x5c));
    const auto previous_count = bits(row, 0x5c);
    write_bits(row, 0x64, previous_count);
    const auto count = previous_count + 1;
    write_bits(row, 0x5c, count);
    const auto* edge = pointer(pointer(track, 0x56), static_cast<Word>(index) * 4);
    auto* output = at(row, count * 0x108 + 0x7d0);

    write_bits(output, 0, map_track_material_00579d60(static_cast<Signed>(bits(edge, 0x51))));
    write_bits(output, 4, bits(edge, 0x55));
    const auto outside_mode = byte(edge, 0x14);
    const auto outside_end = spill_double(binding_add_double(load(edge, 0x10), at(edge, 0x3d)));
    const auto outside_start = spill_double(binding_add_double(load(edge, 0xc), at(edge, 0x35)));
    build_track_curve_005f65a0(track, outside_start, outside_end, outside_mode,
                             curve_at(output, 0x58), curve_at(output, 0x6c));

    const auto inside_mode = byte(edge, 0x14);
    const auto inside_end = spill_double(subtract_double(load(edge, 0x10), at(edge, 0x3d)));
    const auto inside_start = spill_double(subtract_double(load(edge, 0xc), at(edge, 0x35)));
    build_track_curve_005f65a0(track, inside_start, inside_end, inside_mode,
                             curve_at(output, 0x94), curve_at(output, 0xa8));

    write_bits(output, 0x50, bits(edge, 0xc));
    write_bits(output, 0x54, bits(edge, 0x10));
    store(output, 0xf8, binding_load_double(at(edge, 0x35)));
    store(output, 0xfc, subtract_double(binding_load_double(at(edge, 0x3d)), at(edge, 0x35)));

    auto band_index = static_cast<Signed>(bits(track, 0x42) - 2);
    if (band_index >= 0) {
        const auto* bands = pointer(track, 0x4e);
        do {
            const auto* bound = pointer(bands, static_cast<Word>(band_index) * 4);
            if (binding_compare_float(load(edge, 0xc), single(bound, 0xc)) != X87Order::less) break;
        } while (--band_index >= 0);
    }
    const auto* bands = pointer(track, 0x4e);
    const auto band_slot = static_cast<Word>(band_index) * 4;
    const auto* left = pointer(bands, band_slot);
    const auto* right = pointer(bands, band_slot + 4);
    const auto* band = at(row, static_cast<Word>(band_index) * 0x48 + 0xb0);
    const auto y0 = subtract_double(binding_load_double(at(left, 0x15)), at(right, 0x15));
    const auto x0 = binding_subtract_float(load(right, 0xc), single(left, 0xc));
    const auto angle0 = spill_double(binding_atan(y0, x0));
    const auto y1 = subtract_double(binding_load_double(at(left, 0x25)), at(right, 0x25));
    const auto x1 = binding_subtract_float(load(right, 0x10), single(left, 0x10));
    const auto angle1 = spill_double(binding_atan(y1, x1));

    if (index == 0) {
        write_bits(output, 0x100, 0x49742400);
        write_bits(output, 0x104, 0);
    } else {
        const auto first = multiply_double(binding_cos(binding_load_double(&angle0)), at(edge, 0x15));
        binding_copy_float(at(output, 0x100), first);
        const auto last = multiply_double(binding_cos(binding_load_double(&angle1)), at(edge, 0x1d));
        store(output, 0x104, last - first);
    }

    float x_minus, x_plus, y_minus, y_plus;
    const auto first_span = span_at_zero(output, 0xf8, 0xfc);
    const auto first_base = span_at_zero(band, 0, 4);
    const auto first_denominator = span_at_zero(band, 8, 0xc);
    store(&x_minus, 0, ((load(output, 0x50) - first_span) - first_base) / first_denominator);
    const auto first_sum = binding_add_float(first_span, single(output, 0x50));
    store(&x_plus, 0, (first_sum - first_base) / first_denominator);

    const auto last_span = binding_add_float(load(output, 0xfc), single(output, 0xf8));
    const auto last_base = span_at_one(band, 0, 4);
    const auto last_denominator = binding_add_float(load(band, 0xc), single(band, 8));
    store(&y_minus, 0, ((load(output, 0x54) - last_span) - last_base) / last_denominator);
    const auto last_sum = binding_add_float(last_span, single(output, 0x54));
    store(&y_plus, 0, (last_sum - last_base) / last_denominator);

    float xm1, xm2, xp0, xp1, xp2, ym2, ym3, yp0, yp1, yp2, yp3;
    const auto xm0 = project(band, 0, x_minus);
    store(&xm1, 0, project(band, 4, x_minus));
    store(&xm2, 0, project(band, 8, x_minus));
    const auto xm3 = project(band, 0xc, x_minus);
    store(&xp0, 0, project(band, 0, x_plus));
    store(&xp1, 0, project(band, 4, x_plus));
    store(&xp2, 0, project(band, 8, x_plus));
    const auto xp3 = project(band, 0xc, x_plus);
    const auto ym0 = project(band, 0, y_minus);
    const auto ym1 = project(band, 4, y_minus);
    store(&ym2, 0, project(band, 8, y_minus));
    store(&ym3, 0, project(band, 0xc, y_minus));
    store(&yp0, 0, project(band, 0, y_plus));
    store(&yp1, 0, project(band, 4, y_plus));
    store(&yp2, 0, project(band, 8, y_plus));
    store(&yp3, 0, project(band, 0xc, y_plus));

    store(output, 0xbc, ym0 - xm0);
    store(output, 0xc0, binding_subtract_float(ym1 + xm0, xm1));
    store(output, 0xc4, binding_subtract_float(binding_add_float(binding_load_float(ym2), xm1), xm2));
    store(output, 0xc8, binding_add_float(binding_load_float(ym3), xm2) - xm3);
    store(output, 0xcc, xm3);
    store(output, 0x80, binding_subtract_float(binding_load_float(yp0), xp0));
    store(output, 0x84, binding_subtract_float(binding_add_float(binding_load_float(yp1), xp0), xp1));
    store(output, 0x88, binding_subtract_float(binding_add_float(binding_load_float(yp2), xp1), xp2));
    store(output, 0x8c, binding_add_float(binding_load_float(yp3), xp2) - xp3);
    store(output, 0x90, xp3);

    // The bank stores can alias the endpoints; prepare these arguments afterward.
    TrackCurveCoefficients nominal_x, nominal_y;
    const auto nominal_end = spill_double(load(edge, 0x10));
    const auto nominal_start = spill_double(load(edge, 0xc));
    build_track_curve_005f65a0(track, nominal_start, nominal_end, 0, &nominal_x, &nominal_y);

    const auto sin_end = binding_sin(binding_load_double(&angle1));
    const auto end_offset = multiply_double(sin_end, at(edge, 0x1d));
    const auto final_end = spill_double(binding_add_float(end_offset, single(edge, 0x10)));
    const auto sin_start = binding_sin(binding_load_double(&angle0));
    const auto start_offset = multiply_double(sin_start, at(edge, 0x15));
    const auto final_start = spill_double(binding_add_float(start_offset, single(edge, 0xc)));
    build_track_curve_005f65a0(track, final_start, final_end, 0, curve_at(output, 0xd0), curve_at(output, 0xe4));

    for (Word i = 0; i != 5; ++i) {
        const Word x = 0xd0 + 4 * i;
        const Word y = 0xe4 + 4 * i;
        store(output, x, binding_subtract_float(load(output, x), nominal_x.values[i]));
        store(output, y, binding_subtract_float(load(output, y), nominal_y.values[i]));
    }
}

}

