#include "profile_dependencies.h"

#include <cassert>
#include <cstring>

namespace nr::physics {

void check_profile_dependency_data() {
    const char* expected_sections[]{"SAFETY", "CUP", "GNS", "CTS", "PTA"};
    for (unsigned section = 0; section < 5; ++section) {
        assert(std::strcmp(category_sections_0071e840[section], expected_sections[section]) == 0);
        for (float value : category_coefficients_00bd79e0[section]) { assert(value == 0.0f); }
    }
    assert(category_coefficient_indices_0074bc14[0] == 23 && category_coefficient_indices_0074bc14[1] == 24);
    assert(std::strcmp(coefficient_records_0074aa70[23].key, "nominal_max_accel") == 0);
    assert(std::strcmp(coefficient_records_0074aa70[24].key, "braking_efficiency_coeff") == 0);
    std::uint32_t hash = 2166136261u;
    const auto byte = [&hash](std::uint8_t value) { hash = (hash ^ value) * 16777619u; };
    const auto word = [&byte](std::uint32_t value) {
        for (unsigned shift = 0; shift < 32; shift += 8) { byte(static_cast<std::uint8_t>(value >> shift)); }
    };
    for (const auto& record : pit_lane_parameters_00748d80) {
        word(static_cast<std::uint32_t>(record.file_id));
        const char* strings[]{record.section, record.key, record.description};
        for (const char* string : strings) {
            byte(string == nullptr ? 0 : 1);
            if (string != nullptr) { do { byte(static_cast<std::uint8_t>(*string)); } while (*string++ != 0); }
        }
        std::uint32_t bits;
        std::memcpy(&bits, &record.value, sizeof(bits));
        word(bits);
        word(record.word_14);
        assert(record.file_id == 0x45 && record.description == nullptr && record.word_14 == 0);
    }
    assert(hash == 0x8ce8c2au);
    assert(pit_lane_construction_00b6f468 == 0 && pit_lane_initialized_00b6fac8 == 0);
    for (const auto& record : pit_lane_records_00b6f480) {
        assert(record.index == 0);
        for (float value : record.values) { assert(value == 0.0f); }
    }
    for (const auto& section : pit_lane_sections_00b6f508) {
        for (char value : section) { assert(value == 0); }
    }
    for (std::uint8_t value : pit_lane_profile_storage_00b6f560) { assert(value == 0); }
}

}

