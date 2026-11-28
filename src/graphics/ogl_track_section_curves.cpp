#include "ogl_track_section_builder.h"

#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_framebuffer.h"
#include "ogl_renderer_module.h"
#include "ogl_track_overlay_builder.h"
#include "../core/x87_trig.h"

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {
namespace {
using nr2003::core::binding_sincos;
using nr2003::core::binding_tan;
using Wide = long double;
using Word = std::uint32_t;

constexpr double min_normal_width = 1e-5; // 10066058

template<class T>
T read(const void* object, unsigned offset) {
    return ogl_module_field<T>(object, offset);
}

void store(void* object, unsigned offset, Wide value) {
    ogl_module_store(object, offset, static_cast<float>(value));
}

Wide scalar(const void* object, unsigned offset) {
    return read<float>(object, offset);
}

Wide height(const void* section, unsigned offset) {
    return read<double>(section, offset);
}

// 10039DC0
void* __fastcall construct_ogl_track_section_curve_10039dc0(void* curve, void*, std::uint8_t kind,
    const void* section, const void* archive, const void* material, const void* first_edge,
    const void* next_edge) {
    constexpr unsigned points[] = {0xa4, 0xb4, 0x1e8, 0x1f8, 0x208, 0x218};
    constexpr Word origin[] = {0, 0, 0, 0x3f800000};
    for (const auto point : points)
        for (unsigned axis = 0; axis < 4; ++axis)
            ogl_module_store(curve, point + 4 * axis, origin[axis]);
    ogl_module_store(curve, 0x228, read<Word>(section, 0xc));
    ogl_module_store(curve, 0x22c, read<Word>(section, 0x10));
    ogl_module_store(curve, 0x1e4, kind);
    ogl_module_store(curve, 0, ogl_track_curve_base_table_10066f68);
    const auto phase = [&](unsigned offset) -> double {
        const Wide first = scalar(first_edge, offset);
        const Wide width = scalar(next_edge, offset) - first;
        return width < 1e-15 ? 0.0 : static_cast<double>((scalar(section, offset) - first) / width);
    };
    const auto first_phase = phase(0xc);
    const auto next_kind = read<int>(next_edge, 0x15);
    ogl_module_store(curve, 0x1e5, static_cast<std::uint8_t>(next_kind == 1 || next_kind == 2));
    const auto last_phase = phase(0x10);
    const auto last_slope = static_cast<double>(binding_tan(scalar(section, 0x2d)));
    const auto first_slope = static_cast<double>(binding_tan(scalar(section, 0x1d)));
    place_ogl_track_curve_1003afd0(curve, nullptr, archive, read<float>(section, 0xc),
        read<double>(section, 0x15), first_slope, read<float>(section, 0x10),
        read<double>(section, 0x25), last_slope, read<std::uint8_t>(section, 0x14));

    constexpr unsigned rows[] = {0x40, 0x40, 0x40, 0x40, 0x10, 0x10,
        0x30, 0x30, 0x50, 0x50, 0x60, 0x60};
    auto* output = reinterpret_cast<float*>(static_cast<std::uint8_t*>(curve) + 0xc4);
    for (const auto offset : rows) {
        for (unsigned lane = 0; lane < 2; ++lane, output += 2) {
            const auto* row = material ? read<const void*>(material, offset + 4 * lane) : nullptr;
            reduce_ogl_track_control_1003b700(nullptr, nullptr, first_phase, last_phase,
                output, output + 1, row);
        }
    }
    return curve;
}

struct HeightCurve {
    Wide cubic;
    Wide quadratic;
    Wide linear;
    Wide base;
};

HeightCurve height_curve(const void* section) {
    const Wide first = height(section, 0x15);
    const Wide last = height(section, 0x25);
    const Wide slope = scalar(section, 0x21);
    const Wide end_slope = scalar(section, 0x31);
    const Wide fall = first - last;
    return {(fall + fall) + (slope + end_slope),
        (last - first) * 3 - ((slope + slope) + end_slope), slope, first};
}

void store_heights(void* curve, unsigned lane, const HeightCurve& first, const HeightCurve& last) {
    const Wide cubic = first.cubic * 3;
    const Wide quadratic = first.quadratic + first.quadratic;
    store(curve, 0x271 + lane, last.cubic - first.cubic);
    store(curve, 0x279 + lane, last.quadratic - first.quadratic);
    store(curve, 0x281 + lane, first.linear);
    store(curve, 0x289 + lane, last.linear - first.linear);
    store(curve, 0x291 + lane, last.base - first.base);
    store(curve, 0x299 + lane, cubic);
    store(curve, 0x2a1 + lane, last.cubic * 3 - cubic);
    store(curve, 0x2a9 + lane, quadratic);
    store(curve, 0x2b1 + lane, (last.quadratic + last.quadratic) - quadratic);
}

void store_separate_heights(void* curve, const void* first, const void* center, const void* last) {
    auto right = height_curve(last);
    auto middle = height_curve(center);
    const auto left = height_curve(first);
    right.cubic = static_cast<float>(right.cubic);
    right.quadratic = static_cast<float>(right.quadratic);
    middle.cubic = static_cast<float>(middle.cubic);
    middle.base = static_cast<float>(middle.base);
    store_heights(curve, 0, middle, right);
    store_heights(curve, 4, left, middle);
}

void set_lane(void* curve, unsigned lane, const void* first, const void* last, bool clamp) {
    constexpr float min_width = 0.0001f; // 100653D8
    const Wide start = scalar(last, 0xc) - scalar(first, 0xc);
    const float delta = static_cast<float>((scalar(last, 0x10) - scalar(first, 0x10)) - start);
    const float width = clamp && start < min_width ? min_width : static_cast<float>(start);
    ogl_module_store(curve, 0x249 + lane, width);
    store(curve, 0x251 + lane, clamp && static_cast<Wide>(delta) + width < min_width ?
        static_cast<Wide>(min_width) - width : delta);
    store(curve, 0x259 + lane, scalar(first, 0x10) - scalar(first, 0xc));
    store(curve, 0x261 + lane, lane ? 1 : 0);
    store(curve, 0x269 + lane, 0);
}

Wide interpolate(const void* curve, unsigned start, unsigned delta, Wide phase) {
    return phase * scalar(curve, delta) + scalar(curve, start);
}

float* sample_section_normal(const void* curve, float* output, Wide phase, unsigned lane) {
    const Wide width = interpolate(curve, 0x249 + lane, 0x251 + lane, phase);
    const Wide inverse_width = width > min_normal_width ? 1 / width : 100000.0L; // 10066FD0
    const Wide linear_delta = scalar(curve, 0x289 + lane);
    const Wide quadratic = interpolate(curve, 0x279 + lane, 0x271 + lane, phase);
    const float across = static_cast<float>(-(((quadratic * phase + linear_delta) * phase +
        scalar(curve, 0x291 + lane)) * inverse_width));
    const Wide blend = interpolate(curve, 0x261 + lane, 0x269 + lane, phase);
    const Wide last = (interpolate(curve, 0x2b1 + lane, 0x2a1 + lane, phase) * phase +
        linear_delta) * blend;
    const Wide first = interpolate(curve, 0x2a9 + lane, 0x299 + lane, phase) * phase +
        scalar(curve, 0x281 + lane);
    const Wide span = interpolate(curve, 0x259 + lane, 0x251 + lane, blend);
    const float along = static_cast<float>(((first + last) + span * across) *
        (-1 / interpolate(curve, 0x230, 0x234, phase)));
    float cosine, sine;
    if (read<std::uint8_t>(curve, 0x248)) {
        binding_sincos(static_cast<float>(interpolate(curve, 0x240, 0x244, phase)), cosine, sine);
    } else {
        cosine = read<float>(curve, 0x238);
        sine = read<float>(curve, 0x23c);
    }
    const float x = static_cast<float>(static_cast<Wide>(along) * cosine - static_cast<Wide>(sine) * across);
    const Wide y = static_cast<Wide>(sine) * along + static_cast<Wide>(cosine) * across;
    const float squared = static_cast<float>(y * y + static_cast<Wide>(x) * x + 1);
    const Word seed = (0xbe7ffffdu - __builtin_bit_cast(Word, squared)) >> 1;
    const Wide half = static_cast<Wide>(squared) * 0.5L;
    const Wide estimate = __builtin_bit_cast(float, seed);
    Wide scale = (1.5L - (estimate * estimate) * half) * estimate;
    for (unsigned step = 0; step < 3; ++step)
        scale = (1.5L - (scale * scale) * half) * scale;
    output[0] = static_cast<float>(static_cast<Wide>(x) * scale);
    output[1] = static_cast<float>(y * scale);
    output[2] = static_cast<float>(scale);
    return output;
}

// 1003AC10 and 1003ADF0 use the same math and separate lane fields.
float* __fastcall sample_ogl_track_first_section_normal_1003ac10(const void* curve, void*, float* out, float phase) {
    return sample_section_normal(curve, out, phase, 0);
}

float* __fastcall sample_ogl_track_second_section_normal_1003adf0(const void* curve, void*, float* out, float phase) {
    return sample_section_normal(curve, out, phase, 4);
}

} // namespace

// rend_ogl.dll 100435A0
void __fastcall copy_ogl_curve_endpoints_100435a0(void* curve, void*, void* vertices, void* parameters) {
    auto* points = static_cast<volatile Word*>(vertices);
    auto* times = static_cast<volatile Word*>(parameters);
    times[0] = 0;
    times[2] = 0x3f800000;
    for (unsigned axis = 0; axis < 4; ++axis)
        points[axis] = ogl_frame_field<Word>(curve, 0xa4 + 4 * axis);
    for (unsigned axis = 0; axis < 4; ++axis)
        points[8 + axis] = ogl_frame_field<Word>(curve, 0xb4 + 4 * axis);
}

// rend_ogl.dll 10043370: leave the phase extended between samples.
Word __fastcall sample_ogl_polynomial_curve_10043370(void* curve, void*, std::int32_t count,
    Word step_word, void* vertices, void* parameters) {
    auto* points = static_cast<volatile Word*>(vertices);
    auto* times = static_cast<volatile Word*>(parameters);
    for (unsigned axis = 0; axis < 3; ++axis)
        points[axis] = ogl_frame_field<Word>(curve, 0xa4 + 4 * axis);
    const auto fourth = ogl_frame_field<Word>(curve, 0xb0);
    const auto step = __builtin_bit_cast(float, step_word);
    Wide phase = step;
    points[3] = fourth;
    *times = 0;
    points += 8;
    times += 2;
    for (int sample = 1; sample < count; ++sample, points += 8, times += 2) {
        for (unsigned axis = 0; axis < 4; ++axis) {
            const unsigned row = 0x54 + 20 * axis;
            Wide value = phase * ogl_frame_field<float>(curve, row);
            for (unsigned term = 4; term < 16; term += 4)
                value = (value + ogl_frame_field<float>(curve, row + term)) * phase;
            value += ogl_frame_field<float>(curve, row + 16);
            points[axis] = __builtin_bit_cast(Word, static_cast<float>(value));
        }
        *times = __builtin_bit_cast(Word, static_cast<float>(phase));
        phase += step;
    }
    *times = 0x3f800000;
    for (unsigned axis = 0; axis < 4; ++axis)
        points[axis] = ogl_frame_field<Word>(curve, 0xb4 + 4 * axis);
    return static_cast<Word>(count) + 1;
}

// rend_ogl.dll 10066F9C: derived section curve address point.
extern void* const ogl_track_section_curve_table_10066f9c[13] = {
    reinterpret_cast<void*>(&sample_ogl_polynomial_curve_10043370),
    reinterpret_cast<void*>(&sample_ogl_track_tangents_10043480),
    reinterpret_cast<void*>(&copy_ogl_curve_endpoints_100435a0),
    reinterpret_cast<void*>(&sample_ogl_track_first_normal_run_10043600),
    reinterpret_cast<void*>(&sample_ogl_track_second_normal_run_10043650),
    reinterpret_cast<void*>(&sample_ogl_track_first_normals_100436a0),
    reinterpret_cast<void*>(&sample_ogl_track_second_normals_100436f0),
    reinterpret_cast<void*>(&copy_ogl_track_first_normal_endpoints_10043540),
    reinterpret_cast<void*>(&copy_ogl_track_second_normal_endpoints_10043570),
    reinterpret_cast<void*>(&sample_ogl_track_first_section_normal_1003ac10),
    reinterpret_cast<void*>(&sample_ogl_track_second_section_normal_1003adf0),
    reinterpret_cast<void*>(&ogl_empty_one_word_10005bf0),
    reinterpret_cast<void*>(&ogl_empty_one_word_10005bf0),
};

namespace {
void set_section_context(void* curve, const void* context, Wide first, Wide last) {
    ogl_module_store(curve, 0, ogl_track_section_curve_table_10066f9c);
    const auto type = read<int>(context, 0);
    const auto scale = [context, type](Wide station) -> Wide {
        const Wide width = type == 1 ? scalar(context, 0xc) :
            1 / ((scalar(context, 0x3c) - station) * scalar(context, 0x48));
        return 1 / width;
    };
    const Wide base = scale(first);
    store(curve, 0x230, base);
    ogl_module_store(curve, 0x248, static_cast<std::uint8_t>(type == 2));
    store(curve, 0x234, scale(last) - base);
    if (type == 2) {
        ogl_module_store(curve, 0x240, read<Word>(context, 0x44));
        ogl_module_store(curve, 0x244, read<Word>(context, 0x48));
    } else {
        store(curve, 0x23c, -scalar(context, 0x38));
        ogl_module_store(curve, 0x238, read<Word>(context, 0x3c));
    }
}
} // namespace

// rend_ogl.dll 1003A400
void* __fastcall construct_ogl_track_segment_1003a400(void* curve, void*, std::uint8_t kind,
    void* descriptor, void* archive, void* context, void* material, void* left, void* right,
    void* first_edge, void* next_edge) {
    construct_ogl_track_section_curve_10039dc0(curve, nullptr, kind, descriptor, archive,
        material, first_edge, next_edge);
    set_section_context(curve, context, scalar(descriptor, 0xc), scalar(descriptor, 0x10));
    set_lane(curve, 0, descriptor, right, true);
    set_lane(curve, 4, left, descriptor, true);
    store_separate_heights(curve, left, descriptor, right);
    return curve;
}

// rend_ogl.dll 1003A740
void* __fastcall construct_ogl_track_gap_1003a740(void* curve, void*, std::uint8_t kind,
    double first_station, double last_station, void* archive, void* context,
    void* first_control, void* last_control, void* left, void* right, std::uint8_t grouped,
    void* prior, double first_height, double last_height, std::uint8_t project, void* mix) {
    construct_ogl_track_curve_base_10039510(curve, nullptr, kind, first_station, last_station,
        archive, first_control, last_control, left, right, first_height, last_height, project, mix);
    set_section_context(curve, context, first_station, last_station);
    if (grouped && left != right) {
        set_lane(curve, 0, left, right, false);
        set_lane(curve, 4, prior, left, false);
        store_separate_heights(curve, prior, left, right);
        return curve;
    }

    const float width = static_cast<float>(scalar(right, 0x10) - scalar(left, 0x10));
    const bool collapsed = width < min_normal_width || static_cast<Wide>(width) + 0.0L < min_normal_width;
    const Wide phase = collapsed ? 1 : (first_station - scalar(left, 0xc)) / width;
    const Wide delta = collapsed ? 1 : (last_station - scalar(left, 0x10)) / width - phase;
    const Wide span = scalar(left, 0x10) - scalar(left, 0xc);
    auto first = height_curve(left);
    auto last = height_curve(right);
    first.quadratic = static_cast<float>(first.quadratic);
    last.quadratic = static_cast<float>(last.quadratic);
    for (unsigned lane = 0; lane <= 4; lane += 4) {
        store(curve, 0x249 + lane, collapsed ? 1.0f : width);
        store(curve, 0x251 + lane, 0);
        store(curve, 0x259 + lane, span);
        store(curve, 0x261 + lane, phase);
        store(curve, 0x269 + lane, delta);
        store_heights(curve, lane, first, last);
    }
    return curve;
}

} // namespace nr::graphics
