#include "ogl_depth_atlas.h"
#include <cstring>

namespace nr::graphics {

alignas(4) const std::uint8_t ogl_depth_atlas_view_10066620[] = {0x77, 0xbe, 0x7f, 0x3f};
alignas(8) const std::uint8_t ogl_depth_atlas_view_10066050[] = {0xfc, 0xa9, 0xf1, 0xd2, 0x4d, 0x62, 0x50, 0x3f};
alignas(4) const std::uint8_t ogl_depth_atlas_view_100670f4[] = {0x52, 0xb8, 0x7e, 0x3f};
alignas(4) const std::uint8_t ogl_depth_atlas_view_100670f8[] = {0xa4, 0x70, 0x7d, 0x3f};

// Raw float words keep the native bits in both C++ and x87 code.
alignas(4) const std::uint8_t ogl_depth_atlas_view_100656bc[4] = {0, 0, 0xc8, 0x42};
alignas(8) const std::uint8_t ogl_depth_atlas_view_10066058[8] = {0xf1, 0x68, 0xe3, 0x88, 0xb5, 0xf8, 0xe4, 0x3e};
alignas(4) const std::uint8_t ogl_depth_atlas_view_10066e6c[4] = {0, 0, 0, 0xbf};
alignas(4) const std::uint8_t ogl_depth_atlas_view_10067100[4] = {0xc3, 0xf5, 0xa8, 0x3e};
alignas(4) const std::uint8_t ogl_depth_atlas_view_10067104[4] = {0, 0, 0x78, 0x42};
alignas(8) const std::uint8_t ogl_depth_atlas_view_10067108[8] = {0x9a, 0x99, 0x99, 0x99, 0x99, 0x99, 0xb9, 0x3f};
alignas(8) const std::uint8_t ogl_depth_atlas_view_10067110[8] = {0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0xd6, 0x3f};
alignas(4) const std::uint8_t ogl_depth_atlas_view_10067118[4] = {0xf1, 0x40, 0xae, 0x3f};
alignas(4) const std::uint8_t ogl_depth_atlas_view_100671ac[4] = {0, 0, 0xa0, 0x40};

namespace {
void eval_quartic(void* object, double t, float* out) {
    for (unsigned ch = 0; ch < 4; ++ch) {
        const std::size_t base = 0x54u + ch * 20u;
        double value = t * ogl_frame_field<float>(object, base) + ogl_frame_field<float>(object, base + 4u);
        value = value * t + ogl_frame_field<float>(object, base + 8u);
        value = value * t + ogl_frame_field<float>(object, base + 12u);
        value = value * t + ogl_frame_field<float>(object, base + 16u);
        out[ch] = static_cast<float>(value);
    }
}

void copy_vec4(float* out, void* object, std::size_t offset) {
    for (unsigned i = 0; i < 4; ++i) {
        out[i] = ogl_frame_field<float>(object, offset + i * 4u);
    }
}

template<class T> T read_const(const void* p) {
    T value{};
    std::memcpy(&value, p, sizeof(T));
    return value;
}

std::uint32_t sample_clipped_curve(void* object, std::size_t start_offset, std::size_t end_offset,
    std::uint32_t step_word, void* vertices, void* parameters) {
    float step = 0.0f;
    std::memcpy(&step, &step_word, sizeof(step));
    const float t_start = ogl_frame_field<float>(object, start_offset);
    const float t_end = ogl_frame_field<float>(object, end_offset);
    const float eps_start = ogl_timing_seconds_100661b4;
    const float eps_end_hi = read_const<float>(ogl_depth_atlas_view_100670f4);
    const float eps_end_mid = read_const<float>(ogl_depth_atlas_view_100670f8);
    const float eps_clip = read_const<float>(ogl_depth_atlas_view_10066620);
    const double eps_step = read_const<double>(ogl_depth_atlas_view_10066050);

    auto* points = static_cast<float*>(vertices);
    auto* first = points;
    auto* times = static_cast<float*>(parameters);
    std::uint32_t samples = 0;
    double t = ogl_image_zero_10065820;

    if (t_start < eps_start) {
        samples = 1;
        copy_vec4(points, object, 0xA4);
        times[0] = 0.0f;
    } else {
        while (t < static_cast<double>(t_start)) {
            t += step;
        }
        const double t_prev = t - step;
        if (t_prev < eps_start) {
            copy_vec4(points, object, 0xA4);
        } else {
            eval_quartic(object, t_prev, points);
        }
        times[0] = t_start;
        points += 8;
        times += 2;
        if (t > eps_end_hi) {
            times[0] = 1.0f;
            copy_vec4(points, object, 0xB4);
        } else {
            eval_quartic(object, t, points);
            times[0] = static_cast<float>(t);
        }
        const double alpha = (static_cast<double>(t_start) - t_prev) / (t - t_prev);
        samples = 2;
        for (unsigned i = 0; i < 4; ++i) {
            first[i] = static_cast<float>((static_cast<double>(points[i]) - first[i]) * alpha + first[i]);
        }
        if (!(t < static_cast<double>(t_end))) {
            if (t_end < eps_clip) {
                const double beta = (static_cast<double>(t_end) - t_start) / (t - t_start);
                times[0] = t_end;
                for (unsigned i = 0; i < 4; ++i) {
                    points[i] = static_cast<float>((static_cast<double>(points[i]) - first[i]) * beta + first[i]);
                }
            }
            return 2;
        }
    }

    t += step;
    const double limit = static_cast<double>(t_end) - eps_step;
    points += 8;
    times += 2;
    while (t < limit) {
        ++samples;
        eval_quartic(object, t, points);
        times[0] = static_cast<float>(t);
        t += step;
        points += 8;
        times += 2;
    }
    if (t > eps_end_mid) {
        t = ogl_upload_one_100653d0;
        copy_vec4(points, object, 0xB4);
    } else {
        eval_quartic(object, t, points);
    }
    ++samples;
    times[0] = t_end;
    if (t_end < eps_clip) {
        const double t_prev = t - step;
        const double gamma = (static_cast<double>(t_end) - t_prev) / (t - t_prev);
        for (unsigned i = 0; i < 4; ++i) {
            points[i] = static_cast<float>((static_cast<double>(points[i]) - points[i - 8]) * gamma + points[i - 8]);
        }
    }
    return samples;
}
} // namespace

// Clipped curve sampling.
// rend_ogl.dll 100439b0, 1245 bytes.
__declspec(noinline) std::uint32_t __fastcall sample_ogl_clipped_curve_100439b0(
    void* object, void*, std::uint32_t, volatile std::uint32_t step_word,
    void* volatile vertices, void* volatile parameters) {
    return sample_clipped_curve(object, 0x289, 0x28D, step_word, vertices, parameters);
}

// rend_ogl.dll 100446a0, 1245 bytes.
__declspec(noinline) std::uint32_t __fastcall sample_ogl_clipped_curve_100446a0(
    void* object, void*, std::uint32_t, volatile std::uint32_t step_word,
    void* volatile vertices, void* volatile parameters) {
    return sample_clipped_curve(object, 0x25B, 0x25F, step_word, vertices, parameters);
}

}
