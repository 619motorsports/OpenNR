#include "coefficient_table.h"
#include "damage_classification.h"
#include "suspension_condition.h"
#include "mechanical_drag.h"
#include "damage_update.h"
#include "model_wear.h"

#include <cassert>
#include <cstring>

namespace nr::physics {

void check_coefficient_table() {
    std::uint32_t hash = 2166136261u;
    const auto byte = [&hash](std::uint8_t value) { hash = (hash ^ value) * 16777619u; };
    const auto word = [&byte](std::uint32_t value) {
        for (unsigned shift = 0; shift < 32; shift += 8) { byte(static_cast<std::uint8_t>(value >> shift)); }
    };
    unsigned track_records = 0;
    for (const auto& record : coefficient_records_0074aa70) {
        word(static_cast<std::uint32_t>(record.file_id));
        const char* strings[]{record.section, record.key, record.description};
        for (const auto* string : strings) {
            byte(string == nullptr ? 0 : 1);
            if (string != nullptr) {
                do { byte(static_cast<std::uint8_t>(*string)); } while (*string++ != 0);
            }
        }
        std::uint32_t bits;
        std::memcpy(&bits, &record.value, sizeof(bits));
        word(bits);
        word(record.word_14);
        track_records += std::strcmp(record.section, "ai_track") == 0 ? 1 : 0;
        assert(record.description == nullptr && record.word_14 == 0);
    }
    // Hash of all original file IDs, string bytes, value bits, and final words.
    assert(hash == 0x5301788du && track_records == 32);
    for (unsigned first = 0; first < 144; ++first) {
        assert(coefficient_records_0074aa70[first].section != coefficient_records_0074aa70[first].key);
        for (unsigned second = first + 1; second < 144; ++second) {
            const auto& left = coefficient_records_0074aa70[first];
            const auto& right = coefficient_records_0074aa70[second];
            assert(left.section != right.section && left.section != right.key);
            assert(left.key != right.section && left.key != right.key);
        }
    }
    assert(&suspension_problem_slip_angle_adj == &coefficient_records_0074aa70[27].value);
    assert(&suspension_problem_pitch_adj_coeff == &coefficient_records_0074aa70[28].value);
    assert(&suspension_problem_roll_adj_coeff == &coefficient_records_0074aa70[29].value);
    assert(&tire_problem_slip_angle_adj == &coefficient_records_0074aa70[31].value);
    assert(&suspension_mechanical_drag_coeff == &coefficient_records_0074aa70[32].value);
    assert(&tire_failure_mechanical_drag_coeff == &coefficient_records_0074aa70[33].value);
    assert(&tire_cond_decel_scaling == &coefficient_records_0074aa70[36].value);
    assert(&suspension_cond_decel_scaling == &coefficient_records_0074aa70[37].value);
    assert(&base_tire_wear_0074af78 == &coefficient_records_0074aa70[53].value);
    assert(&ai_tire_wear_left_0074b158 == &coefficient_records_0074aa70[73].value);
    assert(&ai_tire_wear_right_0074b170 == &coefficient_records_0074aa70[74].value);
    assert(&ai_arcade_tire_wear_0074b1d0 == &coefficient_records_0074aa70[78].value);
    const float saved = coefficient_records_0074aa70[32].value;
    coefficient_records_0074aa70[32].value = 0.375f;
    assert(suspension_mechanical_drag_coeff == 0.375f);
    suspension_mechanical_drag_coeff = saved;
}

}

