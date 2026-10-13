#include "model_damage_totals.h"

#include <cassert>
#include <cstdint>
#include <cstring>

namespace nr::physics {

template<class T>
static void write(unsigned char* object, unsigned offset, T value) {
    std::memcpy(object + offset, &value, sizeof(value));
}

static float read(const unsigned char* object, unsigned offset) {
    float value;
    std::memcpy(&value, object + offset, sizeof(value));
    return value;
}

void check_model_damage_totals() {
    assert(get_model_record_004f5970(0) == model_records_00acca30[0]);
    assert(get_model_record_004f5970(47) == model_records_00acca30[47]);
    auto* coefficients = get_model_damage_00567610(47) + 0x10;
    assert(coefficients == model_records_00acca30[47] + 0x1337);
    unsigned char original_coefficients[44];
    std::memcpy(original_coefficients, coefficients, sizeof(original_coefficients));
    std::memset(coefficients, 0, sizeof(original_coefficients));
    write(coefficients, 0, 0.5f);
    write(coefficients, 40, 2.0f);

    float first_values[22] = {};
    float second_values[22] = {};
    first_values[0] = 10.0f;
    second_values[0] = 20.0f;
    first_values[21] = 3.0f;
    second_values[21] = 7.0f;
    unsigned char model[0x140] = {};
    write(model, 0x138, first_values);
    write(model, 0x13c, second_values);
    unsigned char car[0x1d9b] = {};
    write(car, 0x58a, model);
    write(car, 0x5b2, std::uint32_t{47});

    const float original_scale = damage_scale_00bef700;
    damage_scale_00bef700 = 0.0f;
    float first;
    float second;
    model_damage_totals_004101c0(car, &first, &second);
    assert(first == 4.0f && second == 8.5f);
    damage_scale_00bef700 = 1.5f;
    model_damage_totals_004101c0(car, &first, &second);
    assert(first == 12.0f && second == 25.5f);

    damage_scale_00bef700 = 0.5f;
    write(car, 0x1af6, 1.0f);
    write(car, 0x1ad2, 1.0f);
    write(car, 0x1972, 1.0f);
    for (unsigned offset = 0x1d62; offset <= 0x1d7e; offset += 4) {
        write(car, offset, 1.0f);
    }
    write(car, 0x1d82, 0.25f);
    write(car, 0x1d86, 0.5f);
    write(car, 0x1d96, 0.125f);
    update_damage(car);
    assert(read(car, 0x1d36) == 0.375f);
    assert(read(car, 0x1d4a) == 0.34375f);
    assert(read(car, 0x1d3e) == 0.875f);
    assert(read(car, 0x1d5a) == 4.0f && read(car, 0x1d5e) == 8.5f);
    write(car, 0x1d9a, std::uint8_t{1});
    update_damage(car);
    assert(read(car, 0x1d36) == 0.0f);

    damage_scale_00bef700 = original_scale;
    std::memcpy(coefficients, original_coefficients, sizeof(original_coefficients));
}

}
