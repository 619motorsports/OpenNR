#include "../platform/msvc_alias.h"
#include "session_model_geometry.h"
#include "embedded_car_interface.h"
#include "game_server_track_initialize.h"
#include "model_frame_lookups.h"
#include "protected_integer_lifecycle_internal.h"
#include "physics/track_coordinates.h"
#include "menus/audio_root.h"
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

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

// 16 normal rows, four writable wheel rows, and the four selected wheel radii.
std::uint32_t session_contact_rows_00724b30[104] = {
    0x3feb851f, 0x00000000, 0xbce2eb1c, 0x3e85a1cb, 0x3e99999a,
    0x3fc5e354, 0x3f266666, 0xba51b720, 0x3e9d2f1b, 0x3e4ccccd,
    0x3fc5e354, 0xbf266666, 0xba51b720, 0x3e9d2f1b, 0x3e4ccccd,
    0x3f3c6a7f, 0x3f147ae1, 0x3d9a0275, 0x3ec41893, 0x00000000,
    0x3f3c6a7f, 0xbf147ae1, 0x3d9a0275, 0x3ec41893, 0x00000000,
    0xbe7ae148, 0x3ee24dd3, 0x3e7765fe, 0x3f056042, 0x00000000,
    0xbe7ae148, 0xbee24dd3, 0x3e7765fe, 0x3f056042, 0x00000000,
    0xbf8d4fdf, 0x3f2fdf3b, 0xbd31c433, 0x3e8d4fdf, 0x00000000,
    0xbf8d4fdf, 0xbf2fdf3b, 0xbd31c433, 0x3e8d4fdf, 0x00000000,
    0xbe51eb85, 0x3ecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbe51eb85, 0xbecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbf972b02, 0x3ecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbf972b02, 0xbecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbff18937, 0x00000000, 0x3e3c6a7f, 0x3ecc49ba, 0x00000000,
    0xc026d917, 0x3ee3d70a, 0x3e1cac08, 0x3eac8b44, 0x3f000000,
    0xc026d917, 0xbee3d70a, 0x3e1cac08, 0x3eac8b44, 0x3f000000,
    0x3fbac083, 0x3f008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0x3fbac083, 0xbf008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0xbfbac083, 0x3f008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0xbfbac083, 0xbf008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0x3f066666, 0x3f066666, 0x3f066666, 0x3f066666,
};

// Server 0056E870 followed by the directory lookup.
void* session_model_bank_record(void* geometry, std::uint32_t wheel) {
    using core::integer_lifecycle_detail::word;
    const auto direction = word<std::int32_t>(server_zero_state_00760000, 0x00bdce50 - 0x00760000);
    if (direction < 0 && wheel < 4) wheel ^= 1;
    else if (direction == 0 && (wheel == 0 || wheel == 2)) ++wheel;
    return track_initial_banks_00733368.records[word(geometry, 0x4c + wheel * 4u)];
}

// Server 00578990 publishes each attachment before enabling it.
void __fastcall attach_selected_session_model_00578990(
    void* bank, void*, std::uint32_t index, void* selected, const void* parts) {
    using core::integer_lifecycle_detail::word;
    word(bank, 0x9938) = index;
    word<void*>(bank, 0x993c) = selected;
    word<std::uint8_t>(selected, 0x5a) = 1;
    for (std::uint32_t i = 0; i != 5; ++i) {
        void* const part = word<void*>(const_cast<void*>(parts), i * 4u);
        word<void*>(bank, 0x9940 + i * 4u) = part;
        word<std::uint8_t>(part, 0x5a) = 1;
    }
}

// Server 005F5AB0.
void* __cdecl initialize_model_reciprocals_005f5ab0(
    void* object, std::uint32_t a, std::uint32_t b, std::uint32_t c, std::uint32_t d) {
    using core::integer_lifecycle_detail::word;
    const float one = bit_cast_u32<float>(session_one_006e87d8);
    word(object, 0x178) = a;
    word(object, 0x17c) = b;
    word(object, 0x1a0) = 1;
    word(object, 0x180) = c;
    word(object, 0x184) = d;
    word<float>(object, 0x188) = one / bit_cast_u32<float>(a);
    word<float>(object, 0x18c) = one / bit_cast_u32<float>(b);
    word<float>(object, 0x190) = one / bit_cast_u32<float>(c);
    word<float>(object, 0x194) = one / bit_cast_u32<float>(d);
    return object;
}
}
#endif

#define MODEL_HALF SESSION_MODEL_PROFILE(track_half_006ea44c, session_half_006e944c)
#define MODEL_ONE SESSION_MODEL_PROFILE(track_one_006e97d8, session_one_006e87d8)
#define GEOMETRY_DIVIDEND SESSION_MODEL_PROFILE(session_geometry_dividend_006ee5e8, session_geometry_dividend_006ed5e8)
#define FRAME_CHANNEL SESSION_MODEL_PROFILE(model_frame_channel_00579e80, model_frame_channel_00579990)

namespace SESSION_MODEL_NAMESPACE {
using U = std::uint32_t;
using core::integer_lifecycle_detail::word;
#if !defined(NR2003_SERVER_FOREGROUND)
using nr::physics::track_one_006e97d8;
using nr::physics::track_half_006ea44c;
using menus::audio_percent_scale_006ea4a4;
#endif

#if !defined(NR2003_SERVER_FOREGROUND)
void* session_model_bank_record(void* geometry, U wheel) {
    auto* const banks = reinterpret_cast<TrackInitialGeometry*>(geometry);
    return track_initial_banks_00734368.records[banks->bank_0056ed60(wheel)];
}
#endif

// Main and Server 00433B40. Each row reads its bank twice.
void __cdecl write_session_model_geometry_rows_00433b40(void* base_ptr, U context, U kind) {
    auto* base = static_cast<std::uint8_t*>(base_ptr);
    auto* geometry = word<void*>(
        SESSION_MODEL_PROFILE(car_configuration_map_00725ab8, car_configuration_map_00724ab8),
        (kind + context * 6u) * 4u);
    const float half = *reinterpret_cast<const float*>(&MODEL_HALF);
    const float one = *reinterpret_cast<const float*>(&MODEL_ONE);
    const float dividend = *reinterpret_cast<const float*>(&GEOMETRY_DIVIDEND);
    using FrameChannelFn = double (__cdecl*)(std::uint32_t, std::uint32_t);

    for (U index = 0; index < 4; ++index) {
        auto* output = base + index * 20u;
        if (index < 2) {
            word<float>(output, 0x140) = word<float>(geometry, 0x48) * word<float>(geometry, 0x38);
            const float half_track = word<float>(geometry, 0x3c) * half;
            word<float>(output, 0x144) = (index == 1) ? -half_track : half_track;
        } else {
            word<float>(output, 0x140) = -((one - word<float>(geometry, 0x48)) * word<float>(geometry, 0x38));
            const float half_track = word<float>(geometry, 0x40) * half;
            word<float>(output, 0x144) = (index == 3) ? -half_track : half_track;
        }

        const float scale = index < 2
            ? *reinterpret_cast<const float*>(
                  &SESSION_MODEL_PROFILE(session_geometry_scale_006ee5e4, session_geometry_scale_006ed5e4))
            : *reinterpret_cast<const float*>(
                  &SESSION_MODEL_PROFILE(audio_percent_scale_006ea4a4, session_percent_006e94a4));
        const double channel = reinterpret_cast<FrameChannelFn>(&FRAME_CHANNEL)(0x12u, 1u);
        const float offset = static_cast<float>(static_cast<double>(scale) - (static_cast<double>(dividend) / channel));

        const void* first = session_model_bank_record(geometry, index);
        word<float>(output, 0x148) =
            -((offset + word<float>(geometry, 0x5c)) - word<float>(const_cast<void*>(first), 8));
        const void* second = session_model_bank_record(geometry, index);
        word<float>(output, 0x14c) = word<float>(const_cast<void*>(second), 8);
    }
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
const std::uint32_t session_one_006e87d8 = 0x3f800000;
const std::uint32_t session_four_006e8804 = 0x40800000;
const std::uint32_t session_half_006e944c = 0x3f000000;
const std::uint32_t session_zero_006e9454 = 0;
const std::uint32_t session_percent_006e94a4 = 0x3c23d70a;
const std::uint32_t session_five_006e9514 = 0x40a00000;
const std::uint32_t session_mass_bias_006ed508 = 0x42b40000;
const std::uint32_t session_height_divisor_006ed4e4 = 0x421d7ae1;
const std::uint32_t session_contact_margin_006ed5dc = 0x3e28f5c3;
const std::uint32_t session_response_baseline_006ed5e0 = 0x41900000;
const std::uint32_t session_geometry_scale_006ed5e4 = 0xbc23d70a;
const std::uint32_t session_geometry_dividend_006ed5e8 = 0x457a5000;
const double session_plane_norm_006ed600 = 41.0;
const std::int32_t session_contact_parts_006ed520[16] =
    {4, 0, 1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 2, 3};
}
#else
namespace nr2003::core {
const std::uint32_t session_geometry_scale_006ee5e4 = 0xbc23d70a;
const std::uint32_t session_geometry_dividend_006ee5e8 = 0x457a5000;
const std::uint32_t session_mass_bias_006ee508 = 0x42b40000;
const std::uint32_t session_height_divisor_006ee4e4 = 0x421d7ae1;
const std::uint32_t session_contact_margin_006ee5dc = 0x3e28f5c3;
const double session_plane_norm_006ee600 = 41.0;
const std::int32_t session_contact_parts_006ee520[16] =
    {4, 0, 1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 2, 3};

// Sixteen normal rows, four writable wheel rows, and four selected wheel radii.
std::uint32_t session_contact_rows_00725b30[104] = {
    0x3feb851f, 0x00000000, 0xbce2eb1c, 0x3e85a1cb, 0x3e99999a,
    0x3fc5e354, 0x3f266666, 0xba51b720, 0x3e9d2f1b, 0x3e4ccccd,
    0x3fc5e354, 0xbf266666, 0xba51b720, 0x3e9d2f1b, 0x3e4ccccd,
    0x3f3c6a7f, 0x3f147ae1, 0x3d9a0275, 0x3ec41893, 0x00000000,
    0x3f3c6a7f, 0xbf147ae1, 0x3d9a0275, 0x3ec41893, 0x00000000,
    0xbe7ae148, 0x3ee24dd3, 0x3e7765fe, 0x3f056042, 0x00000000,
    0xbe7ae148, 0xbee24dd3, 0x3e7765fe, 0x3f056042, 0x00000000,
    0xbf8d4fdf, 0x3f2fdf3b, 0xbd31c433, 0x3e8d4fdf, 0x00000000,
    0xbf8d4fdf, 0xbf2fdf3b, 0xbd31c433, 0x3e8d4fdf, 0x00000000,
    0xbe51eb85, 0x3ecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbe51eb85, 0xbecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbf972b02, 0x3ecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbf972b02, 0xbecc49ba, 0x3f056042, 0x3e9d2f1b, 0x00000000,
    0xbff18937, 0x00000000, 0x3e3c6a7f, 0x3ecc49ba, 0x00000000,
    0xc026d917, 0x3ee3d70a, 0x3e1cac08, 0x3eac8b44, 0x3f000000,
    0xc026d917, 0xbee3d70a, 0x3e1cac08, 0x3eac8b44, 0x3f000000,
    0x3fbac083, 0x3f008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0x3fbac083, 0xbf008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0xbfbac083, 0x3f008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0xbfbac083, 0xbf008312, 0xbd9c0ebf, 0x3ed013a9, 0x00000000,
    0x3f066666, 0x3f066666, 0x3f066666, 0x3f066666,
};
}
#endif
