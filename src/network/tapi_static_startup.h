#pragma once
#include "../platform/msvc_alias.h"

#include "tapi_pool.h"
#include "core/series_profiles.h"

namespace nr2003::core {
SeriesProfileValue* __fastcall construct_profile_005cfd02(SeriesProfileValue*, void*,
    std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
}

namespace nr2003::network {

namespace detail {

inline constexpr unsigned tapi_record_count = 4;
inline constexpr unsigned tapi_record_stride = 0xb02;

#pragma pack(push, 1)
struct TapiRecordWord {
    volatile std::uint32_t value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(TapiRecordWord) == 4 && alignof(TapiRecordWord) == 1), "");

__forceinline void initialize_tapi_record_bank(std::uint8_t* data) {
    for (unsigned rows = tapi_record_count; rows != 0; --rows, data += tapi_record_stride) {
        reinterpret_cast<TapiRecordWord*>(data + 0x4c5)->value = 0;
        for (unsigned offset = 0xc5; offset < 0x4c5; offset += 4)
            reinterpret_cast<TapiRecordWord*>(data + offset)->value = UINT32_MAX;
        reinterpret_cast<TapiRecordWord*>(data + 0x8dd)->value = 0;
        *static_cast<volatile std::uint8_t*>(data + 0x8e9) = 0;
        for (unsigned offset = 0x4dd; offset < 0x8dd; offset += 4)
            reinterpret_cast<TapiRecordWord*>(data + offset)->value = UINT32_MAX;
        reinterpret_cast<TapiRecordWord*>(data + 0x8ee)->value = 0;
        reinterpret_cast<TapiRecordWord*>(data + 0x8ea)->value = 0;
    }
}

} // namespace detail

extern float tapi_phase_scale_00f57514;
extern float tapi_phase_inverse_00f542f8;
extern float tapi_frame_scale_00f57510;
extern float tapi_frame_inverse_00f54900;
extern const float tapi_phase_numerator_006e97d4;
extern const float tapi_frame_numerator_006e97dc;
extern const float tapi_phase_denominator_006f7964;
extern const float tapi_frame_denominator_006f7968;
extern nr2003::core::SeriesIntegerProfile tapi_rate_profile_00f57538;
extern const char tapi_rate_description_0075397c[34];
extern const char tapi_rate_key_007539a0[25];
extern const char tapi_rate_section_007539bc[15];
void __cdecl initialize_tapi_phase_scale_005c8590();
void __cdecl initialize_tapi_phase_inverse_005c85c0();
void __cdecl initialize_tapi_frame_scale_005c85f0();
void __cdecl initialize_tapi_frame_inverse_005c8620();
void __cdecl start_tapi_phase_scale_005c8580();
void __cdecl start_tapi_phase_inverse_005c85b0();
void __cdecl start_tapi_frame_scale_005c85e0();
void __cdecl start_tapi_frame_inverse_005c8610();
void __cdecl initialize_tapi_records_005c8650();
void __cdecl start_tapi_records_005c8640();
void __cdecl initialize_tapi_rate_profile_005c86c0();
std::int32_t __cdecl start_tapi_rate_profile_005c86b0();
std::int32_t __cdecl register_tapi_rate_profile_exit_005c8710();
void __cdecl destroy_tapi_rate_profile_005c8720();
void check_tapi_static_startup();

}
