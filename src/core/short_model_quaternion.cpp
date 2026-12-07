#include "../platform/msvc_alias.h"
#include "short_model_decode.h"
#include <cstring>

namespace {
template <class To, class From>
inline To bit_cast_u32(From src) {
    NR_ASSERT_LAYOUT_32((sizeof(To) == sizeof(From)), "");
    To dst;
    std::memcpy(&dst, &src, sizeof(To));
    return dst;
}
}
#include <cmath>

#if defined(NR2003_SERVER_FOREGROUND)
#include "session_model_geometry.h"

namespace nr2003::server {
using core::track_reset_field;
#define QUATERNION_MULTIPLY multiply_track_quaternions_005f6b60
#define QUATERNION_BUILD build_track_quaternion_005f6d10
#define QUATERNION_HALF session_half_006e944c
#else
namespace nr2003::core {
using nr::physics::track_half_006ea44c;
#define QUATERNION_MULTIPLY multiply_track_quaternions_005f7050
#define QUATERNION_BUILD build_track_quaternion_005f7200
#define QUATERNION_HALF track_half_006ea44c
#endif

// Main 005F7050 / Server 005F6B60, 252 bytes.
std::uint32_t __cdecl QUATERNION_MULTIPLY(void* output, const void* left, const void* right) {
    const float lx = track_reset_field<float>(left, 0);
    const float ly = track_reset_field<float>(left, 4);
    const float lz = track_reset_field<float>(left, 8);
    const float lw = track_reset_field<float>(left, 12);
    const float rx = track_reset_field<float>(right, 0);
    const float ry = track_reset_field<float>(right, 4);
    const float rz = track_reset_field<float>(right, 8);
    const float rw = track_reset_field<float>(right, 12);

    const float w = rw * lw - (lz * rz + ry * ly + lx * rx);
    const float p0 = rw * lx;
    const float p1 = rw * ly;
    const float p2 = rw * lz;
    const float c0 = ly * rz - lz * ry;
    const float c1 = lz * rx - lx * rz;
    const float c2 = ry * lx - ly * rx;

    track_reset_field<float>(output, 0) = (lw * rx + p0) + c0;
    track_reset_field<float>(output, 4) = (lw * ry + p1) + c1;
    track_reset_field<float>(output, 8) = (lw * rz + p2) + c2;
    track_reset_field<float>(output, 12) = w;
    return bit_cast_u32<std::uint32_t>(w);
}

// Main 005F7200 / Server 005F6D10, 223 bytes.
std::uint32_t __cdecl QUATERNION_BUILD(
    void* output, std::uint32_t yaw_bits, std::uint32_t pitch_bits, std::uint32_t roll_bits) {
    const float half = *reinterpret_cast<const float*>(&QUATERNION_HALF);
    const float ha = bit_cast_u32<float>(yaw_bits) * half;
    const float hb = bit_cast_u32<float>(pitch_bits) * half;
    const float hc = bit_cast_u32<float>(roll_bits) * half;

    track_reset_field<float>(output, 0) = 0.0f;
    track_reset_field<float>(output, 4) = 0.0f;
    track_reset_field<float>(output, 8) = std::sin(ha);
    track_reset_field<float>(output, 12) = std::cos(ha);

    float qy[4] = {0.0f, std::sin(hb), 0.0f, std::cos(hb)};
    const float qx[4] = {std::sin(hc), 0.0f, 0.0f, std::cos(hc)};

    QUATERNION_MULTIPLY(qy, qy, qx);
    return QUATERNION_MULTIPLY(output, output, qy);
}
}
