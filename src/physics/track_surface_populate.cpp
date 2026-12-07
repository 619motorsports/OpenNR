#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "track_surface_population.h"
#include "core/x87_trig.h"

#pragma STDC FENV_ACCESS ON

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

#if defined(NR2003_SERVER_SURFACE_POPULATION)
namespace nr2003::server {
extern std::uint8_t* track_segments_00bce7a4;
extern std::int32_t track_segment_count_00bac990;
void __cdecl build_surface_sample_words(void*, const void*, std::uint32_t, std::uint32_t, std::int32_t)
    NR_MSVC_ALIAS("?build_surface_sample_values_0050fc10@server@nr2003@@YAXPAXPBXMMH@Z");
}
#else
namespace nr::physics {
void __cdecl build_surface_sample_words(void*, const void*, std::uint32_t, std::uint32_t, std::int32_t)
    NR_MSVC_ALIAS("?build_surface_sample_values_00510100@physics@nr@@YAXPAXPBXMMH@Z");
}
#endif

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Index = std::int32_t;
using nr2003::core::binding_compare_float;
using nr2003::core::binding_load_float;
using nr2003::core::binding_multiply_float;
using nr2003::core::binding_store_float;
using nr2003::core::binding_subtract_float;
using nr2003::core::binding_subtract_from_float;
using nr2003::core::X87Order;

constexpr Word segment_stride = 0x1550;
constexpr Word surface_stride = 0x14;
constexpr Word sample_stride = 8;
constexpr Word extra_stride = 0x20;
constexpr Word profile_stride = 0x30;
constexpr float spacing = 0x1.99999ap-3F;
constexpr float zero = 0.0F;

#if defined(NR2003_SERVER_SURFACE_POPULATION)
const volatile Index& segment_count = nr2003::server::track_segment_count_00bac990;
Byte* volatile& segments = nr2003::server::track_segments_00bce7a4;
constexpr auto random_integer = nr2003::core::server_random_integer_005f5180;
constexpr auto seed_random = nr2003::core::seed_server_random_005f5160;
constexpr auto build_samples = nr2003::server::build_surface_sample_words;
// Server 006F35E0.
constexpr Word default_profile[12] = {
    0, 0, 0, 0, 0x3E4CCCCDu, 0x40000000u, 0x40A00000u, 0x40E00000u,
    0x3ECCCCCDu, 0x41200000u, 0x41C80000u, 0x425C0000u
};
#else
const volatile Index& segment_count = nr::physics::track_segment_count_00bad920;
Byte* volatile& segments = nr::physics::track_segments_00bcf734;
constexpr auto random_integer = nr2003::core::random_integer_005f5670;
constexpr auto seed_random = nr2003::core::seed_random_005f5650;
constexpr auto build_samples = nr::physics::build_surface_sample_words;
constexpr auto& default_profile = nr::physics::surface_default_record_006f45e0;
#endif

template<class T>
__forceinline volatile T& cell(const void* record, Word offset = 0) {
#ifdef _WIN32
    struct [[gnu::packed, gnu::may_alias]] Field { T value; };
#else
    struct [[gnu::may_alias]] Field { T value; };
#endif
    return reinterpret_cast<volatile Field*>(reinterpret_cast<std::uintptr_t>(record) + offset)->value;
}

__forceinline long double load_index(const volatile Index& index) {
    return static_cast<long double>(index);
}

__forceinline void store_difference(Byte* destination, const void* left, const void* right) {
    binding_store_float(destination,
                        binding_subtract_float(binding_load_float(cell<float>(left)), cell<float>(right)));
}

__forceinline Index last_lane(const void* segment, Word count_offset) {
    return __builtin_bit_cast(Index, cell<Word>(segment, count_offset) - 1u);
}
}

#if defined(NR2003_SERVER_SURFACE_POPULATION)
namespace nr2003::server {
// Server 005100D0.
void __cdecl populate_track_surface_samples_005100d0(const void* request) {
#else
namespace nr::physics {
// Main 005105C0.
void __cdecl populate_track_surface_samples_005105c0(const void* request) {
#endif
    // The request slot is also reused as the lane ordinal in pass two.
    volatile Word request_slot = nr::platform::ptr_to_u32(request);
    auto* const request_home = reinterpret_cast<Byte*>(const_cast<Word*>(&request_slot));
    const Index saved_seed = random_integer(0);
    Index count = segment_count;
    for (Index segment_index = 0; segment_index < count; ++segment_index, count = segment_count) {
        auto* const segment = segments + static_cast<Word>(segment_index) * segment_stride;
        auto* const track = cell<const void*>(request_home);
        const auto sample_start = load_index(cell<Index>(segment, 0x1538));
        const auto* const sources = cell<const void*>(track, 0xc);
        const auto grid_start = binding_multiply_float(sample_start, spacing);
        const auto* const source = cell<const void*>(sources, static_cast<Word>(segment_index) * 4u);
        const auto profile_count = cell<Index>(track, 0x49);
        Word phase;
        binding_store_float(&phase, binding_subtract_from_float(grid_start, cell<float>(segment, 4)));

        const void* fallback_profile = default_profile;
        if (profile_count > 0) {
            const auto* const profile = cell<const void*>(track, 0x4d);
            if (binding_compare_float(binding_load_float(cell<float>(profile, 0x20)), zero) == X87Order::greater)
                fallback_profile = profile;
        }

        const auto segment_seed = static_cast<Word>(segment_index) << 4;
        auto lanes = cell<Index>(source, 0x5a);
        cell<Index>(segment, 0x1540) = lanes;
        if (lanes > 0) {
            for (Index lane = 0; lane < lanes; ++lane) {
                const auto sample_count = cell<Word>(segment, 0x153c);
                auto* const rows = cell<Byte*>(segment, 0x1544);
                const auto lane_offset = static_cast<Word>(lane);
                auto* const row = rows + lane_offset * surface_stride;
                auto* const sample_slot = row + 0x10;
                cell<Byte*>(sample_slot) = rows + static_cast<Word>(lanes) * surface_stride
                                         + sample_count * lane_offset * sample_stride;
                const auto* const input = cell<const Byte*>(source, 0x62) + lane_offset * 0xc;
                cell<Word>(row) = cell<Word>(input);
                store_difference(row + 8, input + 4, input);
                seed_random(__builtin_bit_cast(Index, segment_seed + lane_offset), 0);

                const auto build_count = cell<Index>(segment, 0x153c);
                const auto length = cell<Word>(segment, 8);
                const auto profile_offset = cell<Word>(input, 8) * profile_stride;
                const auto* const profiles = cell<const Byte*>(cell<const void*>(request_home), 0x4d);
                auto* const samples = cell<Byte*>(sample_slot);
                build_samples(samples, profiles + profile_offset, phase, length, build_count);
                lanes = cell<Index>(segment, 0x1540);
            }
        } else {
            auto* const row = cell<Byte*>(segment, 0x1544);
            cell<Index>(segment, 0x1540) = 1;
            cell<Byte*>(row, 0x10) = row + surface_stride;
            cell<Word>(row) = 0;
            cell<Word>(row, 8) = 0;
            seed_random(__builtin_bit_cast(Index, segment_seed), 0);

            const auto build_count = cell<Index>(segment, 0x153c);
            const auto length = cell<Word>(segment, 8);
            build_samples(cell<Byte*>(row, 0x10), fallback_profile, phase, length, build_count);
        }

        auto extra_count = cell<Index>(source, 0x5e);
        cell<Index>(segment, 0x1548) = extra_count;
        for (Index lane = 0; lane < extra_count; ++lane) {
            auto* const input = cell<const Byte*>(source, 0x66) + static_cast<Word>(lane) * 0x10;
            auto* const row = cell<Byte*>(segment, 0x154c) + static_cast<Word>(lane) * extra_stride;
            cell<Word>(row) = cell<Word>(input);
            store_difference(row + 8, input + 4, input);
            cell<Word>(row, 0x10) = cell<Word>(input, 8);
            store_difference(row + 0x18, input + 0xc, input + 8);
            extra_count = cell<Index>(segment, 0x1548);
        }
    }

    // Only rows with a successor receive deltas; the final row's odd words stay untouched.
    for (Index segment_index = 0; segment_index < count; ++segment_index, count = segment_count) {
        auto* const segment = segments + static_cast<Word>(segment_index) * segment_stride;
        // In pass two the native code reuses that same argument word as the lane ordinal.
        cell<Word>(request_home) = 0;
        auto last_surface = last_lane(segment, 0x1540);
        Word row_offset = 0;
        for (Index lane = 0; lane < last_surface;) {
            auto* const row = cell<Byte*>(segment, 0x1544) + row_offset;
            auto* const next = row + surface_stride;
            store_difference(row + 4, next, row);
            store_difference(row + 0xc, next + 8, row + 8);
            auto sample_count = cell<Index>(segment, 0x153c);
            for (Index sample = 0; sample < sample_count; ++sample) {
                auto* const current_samples = cell<Byte*>(row, 0x10);
                auto* const next_samples = cell<Byte*>(next, 0x10);
                const Word offset = static_cast<Word>(sample) * sample_stride;
                store_difference(current_samples + offset + 4, next_samples + offset, current_samples + offset);
                sample_count = cell<Index>(segment, 0x153c);
            }
            lane = __builtin_bit_cast(Index, cell<Word>(request_home) + 1u);
            last_surface = last_lane(segment, 0x1540);
            row_offset += surface_stride;
            cell<Index>(request_home) = lane;
        }
        auto last_extra = last_lane(segment, 0x1548);
        for (Index lane = 0; lane < last_extra; ++lane) {
            auto* const row = cell<Byte*>(segment, 0x154c) + static_cast<Word>(lane) * extra_stride;
            auto* const next = row + extra_stride;
            store_difference(row + 4, next, row);
            store_difference(row + 0xc, next + 8, row + 8);
            store_difference(row + 0x14, next + 0x10, row + 0x10);
            store_difference(row + 0x1c, next + 0x18, row + 0x18);
            last_extra = last_lane(segment, 0x1548);
        }
    }
    seed_random(saved_seed, 0);
}
}
