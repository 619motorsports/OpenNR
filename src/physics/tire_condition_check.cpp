#include "tire_condition.h"

#include <cassert>
#include <cmath>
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

void check_tire_condition() {
    assert(get_tire_wear_loss() == 0.2f);
    assert(get_tire_wear_exp() == 1.0f);
    volatile float grip = tire_wear_grip(0.0f);
    assert(grip == 1.0f);
    grip = tire_wear_grip(1.0f);
    assert(grip == 0.8f);
    track_tire_wear_exp = 2.0f;
    grip = tire_wear_grip(0.5f);
    assert(grip == 0.95f);
    track_tire_wear_exp = 1.0f;

    std::uint8_t car[0x1d82] = {};
    write(car, 0x1cae, 0.0f);
    write(car, 0x1cb2, 0.25f);
    write(car, 0x1cb6, 0.5f);
    write(car, 0x1cba, 0.75f);
    write(car, 0x1d62, 0.5f);
    write(car, 0x1d66, 0.25f);
    write(car, 0x1d6a, 0.75f);
    write(car, 0x1d6e, 1.0f);
    compute_tire_condition(car);
    assert(read(car, 0x1cfa) == 0.925f);
    assert(read(car, 0x1cfe) == 0.375f);
    assert(read(car, 0x1d02) == 0.25f);
    assert(read(car, 0x1d06) == 0.75f);
    write(car, 0x1cae, -4.0f);
    compute_tire_condition(car);
    assert(read(car, 0x1cfa) == 1.0f);

    unsigned short status;
    __asm fnstsw status
    assert((status & 0x3800) == 0);
}

}
