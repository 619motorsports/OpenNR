#include "../platform/msvc_alias.h"
#include "track_initialization.h"
#include "core/x87_integer.h"
#include "core/x87_trig.h"
#include <cmath>
#include <cstring>

#if defined(NR2003_SERVER_TRACK_INITIALIZE)
#include "runtime/rts_startup.h"
#endif

#pragma STDC FENV_ACCESS ON
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

#if defined(NR2003_SERVER_TRACK_INITIALIZE)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t* track_segments_00bce7a4;
extern std::int32_t track_segment_count_00bac990;
extern float track_length_00bac988;

double __cdecl initialize_track_segment_00510a10(const void*, float, std::int32_t);
void __cdecl build_track_links_00511b9a(std::int32_t);
float __cdecl track_length_0051692a();

// The float argument is pushed as a word; both providers leave the result in ST0.
long double __cdecl initialize_segment_words(const void*, std::uint32_t, std::int32_t)
    NR_MSVC_ALIAS("?initialize_track_segment_00510a10@server@nr2003@@YANPBXMH@Z");
long double __cdecl read_track_length_st0()
    NR_MSVC_ALIAS("?track_length_0051692a@server@nr2003@@YAMXZ");
#else
namespace nr::physics {
long double __cdecl initialize_segment_words(const void*, std::uint32_t, std::int32_t)
    NR_MSVC_ALIAS("?initialize_track_segment_00510f00@physics@nr@@YANPBXMH@Z");
long double __cdecl read_track_length_st0()
    NR_MSVC_ALIAS("?track_length_00516e1a@physics@nr@@YAMXZ");
#endif

namespace {
using namespace nr::physics;
using nr2003::core::X87Order;
using nr2003::core::binding_add_float;
using nr2003::core::binding_compare_float;
using nr2003::core::binding_copy_float;
using nr2003::core::binding_divide_float;
using nr2003::core::binding_load_float;
using nr2003::core::binding_multiply_float;
using nr2003::core::binding_sincos;
using nr2003::core::binding_store_float;
using nr2003::core::binding_subtract_float;
using nr2003::core::binding_subtract_from_float;
using nr2003::core::binding_truncate_integer;

using Word = std::uint32_t;
constexpr Word segment_stride = 0x1550;
constexpr Word band_stride = 0x48;
constexpr float extrema_limit = __builtin_bit_cast(float, 0x501502f9u);

#if defined(NR2003_SERVER_TRACK_INITIALIZE)
template<class T, Word Address>
__forceinline volatile T& server_state() {
    NR_ASSERT_LAYOUT_32((Address >= 0x00760000 &&
                  Address + sizeof(T) <= 0x00760000 + sizeof(server_zero_state_00760000)), "");
    return *reinterpret_cast<volatile T*>(server_zero_state_00760000 + (Address - 0x00760000));
}
bool allocate(void** slot, Word bytes) { return ::_memAlloc(slot, bytes) != 0; }
constexpr auto build_links = build_track_links_00511b9a;
#else
constexpr auto allocate = nr2003::menus::mem_allocate_005cfce4;
constexpr auto build_links = build_track_links_0051208a;
#endif

template<class T>
__forceinline const volatile T& packed_field(const void* base, Word offset) {
    return *reinterpret_cast<const volatile T*>(reinterpret_cast<std::uintptr_t>(base) + offset);
}

__forceinline void store_float(volatile float& output, long double value) {
    binding_store_float(const_cast<float*>(&output), value);
}

__forceinline void store_float_bits(volatile float& output, Word bits) {
    reinterpret_cast<volatile Word&>(output) = bits;
}

__forceinline X87Order compare_without_pop(long double value, const volatile float& bound) {
    const long double rhs = bound;
    if (value < rhs) return X87Order::less;
    if (value > rhs) return X87Order::greater;
    if (value == rhs) return X87Order::equal;
    return X87Order::unordered;
}

__forceinline long double divide_from_float(long double denominator, const volatile float& numerator) {
    return static_cast<long double>(numerator) / denominator;
}

struct SegmentExtrema {
    float min_x = extrema_limit;
    float max_x = -extrema_limit;
    float min_y = extrema_limit;
    float max_y = -extrema_limit;

    __forceinline void include(long double x, long double y) {
        // Compare X in ST0 but spill Y to binary32 before either Y comparison.
        float stored_y;
        binding_store_float(&stored_y, y);
        if (compare_without_pop(x, max_x) == X87Order::greater) binding_copy_float(&max_x, x);
        if (compare_without_pop(x, min_x) == X87Order::less) binding_store_float(&min_x, x);
        if (binding_compare_float(binding_load_float(stored_y), max_y) == X87Order::greater)
            __builtin_memcpy(&max_y, &stored_y, sizeof(float));
        if (binding_compare_float(binding_load_float(stored_y), min_y) == X87Order::less)
            __builtin_memcpy(&min_y, &stored_y, sizeof(float));
    }

    __forceinline long double sample_spacing(const volatile float& length, std::int32_t samples) const {
        const auto height = binding_subtract_float(binding_load_float(max_y), min_y);
        const auto width = binding_subtract_float(binding_load_float(max_x), min_x);
        const auto area_length = binding_multiply_float(height * width, length);
        double scale;
        std::memcpy(&scale, &track_constant_006f4628, sizeof(scale));
        const long double spacing =
            (static_cast<long double>(std::sqrt(static_cast<double>(area_length))) * scale) /
            static_cast<long double>(samples);
        return binding_add_float(spacing, packed_field<float>(track_constant_006ed00c, 0));
    }
};

__forceinline void include_segment_edge(SegmentExtrema& bounds, const void* segment,
                                       Word kind, const float& lateral) {
    const auto& origin_x = packed_field<float>(segment, 0x30);
    const auto& origin_y = packed_field<float>(segment, 0x34);
    const auto& basis_y = packed_field<float>(segment, 0x40);
    const auto& basis_x = packed_field<float>(segment, 0x44);
    // Server 006E9454 and Main 006EA454 contain the same binary32 +0.
    const auto& zero = static_cast<const volatile float&>(track_zero_006ea454);
    if (kind == 1) {
        const auto& segment_length = packed_field<float>(segment, 0x08);
        auto along_x = binding_multiply_float(binding_load_float(segment_length), basis_x);
        along_x = binding_multiply_float(along_x, zero);
        const auto across_x = binding_multiply_float(binding_load_float(lateral), basis_y);
        const auto x = binding_add_float(along_x + across_x, origin_x);
        auto along_y = binding_multiply_float(binding_load_float(segment_length), basis_y);
        along_y = binding_multiply_float(along_y, zero);
        const auto base_y = binding_subtract_from_float(along_y, origin_y);
        const auto across_y = binding_multiply_float(binding_load_float(lateral), basis_x);
        bounds.include(x, base_y + across_y);
    } else {
        const auto turn = binding_multiply_float(binding_load_float(packed_field<float>(segment, 0x50)), zero);
        float angle, cosine, sine, radius;
        binding_store_float(&angle, binding_add_float(turn, packed_field<float>(segment, 0x4c)));
        binding_sincos(angle, cosine, sine);
        binding_store_float(&radius, binding_subtract_float(binding_load_float(basis_x), lateral));
        const auto radial_x = binding_multiply_float(binding_load_float(sine), radius);
        const auto x = binding_add_float(radial_x, origin_x);
        const auto radial_y = binding_multiply_float(binding_load_float(cosine), radius);
        bounds.include(x, binding_subtract_from_float(radial_y, origin_y));
    }
}
}

#if defined(NR2003_SERVER_TRACK_INITIALIZE)
// Server 00510680..00510A0B.
std::uint32_t __cdecl initialize_track_segments_00510680(const void* track) {
    std::uint8_t* volatile& segments = track_segments_00bce7a4;
    volatile std::int32_t& count = track_segment_count_00bac990;
    volatile float& length = track_length_00bac988;
    auto& spacing = server_state<float, 0x00bce768>();
    auto& half_length = server_state<float, 0x00bac9a4>();
    auto& negative_half_length = server_state<float, 0x00ba6288>();
    auto& position_scale = server_state<float, 0x00bac980>();
    auto& inverse_scale = server_state<float, 0x00bce760>();
    auto& position_range = server_state<std::int32_t, 0x00b9bc24>();
    auto& half_position_range = server_state<std::int32_t, 0x00b9bfc8>();
    auto& negative_half_position_range = server_state<std::int32_t, 0x00bb2fc4>();
#else
// Main 00510B70..00510EFB.
std::uint32_t __cdecl initialize_track_segments_00510b70(const void* track) {
    std::uint8_t* volatile& segments = track_segments_00bcf734;
    volatile std::int32_t& count = track_segment_count_00bad920;
    volatile float& length = track_length_value_00bad918;
    volatile float& spacing = track_float_00bcf6f8;
    volatile float& half_length = track_float_00bad934;
    volatile float& negative_half_length = track_float_00ba7218;
    volatile float& position_scale = track_float_00bad910;
    volatile float& inverse_scale = track_float_00bcf6f0;
    volatile std::int32_t& position_range = track_word_00b9cbb4;
    volatile std::int32_t& half_position_range = track_word_00b9cf58;
    volatile std::int32_t& negative_half_position_range = track_word_00bb3f54;
#endif
    const Word bytes = packed_field<Word>(track, 0x10) * segment_stride;
    if (static_cast<int>(allocate(reinterpret_cast<void**>(const_cast<std::uint8_t**>(&segments)), bytes)) == 0)
        return 0;

    TrackFpuState fpu;
    save_track_fpu_0056772e(&fpu, 1, 3);
    store_float_bits(length, 0);
    const auto initial_count = packed_field<std::int32_t>(track, 0x10);
    count = initial_count;

    SegmentExtrema bounds;
    std::int32_t processed = 0;
    if (initial_count > 0) {
        do {
            const auto base = reinterpret_cast<std::uintptr_t>(segments);
            const auto* definitions = packed_field<const void* const*>(track, 0x0c);
            const auto length_word = reinterpret_cast<const volatile Word&>(length);
            const auto* segment = reinterpret_cast<const void*>(base + static_cast<Word>(processed) * segment_stride);
            const auto* definition = packed_field<const void*>(definitions, static_cast<Word>(processed) * 4u);
            store_float(length, initialize_segment_words(definition, length_word, processed));
            ++processed;

            const Word first_kind = packed_field<Word>(segment, 0);
            const Word first_lateral_word = packed_field<Word>(segment, 0xb0);
            include_segment_edge(bounds, segment, first_kind, __builtin_bit_cast(float, first_lateral_word));

            const Word band = packed_field<Word>(segment, 0x54);
            const Word second_kind = packed_field<Word>(segment, 0);
            float second_lateral;
            binding_store_float(&second_lateral,
                binding_load_float(packed_field<float>(segment, 0x68u + band * band_stride)));
            include_segment_edge(bounds, segment, second_kind, second_lateral);
        } while (processed < count);
    }
    if (processed > 0) store_float(spacing, bounds.sample_spacing(length, processed));
    else store_float_bits(spacing, 0x42c80000u);

    const auto half = binding_multiply_float(binding_load_float(length), track_half_006ea44c);
    binding_copy_float(const_cast<float*>(&half_length), half);
    store_float(negative_half_length, -half);

    const auto denominator = binding_add_float(binding_load_float(length), packed_field<float>(track_constant_006ea478, 0));
    const auto scale = divide_from_float(denominator, packed_field<float>(track_constant_006f4620, 0));
    binding_copy_float(const_cast<float*>(&position_scale), scale);
    if (binding_compare_float(scale, packed_field<float>(track_constant_006f461c, 0)) == X87Order::greater)
        store_float_bits(position_scale, 0x44800000u);
    store_float(inverse_scale, binding_divide_float(binding_load_float(track_one_006e97d8), position_scale));

    const auto scaled_length = binding_multiply_float(read_track_length_st0(), position_scale);
    const auto range = __builtin_bit_cast(std::int32_t, static_cast<Word>(binding_truncate_integer(scaled_length)));
    position_range = range;
    const auto range_half = range >> 1;
    half_position_range = range_half;
    negative_half_position_range = -range_half;

    for (std::int32_t index = 0; index < count; ++index) build_links(index);
    restore_track_fpu_0056775d(&fpu);
    return 1;
}

#if !defined(NR2003_SERVER_TRACK_INITIALIZE)
// Main getter for the spacing initialized at 00510B70.
// Evidence: ev_6e2cf8dfd397c5efc3736adc39498d4462463fc92ece05c8a762a3d4432731cc;
// ev_ace8cf8236884b502894be8c411ed53c62ffdd20a5fbca0e9a893e6a2d623b5.
long double __cdecl track_sample_spacing_005170aa() {
    return track_float_00bcf6f8;
}
#endif

}

