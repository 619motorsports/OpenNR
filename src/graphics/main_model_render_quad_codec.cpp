#include "main_model_render_quad_queue.h"
#include <cstring>

#pragma runtime_checks("", off)
#pragma optimize("", off)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
namespace {
const std::uint32_t quad_position_scale_006f7424 = 0x43000000;
const std::uint32_t quad_height_bias_006f687c = 0x3c75c28f;
const std::uint32_t model_render_constant_006ee398 = 0x3d800000;
}
#define ENCODE_QUAD encode_model_render_quad_005b4970
#else
namespace nr2003::network {
// Exact Main .rdata bits. Each x87 operand reads one 32-bit float.
const std::uint32_t quad_position_scale_006f7424 = 0x43000000;
const std::uint32_t quad_position_inverse_006f7428 = 0x3c000000;
const std::uint32_t quad_height_bias_006f687c = 0x3c75c28f;
#define ENCODE_QUAD encode_model_render_quad_005b4e60
#endif
namespace quad_codec_detail {
static volatile std::uint32_t& word(std::uintptr_t a) { return *reinterpret_cast<volatile std::uint32_t*>(a); }
static volatile std::uint8_t& byte(std::uintptr_t a) { return *reinterpret_cast<volatile std::uint8_t*>(a); }
static std::int32_t signed_field(std::uint32_t value, unsigned shift, unsigned right) {
    return static_cast<std::int32_t>(value << shift) >> right;
}
static float load_f32(const void* p) {
    float v = 0.0f;
    std::memcpy(&v, p, sizeof(v));
    return v;
}
}
using namespace quad_codec_detail;

// Main 005B4E60 / Server 005B4970. AL is the status.
std::uint32_t __cdecl ENCODE_QUAD(void* output_ptr, void* source_ptr) {
    const auto source = reinterpret_cast<std::uintptr_t>(source_ptr);
    const auto output = reinterpret_cast<std::uintptr_t>(output_ptr);
    const double pos_scale = static_cast<double>(load_f32(&quad_position_scale_006f7424));
    const double height_bias = static_cast<double>(load_f32(&quad_height_bias_006f687c));
    const double color_scale = static_cast<double>(load_f32(&model_render_constant_006ee398));

    std::uint32_t coords[12];
    for (unsigned vertex = 0; vertex != 4; ++vertex) {
        const auto cursor = source + vertex * 13u;
        const float vx = *reinterpret_cast<const volatile float*>(cursor);
        const float vy = *reinterpret_cast<const volatile float*>(cursor + 4u);
        const float vz = *reinterpret_cast<const volatile float*>(cursor + 8u);
        coords[vertex * 3 + 0] = static_cast<std::uint32_t>(
            static_cast<std::int32_t>(static_cast<double>(vx) * pos_scale));
        coords[vertex * 3 + 1] = static_cast<std::uint32_t>(
            static_cast<std::int32_t>(static_cast<double>(vy) * pos_scale));
        coords[vertex * 3 + 2] = static_cast<std::uint32_t>(
            static_cast<std::int32_t>((static_cast<double>(vz) + height_bias) * pos_scale));
    }
    word(output) = coords[0];
    word(output + 4u) = coords[1];
    word(output + 8u) = coords[2];
    const auto first_color_val = static_cast<std::uint32_t>(
        static_cast<std::int32_t>(static_cast<double>(static_cast<std::int32_t>(byte(source + 12u))) * color_scale));
    auto& first_color = *reinterpret_cast<volatile std::uint16_t*>(output + 12u);
    first_color = static_cast<std::uint16_t>((first_color & 0xFFF0u) | (first_color_val & 15u));

    std::uintptr_t destination = output + 14u;
    std::uintptr_t color_cursor = source + 25u;
    for (unsigned i = 0; i < 3; ++i) {
        const auto dx = coords[(i + 1) * 3 + 0] - coords[0];
        const auto dy = coords[(i + 1) * 3 + 1] - coords[1];
        const auto dz = coords[(i + 1) * 3 + 2] - coords[2];
        const auto previous = word(destination);
        const auto packed_x = previous ^ ((previous ^ dx) & 0x3FFu);
        const auto packed_y = packed_x ^ (((dy << 10) ^ packed_x) & 0xFFC00u);
        const auto packed = packed_y ^ (((dz << 20) ^ packed_y) & 0xFF00000u);
        word(destination) = packed;
        const auto tested_x = signed_field(packed, 22, 22);
        if (static_cast<std::uint32_t>(tested_x) != dx ||
            static_cast<std::uint32_t>(signed_field(packed, 12, 22)) != dy ||
            static_cast<std::uint32_t>(signed_field(packed, 4, 24)) != dz)
            return static_cast<std::uint32_t>(tested_x) & 0xFFFFFF00u;
        const auto color_val = static_cast<std::uint32_t>(
            static_cast<std::int32_t>(static_cast<double>(static_cast<std::int32_t>(byte(color_cursor))) * color_scale));
        const auto high = (color_val & 255u) << 28;
        word(destination) = high ^ ((high ^ packed) & 0x0FFFFFFFu);
        color_cursor += 13u;
        destination += 4u;
    }
    byte(output + 26u) = byte(source + 52u);
    return (static_cast<std::uint32_t>(source) & 0xFFFFFF00u) | 1u;
}

#if !defined(NR2003_SERVER_FOREGROUND)
// NR2003.exe 005B53E0..005B54E5.
void __cdecl decode_model_render_quad_005b53e0(void* output_ptr, void* input_ptr) {
    const auto output = reinterpret_cast<std::uintptr_t>(output_ptr);
    const auto input = reinterpret_cast<std::uintptr_t>(input_ptr);
    const double inv_scale = static_cast<double>(load_f32(&quad_position_inverse_006f7428));
    const double color_scale = static_cast<double>(load_f32(&model_render_constant_006f5950));
    byte(output + 52u) = byte(input + 26u);
    *reinterpret_cast<volatile float*>(output) = static_cast<float>(
        static_cast<double>(static_cast<std::int32_t>(word(input))) * inv_scale);
    *reinterpret_cast<volatile float*>(output + 4u) = static_cast<float>(
        static_cast<double>(static_cast<std::int32_t>(word(input + 4u))) * inv_scale);
    *reinterpret_cast<volatile float*>(output + 8u) = static_cast<float>(
        static_cast<double>(static_cast<std::int32_t>(word(input + 8u))) * inv_scale);
    const auto first_color = static_cast<std::int32_t>(
        static_cast<double>(static_cast<std::int32_t>(byte(input + 12u) & 15u)) * color_scale);
    byte(output + 48u) = static_cast<std::uint8_t>(first_color);

    std::uintptr_t color_output = output + 49u;
    std::uintptr_t packed_cursor = input + 14u;
    std::uintptr_t destination = output + 12u;
    for (unsigned i = 0; i < 3; ++i) {
        const auto packed = word(packed_cursor);
        const auto dx = static_cast<std::uint32_t>(signed_field(packed, 22, 22));
        const auto dy = static_cast<std::uint32_t>(signed_field(packed, 12, 22));
        const auto dz = static_cast<std::uint32_t>(signed_field(packed, 4, 24));
        *reinterpret_cast<volatile float*>(destination) = static_cast<float>(
            static_cast<double>(static_cast<std::int32_t>(dx + word(input))) * inv_scale);
        *reinterpret_cast<volatile float*>(destination + 4u) = static_cast<float>(
            static_cast<double>(static_cast<std::int32_t>(dy + word(input + 4u))) * inv_scale);
        *reinterpret_cast<volatile float*>(destination + 8u) = static_cast<float>(
            static_cast<double>(static_cast<std::int32_t>(dz + word(input + 8u))) * inv_scale);
        const auto color = static_cast<std::int32_t>(
            static_cast<double>(packed >> 28) * color_scale);
        byte(color_output) = static_cast<std::uint8_t>(color);
        destination += 12u;
        packed_cursor += 4u;
        ++color_output;
    }
}
#endif
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
