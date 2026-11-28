#include "ogl_track_mesh.h"
#include "ogl_first_context.h"
#include "ogl_material_draw.h"
#include "ogl_perspective_view.h"
#include "../core/x87_trig.h"

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using nr2003::core::binding_atan;
using nr2003::core::binding_cos;
using nr2003::core::binding_sin;
using nr2003::core::binding_store_float;

constexpr double half_turn = 0x1.921fb54441c5fp+1;
constexpr double turn = half_turn * 2;
constexpr double minimum_sine = 0x1.a36e2eb1c432dp-14;
constexpr float sagitta_limit = 0x1.99999ap-4f;
constexpr float height_tolerance = 0x1.99999ap-7f;
constexpr float weight_scale = 0x1.eb851ep-7f;

float field(const void* object, unsigned offset) {
    return ogl_module_field<float>(object, offset);
}

double wide(const void* object, unsigned offset) {
    return ogl_module_field<double>(object, offset);
}

void store(void* object, unsigned offset, long double value) {
    binding_store_float(static_cast<Byte*>(object) + offset, value);
}

float rounded(long double value) {
    volatile float result = static_cast<float>(value);
    return result;
}

long double root(long double value) {
    __asm__ volatile("fsqrt" : "+t"(value));
    return value;
}

std::int32_t truncate(long double value) {
    // 10059614 consumes ST(0) and returns EDX:EAX.
    Word low, high;
    __asm__ volatile("call *%2" : "=&a"(low), "=&d"(high)
                     : "r"(&truncate_ogl_x87_10059614), "t"(value) : "ecx", "cc", "memory", "st");
    return static_cast<std::int32_t>(low);
}

void add_bounds(void* mesh, long double x, long double y, long double z) {
    auto& initialized = ogl_frame_field<Byte>(mesh, 0x5c);
    if (initialized == 0) {
        store(mesh, 0x50, x);
        store(mesh, 0x44, x);
        initialized = 1;
        store(mesh, 0x54, y);
        store(mesh, 0x48, y);
        store(mesh, 0x58, z);
        store(mesh, 0x4c, z);
        return;
    }
    if (x > field(mesh, 0x50)) store(mesh, 0x50, x);
    if (x < field(mesh, 0x44)) store(mesh, 0x44, x);
    if (y > field(mesh, 0x54)) store(mesh, 0x54, y);
    if (y < field(mesh, 0x48)) store(mesh, 0x48, y);
    if (z > field(mesh, 0x58)) store(mesh, 0x58, z);
    if (z < field(mesh, 0x4c)) store(mesh, 0x4c, z);
}

void add_end_bounds(void* mesh, const void* archive, unsigned x_offset) {
    const auto y = rounded(wide(archive, x_offset + 8));
    const auto x = rounded(wide(archive, x_offset));
    auto& initialized = ogl_frame_field<Byte>(mesh, 0x5c);
    if (!initialized) {
        ogl_frame_field<float>(mesh, 0x50) = x;
        ogl_frame_field<float>(mesh, 0x44) = x;
        ogl_frame_field<Word>(mesh, 0x58) = 0;
        initialized = 1;
        ogl_frame_field<float>(mesh, 0x54) = y;
        ogl_frame_field<float>(mesh, 0x48) = y;
        ogl_frame_field<Word>(mesh, 0x4c) = 0;
    } else {
        add_bounds(mesh, x, y, 0.0L);
    }
}

// 1003CE03..1003D145: homogeneous mesh corners and the bounding sphere.
void finish_bounds(void* mesh) {
    auto* const surfaces = ogl_frame_field<void**>(mesh, 0x18);
    for (std::int32_t i = 0; i < ogl_frame_field<std::int32_t>(mesh, 0x14); ++i) {
        const auto* surface = surfaces[i];
        for (unsigned corner = 0x1e8; corner != 0x228; corner += 0x10) {
            const auto reciprocal = rounded(1.0L / field(surface, corner + 0xc));
            const auto z = static_cast<long double>(field(surface, corner + 8)) * reciprocal;
            const auto y = static_cast<long double>(field(surface, corner + 4)) * reciprocal;
            const auto x = static_cast<long double>(field(surface, corner)) * reciprocal;
            add_bounds(mesh, x, y, z);
        }
    }
    const auto x = (static_cast<long double>(field(mesh, 0x50)) + field(mesh, 0x44)) * 0.5L;
    store(mesh, 0x1ad, x);
    const auto y = (static_cast<long double>(field(mesh, 0x54)) + field(mesh, 0x48)) * 0.5L;
    store(mesh, 0x1b1, y);
    const auto z = rounded((static_cast<long double>(field(mesh, 0x58)) + field(mesh, 0x4c)) * 0.5L);
    ogl_frame_field<float>(mesh, 0x1b5) = z;
    const auto dx = rounded(x - field(mesh, 0x44));
    const auto dy = y - field(mesh, 0x48);
    const auto dz = static_cast<long double>(z) - field(mesh, 0x4c);
    store(mesh, 0x70, root((dz * dz + dy * dy) + static_cast<long double>(dx) * dx));
}

long double quartic(const void* coefficients, long double t) {
    auto value = static_cast<long double>(field(coefficients, 0)) * t;
    for (unsigned offset = 4; offset != 16; offset += 4)
        value = (value + field(coefficients, offset)) * t;
    return value + field(coefficients, 16);
}

// 1003DA90: measure height errors at the three quarter points.
Word subdivide_height(float first, float last, const void* numerator, const void* denominator, float& largest) {
    const auto start_numerator = quartic(numerator, first);
    const auto start_denominator = quartic(denominator, first);
    const auto end_numerator = rounded(quartic(numerator, last));
    const auto end_denominator = rounded(quartic(denominator, last));
    const auto width = static_cast<long double>(last) - first;
    const auto begin_height = start_numerator / start_denominator;
    const auto change = static_cast<long double>(end_numerator) / end_denominator - begin_height;
    const auto error_at = [&](float phase) {
        const auto point = width * phase + first;
        const auto top = rounded(quartic(numerator, point));
        const auto bottom = rounded(quartic(denominator, point));
        return __builtin_fabsl(change * phase + begin_height - static_cast<long double>(top) / bottom);
    };
    const auto quarter = rounded(error_at(0.25f));
    const auto half = rounded(error_at(0.5f));
    const auto three_quarters = error_at(0.75f);
    auto peak = static_cast<long double>(half) > three_quarters ? static_cast<long double>(half) : three_quarters;
    if (quarter > peak) peak = quarter;
    if (largest > peak) peak = largest;
    largest = rounded(peak);
    if (quarter <= height_tolerance && half <= height_tolerance && three_quarters <= height_tolerance) return 1;
    const auto midpoint = rounded((static_cast<long double>(first) + last) * 0.5L);
    const auto left = subdivide_height(first, midpoint, numerator, denominator, largest);
    return left + subdivide_height(midpoint, last, numerator, denominator, largest);
}

// 1003DD50 calls the rational height sampler and clips the public count.
std::int32_t count_surface_steps(const void* surface, float& largest) {
    const auto* bytes = static_cast<const Byte*>(surface);
    const auto steps = static_cast<std::int32_t>(subdivide_height(0, 1, bytes + 0x2c, bytes + 0x40, largest));
    return steps > 62 ? 62 : steps;
}

// 1003D8E0: sample paired surface rows to measure the greatest slope change.
std::int32_t paired_slope_steps(void* mesh) {
    using Sample = void (__thiscall*)(void*, Word, Word, float*, void*);
    std::int32_t largest = 0;
    for (std::int32_t i = 0; i < ogl_frame_field<std::int32_t>(mesh, 0x1c); ++i) {
        auto* const component = ogl_frame_field<void**>(mesh, 0x20)[i];
        auto* const right = ogl_module_field<void*>(component, 8);
        auto* const left = ogl_module_field<void*>(component, 4);
        if (!ogl_module_field<Byte>(right, 0x1e5)) continue;
        float rows[2][10][4];
        for (auto& row : rows) {
            for (auto& point : row) {
                point[0] = point[1] = point[2] = 0.0f;
                point[3] = 1.0f;
            }
        }
        float matrix[16];
        Byte scratch[40];
        initialize_ogl_perspective_matrix_10058a70(matrix);
        const auto sample = [&](void* surface, float* destination) {
            prepare_ogl_material_coefficients_10043200(surface, nullptr, reinterpret_cast<Word>(matrix), 5);
            ogl_module_field<Sample>(ogl_module_field<void*>(surface, 0), 0)(surface, 4, 0x3e800000, destination, scratch);
        };
        sample(left, &rows[0][0][0]);
        sample(right, &rows[1][0][0]);
        float slopes[5];
        for (unsigned j = 0; j != 5; ++j) {
            const auto& a = rows[0][j * 2];
            const auto& b = rows[1][j * 2];
            const auto dx = static_cast<long double>(a[0]) - b[0];
            const auto dy = static_cast<long double>(a[1]) - b[1];
            const auto dz = static_cast<long double>(a[2]) - b[2];
            slopes[j] = rounded(binding_atan(dz / root(dy * dy + dx * dx), 1.0L));
        }
        float change = 0.0f;
        for (unsigned j = 0; j != 4; ++j) {
            const auto delta = rounded(__builtin_fabsl(static_cast<long double>(slopes[j + 1]) - slopes[j]));
            if (!(change > delta)) change = delta;
        }
        const auto steps = truncate(static_cast<long double>(change) * 800.0L);
        if (steps >= largest) largest = steps;
    }
    return largest;
}

long double wrapped_angle(long double radians) {
    radians = __builtin_fabsl(radians);
    return radians > half_turn ? turn - radians : radians;
}

// 1003D149..1003D3B8: estimate curvature, then apply the renderer step limit.
void finish_sampling(void* mesh, const void* archive, std::int32_t limit) {
    const auto dx = static_cast<long double>(wide(archive, 0x10)) - wide(archive, 0x28);
    const auto dy = static_cast<long double>(wide(archive, 0x18)) - wide(archive, 0x30);
    auto length = rounded(root(dy * dy + dx * dx));
    float height_error = 0.0f;
    auto count_rows = ogl_module_field<std::int32_t>(archive, 0x42);
    if (count_rows > 0) {
        auto** rows = ogl_module_field<void**>(archive, 0x4e);
        do {
            const auto* row = *rows++;
            const auto slope = binding_atan(static_cast<long double>(wide(row, 0x25)) - wide(row, 0x15), length);
            const auto angle = wrapped_angle((static_cast<long double>(field(row, 0x1d)) - slope) -
                                              (static_cast<long double>(field(row, 0x2d)) - slope));
            const auto sine = __builtin_fabsl(binding_sin(angle * 0.5L));
            if (sine > minimum_sine) {
                const auto arc_radius = length / (sine + sine);
                const auto error = arc_radius - binding_cos(angle * 0.5L) * arc_radius;
                height_error = rounded(error < height_error ? height_error : error);
            }
        } while (--count_rows != 0);
    }
    std::int32_t sample_count = 0;
    auto** const surfaces = ogl_frame_field<void**>(mesh, 0x18);
    for (std::int32_t i = 0; i < ogl_frame_field<std::int32_t>(mesh, 0x14); ++i) {
        const auto candidate = count_surface_steps(surfaces[i], height_error);
        if (candidate >= sample_count) sample_count = candidate;
    }
    height_error = rounded(static_cast<long double>(height_error) * 2.0L);
    auto steps = sample_count * 2 - 1;
    const auto angle = wrapped_angle(static_cast<long double>(wide(archive, 0x20)) - wide(archive, 0x38));
    const auto sine = __builtin_fabsl(binding_sin(angle * 0.5L));
    std::int32_t arc_steps = 1;
    float arc_error = 0.0f;
    if (sine > minimum_sine) {
        const auto radius = length / (sine + sine);
        const auto rounded_radius = rounded(radius);
        length = rounded(radius * angle);
        arc_error = rounded(rounded_radius - binding_cos(angle * 0.5L) * rounded_radius);
        auto error = static_cast<long double>(arc_error);
        for (int denominator = 2; error > sagitta_limit && denominator < 128; denominator += 2) {
            ++arc_steps;
            error = rounded_radius - binding_cos(angle / denominator) * rounded_radius;
        }
    }
    if (arc_steps >= steps) steps = arc_steps;
    const auto length_limit = truncate(length);
    if (steps >= length_limit) steps = length_limit;
    auto& stored_steps = ogl_frame_field<std::int32_t>(mesh, 0x7c);
    stored_steps = steps;
    if (limit != 0) {
        auto extra = paired_slope_steps(mesh);
        const auto baseline = stored_steps;
        const auto max_steps = static_cast<std::int32_t>(static_cast<Word>(baseline) + static_cast<Word>(limit));
        if (max_steps < extra) extra = max_steps;
        stored_steps = baseline > extra ? baseline : extra;
    }
    stored_steps = stored_steps >= 1 ? stored_steps : 1;
    if (stored_steps > 62) stored_steps = 62;
    const auto weight = (arc_error > height_error ? arc_error : height_error) / static_cast<long double>(weight_scale);
    const auto divisor = (2.0L <= weight || __builtin_isunordered(2.0L, weight)) ? rounded(weight) : 2.0f;
    ogl_frame_field<Word>(mesh, 0x78) = 0;
    store(mesh, 0x74, 1.0L / root(divisor));
}

} // namespace

void seed_ogl_track_mesh_bounds(void* mesh, const void* archive) {
    add_end_bounds(mesh, archive, 0x10);
    add_end_bounds(mesh, archive, 0x28);
}

void finish_ogl_track_mesh_geometry(void* mesh, const void* archive, std::int32_t limit) {
    finish_bounds(mesh);
    finish_sampling(mesh, archive, limit);
}

} // namespace nr::graphics
