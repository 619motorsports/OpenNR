#pragma once
#include "../platform/msvc_alias.h"

#include "startup_audio.h"

#include <cstddef>

namespace nr2003::menus {

void check_sound_curve_callbacks();
void check_bezier_initialization_precision();
void check_exponential_initialization_precision();
extern const double exponential_curve_base_006f3828;
extern const float exponential_curve_sample_scale_006f3830;
extern const float bezier_curve_slope_scale_006f3814;
extern const double bezier_curve_sample_scale_006f3818;
extern const float bezier_curve_sample_step_006f3820;
extern const float exponential_curve_negative_one_006ea4a8;
extern const double exponential_curve_span_limit_006efdf0;
extern const float exponential_curve_sample_step_006f3834;

struct SoundCurvePoint { float input; float output; };
struct SoundCurveRange { float minimum; float maximum; float reciprocal; };

#pragma pack(push, 1)
struct LinearSoundCurve {
    const void* const* table;
    float intercept;
    float slope;
    SoundCurvePoint first;
    SoundCurvePoint last;
    float scale;
};
struct BezierSoundCurve {
    const void* const* table;
    SoundCurvePoint controls[4];
    SoundCurveRange range;
    float scale;
    std::uint8_t cached;
    SoundCurvePoint samples[257];
    float first_output_slope;
    float first_input_slope;
    float last_output_slope;
    float last_input_slope;
    const void* callbacks[3];
};
struct ExponentialSoundCurve {
    const void* const* table;
    float center;
    float first_exponent;
    float first_output;
    float last_output;
    float last_exponent;
    float center_output;
    float plateau_width;
    std::uint8_t cached;
    SoundCurvePoint first_samples[129];
    SoundCurveRange first_range;
    SoundCurvePoint last_samples[129];
    SoundCurveRange last_range;
    SoundCurvePoint* sample_tables[2];
    SoundCurveRange* ranges[2];
    float boundary_outputs[2];
    const void* callbacks[3];
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(LinearSoundCurve) == 0x20), "");
NR_ASSERT_LAYOUT_32((sizeof(BezierSoundCurve) == 0x859), "");
NR_ASSERT_LAYOUT_32((offsetof(BezierSoundCurve, cached) == 0x34), "");
NR_ASSERT_LAYOUT_32((offsetof(BezierSoundCurve, samples) == 0x35), "");
NR_ASSERT_LAYOUT_32((offsetof(BezierSoundCurve, first_output_slope) == 0x83D), "");
NR_ASSERT_LAYOUT_32((offsetof(BezierSoundCurve, callbacks) == 0x84D), "");
NR_ASSERT_LAYOUT_32((sizeof(ExponentialSoundCurve) == 0x86D), "");
NR_ASSERT_LAYOUT_32((offsetof(ExponentialSoundCurve, first_samples) == 0x21), "");
NR_ASSERT_LAYOUT_32((offsetof(ExponentialSoundCurve, first_range) == 0x429), "");
NR_ASSERT_LAYOUT_32((offsetof(ExponentialSoundCurve, last_samples) == 0x435), "");
NR_ASSERT_LAYOUT_32((offsetof(ExponentialSoundCurve, last_range) == 0x83D), "");
NR_ASSERT_LAYOUT_32((offsetof(ExponentialSoundCurve, callbacks) == 0x861), "");

void __fastcall evaluate_bezier_first_004e9130(BezierSoundCurve*, void*, SoundCurvePoint*, float, std::uint8_t);
void __fastcall evaluate_bezier_cached_004e9180(BezierSoundCurve*, void*, SoundCurvePoint*, float, std::uint8_t);
void __fastcall evaluate_bezier_last_004e9200(BezierSoundCurve*, void*, SoundCurvePoint*, float, std::uint8_t);
void __fastcall evaluate_exponential_boundary_004e9500(ExponentialSoundCurve*, void*, SoundCurvePoint*, std::int32_t, float, const SoundCurvePoint*, float);
void __fastcall evaluate_exponential_first_004e9510(ExponentialSoundCurve*, void*, SoundCurvePoint*, std::int32_t, float, const SoundCurvePoint*, float);
void __fastcall evaluate_exponential_cached_004e9540(ExponentialSoundCurve*, void*, SoundCurvePoint*, std::int32_t, float, const SoundCurvePoint*, float);

void __fastcall initialize_neutral_curve_004ea6b0(void*, void*);
bool __fastcall evaluate_neutral_curve_004ea6c0(void*, void*, SoundCurvePoint*, float, std::uint8_t);
void __fastcall read_neutral_curve_004ea6d0(void*, void*, ::PapyFile*, std::int32_t);
void __fastcall write_neutral_curve_004ea6e0(void*, void*, ::PapyFile*);
void __fastcall copy_parameters_neutral_curve_004ea6f0(void*, void*, void*);
void __fastcall set_parameters_neutral_curve_004ea700(void*, void*, void*);
void __fastcall bounds_neutral_curve_004ea710(void*, void*, float*);
float __fastcall scale_neutral_curve_004ea730(void*, void*);
bool __fastcall flag_neutral_curve_004ea740(void*, void*);
bool __fastcall set_flag_neutral_curve_004ea750(void*, void*, std::uint32_t);
void __fastcall extra_neutral_curve_004ea760(void*, void*, void*, std::uint32_t);
void __fastcall initialize_linear_curve_004e9c20(LinearSoundCurve*, void*);
bool __fastcall evaluate_linear_curve_004e9bd0(LinearSoundCurve*, void*, SoundCurvePoint*, float, std::uint8_t);
void __fastcall read_linear_curve_004e9c50(LinearSoundCurve*, void*, ::PapyFile*, std::int32_t);
void __fastcall write_linear_curve_004e9c70(LinearSoundCurve*, void*, ::PapyFile*);
void __fastcall copy_parameters_linear_curve_004ea630(LinearSoundCurve*, void*, void*);
void __fastcall set_parameters_linear_curve_004ea650(LinearSoundCurve*, void*, void*);
void __fastcall bounds_linear_curve_004ea670(LinearSoundCurve*, void*, float*);
float __fastcall scale_linear_curve_004ea6a0(LinearSoundCurve*, void*);
void __fastcall initialize_exponential_curve_004e98f0(ExponentialSoundCurve*, void*);
bool __fastcall evaluate_exponential_curve_004e9570(ExponentialSoundCurve*, void*, SoundCurvePoint*, float, std::uint8_t);
void __fastcall read_exponential_curve_004e9b60(ExponentialSoundCurve*, void*, ::PapyFile*, std::int32_t);
void __fastcall write_exponential_curve_004e9bb0(ExponentialSoundCurve*, void*, ::PapyFile*);
void __fastcall copy_parameters_exponential_curve_004ea580(ExponentialSoundCurve*, void*, void*);
void __fastcall set_parameters_exponential_curve_004ea5a0(ExponentialSoundCurve*, void*, void*);
void __fastcall bounds_exponential_curve_004ea5c0(ExponentialSoundCurve*, void*, float*);
float __fastcall scale_exponential_curve_004ea5f0(ExponentialSoundCurve*, void*);
bool __fastcall flag_exponential_curve_004ea600(ExponentialSoundCurve*, void*);
bool __fastcall set_flag_exponential_curve_004ea610(ExponentialSoundCurve*, void*, std::uint32_t);
void __fastcall extra_exponential_curve_004ea620(ExponentialSoundCurve*, void*, void*, std::uint32_t);
void __fastcall initialize_bezier_curve_004e93c0(BezierSoundCurve*, void*);
bool __fastcall evaluate_bezier_curve_004e9250(BezierSoundCurve*, void*, SoundCurvePoint*, float, std::uint8_t);
void __fastcall read_bezier_curve_004e9480(BezierSoundCurve*, void*, ::PapyFile*, std::int32_t);
void __fastcall write_bezier_curve_004e94e0(BezierSoundCurve*, void*, ::PapyFile*);
void __fastcall copy_parameters_bezier_curve_004ea4b0(BezierSoundCurve*, void*, void*);
void __fastcall set_parameters_bezier_curve_004ea4d0(BezierSoundCurve*, void*, void*);
void __fastcall bounds_bezier_curve_004ea520(BezierSoundCurve*, void*, float*);
float __fastcall scale_bezier_curve_004ea540(BezierSoundCurve*, void*);
bool __fastcall flag_bezier_curve_004ea550(BezierSoundCurve*, void*);
bool __fastcall set_flag_bezier_curve_004ea560(BezierSoundCurve*, void*, std::uint32_t);
void __fastcall extra_bezier_curve_004ea570(BezierSoundCurve*, void*, void*, std::uint32_t);
float __fastcall exponential_curve_extent_004e9770(ExponentialSoundCurve*, void*);

}
