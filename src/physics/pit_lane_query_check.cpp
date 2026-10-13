#include "pit_lane_query.h"
#include "model_damage_totals.h"

#include <cassert>
#include <cstring>

namespace nr::physics {

void check_pit_lane_query() {
    const auto saved_map = pit_lane_map_00bdbd98;
    PitLaneRecord saved_records[2];
    std::memcpy(saved_records, pit_lane_records_00b6f480, sizeof(saved_records));
    std::memset(pit_lane_records_00b6f480, 0xA5, sizeof(saved_records));
    initialize_pit_lane_indices_004fff30();
    for (std::int32_t index = 0; index < 2; ++index) {
        assert(pit_lane_records_00b6f480[index].index == index);
        const auto* bytes = reinterpret_cast<const unsigned char*>(&pit_lane_records_00b6f480[index]);
        for (unsigned offset = 4; offset < 0x40; ++offset) { assert(bytes[offset] == 0xA5); }
    }
    auto& map = pit_lane_map_00bdbd98;
    auto& segment = map.segments[0];
    auto* segment_bytes = reinterpret_cast<std::uint8_t*>(&segment);
    assert(segment.capacity_00535d00() == 50);
    assert(segment.entry_00535d80(0) == reinterpret_cast<float*>(segment_bytes + 0x44));
    assert(segment.entry_00535d80(49) == reinterpret_cast<float*>(segment_bytes + 0x290));
    assert(segment.special_entry_00536010() == reinterpret_cast<float*>(segment_bytes + 0x364));
    assert(segment.entry_00535d80(0x7FFFFFFF) == segment.special_entry_00536010());
    const float distance = 17.25F;
    std::memcpy(segment_bytes + 0x29C + 49 * 4, &distance, sizeof(distance));
    assert(segment.distance_00535da0(49) == distance);
    assert(map.segment_00536260(0) == &map.segments[0]);
    assert(map.segment_00536260(1) == &map.segments[1]);
    map.segments[0].count = 3;
    map.segments[1].count = 5;
    map.selected = 1;
    std::int32_t remainder = -77;
    assert(map.select_00536180(0x7FFFFFFF, &remainder) == 1 && remainder == -77);
    assert(map.select_00536180(2, &remainder) == 0 && remainder == 2);
    assert(map.select_00536180(3, &remainder) == 1 && remainder == 0);
    assert(map.select_00536180(7, &remainder) == 1 && remainder == 4);
    assert(map.select_00536180(-3, &remainder) == 0 && remainder == -3);
    assert(pit_lane_record_004fff50(0) == &pit_lane_records_00b6f480[0]);
    assert(pit_lane_record_004fff50(4) == &pit_lane_records_00b6f480[1]);
    assert(pit_lane_record_004fff50(0x7FFFFFFF) == &pit_lane_records_00b6f480[1]);
    map.segments[0].count = 0;
    assert(map.select_00536180(0, &remainder) == 1 && remainder == 0);
    pit_lane_map_00bdbd98 = saved_map;
    std::memcpy(pit_lane_records_00b6f480, saved_records, sizeof(saved_records));

    unsigned char saved_flags[48][2];
    for (unsigned index = 0; index < 48; ++index) {
        std::memcpy(saved_flags[index], model_records_00acca30[index] + 0x59A, 2);
        model_records_00acca30[index][0x59A] = 0;
        model_records_00acca30[index][0x59B] = 0;
    }
    const auto saved_model = selected_model_00760b38;
    const auto saved_enabled = default_model_enabled_00b8e59a;
    const auto saved_ready = default_model_ready_00b8f15c;
    const auto saved_word = default_model_word_00b70db0;
    selected_model_00760b38 = nullptr;
    default_model_enabled_00b8e59a = 0x80000000;
    default_model_ready_00b8f15c = 1;
    default_model_word_00b70db0 = 1;
    assert(check_default_model_00502460() == 1);
    select_active_model_00401850();
    assert(selected_model_00760b38 == nullptr);
    model_records_00acca30[3][0x59A] = 1;
    model_records_00acca30[7][0x59A] = 1;
    model_records_00acca30[7][0x59B] = 2;
    select_active_model_00401850();
    assert(selected_model_00760b38 == model_records_00acca30[7]);
    model_records_00acca30[7][0x59B] = 0;
    select_active_model_00401850();
    assert(selected_model_00760b38 == model_records_00acca30[7]);
    default_model_enabled_00b8e59a = 0;
    assert(check_default_model_00502460() == 0);
    default_model_enabled_00b8e59a = 1;
    default_model_ready_00b8f15c = 0;
    assert(default_model_ready_00500800() == 0 && check_default_model_00502460() == 0);
    default_model_ready_00b8f15c = 1;
    default_model_word_00b70db0 = 0;
    assert(default_model_ready_00500800() == 0 && check_default_model_00502460() == 0);
    for (unsigned index = 0; index < 48; ++index) {
        std::memcpy(model_records_00acca30[index] + 0x59A, saved_flags[index], 2);
    }
    selected_model_00760b38 = saved_model;
    default_model_enabled_00b8e59a = saved_enabled;
    default_model_ready_00b8f15c = saved_ready;
    default_model_word_00b70db0 = saved_word;
    std::memcpy(pit_lane_records_00b6f480, saved_records, sizeof(saved_records));
}

}
