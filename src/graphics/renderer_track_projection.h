#pragma once

#include "../core/x87_trig.h"
#include <cstdint>
#include <cstring>

namespace nr::graphics::track_projection {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using nr2003::core::binding_store_float;
using nr2003::core::binding_tan;

constexpr double turn = 0x1.921fb54441c5fp+2;
constexpr double half_turn = turn / 2;
constexpr double projection_bias = 0x1.99999ap-3;
constexpr float edge_limit = 0x1.99999ap-4f;
constexpr float outside_edge = 0x1.a78438p+79f;

template<class T>
inline T read(const void* record, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(record) + offset, sizeof(value));
    return value;
}

template<class T>
inline void write(void* record, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(record) + offset, &value, sizeof(value));
}

template<class T>
inline T round(long double value) {
    volatile T rounded = static_cast<T>(value);
    return rounded;
}

inline float field(const void* record, unsigned offset) { return read<float>(record, offset); }
inline double wide(const void* record, unsigned offset) { return read<double>(record, offset); }
inline void store(void* record, unsigned offset, long double value) {
    binding_store_float(static_cast<Byte*>(record) + offset, value);
}

struct Widths { long double left, right; };

inline void store_curve(Byte* coefficients, long double begin, float end, Widths width) {
    const auto delta = begin - end;
    const auto cubic = round<float>((delta + delta) + (width.right + width.left));
    write(coefficients, 0, cubic);
    const auto quadratic = round<float>((end - begin) * 3 - (width.left + width.left + width.right));
    write(coefficients, 4, quadratic);
    store(coefficients, 8, width.left);
    store(coefficients, 12, begin);
    store(coefficients, 16, static_cast<long double>(cubic) * 3);
    store(coefficients, 20, static_cast<long double>(quadratic) + quadratic);
}

inline Byte* path_row(const void* path, Word index) {
    return read<Byte**>(path, 0x4e)[index];
}

inline bool straight(const void* output) { return read<Word>(output, 0) == 1; }

inline void clear_span_deltas(Byte* output) { std::memset(output + 0x78, 0, 24); }

// OpenGL 10013ED4 / DirectX 1000AFE4. The cap uses unclipped radii.
inline void project_first_edge(const void* path, Byte* output) {
    auto* const row = path_row(path, 0);
    const auto begin = static_cast<long double>(wide(row, 0x15));
    const auto end = round<float>(wide(row, 0x25));
    const auto left = binding_tan(field(row, 0x1d));
    const auto right = round<float>(binding_tan(field(row, 0x2d)));
    Widths widths;
    if (straight(output)) {
        widths = {left * field(output, 8), static_cast<long double>(right) * field(output, 8)};
    } else {
        const auto radius = field(output, 0x3c);
        const auto scale = field(output, 0x48);
        widths = {(static_cast<long double>(radius) - field(row, 0xc)) * scale * left,
                  (static_cast<long double>(radius) - field(row, 0x10)) * scale * right};
    }
    write(output, 0x50, -outside_edge);
    store(row, 0x21, widths.left);
    store(row, 0x31, widths.right);
    write(output, 0x54, Word{0});
    clear_span_deltas(output);
    store_curve(output + 0x60, begin, end, widths);
}

// OpenGL 10014164 / 10013FB4. DirectX 1000B274 / 1000B0C4.
inline void project_span(const void* path, Byte* output, Word index, bool last) {
    const auto row_index = last ? read<Word>(path, 0x42) : index;
    auto* const row = path_row(path, row_index - 1);
    auto* const span = output + index * 0x40;
    const auto begin = static_cast<long double>(wide(row, 0x15));
    const auto end = round<float>(wide(row, 0x25));
    auto first = field(row, 0xc);
    auto second = field(row, 0x10);
    const auto left = binding_tan(field(row, 0x1d));
    const auto right = round<float>(binding_tan(field(row, 0x2d)));
    Widths widths;
    if (straight(output)) {
        widths = {left * field(output, 8), static_cast<long double>(right) * field(output, 8)};
    } else {
        const auto radius = field(output, 0x3c);
        auto left_radius = static_cast<long double>(radius) - first;
        auto right_radius = round<float>(static_cast<long double>(radius) - second);
        const bool positive = radius >= 0;
        const auto limit = positive ? edge_limit : -edge_limit;
        const auto clips = [positive, limit](long double x) { return positive ? x < limit : x > limit; };
        if (clips(left_radius)) {
            left_radius = limit;
            if (!last) first = round<float>(static_cast<long double>(limit) - radius);
        }
        if (clips(right_radius)) {
            right_radius = limit;
            if (!last) second = round<float>(left_radius - radius);
        }
        const auto scale = field(output, 0x48);
        widths = last ? Widths{left * left_radius * scale, static_cast<long double>(right_radius) * right * scale}
                      : Widths{left * (left_radius * scale), static_cast<long double>(right_radius) * scale * right};
    }
    if (last) {
        write(span, 0x90, outside_edge);
        store(row, 0x21, widths.left);
        write(span, 0x94, Word{0});
        write(span, 0x98, 1.f);
        store(row, 0x31, widths.right);
        write(span, 0x9c, Word{0});
        store(span, 0x58, static_cast<long double>(outside_edge) - field(span, 0x50));
        store(span, 0x5c, static_cast<long double>(field(span, 0x94)) - field(span, 0x54));
        store_curve(span + 0xa0, begin, end, widths);
        clear_span_deltas(span);
    } else {
        store(row, 0x21, widths.left);
        store(row, 0x31, widths.right);
        write(span, 0x50, first);
        store(span, 0x54, static_cast<long double>(second) - first);
        store(span, 0x18, static_cast<long double>(first) - field(span, 0x10));
        store(span, 0x1c, static_cast<long double>(field(span, 0x54)) - field(span, 0x14));
        store_curve(span + 0x60, begin, end, widths);
        for (unsigned offset = 0; offset != 24; offset += 4)
            store(span, 0x38 + offset, static_cast<long double>(field(span, 0x60 + offset)) - field(span, 0x20 + offset));
    }
}

// OpenGL 10013B40 / DirectX 1000AC50. Each image supplies its own CRT math.
template<class SquareRoot, class Cosine, class Sine>
long double build(const void* path, Word start_bits, void* result,
                  SquareRoot square_root, Cosine cosine, Sine sine) {
    auto* const output = static_cast<Byte*>(result);
    const auto start_x = wide(path, 0x10);
    const auto start_y = wide(path, 0x18);
    const auto end_x = wide(path, 0x28);
    const auto end_y = wide(path, 0x30);
    write(output, 0, 1u + (read<Word>(path, 0xc) != 0));
    write(output, 0x4c, read<Word>(path, 0x42));
    write(output, 4, start_bits);
    double x, y;
    if (straight(output)) {
        x = round<double>(static_cast<long double>(end_x) - start_x);
        y = round<double>(static_cast<long double>(end_y) - start_y);
        const auto distance = round<double>(square_root(static_cast<long double>(x) * x + static_cast<long double>(y) * y));
        x = round<double>(static_cast<long double>(x) / distance);
        y = round<double>(static_cast<long double>(y) / distance);
        store(output, 8, distance);
        store(output, 0xc, 1.0L / distance);
        write(output, 0x10, Word{0});
        store(output, 0x14, (distance + static_cast<long double>(projection_bias)) / distance);
        store(output, 0x30, x);
        store(output, 0x34, y);
        store(output, 0x38, -static_cast<long double>(field(output, 0x34)));
        write(output, 0x3c, read<Word>(output, 0x30));
        store(output, 0x30, static_cast<long double>(field(output, 0x30)) * field(output, 0xc));
        store(output, 0x34, static_cast<long double>(field(output, 0x34)) * field(output, 0xc));
        store(output, 0x28, start_x);
        store(output, 0x2c, start_y);
    } else {
        auto sweep = round<double>(static_cast<long double>(wide(path, 0x38)) - wide(path, 0x20));
        if (sweep > half_turn) sweep = round<double>(static_cast<long double>(sweep) - turn);
        else if (sweep < -half_turn) sweep = round<double>(turn + static_cast<long double>(sweep));
        store(output, 0x44, wide(path, 0x20));
        store(output, 0x48, sweep);
        store(output, 0x40, 1.0L / sweep);
        x = round<double>(cosine(wide(path, 0x20)));
        y = round<double>(sine(wide(path, 0x20)));
        const auto dx = round<double>(static_cast<long double>(wide(path, 0x28)) - wide(path, 0x10));
        const auto dy = round<double>(static_cast<long double>(wide(path, 0x30)) - wide(path, 0x18));
        const auto chord_square = round<double>(static_cast<long double>(dx) * dx + static_cast<long double>(dy) * dy);
        const auto cross = static_cast<long double>(dy) * x - static_cast<long double>(dx) * y;
        const auto divisor = round<double>(cross + cross);
        const auto radius = round<double>(static_cast<long double>(chord_square) / divisor);
        const auto distance = round<double>(static_cast<long double>(sweep) * radius);
        const auto cx = round<double>(wide(path, 0x10) - static_cast<long double>(radius) * y);
        const auto cy = round<double>(static_cast<long double>(radius) * x + wide(path, 0x18));
        store(output, 0x3c, radius);
        store(output, 0x28, cx);
        store(output, 0x2c, cy);
        store(output, 0x30, y);
        round<float>(x);
        store(output, 0x34, -static_cast<long double>(x));
        write(output, 0x10, 1.f);
        if (sweep < 0) {
            store(output, 0x30, -static_cast<long double>(field(output, 0x30)));
            store(output, 0x34, -static_cast<long double>(field(output, 0x34)));
            write(output, 0x10, -1.f);
        }
        store(output, 0x38, __builtin_fabsl(radius));
        store(output, 8, distance);
        store(output, 0xc, 1.0L / distance);
        store(output, 0x14, (distance + static_cast<long double>(projection_bias)) / distance);
    }
    store(output, 0x18, x);
    store(output, 0x1c, y);
    write(output, 0x20, Word{0});
    const auto projection = static_cast<long double>(x) * start_x + static_cast<long double>(y) * start_y;
    round<float>(projection);
    store(output, 0x24, -projection);
    project_first_edge(path, output);
    for (Word index = 1; static_cast<std::int32_t>(index) <= read<std::int32_t>(output, 0x4c); ++index)
        project_span(path, output, index, false);
    project_span(path, output, read<Word>(output, 0x4c), true);
    return static_cast<long double>(read<float>(&start_bits, 0)) + field(output, 8);
}

} // namespace nr::graphics::track_projection
