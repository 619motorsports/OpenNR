#include "../platform/msvc_alias.h"
#include "core/x87_trig.h"
#include "physics/track_coordinates.h"
#include "physics/track_frame.h"

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

#if defined(NR2003_SERVER_MODEL_TRACK_ATTENUATION)
#define ATTENUATION_NAMESPACE nr2003::server
#define ATTENUATION_CALLBACK model_track_attenuation_callback_005645e0
#define ATTENUATION_SAMPLE sample_model_track_attenuation_0051609a
#define CALLBACK_SYMBOL "?model_track_attenuation_callback_005645e0@server@nr2003@@YANIIII@Z"
#define SAMPLE_SYMBOL "?sample_model_track_attenuation_0051609a@server@nr2003@@YANPAXP6ANIIII@Z@Z"
#else
#define ATTENUATION_NAMESPACE nr2003::graphics
#define ATTENUATION_CALLBACK model_track_attenuation_callback_00564ad0
#define ATTENUATION_SAMPLE sample_model_track_attenuation_0051658a
#define CALLBACK_SYMBOL "?model_track_attenuation_callback_00564ad0@graphics@nr2003@@YANIIII@Z"
#define SAMPLE_SYMBOL "?sample_model_track_attenuation_0051658a@graphics@nr2003@@YANPAXP6ANIIII@Z@Z"
#endif

namespace ATTENUATION_NAMESPACE {
#if defined(NR2003_SERVER_MODEL_TRACK_ATTENUATION)
extern std::int32_t track_segment_count_00bac990;
extern std::uint8_t* track_segments_00bce7a4;
extern float track_length_00bac988;
#endif

namespace {
using Word = std::uint32_t;
using Signed = std::int32_t;
using Callback = long double (__cdecl*)(Word, Word, Word, Word);
using nr2003::core::binding_load_float;

#if defined(NR2003_SERVER_MODEL_TRACK_ATTENUATION)
const volatile auto& segment_count = track_segment_count_00bac990;
auto* volatile& segment_base = track_segments_00bce7a4;
const volatile auto& track_length = track_length_00bac988;
#else
const volatile auto& segment_count = nr::physics::track_segment_count_00bad920;
auto* volatile& segment_base = nr::physics::track_segments_00bcf734;
const volatile auto& track_length = nr::physics::track_length_value_00bad918;
#endif

const float wrap_threshold = -1.0f;
const float zero = 0.0f;
const float one = 1.0f;
const float maximum_distance = 10.0f;
const float attenuation_boundary = 0x1.8cccccp+0f;
const float attenuation_scale = 0x1.e4bbd6p-4f;

template<class T>
const volatile T& field(const void* object, unsigned offset) {
    return *reinterpret_cast<const volatile T*>(static_cast<const std::uint8_t*>(object) + offset);
}

__forceinline unsigned compare(long double left, const volatile float& right) {
    const long double rhs = binding_load_float(right);
    if (left > rhs) return 0x0000u;
    if (left < rhs) return 0x0100u;
    if (left == rhs) return 0x4000u;
    return 0x4500u;
}
bool greater(long double left, const volatile float& right) {
    return (compare(left, right) & 0x4100) == 0;
}
bool less(long double left, const volatile float& right) {
    return (compare(left, right) & 0x0500) == 0x0100;
}
long double read_float(const void* object, unsigned offset) {
    return binding_load_float(field<float>(object, offset));
}
Word float_word(float value) {
    return __builtin_bit_cast(Word, value);
}
}

long double __cdecl ATTENUATION_CALLBACK(Word, Word, Word, Word) NR_MSVC_ALIAS(CALLBACK_SYMBOL);
long double __cdecl ATTENUATION_SAMPLE(void*, Callback) NR_MSVC_ALIAS(SAMPLE_SYMBOL);

// Main 00564AD0 / Server 005645E0 write the third argument before testing the distance.
__declspec(noinline) long double __cdecl ATTENUATION_CALLBACK(Word, Word, Word, Word) {
    auto* const home = static_cast<volatile Word*>(__builtin_frame_address(0)) + 2;
    auto* const floats = reinterpret_cast<volatile float*>(home);
    floats[2] = static_cast<float>(binding_load_float(floats[2]) - binding_load_float(floats[0]));
    if (greater(binding_load_float(floats[1]), maximum_distance) ||
        less(binding_load_float(floats[2]), zero)) return zero;

    switch (home[3]) {
    case 1: case 2: case 10: case 11: case 16: break;
    default: return zero;
    }
    if (greater(binding_load_float(floats[2]), one)) home[2] = 0x3f800000u;
    const auto distance = binding_load_float(floats[1]);
    if (less(distance, attenuation_boundary))
        return binding_load_float(one) * binding_load_float(floats[2]);
    const auto weight = 1.0L - (distance - binding_load_float(attenuation_boundary)) *
                               binding_load_float(attenuation_scale);
    return weight * binding_load_float(floats[2]);
}

// Main 0051658A / Server 0051609A keep the largest contribution in the first argument home.
__declspec(noinline) long double __cdecl ATTENUATION_SAMPLE(void*, Callback) {
    auto* const home = static_cast<volatile Word*>(__builtin_frame_address(0)) + 2;
    const auto* const source = reinterpret_cast<const void*>(home[0]);
    const auto index = field<Word>(source, 0x54) & 0x7fffu;
    if (static_cast<Signed>(index) >= segment_count) return zero;

    auto travelled = read_float(source, 0x3c);
    const auto* const segment = segment_base + index * 0x1550;
    travelled -= read_float(segment, 4);
    if (less(travelled, wrap_threshold)) travelled += binding_load_float(track_length);
    const auto scaled = travelled * read_float(segment, 0x0c);
    Word i = field<Word>(segment, 0x60);
    const auto last = field<Signed>(segment, 0x64);
    auto& best = *reinterpret_cast<volatile float*>(home);
    best = 0.0f;
    const volatile float fraction = static_cast<float>(scaled);
    const volatile float height = static_cast<float>(read_float(source, 8) - read_float(source, 0x20));
    if (static_cast<Signed>(i) > last) return binding_load_float(best);

    auto row_address = reinterpret_cast<std::uintptr_t>(segment) + 0x8d8 + i * 0x108;
    do {
        const auto* const row = reinterpret_cast<const std::uint8_t*>(row_address);
        const auto lateral_delta = read_float(row, 0x54) - read_float(row, 0x50);
        const auto kind = field<Word>(row, 0);
        const auto lateral = lateral_delta * binding_load_float(fraction) + read_float(row, 0x50);
        const auto distance = static_cast<float>(__builtin_fabsl(lateral - read_float(source, 0x40)));
        const auto curve = static_cast<float>(binding_load_float(fraction) * read_float(row, 0x104) +
                                              read_float(row, 0x100));
        const auto callback = reinterpret_cast<Callback>(home[1]);
        const auto sample = callback(float_word(height), float_word(distance), float_word(curve), kind);
        if (greater(sample, best)) best = static_cast<float>(sample);
        ++i;
        row_address += 0x108;
    } while (static_cast<Signed>(i) <= field<Signed>(segment, 0x64));
    return binding_load_float(best);
}
}
