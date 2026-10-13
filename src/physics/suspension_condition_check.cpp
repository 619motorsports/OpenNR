#include "suspension_condition.h"

#include <cassert>
#include <cstdint>
#include <cstring>

namespace nr::physics {

template<class T>
static void write(std::uint8_t* object, unsigned offset, T value) {
    std::memcpy(object + offset, &value, sizeof(value));
}

static float read(const std::uint8_t* object, unsigned offset) {
    float value;
    std::memcpy(&value, object + offset, sizeof(value));
    return value;
}

void check_suspension_condition() {
    const float original_pitch = suspension_problem_pitch_adj_coeff;
    const float original_roll = suspension_problem_roll_adj_coeff;
    suspension_problem_pitch_adj_coeff = 0.25f;
    suspension_problem_roll_adj_coeff = 0.5f;
    std::uint8_t car[0x1d82] = {};
    write(car, 0x1d72, 0.5f);
    write(car, 0x1d76, 0.25f);
    write(car, 0x1d7a, 0.75f);
    write(car, 0x1d7e, 1.0f);
    compute_suspension_condition(car);
    assert(read(car, 0x1d1a) == 0.375f);
    assert(read(car, 0x1d1e) == 0.25f);
    assert(read(car, 0x1d26) == 0.75f);
    assert(read(car, 0x1d22) == 0.125f);
    assert(read(car, 0x18e6) == 0.21875f);
    assert(read(car, 0x18ea) == 0.3125f);

    write(car, 0x1d72, 1.0f);
    write(car, 0x1d76, 1.0f);
    write(car, 0x1d7a, 1.0f);
    compute_suspension_condition(car);
    assert(read(car, 0x18e6) == 0.0f);
    assert(read(car, 0x18ea) == 0.0f);
    write(car, 0x1d72, std::uint32_t{0x3f800001});
    write(car, 0x1d76, std::uint32_t{0x3f7ffffe});
    compute_suspension_condition(car);
    assert(read(car, 0x1d22) == 1.0f);
    assert(read(car, 0x18e6) == 3.552713678800501e-15f);
    suspension_problem_pitch_adj_coeff = original_pitch;
    suspension_problem_roll_adj_coeff = original_roll;
}

}
