#include "../core/x87_trig.h"
#include "runtime/rts_startup.h"

#include <array>
#include <cstdint>
#include <cstring>
#include <utility>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {

void* __fastcall initialize_dxg_track_sample_geometry_10041640(void*, void*, std::uint8_t, double,
    double, const void*, void*, void*, void*, void*, double, double, std::uint8_t, void*);
const void* const* dxg_track_sample_geometry_vtable_1009a970();

namespace {

using Real = long double;
using Byte = std::uint8_t;
using Count = std::int32_t;
using nr2003::core::binding_sincos;

struct Vector { float x, y, z; };
struct Basis { float cosine, sine; };

template<class T>
T get(const void* object, int offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof(value));
    return value;
}

template<class T>
void put(void* object, int offset, T value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof(value));
}

float scalar(const void* object, int offset) { return get<float>(object, offset); }
Real real(const void* object, int offset) { return scalar(object, offset); }

// 10043970–10043B42 and 10044130–10044202.
template<bool Simple>
Basis orientation(const void* sample, bool turn, float phase) {
    if (!turn) return {scalar(sample, Simple ? 0x1d8 : 0x1c8), scalar(sample, Simple ? 0x1dc : 0x1cc)};
    const int offset = Simple ? 0x1e0 : 0x1d0;
    const float angle = static_cast<float>(static_cast<Real>(phase) * real(sample, offset + 4) + real(sample, offset));
    Basis result;
    binding_sincos(angle, result.cosine, result.sine);
    return result;
}

template<bool Simple, bool Finish>
void __fastcall direction(void* sample, void*, Vector* output) {
    const bool turn = get<Byte>(sample, Simple ? 0x1e8 : 0x1d8) != 0;
    Basis axes;
    if constexpr (!Finish) {
        if (turn) binding_sincos(scalar(sample, Simple ? 0x1e0 : 0x1d0), axes.cosine, axes.sine);
        else axes = orientation<Simple>(sample, false, 0.0f);
        *output = {-axes.cosine, -axes.sine, 0.0f};
    } else {
        if (turn) {
            const int offset = Simple ? 0x1e0 : 0x1d0;
            const float angle = static_cast<float>(real(sample, offset + 4) + real(sample, offset));
            binding_sincos(angle, axes.cosine, axes.sine);
        } else {
            axes = orientation<Simple>(sample, false, 0.0f);
        }
        *output = {axes.cosine, axes.sine, 0.0f};
    }
}

template<int Edge>
void __fastcall simple_normal(void* sample, void*, Vector* output, float phase) {
    constexpr int offset = 0x1c0 + Edge * 12;
    const auto axes = orientation<true>(sample, get<Byte>(sample, 0x1e9 + Edge) != 0, phase);
    output->x = static_cast<float>(-(static_cast<Real>(axes.sine) * real(sample, offset + 4)));
    output->y = static_cast<float>(static_cast<Real>(axes.cosine) * real(sample, offset));
    output->z = scalar(sample, offset + 8);
}

// 1004A5A0–1004A601: the stock seed and four extended-precision Newton steps.
Real reciprocal_root(float value) {
    const auto seed = (0xbe7ffffdu - __builtin_bit_cast(std::uint32_t, value)) >> 1;
    Real estimate = __builtin_bit_cast(float, seed);
    const Real half = static_cast<Real>(value) * 0.5L;
    for (int i = 0; i != 4; ++i) estimate = (1.5L - estimate * estimate * half) * estimate;
    return estimate;
}

// 10043D70–10043F48 / 10043F50–10044125, with leaves 1004A510 and 1004A570.
template<int Edge>
void __fastcall banked_normal(void* sample, void*, Vector* output, float phase) {
    const auto [cosine, sine] = orientation<false>(sample, get<Byte>(sample, 0x1d8) != 0, phase);
    const Real t = phase;
    const float inverse_span = static_cast<float>(1.0L / (t * real(sample, 0x1dd) + real(sample, 0x1d9)));
    const float across = static_cast<float>(-((((t * real(sample, 0x1ed) + real(sample, 0x1f1)) * t +
        real(sample, 0x1f9)) * t + real(sample, 0x1fd)) * inverse_span));
    const float inverse_scale = static_cast<float>(1.0L / (t * real(sample, 0x1c4) + real(sample, 0x1c0)));
    const float z = static_cast<float>(t * real(sample, 0x1e9) + real(sample, 0x1e5));
    const Real mixed_derivative = ((t * real(sample, 0x205) + real(sample, 0x20d)) * t + real(sample, 0x1f9)) * z;
    const Real start_derivative = (t * real(sample, 0x201) + real(sample, 0x209)) * t + real(sample, 0x1f5);
    const Real change_in_span = (static_cast<Real>(z) * real(sample, 0x1dd) + real(sample, 0x1e1)) * across;
    const Real along = -(((mixed_derivative + start_derivative) + change_in_span) * inverse_scale);
    const float raw_x = static_cast<float>(cosine * along - static_cast<Real>(across) * sine);
    const Real raw_y = sine * along + static_cast<Real>(across) * cosine;
    const float rounded_y = static_cast<float>(raw_y);
    const Real scale = reciprocal_root(static_cast<float>(raw_y * rounded_y + static_cast<Real>(raw_x) * raw_x + 1.0L));
    const float n = static_cast<float>(scale);
    const float x = static_cast<float>(scale * raw_x);
    const float y = static_cast<float>(static_cast<Real>(n) * rounded_y);

    switch (get<Count>(sample, 0x211 + Edge * 4)) {
    case 0:
        output->x = static_cast<float>(static_cast<Real>(n) * sine - static_cast<Real>(y) * 0.0L);
        output->y = static_cast<float>(static_cast<Real>(x) * 0.0L - static_cast<Real>(n) * cosine);
        output->z = static_cast<float>(static_cast<Real>(y) * cosine - static_cast<Real>(x) * sine);
        break;
    case 1:
        // 100440C3 reads the same x slot as 100440BC, rather than the adjacent y slot.
        *output = {x, Edge == 0 ? y : x, n};
        break;
    case 2:
        output->x = static_cast<float>(static_cast<Real>(y) * 0.0L - static_cast<Real>(n) * sine);
        output->y = static_cast<float>(static_cast<Real>(n) * cosine - static_cast<Real>(x) * 0.0L);
        output->z = static_cast<float>(static_cast<Real>(x) * sine - static_cast<Real>(y) * cosine);
        break;
    }
}

template<bool Simple>
const void* const* overlay_vtable() {
    static const auto slots = [] {
        std::array<const void*, 13> result;
        std::memcpy(result.data(), dxg_track_sample_geometry_vtable_1009a970(), 9 * sizeof(result[0]));
        if constexpr (Simple) {
            result[9] = reinterpret_cast<const void*>(&simple_normal<0>);
            result[10] = reinterpret_cast<const void*>(&simple_normal<1>);
        } else {
            result[9] = reinterpret_cast<const void*>(&banked_normal<0>);
            result[10] = reinterpret_cast<const void*>(&banked_normal<1>);
        }
        result[11] = reinterpret_cast<const void*>(&direction<Simple, false>);
        result[12] = reinterpret_cast<const void*>(&direction<Simple, true>);
        return result;
    }();
    return slots.data();
}

void initialize_orientation(void* sample, const void* source, bool turn, int straight_offset, int turn_offset) {
    if (turn) {
        put(sample, turn_offset, scalar(source, 0x44));
        put(sample, turn_offset + 4, scalar(source, 0x48));
    } else {
        put(sample, straight_offset, scalar(source, 0x3c));
        put(sample, straight_offset + 4, -scalar(source, 0x38));
    }
}

void initialize_simple_edge(void* sample, int edge, Count side, bool turn) {
    const int offset = 0x1c0 + edge * 12;
    if (side >= 0 && side <= 2) {
        const float sign = side == 0 ? -1.0f : side == 2 ? 1.0f : 0.0f;
        put(sample, offset, sign);
        put(sample, offset + 4, sign);
        put(sample, offset + 8, side == 1 ? 1.0f : 0.0f);
    }
    put<Byte>(sample, 0x1e9 + edge, turn && (side == 0 || side == 2));
}

std::pair<Real, Real> cubic_terms(const void* section) {
    const Real fall = static_cast<Real>(get<double>(section, 0x15)) - get<double>(section, 0x25);
    const Real start = real(section, 0x21);
    const Real end = real(section, 0x31);
    return {(end + start) + (fall + fall),
        (static_cast<Real>(get<double>(section, 0x25)) - get<double>(section, 0x15)) * 3.0L - (start + start + end)};
}

constexpr float lower_snap = 0.001f;
constexpr float upper_snap = 0.999f;
constexpr float initial_upper_snap = 0.995f;
constexpr float last_upper_snap = 0.99f;
constexpr double inside_margin = 0.001;

template<bool Simple> constexpr int clip_offset = Simple ? 0x1eb : 0x219;

float rounded(Real value) {
    float result;
    nr2003::core::binding_store_float(&result, value);
    return result;
}

Vector sample_corner(const void* sample, bool upper) {
    const int offset = upper ? 0x1a8 : 0x178;
    return {scalar(sample, offset), scalar(sample, offset + 4), scalar(sample, offset + 8)};
}

Vector interpolate(Vector first, Vector last, Real t) {
    const auto axis = [t](float a, float b) { return rounded((static_cast<Real>(b) - a) * t + a); };
    return {axis(first.x, last.x), axis(first.y, last.y), axis(first.z, last.z)};
}

Vector evaluate_position(const void* sample, Real t) {
    const auto axis = [&](int offset) {
        Real value = real(sample, offset) * t;
        for (int i = 4; i < 16; i += 4) value = (value + real(sample, offset + i)) * t;
        return rounded(value + real(sample, offset + 16));
    };
    return {axis(4), axis(0x18), axis(0x2c)};
}

Vector evaluate_full_end(const void* sample) {
    const auto axis = [&](int offset) {
        return rounded((((real(sample, offset + 4) + real(sample, offset)) + real(sample, offset + 8)) +
            real(sample, offset + 12)) + real(sample, offset + 16));
    };
    return {axis(4), axis(0x18), axis(0x2c)};
}

// 1004AEF0 / 1004BA10: the two endpoint path uses the straight chord.
template<bool Simple>
void __fastcall clipped_endpoints(void* sample, void*, Vector* positions, float* parameters) {
    const auto a = sample_corner(sample, false);
    const auto b = sample_corner(sample, true);
    const auto low = scalar(sample, clip_offset<Simple>), high = scalar(sample, clip_offset<Simple> + 4);
    parameters[0] = low < lower_snap ? 0.f : low;
    parameters[1] = high > upper_snap ? 1.f : high;
    positions[0] = low < lower_snap ? a : interpolate(a, b, low);
    positions[1] = high > upper_snap ? b : interpolate(a, b, high);
}

// 1004B120 / 1004BC40: clip the two end chords, not the interior polynomial.
template<bool Simple>
Count __fastcall clipped_samples(void* sample, void*, Count, float step, Vector* positions, float* parameters) {
    const auto low = scalar(sample, clip_offset<Simple>), high = scalar(sample, clip_offset<Simple> + 4);
    Count used = 1;
    Real phase = 0.L;
    if (low < lower_snap) {
        positions[0] = sample_corner(sample, false);
        parameters[0] = 0.f;
    } else {
        while (phase < low) phase += step;
        const auto before_phase = phase - step;
        const auto a = before_phase < lower_snap ? sample_corner(sample, false) : evaluate_position(sample, before_phase);
        const auto b = phase > initial_upper_snap ? sample_corner(sample, true) : evaluate_position(sample, phase);
        positions[0] = interpolate(a, b, (low - before_phase) / (phase - before_phase));
        parameters[0] = low;
        positions[1] = b;
        parameters[1] = phase > initial_upper_snap ? 1.f : rounded(phase);
        if (phase >= high) {
            if (high < upper_snap) {
                positions[1] = interpolate(positions[0], b, (static_cast<Real>(high) - low) / (phase - low));
                parameters[1] = high;
            }
            return 2;
        }
        used = 2;
    }
    for (phase += step; phase < static_cast<Real>(high) - inside_margin; phase += step) {
        positions[used] = evaluate_position(sample, phase);
        parameters[used++] = rounded(phase);
    }
    const auto past_last = phase > last_upper_snap ? 1.L : phase;
    auto end = phase > last_upper_snap ? sample_corner(sample, true) : evaluate_position(sample, phase);
    if (high < upper_snap) {
        const auto previous = past_last - step;
        end = interpolate(positions[used - 1], end, (high - previous) / (past_last - previous));
    }
    positions[used] = end;
    parameters[used] = high;
    return used + 1;
}

// 1004B4E0 / 1004C000: a limited run appends the full end when it reaches the clip.
template<bool Simple>
Count __fastcall clipped_range(void* sample, void*, Count count, float first, float step,
                              Vector* positions, float* parameters) {
    const auto high = scalar(sample, clip_offset<Simple> + 4);
    Real phase = first;
    Count used = 0;
    for (; used < count && phase < high; phase += step, ++used) {
        positions[used] = evaluate_position(sample, phase);
        parameters[used] = rounded(phase);
    }
    if (used < count) {
        positions[used] = evaluate_full_end(sample);
        parameters[used++] = rounded(phase);
    }
    return used;
}

template<int Edge>
void sample_normal(void* sample, Vector* output, float phase) {
    using Call = void (__thiscall*)(void*, Vector*, float);
    const auto* const table = get<const void* const*>(sample, 0);
    get<Call>(table, (9 + Edge) * sizeof(void*))(sample, output, phase);
}

template<bool Simple, int Edge>
void __fastcall clipped_endpoint_normals(void* sample, void*, Vector* output, Count offset) {
    const auto low = scalar(sample, clip_offset<Simple>);
    sample_normal<Edge>(sample, output, low < lower_snap ? 0.f : low);
    const auto high = scalar(sample, clip_offset<Simple> + 4);
    sample_normal<Edge>(sample, output + offset, high > upper_snap ? 1.f : high);
}

template<bool Simple, int Edge>
Count __fastcall clipped_normals(void* sample, void*, Count, float step, Vector* output) {
    const auto low = scalar(sample, clip_offset<Simple>);
    float phase = 0.f;
    Count used = 1;
    if (low < lower_snap) {
        sample_normal<Edge>(sample, output, 0.f);
    } else {
        Real cursor = 0.L;
        while (cursor < low) cursor += step;
        phase = rounded(cursor);
        sample_normal<Edge>(sample, output, low);
        sample_normal<Edge>(sample, output + 1, phase > initial_upper_snap ? 1.f : phase);
        const auto high = scalar(sample, clip_offset<Simple> + 4);
        if (phase >= high) {
            if (high < upper_snap) sample_normal<Edge>(sample, output + 1, high);
            return 2;
        }
        used = 2;
    }
    for (;;) {
        const auto next = static_cast<Real>(phase) + step;
        phase = rounded(next);
        if (!(next < real(sample, clip_offset<Simple> + 4) - inside_margin)) break;
        sample_normal<Edge>(sample, output + used++, phase);
    }
    sample_normal<Edge>(sample, output + used++, scalar(sample, clip_offset<Simple> + 4));
    return used;
}

template<bool Simple, int Edge>
Count __fastcall clipped_normal_range(void* sample, void*, Count count, float phase, float step, Vector* output) {
    Real current = phase;
    Count used = 0;
    while (used < count && current < real(sample, clip_offset<Simple> + 4)) {
        sample_normal<Edge>(sample, output + used++, phase);
        current = static_cast<Real>(phase) + step;
        phase = rounded(current);
    }
    if (used < count) sample_normal<Edge>(sample, output + used++, scalar(sample, clip_offset<Simple> + 4));
    return used;
}

template<bool Simple> const void* const* clipped_table();
template<bool Simple>
void* __fastcall delete_clipped_sample(void* sample, void*, std::uint32_t flags) {
    put(sample, 0, clipped_table<Simple>());
    if (flags & 1) ::_memFree(sample);
    return sample;
}

template<bool Simple>
const void* const* clipped_table() {
    static const void* const table[]{
        reinterpret_cast<const void*>(clipped_samples<Simple>),
        reinterpret_cast<const void*>(clipped_range<Simple>),
        reinterpret_cast<const void*>(clipped_endpoints<Simple>),
        reinterpret_cast<const void*>(clipped_normals<Simple, 0>),
        reinterpret_cast<const void*>(clipped_normals<Simple, 1>),
        reinterpret_cast<const void*>(clipped_normal_range<Simple, 0>),
        reinterpret_cast<const void*>(clipped_normal_range<Simple, 1>),
        reinterpret_cast<const void*>(clipped_endpoint_normals<Simple, 0>),
        reinterpret_cast<const void*>(clipped_endpoint_normals<Simple, 1>),
        reinterpret_cast<const void*>(Simple ? simple_normal<0> : banked_normal<0>),
        reinterpret_cast<const void*>(Simple ? simple_normal<1> : banked_normal<1>),
        reinterpret_cast<const void*>(direction<Simple, false>),
        reinterpret_cast<const void*>(direction<Simple, true>),
        reinterpret_cast<const void*>(delete_clipped_sample<Simple>),
    };
    return table;
}

// 10044330 / 100443B0: remap both rows of nine UV coefficients.
template<bool Simple>
void set_clip(void* sample, double begin, double end) {
    put(sample, 0, clipped_table<Simple>());
    const auto low = rounded(begin), high = rounded(end);
    put(sample, clip_offset<Simple>, low);
    put(sample, clip_offset<Simple> + 4, high);
    const auto width = rounded(static_cast<Real>(high) - low);
    for (int row = 0; row < 2; ++row) {
        for (int slot = 0; slot < 9; ++slot) {
            const int offset = 0x54 + 0x10 * row + 0x20 * slot;
            const auto base = real(sample, offset);
            const auto upper = base + real(sample, offset + 4);
            const auto delta = rounded(upper - base);
            const auto first = upper - (static_cast<Real>(high) / width) * delta;
            const auto last = ((1.L - low) / width) * delta + base;
            put(sample, offset, rounded(first));
            put(sample, offset + 4, rounded(last - first));
        }
    }
}

} // namespace

// 100437F0–10043967, vtable 1009A9DC. Caller allocates 0x1EB bytes.
void* __fastcall construct_dxg_overlay_sample_100437f0(void* sample, void*, Byte kind, double station_a,
    double station_b, const void* source, void* basis, void* controls_a, void* controls_b, void* first,
    void* last, Count side_a, Count side_b, double height_a, double height_b, void* mix) {
    initialize_dxg_track_sample_geometry_10041640(sample, nullptr, kind, station_a, station_b, source,
        controls_a, controls_b, first, last, height_a, height_b, 0, mix);
    put(sample, 0, overlay_vtable<true>());
    const bool turn = get<Count>(basis, 0) == 2;
    put<Byte>(sample, 0x1e8, turn);
    initialize_orientation(sample, basis, turn, 0x1d8, 0x1e0);
    initialize_simple_edge(sample, 0, side_a, turn);
    initialize_simple_edge(sample, 1, side_b, turn);
    return sample;
}

// 10043B50–10043D66, vtable 1009AA10. Caller allocates 0x219 bytes.
void* __fastcall construct_dxg_overlay_sample_10043b50(void* sample, void*, Byte kind, double station_a,
    double station_b, const void* source, void* basis, void* controls_a, void* controls_b, void* first,
    void* last, Count side_a, Count side_b, double height_a, double height_b, void* mix) {
    initialize_dxg_track_sample_geometry_10041640(sample, nullptr, kind, station_a, station_b, source,
        controls_a, controls_b, first, last, height_a, height_b, 1, mix);
    put(sample, 0, overlay_vtable<false>());
    put(sample, 0x1dd, 0.0f);
    const float span = static_cast<float>(real(last, 0x10) - real(first, 0x10));
    put(sample, 0x1d9, span);
    const Count mode = get<Count>(basis, 0);
    const auto inverse_scale = [=](Real station) {
        const Real factor = mode == 1 ? real(basis, 0xc) : 1.0L / ((real(basis, 0x3c) - station) * real(basis, 0x48));
        return 1.0L / factor;
    };
    const Real scale = inverse_scale(station_a);
    put(sample, 0x1c0, static_cast<float>(scale));
    const bool turn = mode == 2;
    put<Byte>(sample, 0x1d8, turn);
    put(sample, 0x1c4, static_cast<float>(inverse_scale(station_b) - scale));
    const Real phase = (station_a - real(first, 0xc)) / span;
    put(sample, 0x1e5, static_cast<float>(phase));
    put(sample, 0x1e9, static_cast<float>((station_b - real(first, 0x10)) / span - phase));
    put(sample, 0x1e1, static_cast<float>(real(first, 0x10) - real(first, 0xc)));
    initialize_orientation(sample, basis, turn, 0x1c8, 0x1d0);
    put(sample, 0x211, side_a);
    put(sample, 0x215, side_b);
    const auto [a3, a2] = cubic_terms(first);
    const auto [b3, b2] = cubic_terms(last);
    put(sample, 0x1ed, static_cast<float>(b3 - a3));
    put(sample, 0x1f1, static_cast<float>(b2 - a2));
    put(sample, 0x1f5, scalar(first, 0x21));
    put(sample, 0x1f9, static_cast<float>(real(last, 0x21) - real(first, 0x21)));
    put(sample, 0x1fd, static_cast<float>(static_cast<Real>(get<double>(last, 0x15)) - get<double>(first, 0x15)));
    put(sample, 0x201, static_cast<float>(a3 * 3.0L));
    put(sample, 0x205, static_cast<float>(b3 * 3.0L - a3 * 3.0L));
    put(sample, 0x209, static_cast<float>(a2 + a2));
    put(sample, 0x20d, static_cast<float>((b2 + b2) - (a2 + a2)));
    return sample;
}

// 10044210. The clipped banked sample keeps the base normal and direction callbacks.
void* __fastcall construct_dxg_overlay_sample_10044210(void* sample, void*, double begin, double end,
    Byte kind, double station_a, double station_b, const void* source, void* association,
    void* controls_a, void* controls_b, void* first, void* last, Count side_a, Count side_b,
    double height_a, double height_b, void* mix) {
    construct_dxg_overlay_sample_10043b50(sample, nullptr, kind, station_a, station_b, source, association,
        controls_a, controls_b, first, last, side_a, side_b, height_a, height_b, mix);
    set_clip<false>(sample, begin, end);
    return sample;
}

// 100442A0. The simple variant uses the same clipping with its own layout.
void* __fastcall construct_dxg_overlay_sample_100442a0(void* sample, void*, double begin, double end,
    Byte kind, double station_a, double station_b, const void* source, void* association,
    void* controls_a, void* controls_b, void* first, void* last, Count side_a, Count side_b,
    double height_a, double height_b, void* mix) {
    construct_dxg_overlay_sample_100437f0(sample, nullptr, kind, station_a, station_b, source, association,
        controls_a, controls_b, first, last, side_a, side_b, height_a, height_b, mix);
    set_clip<true>(sample, begin, end);
    return sample;
}

} // namespace nr::graphics
