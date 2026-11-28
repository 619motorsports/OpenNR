#include "physics/track_initialization.h"
#include "x87_trig.h"
#include "crt_binary_dispatch.h"
#include "x87_vector_normalize.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

namespace {
using Word = std::uint32_t;

__forceinline unsigned compare(long double left, const volatile float& right) {
    unsigned short status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    return status;
}

using nr2003::core::binding_load_float;

__forceinline long double add(long double left, const volatile float& right) {
    __asm__ volatile("fadds %1" : "+t"(left) : "m"(right));
    return left;
}

__forceinline long double subtract(long double left, const volatile float& right) {
    __asm__ volatile("fsubs %1" : "+t"(left) : "m"(right));
    return left;
}

__forceinline long double multiply(long double left, const volatile float& right) {
    __asm__ volatile("fmuls %1" : "+t"(left) : "m"(right));
    return left;
}

bool less(long double left, const volatile float& right) {
    return (compare(left, right) & 0x0500u) == 0x0100u;
}

bool greater(long double left, const volatile float& right) {
    return (compare(left, right) & 0x4100u) == 0;
}

long double position_wrap(float position, const volatile float& length, const volatile float& zero) {
    long double value = position;
    while (less(value, zero)) value = add(value, length);
    while (greater(value, length)) value = subtract(value, length);
    return value;
}

long double forward_wrap(Word first, Word second, const volatile float& length,
                         const volatile float& zero) {
    long double value;
    __asm__ volatile(
        "flds %2; fsubs %1; 1: fcoms %4; fnstsw %%ax; testb $5, %%ah;"
        "jp 2f; fadds %3; jmp 1b; 2:"
        : "=t"(value)
        : "m"(first), "m"(second), "m"(length), "m"(zero)
        : "ax", "cc");
    return value;
}

Word boundary_nonnegative(const nr::physics::TrackBoundary* boundary, const float& along,
    const float& lateral, const float& x, const float& y, const volatile float& zero) {
    const auto address = reinterpret_cast<std::uintptr_t>(boundary);
    const auto field = [address](unsigned offset) -> const volatile float& {
        return *reinterpret_cast<const volatile float*>(address + offset);
    };
    long double value;
    if (*reinterpret_cast<const volatile Word*>(address + 8)) {
        const auto dx = multiply(subtract(binding_load_float(x), field(0x14)), field(0x20));
        const auto dy = multiply(subtract(binding_load_float(y), field(0x18)), field(0x1c));
        value = dx - dy;
    } else {
        const auto edge = add(multiply(binding_load_float(along), field(0x10)), field(0x0c));
        value = subtract(edge, lateral);
    }
    return (compare(value, zero) & 0x0100u) == 0;
}
}

#if defined(NR2003_SERVER_TRACK_WRAP)
namespace nr2003::server {
extern float track_length_00bac988;
namespace {
const volatile float track_zero = 0.0F;
constexpr float pit_gate_width = 12.0f;
constexpr float vector_cutoff_006f7b88 = 0x1.79ca1p-67f;
constexpr float one = 1.0f;

unsigned compare_half(long double value, const volatile double& half) {
    unsigned short status;
    __asm__ volatile("fcompl %2; fnstsw %%ax" : "=a"(status) : "t"(value), "m"(half) : "st");
    return status;
}

bool replace_gate_edge(const float& value, const float& edge, const volatile double& half, bool minimum) {
    const auto order = compare(binding_load_float(value), edge);
    const auto span = compare_half(__builtin_fabsl(subtract(binding_load_float(value), edge)), half);
    const bool nearer = minimum ? (order & 0x0500) == 0x0100 : (order & 0x4100) == 0;
    return nearer ? (span & 0x0500) == 0x0100 : (span & 0x4100) == 0;
}

void wrap_pit_gate_edge(float& longitude, const volatile float& length) {
    const auto value = binding_load_float(longitude);
    if (!(compare(value, length) & 0x0100)) {
        core::binding_store_float(&longitude, crt_remainder_006c4d3a(value, binding_load_float(length)));
    } else if (less(value, track_zero)) {
        core::binding_store_float(&longitude, add(value, length));
    }
}
}

// Server 005F6580 has the same cutoff word and vector layout as Main 005F6A70.
void __cdecl normalize_track_vector_005f6580(float* vector) {
    core::normalize_vector_x87(vector, vector_cutoff_006f7b88, one);
}

// 0041DE80 extends the gate across the lane and keeps circular longitude bounds.
void __fastcall build_pit_rule_gate_0041de80(void*, void*, float* points) {
    const volatile float length = track_length_00bac988;
    const volatile double half = static_cast<double>(binding_load_float(length) * 0.5L);
    auto first = binding_load_float(points[1]);
    auto second = binding_load_float(points[3]);
    if ((compare_half(__builtin_fabsl(second - first), half) & 0x4100) == 0) {
        if (less(second, points[1])) second = add(second, length);
        else first = add(first, length);
    }
    float direction[]{
        static_cast<float>(second - first),
        static_cast<float>(subtract(binding_load_float(points[0]), points[2])),
        0.0f,
    };
    normalize_track_vector_005f6580(direction);
    const auto lateral = multiply(binding_load_float(direction[0]), pit_gate_width);
    const auto longitude = multiply(binding_load_float(direction[1]), pit_gate_width);
    core::binding_store_float(points + 4, add(lateral, points[2]));
    core::binding_store_float(points + 5, add(longitude, points[3]));
    core::binding_store_float(points + 6, add(lateral, points[0]));
    core::binding_store_float(points + 7, add(longitude, points[1]));
    wrap_pit_gate_edge(points[5], length);
    wrap_pit_gate_edge(points[7], length);

    auto* const words = reinterpret_cast<volatile Word*>(points);
    words[10] = words[1];
    words[11] = words[1];
    words[8] = words[0];
    words[9] = words[0];
    for (unsigned i = 2; i != 8; i += 2) {
        if (replace_gate_edge(points[i + 1], points[10], half, true)) words[10] = words[i + 1];
        if (replace_gate_edge(points[i + 1], points[11], half, false)) words[11] = words[i + 1];
        if (less(binding_load_float(points[i]), points[8])) words[8] = words[i];
        if (greater(binding_load_float(points[i]), points[9])) words[9] = words[i];
    }
}

// Server 005168BA matches Main 00516DAA with Server's track length.
long double __cdecl track_pair_forward_wrap_005168ba(Word first, Word second) {
    return forward_wrap(first, second, track_length_00bac988, track_zero);
}

// Server 00516B1A leaves the upper endpoint unchanged.
long double __cdecl track_position_wrap_00516b1a(Word position) {
    return position_wrap(__builtin_bit_cast(float, position), track_length_00bac988, track_zero);
}

// Server 005190E0 uses the same two boundary formulas as Main.
Word __fastcall track_boundary_nonnegative_005190e0(nr::physics::TrackBoundary* boundary,
    float along, float lateral, float x, float y) {
    return boundary_nonnegative(boundary, along, lateral, x, y, track_zero);
}
}
#else
namespace nr2003::core {
using nr::physics::track_float_00ba7218;
using nr::physics::track_float_00bad934;
using nr::physics::track_length_value_00bad918;
using nr::physics::track_zero_006ea454;

// The Main assembly callers read ST0 through the existing void symbols.
long double __cdecl track_pair_wrap_00516d3a(Word, Word) __asm__("?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z");
long double __cdecl track_pair_forward_wrap_00516daa(Word, Word) __asm__("?track_pair_forward_wrap_00516daa@core@nr2003@@YAXII@Z");
long double __cdecl track_position_wrap_0051700a(Word) __asm__("?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");

// Main 00516D3A applies at most one correction.
long double __cdecl track_pair_wrap_00516d3a(Word first, Word second) {
    const auto left = __builtin_bit_cast(float, first);
    const auto value = subtract(__builtin_bit_cast(float, second), left);
    if (less(value, track_float_00ba7218)) return add(value, track_length_value_00bad918);
    if (greater(value, track_float_00bad934)) return subtract(value, track_length_value_00bad918);
    return value;
}

// Main 00516DAA keeps the running distance in extended precision.
long double __cdecl track_pair_forward_wrap_00516daa(Word first, Word second) {
    return forward_wrap(first, second, track_length_value_00bad918, track_zero_006ea454);
}

// Main 0051700A leaves the upper endpoint unchanged.
// Evidence: ev_5954bc0cab2ec0dbafe7324eb5f538b9240cd7f1c382bdc05ee72c7175bd0e6c.
long double __cdecl track_position_wrap_0051700a(Word position) {
    return position_wrap(__builtin_bit_cast(float, position), track_length_value_00bad918, track_zero_006ea454);
}
}

namespace nr::physics {
// Main 005195D0 checks the signed distance without storing it as a float.
Word __fastcall track_boundary_nonnegative_005195d0(TrackBoundary* boundary,
    float along, float lateral, float x, float y) {
    return boundary_nonnegative(boundary, along, lateral, x, y, track_zero_006ea454);
}
}
#endif
