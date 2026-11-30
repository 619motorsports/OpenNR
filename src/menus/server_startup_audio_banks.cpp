#include "startup_audio_bank_lifecycle.h"
#include "wave_factory.h"
#include "sound_curves.h"
#include "sound_resource_startup.h"
#include "core/series_profiles.h"
#include "core/x87_trig.h"
#include "runtime/rts.h"

#include <cstring>
#include <new>

#include <intrin.h>
#pragma STDC FENV_ACCESS ON

extern "C" {
void __fastcall server_construct_profile_005cf812(nr2003::core::SeriesProfileValue*, void*,
    std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
void __fastcall server_season_destroy_005cf7e2(nr2003::core::SeriesProfileValue*, void*);
}
#pragma comment(linker, "/alternatename:@server_construct_profile_005cf812@32=??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z")
#pragma comment(linker, "/alternatename:@server_season_destroy_005cf7e2@8=??1ProfileValue@@UAE@XZ")

namespace nr2003::server {

using menus::SoundBank;
using menus::SoundSample;
using menus::sound_bank_startup::delete_sound_instance;
using menus::sound_bank_startup::load_sound_banks;
using menus::sound_bank_startup::release_sound_banks;
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
const void* startup_integer_methods();
extern std::uint8_t server_zero_state_00760000[0x84f000];

alignas(8) SoundBank sound_banks_00bf8880[5];
alignas(8) SoundBank engine_sound_bank_00bf62d8;
void* sound_bank_resources_00c0057c[5];
void* sound_resources_00d8b3c8[41];
std::int32_t sound_resource_variant_00d8b46c;
std::uint8_t audio_spatial_fade_00747490{1};
std::uint8_t audio_spatial_selection_00747491[1]{1};
float audio_forced_read_ahead_007474a0{3.0f};
menus::ModelSoundSettings model_sound_settings_0074d974;

namespace {
void* __fastcall delete_sound_buffer_00412370(menus::SoundBuffer*, void*, std::uint32_t);
const void* const sound_sample_table_006eb874[]{reinterpret_cast<const void*>(delete_sound_buffer_00412370)};

void* __fastcall delete_sound_buffer_00412370(menus::SoundBuffer* buffer, void*, std::uint32_t flags) {
    menus::sound_bank_startup::destroy_sound_buffer(*buffer, sound_sample_table_006eb874);
    if (flags & 1) ::_memFree(buffer);
    return buffer;
}

using menus::sound_bank_startup::ModelBankDescriptor;

ModelBankDescriptor* model_bank_pair() {
    return reinterpret_cast<ModelBankDescriptor*>(server_zero_state_00760000 + (0x007627f0 - 0x00760000));
}

void __cdecl destroy_model_bank_pair_00411e70() {
    menus::sound_bank_startup::destroy_model_bank_pair(model_bank_pair(), sound_sample_table_006eb874);
}

void __cdecl destroy_sound_banks_00556460() {
    for (unsigned i = 5; i != 0;)
        menus::sound_bank_startup::destroy_sound_bank(sound_banks_00bf8880[--i], sound_sample_table_006eb874);
}

void __cdecl destroy_engine_sound_bank_00556540() {
    menus::sound_bank_startup::destroy_sound_bank(engine_sound_bank_00bf62d8, sound_sample_table_006eb874);
}

constexpr char sound_directory_0074cac8[] = "SOUND";
constexpr char engine_sound_filename_0074cad0[] = "engvol.ces";
constexpr const char* tire_bank_filenames_0074c144[] = {
    "tire_asphalt.ces", "tire_grass.ces", "tire_gravel.ces", "tire_rumble.ces"
};

#pragma pack(push, 1)
struct SoundResourceDescriptor {
    const char* name;
    std::uint8_t option;
    std::uint32_t scale_bits;
};
#pragma pack(pop)
static_assert(sizeof(SoundResourceDescriptor) == 9);

constexpr char sound_variant_section_0074fbf0[] = "Sound";
constexpr char sound_variant_key_0074fbdc[] = "interpolationValue";
constexpr auto sound_variant_profile_offset = 0x00d8b398 - 0x00760000;
constexpr auto sound_variant_description_offset = 0x00d8b471 - 0x00760000;
static_assert(sound_variant_profile_offset + sizeof(core::SeriesIntegerProfile) <= sizeof server_zero_state_00760000);
static_assert(sound_variant_description_offset + sizeof(char) <= sizeof server_zero_state_00760000);

core::SeriesIntegerProfile& sound_variant_profile_00d8b398() {
    return *reinterpret_cast<core::SeriesIntegerProfile*>(server_zero_state_00760000 + sound_variant_profile_offset);
}

void __cdecl destroy_sound_variant_profile_005935d0() {
    server_season_destroy_005cf7e2(&sound_variant_profile_00d8b398().value, nullptr);
}

constexpr SoundResourceDescriptor sound_resource_descriptors_006f5b28[] = {
    {"hit_hard", 0, 0x3dcccccdu}, {"hit_med", 0, 0x3f800000u}, {"hit_soft", 0, 0x3f800000u},
    {"hit_fenc", 0, 0x3f800000u}, {"scr_pave", 1, 0x3f800000u}, {"scr_rail", 1, 0x3f800000u},
    {"wind", 1, 0x3d4ccccdu}, {"fire", 1, 0x3dcccccdu}, {"gearshft", 0, 0x3dcccccdu},
    {"static", 1, 0x3f800000u}, {"crowd", 1, 0x3f800000u}, {"", 1, 0},
    {"tirejack", 0, 0x3e4ccccdu}, {"airwrch", 0, 0x3e99999au}, {"cartap", 0, 0x3e19999au},
    {"hammer", 0, 0x3e19999au}, {"jigsaw", 0, 0x3db851ecu}, {"tire_on", 0, 0x3f800000u},
    {"tire_off", 0, 0x3f800000u}, {"reminder", 0, 0x3f800000u}, {"gsye1", 0, 0x3f800000u},
    {"gsye2", 0, 0x3f800000u}, {"gsye3", 0, 0x3f800000u}, {"gsye4", 0, 0x3f800000u},
    {"gsye5", 0, 0x3f800000u}, {"gsye6", 0, 0x3f800000u}, {"gsye7", 0, 0x3f800000u},
    {"gsye8", 0, 0x3f800000u}, {"gsye9", 0, 0x3f800000u}, {"gsye10", 0, 0x3f800000u},
    {"gsye11", 0, 0x3f800000u}, {"gsye12", 0, 0x3f800000u}, {"backfire", 0, 0x3f800000u},
    {"backfire2", 0, 0x3f800000u}, {"backfire3", 0, 0x3f800000u}, {"backfire4", 0, 0x3f800000u},
    {"backfire_ext", 0, 0x3f800000u}, {"backfire2_ext", 0, 0x3f800000u},
    {"backfire3_ext", 0, 0x3f800000u}, {"backfire4_ext", 0, 0x3f800000u}, {"blimp_cam", 1, 0x3f800000u}
};
static_assert(sizeof sound_resource_descriptors_006f5b28 / sizeof(SoundResourceDescriptor) ==
    menus::sound_bank_startup::resource_count);
}

void __fastcall select_sound_decoder_004e9820(menus::SoundBuffer*, void*, std::uint32_t);
void* __cdecl create_sound_bank_resource_004ea4a0(void*, std::int32_t, std::uint32_t);
std::int32_t* __cdecl crt_errno_006d0096();
long double __cdecl crt_power_006c5750(long double, long double);
void __cdecl pure_call_006c45d0();

namespace {

using menus::BezierSoundCurve;
using menus::ExponentialSoundCurve;
using menus::LinearSoundCurve;
using menus::SoundBuffer;
using menus::SoundCurvePoint;

struct NeutralSoundCurve { const void* const* table; };
static_assert(sizeof(NeutralSoundCurve) == 4);

const float curve_zero_006e9454 = 0.0f;

#pragma pack(push, 1)
struct PackedCurveWord { volatile std::uint32_t value; };
#pragma pack(pop)

__forceinline unsigned compare_curve(long double left, const float& right) {
    std::uint16_t status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    return status;
}

__forceinline void store_curve_float(float& output, long double value) {
    __asm__ volatile("fsts %0" : "=m"(output) : "t"(value) : "memory");
}

// Float memory operands do not load a denormal before x87 checks for NaN.
__forceinline long double curve_subtract(long double value, const float& term) {
    __asm__ volatile("fsubs %1" : "+t"(value) : "m"(term));
    return value;
}

__forceinline long double curve_scale(long double value, const float& factor) {
    __asm__ volatile("fmuls %1" : "+t"(value) : "m"(factor));
    return value;
}

__forceinline long double curve_difference(const float& first, long double second) {
    __asm__ volatile("fsubrs %1" : "+t"(second) : "m"(first));
    return second;
}

__forceinline long double curve_add(long double value, const float& term) {
    __asm__ volatile("fadds %1" : "+t"(value) : "m"(term));
    return value;
}

bool same_curve_input(const LinearSoundCurve& curve) {
    return (compare_curve(curve.first.input, curve.last.input) & 0x4400u) == 0x4000u;
}

// 004E9730 uses the unrounded slope to find the intercept.
void __fastcall initialize_linear_curve_004e9730(LinearSoundCurve* curve, void*) {
    if (same_curve_input(*curve)) return;
    const auto output_span = curve_subtract(curve->last.output, curve->first.output);
    const auto input_span = curve_subtract(curve->last.input, curve->first.input);
    const auto slope = output_span / input_span;
    store_curve_float(curve->slope, slope);
    const auto intercept = curve_difference(curve->first.output, curve_scale(slope, curve->first.input));
    nr2003::core::binding_store_float(&curve->intercept, intercept);
}

bool __fastcall evaluate_linear_curve_004e96e0(
    LinearSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t) {
    nr2003::core::binding_store_float(&point->input, input);
    const long double output = same_curve_input(*curve)
        ? static_cast<long double>(curve->first.output)
        : curve_add(curve_scale(input, curve->slope), curve->intercept);
    store_curve_float(point->output, output);
    if (compare_curve(output, curve_zero_006e9454) & 0x0100u)
        static_cast<volatile float&>(point->output) = 0.0f;
    return true;
}

using InitializeCurve = void (__thiscall*)(void*);

void __fastcall read_linear_curve_004e9760(LinearSoundCurve* curve, void*, PapyFile* file, std::int32_t) {
    ::_fileReadExact(file, &curve->first, 0x14);
    reinterpret_cast<InitializeCurve>(const_cast<void*>(curve->table[0]))(curve);
}

void __fastcall write_linear_curve_004e9780(LinearSoundCurve* curve, void*, PapyFile* file) {
    ::fileWrite(file, &curve->first, 0x14);
}

void copy_linear_parameters(void* output, const void* source) {
    auto* destination = static_cast<PackedCurveWord*>(output);
    auto* input = static_cast<const PackedCurveWord*>(source);
    for (unsigned i = 0; i != 5; ++i) destination[i].value = input[i].value;
}

void __fastcall copy_parameters_linear_curve_004ea140(LinearSoundCurve* curve, void*, void* record) {
    copy_linear_parameters(static_cast<std::uint8_t*>(record) + 4, &curve->first);
    static_cast<PackedCurveWord*>(record)->value = 0;
}

void __fastcall set_parameters_linear_curve_004ea160(LinearSoundCurve* curve, void*, const void* record) {
    const auto* table = curve->table;
    copy_linear_parameters(&curve->first, static_cast<const std::uint8_t*>(record) + 4);
    reinterpret_cast<InitializeCurve>(const_cast<void*>(table[0]))(curve);
}

void __fastcall bounds_linear_curve_004ea180(LinearSoundCurve* curve, void*, float* bounds) {
    const bool forward = (compare_curve(curve->first.input, curve->last.input) & 0x0500u) == 0x0100u;
    const auto* first = forward ? &curve->first.input : &curve->last.input;
    const auto* second = forward ? &curve->last.input : &curve->first.input;
    const auto a = reinterpret_cast<const PackedCurveWord*>(first)->value;
    const auto b = reinterpret_cast<const PackedCurveWord*>(second)->value;
    auto* words = reinterpret_cast<PackedCurveWord*>(bounds);
    words[0].value = a;
    words[1].value = b;
}

float __fastcall scale_linear_curve_004ea1b0(LinearSoundCurve* curve, void*) { return curve->scale; }

void __fastcall initialize_neutral_curve_004ea1c0(NeutralSoundCurve*, void*) {}
bool __fastcall evaluate_neutral_curve_004ea1d0(NeutralSoundCurve*, void*, SoundCurvePoint* point, float, std::uint8_t) {
    point->output = 1.0f;
    return false;
}
void __fastcall read_neutral_curve_004ea1e0(NeutralSoundCurve*, void*, PapyFile*, std::int32_t) {}
void __fastcall write_neutral_curve_004ea1f0(NeutralSoundCurve*, void*, PapyFile*) {}
void __fastcall copy_parameters_neutral_curve_004ea200(NeutralSoundCurve*, void*, void* record) {
    const std::uint32_t kind = 3;
    std::memcpy(record, &kind, sizeof kind);
}
void __fastcall set_parameters_neutral_curve_004ea210(NeutralSoundCurve*, void*, const void*) {}
void __fastcall bounds_neutral_curve_004ea220(NeutralSoundCurve*, void*, float* bounds) {
    bounds[0] = 0.0f;
    bounds[1] = 0.0f;
}
float __fastcall scale_neutral_curve_004ea240(NeutralSoundCurve*, void*) { return 1.0f; }
bool __fastcall flag_neutral_curve_004ea250(NeutralSoundCurve*, void*) { return false; }
bool __fastcall set_flag_neutral_curve_004ea260(NeutralSoundCurve*, void*, std::uint32_t) { return false; }
void __fastcall extra_neutral_curve_004ea270(NeutralSoundCurve*, void*, void*, std::uint32_t) {}

const void* const linear_curve_table_006f2864[] = {
    reinterpret_cast<const void*>(initialize_linear_curve_004e9730),
    reinterpret_cast<const void*>(evaluate_linear_curve_004e96e0),
    reinterpret_cast<const void*>(read_linear_curve_004e9760),
    reinterpret_cast<const void*>(write_linear_curve_004e9780),
    reinterpret_cast<const void*>(copy_parameters_linear_curve_004ea140),
    reinterpret_cast<const void*>(set_parameters_linear_curve_004ea160),
    reinterpret_cast<const void*>(bounds_linear_curve_004ea180),
    reinterpret_cast<const void*>(scale_linear_curve_004ea1b0),
};

const void* const neutral_curve_table_006f2838[] = {
    reinterpret_cast<const void*>(initialize_neutral_curve_004ea1c0),
    reinterpret_cast<const void*>(evaluate_neutral_curve_004ea1d0),
    reinterpret_cast<const void*>(read_neutral_curve_004ea1e0),
    reinterpret_cast<const void*>(write_neutral_curve_004ea1f0),
    reinterpret_cast<const void*>(copy_parameters_neutral_curve_004ea200),
    reinterpret_cast<const void*>(set_parameters_neutral_curve_004ea210),
    reinterpret_cast<const void*>(bounds_neutral_curve_004ea220),
    reinterpret_cast<const void*>(scale_neutral_curve_004ea240),
    reinterpret_cast<const void*>(flag_neutral_curve_004ea250),
    reinterpret_cast<const void*>(set_flag_neutral_curve_004ea260),
    reinterpret_cast<const void*>(extra_neutral_curve_004ea270),
};

const float curve_one_006e87d8 = 1.0f;
const float curve_three_006e962c = 3.0f;
const float bezier_slope_scale_006f2814 = 256.0f;
const double bezier_sample_scale_006f2818 = 255.0;
const float bezier_sample_step_006f2820 = 1.0f / 255.0f;

__forceinline long double multiply_curve_values(long double left, long double right) {
    __asm__ volatile("fmul %%st(1), %%st(0)" : "+t"(left) : "u"(right));
    return left;
}

__forceinline long double add_curve_values(long double left, long double right) {
    __asm__ volatile("faddp %%st, %%st(1)" : "=t"(left) : "0"(right), "u"(left) : "st(1)");
    return left;
}

__forceinline double store_curve_double(long double value) {
    double result;
    __asm__ volatile("fstpl %0" : "=m"(result) : "t"(value) : "st");
    return result;
}

__forceinline void set_curve_control(std::uint16_t control) {
    __asm__ volatile("fldcw %0" : : "m"(control) : "memory");
}

// Server 006C6534..006C6655. The callback's preceding x87 multiply and
// binary64 store already quiet signaling NaNs. The two quiet-NaN error
// branches (006CC8DE) both restore control, set Server errno, and return the
// payload: the operation lookup succeeds and 006D6D16's matherr returns 0.
double split_sound_sample_006c6534(double value, double& whole) {
    std::uint16_t control;
    __asm__ volatile("fstcw %0; fldcw %0" : "=m"(control) : : "memory");
    set_curve_control(0x1f3f);

    std::uint64_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    const auto magnitude = bits & 0x7fffffffffffffffull;
    constexpr std::uint64_t infinity = 0x7ff0000000000000ull;
    if (magnitude >= infinity) {
        // This intermediate store precedes classification in the private CRT.
        const double indefinite = -__builtin_nan("");
        __asm__ volatile("fldl %1; fstpl %0" : "=m"(whole) : "m"(indefinite) : "st");
        whole = store_curve_double(value);
        set_curve_control(control);
        if (magnitude != infinity) {
            *crt_errno_006d0096() = 33;
            return value;
        }
        return (bits >> 63) ? -0.0 : 0.0;
    }

    // 006C6609 first compares against binary64 zero, then loads the value again.
    std::uint16_t status;
    constexpr double zero = 0;
    __asm__ volatile("fldl %1; fcompl %2; fnstsw %%ax"
        : "=a"(status) : "m"(value), "m"(zero) : "st");
    long double integral = value;
    if ((status & 0x4000u) == 0)
        __asm__ volatile("frndint" : "+t"(integral));
    whole = store_curve_double(integral);
    double fraction = value;
    if ((status & 0x4000u) == 0) {
        long double difference = value;
        __asm__ volatile("fsubl %1" : "+t"(difference) : "m"(whole));
        fraction = store_curve_double(difference);
    }
    set_curve_control(control);
    return fraction;
}

// Server 006C4B28..006C4B4F is byte-identical to Main 006C5018..006C503F.
// Only EAX, the low word of the signed 64-bit conversion, indexes this cache.
__forceinline std::uint32_t sound_sample_index_006c4b28(long double value) {
    std::uint16_t control;
    __asm__ volatile("fstcw %0; fwait" : "=m"(control) : "t"(value) : "memory");
    const auto truncate = static_cast<std::uint16_t>(control | 0x0c00u);
    std::int64_t index;
    __asm__ volatile("fldcw %2; fistpll %0; fldcw %3"
        : "=m"(index) : "t"(value), "m"(truncate), "m"(control) : "st", "memory");
    return static_cast<std::uint32_t>(index);
}

void __fastcall evaluate_bezier_first_004e8c40(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    const auto slope = curve_scale(input, curve->first_output_slope);
    core::binding_store_float(&point->output,
        curve_add(curve_scale(slope, bezier_slope_scale_006f2814), curve->samples[0].output));
    if (remap) {
        const auto input_slope = curve_scale(input, curve->first_input_slope);
        core::binding_store_float(&point->input,
            curve_add(curve_scale(input_slope, bezier_slope_scale_006f2814), curve->samples[0].input));
    } else {
        std::memcpy(&point->input, &input, sizeof input);
    }
}

void __fastcall evaluate_bezier_cached_004e8c90(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    long double scaled = input;
    __asm__ volatile("fmull %1" : "+t"(scaled) : "m"(bezier_sample_scale_006f2818));
    double whole;
    const long double fraction = split_sound_sample_006c6534(store_curve_double(scaled), whole);
    const auto index = sound_sample_index_006c4b28(whole);
    // The native indexed address wraps at 32 bits and reads the next sample even at 255.
    const auto address = reinterpret_cast<std::uintptr_t>(&curve->samples[0]) + index * 8u;
#pragma pack(push, 1)
    struct SamplePair { SoundCurvePoint first, next; };
#pragma pack(pop)
    const auto& samples = *reinterpret_cast<const SamplePair*>(address);
    const auto output_span = curve_subtract(samples.next.output, samples.first.output);
    core::binding_store_float(&point->output,
        curve_add(multiply_curve_values(output_span, fraction), samples.first.output));
    if (remap) {
        const auto input_span = curve_subtract(samples.next.input, samples.first.input);
        core::binding_store_float(&point->input,
            curve_add(multiply_curve_values(input_span, fraction), samples.first.input));
    } else {
        std::memcpy(&point->input, &input, sizeof input);
    }
}

void __fastcall evaluate_bezier_last_004e8d10(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    const auto offset = curve_subtract(input, curve_one_006e87d8);
    const auto slope = curve_scale(offset, curve->last_output_slope);
    core::binding_store_float(&point->output,
        curve_add(curve_scale(slope, bezier_slope_scale_006f2814), curve->samples[255].output));
    if (remap) {
        const auto input_slope = curve_scale(offset, curve->last_input_slope);
        core::binding_store_float(&point->input,
            curve_add(curve_scale(input_slope, bezier_slope_scale_006f2814), curve->samples[255].input));
    } else {
        std::memcpy(&point->input, &input, sizeof input);
    }
}

bool __fastcall evaluate_bezier_curve_004e8d60(
    BezierSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t remap) {
    if (curve->cached) {
        const auto parameter = curve_scale(curve_subtract(input, curve->range.minimum), curve->range.reciprocal);
        std::uint16_t status;
        __asm__ volatile("fcoms %3; fsts %1; fnstsw %%ax"
            : "=a"(status), "=m"(input) : "t"(parameter), "m"(curve_one_006e87d8) : "memory");
        const bool at_most_one = (status & 0x4100u) == 0x0100u || (status & 0x4100u) == 0x4000u;
        const bool nonnegative = (compare_curve(parameter, curve_zero_006e9454) & 0x0100u) == 0;
        using Callback = void (__thiscall*)(BezierSoundCurve*, SoundCurvePoint*, float, std::uint8_t);
        reinterpret_cast<Callback>(const_cast<void*>(curve->callbacks[1 + nonnegative - at_most_one]))(
            curve, point, input, remap);
        return true;
    }

    // The native uncached path repeats the clamp and ignores remap.
    if ((compare_curve(input, curve_zero_006e9454) & 0x0500u) == 0x0100u) input = 0;
    else if ((compare_curve(input, curve_one_006e87d8) & 0x4100u) == 0) input = 1;
    long double t = input;
    if ((compare_curve(input, curve_one_006e87d8) & 0x4100u) == 0) t = 1;
    else if ((compare_curve(input, curve_zero_006e9454) & 0x0500u) == 0x0100u) t = 0;

    const auto t2 = multiply_curve_values(t, t);
    const auto t3 = multiply_curve_values(t2, t);
    const auto u = curve_difference(curve_one_006e87d8, t);
    const auto u2 = multiply_curve_values(u, u);
    const auto u3 = multiply_curve_values(u2, u);
    const auto* controls = curve->controls;
    const auto y2 = multiply_curve_values(curve_scale(u, controls[2].output), t2);
    const auto y1 = multiply_curve_values(curve_scale(u2, controls[1].output), t);
    const auto y_middle = curve_scale(add_curve_values(y2, y1), curve_three_006e962c);
    const auto y_first = add_curve_values(y_middle, curve_scale(u3, controls[0].output));
    const auto y = curve_scale(add_curve_values(y_first, curve_scale(t3, controls[3].output)), curve->scale);
    float output;
    core::binding_store_float(&output, y);
    const auto x2_base = curve_scale(u, controls[2].input);
    std::memcpy(&point->output, &output, sizeof output);
    const auto x2 = multiply_curve_values(x2_base, t2);
    const auto x1 = multiply_curve_values(curve_scale(u2, controls[1].input), t);
    const auto x_middle = curve_scale(add_curve_values(x2, x1), curve_three_006e962c);
    const auto x_first = add_curve_values(x_middle, curve_scale(u3, controls[0].input));
    const auto x = add_curve_values(x_first, curve_scale(t3, controls[3].input));
    const auto span = curve_subtract(curve->range.maximum, curve->range.minimum);
    core::binding_store_float(&point->input, curve_add(multiply_curve_values(x, span), curve->range.minimum));
    if ((compare_curve(output, curve_zero_006e9454) & 0x0500u) == 0x0100u)
        static_cast<volatile float&>(point->output) = 0;
    return true;
}

void copy_bezier_words(void* output, const void* source, unsigned count) {
    auto* destination = static_cast<PackedCurveWord*>(output);
    const auto* input = static_cast<const PackedCurveWord*>(source);
    for (unsigned index = 0; index != count; ++index) destination[index].value = input[index].value;
}

void __fastcall initialize_bezier_curve_004e8ed0(BezierSoundCurve* curve, void*) {
    auto& cached = static_cast<volatile std::uint8_t&>(curve->cached);
    cached = 0;
    using Evaluate = bool (__thiscall*)(BezierSoundCurve*, SoundCurvePoint*, float, std::uint8_t);
    for (std::int32_t index = 0; index != 256; ++index) {
        long double sample;
        __asm__ volatile("fildl %1" : "=t"(sample) : "m"(index));
        float input;
        core::binding_store_float(&input, curve_scale(sample, bezier_sample_step_006f2820));
        reinterpret_cast<Evaluate>(const_cast<void*>(curve->table[1]))(curve, &curve->samples[index], input, 1);
    }

    const auto* samples = curve->samples;
    const auto first_input_span = curve_subtract(samples[1].input, samples[0].input);
    copy_bezier_words(&curve->samples[256], &samples[255], 2);
    const auto first_input_slope = curve_scale(first_input_span, bezier_slope_scale_006f2814);
    cached = 1;
    core::binding_store_float(&curve->first_input_slope, first_input_slope);
    core::binding_store_float(&curve->first_output_slope,
        curve_scale(curve_subtract(samples[1].output, samples[0].output), bezier_slope_scale_006f2814));
    core::binding_store_float(&curve->last_input_slope,
        curve_scale(curve_subtract(samples[255].input, samples[254].input), bezier_slope_scale_006f2814));
    core::binding_store_float(&curve->last_output_slope,
        curve_scale(curve_subtract(samples[255].output, samples[254].output), bezier_slope_scale_006f2814));
}

void finish_bezier_parameters(BezierSoundCurve* curve) {
    const auto& range = curve->range;
    if ((compare_curve(range.maximum, range.minimum) & 0x4400u) == 0x4000u) {
        static_cast<volatile float&>(curve->range.reciprocal) = 1;
    } else {
        auto span = curve_subtract(range.maximum, range.minimum);
        __asm__ volatile("fdivrs %1" : "+t"(span) : "m"(curve_one_006e87d8));
        core::binding_store_float(&curve->range.reciprocal, span);
    }
    reinterpret_cast<InitializeCurve>(const_cast<void*>(curve->table[0]))(curve);
}

void __fastcall read_bezier_curve_004e8f90(BezierSoundCurve* curve, void*, PapyFile* file, std::int32_t) {
    ::_fileReadExact(file, &curve->controls, 0x30);
    ::_fileReadExact(file, &curve->controls, 0x30);
    finish_bezier_parameters(curve);
}

void __fastcall write_bezier_curve_004e8ff0(BezierSoundCurve* curve, void*, PapyFile* file) {
    ::fileWrite(file, &curve->controls, 0x30);
}

void __fastcall copy_parameters_bezier_curve_004e9fc0(BezierSoundCurve* curve, void*, void* record) {
    copy_bezier_words(static_cast<std::uint8_t*>(record) + 4, &curve->controls, 12);
    static_cast<PackedCurveWord*>(record)->value = 2;
}

void __fastcall set_parameters_bezier_curve_004e9fe0(BezierSoundCurve* curve, void*, const void* record) {
    copy_bezier_words(&curve->controls, static_cast<const std::uint8_t*>(record) + 4, 12);
    finish_bezier_parameters(curve);
}

void __fastcall bounds_bezier_curve_004ea030(BezierSoundCurve* curve, void*, float* bounds) {
    copy_bezier_words(bounds, &curve->range, 3);
}

float __fastcall scale_bezier_curve_004ea050(BezierSoundCurve* curve, void*) { return curve->scale; }
bool __fastcall flag_bezier_curve_004ea060(BezierSoundCurve*, void*) { return false; }
bool __fastcall set_flag_bezier_curve_004ea070(BezierSoundCurve*, void*, std::uint32_t) { return false; }
void __fastcall extra_bezier_curve_004ea080(BezierSoundCurve*, void*, void*, std::uint32_t) {}

const void* const bezier_curve_table_006f28b0[11] = {
    reinterpret_cast<const void*>(initialize_bezier_curve_004e8ed0),
    reinterpret_cast<const void*>(evaluate_bezier_curve_004e8d60),
    reinterpret_cast<const void*>(read_bezier_curve_004e8f90),
    reinterpret_cast<const void*>(write_bezier_curve_004e8ff0),
    reinterpret_cast<const void*>(copy_parameters_bezier_curve_004e9fc0),
    reinterpret_cast<const void*>(set_parameters_bezier_curve_004e9fe0),
    reinterpret_cast<const void*>(bounds_bezier_curve_004ea030),
    reinterpret_cast<const void*>(scale_bezier_curve_004ea050),
    reinterpret_cast<const void*>(flag_bezier_curve_004ea060),
    reinterpret_cast<const void*>(set_flag_bezier_curve_004ea070),
    reinterpret_cast<const void*>(extra_bezier_curve_004ea080),
};

const double exponential_base_006f2828 = 0x1.5bf0a8b192f43p+1;
const float exponential_samples_006f2830 = 127.0f;
const float exponential_step_006f2834 = 0x1.020408p-7f;
const float curve_half_006e944c = 0.5f;
const float curve_ten_006e9478 = 10.0f;
const float curve_negative_one_006e94a8 = -1.0f;
const double curve_double_zero_006e94b0 = 0.0;
const float extent_step_006e967c = 0x1.0624dep-10f;
const double extent_tolerance_006ec098 = 0x1.0624dd2f1a9fcp-10;
const double extent_minimum_006eedf0 = 0x1.4f8b588e368f1p-17;

__forceinline unsigned compare_curve(long double left, const double& right) {
    std::uint16_t status;
    __asm__ volatile("fcompl %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    return status;
}

__forceinline unsigned compare_curve_values(long double left, long double right) {
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status) : "t"(left), "u"(right) : "st", "st(1)");
    return status;
}

__forceinline bool less_curve(unsigned status) { return (status & 0x0500u) == 0x0100u; }
__forceinline bool less_or_equal_curve(unsigned status) {
    const auto order = status & 0x4100u;
    return order == 0x0100u || order == 0x4000u;
}

__forceinline float round_curve(long double value) {
    float result;
    core::binding_store_float(&result, value);
    return result;
}

// 004E9010, 004E9020 and 004E9050. The caller chooses the interpolation lane.
void __fastcall exponential_boundary_004e9010(
        ExponentialSoundCurve*, void*, SoundCurvePoint* point, std::int32_t,
        float, const SoundCurvePoint*, float boundary) {
    std::memcpy(&point->output, &boundary, 4);
}

void __fastcall exponential_first_004e9020(
        ExponentialSoundCurve* curve, void*, SoundCurvePoint* point, std::int32_t index,
        float fraction, const SoundCurvePoint* samples, float) {
    const auto& output = samples[index].output;
    const auto span = curve_subtract(curve->first_output, output);
    core::binding_store_float(&point->output, curve_difference(output, curve_scale(span, fraction)));
}

void __fastcall exponential_cached_004e9050(
        ExponentialSoundCurve*, void*, SoundCurvePoint* point, std::int32_t index,
        float fraction, const SoundCurvePoint* samples, float) {
    const auto& output = samples[index].output;
    const auto span = curve_subtract(samples[index + 1].output, output);
    core::binding_store_float(&point->output, curve_add(curve_scale(span, fraction), output));
}

// 004E9080. The live half width selects the plateau before its float spill is reused.
bool __fastcall evaluate_exponential_004e9080(
        ExponentialSoundCurve* curve, void*, SoundCurvePoint* point, float input, std::uint8_t) {
    const auto offset = curve_subtract(input, curve->center);
    core::binding_store_float(&point->input, input);
    const auto half = curve_scale(curve->plateau_width, curve_half_006e944c);
    const auto half_width = round_curve(half);
    const auto left_order = compare_curve_values(offset, -half);
    if (!(left_order & 0x0100u) && less_or_equal_curve(compare_curve(offset, half_width))) {
        std::memcpy(&point->output, &curve->center_output, 4);
        return true;
    }
    const float shifted = round_curve(less_curve(compare_curve_values(offset, -half))
        ? curve_add(offset, half_width) : curve_subtract(offset, half_width));

    if (curve->cached) {
        std::uint32_t bits;
        std::memcpy(&bits, &shifted, 4);
        const auto side = 1u - (bits >> 31);
        const auto* samples = curve->sample_tables[side];
        const auto* range = curve->ranges[side];
        const auto normalized = curve_scale(curve_subtract(shifted, range->minimum), range->reciprocal);
        double whole;
        const long double fraction = split_sound_sample_006c6534(
            store_curve_double(curve_scale(normalized, exponential_samples_006f2830)), whole);
        const auto index = static_cast<std::int32_t>(sound_sample_index_006c4b28(whole));
        const bool outside = index < 0 || index >= 128;
        const bool before_first = index == 0 && less_curve(compare_curve(fraction, curve_double_zero_006e94b0));
        const bool nonnegative = (!outside || before_first) &&
            !(compare_curve(fraction, curve_double_zero_006e94b0) & 0x0100u);
        const auto slot = unsigned(outside) + 3u * unsigned(nonnegative) + 2u * unsigned(before_first);
        using Callback = void (__thiscall*)(ExponentialSoundCurve*, SoundCurvePoint*, std::int32_t,
            float, const SoundCurvePoint*, float);
        const auto* address = reinterpret_cast<const std::uint8_t*>(&curve->boundary_outputs[1]) + slot * 4;
        Callback callback;
        std::memcpy(&callback, address, 4);
        callback(curve, point, index, round_curve(fraction), samples, curve->boundary_outputs[index > 0]);
        return true;
    }

    const bool first = !(compare_curve(curve_subtract(curve->center, half_width), input) & 0x4100u);
    if (!first && !less_curve(compare_curve(curve_add(half_width, curve->center), input))) {
        std::memcpy(&point->output, &curve->center_output, 4);
        return true;
    }
    const auto& exponent = first ? curve->first_exponent : curve->last_exponent;
    const auto& endpoint = first ? curve->first_output : curve->last_output;
    const auto shift_squared = curve_scale(shifted, shifted);
    const auto exponent_squared = curve_scale(exponent, exponent);
    const auto factor = crt_power_006c5750(exponential_base_006f2828, -(shift_squared / exponent_squared));
    const auto span = curve_subtract(curve->center_output, endpoint);
    core::binding_store_float(&point->output, curve_add(multiply_curve_values(factor, span), endpoint));
    return true;
}

using EvaluateExponential = bool (__thiscall*)(ExponentialSoundCurve*, SoundCurvePoint*, float, std::uint8_t);

void sample_exponential(ExponentialSoundCurve* curve, SoundCurvePoint& point, float input) {
    reinterpret_cast<EvaluateExponential>(const_cast<void*>(curve->table[1]))(curve, &point, input, 1);
}

unsigned compare_extent(const ExponentialSoundCurve& curve, float output) {
    long double edge = curve.last_output;
    __asm__ volatile("faddl %1" : "+t"(edge) : "m"(extent_tolerance_006ec098));
    return compare_curve_values(edge, output);
}

// 004E9280. Walk to the endpoint, then halve the step to narrow the last interval.
float exponential_extent_004e9280(ExponentialSoundCurve* curve) {
    auto step = round_curve(curve_scale(curve_scale(curve->last_exponent, extent_step_006e967c), curve_ten_006e9478));
    float position = 0.0f;
    SoundCurvePoint point;
    sample_exponential(curve, point, position);
    if (!(compare_extent(*curve, point.output) & 0x4100u)) return position;
    auto previous_output = point.output;
    for (;;) {
        auto candidate = round_curve(curve_add(position, step));
        sample_exponential(curve, point, candidate);
        if (compare_extent(*curve, point.output) & 0x0100u) {
            position = candidate;
            continue;
        }
        const auto delta = __builtin_fabsl(curve_subtract(previous_output, point.output));
        if (less_curve(compare_curve(delta, extent_tolerance_006ec098))) return position;
        do {
            step = round_curve(curve_scale(step, curve_half_006e944c));
            candidate = round_curve(curve_add(position, step));
            sample_exponential(curve, point, candidate);
        } while (!(compare_extent(*curve, point.output) & 0x0100u));
        position = candidate;
        previous_output = point.output;
        step = round_curve(curve_scale(step, curve_half_006e944c));
    }
}

float exponential_reciprocal(long double span) {
    if (less_curve(compare_curve(span, extent_minimum_006eedf0))) return 999999.0f;
    __asm__ volatile("fdivrs %1" : "+t"(span) : "m"(curve_one_006e87d8));
    return round_curve(span);
}

__forceinline long double exponential_sample_step(std::int32_t index) {
    long double wide;
    __asm__ volatile("fildl %1" : "=t"(wide) : "m"(index));
    return curve_scale(wide, exponential_step_006f2834);
}

// 004E9400. Build both tables with the center and plateau temporarily cleared.
void __fastcall initialize_exponential_004e9400(ExponentialSoundCurve* curve, void*) {
    auto& fields = *static_cast<volatile ExponentialSoundCurve*>(curve);
    const auto center = fields.center;
    const auto first_exponent = fields.first_exponent;
    const auto first_output = static_cast<long double>(fields.first_output);
    const auto saved_first = round_curve(first_output);
    const auto last_exponent = fields.last_exponent;
    const auto last_output = fields.last_output;
    const auto center_output = fields.center_output;
    const auto plateau = fields.plateau_width;
    const bool negative = less_curve(compare_curve(center_output, curve_zero_006e9454));
    fields.cached = 0;
    fields.center = 0.0f;
    fields.plateau_width = 0.0f;
    if (negative) {
        core::binding_store_float(&curve->center_output, curve_scale(curve->center_output, curve_negative_one_006e94a8));
        core::binding_store_float(&curve->first_output, curve_scale(curve->first_output, curve_negative_one_006e94a8));
        core::binding_store_float(&curve->last_output, curve_scale(curve->last_output, curve_negative_one_006e94a8));
    }
    core::binding_store_float(&curve->last_output, first_output);
    fields.last_exponent = fields.first_exponent;
    const long double first_extent = exponential_extent_004e9280(curve);
    fields.first_range.maximum = 0.0f;
    core::binding_store_float(&curve->first_range.minimum, -first_extent);
    fields.first_range.reciprocal = exponential_reciprocal(first_extent);
    for (std::int32_t i = 0; i != 128; ++i) {
        const auto input = multiply_curve_values(exponential_sample_step(i), -static_cast<long double>(curve->first_range.minimum));
        sample_exponential(curve, curve->first_samples[i], round_curve(curve_add(input, curve->first_range.minimum)));
    }

    fields.last_output = last_output;
    fields.last_exponent = last_exponent;
    fields.last_range.minimum = 0.0f;
    const long double last_extent = exponential_extent_004e9280(curve);
    core::binding_store_float(&curve->last_range.maximum, last_extent);
    fields.last_range.reciprocal = exponential_reciprocal(curve_subtract(last_extent, curve->last_range.minimum));
    for (std::int32_t i = 0; i != 128; ++i)
        sample_exponential(curve, curve->last_samples[i],
            round_curve(curve_scale(exponential_sample_step(i), curve->last_range.maximum)));

    const auto* first_last = reinterpret_cast<const PackedCurveWord*>(&curve->first_samples[127]);
    auto* first_extra = reinterpret_cast<PackedCurveWord*>(&curve->first_samples[128]);
    const auto first_x = first_last[0].value;
    const auto first_y = first_last[1].value;
    first_extra[0].value = first_x;
    fields.sample_tables[0] = curve->first_samples;
    fields.sample_tables[1] = curve->last_samples;
    first_extra[1].value = first_y;
    fields.ranges[1] = &curve->last_range;
    fields.boundary_outputs[0] = fields.first_output;
    core::binding_store_float(&curve->last_samples[128].input,
        curve_add(exponential_sample_step(128), curve->last_samples[127].input));
    fields.center = center;
    fields.last_samples[128].output = fields.last_output;
    fields.boundary_outputs[1] = fields.last_output;
    fields.first_output = saved_first;
    fields.plateau_width = plateau;
    fields.first_exponent = first_exponent;
    fields.ranges[0] = &curve->first_range;
    fields.last_exponent = last_exponent;
    fields.last_output = last_output;
    fields.cached = 1;
    if (less_curve(compare_curve(center_output, curve_zero_006e9454))) {
        core::binding_store_float(&curve->center_output, curve_scale(curve->center_output, curve_negative_one_006e94a8));
        core::binding_store_float(&curve->first_output, curve_scale(saved_first, curve_negative_one_006e94a8));
        core::binding_store_float(&curve->last_output, curve_scale(last_output, curve_negative_one_006e94a8));
    }
}

void __fastcall read_exponential_004e9670(ExponentialSoundCurve* curve, void*, PapyFile* file, std::int32_t version) {
    ::_fileReadExact(file, &curve->center, version < 3 ? 0x18 : 0x1c);
    if (version < 3) curve->plateau_width = 0.0f;
    reinterpret_cast<InitializeCurve>(const_cast<void*>(curve->table[0]))(curve);
}
void __fastcall write_exponential_004e96c0(ExponentialSoundCurve* curve, void*, PapyFile* file) {
    ::fileWrite(file, &curve->center, 0x1c);
}
void __fastcall copy_exponential_004ea090(ExponentialSoundCurve* curve, void*, void* record) {
    copy_bezier_words(static_cast<std::uint8_t*>(record) + 4, &curve->center, 7);
    static_cast<PackedCurveWord*>(record)->value = 1;
}
void __fastcall set_exponential_004ea0b0(ExponentialSoundCurve* curve, void*, const void* record) {
    const auto* table = curve->table;
    copy_bezier_words(&curve->center, static_cast<const std::uint8_t*>(record) + 4, 7);
    reinterpret_cast<InitializeCurve>(const_cast<void*>(table[0]))(curve);
}
void __fastcall bounds_exponential_004ea0d0(ExponentialSoundCurve* curve, void*, float* bounds) {
    const auto half = curve_scale(curve->plateau_width, curve_half_006e944c);
    const auto first = curve_add(curve->first_range.minimum, curve->center);
    core::binding_store_float(&bounds[0], first - half);
    const auto last = curve_add(curve->last_range.maximum, curve->center);
    core::binding_store_float(&bounds[1], last + half);
}
float __fastcall scale_exponential_004ea100(ExponentialSoundCurve* curve, void*) { return curve->center_output; }
bool __fastcall flag_exponential_004ea110(ExponentialSoundCurve*, void*) { return false; }
bool __fastcall set_flag_exponential_004ea120(ExponentialSoundCurve*, void*, std::uint32_t) { return false; }
void __fastcall extra_exponential_004ea130(ExponentialSoundCurve*, void*, void*, std::uint32_t) {}

const void* const exponential_curve_table_006f2884[11] = {
    reinterpret_cast<const void*>(initialize_exponential_004e9400),
    reinterpret_cast<const void*>(evaluate_exponential_004e9080),
    reinterpret_cast<const void*>(read_exponential_004e9670),
    reinterpret_cast<const void*>(write_exponential_004e96c0),
    reinterpret_cast<const void*>(copy_exponential_004ea090),
    reinterpret_cast<const void*>(set_exponential_004ea0b0),
    reinterpret_cast<const void*>(bounds_exponential_004ea0d0),
    reinterpret_cast<const void*>(scale_exponential_004ea100),
    reinterpret_cast<const void*>(flag_exponential_004ea110),
    reinterpret_cast<const void*>(set_flag_exponential_004ea120),
    reinterpret_cast<const void*>(extra_exponential_004ea130),
};

const void* const base_curve_table_006f28dc[] = {
    reinterpret_cast<const void*>(pure_call_006c45d0), reinterpret_cast<const void*>(pure_call_006c45d0),
    reinterpret_cast<const void*>(pure_call_006c45d0), reinterpret_cast<const void*>(pure_call_006c45d0),
    reinterpret_cast<const void*>(pure_call_006c45d0), reinterpret_cast<const void*>(pure_call_006c45d0),
    reinterpret_cast<const void*>(pure_call_006c45d0), reinterpret_cast<const void*>(pure_call_006c45d0),
};

template<class Curve>
volatile Curve* __fastcall allocate_sound_decoder(volatile SoundBuffer& state, void** allocation) {
    auto* memory = static_cast<int>(::_memAlloc(allocation, sizeof(Curve))) != 0 ? *allocation : nullptr;
    if (!memory) {
        state.decoder = nullptr;
        return nullptr;
    }
    volatile auto* curve = ::new (memory) Curve;
    curve->table = base_curve_table_006f28dc;
    state.decoder = memory;
    return curve;
}

// 004E9990, 004E9A40 and 004E9BA0.
void read_sound_pair(menus::SoundBufferPair& pair, PapyFile* file, std::int32_t version) {
    for (auto& buffer : pair.buffers) {
        ::_fileReadExact(file, &buffer.decoder_kind, 4);
        select_sound_decoder_004e9820(&buffer, nullptr, buffer.decoder_kind);
        if (auto* decoder = buffer.decoder) {
            auto** table = *static_cast<void***>(decoder);
            using Read = void (__thiscall*)(void*, PapyFile*, std::int32_t);
            reinterpret_cast<Read>(table[2])(decoder, file, version);
        }
    }
}

void read_sound_sample(SoundSample& sample, PapyFile* file, std::int32_t version) {
    ::_fileReadExact(file, sample.filename, 64);
    ::_fileReadExact(file, &sample.value_a0, 4);
    ::_fileReadExact(file, &sample.value_a4, 4);
    ::_fileReadExact(file, &sample.value_a8, 4);
    ::_fileReadExact(file, &sample.flag_b8, 1);
    ::_fileReadExact(file, &sample.value_ac, 4);
    ::_fileReadExact(file, &sample.value_b0, 4);
    read_sound_pair(sample.buffer_pairs[1], file, version);
    read_sound_pair(sample.buffer_pairs[0], file, version);
}

}

// Server 004E9820. The RTS allocator uses the caller's original kind word.
__declspec(noinline) void __fastcall select_sound_decoder_004e9820(SoundBuffer* buffer, void*, std::uint32_t) {
    auto& state = static_cast<volatile SoundBuffer&>(*buffer);
    if (void* old = state.decoder) ::_memFree(old);
    const auto* kind_home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto kind = *kind_home;
    state.decoder_kind = kind;
    auto** allocation = reinterpret_cast<void**>(const_cast<std::uint32_t*>(kind_home));
    switch (kind) {
    case 0: // 004E9900
        if (auto* curve = allocate_sound_decoder<LinearSoundCurve>(state, allocation))
            curve->table = linear_curve_table_006f2864;
        break;
    case 1: // 004E98A5
        if (auto* curve = allocate_sound_decoder<ExponentialSoundCurve>(state, allocation)) {
            curve->cached = 0;
            curve->table = exponential_curve_table_006f2884;
            curve->callbacks[0] = reinterpret_cast<const void*>(exponential_boundary_004e9010);
            curve->callbacks[1] = reinterpret_cast<const void*>(exponential_first_004e9020);
            curve->callbacks[2] = reinterpret_cast<const void*>(exponential_cached_004e9050);
        }
        break;
    case 2: // 004E984A
        if (auto* curve = allocate_sound_decoder<BezierSoundCurve>(state, allocation)) {
            curve->cached = 0;
            curve->table = bezier_curve_table_006f28b0;
            curve->callbacks[0] = reinterpret_cast<const void*>(evaluate_bezier_first_004e8c40);
            curve->callbacks[1] = reinterpret_cast<const void*>(evaluate_bezier_cached_004e8c90);
            curve->callbacks[2] = reinterpret_cast<const void*>(evaluate_bezier_last_004e8d10);
        }
        break;
    case 4: // 004E992E
        if (auto* curve = allocate_sound_decoder<NeutralSoundCurve>(state, allocation))
            curve->table = neutral_curve_table_006f2838;
        break;
    default:
        state.decoder = nullptr;
    }
}

// 004E9DE0..004E9EEC. Version 1 leaves the existing sample count untouched.
void __fastcall read_sound_bank_004e9de0(void* receiver, void*, PapyFile* file) {
    auto& bank = *static_cast<SoundBank*>(receiver);
    for (unsigned index = 0; index < 32; ++index) bank.ordered_samples[index] = &bank.samples[index];

    ::_fileReadExact(file, &bank.version, 4);
    if (bank.version <= 1) return;
    ::_fileReadExact(file, bank.values_1824, 8);
    for (unsigned index = 0; index < 8; ++index) {
        ::_fileReadExact(file, &bank.values_182c[index], 4);
        ::_fileReadExact(file, &bank.values_184c[index], 4);
    }
    for (auto& value : bank.values_186c) ::_fileReadExact(file, &value, 4);
    ::_fileReadExact(file, &bank.sample_count, 4);

    auto& active = static_cast<volatile SoundBank&>(bank);
    for (std::int32_t index = 0; index < active.sample_count; ++index) {
        read_sound_sample(*active.ordered_samples[index], file, active.version);
        active.ordered_samples[index]->index = static_cast<std::uint32_t>(index);
    }
}

// Server 004ECE30 opens the file before the sample reader takes it.
void* __cdecl create_sound_sample_resource_004ece30(const char* filename, float scale, std::uint8_t option) {
    PapyFile* file;
    if (!filename || !*filename || static_cast<int>(::libfileOpenRead(&file, filename)) == 0) return nullptr;
    auto* sample = create_sound_sample_from_file_004ece80(file, scale, option, -1);
    ::fileClose(file);
    return sample;
}

// Server CRT slot 2931: 00593560 constructs and then registers the same profile.
void __cdecl cpp_initializer_00593560() {
    auto& profile = sound_variant_profile_00d8b398();
    auto* description = reinterpret_cast<char*>(server_zero_state_00760000 + sound_variant_description_offset);
    server_construct_profile_005cf812(&profile.value, nullptr, 0,
        sound_variant_section_0074fbf0, sound_variant_key_0074fbdc, description, 2, 2);
    const auto seed = static_cast<std::uint32_t>(
        static_cast<const volatile std::int32_t&>(sound_resource_variant_00d8b46c));
    static_cast<std::uint32_t* volatile&>(profile.destination) =
        reinterpret_cast<std::uint32_t*>(&sound_resource_variant_00d8b46c);
    static_cast<volatile std::uint32_t&>(profile.default_value) = seed;
    static_cast<volatile std::uint32_t&>(profile.current_value) = seed;
    static_cast<void** volatile&>(profile.value.table) =
        static_cast<void**>(const_cast<void*>(startup_integer_methods()));
    register_exit_006c4a50(destroy_sound_variant_profile_005935d0);
}

// Server 005935E0..005937C0. The fallback does not clear the sample's counter.
std::int32_t __cdecl load_sound_resource_005935e0(std::int32_t index) {
    const auto& descriptor = sound_resource_descriptors_006f5b28[index];
    auto* volatile& slot = sound_resources_00d8b3c8[index];
    const char* name = descriptor.name;
    if (!*name) {
        slot = nullptr;
        return 1;
    }
    if (static_cast<int>(::fileChDir(::fileGetHomeDir())) == 0 ||
        static_cast<int>(::fileChDir(sound_directory_0074cac8)) == 0) return 0;

    const bool variant_file = index >= 20 && index <= 31;
    const char* suffix = ".wav";
    if (variant_file) {
        switch (static_cast<const volatile std::int32_t&>(sound_resource_variant_00d8b46c)) {
        case 0x801e: name = "GSYEK"; break;
        case 0x1c20: name = "GSYER"; break;
        case 0xcea0: name = "GSYEA"; break;
        case 0x18eb4: name = "GSYEB"; break;
        case 0x118bc: name = "GSYEJ"; break;
        default: suffix = ".ogg"; break;
        }
    }
    char filename[256]{};
    const auto name_length = std::strlen(name);
    std::memcpy(filename, name, name_length);
    std::memcpy(filename + name_length, suffix, 5);
    float scale;
    std::memcpy(&scale, &descriptor.scale_bits, sizeof scale);
    slot = create_sound_sample_resource_004ece30(filename, scale, descriptor.option);
    if (auto* sample = slot) {
        static_cast<volatile std::uint32_t*>(sample)[1] = 0;
    } else if (variant_file) {
        slot = create_sound_sample_resource_004ece30("gsye.wav", scale, descriptor.option);
    }
    return slot != nullptr;
}

// Server 005937D0, 004E9B40 and 004E9B60.
void __cdecl release_sound_resource_005937d0(std::int32_t index) {
    auto* volatile& slot = sound_resources_00d8b3c8[index];
    if (auto* resource = slot) delete_sound_instance(resource);
    slot = nullptr;
}

void __fastcall release_sound_sample_004e9b40(SoundSample* sample, void*) {
    auto& slot = static_cast<volatile SoundSample*>(sample)->resource;
    if (auto* resource = slot) {
        delete_sound_instance(resource);
        slot = nullptr;
    }
}

std::int32_t __fastcall load_sound_sample_004e9b60(SoundSample* sample, void*) {
    auto& record = *static_cast<volatile SoundSample*>(sample);
    if (!record.resource) {
        record.resource = create_sound_sample_resource_004ece30(sample->filename, 1.0f, record.value_a4 == 0);
    }
    return record.resource != nullptr;
}

// Server slot 164 at 00411D10 initializes the live descriptor pair.
void __cdecl cpp_initializer_00411d10() {
    menus::sound_bank_startup::initialize_model_bank_pair(model_bank_pair(), sound_sample_table_006eb874);
    register_exit_006c4a50(destroy_model_bank_pair_00411e70);
}

// Server 005563F0 / 00556490.
void __cdecl start_sound_banks_005563f0() {
    for (auto& bank : sound_banks_00bf8880)
        menus::sound_bank_startup::initialize_sound_bank(bank, sound_sample_table_006eb874);
    register_exit_006c4a50(destroy_sound_banks_00556460);
}

void __cdecl start_engine_sound_bank_00556490() {
    menus::sound_bank_startup::initialize_sound_bank(engine_sound_bank_00bf62d8, sound_sample_table_006eb874);
    register_exit_006c4a50(destroy_engine_sound_bank_00556540);
}

// Server 00556560 and 005566C0.
std::int32_t __cdecl load_sound_banks_00556560() {
    return load_sound_banks<load_sound_resource_005935e0, release_sound_resource_005937d0,
        read_sound_bank_004e9de0, load_sound_sample_004e9b60, create_sound_bank_resource_004ea4a0>(
        sound_banks_00bf8880, engine_sound_bank_00bf62d8, sound_bank_resources_00c0057c,
        tire_bank_filenames_0074c144, sound_directory_0074cac8, engine_sound_filename_0074cad0);
}

void __cdecl release_sound_banks_005566c0() {
    release_sound_banks<release_sound_resource_005937d0, release_sound_sample_004e9b40>(
        sound_banks_00bf8880, engine_sound_bank_00bf62d8, sound_bank_resources_00c0057c);
}

}
