#include "mechanical_drag.h"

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

void check_mechanical_drag() {
    std::uint8_t car[0x1d82] = {};
    write(car, 0x1af6, 1.0f);
    write(car, 0x1ad2, 1.0f);
    write(car, 0x1972, 1.0f);
    compute_mechanical_drag(car);
    assert(std::abs(read(car, 0x1d4e) - 0.00257562f) < 1e-8f);
    assert(read(car, 0x1d52) == 0.0f);

    write(car, 0x1cea, 4.0f);
    write(car, 0x1d62, 0.5f);
    compute_mechanical_drag(car);
    assert(read(car, 0x1d52) == 0.0f);
    write(car, 0x1cea, std::uint32_t{4});
    write(car, 0x1d0a, std::uint32_t{1});
    write(car, 0x1d72, 0.25f);
    compute_mechanical_drag(car);
    assert(std::abs(read(car, 0x1d52) - 0.09306f) < 1e-8f);

    write(car, 0x1972, 0.01f);
    compute_mechanical_drag(car);
    assert(read(car, 0x1d4e) == 0.01f * 0.7f);
    assert(std::abs(read(car, 0x1d52) - 0.09306f) < 1e-8f);

    std::uint8_t surface[0x50] = {};
    write(surface, 0x44, 100.0f);
    write(surface, 0x4c, std::uint32_t{5});
    write(car, 0x5ae, surface);
    write(car, 0x1972, 1.0f);
    write(car, 0x1cea, std::uint32_t{0});
    write(car, 0x1d0a, std::uint32_t{0});
    compute_mechanical_drag(car);
    assert(std::abs(read(car, 0x1d4e) - 0.08007562f) < 1e-8f);
}

}
