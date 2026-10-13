#include "track_coordinates.h"
#include "pit_lane_query.h"

#include <cassert>
#include <cstring>

namespace nr::physics {

void check_track_coordinates() {
    assert(track_segment_count_00bad920 == 0);
    assert(track_segments_00bcf734 == nullptr);
    assert(track_surface_resolution_00bba5a0 == 0.0F);
    std::uint32_t hash = 2166136261U;
    for (const auto word : track_surface_noise_006f41d8) {
        for (unsigned shift = 0; shift < 32; shift += 8) {
            hash = (hash ^ ((word >> shift) & 0xFFU)) * 16777619U;
        }
    }
    assert(hash == 0x2E52DBA2U);
    const float saved_scale = track_surface_scale_0074c36c;
    track_surface_scale_0074c36c = 1.0F;
    float height = 0.0F;
    adjust_track_surface_00513eaa(nullptr, 0, 0.0F, 0.0F, 0.0F, &height, nullptr);
    assert(height == 0.0F);
    adjust_track_surface_00513eaa(nullptr, 9, 0.0F, 0.0F, 0.0F, &height, nullptr);
    assert(height == 0.0F);
    adjust_track_surface_00513eaa(nullptr, 5, 0.0F, 0.0F, 0.0F, &height, nullptr);
    std::uint32_t result_bits;
    std::memcpy(&result_bits, &height, sizeof(result_bits));
    assert(result_bits == track_surface_noise_006f41d8[0]);
    height = 0.0F;
    adjust_track_surface_00513eaa(nullptr, 8, 0.2F, 0.2F, 0.0F, &height, nullptr);
    std::memcpy(&result_bits, &height, sizeof(result_bits));
    assert(result_bits == track_surface_noise_006f41d8[17]);
    track_surface_scale_0074c36c = saved_scale;

    const auto saved_map = pit_lane_map_00bdbd98;
    const auto saved_flag = track_refresh_flag_00bcf730;
    const auto saved_length = track_length_value_00bad918;
    track_refresh_flag_00bcf730 = 0;
    track_length_value_00bad918 = 1000.0F;
    initialize_pit_lane_tables_00536d10();
    auto& map = pit_lane_map_00bdbd98;
    map.reset_005360c0();
    map.populate_00536100();
    assert(map.value_00 == 0 && map.value_04 == 0);
    assert(map.segments[0].count == 0 && map.segments[1].count == 0);
    auto& segment = map.segments[0];
    segment.entry_00535d80(0)[0] = 100.0F;
    segment.entry_00535d80(0)[1] = 0.0F;
    map.populate_00536100();
    assert(map.value_00 == 1 && map.value_04 == 1 && segment.count == 1);
    assert(segment.distance_00535da0(0) == 10.0F);
    float lower;
    float upper;
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(&segment);
    std::memcpy(&lower, bytes + 0x0B, sizeof(lower));
    std::memcpy(&upper, bytes + 0x0F, sizeof(upper));
    assert(lower == 90.0F && upper == 103.0F && bytes[0x0A] == 0);
    pit_lane_map_00bdbd98 = saved_map;
    track_refresh_flag_00bcf730 = saved_flag;
    track_length_value_00bad918 = saved_length;
}

}
