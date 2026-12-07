#include "../platform/ptr32.h"
#include "short_model_decode.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using nr::physics::normalize_track_vector_005f6a70;

// NR2003.exe 005F5D60, 231 bytes. Unordered normals take the same path as nonzero normals.
std::uint32_t __cdecl track_direction_angles_005f5d60(
    void* first, void* second, void* third, void* direction, const void* normal) {
    const float zero = *reinterpret_cast<const float*>(&track_zero_006ea454);
    const float nz = track_reset_field<float>(normal, 8);
    if (!(nz == zero)) {
        const float dx = track_reset_field<float>(direction, 0);
        const float dy = track_reset_field<float>(direction, 4);
        const float nx = track_reset_field<float>(normal, 0);
        const float ny = track_reset_field<float>(normal, 4);
        track_reset_field<float>(direction, 8) = -(dx * nx + ny * dy) / nz;
        normalize_track_vector_005f6a70(static_cast<float*>(direction));

        const float ndx = track_reset_field<float>(direction, 0);
        const float ndy = track_reset_field<float>(direction, 4);
        const float ndz = track_reset_field<float>(direction, 8);
        const float rnx = track_reset_field<float>(normal, 0);
        const float rny = track_reset_field<float>(normal, 4);
        const float rnz = track_reset_field<float>(normal, 8);

        float matrix[9];
        matrix[0] = ndx;
        matrix[1] = ndz * rny - ndy * rnz;
        matrix[2] = rnx;
        matrix[3] = ndy;
        matrix[4] = ndx * rnz - ndz * rnx;
        matrix[5] = rny;
        matrix[6] = ndz;
        matrix[7] = rnx * ndy - rny * ndx;
        matrix[8] = rnz;
        return extract_track_frame_angles_005f74c0(first, second, third, matrix);
    }

    track_reset_field<std::uint32_t>(direction, 8) = 0;
    track_reset_field<std::uint32_t>(first, 0) = 0;
    track_reset_field<std::uint32_t>(second, 0) = 0;
    track_reset_field<std::uint32_t>(third, 0) = 0;
    return nr::platform::ptr_to_u32(second);
}
}
