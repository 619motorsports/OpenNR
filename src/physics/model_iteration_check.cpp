#include "model_wear.h"
#include "model_damage_totals.h"

#include <cassert>
#include <cstring>

namespace nr::physics {

void check_model_iteration() {
    unsigned char saved[48];
    for (int index = 0; index < 48; ++index) {
        saved[index] = model_records_00acca30[index][0x59A];
        model_records_00acca30[index][0x59A] = 0;
    }
    void* cursor = nullptr;
    for (int index = 0; index < 48; ++index) {
        assert(next_model_record_004f5f40(&cursor));
        assert(cursor == model_records_00acca30[index]);
    }
    assert(!next_model_record_004f5f40(&cursor) && cursor == nullptr);
    assert(!next_enabled_model_004f5f70(&cursor) && cursor == nullptr);
    model_records_00acca30[0][0x59A] = 1;
    model_records_00acca30[23][0x59A] = 2;
    model_records_00acca30[47][0x59A] = 0xFF;
    const int enabled_indices[]{0, 23, 47};
    for (int index : enabled_indices) {
        assert(next_enabled_model_004f5f70(&cursor));
        assert(cursor == model_records_00acca30[index]);
    }
    assert(!next_enabled_model_004f5f70(&cursor) && cursor == nullptr);
    for (int index = 0; index < 48; ++index) {
        model_records_00acca30[index][0x59A] = saved[index];
    }

    alignas(4) unsigned char count_object[0x14]{};
    std::uint32_t counts[12]{};
    counts[8] = 0xF1234567;
    const auto* count_pointer = reinterpret_cast<const unsigned char*>(counts);
    std::memcpy(count_object + 0x10, &count_pointer, sizeof(count_pointer));
    auto* count_state = reinterpret_cast<ModelLapRecords*>(count_object);
    assert(count_state->lap_count_005443c0(-1) == -1);
    assert(static_cast<std::uint32_t>(count_state->lap_count_005443c0(2)) == 0xF1234567);

    alignas(4) unsigned char flag_object[0x10]{};
    std::uint32_t flags[16]{};
    flags[11] = 0x90000000;
    flags[10] = 0x80000000;
    std::uint32_t shift = 34;
    const auto* flag_pointer = reinterpret_cast<const unsigned char*>(flags);
    std::memcpy(flag_object + 8, &shift, sizeof(shift));
    std::memcpy(flag_object + 0x0C, &flag_pointer, sizeof(flag_pointer));
    auto* flag_state = reinterpret_cast<ModelLapFlags*>(flag_object);
    assert(flag_state->lap_flag_005438c0(2, 3) == 1);
    assert(flag_state->lap_flag_005438c0(2, 2) == 0);
}

}
