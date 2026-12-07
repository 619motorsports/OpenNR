#include "../platform/msvc_alias.h"
#include "session_model_lifetime.h"
#include "protected_integer_lifecycle_internal.h"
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

namespace nr2003::core {
using U = std::uint32_t;
using integer_lifecycle_detail::word;

// Main and Server 00433AE0. Retain the native store order when outputs overlap.
void __cdecl initialize_session_model_bounds_00433ae0(
    U* lower_x, U* upper_x, U* lower_y, U* upper_y, U* lower_z, U* upper_z,
    const void* rows, std::int32_t count) {
    struct Capture {
        U* lower_x; U* upper_x; U* lower_y; U* upper_y; U* lower_z; U* upper_z;
        const void* rows; std::int32_t count;
    };
    volatile Capture saved = {lower_x, upper_x, lower_y, upper_y, lower_z, upper_z, rows, count};
    word(saved.lower_y) = 0x60ad78ec;
    word(saved.lower_x) = 0x60ad78ec;
    word(saved.lower_z) = 0x60ad78ec;
    word(saved.upper_x) = 0xe0ad78ec;
    word(saved.upper_y) = 0xe0ad78ec;
    word(saved.upper_z) = 0xe0ad78ec;
    expand_session_model_bounds_004339c0(
        saved.lower_x, saved.upper_x, saved.lower_y, saved.upper_y,
        saved.lower_z, saved.upper_z, saved.rows, saved.count);
}

// Main and Server 004339C0.
void __cdecl expand_session_model_bounds_004339c0(
    U* lower_x, U* upper_x, U* lower_y, U* upper_y, U* lower_z, U* upper_z,
    const void* rows, std::int32_t count) {
    if (count <= 0) return;

    float low_x = bit_cast_u32<float>(word(lower_x));
    float low_y = bit_cast_u32<float>(word(lower_y));
    float low_z = bit_cast_u32<float>(word(lower_z));
    float high_x = bit_cast_u32<float>(word(upper_x));
    float high_y = bit_cast_u32<float>(word(upper_y));
    float high_z = bit_cast_u32<float>(word(upper_z));

    const auto* cursor = static_cast<const std::uint8_t*>(rows);
    for (std::int32_t i = 0; i < count; ++i, cursor += 0x14) {
        const float cx = *reinterpret_cast<const float*>(cursor + 0x0);
        const float cy = *reinterpret_cast<const float*>(cursor + 0x4);
        const float cz = *reinterpret_cast<const float*>(cursor + 0x8);
        const float radius = *reinterpret_cast<const float*>(cursor + 0xc);

        const float min_x = cx - radius;
        if (min_x < low_x) low_x = min_x;
        const float min_y = cy - radius;
        if (min_y < low_y) low_y = min_y;
        const float min_z = cz - radius;
        if (min_z < low_z) low_z = min_z;

        const float max_x = cx + radius;
        if (max_x > high_x) high_x = max_x;
        const float max_y = cy + radius;
        if (max_y > high_y) high_y = max_y;
        const float max_z = cz + radius;
        if (max_z > high_z) high_z = max_z;
    }

    word(lower_x) = bit_cast_u32<U>(low_x);
    word(lower_y) = bit_cast_u32<U>(low_y);
    word(lower_z) = bit_cast_u32<U>(low_z);
    word(upper_x) = bit_cast_u32<U>(high_x);
    word(upper_z) = bit_cast_u32<U>(high_z);
    word(upper_y) = bit_cast_u32<U>(high_y);
}
}
